#ifndef HTTPREQUEST_H
#define HTTPREQUEST_H

#include "../ds/MyString.h"
#include "../ds/StringMap.h"

class HttpRequest {
private:
    MyString method;
    MyString path;
    StringMap queryParams;
    StringMap headers;
    StringMap cookies;
    MyString body;
    bool valid;
    int errorCode;

    void parseRequestLine(const char *line, int lineLen);
    void parseQueryString(const char *qs, int len);
    void parseHeaderLine(const char *line, int lineLen);
    void parseCookieHeader(const char *value);
    void percentDecode(const char *src, int len, MyString &out);

public:
    HttpRequest();
    ~HttpRequest();

    bool parse(const char *raw, int rawLen);

    const MyString &getMethod() const;
    const MyString &getPath() const;
    const MyString &getBody() const;
    bool isValid() const;
    int getParseError() const;

    bool getQueryParam(const char *name, MyString &out) const;
    bool getHeader(const char *name, MyString &out) const;
    bool getCookie(const char *name, MyString &out) const;

    bool getBodyAsJson(StringMap &outFields) const;

    void setQueryParam(const char *name, const char *value);
};

#endif
