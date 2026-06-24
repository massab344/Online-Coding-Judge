#ifndef PROBLEM_H
#define PROBLEM_H

#include "../ds/MyString.h"
#include "../ds/StringPtrArray.h"
#include "../ds/TestCasePtrArray.h"
#include "../interfaces/ISerializable.h"
#include "TestCase.h"

class Problem : public ISerializable {
private:
  int id;
  MyString title;
  MyString description;
  int difficulty;
  MyString functionSignature;
  MyString returnType;
  StringPtrArray paramTypes;
  TestCasePtrArray testCases;

  void parseParamTypes();
  void freeParamTypes();
  void freeTestCases();

public:
  Problem(int id, const char *title, const char *desc, int difficulty,
          const char *funcSig, const char *retType);
  Problem(const Problem &other);
  Problem &operator=(const Problem &other);
  ~Problem();

  int getId() const;
  const char *getTitle() const;
  const char *getDescription() const;
  int getDifficulty() const;
  const char *getFunctionSignature() const;
  const char *getReturnType() const;
  int getParamCount() const;
  const char *getParamType(int i) const;

  void addTestCase(TestCase *tc);
  int getTestCaseCount() const;
  TestCase *getTestCase(int i) const;

  void setDescription(const char *desc);

  void serialize(MyString &out) const override;
  bool deserialize(const char *data) override;
};

#endif
