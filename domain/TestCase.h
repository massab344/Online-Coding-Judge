#ifndef TESTCASE_H
#define TESTCASE_H

#include "../ds/MyString.h"
#include "../interfaces/ISerializable.h"

class TestCase : public ISerializable {
private:
  int index;
  MyString input;
  MyString expectedOutput;

public:
  TestCase(int index, const char *input, const char *expected);
  TestCase(const TestCase &other);
  TestCase &operator=(const TestCase &other);
  ~TestCase();

  int getIndex() const;
  const char *getInput() const;
  const char *getExpectedOutput() const;

  void serialize(MyString &out) const override;
  bool deserialize(const char *data) override;
};

#endif
