#ifndef BOOLARRAY_H
#define BOOLARRAY_H

class BoolArray {
private:
  bool *data;
  int count;
  int cap;

  void grow() {
    int nc = cap * 2;
    bool *nd = new bool[nc];
    for (int i = 0; i < count; i++) nd[i] = data[i];
    delete[] data;
    data = nd;
    cap = nc;
  }

public:
  BoolArray() : count(0), cap(4) { data = new bool[cap]; }

  BoolArray(const BoolArray &other) : count(other.count), cap(other.cap) {
    data = new bool[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
  }

  ~BoolArray() { delete[] data; }

  BoolArray &operator=(const BoolArray &other) {
    if (this == &other) return *this;
    delete[] data;
    count = other.count;
    cap = other.cap;
    data = new bool[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
    return *this;
  }

  int size() const { return count; }

  void push(bool value) {
    if (count == cap) grow();
    data[count++] = value;
  }

  bool get(int index) const {
    if (index < 0 || index >= count) return false;
    return data[index];
  }

  void set(int index, bool value) {
    if (index < 0 || index >= count) return;
    data[index] = value;
  }

  void clear() { count = 0; }
};

#endif
