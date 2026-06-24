#include "JsonBuilder.h"

JsonBuilder::JsonBuilder() : firstField(true), inArray(false), firstArrayItem(true), finalized(false) {
    buf.appendChar('{');
}

void JsonBuilder::writeComma() {
    if (!firstField) buf.appendChar(',');
    firstField = false;
}

void JsonBuilder::writeKey(const char* key) {
    writeComma();
    buf.appendChar('"');
    buf.append(key);
    buf.appendChar('"');
    buf.appendChar(':');
}

void JsonBuilder::escapeString(const char* s, MyString& out) {
    out.appendChar('"');
    for (int i = 0; s[i] != '\0'; i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == '"') { out.append("\\\""); }
        else if (c == '\\') { out.append("\\\\"); }
        else if (c == '\n') { out.append("\\n"); }
        else if (c == '\r') { out.append("\\r"); }
        else if (c == '\t') { out.append("\\t"); }
        else if (c < 0x20) {
            out.append("\\u00");
            char hex[3];
            hex[0] = "0123456789abcdef"[c >> 4];
            hex[1] = "0123456789abcdef"[c & 0x0F];
            hex[2] = '\0';
            out.append(hex);
        } else {
            out.appendChar((char)c);
        }
    }
    out.appendChar('"');
}

JsonBuilder& JsonBuilder::addString(const char* key, const char* value) {
    writeKey(key);
    escapeString(value, buf);
    return *this;
}

JsonBuilder& JsonBuilder::addInt(const char* key, int value) {
    writeKey(key);
    buf.appendInt(value);
    return *this;
}

JsonBuilder& JsonBuilder::addLong(const char* key, long long value) {
    writeKey(key);
    char tmp[24];
    int idx = 0;
    long long v = value;
    if (v < 0) { tmp[idx++] = '-'; v = -v; }
    if (v == 0) { tmp[idx++] = '0'; }
    else {
        char digits[22];
        int dIdx = 0;
        while (v > 0) { digits[dIdx++] = '0' + (int)(v % 10); v /= 10; }
        for (int i = dIdx - 1; i >= 0; i--) tmp[idx++] = digits[i];
    }
    tmp[idx] = '\0';
    buf.append(tmp);
    return *this;
}

JsonBuilder& JsonBuilder::addBool(const char* key, bool value) {
    writeKey(key);
    buf.append(value ? "true" : "false");
    return *this;
}

JsonBuilder& JsonBuilder::addNull(const char* key) {
    writeKey(key);
    buf.append("null");
    return *this;
}

JsonBuilder& JsonBuilder::addRaw(const char* key, const char* rawJson) {
    writeKey(key);
    buf.append(rawJson);
    return *this;
}

JsonBuilder& JsonBuilder::beginArray(const char* key) {
    writeKey(key);
    buf.appendChar('[');
    inArray = true;
    firstArrayItem = true;
    return *this;
}

JsonBuilder& JsonBuilder::endArray() {
    buf.appendChar(']');
    inArray = false;
    return *this;
}

JsonBuilder& JsonBuilder::arrayItemString(const char* value) {
    if (!firstArrayItem) buf.appendChar(',');
    firstArrayItem = false;
    escapeString(value, buf);
    return *this;
}

JsonBuilder& JsonBuilder::arrayItemInt(int value) {
    if (!firstArrayItem) buf.appendChar(',');
    firstArrayItem = false;
    buf.appendInt(value);
    return *this;
}

JsonBuilder& JsonBuilder::arrayItemRaw(const char* rawJson) {
    if (!firstArrayItem) buf.appendChar(',');
    firstArrayItem = false;
    buf.append(rawJson);
    return *this;
}

const char* JsonBuilder::finalize() {
    if (!finalized) { buf.appendChar('}'); finalized = true; }
    return buf.cstr();
}
