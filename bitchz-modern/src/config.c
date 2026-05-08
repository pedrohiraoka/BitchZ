/*
 * BitchZ 2026 - Modern IRC Client
 * Configuration Functions
 */

#define _GNU_SOURCE
#include "bitchz.h"
#include <pwd.h>

/* Initialize configuration with defaults */
void config_init_defaults(config_t *config) {
    if (!config) {
        return;
    }
    
    memset(config, 0, sizeof(config_t));
    
    /* Default nickname */
    safe_strncpy(config->nickname, "BitchZ", NICK_LEN);
    safe_strncpy(config->alt_nickname, "BitchZ_", NICK_LEN);
    
    /* Default username */
    const char *user = getenv("USER");
    if (user) {
        safe_strncpy(config->username, user, USER_LEN);
    } else {
        safe_strncpy(config->username, "bitchz", USER_LEN);
    }
    
    /* Default real name */
    safe_strncpy(config->realname, "BitchZ 2026 IRC Client", MESSAGE_LEN);
    
    /* Default quit message */
    safe_strncpy(config->quit_message, 
                "BitchZ 2026 - https://github.com/bitchz/bitchz", 
                MESSAGE_LEN);
    
    /* Default settings */
    config->auto_reconnect = 1;
    config->reconnect_delay = 30;
    config->max_reconnect_attempts = 5;
    config->logging_enabled = 0;
    config->color_enabled = 1;
    config->timestamp_enabled = 1;
    config->notify_enabled = 1;
    config->auto_whois = 0;
    config->flood_protection = 1;
    config->flood_threshold = 5;
    
    /* Default log directory */
    char *home = get_home_dir();
    if (home) {
        snprintf(config->log_directory, sizeof(config->log_directory),
                "%s/.bitchz/logs", home);
    } else {
        safe_strncpy(config->log_directory, "/tmp/bitchz_logs", 
                    sizeof(config->log_directory));
    }
}

