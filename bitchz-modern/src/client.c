/*
 * BitchZ 2026 - Modern IRC Client
 * Core Client Functions
 */

#define _GNU_SOURCE
#include "bitchz.h"
#include <sys/select.h>

/* Initialize the client */
int bitchz_init(bitchz_client_t *client) {
    if (!client) {
        return -1;
    }
    
    /* Initialize server structure */
    memset(&client->server, 0, sizeof(server_t));
    client->server.socket_fd = -1;
    client->server.state = STATE_DISCONNECTED;
    client->server.buffer = malloc(MAX_BUFFER_SIZE);
    if (!client->server.buffer) {
        return -1;
    }
    client->server.buffer_len = 0;
    
    /* Initialize user structure */
    memset(&client->user, 0, sizeof(user_t));
    safe_strncpy(client->user.nick, client->config.nickname, NICK_LEN);
    safe_strncpy(client->user.username, client->config.username, USER_LEN);
    safe_strncpy(client->user.realname, client->config.realname, MESSAGE_LEN);
    
    /* Initialize statistics */
    client->stats.start_time = time(NULL);
    client->stats.messages_sent = 0;
    client->stats.messages_received = 0;
    client->stats.bytes_sent = 0;
    client->stats.bytes_received = 0;
    client->stats.channels_joined = 0;
    client->stats.reconnects = 0;
    
    /* Initialize channels list */
    client->channels = NULL;
    
    /* Set running state */
    client->running = 1;
    client->verbose = 0;
    
    /* Initialize logging if enabled */
    if (client->config.logging_enabled) {
        if (logging_init(client) != 0) {
            fprintf(stderr, "Warning: Failed to initialize logging\n");
        }
    }
    
    return 0;
}

/* Connect to IRC server */
int bitchz_connect(bitchz_client_t *client, const char *hostname, int port, int ssl) {
    struct addrinfo hints, *res, *rp;
    int sockfd = -1;
    char service[16];
    
    if (!client || !hostname) {
        return -1;
    }
    
    /* Set connection parameters */
    safe_strncpy(client->server.hostname, hostname, HOST_LEN);
    client->server.port = port;
    client->server.ssl_enabled = ssl;
    client->server.state = STATE_CONNECTING;
    
    snprintf(service, sizeof(service), "%d", port);
    
    /* Setup address hints */
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;     /* Allow IPv4 or IPv6 */
    hints.ai_socktype = SOCK_STREAM; /* TCP */
    
    /* Resolve hostname */
    if (getaddrinfo(hostname, service, &hints, &res) != 0) {
        snprintf(client->last_error, sizeof(client->last_error), 
                "Failed to resolve hostname: %s", hostname);
        return -1;
    }
    
    /* Try each address until we successfully connect */
    for (rp = res; rp != NULL; rp = rp->ai_next) {
        sockfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sockfd == -1) {
            continue;
        }
        
        if (connect(sockfd, rp->ai_addr, rp->ai_addrlen) == 0) {
            break; /* Success */
        }
        
        close(sockfd);
        sockfd = -1;
    }
    
    freeaddrinfo(res);
    
    if (sockfd == -1) {
        snprintf(client->last_error, sizeof(client->last_error), 
                "Failed to connect to %s:%d", hostname, port);
        return -1;
    }
    
    /* Set socket to non-blocking mode */
    if (network_set_nonblocking(sockfd) != 0) {
        close(sockfd);
        return -1;
    }
    
    client->server.socket_fd = sockfd;
    client->server.state = STATE_CONNECTED;
    
#ifdef HAVE_OPENSSL
    /* Initialize SSL if requested */
    if (ssl) {
        /* TODO: Implement SSL initialization */
        output_message(client, "%s[!]%s SSL support not yet implemented\n", 
                      COLOR_YELLOW, COLOR_RESET);
    }
#endif
    
    /* Send IRC registration */
    if (strlen(client->config.password) > 0) {
        irc_send_pass(client, client->config.password);
    }
    
    irc_send_nick(client, client->config.nickname);
    irc_send_user(client, client->config.username, hostname, client->config.realname);
    
    return 0;
}

