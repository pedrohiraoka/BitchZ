/*
 * BitchZ 2026 - Modern IRC Client
 * Copyright (C) 2026 BitchZ Development Team
 * 
 * Based on BitchX 1.2.1 (C) 1997-2002 Primary Data, Inc.
 * 
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef BITCHZ_H
#define BITCHZ_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>
#include <time.h>
#include <signal.h>
#include <fcntl.h>
#include <termios.h>
#include <ctype.h>
#include <stdarg.h>

#ifdef HAVE_OPENSSL
#include <openssl/ssl.h>
#include <openssl/err.h>
#endif

/* Version Information */
#define BITCHZ_VERSION "2026.1.0"
#define BITCHZ_NAME "BitchZ"
#define BITCHZ_CODENAME "Phoenix"

/* Buffer Sizes */
#define MAX_BUFFER_SIZE 4096
#define NICK_LEN 32
#define USER_LEN 32
#define HOST_LEN 256
#define CHANNEL_LEN 256
#define MESSAGE_LEN 512

/* Color Codes */
#define COLOR_RESET "\033[0m"
#define COLOR_BOLD "\033[1m"
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN "\033[36m"
#define COLOR_WHITE "\033[37m"

/* Server Response Codes */
#define RPL_WELCOME 1
#define RPL_YOURHOST 2
#define RPL_CREATED 3
#define RPL_MYINFO 4
#define RPL_ISUPPORT 5

/* Error Codes */
#define ERR_NOSUCHNICK 401
#define ERR_NOSUCHCHANNEL 403
#define ERR_CANNOTSENDTOCHAN 404
#define ERR_NOTEXTTOSEND 412
#define ERR_UNKNOWNCOMMAND 421
#define ERR_NICKNAMEINUSE 433
#define ERR_ERRONEUSNICKNAME 432

/* Connection States */
typedef enum {
    STATE_DISCONNECTED = 0,
    STATE_CONNECTING,
    STATE_CONNECTED,
    STATE_AUTHENTICATED,
    STATE_RECONNECTING
} connection_state_t;

/* Message Types */
typedef enum {
    MSG_PRIVMSG = 0,
    MSG_NOTICE,
    MSG_JOIN,
    MSG_PART,
    MSG_QUIT,
    MSG_KICK,
    MSG_MODE,
    MSG_TOPIC,
    MSG_INVITE,
    MSG_KILL,
    MSG_PING,
    MSG_PONG,
    MSG_ERROR,
    MSG_UNKNOWN
} message_type_t;

/* IRC Message Structure */
typedef struct {
    char prefix[NICK_LEN + HOST_LEN + 10];
    char command[32];
    char params[10][MESSAGE_LEN];
    int param_count;
    char text[MESSAGE_LEN];
    message_type_t type;
    time_t timestamp;
} irc_message_t;

/* Channel Structure */
typedef struct channel {
    char name[CHANNEL_LEN];
    char topic[MESSAGE_LEN];
    int users_count;
    char **users;
    int modes;
    struct channel *next;
} channel_t;

/* User Structure */
typedef struct {
    char nick[NICK_LEN];
    char username[USER_LEN];
    char hostname[HOST_LEN];
    char realname[MESSAGE_LEN];
    char away_message[MESSAGE_LEN];
    int is_away;
    int is_operator;
    int is_voice;
} user_t;

/* Server Structure */
typedef struct {
    char hostname[HOST_LEN];
    int port;
    int ssl_enabled;
    int socket_fd;
    connection_state_t state;
    char *buffer;
    size_t buffer_len;
#ifdef HAVE_OPENSSL
    SSL *ssl_ctx;
    SSL_CONNECTION *ssl_conn;
#endif
} server_t;

/* Client Configuration */
typedef struct {
    char nickname[NICK_LEN];
    char alt_nickname[NICK_LEN];
    char username[USER_LEN];
    char realname[MESSAGE_LEN];
    char password[64];
    char quit_message[MESSAGE_LEN];
    int auto_reconnect;
    int reconnect_delay;
    int max_reconnect_attempts;
    int logging_enabled;
    char log_directory[256];
    int color_enabled;
    int timestamp_enabled;
    int notify_enabled;
    int auto_whois;
    int flood_protection;
    int flood_threshold;
} config_t;

/* Client Statistics */
typedef struct {
    time_t start_time;
    unsigned long messages_sent;
    unsigned long messages_received;
    unsigned long bytes_sent;
    unsigned long bytes_received;
    unsigned long channels_joined;
    unsigned long reconnects;
} stats_t;

