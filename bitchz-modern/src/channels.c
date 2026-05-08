/*
 * BitchZ 2026 - Modern IRC Client
 * Channel Management Functions
 */

#define _GNU_SOURCE
#include "bitchz.h"

/* Create a new channel */
channel_t *channel_create(const char *name) {
    channel_t *channel;
    
    if (!name) {
        return NULL;
    }
    
    channel = malloc(sizeof(channel_t));
    if (!channel) {
        return NULL;
    }
    
    memset(channel, 0, sizeof(channel_t));
    safe_strncpy(channel->name, name, CHANNEL_LEN);
    channel->users_count = 0;
    channel->users = NULL;
    channel->modes = 0;
    channel->next = NULL;
    
    return channel;
}

/* Destroy a channel and free resources */
void channel_destroy(channel_t *channel) {
    if (!channel) {
        return;
    }
    
    /* Free users array */
    if (channel->users) {
        for (int i = 0; i < channel->users_count; i++) {
            if (channel->users[i]) {
                free(channel->users[i]);
            }
        }
        free(channel->users);
    }
    
    free(channel);
}

/* Find a channel by name */
channel_t *channel_find(bitchz_client_t *client, const char *name) {
    channel_t *current;
    
    if (!client || !name) {
        return NULL;
    }
    
    current = client->channels;
    while (current) {
        if (strcasecmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

/* Add a user to a channel */
int channel_add_user(channel_t *channel, const char *nick) {
    char **new_users;
    
    if (!channel || !nick) {
        return -1;
    }
    
    /* Check if user already exists */
    for (int i = 0; i < channel->users_count; i++) {
        if (channel->users[i] && strcmp(channel->users[i], nick) == 0) {
            return 0; /* Already exists */
        }
    }
    
    /* Reallocate users array */
    new_users = realloc(channel->users, 
                       (channel->users_count + 1) * sizeof(char *));
    if (!new_users) {
        return -1;
    }
    
    channel->users = new_users;
    
    /* Add new user */
    channel->users[channel->users_count] = strdup(nick);
    if (!channel->users[channel->users_count]) {
        return -1;
    }
    
    channel->users_count++;
    
    return 0;
}

/* Remove a user from a channel */
int channel_remove_user(channel_t *channel, const char *nick) {
    if (!channel || !nick) {
        return -1;
    }
    
    for (int i = 0; i < channel->users_count; i++) {
        if (channel->users[i] && strcmp(channel->users[i], nick) == 0) {
            /* Free the user string */
            free(channel->users[i]);
            
            /* Shift remaining users */
            for (int j = i; j < channel->users_count - 1; j++) {
                channel->users[j] = channel->users[j + 1];
            }
            
            channel->users_count--;
            
            /* Reallocate to smaller size */
            if (channel->users_count > 0) {
                char **new_users = realloc(channel->users,
                                          channel->users_count * sizeof(char *));
                if (new_users) {
                    channel->users = new_users;
                }
            } else {
                free(channel->users);
                channel->users = NULL;
            }
            
            return 0;
        }
    }
    
    return -1; /* User not found */
}

/* List all channels */
void channel_list(bitchz_client_t *client) {
    channel_t *current;
    int count = 0;
    
    if (!client) {
        return;
    }
    
    printf("\nJoined channels:\n");
    
    current = client->channels;
    while (current) {
        printf("  %s[%d]%s %s (%d users)", 
               COLOR_GREEN, count + 1, COLOR_RESET,
               current->name, current->users_count);
        
        if (strlen(current->topic) > 0) {
            printf(" - %s", current->topic);
        }
        
        printf("\n");
        
        current = current->next;
        count++;
    }
    
    if (count == 0) {
        printf("  (none)\n");
    }
    
    printf("\n");
}

/* Add channel to client's channel list */
int channel_add_to_client(bitchz_client_t *client, const char *name) {
    channel_t *channel, *current;
    
    if (!client || !name) {
        return -1;
    }
    
    /* Check if already in list */
    if (channel_find(client, name)) {
        return 0;
    }
    
    /* Create new channel */
    channel = channel_create(name);
    if (!channel) {
        return -1;
    }
    
    /* Add to end of list */
    if (!client->channels) {
        client->channels = channel;
    } else {
        current = client->channels;
        while (current->next) {
            current = current->next;
        }
        current->next = channel;
    }
    
    return 0;
}

/* Remove channel from client's channel list */
int channel_remove_from_client(bitchz_client_t *client, const char *name) {
    channel_t *current, *prev;
    
    if (!client || !name) {
        return -1;
    }
    
    current = client->channels;
    prev = NULL;
    
    while (current) {
        if (strcasecmp(current->name, name) == 0) {
            if (prev) {
                prev->next = current->next;
            } else {
                client->channels = current->next;
            }
            
            channel_destroy(current);
            return 0;
        }
        
        prev = current;
        current = current->next;
    }
    
    return -1; /* Channel not found */
}

/* Get channel user by index */
char *channel_get_user(channel_t *channel, int index) {
    if (!channel || index < 0 || index >= channel->users_count) {
        return NULL;
    }
    
    return channel->users[index];
}

/* Check if user is in channel */
int channel_has_user(channel_t *channel, const char *nick) {
    if (!channel || !nick) {
        return 0;
    }
    
    for (int i = 0; i < channel->users_count; i++) {
        if (channel->users[i] && strcmp(channel->users[i], nick) == 0) {
            return 1;
        }
    }
    
    return 0;
}

/* Set channel topic */
int channel_set_topic(channel_t *channel, const char *topic) {
    if (!channel) {
        return -1;
    }
    
    if (topic) {
        safe_strncpy(channel->topic, topic, MESSAGE_LEN);
    } else {
        channel->topic[0] = '\0';
    }
    
    return 0;
}

/* Get channel mode string */
void channel_mode_string(int modes, char *buffer, size_t size) {
    char *ptr = buffer;
    size_t remaining = size;
    
    buffer[0] = '\0';
    
    if (modes & 0x01 && remaining > 1) { *ptr++ = 'i'; remaining--; }
    if (modes & 0x02 && remaining > 1) { *ptr++ = 't'; remaining--; }
    if (modes & 0x04 && remaining > 1) { *ptr++ = 'm'; remaining--; }
    if (modes & 0x08 && remaining > 1) { *ptr++ = 'n'; remaining--; }
    if (modes & 0x10 && remaining > 1) { *ptr++ = 's'; remaining--; }
    if (modes & 0x20 && remaining > 1) { *ptr++ = 'p'; remaining--; }
    if (modes & 0x40 && remaining > 1) { *ptr++ = 'k'; remaining--; }
    if (modes & 0x80 && remaining > 1) { *ptr++ = 'l'; remaining--; }
    
    *ptr = '\0';
}
