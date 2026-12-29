#ifndef EVA2_DESKTOP_HTTP_H
#define EVA2_DESKTOP_HTTP_H
#include <stdbool.h>
#include <stddef.h>

/* Get a file from the internet with the system's own library: libcurl on Linux, WinHTTP on Windows. It follows redirections.
 * `take` gets the bytes in order. It is also called without any about once a second, and stops everything by returning false.
 * Returns the HTTP status, or 0 if there was no complete answer. Only https, unless the address itself is http. */
typedef bool (*HttpTake)(void *data, const void *bytes, size_t size);
int http_get(const char *address, HttpTake take, void *data);

#endif
