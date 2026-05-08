/*
 * BitchZ 2026 - Modern IRC Client
 * Output Functions
 */

#include "bitchz.h"

/* Output a general message */
void output_message(bitchz_client_t *client, const char *format, ...) {
    va_list args;
    char buffer[MAX_BUFFER_SIZE];
    
    if (!client || !format) {
        return;
    }
    
    /* Add timestamp if enabled */
    if (client->config.timestamp_enabled) {
        printf("%s", get_timestamp());
    }
    
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    printf("%s\n", buffer);
    fflush(stdout);
}

/* Output an error message */
void output_error(bitchz_client_t *client, const char *format, ...) {
    va_list args;
    char buffer[MAX_BUFFER_SIZE];
    
    if (!client || !format) {
        return;
    }
    
    /* Add timestamp if enabled */
    if (client->config.timestamp_enabled) {
        printf("%s", get_timestamp());
    }
    
    printf("%s[ERROR]%s ", COLOR_RED, COLOR_RESET);
    
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    printf("%s\n", buffer);
    fflush(stdout);
}

/* Output a server message */
void output_server(bitchz_client_t *client, const char *format, ...) {
    va_list args;
    char buffer[MAX_BUFFER_SIZE];
    
    if (!client || !format) {
        return;
    }
    
    /* Add timestamp if enabled */
    if (client->config.timestamp_enabled) {
        printf("%s", get_timestamp());
    }
    
    printf("%s[SERVER]%s ", COLOR_BLUE, COLOR_RESET);
    
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    printf("%s\n", buffer);
    fflush(stdout);
}

/* Output a channel message */
void output_channel(bitchz_client_t *client, const char *channel, 
                    const char *nick, const char *message) {
    char buffer[MAX_BUFFER_SIZE];
    
    if (!client || !channel || !nick || !message) {
        return;
    }
    
    /* Add timestamp if enabled */
    if (client->config.timestamp_enabled) {
        printf("%s", get_timestamp());
    }
    
    if (client->config.color_enabled) {
        snprintf(buffer, sizeof(buffer), 
                "%s[%s]%s %s%s%s: %s",
                COLOR_GREEN, channel, COLOR_RESET,
                COLOR_BOLD, nick, COLOR_RESET, message);
    } else {
        snprintf(buffer, sizeof(buffer), "[%s] %s: %s", channel, nick, message);
    }
    
    printf("%s\n", buffer);
    fflush(stdout);
    
    /* Log message if logging is enabled */
    if (client->config.logging_enabled) {
        logging_message(client, channel, message);
    }
}

/* Output an action message (/me) */
void output_action(bitchz_client_t *client, const char *channel, 
                   const char *nick, const char *action) {
    char buffer[MAX_BUFFER_SIZE];
    
    if (!client || !channel || !nick || !action) {
        return;
    }
    
    /* Add timestamp if enabled */
    if (client->config.timestamp_enabled) {
        printf("%s", get_timestamp());
    }
    
    if (client->config.color_enabled) {
        snprintf(buffer, sizeof(buffer), 
                "%s[%s]%s %s* %s %s%s",
                COLOR_GREEN, channel, COLOR_RESET,
                COLOR_CYAN, nick, action, COLOR_RESET);
    } else {
        snprintf(buffer, sizeof(buffer), "[%s] * %s %s", channel, nick, action);
    }
    
    printf("%s\n", buffer);
    fflush(stdout);
}

/* Output a join message */
void output_join(bitchz_client_t *client, const char *channel, const char *nick) {
    char buffer[MAX_BUFFER_SIZE];
    
    if (!client || !channel || !nick) {
        return;
    }
    
    /* Add timestamp if enabled */
    if (client->config.timestamp_enabled) {
        printf("%s", get_timestamp());
    }
    
    if (client->config.color_enabled) {
        snprintf(buffer, sizeof(buffer), 
                "%s[%s]%s %s-->| %s%s has joined %s",
                COLOR_GREEN, channel, COLOR_RESET,
                COLOR_GREEN, nick, COLOR_RESET, channel);
    } else {
        snprintf(buffer, sizeof(buffer), "[%s] -->| %s has joined %s", 
                channel, nick, channel);
    }
    
    printf("%s\n", buffer);
    fflush(stdout);
}

/* Output a part message */
void output_part(bitchz_client_t *client, const char *channel, 
                 const char *nick, const char *reason) {
    char buffer[MAX_BUFFER_SIZE];
    
    if (!client || !channel || !nick) {
        return;
    }
    
    /* Add timestamp if enabled */
    if (client->config.timestamp_enabled) {
        printf("%s", get_timestamp());
    }
    
    if (client->config.color_enabled) {
        if (reason && strlen(reason) > 0) {
            snprintf(buffer, sizeof(buffer), 
                    "%s[%s]%s %s<--| %s%s has left %s (%s)%s",
                    COLOR_GREEN, channel, COLOR_RESET,
                    COLOR_YELLOW, nick, COLOR_RESET, channel, reason, COLOR_RESET);
        } else {
            snprintf(buffer, sizeof(buffer), 
                    "%s[%s]%s %s<--| %s%s has left %s",
                    COLOR_GREEN, channel, COLOR_RESET,
                    COLOR_YELLOW, nick, COLOR_RESET, channel);
        }
    } else {
        if (reason && strlen(reason) > 0) {
            snprintf(buffer, sizeof(buffer), "[%s] <--| %s has left %s (%s)", 
                    channel, nick, channel, reason);
        } else {
            snprintf(buffer, sizeof(buffer), "[%s] <--| %s has left %s", 
                    channel, nick, channel);
        }
    }
    
    printf("%s\n", buffer);
    fflush(stdout);
}

/* Output a quit message */
void output_quit(bitchz_client_t *client, const char *nick, const char *reason) {
    char buffer[MAX_BUFFER_SIZE];
    
    if (!client || !nick) {
        return;
    }
    
    /* Add timestamp if enabled */
    if (client->config.timestamp_enabled) {
        printf("%s", get_timestamp());
    }
    
    if (client->config.color_enabled) {
        if (reason && strlen(reason) > 0) {
            snprintf(buffer, sizeof(buffer), 
                    "%s[QUIT]%s %s<--| %s%s has quit (%s)%s",
                    COLOR_RED, COLOR_RESET,
                    COLOR_RED, nick, COLOR_RESET, reason, COLOR_RESET);
        } else {
            snprintf(buffer, sizeof(buffer), 
                    "%s[QUIT]%s %s<--| %s%s has quit",
                    COLOR_RED, COLOR_RESET,
                    COLOR_RED, nick, COLOR_RESET);
        }
    } else {
        if (reason && strlen(reason) > 0) {
            snprintf(buffer, sizeof(buffer), "[QUIT] <--| %s has quit (%s)", 
                    nick, reason);
        } else {
            snprintf(buffer, sizeof(buffer), "[QUIT] <--| %s has quit", nick);
        }
    }
    
    printf("%s\n", buffer);
    fflush(stdout);
}
