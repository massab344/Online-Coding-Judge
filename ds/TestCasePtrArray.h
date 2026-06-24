#ifndef TESTCASEPTRARRAY_H
#define TESTCASEPTRARRAY_H

class TestCase;

class TestCasePtrArray {
private:
  TestCase **data;
  int count;
  int cap;

  void grow() {
    int nc = cap * 2;
    TestCase **nd = new TestCase *[nc];
    for (int i = 0; i < count; i++) nd[i] = data[i];
    delete[] data;
    data = nd;
    cap = nc;
  }

public:
  TestCasePtrArray() : count(0), cap(4) { data = new TestCase *[cap]; }

  TestCasePtrArray(const TestCasePtrArray &other) : count(other.count), cap(other.cap) {
    data = new TestCase *[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
  }

  ~TestCasePtrArray() { delete[] data; }

  TestCasePtrArray &operator=(const TestCasePtrArray &other) {
    if (this == &other) return *this;
    delete[] data;
    count = other.count;
    cap = other.cap;
    data = new TestCase *[cap];
    for (int i = 0; i < count; i++) data[i] = other.data[i];
    return *this;
  }

  int size() const { return count; }

  void push(TestCase *value) {
    if (count == cap) grow();
    data[count++] = value;
  }

  TestCase *get(int index) const {
    if (index < 0 || index >= count) return data[0];
    return data[index];
  }

  void clear() { count = 0; }
};

#endif
