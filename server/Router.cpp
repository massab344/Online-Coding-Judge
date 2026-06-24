#include "Router.h"
#include <cstdio>

Router::Router() : routes(0), routesTail(0), routeCount(0), hasStaticDir(false) {}

Router::~Router() {
    Route *cur = routes;
    while (cur) {
        Route *nxt = cur->next;
        delete cur;
        cur = nxt;
    }
}

void Router::addRoute(const char *method, const char *pathPattern, RouteHandler h) {
    Route *r = new Route();
    r->method.assign(method);
    r->pathPattern.assign(pathPattern);
    r->handler = h;

    // look for :param in pattern
    const char *colon = 0;
    int patLen = 0;
    while (pathPattern[patLen] != '\0') {
        if (pathPattern[patLen] == ':' && !colon) colon = pathPattern + patLen;
        patLen++;
    }

    if (colon) {
        int prefixLen = (int)(colon - pathPattern);
        char prefixBuf[1025];
        for (int i = 0; i < prefixLen; i++) prefixBuf[i] = pathPattern[i];
        prefixBuf[prefixLen] = '\0';
        r->prefix.assign(prefixBuf);
        r->paramName.assign(colon + 1);
    }

    if (!routes) {
        routes = r;
        routesTail = r;
    } else {
        routesTail->next = r;
        routesTail = r;
    }
    routeCount++;
}

void Router::addStaticDirectory(const char *urlPrefix, const char *diskDirectory) {
    staticUrlPrefix.assign(urlPrefix);
    staticDiskDir.assign(diskDirectory);
    hasStaticDir = true;
}

bool Router::matchRoute(Route *route, const char *method, const char *path,
                        MyString &outParamValue) const {
    if (!route->method.equals(method)) return false;

    if (route->paramName.length() > 0) {
        if (!MyString(path).startsWith(route->prefix.cstr())) return false;
        int prefixLen = route->prefix.length();
        int pathLen = 0;
        while (path[pathLen] != '\0') pathLen++;
        if (pathLen <= prefixLen) return false;

        // extract param value (everything after prefix, up to next /)
        char val[256];
        int vi = 0;
        for (int i = prefixLen; i < pathLen && path[i] != '/' && vi < 255; i++)
            val[vi++] = path[i];
        val[vi] = '\0';
        if (vi == 0) return false;

        outParamValue.assign(val);
        return true;
    }

    return route->pathPattern.equals(path);
}

void Router::dispatch(HttpRequest &req, HttpResponse &res, void *context) const {
    const char *method = req.getMethod().cstr();
    const char *path = req.getPath().cstr();

    bool pathMatched = false;
    Route *cur = routes;
    while (cur) {
        MyString paramVal;
        if (matchRoute(cur, method, path, paramVal)) {
            if (paramVal.length() > 0)
                req.setQueryParam(cur->paramName.cstr(), paramVal.cstr());
            cur->handler(req, res, context);
            return;
        }
        // check if path matches but method doesn't
        if (cur->paramName.length() > 0) {
            if (MyString(path).startsWith(cur->prefix.cstr())) pathMatched = true;
        } else {
            if (cur->pathPattern.equals(path)) pathMatched = true;
        }
        cur = cur->next;
    }

    // try static file serving (frontend)
    if (hasStaticDir && MyString(method).equals("GET")) {
        // reject directory traversal .. attack
        if (MyString(path).contains("..")) {
            res.sendJson(403, "{\"error\":\"forbidden\"}");
            return;
        }

        MyString filePath(staticDiskDir.cstr());

        if (path[0] == '/' && path[1] == '\0') {
            filePath.append("index.html");
        } else {
            filePath.append(path + 1);
        }

        FILE *fp = fopen(filePath.cstr(), "rb");
        if (fp) {
            fclose(fp);
            res.sendFile(filePath.cstr());
            return;
        }
    }

    // seperate 404 and 405
    if (pathMatched) {
        res.sendJson(405, "{\"error\":\"method_not_allowed\"}");
    } else {
        res.sendJson(404, "{\"error\":\"not_found\"}");
    }
}
