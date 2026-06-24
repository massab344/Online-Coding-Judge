#ifndef RESULTPTRARRAY_H
#define RESULTPTRARRAY_H

class ContestResult;

class ResultPtrArray {
private:
  ContestResult **data;
  int count;
  int cap;

  void grow() {
    int nc = cap * 2;
    ContestResult **nd = new ContestResult *[nc];
    for (int i = 0; i < count; i++) nd[i] = data[i];
    delete[] data;
    data = nd;
    cap = nc;
  }

public:
  ResultPtrArray() : count(0), cap(4) { data = new ContestResult *[cap]; }

  ResultPtrArray(const ResultPtrArray &other) : count(other.count), cap(other.cap) {
    data = new ContestResult *[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
  }

  ~ResultPtrArray() { delete[] data; }

  ResultPtrArray &operator=(const ResultPtrArray &other) {
    if (this == &other) return *this;
    delete[] data;
    count = other.count;
    cap = other.cap;
    data = new ContestResult *[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
    return *this;
  }

  int size() const { return count; }

  void push(ContestResult *value) {
    if (count == cap) grow();
    data[count++] = value;
  }

  ContestResult *get(int index) const {
    if (index < 0 || index >= count) return data[0];
    return data[index];
  }

  void set(int index, ContestResult *value) {
    if (index >= 0 && index < count) data[index] = value;
  }

  void clear() { count = 0; }
};

#endif
