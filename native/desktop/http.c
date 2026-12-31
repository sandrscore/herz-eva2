/* Downloads (http.h) */
#include "http.h"
#include <SDL3/SDL.h>
#include <string.h>

#define AGENT "HERZ/" HERZ_VERSION

typedef struct { HttpTake take; void *data; long long from; bool stopped; } Get;

static bool wanted(const Get *get, long status) { return status == (get->from ? 206 : 200); }

#ifdef _WIN32
#include <windows.h>
#include <winhttp.h>

static int answer(HINTERNET request, Get *get)
{
    DWORD status = 0, size = sizeof(status), got;
    char bytes[16384];
    WCHAR range[64] = L"", length[32];
    long long left = -1;
    if (get->from)
        swprintf(range, SDL_arraysize(range), L"Range: bytes=%lld-", get->from);
    if (!WinHttpSendRequest(request, get->from ? range : WINHTTP_NO_ADDITIONAL_HEADERS, get->from ? (DWORD)-1 : 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) || !WinHttpReceiveResponse(request, NULL) ||
        !WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX))
        return 0;
    if (!wanted(get, status))
        return (int)status;
    size = sizeof(length);
    if (WinHttpQueryHeaders(request, WINHTTP_QUERY_CONTENT_LENGTH, WINHTTP_HEADER_NAME_BY_INDEX, length, &size, WINHTTP_NO_HEADER_INDEX))
        left = _wcstoi64(length, NULL, 10);
    do {
        if (!WinHttpReadData(request, bytes, sizeof(bytes), &got) || !get->take(get->data, bytes, got))
            return 0;
        if (!got && left > 0)
            return 0;               /* a lost connection can look like the end */
        left -= left < 0 ? 0 : got;
    } while (got);
    return (int)status;
}

int http_get(const char *address, long long from, HttpTake take, void *data)
{
    Get get = {take, data, from, false};
    int status = 0;
    WCHAR *wide = (WCHAR *)SDL_iconv_string("UTF-16LE", "UTF-8", address, strlen(address) + 1), host[256], path[4096];
    URL_COMPONENTS parts = {.dwStructSize = sizeof(parts), .lpszHostName = host, .dwHostNameLength = SDL_arraysize(host),
                            .lpszUrlPath = path, .dwUrlPathLength = SDL_arraysize(path)};
    HINTERNET session = NULL, server = NULL, request = NULL;
    if (wide && WinHttpCrackUrl(wide, 0, 0, &parts))
        session = WinHttpOpen(L"" AGENT, WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (session) {
        WinHttpSetTimeouts(session, 10000, 10000, 15000, 15000);
        server = WinHttpConnect(session, host, parts.nPort, 0);
    }
    if (server)     /* a redirection from https to http is refused, unless it is allowed */
        request = WinHttpOpenRequest(server, L"GET", path, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                     parts.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0);
    if (request)
        status = answer(request, &get);
    WinHttpCloseHandle(request), WinHttpCloseHandle(server), WinHttpCloseHandle(session);
    SDL_free(wide);
    return status;
}

#else

/* From curl.h, whose numbers never change. It is loaded when needed, so the game starts without it too. */
enum { RANGE = 10007, WRITEDATA = 10001, URL = 10002, USERAGENT = 10018, WRITEFUNCTION = 20011, LOW_SPEED_LIMIT = 19, LOW_SPEED_TIME = 20, NOPROGRESS = 43,
       FOLLOWLOCATION = 52, XFERINFODATA = 10057, MAXREDIRS = 68, CONNECTTIMEOUT = 78, NOSIGNAL = 99, PROTOCOLS = 181, REDIR_PROTOCOLS = 182,
       XFERINFOFUNCTION = 20219, RESPONSE_CODE = 0x200002, HTTP = 1, HTTPS = 2 };

typedef struct { Get get; void *curl; int (*info)(void *, int, ...); } Request;

static size_t on_bytes(const void *bytes, size_t one, size_t count, void *data)
{
    Request *r = data;
    Get *get = &r->get;
    long status = 0;
    if (r->info(r->curl, RESPONSE_CODE, &status) || !wanted(get, status))
        return 0;                   /* the status says enough */
    get->stopped |= !get->take(get->data, bytes, one * count);
    return get->stopped ? 0 : one * count;
}

static int on_time(void *data, long long all, long long now, long long up_all, long long up)
{
    Get *get = &((Request *)data)->get;
    (void)all, (void)now, (void)up_all, (void)up;
    return get->stopped |= !get->take(get->data, NULL, 0);
}

int http_get(const char *address, long long from, HttpTake take, void *data)
{
    static const char *const names[] = {"libcurl.so.4", "libcurl-gnutls.so.4"};
    static SDL_SharedObject *library;
    for (unsigned i = 0; i < SDL_arraysize(names) && !library; i++)
        library = SDL_LoadObject(names[i]);
    if (!library)
        return 0;
    void *(*init)(void) = (void *(*)(void))SDL_LoadFunction(library, "curl_easy_init");
    int (*set)(void *, int, ...) = (int (*)(void *, int, ...))SDL_LoadFunction(library, "curl_easy_setopt");
    int (*perform)(void *) = (int (*)(void *))SDL_LoadFunction(library, "curl_easy_perform");
    int (*info)(void *, int, ...) = (int (*)(void *, int, ...))SDL_LoadFunction(library, "curl_easy_getinfo");
    void (*cleanup)(void *) = (void (*)(void *))SDL_LoadFunction(library, "curl_easy_cleanup");
    void *curl = init && set && perform && info && cleanup ? init() : NULL;
    if (!curl)
        return 0;
    Request request = {{take, data, from, false}, curl, info};
    const long allowed = strncmp(address, "http:", 5) ? HTTPS : HTTP | HTTPS;
    long status = 0;
    set(curl, URL, address), set(curl, USERAGENT, AGENT), set(curl, NOSIGNAL, 1L);
    set(curl, FOLLOWLOCATION, 1L), set(curl, MAXREDIRS, 5L);
    set(curl, CONNECTTIMEOUT, 10L), set(curl, LOW_SPEED_LIMIT, 1L), set(curl, LOW_SPEED_TIME, 15L);
    char range[32];
    if (from)
        SDL_snprintf(range, sizeof(range), "%lld-", from), set(curl, RANGE, range);
    set(curl, WRITEFUNCTION, on_bytes), set(curl, WRITEDATA, &request);
    set(curl, XFERINFOFUNCTION, on_time), set(curl, XFERINFODATA, &request), set(curl, NOPROGRESS, 0L);
    const bool failed = set(curl, PROTOCOLS, allowed) || set(curl, REDIR_PROTOCOLS, allowed) || perform(curl);
    if (info(curl, RESPONSE_CODE, &status) || (failed && status < 400 && !(status == 200 && from)))
        status = 0;                     /* cut short, or no answer. on_bytes stops the others itself */
    cleanup(curl);
    return (int)status;
}
#endif