/* Load configuration from file */
int config_load(bitchz_client_t *client, const char *filename) {
    FILE *fp;
    char line[1024];
    char *key, *value;
    char expanded_path[1024];
    char *path;
    
    if (!client || !filename) {
        return -1;
    }
    
    /* Expand tilde in path */
    path = expand_tilde(filename);
    if (!path) {
        return -1;
    }
    
    safe_strncpy(expanded_path, path, sizeof(expanded_path));
    
    fp = fopen(expanded_path, "r");
    if (!fp) {
        /* File doesn't exist, use defaults */
        return -1;
    }
    
    while (fgets(line, sizeof(line), fp)) {
        /* Skip comments and empty lines */
        char *trimmed = trim_whitespace(line);
        if (trimmed[0] == '#' || trimmed[0] == '\0') {
            continue;
        }
        
        /* Parse key=value */
        key = strtok(trimmed, "=");
        value = strtok(NULL, "\n");
        
        if (!key || !value) {
            continue;
        }
        
        /* Trim whitespace from key and value */
        key = trim_whitespace(key);
        value = trim_whitespace(value);
        
        /* Remove quotes from value if present */
        size_t vlen = strlen(value);
        if (vlen >= 2 && ((value[0] == '"' && value[vlen-1] == '"') ||
                          (value[0] == '\'' && value[vlen-1] == '\''))) {
            value[vlen-1] = '\0';
            value++;
        }
        
        /* Set configuration values */
        if (strcmp(key, "nickname") == 0 || strcmp(key, "nick") == 0) {
            safe_strncpy(client->config.nickname, value, NICK_LEN);
        } else if (strcmp(key, "alt_nickname") == 0 || strcmp(key, "altnick") == 0) {
            safe_strncpy(client->config.alt_nickname, value, NICK_LEN);
        } else if (strcmp(key, "username") == 0 || strcmp(key, "user") == 0) {
            safe_strncpy(client->config.username, value, USER_LEN);
        } else if (strcmp(key, "realname") == 0) {
            safe_strncpy(client->config.realname, value, MESSAGE_LEN);
        } else if (strcmp(key, "password") == 0 || strcmp(key, "pass") == 0) {
            safe_strncpy(client->config.password, value, sizeof(client->config.password));
        } else if (strcmp(key, "quit_message") == 0) {
            safe_strncpy(client->config.quit_message, value, MESSAGE_LEN);
        } else if (strcmp(key, "auto_reconnect") == 0) {
            client->config.auto_reconnect = atoi(value);
        } else if (strcmp(key, "reconnect_delay") == 0) {
            client->config.reconnect_delay = atoi(value);
        } else if (strcmp(key, "max_reconnect_attempts") == 0) {
            client->config.max_reconnect_attempts = atoi(value);
        } else if (strcmp(key, "logging_enabled") == 0 || strcmp(key, "logging") == 0) {
            client->config.logging_enabled = atoi(value);
        } else if (strcmp(key, "log_directory") == 0) {
            safe_strncpy(client->config.log_directory, value, 
                        sizeof(client->config.log_directory));
        } else if (strcmp(key, "color_enabled") == 0 || strcmp(key, "color") == 0) {
            client->config.color_enabled = atoi(value);
        } else if (strcmp(key, "timestamp_enabled") == 0 || strcmp(key, "timestamp") == 0) {
            client->config.timestamp_enabled = atoi(value);
        } else if (strcmp(key, "notify_enabled") == 0 || strcmp(key, "notify") == 0) {
            client->config.notify_enabled = atoi(value);
        } else if (strcmp(key, "auto_whois") == 0) {
            client->config.auto_whois = atoi(value);
        } else if (strcmp(key, "flood_protection") == 0) {
            client->config.flood_protection = atoi(value);
        } else if (strcmp(key, "flood_threshold") == 0) {
            client->config.flood_threshold = atoi(value);
        } else if (strcmp(key, "server") == 0) {
            /* Store for later use */
        } else if (strcmp(key, "port") == 0) {
            /* Store for later use */
        } else if (strcmp(key, "ssl") == 0) {
            /* Store for later use */
        }
    }
    
    fclose(fp);
    
    return 0;
}

/* Save configuration to file */
int config_save(bitchz_client_t *client, const char *filename) {
    FILE *fp;
    char expanded_path[1024];
    char *path;
    
    if (!client || !filename) {
        return -1;
    }
    
    /* Expand tilde in path */
    path = expand_tilde(filename);
    if (!path) {
        return -1;
    }
    
    safe_strncpy(expanded_path, path, sizeof(expanded_path));
    
    fp = fopen(expanded_path, "w");
    if (!fp) {
        return -1;
    }
    
    /* Write header */
    fprintf(fp, "# BitchZ 2026 Configuration File\n");
    fprintf(fp, "# Generated on %s", get_timestamp());
    fprintf(fp, "\n\n");
    
    /* Write user settings */
    fprintf(fp, "# User Settings\n");
    fprintf(fp, "nickname = %s\n", client->config.nickname);
    fprintf(fp, "alt_nickname = %s\n", client->config.alt_nickname);
    fprintf(fp, "username = %s\n", client->config.username);
    fprintf(fp, "realname = %s\n", client->config.realname);
    fprintf(fp, "quit_message = %s\n", client->config.quit_message);
    fprintf(fp, "\n");
    
    /* Write connection settings */
    fprintf(fp, "# Connection Settings\n");
    fprintf(fp, "auto_reconnect = %d\n", client->config.auto_reconnect);
    fprintf(fp, "reconnect_delay = %d\n", client->config.reconnect_delay);
    fprintf(fp, "max_reconnect_attempts = %d\n", client->config.max_reconnect_attempts);
    fprintf(fp, "\n");
    
    /* Write display settings */
    fprintf(fp, "# Display Settings\n");
    fprintf(fp, "color_enabled = %d\n", client->config.color_enabled);
    fprintf(fp, "timestamp_enabled = %d\n", client->config.timestamp_enabled);
    fprintf(fp, "notify_enabled = %d\n", client->config.notify_enabled);
    fprintf(fp, "\n");
    
    /* Write logging settings */
    fprintf(fp, "# Logging Settings\n");
    fprintf(fp, "logging_enabled = %d\n", client->config.logging_enabled);
    fprintf(fp, "log_directory = %s\n", client->config.log_directory);
    fprintf(fp, "\n");
    
    /* Write advanced settings */
    fprintf(fp, "# Advanced Settings\n");
    fprintf(fp, "auto_whois = %d\n", client->config.auto_whois);
    fprintf(fp, "flood_protection = %d\n", client->config.flood_protection);
    fprintf(fp, "flood_threshold = %d\n", client->config.flood_threshold);
    
    fclose(fp);
    
    return 0;
}

