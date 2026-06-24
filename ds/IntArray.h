#ifndef INTARRAY_H
#define INTARRAY_H

class IntArray {
private:
  int *data;
  int count;
  int cap;

  void grow() {
    int nc = cap * 2;
    int *nd = new int[nc];
    for (int i = 0; i < count; i++) nd[i] = data[i];
    delete[] data;
    data = nd;
    cap = nc;
  }

public:
  IntArray() : count(0), cap(4) { data = new int[cap]; }

  IntArray(int initialCapacity) : count(0) {
    cap = initialCapacity > 0 ? initialCapacity : 1;
    data = new int[cap];
  }

  IntArray(const IntArray &other) : count(other.count), cap(other.cap) {
    data = new int[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
  }

  ~IntArray() { delete[] data; }

  IntArray &operator=(const IntArray &other) {
    if (this == &other) return *this;
    delete[] data;
    count = other.count;
    cap = other.cap;
    data = new int[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
    return *this;
  }

  int size() const { return count; }
  bool isEmpty() const { return count == 0; }

  void push(int value) {
    if (count == cap) grow();
    data[count++] = value;
  }

  int pop() { return data[--count]; }

  int get(int index) const {
    if (index < 0 || index >= count) return data[0];
    return data[index];
  }

  void set(int index, int value) {
    if (index < 0 || index >= count) return;
    data[index] = value;
  }

  void removeAt(int index) {
    if (index < 0 || index >= count) return;
    for (int i = index; i < count - 1; i++) data[i] = data[i + 1];
    count--;
  }

  void clear() { count = 0; }

  int indexOf(int value) const {
    for (int i = 0; i < count; i++)
      if (data[i] == value) return i;
    return -1;
  }

  void swap(int i, int j) {
    if (i < 0 || i >= count || j < 0 || j >= count) return;
    int tmp = data[i];
    data[i] = data[j];
    data[j] = tmp;
  }
};

#endif
