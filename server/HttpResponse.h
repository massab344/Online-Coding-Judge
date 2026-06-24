#ifndef HTTPRESPONSE_H
#define HTTPRESPONSE_H

#include "../ds/MyString.h"
#include "../ds/StringPtrArray.h"

class HttpResponse {
private:
    int status;
    StringPtrArray headerLines;
    MyString body;

    const char *statusText(int code) const;
    const char *getMimeType(const char *path) const;

public:
    HttpResponse();
    ~HttpResponse();

    void setStatus(int s);
    void addHeader(const char *line);
    void setCookie(const char *name, const char *value);
    void clearCookie(const char *name);
    void setContentType(const char *mime);
    void setBody(const char *text);
    void appendBody(const char *text);

    void sendJson(int statusCode, const char *json);
    void sendText(int statusCode, const char *mime, const char *text);
    void sendFile(const char *diskPath);
    void sendRedirect(const char *location);

    void serializeTo(MyString &out) const;
};

#endif
