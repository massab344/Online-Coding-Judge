#include "MyString.h"
#include "StringPtrArray.h"

int MyString::slen(const char *s) {
  if (!s) return 0;
  int l = 0;
  while (s[l]) l++;
  return l;
}

void MyString::scpy(char *dst, const char *src, int n) {
  for (int i = 0; i < n; i++) dst[i] = src[i];
}

int MyString::scmp(const char *a, const char *b) {
  if (!a && !b) return 0;
  if (!a) return -1;
  if (!b) return 1;
  int i = 0;
  while (a[i] && b[i]) {
    if (a[i] != b[i]) return a[i] - b[i];
    i++;
  }
  return a[i] - b[i];
}

void MyString::grow(int needed) {
  int newCap = cap * 2;
  if (newCap < needed) newCap = needed;
  char *nd = new char[newCap];
  scpy(nd, data, len);
  nd[len] = '\0';
  delete[] data;
  data = nd;
  cap = newCap;
}

MyString::MyString() {
  cap = 1;
  len = 0;
  data = new char[1];
  data[0] = '\0';
}

MyString::MyString(const char *s) {
  if (!s) {
    cap = 1; len = 0;
    data = new char[1];
    data[0] = '\0';
    return;
  }
  len = slen(s);
  cap = len + 1;
  data = new char[cap];
  scpy(data, s, len);
  data[len] = '\0';
}

MyString::MyString(const MyString &other) {
  len = other.len;
  cap = other.cap;
  data = new char[cap];
  scpy(data, other.data, len);
  data[len] = '\0';
}

MyString::~MyString() { delete[] data; }

MyString &MyString::operator=(const MyString &other) {
  if (this == &other) return *this;
  delete[] data;
  len = other.len;
  cap = other.cap;
  data = new char[cap];
  scpy(data, other.data, len);
  data[len] = '\0';
  return *this;
}

int MyString::length() const { return len; }
const char *MyString::cstr() const { return data; }

void MyString::clear() {
  len = 0;
  data[0] = '\0';
}

void MyString::append(const char *s) {
  if (!s) return;
  int sl = slen(s);
  if (sl == 0) return;
  int needed = len + sl + 1;
  if (needed > cap) grow(needed);
  scpy(data + len, s, sl);
  len += sl;
  data[len] = '\0';
}

void MyString::append(const MyString &other) { append(other.data); }

void MyString::appendChar(char c) {
  if (len + 2 > cap) grow(len + 2);
  data[len++] = c;
  data[len] = '\0';
}

void MyString::appendInt(int n) {
  char buf[20];
  if (n == -2147483648) { append("-2147483648"); return; }
  bool neg = false;
  if (n < 0) { neg = true; n = -n; }
  if (n == 0) { buf[0] = '0'; buf[1] = '\0'; append(buf); return; }
  int idx = 0;
  while (n > 0) { buf[idx++] = '0' + (n % 10); n /= 10; }
  if (neg) buf[idx++] = '-';
  for (int i = 0; i < idx / 2; i++) {
    char t = buf[i]; buf[i] = buf[idx - 1 - i]; buf[idx - 1 - i] = t;
  }
  buf[idx] = '\0';
  append(buf);
}

void MyString::assign(const char *s) {
  if (!s) { clear(); return; }
  int sl = slen(s);
  if (sl + 1 > cap) {
    delete[] data;
    cap = sl + 1;
    data = new char[cap];
  }
  scpy(data, s, sl);
  len = sl;
  data[len] = '\0';
}

bool MyString::equals(const char *s) const { return scmp(data, s) == 0; }
bool MyString::equals(const MyString &other) const { return scmp(data, other.data) == 0; }

bool MyString::startsWith(const char *prefix) const {
  if (!prefix) return true;
  int pl = slen(prefix);
  if (pl > len) return false;
  for (int i = 0; i < pl; i++)
    if (data[i] != prefix[i]) return false;
  return true;
}

bool MyString::endsWith(const char *suffix) const {
  if (!suffix) return true;
  int sl = slen(suffix);
  if (sl > len) return false;
  for (int i = 0; i < sl; i++)
    if (data[len - sl + i] != suffix[i]) return false;
  return true;
}

bool MyString::contains(const char *needle) const {
  if (!needle) return false;
  int nl = slen(needle);
  if (nl == 0) return true;
  if (nl > len) return false;
  for (int i = 0; i <= len - nl; i++) {
    bool match = true;
    for (int j = 0; j < nl; j++) {
      if (data[i + j] != needle[j]) { match = false; break; }
    }
    if (match) return true;
  }
  return false;
}

int MyString::indexOf(char c, int from) const {
  for (int i = from; i < len; i++)
    if (data[i] == c) return i;
  return -1;
}

void MyString::substring(int start, int end, MyString &out) const {
  if (start < 0) start = 0;
  if (end > len) end = len;
  if (start >= end) { out.clear(); return; }
  int sl = end - start;
  char *buf = new char[sl + 1];
  scpy(buf, data + start, sl);
  buf[sl] = '\0';
  out.assign(buf);
  delete[] buf;
}

void MyString::split(char delim, StringPtrArray &out) const {
  int start = 0;
  for (int i = 0; i <= len; i++) {
    if (i == len || data[i] == delim) {
      char *seg = new char[i - start + 1];
      scpy(seg, data + start, i - start);
      seg[i - start] = '\0';
      out.push(new MyString(seg));
      delete[] seg;
      start = i + 1;
    }
  }
}

void MyString::trim() {
  int s = 0;
  while (s < len && (data[s] == ' ' || data[s] == '\t' || data[s] == '\n' || data[s] == '\r')) s++;
  int e = len - 1;
  while (e >= s && (data[e] == ' ' || data[e] == '\t' || data[e] == '\n' || data[e] == '\r')) e--;
  int nl = e - s + 1;
  if (nl <= 0) { clear(); return; }
  if (s > 0) {
    for (int i = 0; i < nl; i++) data[i] = data[s + i];
  }
  len = nl;
  data[len] = '\0';
}

int MyString::toInt() const {
  int r = 0, i = 0;
  bool neg = false;
  if (len > 0 && data[0] == '-') { neg = true; i = 1; }
  while (i < len && data[i] >= '0' && data[i] <= '9') {
    r = r * 10 + (data[i] - '0');
    i++;
  }
  return neg ? -r : r;
}

long long MyString::toLong() const {
  long long r = 0;
  int i = 0;
  bool neg = false;
  if (len > 0 && data[0] == '-') { neg = true; i = 1; }
  while (i < len && data[i] >= '0' && data[i] <= '9') {
    r = r * 10 + (data[i] - '0');
    i++;
  }
  return neg ? -r : r;
}

void MyString::fromInt(int n, MyString &out) {
  out.clear();
  out.appendInt(n);
}

void MyString::fromLong(long long n, MyString &out) {
  out.clear();
  char buf[24];
  if (n == (-9223372036854775807LL - 1)) { out.append("-9223372036854775808"); return; }
  bool neg = false;
  if (n < 0) { neg = true; n = -n; }
  if (n == 0) { out.append("0"); return; }
  int idx = 0;
  while (n > 0) { buf[idx++] = '0' + (int)(n % 10); n /= 10; }
  if (neg) buf[idx++] = '-';
  for (int i = 0; i < idx / 2; i++) {
    char t = buf[i]; buf[i] = buf[idx - 1 - i]; buf[idx - 1 - i] = t;
  }
  buf[idx] = '\0';
  out.append(buf);
}
