#ifndef HTTPSERVER_H
#define HTTPSERVER_H

#ifdef _WIN32
  #ifndef WIN32_LEAN_AND_MEAN
  #define WIN32_LEAN_AND_MEAN
  #endif
  #include <winsock2.h>
  #include <ws2tcpip.h>
#else
  #include <sys/types.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>
  #include <cerrno>
  typedef int SOCKET;
  #define INVALID_SOCKET (-1)
  #define SOCKET_ERROR   (-1)
  inline int closesocket(int fd) { return close(fd); }
#endif

#include "Router.h"

class HttpServer {
private:
    int port;
    Router *router;
    void *handlerContext;
    SOCKET listenSock;
    volatile bool running;

    void handleClient(SOCKET clientSock);
    bool readRequest(SOCKET s, char *buffer, int bufferSize, int &outBytes);
    bool writeAll(SOCKET s, const char *data, int len);

public:
    HttpServer(int port, Router *router, void *context);

    int start();
    void stop();
};

#endif
