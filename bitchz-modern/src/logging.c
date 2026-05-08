/*
 * BitchZ 2026 - Modern IRC Client
 * Logging Functions
 */

#define _GNU_SOURCE
#include "bitchz.h"
#include <sys/stat.h>

static FILE *g_log_file = NULL;
static char g_current_channel[CHANNEL_LEN] = "";

/* Initialize logging */
int logging_init(bitchz_client_t *client) {
    char log_path[512];
    char date_str[32];
    time_t now;
    struct tm *tm_info;
    
    if (!client) {
        return -1;
    }
    
    /* Close existing log file if open */
    if (g_log_file) {
        fclose(g_log_file);
        g_log_file = NULL;
    }
    
    /* Create log directory if it doesn't exist */
    char *log_dir = expand_tilde(client->config.log_directory);
    if (log_dir) {
        mkdir(log_dir, 0755);
    }
    
    /* Generate log filename with date */
    now = time(NULL);
    tm_info = localtime(&now);
    strftime(date_str, sizeof(date_str), "%Y-%m-%d", tm_info);
    
    snprintf(log_path, sizeof(log_path), "%s/bitchz-%s.log", 
             log_dir ? log_dir : "/tmp", date_str);
    
    /* Open log file in append mode */
    g_log_file = fopen(log_path, "a");
    if (!g_log_file) {
        output_error(client, "Failed to open log file: %s", log_path);
        return -1;
    }
    
    /* Write session start */
    fprintf(g_log_file, "\n");
    fprintf(g_log_file, "========================================\n");
    fprintf(g_log_file, "BitchZ Session Started: %s", ctime(&now));
    fprintf(g_log_file, "Nickname: %s\n", client->config.nickname);
    fprintf(g_log_file, "Server: %s:%d\n", client->server.hostname, client->server.port);
    fprintf(g_log_file, "========================================\n");
    fflush(g_log_file);
    
    return 0;
}

/* Log a message */
void logging_message(bitchz_client_t *client __attribute__((unused)), const char *channel, const char *message) {
    time_t now;
    struct tm *tm_info;
    char timestamp[32];
    
    if (!g_log_file || !channel || !message) {
        return;
    }
    
    /* Get current timestamp */
    now = time(NULL);
    tm_info = localtime(&now);
    strftime(timestamp, sizeof(timestamp), "%H:%M:%S", tm_info);
    
    /* Track current channel */
    if (strcmp(channel, g_current_channel) != 0) {
        fprintf(g_log_file, "\n--- Channel: %s ---\n", channel);
        safe_strncpy(g_current_channel, channel, CHANNEL_LEN);
    }
    
    /* Strip color codes from message */
    char *clean_msg = strip_color_codes(message);
    
    /* Write log entry */
    fprintf(g_log_file, "[%s] %s\n", timestamp, clean_msg);
    fflush(g_log_file);
}

/* Log a join event */
void logging_join(bitchz_client_t *client __attribute__((unused)), const char *channel, const char *nick) {
    time_t now;
    char timestamp[32];
    
    if (!g_log_file || !channel || !nick) {
        return;
    }
    
    now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%H:%M:%S", localtime(&now));
    
    fprintf(g_log_file, "[%s] *** %s has joined %s\n", timestamp, nick, channel);
    fflush(g_log_file);
}

/* Log a part event */
void logging_part(bitchz_client_t *client __attribute__((unused)), const char *channel, 
                  const char *nick, const char *reason) {
    time_t now;
    char timestamp[32];
    
    if (!g_log_file || !channel || !nick) {
        return;
    }
    
    now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%H:%M:%S", localtime(&now));
    
    if (reason && strlen(reason) > 0) {
        fprintf(g_log_file, "[%s] *** %s has left %s (%s)\n", 
                timestamp, nick, channel, reason);
    } else {
        fprintf(g_log_file, "[%s] *** %s has left %s\n", timestamp, nick, channel);
    }
    fflush(g_log_file);
}

/* Log a quit event */
void logging_quit(bitchz_client_t *client __attribute__((unused)), const char *nick, const char *reason) {
    time_t now;
    char timestamp[32];
    
    if (!g_log_file || !nick) {
        return;
    }
    
    now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%H:%M:%S", localtime(&now));
    
    if (reason && strlen(reason) > 0) {
        fprintf(g_log_file, "[%s] *** %s has quit (%s)\n", timestamp, nick, reason);
    } else {
        fprintf(g_log_file, "[%s] *** %s has quit\n", timestamp, nick);
    }
    fflush(g_log_file);
}

