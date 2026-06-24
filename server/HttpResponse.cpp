#include "HttpResponse.h"
#include <cstdio>

HttpResponse::HttpResponse() : status(200) {}

HttpResponse::~HttpResponse() {
    for (int i = 0; i < headerLines.size(); i++)
        delete headerLines.get(i);
}

const char *HttpResponse::statusText(int code) const {
    if (code == 200) return "OK";
    if (code == 201) return "Created";
    if (code == 204) return "No Content";
    if (code == 302) return "Found";
    if (code == 400) return "Bad Request";
    if (code == 401) return "Unauthorized";
    if (code == 403) return "Forbidden";
    if (code == 404) return "Not Found";
    if (code == 405) return "Method Not Allowed";
    if (code == 409) return "Conflict";
    if (code == 413) return "Payload Too Large";
    if (code == 414) return "URI Too Long";
    if (code == 500) return "Internal Server Error";
    return "Unknown";
}

// get mime type from file extension
const char *HttpResponse::getMimeType(const char *path) const {
    int len = 0;
    while (path[len] != '\0') len++;

    int dot = -1;
    for (int i = len - 1; i >= 0; i--) {
        if (path[i] == '.') { dot = i; break; }
    }
    if (dot < 0) return "application/octet-stream";

    const char *ext = path + dot;

    if (ext[1] == 'h' && ext[2] == 't' && ext[3] == 'm' && ext[4] == 'l' && ext[5] == '\0')
        return "text/html; charset=utf-8";
    if (ext[1] == 'c' && ext[2] == 's' && ext[3] == 's' && ext[4] == '\0')
        return "text/css; charset=utf-8";
    if (ext[1] == 'j' && ext[2] == 's' && ext[3] == '\0')
        return "text/javascript; charset=utf-8";
    if (ext[1] == 'j' && ext[2] == 's' && ext[3] == 'o' && ext[4] == 'n' && ext[5] == '\0')
        return "application/json; charset=utf-8";
    if (ext[1] == 'p' && ext[2] == 'n' && ext[3] == 'g' && ext[4] == '\0')
        return "image/png";
    if (ext[1] == 'i' && ext[2] == 'c' && ext[3] == 'o' && ext[4] == '\0')
        return "image/x-icon";
    if (ext[1] == 's' && ext[2] == 'v' && ext[3] == 'g' && ext[4] == '\0')
        return "image/svg+xml";
    if (ext[1] == 't' && ext[2] == 'x' && ext[3] == 't' && ext[4] == '\0')
        return "text/plain; charset=utf-8";

    return "application/octet-stream";
}

void HttpResponse::setStatus(int s) { status = s; }

void HttpResponse::addHeader(const char *line) {
    headerLines.push(new MyString(line));
}

void HttpResponse::setCookie(const char *name, const char *value) {
    MyString line("Set-Cookie: ");
    line.append(name);
    line.appendChar('=');
    line.append(value);
    line.append("; Path=/; Max-Age=86400");
    headerLines.push(new MyString(line.cstr()));
}

void HttpResponse::clearCookie(const char *name) {
    MyString line("Set-Cookie: ");
    line.append(name);
    line.append("=; Path=/; Max-Age=0");
    headerLines.push(new MyString(line.cstr()));
}

void HttpResponse::setContentType(const char *mime) {
    MyString line("Content-Type: ");
    line.append(mime);
    headerLines.push(new MyString(line.cstr()));
}

void HttpResponse::setBody(const char *text) {
    body.assign(text);
}

void HttpResponse::appendBody(const char *text) {
    body.append(text);
}

void HttpResponse::sendJson(int statusCode, const char *json) {
    status = statusCode;
    setContentType("application/json; charset=utf-8");
    body.assign(json);
}

void HttpResponse::sendText(int statusCode, const char *mime, const char *text) {
    status = statusCode;
    setContentType(mime);
    body.assign(text);
}

void HttpResponse::sendFile(const char *diskPath) {
    FILE *fp = fopen(diskPath, "rb");
    if (!fp) {
        sendJson(404, "{\"error\":\"file_not_found\"}");
        return;
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    if (size <= 0 || size > 10 * 1024 * 1024) {
        fclose(fp);
        sendJson(500, "{\"error\":\"file_too_large\"}");
        return;
    }

    char *buf = new char[size + 1];
    int read = (int)fread(buf, 1, size, fp);
    buf[read] = '\0';
    fclose(fp);

    status = 200;
    setContentType(getMimeType(diskPath));
    body.assign(buf);

    delete[] buf;
}

void HttpResponse::sendRedirect(const char *location) {
    status = 302;
    MyString loc("Location: ");
    loc.append(location);
    headerLines.push(new MyString(loc.cstr()));
    body.clear();
}

// build the raw HTTP response string
void HttpResponse::serializeTo(MyString &out) const {
    out.clear();

    out.append("HTTP/1.1 ");
    char codeBuf[4];
    codeBuf[0] = '0' + (status / 100) % 10;
    codeBuf[1] = '0' + (status / 10) % 10;
    codeBuf[2] = '0' + status % 10;
    codeBuf[3] = '\0';
    out.append(codeBuf);
    out.appendChar(' ');
    out.append(statusText(status));
    out.append("\r\n");

    out.append("Server: OOPOnlineJudge/1.0\r\n");
    out.append("Connection: close\r\n");

    for (int i = 0; i < headerLines.size(); i++) {
        out.append(headerLines.get(i)->cstr());
        out.append("\r\n");
    }

    out.append("Content-Length: ");
    out.appendInt(body.length());
    out.append("\r\n");

    out.append("\r\n");
    out.append(body.cstr());
}
