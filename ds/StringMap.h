#ifndef STRINGMAP_H
#define STRINGMAP_H

#include "MyString.h"
#include "StringPtrArray.h"

class StringMap {
private:
  struct Entry {
    MyString key;
    MyString *value;
    Entry *next;
    Entry(const char *k, MyString *v) : key(k), value(v), next(0) {}
    ~Entry() { delete value; }
  };

  Entry **buckets;
  int bucketCount;
  int entryCount;

  // djb2 hash variant
  unsigned int hash(const char *key) const {
    unsigned int h = 5381;
    while (*key) {
      h = ((h * 33) ^ (unsigned char)*key);
      key++;
    }
    return h & 0x7FFFFFFF;
  }

  int bucketIndex(const char *key) const {
    return hash(key) % bucketCount;
  }

  // double buckets when load factor too high
  void rehash() {
    int newCount = bucketCount * 2;
    Entry **nb = new Entry *[newCount];
    for (int i = 0; i < newCount; i++) nb[i] = 0;
    for (int i = 0; i < bucketCount; i++) {
      Entry *cur = buckets[i];
      while (cur) {
        Entry *nxt = cur->next;
        int idx = hash(cur->key.cstr()) % newCount;
        cur->next = nb[idx];
        nb[idx] = cur;
        cur = nxt;
      }
    }
    delete[] buckets;
    buckets = nb;
    bucketCount = newCount;
  }

public:
  StringMap() : bucketCount(16), entryCount(0) {
    buckets = new Entry *[bucketCount];
    for (int i = 0; i < bucketCount; i++) buckets[i] = 0;
  }

  ~StringMap() {
    for (int i = 0; i < bucketCount; i++) {
      Entry *cur = buckets[i];
      while (cur) {
        Entry *nxt = cur->next;
        delete cur;
        cur = nxt;
      }
    }
    delete[] buckets;
  }

  StringMap(const StringMap &other) : bucketCount(other.bucketCount), entryCount(other.entryCount) {
    buckets = new Entry *[bucketCount];
    for (int i = 0; i < bucketCount; i++) {
      buckets[i] = 0;
      Entry *cur = other.buckets[i];
      Entry *prev = 0;
      while (cur) {
        Entry *e = new Entry(cur->key.cstr(), cur->value ? new MyString(*cur->value) : 0);
        if (!prev) buckets[i] = e;
        else prev->next = e;
        prev = e;
        cur = cur->next;
      }
    }
  }

  StringMap &operator=(const StringMap &other) {
    if (this == &other) return *this;
    for (int i = 0; i < bucketCount; i++) {
      Entry *cur = buckets[i];
      while (cur) { Entry *nxt = cur->next; delete cur; cur = nxt; }
    }
    delete[] buckets;
    bucketCount = other.bucketCount;
    entryCount = other.entryCount;
    buckets = new Entry *[bucketCount];
    for (int i = 0; i < bucketCount; i++) {
      buckets[i] = 0;
      Entry *cur = other.buckets[i];
      Entry *prev = 0;
      while (cur) {
        Entry *e = new Entry(cur->key.cstr(), cur->value ? new MyString(*cur->value) : 0);
        if (!prev) buckets[i] = e;
        else prev->next = e;
        prev = e;
        cur = cur->next;
      }
    }
    return *this;
  }

  int size() const { return entryCount; }
  bool isEmpty() const { return entryCount == 0; }

  // insert or overwrite
  void put(const char *key, MyString *value) {
    int idx = bucketIndex(key);
    Entry *cur = buckets[idx];
    while (cur) {
      if (cur->key.equals(key)) { delete cur->value; cur->value = value; return; }
      cur = cur->next;
    }
    Entry *e = new Entry(key, value);
    e->next = buckets[idx];
    buckets[idx] = e;
    entryCount++;
    if (entryCount > bucketCount * 3 / 4) rehash();
  }

  bool get(const char *key, MyString *&outValue) {
    int idx = bucketIndex(key);
    Entry *cur = buckets[idx];
    while (cur) {
      if (cur->key.equals(key)) { outValue = cur->value; cur->value = 0; return true; }
      cur = cur->next;
    }
    return false;
  }

  bool get(const char *key, MyString *&outValue) const {
    int idx = bucketIndex(key);
    Entry *cur = buckets[idx];
    while (cur) {
      if (cur->key.equals(key)) { outValue = cur->value; return true; }
      cur = cur->next;
    }
    return false;
  }

  bool peek(const char *key, MyString *&outValue) const {
    int idx = bucketIndex(key);
    Entry *cur = buckets[idx];
    while (cur) {
      if (cur->key.equals(key)) { outValue = cur->value; return true; }
      cur = cur->next;
    }
    return false;
  }

  bool contains(const char *key) const {
    int idx = bucketIndex(key);
    Entry *cur = buckets[idx];
    while (cur) {
      if (cur->key.equals(key)) return true;
      cur = cur->next;
    }
    return false;
  }

  bool remove(const char *key) {
    int idx = bucketIndex(key);
    Entry *cur = buckets[idx];
    Entry *prev = 0;
    while (cur) {
      if (cur->key.equals(key)) {
        if (prev) prev->next = cur->next;
        else buckets[idx] = cur->next;
        delete cur;
        entryCount--;
        return true;
      }
      prev = cur;
      cur = cur->next;
    }
    return false;
  }

  void keys(StringPtrArray &out) const {
    for (int i = 0; i < bucketCount; i++) {
      Entry *cur = buckets[i];
      while (cur) {
        out.push(new MyString(cur->key.cstr()));
        cur = cur->next;
      }
    }
  }

  void clear() {
    for (int i = 0; i < bucketCount; i++) {
      Entry *cur = buckets[i];
      while (cur) { Entry *nxt = cur->next; delete cur; cur = nxt; }
      buckets[i] = 0;
    }
    entryCount = 0;
  }
};

#endif
