#include "HttpServer.h"
#include <cstdio>
#include <cstring>
#include <cstdlib>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <shellapi.h>
#endif

HttpServer::HttpServer(int p, Router *r, void *ctx)
    : port(p), router(r), handlerContext(ctx), listenSock(INVALID_SOCKET), running(false) {}

bool HttpServer::readRequest(SOCKET s, char *buffer, int bufferSize, int &outBytes) {
    outBytes = 0;
    int headerEnd = -1;

    while (outBytes < bufferSize - 1) {
        int n = recv(s, buffer + outBytes, bufferSize - 1 - outBytes, 0);
        if (n <= 0) {
            if (outBytes > 0) break;
            return false;
        }
        outBytes += n;
        buffer[outBytes] = '\0';

        // look for end of headers
        for (int i = 0; i < outBytes - 3; i++) {
            if (buffer[i] == '\r' && buffer[i + 1] == '\n' &&
                buffer[i + 2] == '\r' && buffer[i + 3] == '\n') {
                headerEnd = i + 4;
                break;
            }
        }
        if (headerEnd >= 0) break;
    }

    if (headerEnd < 0) return outBytes > 0;

    // find content-length manualy (case insensitive)
    int contentLen = 0;
    for (int i = 0; i + 14 < headerEnd; i++) {
        if ((buffer[i] == 'C' || buffer[i] == 'c') &&
            (buffer[i+1] == 'o' || buffer[i+1] == 'O') &&
            (buffer[i+2] == 'n' || buffer[i+2] == 'N') &&
            (buffer[i+3] == 't' || buffer[i+3] == 'T') &&
            (buffer[i+4] == 'e' || buffer[i+4] == 'E') &&
            (buffer[i+5] == 'n' || buffer[i+5] == 'N') &&
            (buffer[i+6] == 't' || buffer[i+6] == 'T') &&
            buffer[i+7] == '-' &&
            (buffer[i+8] == 'L' || buffer[i+8] == 'l') &&
            (buffer[i+9] == 'e' || buffer[i+9] == 'E') &&
            (buffer[i+10] == 'n' || buffer[i+10] == 'N') &&
            (buffer[i+11] == 'g' || buffer[i+11] == 'G') &&
            (buffer[i+12] == 't' || buffer[i+12] == 'T') &&
            (buffer[i+13] == 'h' || buffer[i+13] == 'H') &&
            buffer[i+14] == ':') {
            int j = i + 15;
            while (j < headerEnd && (buffer[j] == ' ' || buffer[j] == '\t')) j++;
            contentLen = 0;
            while (j < headerEnd && buffer[j] >= '0' && buffer[j] <= '9') {
                contentLen = contentLen * 10 + (buffer[j] - '0');
                j++;
            }
            break;
        }
    }

    if (contentLen <= 0) return true;
    if (contentLen > 262144) return true;

    int totalNeeded = headerEnd + contentLen;
    if (totalNeeded >= bufferSize) return true;

    while (outBytes < totalNeeded) {
        int n = recv(s, buffer + outBytes, totalNeeded - outBytes, 0);
        if (n <= 0) break;
        outBytes += n;
    }
    buffer[outBytes] = '\0';

    return true;
}

bool HttpServer::writeAll(SOCKET s, const char *data, int len) {
    int sent = 0;
    while (sent < len) {
        int n = send(s, data + sent, len - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}

void HttpServer::handleClient(SOCKET clientSock) {
    char buffer[270000]; // big buffer for POST body
    int bytesRead = 0;

    if (!readRequest(clientSock, buffer, sizeof(buffer), bytesRead)) return;
    if (bytesRead <= 0) return;

    HttpRequest req;
    HttpResponse res;

    if (!req.parse(buffer, bytesRead)) {
        res.sendJson(req.getParseError(), "{\"error\":\"bad_request\"}");
    } else {
        router->dispatch(req, res, handlerContext);
    }

    MyString response;
    res.serializeTo(response);
    writeAll(clientSock, response.cstr(), response.length());
}

static void openBrowser(int port) {
    char url[64];
    int idx = 0;
    const char *prefix = "http://localhost:";
    while (*prefix) url[idx++] = *prefix++;
    char portStr[8];
    int pi = 0;
    int p = port;
    if (p == 0) { portStr[pi++] = '0'; }
    else {
        char tmp[8]; int ti = 0;
        while (p > 0) { tmp[ti++] = '0' + p % 10; p /= 10; }
        for (int i = ti - 1; i >= 0; i--) portStr[pi++] = tmp[i];
    }
    portStr[pi] = '\0';
    for (int i = 0; portStr[i]; i++) url[idx++] = portStr[i];
    url[idx] = '\0';

#ifdef _WIN32
    ShellExecuteA(NULL, "open", url, NULL, NULL, SW_SHOWNORMAL);
#elif defined(__APPLE__)
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "open \"%s\" &", url);
    system(cmd);
#else
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "xdg-open \"%s\" &", url);
    system(cmd);
#endif
}

int HttpServer::start() {
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed.\n");
        return 1;
    }
#endif

    listenSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSock == INVALID_SOCKET) {
        printf("Socket creation failed.\n");
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    // allow port reuse
    int opt = 1;
    setsockopt(listenSock, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons((unsigned short)port);
    addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces for cloud hosting

    if (bind(listenSock, (struct sockaddr *)&addr, sizeof(addr)) == SOCKET_ERROR) {
        printf("Bind failed on port %d.\n", port);
        closesocket(listenSock);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    if (listen(listenSock, 16) == SOCKET_ERROR) {
        printf("Listen failed.\n");
        closesocket(listenSock);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    running = true;
    printf("Online Judge listening on http://localhost:%d\n", port);

    openBrowser(port); // auto open browser

    while (running) {
        SOCKET clientSock = accept(listenSock, NULL, NULL);
        if (clientSock == INVALID_SOCKET) continue;

        // set 5 second receive timeout
#ifdef _WIN32
        DWORD timeout = 5000;
        setsockopt(clientSock, SOL_SOCKET, SO_RCVTIMEO, (const char *)&timeout, sizeof(timeout));
#else
        struct timeval tv;
        tv.tv_sec = 5;
        tv.tv_usec = 0;
        setsockopt(clientSock, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof(tv));
#endif

        handleClient(clientSock);
        closesocket(clientSock);
    }

    closesocket(listenSock);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}

void HttpServer::stop() {
    running = false;
    closesocket(listenSock);
}