/* Get configuration value as string */
const char *config_get_string(config_t *config, const char *key) {
    if (!config || !key) {
        return NULL;
    }
    
    if (strcmp(key, "nickname") == 0) {
        return config->nickname;
    } else if (strcmp(key, "alt_nickname") == 0) {
        return config->alt_nickname;
    } else if (strcmp(key, "username") == 0) {
        return config->username;
    } else if (strcmp(key, "realname") == 0) {
        return config->realname;
    } else if (strcmp(key, "quit_message") == 0) {
        return config->quit_message;
    } else if (strcmp(key, "log_directory") == 0) {
        return config->log_directory;
    }
    
    return NULL;
}

/* Get configuration value as integer */
int config_get_int(config_t *config, const char *key) {
    if (!config || !key) {
        return 0;
    }
    
    if (strcmp(key, "auto_reconnect") == 0) {
        return config->auto_reconnect;
    } else if (strcmp(key, "reconnect_delay") == 0) {
        return config->reconnect_delay;
    } else if (strcmp(key, "max_reconnect_attempts") == 0) {
        return config->max_reconnect_attempts;
    } else if (strcmp(key, "logging_enabled") == 0) {
        return config->logging_enabled;
    } else if (strcmp(key, "color_enabled") == 0) {
        return config->color_enabled;
    } else if (strcmp(key, "timestamp_enabled") == 0) {
        return config->timestamp_enabled;
    } else if (strcmp(key, "notify_enabled") == 0) {
        return config->notify_enabled;
    } else if (strcmp(key, "auto_whois") == 0) {
        return config->auto_whois;
    } else if (strcmp(key, "flood_protection") == 0) {
        return config->flood_protection;
    } else if (strcmp(key, "flood_threshold") == 0) {
        return config->flood_threshold;
    }
    
    return 0;
}

/* Set configuration value */
int config_set(config_t *config, const char *key, const char *value) {
    if (!config || !key || !value) {
        return -1;
    }
    
    if (strcmp(key, "nickname") == 0) {
        safe_strncpy(config->nickname, value, NICK_LEN);
    } else if (strcmp(key, "alt_nickname") == 0) {
        safe_strncpy(config->alt_nickname, value, NICK_LEN);
    } else if (strcmp(key, "username") == 0) {
        safe_strncpy(config->username, value, USER_LEN);
    } else if (strcmp(key, "realname") == 0) {
        safe_strncpy(config->realname, value, MESSAGE_LEN);
    } else if (strcmp(key, "quit_message") == 0) {
        safe_strncpy(config->quit_message, value, MESSAGE_LEN);
    } else if (strcmp(key, "auto_reconnect") == 0) {
        config->auto_reconnect = atoi(value);
    } else if (strcmp(key, "reconnect_delay") == 0) {
        config->reconnect_delay = atoi(value);
    } else if (strcmp(key, "color_enabled") == 0) {
        config->color_enabled = atoi(value);
    } else if (strcmp(key, "timestamp_enabled") == 0) {
        config->timestamp_enabled = atoi(value);
    } else if (strcmp(key, "logging_enabled") == 0) {
        config->logging_enabled = atoi(value);
    }
    
    return 0;
}