/* Log a topic change */
void logging_topic(bitchz_client_t *client __attribute__((unused)), const char *channel, 
                   const char *nick, const char *topic) {
    time_t now;
    char timestamp[32];
    
    if (!g_log_file || !channel || !nick) {
        return;
    }
    
    now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%H:%M:%S", localtime(&now));
    
    if (topic && strlen(topic) > 0) {
        fprintf(g_log_file, "[%s] *** %s changed topic for %s: %s\n", 
                timestamp, nick, channel, topic);
    } else {
        fprintf(g_log_file, "[%s] *** %s cleared topic for %s\n", 
                timestamp, nick, channel);
    }
    fflush(g_log_file);
}

/* Log a nickname change */
void logging_nick_change(bitchz_client_t *client __attribute__((unused)), const char *old_nick, 
                         const char *new_nick) {
    time_t now;
    char timestamp[32];
    
    if (!g_log_file || !old_nick || !new_nick) {
        return;
    }
    
    now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%H:%M:%S", localtime(&now));
    
    fprintf(g_log_file, "[%s] *** %s is now known as %s\n", 
            timestamp, old_nick, new_nick);
    fflush(g_log_file);
}

/* Log a mode change */
void logging_mode(bitchz_client_t *client __attribute__((unused)), const char *channel, 
                  const char *nick, const char *modes) {
    time_t now;
    char timestamp[32];
    
    if (!g_log_file || !channel || !nick || !modes) {
        return;
    }
    
    now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%H:%M:%S", localtime(&now));
    
    fprintf(g_log_file, "[%s] *** %s set mode %s on %s\n", 
            timestamp, nick, modes, channel);
    fflush(g_log_file);
}

/* Log an error */
void logging_error(bitchz_client_t *client __attribute__((unused)), const char *error) {
    time_t now;
    char timestamp[32];
    
    if (!g_log_file || !error) {
        return;
    }
    
    now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%H:%M:%S", localtime(&now));
    
    fprintf(g_log_file, "[%s] [ERROR] %s\n", timestamp, error);
    fflush(g_log_file);
}

/* Close logging */
void logging_close(bitchz_client_t *client __attribute__((unused))) {
    if (!g_log_file) {
        return;
    }
    
    /* Write session end */
    time_t now = time(NULL);
    fprintf(g_log_file, "\n");
    fprintf(g_log_file, "========================================\n");
    fprintf(g_log_file, "BitchZ Session Ended: %s", ctime(&now));
    fprintf(g_log_file, "========================================\n");
    
    fclose(g_log_file);
    g_log_file = NULL;
    g_current_channel[0] = '\0';
}

/* Rotate log files */
int logging_rotate(bitchz_client_t *client) {
    char old_path[512];
    char new_path[512];
    char date_str[32];
    time_t now;
    struct tm *tm_info;
    
    if (!client) {
        return -1;
    }
    
    /* Close current log */
    logging_close(client);
    
    /* Generate new filename with timestamp */
    now = time(NULL);
    tm_info = localtime(&now);
    strftime(date_str, sizeof(date_str), "%Y-%m-%d_%H%M%S", tm_info);
    
    char *log_dir = expand_tilde(client->config.log_directory);
    snprintf(old_path, sizeof(old_path), "%s/bitchz.log", 
             log_dir ? log_dir : "/tmp");
    snprintf(new_path, sizeof(new_path), "%s/bitchz-%s.log", 
             log_dir ? log_dir : "/tmp", date_str);
    
    /* Rename current log */
    rename(old_path, new_path);
    
    /* Reinitialize logging */
    return logging_init(client);
}

/* Set current logging channel */
void logging_set_channel(const char *channel) {
    if (channel) {
        safe_strncpy(g_current_channel, channel, CHANNEL_LEN);
    } else {
        g_current_channel[0] = '\0';
    }
}

/* Get current logging channel */
const char *logging_get_channel(void) {
    if (strlen(g_current_channel) > 0) {
        return g_current_channel;
    }
    return NULL;
}

/* Check if logging is active */
int logging_is_active(void) {
    return (g_log_file != NULL);
}

/* Flush log buffer */
void logging_flush(void) {
    if (g_log_file) {
        fflush(g_log_file);
    }
}