/* Disconnect from server */
int bitchz_disconnect(bitchz_client_t *client) {
    if (!client || client->server.socket_fd < 0) {
        return -1;
    }
    
    /* Send QUIT message */
    irc_send_quit(client, client->config.quit_message);
    
    /* Close socket */
    close(client->server.socket_fd);
    client->server.socket_fd = -1;
    client->server.state = STATE_DISCONNECTED;
    
    /* Cleanup SSL if enabled */
#ifdef HAVE_OPENSSL
    if (client->server.ssl_enabled && client->server.ssl_conn) {
        /* TODO: Cleanup SSL */
    }
#endif
    
    return 0;
}

/* Main event loop */
int bitchz_run(bitchz_client_t *client) {
    fd_set readfds;
    struct timeval tv;
    char buffer[MAX_BUFFER_SIZE];
    char input[MAX_BUFFER_SIZE];
    int ret;
    
    if (!client) {
        return -1;
    }
    
    while (client->running) {
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        FD_SET(client->server.socket_fd, &readfds);
        
        /* Set timeout to 1 second */
        tv.tv_sec = 1;
        tv.tv_usec = 0;
        
        ret = select(client->server.socket_fd + 1, &readfds, NULL, NULL, &tv);
        
        if (ret < 0) {
            if (errno == EINTR) {
                continue; /* Interrupted by signal */
            }
            output_error(client, "select() error: %s", strerror(errno));
            break;
        }
        
        if (ret == 0) {
            /* Timeout - continue loop */
            continue;
        }
        
        /* Check for server data */
        if (FD_ISSET(client->server.socket_fd, &readfds)) {
            ret = network_receive(client, buffer, sizeof(buffer));
            
            if (ret > 0) {
                /* Process received data */
                char *line = strtok(buffer, "\r\n");
                while (line) {
                    if (client->verbose) {
                        output_server(client, "<- %s", line);
                    }
                    
                    /* Parse and handle IRC message */
                    irc_message_t msg;
                    if (irc_parse_message(line, &msg) == 0) {
                        /* Handle message based on type */
                        switch (msg.type) {
                            case MSG_PING:
                                irc_send_pong(client, msg.text);
                                break;
                            case MSG_PRIVMSG:
                            case MSG_NOTICE:
                                /* Handle PRIVMSG/NOTICE */
                                break;
                            case MSG_JOIN:
                                /* Handle JOIN */
                                break;
                            case MSG_PART:
                                /* Handle PART */
                                break;
                            case MSG_QUIT:
                                /* Handle QUIT */
                                break;
                            default:
                                /* Handle other messages */
                                break;
                        }
                    }
                    
                    line = strtok(NULL, "\r\n");
                }
            } else if (ret == 0) {
                /* Server disconnected */
                output_message(client, "%s[!]%s Server disconnected", 
                              COLOR_YELLOW, COLOR_RESET);
                
                if (client->config.auto_reconnect) {
                    output_message(client, "%s[*]%s Attempting to reconnect...", 
                                  COLOR_CYAN, COLOR_RESET);
                    sleep(client->config.reconnect_delay);
                    
                    if (bitchz_connect(client, client->server.hostname, 
                                      client->server.port, 
                                      client->server.ssl_enabled) == 0) {
                        client->stats.reconnects++;
                        continue;
                    }
                }
                
                break;
            } else {
                /* Error receiving data */
                if (errno != EAGAIN && errno != EWOULDBLOCK) {
                    output_error(client, "Receive error: %s", strerror(errno));
                    break;
                }
            }
        }
        
        /* Check for user input */
        if (FD_ISSET(STDIN_FILENO, &readfds)) {
            if (fgets(input, sizeof(input), stdin) != NULL) {
                /* Remove trailing newline */
                size_t len = strlen(input);
                if (len > 0 && input[len-1] == '\n') {
                    input[len-1] = '\0';
                }
                
                /* Process user input */
                if (input[0] == '/') {
                    /* IRC command */
                    if (strcmp(input, "/quit") == 0 || strcmp(input, "/exit") == 0) {
                        client->running = 0;
                    } else if (strcmp(input, "/help") == 0) {
                        printf("\nAvailable commands:\n");
                        printf("  /nick <nick>      - Change nickname\n");
                        printf("  /join <channel>   - Join channel\n");
                        printf("  /part [reason]    - Leave channel\n");
                        printf("  /msg <nick> <msg> - Send private message\n");
                        printf("  /me <action>      - Send action\n");
                        printf("  /topic [topic]    - View/set topic\n");
                        printf("  /list             - List channels\n");
                        printf("  /whois <nick>     - Whois lookup\n");
                        printf("  /query <nick>     - Start query\n");
                        printf("  /ignore <nick>    - Ignore user\n");
                        printf("  /away [message]   - Set away status\n");
                        printf("  /back             - Return from away\n");
                        printf("  /clear            - Clear screen\n");
                        printf("  /stats            - Show statistics\n");
                        printf("  /quit             - Disconnect and exit\n");
                        printf("\n");
                    } else if (strncmp(input, "/nick ", 6) == 0) {
                        irc_send_nick(client, input + 6);
                    } else if (strncmp(input, "/join ", 6) == 0) {
                        irc_send_join(client, input + 6);
                    } else if (strncmp(input, "/part", 5) == 0) {
                        char *reason = input[5] ? (input[5] == ' ' ? input + 6 : input + 5) : "";
                        irc_send_part(client, "#channel", reason); /* TODO: Get current channel */
                    } else if (strncmp(input, "/msg ", 5) == 0) {
                        /* Parse /msg <nick> <message> */
                        char *space = strchr(input + 5, ' ');
                        if (space) {
                            *space = '\0';
                            irc_send_privmsg(client, input + 5, space + 1);
                        }
                    } else if (strncmp(input, "/me ", 4) == 0) {
                        /* TODO: Send CTCP ACTION */
                        output_action(client, "#channel", client->user.nick, input + 4);
                    } else if (strcmp(input, "/list") == 0) {
                        irc_send_list(client);
                    } else if (strncmp(input, "/whois ", 7) == 0) {
                        irc_send_whois(client, input + 7);
                    } else if (strcmp(input, "/stats") == 0) {
                        time_t now = time(NULL);
                        unsigned long uptime = now - client->stats.start_time;
                        printf("\nStatistics:\n");
                        printf("  Uptime: %lu hours, %lu minutes\n", 
                               uptime / 3600, (uptime % 3600) / 60);
                        printf("  Messages sent: %lu\n", client->stats.messages_sent);
                        printf("  Messages received: %lu\n", client->stats.messages_received);
                        printf("  Bytes sent: %lu\n", client->stats.bytes_sent);
                        printf("  Bytes received: %lu\n", client->stats.bytes_received);
                        printf("  Channels joined: %lu\n", client->stats.channels_joined);
                        printf("  Reconnects: %lu\n", client->stats.reconnects);
                        printf("\n");
                    } else if (strcmp(input, "/clear") == 0) {
                        printf("\033[2J\033[H");
                        fflush(stdout);
                    } else {
                        output_message(client, "%s[!]%s Unknown command: %s", 
                                      COLOR_YELLOW, COLOR_RESET, input);
                    }
                } else if (strlen(input) > 0) {
                    /* Regular message to current channel */
                    /* TODO: Get current channel */
                    irc_send_privmsg(client, "#channel", input);
                }
            }
        }
    }
    
    return 0;
}

/* Cleanup client resources */
void bitchz_cleanup(bitchz_client_t *client) {
    if (!client) {
        return;
    }
    
    /* Disconnect from server */
    if (client->server.socket_fd >= 0) {
        bitchz_disconnect(client);
    }
    
    /* Free server buffer */
    if (client->server.buffer) {
        free(client->server.buffer);
        client->server.buffer = NULL;
    }
    
    /* Free channels list */
    channel_t *ch = client->channels;
    while (ch) {
        channel_t *next = ch->next;
        channel_destroy(ch);
        ch = next;
    }
    client->channels = NULL;
    
    /* Close logging */
    if (client->config.logging_enabled) {
        logging_close(client);
    }
}
