#include "HttpRequest.h"
#include "../ds/StringPtrArray.h"

HttpRequest::HttpRequest() : valid(false), errorCode(400) {}

HttpRequest::~HttpRequest() {
    StringPtrArray qkeys;
    queryParams.keys(qkeys);
    for (int i = 0; i < qkeys.size(); i++) {
        MyString *val = 0;
        queryParams.get(qkeys.get(i)->cstr(), val);
        delete val;
        delete qkeys.get(i);
    }

    StringPtrArray hkeys;
    headers.keys(hkeys);
    for (int i = 0; i < hkeys.size(); i++) {
        MyString *val = 0;
        headers.get(hkeys.get(i)->cstr(), val);
        delete val;
        delete hkeys.get(i);
    }

    StringPtrArray ckeys;
    cookies.keys(ckeys);
    for (int i = 0; i < ckeys.size(); i++) {
        MyString *val = 0;
        cookies.get(ckeys.get(i)->cstr(), val);
        delete val;
        delete ckeys.get(i);
    }
}

// decode %XX encoding in urls
void HttpRequest::percentDecode(const char *src, int len, MyString &out) {
    for (int i = 0; i < len; i++) {
        if (src[i] == '%' && i + 2 < len) {
            int hi = 0, lo = 0;
            char c1 = src[i + 1];
            char c2 = src[i + 2];
            if (c1 >= '0' && c1 <= '9') hi = c1 - '0';
            else if (c1 >= 'a' && c1 <= 'f') hi = c1 - 'a' + 10;
            else if (c1 >= 'A' && c1 <= 'F') hi = c1 - 'A' + 10;
            else { out.appendChar(src[i]); continue; }
            if (c2 >= '0' && c2 <= '9') lo = c2 - '0';
            else if (c2 >= 'a' && c2 <= 'f') lo = c2 - 'a' + 10;
            else if (c2 >= 'A' && c2 <= 'F') lo = c2 - 'A' + 10;
            else { out.appendChar(src[i]); continue; }
            out.appendChar((char)(hi * 16 + lo));
            i += 2;
        } else if (src[i] == '+') {
            out.appendChar(' ');
        } else {
            out.appendChar(src[i]);
        }
    }
}

void HttpRequest::parseRequestLine(const char *line, int lineLen) {
    int sp1 = -1, sp2 = -1;
    for (int i = 0; i < lineLen; i++) {
        if (line[i] == ' ') {
            if (sp1 < 0) sp1 = i;
            else { sp2 = i; break; }
        }
    }
    if (sp1 < 0 || sp2 < 0) { valid = false; errorCode = 400; return; }

    char methodBuf[8];
    int mLen = sp1 < 7 ? sp1 : 7;
    for (int i = 0; i < mLen; i++) methodBuf[i] = line[i];
    methodBuf[mLen] = '\0';
    method.assign(methodBuf);

    if (!method.equals("GET") && !method.equals("POST") &&
        !method.equals("PUT") && !method.equals("DELETE")) {
        valid = false; errorCode = 405; return;
    }

    int pathLen = sp2 - sp1 - 1;
    if (pathLen > 1024) { valid = false; errorCode = 414; return; }

    char pathBuf[1025];
    for (int i = 0; i < pathLen; i++) pathBuf[i] = line[sp1 + 1 + i];
    pathBuf[pathLen] = '\0';

    int qmark = -1;
    for (int i = 0; i < pathLen; i++) {
        if (pathBuf[i] == '?') { qmark = i; break; }
    }

    if (qmark >= 0) {
        char cleanPath[1025];
        for (int i = 0; i < qmark; i++) cleanPath[i] = pathBuf[i];
        cleanPath[qmark] = '\0';
        path.assign(cleanPath);
        parseQueryString(pathBuf + qmark + 1, pathLen - qmark - 1);
    } else {
        path.assign(pathBuf);
    }

    const char *ver = line + sp2 + 1;
    int verLen = lineLen - sp2 - 1;
    bool validVer = false;
    if (verLen == 8) {
        if (ver[0] == 'H' && ver[1] == 'T' && ver[2] == 'T' && ver[3] == 'P' &&
            ver[4] == '/' && ver[5] == '1' && ver[6] == '.') {
            if (ver[7] == '0' || ver[7] == '1') validVer = true;
        }
    }
    if (!validVer) { valid = false; errorCode = 400; return; }

    valid = true;
}

