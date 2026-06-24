#ifndef INTARRAYPTRARRAY_H
#define INTARRAYPTRARRAY_H

class IntArray;

class IntArrayPtrArray {
private:
  IntArray **data;
  int count;
  int cap;

  void grow() {
    int nc = cap * 2;
    IntArray **nd = new IntArray *[nc];
    for (int i = 0; i < count; i++) nd[i] = data[i];
    delete[] data;
    data = nd;
    cap = nc;
  }

public:
  IntArrayPtrArray() : count(0), cap(4) { data = new IntArray *[cap]; }

  IntArrayPtrArray(const IntArrayPtrArray &other) : count(other.count), cap(other.cap) {
    data = new IntArray *[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
  }

  ~IntArrayPtrArray() { delete[] data; }

  IntArrayPtrArray &operator=(const IntArrayPtrArray &other) {
    if (this == &other) return *this;
    delete[] data;
    count = other.count;
    cap = other.cap;
    data = new IntArray *[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
    return *this;
  }

  int size() const { return count; }

  void push(IntArray *value) {
    if (count == cap) grow();
    data[count++] = value;
  }

  IntArray *get(int index) const {
    if (index < 0 || index >= count) return data[0];
    return data[index];
  }

  void clear() { count = 0; }
};

#endif
