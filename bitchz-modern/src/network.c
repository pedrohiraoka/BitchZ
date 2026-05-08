/*
 * BitchZ 2026 - Modern IRC Client
 * Network Functions
 */

#include "bitchz.h"

/* Send data to server */
int network_send(bitchz_client_t *client, const char *format, ...) {
    va_list args;
    char buffer[MAX_BUFFER_SIZE];
    int len;
    
    
    if (!client || !format || client->server.socket_fd < 0) {
        return -1;
    }
    
    /* Format the message */
    va_start(args, format);
    len = vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
    if (len < 0 || len >= (int)sizeof(buffer)) {
        return -1;
    }
    
    /* Add CRLF if not present */
    if (len > 0 && buffer[len-1] != '\n') {
        if (len + 2 < (int)sizeof(buffer)) {
            buffer[len++] = '\r';
            buffer[len++] = '\n';
            buffer[len] = '\0';
        }
    }
    
    if (client->verbose) {
        output_server(client, "-> %s", buffer);
    }
    
    /* Send data */
#ifdef HAVE_OPENSSL
    if (client->server.ssl_enabled && client->server.ssl_conn) {
        /* TODO: SSL send */
        len = send(client->server.socket_fd, buffer, len, 0);
    } else {
        len = send(client->server.socket_fd, buffer, len, 0);
    }
#else
    len = send(client->server.socket_fd, buffer, len, 0);
#endif
    
    if (len < 0) {
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            snprintf(client->last_error, sizeof(client->last_error),
                    "Send error: %s", strerror(errno));
        }
        return -1;
    }
    
    /* Update statistics */
    client->stats.bytes_sent += len;
    client->stats.messages_sent++;
    
    return len;
}

/* Receive data from server */
int network_receive(bitchz_client_t *client, char *buffer, size_t size) {
    int len;
    
    if (!client || !buffer || client->server.socket_fd < 0) {
        return -1;
    }
    
#ifdef HAVE_OPENSSL
    if (client->server.ssl_enabled && client->server.ssl_conn) {
        /* TODO: SSL receive */
        len = recv(client->server.socket_fd, buffer, size - 1, 0);
    } else {
        len = recv(client->server.socket_fd, buffer, size - 1, 0);
    }
#else
    len = recv(client->server.socket_fd, buffer, size - 1, 0);
#endif
    
    if (len < 0) {
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            snprintf(client->last_error, sizeof(client->last_error),
                    "Receive error: %s", strerror(errno));
        }
        return -1;
    }
    
    if (len == 0) {
        /* Connection closed */
        return 0;
    }
    
    buffer[len] = '\0';
    
    /* Update statistics */
    client->stats.bytes_received += len;
    client->stats.messages_received++;
    
    return len;
}

/* Set socket to non-blocking mode */
int network_set_nonblocking(int fd) {
    int flags;
    
    if (fd < 0) {
        return -1;
    }
    
    flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) {
        return -1;
    }
    
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        return -1;
    }
    
    return 0;
}
