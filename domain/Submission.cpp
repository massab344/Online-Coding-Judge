#include "Submission.h"
#include "../ds/StringPtrArray.h"
#include <ctime>

Submission::Submission(int pid, const char *c, int attempt)
    : problemId(pid), code(c), verdict("PENDING"), attemptNumber(attempt) {
  timestamp = (long long)time(0); // epoch seconds
}

Submission::Submission(const Submission &o)
    : problemId(o.problemId), code(o.code), verdict(o.verdict),
      compilerOutput(o.compilerOutput), failedTestInput(o.failedTestInput),
      failedTestExpected(o.failedTestExpected), failedTestActual(o.failedTestActual),
      timestamp(o.timestamp), attemptNumber(o.attemptNumber) {}

Submission &Submission::operator=(const Submission &o) {
  if (this == &o) return *this;
  problemId = o.problemId;
  code = o.code;
  verdict = o.verdict;
  compilerOutput = o.compilerOutput;
  failedTestInput = o.failedTestInput;
  failedTestExpected = o.failedTestExpected;
  failedTestActual = o.failedTestActual;
  timestamp = o.timestamp;
  attemptNumber = o.attemptNumber;
  return *this;
}

Submission::~Submission() {}

int Submission::getProblemId() const { return problemId; }
const char *Submission::getCode() const { return code.cstr(); }
const char *Submission::getVerdict() const { return verdict.cstr(); }
const char *Submission::getCompilerOutput() const { return compilerOutput.cstr(); }
const char *Submission::getFailedTestInput() const { return failedTestInput.cstr(); }
const char *Submission::getFailedTestExpected() const { return failedTestExpected.cstr(); }
const char *Submission::getFailedTestActual() const { return failedTestActual.cstr(); }
long long Submission::getTimestamp() const { return timestamp; }
int Submission::getAttemptNumber() const { return attemptNumber; }

void Submission::setVerdict(const char *v) { verdict.assign(v); }
void Submission::setCompilerOutput(const char *co) { compilerOutput.assign(co); }
// store details of first failed test case
void Submission::setFailureDetails(const char *input, const char *expected, const char *actual) {
  failedTestInput.assign(input);
  failedTestExpected.assign(expected);
  failedTestActual.assign(actual);
}

void Submission::serialize(MyString &out) const {
  MyString tsBuf;
  MyString::fromLong(timestamp, tsBuf);

  out.append("PROBLEM_ID:");
  out.appendInt(problemId);
  out.appendChar('\n');
  out.append("ATTEMPT:");
  out.appendInt(attemptNumber);
  out.appendChar('\n');
  out.append("TIMESTAMP:");
  out.append(tsBuf);
  out.appendChar('\n');
  out.append("VERDICT:");
  out.append(verdict);
  out.appendChar('\n');
  out.append("COMPILER_LEN:");
  out.appendInt(compilerOutput.length());
  out.appendChar('\n');
  out.append("COMPILER:");
  out.append(compilerOutput);
  out.appendChar('\n');
  out.append("FAILED_INPUT_LEN:");
  out.appendInt(failedTestInput.length());
  out.appendChar('\n');
  out.append("FAILED_INPUT:");
  out.append(failedTestInput);
  out.appendChar('\n');
  out.append("FAILED_EXPECTED_LEN:");
  out.appendInt(failedTestExpected.length());
  out.appendChar('\n');
  out.append("FAILED_EXPECTED:");
  out.append(failedTestExpected);
  out.appendChar('\n');
  out.append("FAILED_ACTUAL_LEN:");
  out.appendInt(failedTestActual.length());
  out.appendChar('\n');
  out.append("FAILED_ACTUAL:");
  out.append(failedTestActual);
  out.appendChar('\n');
  out.append("CODE_LEN:");
  out.appendInt(code.length());
  out.appendChar('\n');
  out.append("CODE:");
  out.append(code);
  out.appendChar('\n');
}

bool Submission::deserialize(const char *data) {
  if (!data) return false;
  MyString raw(data);
  StringPtrArray lines;
  raw.split('\n', lines);

  bool gotPid = false, gotAttempt = false;

  int compilerLen = 0, failedInputLen = 0, failedExpectedLen = 0;
  int failedActualLen = 0, codeLen = 0;

  for (int i = 0; i < lines.size(); i++) {
    const char *line = lines.get(i)->cstr();
    if (lines.get(i)->startsWith("PROBLEM_ID:")) {
      problemId = MyString(line + 11).toInt();
      gotPid = true;
    } else if (lines.get(i)->startsWith("ATTEMPT:")) {
      attemptNumber = MyString(line + 8).toInt();
      gotAttempt = true;
    } else if (lines.get(i)->startsWith("TIMESTAMP:")) {
      timestamp = MyString(line + 10).toLong();
    } else if (lines.get(i)->startsWith("VERDICT:")) {
      verdict.assign(line + 8);
    } else if (lines.get(i)->startsWith("COMPILER_LEN:")) {
      compilerLen = MyString(line + 13).toInt();
    } else if (lines.get(i)->startsWith("COMPILER:")) {
      MyString content(line + 9);
      for (int j = i + 1; j < lines.size() && content.length() < compilerLen; j++) {
        content.appendChar('\n');
        content.append(*lines.get(j));
        i = j;
      }
      compilerOutput.assign(content.cstr());
    } else if (lines.get(i)->startsWith("FAILED_INPUT_LEN:")) {
      failedInputLen = MyString(line + 17).toInt();
    } else if (lines.get(i)->startsWith("FAILED_INPUT:")) {
      MyString content(line + 13);
      for (int j = i + 1; j < lines.size() && content.length() < failedInputLen; j++) {
        content.appendChar('\n');
        content.append(*lines.get(j));
        i = j;
      }
      failedTestInput.assign(content.cstr());
    } else if (lines.get(i)->startsWith("FAILED_EXPECTED_LEN:")) {
      failedExpectedLen = MyString(line + 20).toInt();
    } else if (lines.get(i)->startsWith("FAILED_EXPECTED:")) {
      MyString content(line + 16);
      for (int j = i + 1; j < lines.size() && content.length() < failedExpectedLen; j++) {
        content.appendChar('\n');
        content.append(*lines.get(j));
        i = j;
      }
      failedTestExpected.assign(content.cstr());
    } else if (lines.get(i)->startsWith("FAILED_ACTUAL_LEN:")) {
      failedActualLen = MyString(line + 18).toInt();
    } else if (lines.get(i)->startsWith("FAILED_ACTUAL:")) {
      MyString content(line + 14);
      for (int j = i + 1; j < lines.size() && content.length() < failedActualLen; j++) {
        content.appendChar('\n');
        content.append(*lines.get(j));
        i = j;
      }
      failedTestActual.assign(content.cstr());
    } else if (lines.get(i)->startsWith("CODE_LEN:")) {
      codeLen = MyString(line + 9).toInt();
    } else if (lines.get(i)->startsWith("CODE:")) {
      MyString content(line + 5);
      for (int j = i + 1; j < lines.size() && content.length() < codeLen; j++) {
        content.appendChar('\n');
        content.append(*lines.get(j));
        i = j;
      }
      code.assign(content.cstr());
    }
  }

  for (int i = 0; i < lines.size(); i++) delete lines.get(i);
  return gotPid && gotAttempt;
}
