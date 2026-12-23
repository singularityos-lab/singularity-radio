#define _GNU_SOURCE

#include <netdb.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

/* Gives the names of the servers behind a host, one per line. */
char *singularity_radio_host_names(const char *host)
{
    struct addrinfo hints = { .ai_family = AF_UNSPEC, .ai_socktype = SOCK_STREAM };
    struct addrinfo *found = NULL;
    size_t length = 0;
    char *names = calloc(1, 1);

    if (names == NULL || getaddrinfo(host, NULL, &hints, &found) != 0)
        return names;
    for (struct addrinfo *item = found; item != NULL; item = item->ai_next) {
        char name[NI_MAXHOST];
        if (getnameinfo(item->ai_addr, item->ai_addrlen, name, sizeof name, NULL, 0, NI_NAMEREQD) != 0)
            continue;
        size_t size = strlen(name);
        char *grown = realloc(names, length + size + 2);
        if (grown == NULL)
            break;
        names = grown;
        memcpy(names + length, name, size);
        length += size;
        names[length++] = '\n';
        names[length] = '\0';
    }
    freeaddrinfo(found);
    return names;
}

void singularity_radio_free(char *value)
{
    free(value);
}
