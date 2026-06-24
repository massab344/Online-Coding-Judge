#ifndef ROUTER_H
#define ROUTER_H

#include "../ds/MyString.h"
#include "HttpRequest.h"
#include "HttpResponse.h"

typedef void (*RouteHandler)(HttpRequest &req, HttpResponse &res, void *context);

struct Route {
    MyString method;
    MyString pathPattern;
    MyString paramName;
    MyString prefix;
    RouteHandler handler;
    Route *next;

    Route() : handler(0), next(0) {}
};

class Router {
private:
    Route *routes;
    Route *routesTail;
    int routeCount;

    MyString staticUrlPrefix;
    MyString staticDiskDir;
    bool hasStaticDir;

    bool matchRoute(Route *route, const char *method, const char *path,
                    MyString &outParamValue) const;

public:
    Router();
    ~Router();

    void addRoute(const char *method, const char *pathPattern, RouteHandler h);
    void addStaticDirectory(const char *urlPrefix, const char *diskDirectory);
    void dispatch(HttpRequest &req, HttpResponse &res, void *context) const;
};

#endif
