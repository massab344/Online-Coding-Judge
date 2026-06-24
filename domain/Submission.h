#ifndef SUBMISSION_H
#define SUBMISSION_H

#include "../ds/MyString.h"
#include "../interfaces/ISerializable.h"

class Submission : public ISerializable {
private:
  int problemId;
  MyString code;
  MyString verdict;
  MyString compilerOutput;
  MyString failedTestInput;
  MyString failedTestExpected;
  MyString failedTestActual;
  long long timestamp;
  int attemptNumber;

public:
  Submission(int problemId, const char *code, int attemptNumber);
  Submission(const Submission &other);
  Submission &operator=(const Submission &other);
  ~Submission();

  int getProblemId() const;
  const char *getCode() const;
  const char *getVerdict() const;
  const char *getCompilerOutput() const;
  const char *getFailedTestInput() const;
  const char *getFailedTestExpected() const;
  const char *getFailedTestActual() const;
  long long getTimestamp() const;
  int getAttemptNumber() const;

  void setVerdict(const char *v);
  void setCompilerOutput(const char *co);
  void setFailureDetails(const char *input, const char *expected, const char *actual);

  void serialize(MyString &out) const override;
  bool deserialize(const char *data) override;
};

#endif