void HttpRequest::parseQueryString(const char *qs, int len) {
    int start = 0;
    for (int i = 0; i <= len; i++) {
        if (i == len || qs[i] == '&') {
            int pairLen = i - start;
            if (pairLen > 0) {
                int eq = -1;
                for (int j = start; j < i; j++) {
                    if (qs[j] == '=') { eq = j; break; }
                }
                MyString key;
                MyString val;
                if (eq >= 0) {
                    percentDecode(qs + start, eq - start, key);
                    percentDecode(qs + eq + 1, i - eq - 1, val);
                } else {
                    percentDecode(qs + start, pairLen, key);
                }
                queryParams.put(key.cstr(), new MyString(val));
            }
            start = i + 1;
        }
    }
}

void HttpRequest::parseHeaderLine(const char *line, int lineLen) {
    int colon = -1;
    for (int i = 0; i < lineLen; i++) {
        if (line[i] == ':') { colon = i; break; }
    }
    if (colon < 0) return;

    char nameBuf[256];
    int nameLen = colon < 255 ? colon : 255;
    for (int i = 0; i < nameLen; i++) {
        char c = line[i];
        if (c >= 'A' && c <= 'Z') c = c + 32;
        nameBuf[i] = c;
    }
    nameBuf[nameLen] = '\0';

    int valStart = colon + 1;
    while (valStart < lineLen && (line[valStart] == ' ' || line[valStart] == '\t'))
        valStart++;

    int valLen = lineLen - valStart;
    char valBuf[1025];
    int vl = valLen < 1024 ? valLen : 1024;
    for (int i = 0; i < vl; i++) valBuf[i] = line[valStart + i];
    valBuf[vl] = '\0';

    headers.put(nameBuf, new MyString(valBuf));

    // if its a cookie header parse cookies too
    if (nameBuf[0] == 'c' && nameBuf[1] == 'o' && nameBuf[2] == 'o' &&
        nameBuf[3] == 'k' && nameBuf[4] == 'i' && nameBuf[5] == 'e' &&
        nameBuf[6] == '\0') {
        parseCookieHeader(valBuf);
    }
}

void HttpRequest::parseCookieHeader(const char *value) {
    int len = 0;
    while (value[len] != '\0') len++;

    int start = 0;
    for (int i = 0; i <= len; i++) {
        if (i == len || value[i] == ';') {
            int pStart = start;
            while (pStart < i && (value[pStart] == ' ' || value[pStart] == '\t'))
                pStart++;

            int eq = -1;
            for (int j = pStart; j < i; j++) {
                if (value[j] == '=') { eq = j; break; }
            }

            if (eq > pStart) {
                char cname[256];
                int cnLen = eq - pStart < 255 ? eq - pStart : 255;
                for (int j = 0; j < cnLen; j++) cname[j] = value[pStart + j];
                cname[cnLen] = '\0';

                char cval[1025];
                int cvLen = i - eq - 1 < 1024 ? i - eq - 1 : 1024;
                for (int j = 0; j < cvLen; j++) cval[j] = value[eq + 1 + j];
                cval[cvLen] = '\0';

                cookies.put(cname, new MyString(cval));
            }
            start = i + 1;
        }
    }
}

bool HttpRequest::parse(const char *raw, int rawLen) {
    valid = false;
    errorCode = 400;

    if (!raw || rawLen <= 0) return false;
    if (rawLen > 65536 + 4096) { errorCode = 413; return false; }

    int lineEnd = -1;
    for (int i = 0; i < rawLen - 1; i++) {
        if (raw[i] == '\r' && raw[i + 1] == '\n') { lineEnd = i; break; }
    }
    if (lineEnd < 0) return false;

    parseRequestLine(raw, lineEnd);
    if (!valid) return false;

    int pos = lineEnd + 2;
    int headerCount = 0;

    while (pos < rawLen && headerCount < 32) {
        if (pos + 1 < rawLen && raw[pos] == '\r' && raw[pos + 1] == '\n') {
            pos += 2;
            break;
        }

        int hEnd = -1;
        for (int i = pos; i < rawLen - 1; i++) {
            if (raw[i] == '\r' && raw[i + 1] == '\n') { hEnd = i; break; }
        }
        if (hEnd < 0) break;

        parseHeaderLine(raw + pos, hEnd - pos);
        headerCount++;
        pos = hEnd + 2;
    }

    MyString clHeader;
    if (getHeader("content-length", clHeader)) {
        int contentLen = clHeader.toInt();
        if (contentLen > 65536) { valid = false; errorCode = 413; return false; }
        if (contentLen > 0 && pos + contentLen <= rawLen) {
            char *bodyBuf = new char[contentLen + 1];
            for (int i = 0; i < contentLen; i++) bodyBuf[i] = raw[pos + i];
            bodyBuf[contentLen] = '\0';
            body.assign(bodyBuf);
            delete[] bodyBuf;
        }
    }

    return valid;
}

