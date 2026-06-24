#include "TestCase.h"
#include "../ds/StringPtrArray.h"

TestCase::TestCase(int idx, const char *inp, const char *exp)
    : index(idx), input(inp), expectedOutput(exp) {}

TestCase::TestCase(const TestCase &o)
    : index(o.index), input(o.input), expectedOutput(o.expectedOutput) {}

TestCase &TestCase::operator=(const TestCase &o) {
  if (this == &o) return *this;
  index = o.index;
  input = o.input;
  expectedOutput = o.expectedOutput;
  return *this;
}

TestCase::~TestCase() {}

int TestCase::getIndex() const { return index; }
const char *TestCase::getInput() const { return input.cstr(); }
const char *TestCase::getExpectedOutput() const { return expectedOutput.cstr(); }

void TestCase::serialize(MyString &out) const {
  out.append("INDEX:");
  out.appendInt(index);
  out.appendChar('\n');
  out.append("INPUT_LEN:");
  out.appendInt(input.length());
  out.appendChar('\n');
  out.append("INPUT:");
  out.append(input);
  out.appendChar('\n');
  out.append("EXPECTED_LEN:");
  out.appendInt(expectedOutput.length());
  out.appendChar('\n');
  out.append("EXPECTED:");
  out.append(expectedOutput);
  out.appendChar('\n');
}

bool TestCase::deserialize(const char *data) {
  if (!data) return false;
  MyString raw(data);
  StringPtrArray lines;
  raw.split('\n', lines);

  bool gotIdx = false, gotIn = false, gotExp = false;

  for (int i = 0; i < lines.size(); i++) {
    const char *line = lines.get(i)->cstr();
    if (lines.get(i)->startsWith("INDEX:")) {
      index = MyString(line + 6).toInt();
      gotIdx = true;
    } else if (lines.get(i)->startsWith("INPUT:")) {
      input.assign(line + 6);
      gotIn = true;
    } else if (lines.get(i)->startsWith("EXPECTED:")) {
      expectedOutput.assign(line + 9);
      gotExp = true;
    }
  }

  for (int i = 0; i < lines.size(); i++) delete lines.get(i);
  return gotIdx && gotIn && gotExp;
}
