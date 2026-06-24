#ifndef EVALUATIONENGINE_H
#define EVALUATIONENGINE_H

#include "../ds/MyString.h"
#include "../ds/StringPtrArray.h"
#include "../ds/IntArray.h"
#include "../domain/Problem.h"
#include "../domain/Submission.h"

class EvaluationEngine {
private:
  MyString tempDir;
  MyString compilerPath;
  bool compilerOk;

  bool readFileContents(const char *path, MyString &out);
  void extractParamNames(Problem *problem, StringPtrArray &names);
  void buildTestHarness(Problem *problem, const char *userCode, MyString &out);

public:
  EvaluationEngine(const char *tempDirPath);
  ~EvaluationEngine();

  bool init();
  void evaluate(Problem *problem, const char *userCode, Submission &outSubmission);
};

#endif
