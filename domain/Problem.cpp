#include "Problem.h"

// parse types from function sig string
void Problem::parseParamTypes() {
  freeParamTypes();
  int sigLen = functionSignature.length();
  const char *sig = functionSignature.cstr();

  int parenStart = -1;
  for (int i = 0; i < sigLen; i++) {
    if (sig[i] == '(') { parenStart = i; break; }
  }
  if (parenStart < 0) return;

  int parenEnd = -1;
  for (int i = sigLen - 1; i > parenStart; i--) {
    if (sig[i] == ')') { parenEnd = i; break; }
  }
  if (parenEnd < 0) return;

  MyString inner;
  functionSignature.substring(parenStart + 1, parenEnd, inner);
  if (inner.length() == 0) return;

  StringPtrArray params;
  inner.split(',', params);

  for (int i = 0; i < params.size(); i++) {
    params.get(i)->trim();
    const char *p = params.get(i)->cstr();
    int plen = params.get(i)->length();

    bool hasArray = plen >= 2 && p[plen - 1] == ']' && p[plen - 2] == '[';

    int searchEnd = hasArray ? plen - 2 : plen;
    int lastSpace = -1;
    for (int j = searchEnd - 1; j >= 0; j--) {
      if (p[j] == ' ') { lastSpace = j; break; }
    }

    MyString *ptype = 0;
    if (lastSpace > 0) {
      ptype = new MyString();
      params.get(i)->substring(0, lastSpace, *ptype);
      ptype->trim();
      if (hasArray) ptype->append("[]");
    } else {
      ptype = new MyString(p);
    }
    paramTypes.push(ptype);
    delete params.get(i);
  }
}

void Problem::freeParamTypes() {
  for (int i = 0; i < paramTypes.size(); i++) delete paramTypes.get(i);
  paramTypes.clear();
}

void Problem::freeTestCases() {
  for (int i = 0; i < testCases.size(); i++) delete testCases.get(i);
  testCases.clear();
}

Problem::Problem(int id, const char *t, const char *desc, int diff,
                 const char *funcSig, const char *retType)
    : id(id), title(t), description(desc), difficulty(diff),
      functionSignature(funcSig), returnType(retType) {
  parseParamTypes();
}

Problem::Problem(const Problem &o)
    : id(o.id), title(o.title), description(o.description),
      difficulty(o.difficulty), functionSignature(o.functionSignature),
      returnType(o.returnType) {
  for (int i = 0; i < o.paramTypes.size(); i++)
    paramTypes.push(new MyString(*o.paramTypes.get(i)));
  for (int i = 0; i < o.testCases.size(); i++)
    testCases.push(new TestCase(*o.testCases.get(i)));
}

Problem &Problem::operator=(const Problem &o) {
  if (this == &o) return *this;
  freeParamTypes();
  freeTestCases();
  id = o.id;
  title = o.title;
  description = o.description;
  difficulty = o.difficulty;
  functionSignature = o.functionSignature;
  returnType = o.returnType;
  for (int i = 0; i < o.paramTypes.size(); i++)
    paramTypes.push(new MyString(*o.paramTypes.get(i)));
  for (int i = 0; i < o.testCases.size(); i++)
    testCases.push(new TestCase(*o.testCases.get(i)));
  return *this;
}

Problem::~Problem() {
  freeParamTypes();
  freeTestCases();
}

int Problem::getId() const { return id; }
const char *Problem::getTitle() const { return title.cstr(); }
const char *Problem::getDescription() const { return description.cstr(); }
int Problem::getDifficulty() const { return difficulty; }
const char *Problem::getFunctionSignature() const { return functionSignature.cstr(); }
const char *Problem::getReturnType() const { return returnType.cstr(); }
int Problem::getParamCount() const { return paramTypes.size(); }

const char *Problem::getParamType(int i) const {
  if (i < 0 || i >= paramTypes.size()) return "";
  return paramTypes.get(i)->cstr();
}

void Problem::addTestCase(TestCase *tc) { testCases.push(tc); }
int Problem::getTestCaseCount() const { return testCases.size(); }
TestCase *Problem::getTestCase(int i) const {
  if (i < 0 || i >= testCases.size()) return 0;
  return testCases.get(i);
}

void Problem::setDescription(const char *desc) { description.assign(desc); }

void Problem::serialize(MyString &out) const {
  out.append("ID:");
  char idbuf[8];
  idbuf[0] = '0' + (id / 100) % 10;
  idbuf[1] = '0' + (id / 10) % 10;
  idbuf[2] = '0' + id % 10;
  idbuf[3] = '\0';
  out.append(idbuf);
  out.appendChar('\n');
  out.append("TITLE:");
  out.append(title);
  out.appendChar('\n');
  out.append("DIFFICULTY:");
  out.appendInt(difficulty);
  out.appendChar('\n');
  out.append("FUNC_SIG:");
  out.append(functionSignature);
  out.appendChar('\n');
  out.append("RETURN_TYPE:");
  out.append(returnType);
  out.appendChar('\n');
}

// load from VFS text format
bool Problem::deserialize(const char *data) {
  if (!data) return false;
  MyString raw(data);
  StringPtrArray lines;
  raw.split('\n', lines);

  bool gotId = false, gotTitle = false, gotDiff = false;

  for (int i = 0; i < lines.size(); i++) {
    const char *line = lines.get(i)->cstr();
    if (lines.get(i)->startsWith("ID:")) {
      id = MyString(line + 3).toInt();
      gotId = true;
    } else if (lines.get(i)->startsWith("TITLE:")) {
      title.assign(line + 6);
      gotTitle = true;
    } else if (lines.get(i)->startsWith("DIFFICULTY:")) {
      difficulty = MyString(line + 11).toInt();
      gotDiff = true;
    } else if (lines.get(i)->startsWith("FUNC_SIG:")) {
      functionSignature.assign(line + 9);
      parseParamTypes();
    } else if (lines.get(i)->startsWith("RETURN_TYPE:")) {
      returnType.assign(line + 12);
    }
  }

  for (int i = 0; i < lines.size(); i++) delete lines.get(i);
  return gotId && gotTitle && gotDiff;
}
