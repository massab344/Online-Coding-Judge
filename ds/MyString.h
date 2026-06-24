#ifndef MYSTRING_H
#define MYSTRING_H

class StringPtrArray;

// custom string class (cant use std::string)
class MyString {
private:
  char *data;
  int len;
  int cap;

  void grow(int needed); // resize internal buffer

  static int slen(const char *s);
  static void scpy(char *dst, const char *src, int n);
  static int scmp(const char *a, const char *b);

public:
  MyString();
  MyString(const char *s);
  MyString(const MyString &other);
  ~MyString();
  MyString &operator=(const MyString &other);

  int length() const;
  const char *cstr() const;
  void clear();

  void append(const char *s);
  void append(const MyString &other);
  void appendChar(char c);
  void appendInt(int n);
  void assign(const char *s);

  bool equals(const char *s) const;
  bool equals(const MyString &other) const;
  bool startsWith(const char *prefix) const;
  bool endsWith(const char *suffix) const;
  bool contains(const char *needle) const;

  int indexOf(char c, int from = 0) const;
  void substring(int start, int end, MyString &out) const;
  void split(char delim, StringPtrArray &out) const;
  void trim();

  // conversion stuff
  int toInt() const;
  long long toLong() const;
  static void fromInt(int n, MyString &out);
  static void fromLong(long long n, MyString &out);
};

#endif