/* Global Client State */
typedef struct {
    server_t server;
    user_t user;
    config_t config;
    stats_t stats;
    channel_t *channels;
    int running;
    int verbose;
    char last_error[256];
} bitchz_client_t;

/* Function Prototypes */

/* Core Functions */
int bitchz_init(bitchz_client_t *client);
int bitchz_connect(bitchz_client_t *client, const char *hostname, int port, int ssl);
int bitchz_disconnect(bitchz_client_t *client);
int bitchz_run(bitchz_client_t *client);
void bitchz_cleanup(bitchz_client_t *client);

/* Network Functions */
int network_send(bitchz_client_t *client, const char *format, ...);
int network_receive(bitchz_client_t *client, char *buffer, size_t size);
int network_set_nonblocking(int fd);

/* IRC Protocol Functions */
int irc_send_nick(bitchz_client_t *client, const char *nick);
int irc_send_user(bitchz_client_t *client, const char *username, const char *hostname, const char *realname);
int irc_send_pass(bitchz_client_t *client, const char *password);
int irc_send_join(bitchz_client_t *client, const char *channel);
int irc_send_part(bitchz_client_t *client, const char *channel, const char *reason);
int irc_send_privmsg(bitchz_client_t *client, const char *target, const char *message);
int irc_send_notice(bitchz_client_t *client, const char *target, const char *message);
int irc_send_topic(bitchz_client_t *client, const char *channel, const char *topic);
int irc_send_mode(bitchz_client_t *client, const char *target, const char *modes);
int irc_send_kick(bitchz_client_t *client, const char *channel, const char *nick, const char *reason);
int irc_send_invite(bitchz_client_t *client, const char *nick, const char *channel);
int irc_send_quit(bitchz_client_t *client, const char *reason);
int irc_send_ping(bitchz_client_t *client, const char *target);
int irc_send_pong(bitchz_client_t *client, const char *target);
int irc_send_whois(bitchz_client_t *client, const char *nick);
int irc_send_who(bitchz_client_t *client, const char *mask);
int irc_send_list(bitchz_client_t *client);
int irc_send_names(bitchz_client_t *client, const char *channel);
int irc_send_motd(bitchz_client_t *client, const char *server);

/* Message Parsing */
int irc_parse_message(const char *raw, irc_message_t *msg);
message_type_t irc_get_message_type(const char *command);

/* Output Functions */
void output_message(bitchz_client_t *client, const char *format, ...);
void output_error(bitchz_client_t *client, const char *format, ...);
void output_server(bitchz_client_t *client, const char *format, ...);
void output_channel(bitchz_client_t *client, const char *channel, const char *nick, const char *message);
void output_action(bitchz_client_t *client, const char *channel, const char *nick, const char *action);
void output_join(bitchz_client_t *client, const char *channel, const char *nick);
void output_part(bitchz_client_t *client, const char *channel, const char *nick, const char *reason);
void output_quit(bitchz_client_t *client, const char *nick, const char *reason);

/* Channel Management */
channel_t *channel_create(const char *name);
void channel_destroy(channel_t *channel);
channel_t *channel_find(bitchz_client_t *client, const char *name);
int channel_add_user(channel_t *channel, const char *nick);
int channel_remove_user(channel_t *channel, const char *nick);
void channel_list(bitchz_client_t *client);

/* Configuration */
int config_load(bitchz_client_t *client, const char *filename);
int config_save(bitchz_client_t *client, const char *filename);
void config_init_defaults(config_t *config);

/* Logging */
int logging_init(bitchz_client_t *client);
void logging_message(bitchz_client_t *client, const char *channel, const char *message);
void logging_close(bitchz_client_t *client);

/* Utility Functions */
char *strip_color_codes(const char *str);
char *get_timestamp(void);
int is_valid_nick(const char *nick);
int is_valid_channel(const char *channel);
void safe_strncpy(char *dest, const char *src, size_t size);
char *trim_whitespace(char *str);
char *get_home_dir(void);
char *expand_tilde(const char *path);

/* Signal Handlers */
void signal_handler(int sig);

/* CTCP Functions */
int ctcp_handle_request(bitchz_client_t *client, const char *sender, const char *command, const char *data);
int ctcp_send_request(bitchz_client_t *client, const char *target, const char *command, const char *data);

/* DCC Functions (stub for future implementation) */
int dcc_init(void);
int dcc_handle_message(bitchz_client_t *client, const char *sender, const char *type, const char *data);

#endif /* BITCHZ_H */
