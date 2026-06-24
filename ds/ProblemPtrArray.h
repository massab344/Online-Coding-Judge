#ifndef PROBLEMPTRARRAY_H
#define PROBLEMPTRARRAY_H

class Problem;

class ProblemPtrArray {
private:
  Problem **data;
  int count;
  int cap;

  void grow() {
    int nc = cap * 2;
    Problem **nd = new Problem *[nc];
    for (int i = 0; i < count; i++) nd[i] = data[i];
    delete[] data;
    data = nd;
    cap = nc;
  }

public:
  ProblemPtrArray() : count(0), cap(4) { data = new Problem *[cap]; }

  ProblemPtrArray(const ProblemPtrArray &other) : count(other.count), cap(other.cap) {
    data = new Problem *[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
  }

  ~ProblemPtrArray() { delete[] data; }

  ProblemPtrArray &operator=(const ProblemPtrArray &other) {
    if (this == &other) return *this;
    delete[] data;
    count = other.count;
    cap = other.cap;
    data = new Problem *[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
    return *this;
  }

  int size() const { return count; }
  bool isEmpty() const { return count == 0; }

  void push(Problem *value) {
    if (count == cap) grow();
    data[count++] = value;
  }

  Problem *get(int index) const {
    if (index < 0 || index >= count) return data[0];
    return data[index];
  }

  void set(int index, Problem *value) {
    if (index < 0 || index >= count) return;
    data[index] = value;
  }

  void clear() { count = 0; }
};

#endif
