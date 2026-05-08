/*
 * BitchZ 2026 - Modern IRC Client
 * IRC Protocol Functions
 */

#define _GNU_SOURCE
#include "bitchz.h"

/* Send NICK command */
int irc_send_nick(bitchz_client_t *client, const char *nick) {
    if (!client || !nick) {
        return -1;
    }
    
    if (!is_valid_nick(nick)) {
        output_error(client, "Invalid nickname: %s", nick);
        return -1;
    }
    
    safe_strncpy(client->user.nick, nick, NICK_LEN);
    return network_send(client, "NICK %s", nick);
}

/* Send USER command */
int irc_send_user(bitchz_client_t *client, const char *username, 
                  const char *hostname, const char *realname) {
    if (!client || !username) {
        return -1;
    }
    
    return network_send(client, "USER %s %s * :%s", username, hostname, realname);
}

/* Send PASS command */
int irc_send_pass(bitchz_client_t *client, const char *password) {
    if (!client || !password) {
        return -1;
    }
    
    return network_send(client, "PASS %s", password);
}

/* Send JOIN command */
int irc_send_join(bitchz_client_t *client, const char *channel) {
    if (!client || !channel) {
        return -1;
    }
    
    if (!is_valid_channel(channel)) {
        output_error(client, "Invalid channel: %s", channel);
        return -1;
    }
    
    int ret = network_send(client, "JOIN %s", channel);
    if (ret > 0) {
        client->stats.channels_joined++;
    }
    return ret;
}

/* Send PART command */
int irc_send_part(bitchz_client_t *client, const char *channel, const char *reason) {
    if (!client || !channel) {
        return -1;
    }
    
    if (reason && strlen(reason) > 0) {
        return network_send(client, "PART %s :%s", channel, reason);
    } else {
        return network_send(client, "PART %s", channel);
    }
}

/* Send PRIVMSG command */
int irc_send_privmsg(bitchz_client_t *client, const char *target, const char *message) {
    if (!client || !target || !message) {
        return -1;
    }
    
    return network_send(client, "PRIVMSG %s :%s", target, message);
}

/* Send NOTICE command */
int irc_send_notice(bitchz_client_t *client, const char *target, const char *message) {
    if (!client || !target || !message) {
        return -1;
    }
    
    return network_send(client, "NOTICE %s :%s", target, message);
}

/* Send TOPIC command */
int irc_send_topic(bitchz_client_t *client, const char *channel, const char *topic) {
    if (!client || !channel) {
        return -1;
    }
    
    if (topic && strlen(topic) > 0) {
        return network_send(client, "TOPIC %s :%s", channel, topic);
    } else {
        return network_send(client, "TOPIC %s", channel);
    }
}

/* Send MODE command */
int irc_send_mode(bitchz_client_t *client, const char *target, const char *modes) {
    if (!client || !target || !modes) {
        return -1;
    }
    
    return network_send(client, "MODE %s %s", target, modes);
}

/* Send KICK command */
int irc_send_kick(bitchz_client_t *client, const char *channel, 
                  const char *nick, const char *reason) {
    if (!client || !channel || !nick) {
        return -1;
    }
    
    if (reason && strlen(reason) > 0) {
        return network_send(client, "KICK %s %s :%s", channel, nick, reason);
    } else {
        return network_send(client, "KICK %s %s", channel, nick);
    }
}

/* Send INVITE command */
int irc_send_invite(bitchz_client_t *client, const char *nick, const char *channel) {
    if (!client || !nick || !channel) {
        return -1;
    }
    
    return network_send(client, "INVITE %s %s", nick, channel);
}

/* Send QUIT command */
int irc_send_quit(bitchz_client_t *client, const char *reason) {
    if (!client) {
        return -1;
    }
    
    if (reason && strlen(reason) > 0) {
        return network_send(client, "QUIT :%s", reason);
    } else {
        return network_send(client, "QUIT :%s", client->config.quit_message);
    }
}

/* Send PING command */
int irc_send_ping(bitchz_client_t *client, const char *target) {
    if (!client) {
        return -1;
    }
    
    if (target && strlen(target) > 0) {
        return network_send(client, "PING :%s", target);
    } else {
        return network_send(client, "PING");
    }
}

/* Send PONG command */
int irc_send_pong(bitchz_client_t *client, const char *target) {
    if (!client) {
        return -1;
    }
    
    if (target && strlen(target) > 0) {
        return network_send(client, "PONG :%s", target);
    } else {
        return network_send(client, "PONG");
    }
}

