#ifndef CONTESTMAP_H
#define CONTESTMAP_H

#include "MyString.h"
#include "StringPtrArray.h"

class Contest;

class ContestMap {
private:
  struct Entry {
    MyString key;
    Contest *value;
    Entry *next;
    Entry(const char *k, Contest *v) : key(k), value(v), next(0) {}
  };

  Entry **buckets;
  int bucketCount;
  int entryCount;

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
  ContestMap() : bucketCount(16), entryCount(0) {
    buckets = new Entry *[bucketCount];
    for (int i = 0; i < bucketCount; i++) buckets[i] = 0;
  }

  ~ContestMap() {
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

  ContestMap(const ContestMap &other) : bucketCount(other.bucketCount), entryCount(other.entryCount) {
    buckets = new Entry *[bucketCount];
    for (int i = 0; i < bucketCount; i++) {
      buckets[i] = 0;
      Entry *cur = other.buckets[i];
      Entry *prev = 0;
      while (cur) {
        Entry *e = new Entry(cur->key.cstr(), cur->value);
        if (!prev) buckets[i] = e;
        else prev->next = e;
        prev = e;
        cur = cur->next;
      }
    }
  }

  ContestMap &operator=(const ContestMap &other) {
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
        Entry *e = new Entry(cur->key.cstr(), cur->value);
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

  void put(const char *key, Contest *value) {
    int idx = bucketIndex(key);
    Entry *cur = buckets[idx];
    while (cur) {
      if (cur->key.equals(key)) { cur->value = value; return; }
      cur = cur->next;
    }
    Entry *e = new Entry(key, value);
    e->next = buckets[idx];
    buckets[idx] = e;
    entryCount++;
    if (entryCount > bucketCount * 3 / 4) rehash();
  }

  bool get(const char *key, Contest *&outValue) const {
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
