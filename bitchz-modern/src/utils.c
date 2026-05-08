/*
 * BitchZ 2026 - Modern IRC Client
 * Utility Functions
 */

#define _GNU_SOURCE
#include "bitchz.h"
#include <pwd.h>

/* Strip ANSI color codes from string */
char *strip_color_codes(const char *str) {
    static char result[MAX_BUFFER_SIZE];
    const char *p = str;
    char *q = result;
    
    if (!str) {
        return NULL;
    }
    
    while (*p && (q - result) < (int)(sizeof(result) - 1)) {
        if (*p == '\033' && *(p+1) == '[') {
            /* Skip ANSI escape sequence */
            p += 2;
            while (*p && *p != 'm') {
                p++;
            }
            if (*p == 'm') {
                p++;
            }
        } else {
            *q++ = *p++;
        }
    }
    *q = '\0';
    
    return result;
}

/* Get current timestamp string */
char *get_timestamp(void) {
    static char buffer[32];
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    
    strftime(buffer, sizeof(buffer), "[%H:%M:%S] ", tm_info);
    
    return buffer;
}

/* Validate nickname */
int is_valid_nick(const char *nick) {
    size_t len;
    size_t i;
    
    if (!nick) {
        return 0;
    }
    
    len = strlen(nick);
    
    /* Nickname must be 1-31 characters */
    if (len == 0 || len >= NICK_LEN) {
        return 0;
    }
    
    /* First character must be letter or special chars */
    if (!isalpha((unsigned char)nick[0]) && 
        nick[0] != '_' && nick[0] != '-' && nick[0] != '[' && 
        nick[0] != ']' && nick[0] != '\\' && nick[0] != '`' &&
        nick[0] != '^' && nick[0] != '{' && nick[0] != '}') {
        return 0;
    }
    
    /* Rest can be alphanumeric or special chars */
    for (i = 1; i < len; i++) {
        if (!isalnum((unsigned char)nick[i]) && 
            nick[i] != '_' && nick[i] != '-' && nick[i] != '[' &&
            nick[i] != ']' && nick[i] != '\\' && nick[i] != '`' &&
            nick[i] != '^' && nick[i] != '{' && nick[i] != '}' &&
            nick[i] != '|') {
            return 0;
        }
    }
    
    return 1;
}

/* Validate channel name */
int is_valid_channel(const char *channel) {
    size_t len;
    
    if (!channel) {
        return 0;
    }
    
    len = strlen(channel);
    
    /* Channel must be at least 2 characters (#X) */
    if (len < 2) {
        return 0;
    }
    
    /* Must start with #, &, +, or ! */
    if (channel[0] != '#' && channel[0] != '&' && 
        channel[0] != '+' && channel[0] != '!') {
        return 0;
    }
    
    /* Check for invalid characters (space, comma, bell) */
    for (size_t i = 0; i < len; i++) {
        if (channel[i] == ' ' || channel[i] == ',' || channel[i] == 7) {
            return 0;
        }
    }
    
    return 1;
}

/* Safe string copy with null termination */
void safe_strncpy(char *dest, const char *src, size_t size) {
    if (!dest || !src || size == 0) {
        return;
    }
    
    strncpy(dest, src, size - 1);
    dest[size - 1] = '\0';
}

/* Convert string to lowercase */
void str_to_lower(char *str) {
    if (!str) {
        return;
    }
    
    while (*str) {
        *str = tolower((unsigned char)*str);
        str++;
    }
}

/* Convert string to uppercase */
void str_to_upper(char *str) {
    if (!str) {
        return;
    }
    
    while (*str) {
        *str = toupper((unsigned char)*str);
        str++;
    }
}

/* Trim whitespace from string */
char *trim_whitespace(char *str) {
    char *end;
    
    if (!str) {
        return NULL;
    }
    
    /* Trim leading space */
    while (isspace((unsigned char)*str)) {
        str++;
    }
    
    if (*str == 0) {
        return str;
    }
    
    /* Trim trailing space */
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) {
        end--;
    }
    
    /* Write new null terminator */
    *(end + 1) = '\0';
    
    return str;
}

/* Check if string starts with prefix */
int starts_with(const char *str, const char *prefix) {
    if (!str || !prefix) {
        return 0;
    }
    
    size_t prefix_len = strlen(prefix);
    if (strlen(str) < prefix_len) {
        return 0;
    }
    
    return strncmp(str, prefix, prefix_len) == 0;
}

/* Check if string ends with suffix */
int ends_with(const char *str, const char *suffix) {
    size_t str_len;
    size_t suffix_len;
    
    if (!str || !suffix) {
        return 0;
    }
    
    str_len = strlen(str);
    suffix_len = strlen(suffix);
    
    if (str_len < suffix_len) {
        return 0;
    }
    
    return strcmp(str + str_len - suffix_len, suffix) == 0;
}

/* Escape special characters in string */
char *escape_string(const char *str) {
    static char result[MAX_BUFFER_SIZE];
    const char *p = str;
    char *q = result;
    
    if (!str) {
        return NULL;
    }
    
    while (*p && (q - result) < (int)(sizeof(result) - 2)) {
        switch (*p) {
            case '\\':
                *q++ = '\\';
                *q++ = '\\';
                break;
            case '\n':
                *q++ = '\\';
                *q++ = 'n';
                break;
            case '\r':
                *q++ = '\\';
                *q++ = 'r';
                break;
            case '\t':
                *q++ = '\\';
                *q++ = 't';
                break;
            default:
                *q++ = *p;
                break;
        }
        p++;
    }
    *q = '\0';
    
    return result;
}

/* Generate random string */
char *random_string(char *buffer, size_t size) {
    static const char charset[] = 
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    size_t charset_len = sizeof(charset) - 1;
    
    if (!buffer || size < 2) {
        return NULL;
    }
    
    for (size_t i = 0; i < size - 1; i++) {
        buffer[i] = charset[rand() % charset_len];
    }
    buffer[size - 1] = '\0';
    
    return buffer;
}

/* Get home directory path */
char *get_home_dir(void) {
    static char home[512];
    const char *home_env = getenv("HOME");
    
    if (home_env) {
        safe_strncpy(home, home_env, sizeof(home));
        return home;
    }
    
    /* Fallback to passwd entry */
    struct passwd *pw = getpwuid(getuid());
    if (pw && pw->pw_dir) {
        safe_strncpy(home, pw->pw_dir, sizeof(home));
        return home;
    }
    
    return NULL;
}

/* Expand tilde in path */
char *expand_tilde(const char *path) {
    static char expanded[1024];
    
    if (!path) {
        return NULL;
    }
    
    if (path[0] == '~') {
        if (path[1] == '/' || path[1] == '\0') {
            char *home = get_home_dir();
            if (home) {
                snprintf(expanded, sizeof(expanded), "%s%s", home, path + 1);
                return expanded;
            }
        }
        /* TODO: Handle ~username */
    }
    
    safe_strncpy(expanded, path, sizeof(expanded));
    return expanded;
}