/* Send WHOIS command */
int irc_send_whois(bitchz_client_t *client, const char *nick) {
    if (!client || !nick) {
        return -1;
    }
    
    return network_send(client, "WHOIS %s", nick);
}

/* Send WHO command */
int irc_send_who(bitchz_client_t *client, const char *mask) {
    if (!client || !mask) {
        return -1;
    }
    
    return network_send(client, "WHO %s", mask);
}

/* Send LIST command */
int irc_send_list(bitchz_client_t *client) {
    if (!client) {
        return -1;
    }
    
    return network_send(client, "LIST");
}

/* Send NAMES command */
int irc_send_names(bitchz_client_t *client, const char *channel) {
    if (!client) {
        return -1;
    }
    
    if (channel && strlen(channel) > 0) {
        return network_send(client, "NAMES %s", channel);
    } else {
        return network_send(client, "NAMES");
    }
}

/* Send MOTD command */
int irc_send_motd(bitchz_client_t *client, const char *server) {
    if (!client) {
        return -1;
    }
    
    if (server && strlen(server) > 0) {
        return network_send(client, "MOTD %s", server);
    } else {
        return network_send(client, "MOTD");
    }
}

/* Parse raw IRC message */
int irc_parse_message(const char *raw, irc_message_t *msg) {
    char *ptr;
    char *token;
    char *saveptr;
    char temp[MAX_BUFFER_SIZE];
    int param_idx = 0;
    
    if (!raw || !msg) {
        return -1;
    }
    
    memset(msg, 0, sizeof(irc_message_t));
    msg->timestamp = time(NULL);
    
    /* Make a copy we can modify */
    safe_strncpy(temp, raw, sizeof(temp));
    
    ptr = temp;
    
    /* Check for prefix (starts with :) */
    if (*ptr == ':') {
        ptr++;
        token = strtok_r(ptr, " ", &saveptr);
        if (!token) {
            return -1;
        }
        safe_strncpy(msg->prefix, token, sizeof(msg->prefix));
        ptr = saveptr;
    }
    
    /* Get command */
    token = strtok_r(ptr, " ", &saveptr);
    if (!token) {
        return -1;
    }
    safe_strncpy(msg->command, token, sizeof(msg->command));
    
    /* Determine message type */
    msg->type = irc_get_message_type(msg->command);
    
    /* Parse parameters */
    ptr = saveptr;
    param_idx = 0;
    
    while (ptr && *ptr && param_idx < 10) {
        /* Skip leading spaces */
        while (*ptr == ' ') ptr++;
        
        if (*ptr == ':') {
            /* Rest of line is last parameter */
            ptr++;
            safe_strncpy(msg->params[param_idx], ptr, MESSAGE_LEN);
            msg->param_count = param_idx + 1;
            
            /* If this is PRIVMSG/NOTICE, also store in text field */
            if (msg->type == MSG_PRIVMSG || msg->type == MSG_NOTICE) {
                safe_strncpy(msg->text, ptr, MESSAGE_LEN);
            }
            break;
        } else {
            /* Get next space-delimited token */
            token = strtok_r(ptr, " ", &saveptr);
            if (!token) break;
            
            safe_strncpy(msg->params[param_idx], token, MESSAGE_LEN);
            param_idx++;
            ptr = saveptr;
        }
    }
    
    msg->param_count = param_idx;
    
    return 0;
}

/* Get message type from command */
message_type_t irc_get_message_type(const char *command) {
    if (!command) {
        return MSG_UNKNOWN;
    }
    
    if (strcmp(command, "PRIVMSG") == 0) {
        return MSG_PRIVMSG;
    } else if (strcmp(command, "NOTICE") == 0) {
        return MSG_NOTICE;
    } else if (strcmp(command, "JOIN") == 0) {
        return MSG_JOIN;
    } else if (strcmp(command, "PART") == 0) {
        return MSG_PART;
    } else if (strcmp(command, "QUIT") == 0) {
        return MSG_QUIT;
    } else if (strcmp(command, "KICK") == 0) {
        return MSG_KICK;
    } else if (strcmp(command, "MODE") == 0) {
        return MSG_MODE;
    } else if (strcmp(command, "TOPIC") == 0) {
        return MSG_TOPIC;
    } else if (strcmp(command, "INVITE") == 0) {
        return MSG_INVITE;
    } else if (strcmp(command, "KILL") == 0) {
        return MSG_KILL;
    } else if (strcmp(command, "PING") == 0) {
        return MSG_PING;
    } else if (strcmp(command, "PONG") == 0) {
        return MSG_PONG;
    } else if (strcmp(command, "ERROR") == 0) {
        return MSG_ERROR;
    }
    
    return MSG_UNKNOWN;
}
