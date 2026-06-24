#ifndef STRINGPTRARRAY_H
#define STRINGPTRARRAY_H

class MyString;

class StringPtrArray {
private:
  MyString **data;
  int count;
  int cap;

  void grow() {
    int nc = cap * 2;
    MyString **nd = new MyString *[nc];
    for (int i = 0; i < count; i++) nd[i] = data[i];
    delete[] data;
    data = nd;
    cap = nc;
  }

public:
  StringPtrArray() : count(0), cap(4) { data = new MyString *[cap]; }

  StringPtrArray(const StringPtrArray &other) : count(other.count), cap(other.cap) {
    data = new MyString *[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
  }

  ~StringPtrArray() { delete[] data; }

  StringPtrArray &operator=(const StringPtrArray &other) {
    if (this == &other) return *this;
    delete[] data;
    count = other.count;
    cap = other.cap;
    data = new MyString *[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
    return *this;
  }

  int size() const { return count; }
  bool isEmpty() const { return count == 0; }

  void push(MyString *value) {
    if (count == cap) grow();
    data[count++] = value;
  }

  MyString *pop() { return data[--count]; }

  MyString *get(int index) const {
    if (index < 0 || index >= count) return data[0];
    return data[index];
  }

  void set(int index, MyString *value) {
    if (index < 0 || index >= count) return;
    data[index] = value;
  }

  void removeAt(int index) {
    if (index < 0 || index >= count) return;
    for (int i = index; i < count - 1; i++) data[i] = data[i + 1];
    count--;
  }

  void clear() { count = 0; }
};

#endif
