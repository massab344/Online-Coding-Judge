#ifndef CONTEST_H
#define CONTEST_H

#include "../interfaces/IContestStrategy.h"
#include "../domain/ContestSession.h"
#include "../domain/ContestResult.h"
#include "../domain/Submission.h"
#include "ProblemBank.h"
#include "EvaluationEngine.h"
#include "PersistenceManager.h"
#include "Scorer.h"

class Contest : public IContestStrategy {
protected:
  ProblemBank *bank;
  EvaluationEngine *evaluator;
  PersistenceManager *persistence;
  ContestSession *session;

public:
  Contest(ProblemBank *b, EvaluationEngine *e, PersistenceManager *p);
  virtual ~Contest();

  ContestSession *startContest(const char *username);
  bool loadFromVfs(const char *username, const char *sessionId);
  void submit(int problemId, const char *code, Submission &outResult);
  void saveCurrentCode(int problemId, const char *code);
  void saveState();
  void endContest(ContestResult &outResult);

  ContestSession *getSession() const;
};

#endif
