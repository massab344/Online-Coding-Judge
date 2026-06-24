#include "Contest.h"
#include <ctime>

Contest::Contest(ProblemBank *b, EvaluationEngine *e, PersistenceManager *p)
    : bank(b), evaluator(e), persistence(p), session(0) {}

Contest::~Contest() { delete session; }

ContestSession *Contest::getSession() const { return session; }

ContestSession *Contest::startContest(const char *username) {
  IntArray pids;
  buildQuestionSet(bank, pids);

  long long now = (long long)time(0);
  session = new ContestSession(username, getGroupLabel()[0], pids, now,
                               getTimeLimitSeconds());

  MyString serialized;
  session->serialize(serialized);
  persistence->writeContestSession(username, session->getSessionId(), serialized.cstr());

  MyString codeDir("/users/");
  codeDir.append(username);
  codeDir.append("/contests/");
  codeDir.append(session->getSessionId());
  codeDir.append("/code");
  persistence->createDirectory(codeDir.cstr(), persistence->getSuperUser());

  return session;
}

bool Contest::loadFromVfs(const char *username, const char *sessionId) {
  MyString content;
  if (!persistence->readContestSession(username, sessionId, content))
    return false;

  session = new ContestSession("", 'A', IntArray(), 0, 0);
  if (!session->deserialize(content.cstr())) {
    delete session;
    session = 0;
    return false;
  }

  for (int i = 0; i < session->getProblemCount(); i++) {
    int pid = session->getProblemIds().get(i);
    MyString code;
    if (persistence->readProblemCode(username, sessionId, pid, code))
      session->setCurrentCode(i, code.cstr());
  }
  return true;
}

void Contest::submit(int problemId, const char *code, Submission &outResult) {
  if (!session) return;
  int idx = session->findProblemIndex(problemId);
  if (idx < 0) return;
  if (session->isProblemSolved(idx)) return;

  Problem *prob = bank->getById(problemId);
  if (!prob) return;

  evaluator->evaluate(prob, code, outResult);

  if (MyString(outResult.getVerdict()).equals("AC")) {
    session->markSolved(idx);
  } else {
    session->incrementWrong(idx);
  }

  session->setCurrentCode(idx, code);
  persistence->writeProblemCode(session->getUsername(), session->getSessionId(),
                                problemId, code);
}

void Contest::saveCurrentCode(int problemId, const char *code) {
  if (!session) return;
  int idx = session->findProblemIndex(problemId);
  if (idx < 0) return;
  session->setCurrentCode(idx, code);
  persistence->writeProblemCode(session->getUsername(), session->getSessionId(),
                                problemId, code);
}

void Contest::saveState() {
  if (!session) return;
  long long now = (long long)time(0);
  long long elapsed = now - session->getStartEpoch();
  session->setElapsedSeconds(elapsed);

  MyString serialized;
  session->serialize(serialized);
  persistence->writeContestSession(session->getUsername(),
                                   session->getSessionId(), serialized.cstr());
}

void Contest::endContest(ContestResult &outResult) {
  if (!session) return;
  long long now = (long long)time(0);
  long long elapsed = now - session->getStartEpoch();
  session->setElapsedSeconds(elapsed);
  session->setEnded();

  Scorer::score(session, bank, outResult);

  MyString resSerialized;
  outResult.serialize(resSerialized);
  persistence->writeContestResult(session->getUsername(),
                                  session->getSessionId(), resSerialized.cstr());

  MyString sessSerialized;
  session->serialize(sessSerialized);
  persistence->writeContestSession(session->getUsername(),
                                   session->getSessionId(), sessSerialized.cstr());

  delete session;
  session = 0;
}
