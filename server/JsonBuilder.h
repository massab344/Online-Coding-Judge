#ifndef JSONBUILDER_H
#define JSONBUILDER_H

#include "../ds/MyString.h"

class JsonBuilder {
private:
    MyString buf;
    bool firstField;
    bool inArray;
    bool firstArrayItem;
    bool finalized;

    void writeComma();
    void writeKey(const char* key);
    void escapeString(const char* s, MyString& out);

public:
    JsonBuilder();

    JsonBuilder& addString(const char* key, const char* value);
    JsonBuilder& addInt(const char* key, int value);
    JsonBuilder& addLong(const char* key, long long value);
    JsonBuilder& addBool(const char* key, bool value);
    JsonBuilder& addNull(const char* key);
    JsonBuilder& addRaw(const char* key, const char* rawJson);

    JsonBuilder& beginArray(const char* key);
    JsonBuilder& endArray();
    JsonBuilder& arrayItemString(const char* value);
    JsonBuilder& arrayItemInt(int value);
    JsonBuilder& arrayItemRaw(const char* rawJson);

    const char* finalize();
};

#endif
