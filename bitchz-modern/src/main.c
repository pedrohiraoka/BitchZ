/*
 * BitchZ 2026 - Modern IRC Client
 * Main Entry Point
 */

#include "bitchz.h"

/* Global client instance */
static bitchz_client_t g_client;
static volatile sig_atomic_t g_interrupted = 0;

/* Signal Handler */
void signal_handler(int sig) {
    switch (sig) {
        case SIGINT:
        case SIGTERM:
            g_interrupted = 1;
            output_message(&g_client, "\n%s[!]%s Received interrupt signal, shutting down...", 
                          COLOR_YELLOW, COLOR_RESET);
            break;
        case SIGHUP:
            output_message(&g_client, "\n%s[*]%s Received SIGHUP, reloading configuration...", 
                          COLOR_CYAN, COLOR_RESET);
            config_load(&g_client, "~/.bitchzrc");
            break;
        default:
            break;
    }
}

/* Print Usage Information */
static void print_usage(const char *program_name) {
    printf("%s v%s \"%s\" - Modern IRC Client\n", 
           BITCHZ_NAME, BITCHZ_VERSION, BITCHZ_CODENAME);
    printf("\nUsage: %s [options] [server[:port]]\n\n", program_name);
    printf("Options:\n");
    printf("  -n, --nick <nickname>     Set nickname\n");
    printf("  -u, --user <username>     Set username\n");
    printf("  -r, --realname <name>     Set real name\n");
    printf("  -p, --pass <password>     Set server password\n");
    printf("  -c, --channel <channel>   Auto-join channel\n");
    printf("  -s, --ssl                 Use SSL/TLS connection\n");
    printf("  -v, --verbose             Enable verbose output\n");
    printf("  -l, --log                 Enable logging\n");
    printf("  -f, --config <file>       Load configuration file\n");
    printf("  -h, --help                Show this help message\n");
    printf("  -V, --version             Show version information\n");
    printf("\nExamples:\n");
    printf("  %s irc.libera.chat\n", program_name);
    printf("  %s -s irc.libera.chat:6697\n", program_name);
    printf("  %s -n MyNick -c '#linux' irc.libera.chat\n", program_name);
    printf("\nReport bugs to: <bugs@bitchz.org>\n");
}

/* Print Version Information */
static void print_version(void) {
    printf("%s version %s \"%s\"\n", BITCHZ_NAME, BITCHZ_VERSION, BITCHZ_CODENAME);
    printf("Based on BitchX 1.2.1 (C) 1997-2002 Primary Data, Inc.\n");
    printf("Modern rewrite (C) 2026 BitchZ Development Team\n");
    printf("License: GPLv2+\n");
#ifdef HAVE_OPENSSL
    printf("SSL/TLS Support: Enabled (OpenSSL)\n");
#else
    printf("SSL/TLS Support: Disabled\n");
#endif
}

/* Parse Command Line Arguments */
static int parse_args(int argc, char *argv[], bitchz_client_t *client, 
                      char **server, int *port, int *ssl, char **auto_channel) {
    int i = 1;
    
    while (i < argc) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            exit(0);
        } else if (strcmp(argv[i], "-V") == 0 || strcmp(argv[i], "--version") == 0) {
            print_version();
            exit(0);
        } else if (strcmp(argv[i], "-n") == 0 || strcmp(argv[i], "--nick") == 0) {
            if (++i >= argc) {
                fprintf(stderr, "Error: %s requires an argument\n", argv[i-1]);
                return -1;
            }
            safe_strncpy(client->config.nickname, argv[i], NICK_LEN);
        } else if (strcmp(argv[i], "-u") == 0 || strcmp(argv[i], "--user") == 0) {
            if (++i >= argc) {
                fprintf(stderr, "Error: %s requires an argument\n", argv[i-1]);
                return -1;
            }
            safe_strncpy(client->config.username, argv[i], USER_LEN);
        } else if (strcmp(argv[i], "-r") == 0 || strcmp(argv[i], "--realname") == 0) {
            if (++i >= argc) {
                fprintf(stderr, "Error: %s requires an argument\n", argv[i-1]);
                return -1;
            }
            safe_strncpy(client->config.realname, argv[i], MESSAGE_LEN);
        } else if (strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--pass") == 0) {
            if (++i >= argc) {
                fprintf(stderr, "Error: %s requires an argument\n", argv[i-1]);
                return -1;
            }
            safe_strncpy(client->config.password, argv[i], sizeof(client->config.password));
        } else if (strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--channel") == 0) {
            if (++i >= argc) {
                fprintf(stderr, "Error: %s requires an argument\n", argv[i-1]);
                return -1;
            }
            *auto_channel = argv[i];
        } else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--ssl") == 0) {
            *ssl = 1;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            client->verbose = 1;
        } else if (strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--log") == 0) {
            client->config.logging_enabled = 1;
        } else if (strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--config") == 0) {
            if (++i >= argc) {
                fprintf(stderr, "Error: %s requires an argument\n", argv[i-1]);
                return -1;
            }
            if (config_load(client, argv[i]) != 0) {
                fprintf(stderr, "Warning: Failed to load config file: %s\n", argv[i]);
            }
        } else if (argv[i][0] != '-') {
            /* Parse server[:port] */
            char *colon = strchr(argv[i], ':');
            if (colon) {
                *colon = '\0';
                *server = argv[i];
                *port = atoi(colon + 1);
            } else {
                *server = argv[i];
            }
        } else {
            fprintf(stderr, "Error: Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            return -1;
        }
        i++;
    }
    
    return 0;
}

int main(int argc, char *argv[]) {
    char *server = NULL;
    int port = 6667;
    int ssl = 0;
    char *auto_channel = NULL;
    int ret = 0;
    
    /* Initialize client structure */
    memset(&g_client, 0, sizeof(bitchz_client_t));
    
    /* Set default configuration */
    config_init_defaults(&g_client.config);
    
    /* Parse command line arguments */
    if (parse_args(argc, argv, &g_client, &server, &port, &ssl, &auto_channel) != 0) {
        return 1;
    }
    
    /* Check if server was specified */
    if (!server) {
        fprintf(stderr, "Error: No server specified\n\n");
        print_usage(argv[0]);
        return 1;
    }
    
    /* Setup signal handlers */
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    signal(SIGHUP, signal_handler);
    signal(SIGPIPE, SIG_IGN);
    
    /* Initialize client */
    if (bitchz_init(&g_client) != 0) {
        fprintf(stderr, "Error: Failed to initialize client\n");
        return 1;
    }
    
    /* Connect to server */
    output_message(&g_client, "%s[*]%s Connecting to %s:%d (%s)...", 
                  COLOR_CYAN, COLOR_RESET, server, port, ssl ? "SSL" : "plain");
    
    if (bitchz_connect(&g_client, server, port, ssl) != 0) {
        output_error(&g_client, "Failed to connect to %s:%d", server, port);
        bitchz_cleanup(&g_client);
        return 1;
    }
    
    /* Auto-join channel if specified */
    if (auto_channel) {
        irc_send_join(&g_client, auto_channel);
    }
    
    /* Run main loop */
    output_message(&g_client, "%s[*]%s Connected! Type /help for commands.", 
                  COLOR_GREEN, COLOR_RESET);
    
    ret = bitchz_run(&g_client);
    
    /* Cleanup */
    bitchz_cleanup(&g_client);
    
    output_message(&g_client, "%s[*]%s Goodbye!", COLOR_CYAN, COLOR_RESET);
    
    return ret;
}