// parse json manualy (no library allowed)
bool HttpRequest::getBodyAsJson(StringMap &outFields) const {
    const char *s = body.cstr();
    int len = body.length();
    if (len < 2) return false;

    int i = 0;
    while (i < len && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')) i++;
    if (i >= len || s[i] != '{') return false;
    i++;

    while (i < len) {
        while (i < len && (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')) i++;
        if (i >= len) return false;
        if (s[i] == '}') return true;
        if (s[i] == ',') { i++; continue; }

        if (s[i] != '"') return false;
        i++;
        MyString key;
        while (i < len && s[i] != '"') {
            if (s[i] == '\\' && i + 1 < len) {
                i++;
                if (s[i] == '"') key.appendChar('"');
                else if (s[i] == '\\') key.appendChar('\\');
                else if (s[i] == 'n') key.appendChar('\n');
                else if (s[i] == 't') key.appendChar('\t');
                else if (s[i] == 'r') key.appendChar('\r');
                else key.appendChar(s[i]);
            } else {
                key.appendChar(s[i]);
            }
            i++;
        }
        if (i >= len) return false;
        i++;

        while (i < len && (s[i] == ' ' || s[i] == '\t')) i++;
        if (i >= len || s[i] != ':') return false;
        i++;
        while (i < len && (s[i] == ' ' || s[i] == '\t')) i++;
        if (i >= len) return false;

        MyString val;
        if (s[i] == '"') {
            i++;
            while (i < len && s[i] != '"') {
                if (s[i] == '\\' && i + 1 < len) {
                    i++;
                    if (s[i] == '"') val.appendChar('"');
                    else if (s[i] == '\\') val.appendChar('\\');
                    else if (s[i] == 'n') val.appendChar('\n');
                    else if (s[i] == 't') val.appendChar('\t');
                    else if (s[i] == 'r') val.appendChar('\r');
                    else val.appendChar(s[i]);
                } else {
                    val.appendChar(s[i]);
                }
                i++;
            }
            if (i >= len) return false;
            i++;
        } else if ((s[i] >= '0' && s[i] <= '9') || s[i] == '-') {
            while (i < len && s[i] != ',' && s[i] != '}' && s[i] != ' ' && s[i] != '\n' && s[i] != '\r') {
                val.appendChar(s[i]);
                i++;
            }
        } else if (s[i] == 't' && i + 3 < len && s[i+1]=='r' && s[i+2]=='u' && s[i+3]=='e') {
            val.assign("1"); i += 4;
        } else if (s[i] == 'f' && i + 4 < len && s[i+1]=='a' && s[i+2]=='l' && s[i+3]=='s' && s[i+4]=='e') {
            val.assign("0"); i += 5;
        } else if (s[i] == 'n' && i + 3 < len && s[i+1]=='u' && s[i+2]=='l' && s[i+3]=='l') {
            val.assign(""); i += 4;
        } else {
            return false;
        }

        outFields.put(key.cstr(), new MyString(val));
    }

    return true;
}

const MyString &HttpRequest::getMethod() const { return method; }
const MyString &HttpRequest::getPath() const { return path; }
const MyString &HttpRequest::getBody() const { return body; }
bool HttpRequest::isValid() const { return valid; }
int HttpRequest::getParseError() const { return errorCode; }

bool HttpRequest::getQueryParam(const char *name, MyString &out) const {
    MyString *val = 0;
    if (!queryParams.get(name, val)) return false;
    out.assign(val->cstr());
    return true;
}

bool HttpRequest::getHeader(const char *name, MyString &out) const {
    MyString *val = 0;
    if (!headers.get(name, val)) return false;
    out.assign(val->cstr());
    return true;
}

bool HttpRequest::getCookie(const char *name, MyString &out) const {
    MyString *val = 0;
    if (!cookies.get(name, val)) return false;
    out.assign(val->cstr());
    return true;
}

void HttpRequest::setQueryParam(const char *name, const char *value) {
    queryParams.put(name, new MyString(value));
}
