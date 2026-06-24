#ifndef CONTESTMANAGER_H
#define CONTESTMANAGER_H

#include "../ds/MyString.h"
#include "../ds/ContestMap.h"
#include "../ds/ResultPtrArray.h"
#include "../domain/ContestResult.h"
#include "../domain/Submission.h"
#include "Contest.h"
#include "ProblemBank.h"
#include "EvaluationEngine.h"
#include "PersistenceManager.h"

enum StartResult { START_OK, ALREADY_ACTIVE, INVALID_GROUP };

class ContestManager {
private:
  ProblemBank *bank;
  EvaluationEngine *evaluator;
  PersistenceManager *persistence;
  Volume *volume;
  ContestMap activeByUser;

public:
  ContestManager(ProblemBank *b, EvaluationEngine *e, PersistenceManager *p, Volume *v);
  ~ContestManager();

  StartResult startContest(const char *username, char groupLabel, MyString &outSessionId);
  Contest *getActive(const char *username);
  bool submit(const char *username, int problemId, const char *code, Submission &out);
  bool saveState(const char *username);
  bool endContest(const char *username, ContestResult &out);
  bool keepCode(const char *username, const char *sessionId);
  bool discardCode(const char *username, const char *sessionId);
  bool detectResumable(const char *username, MyString &outSessionId,
                       MyString &outGroup, long long &outRemainingSeconds) const;
  bool resumeContest(const char *username, const char *sessionId);
  void getHistory(const char *username, ResultPtrArray &out) const;
};

#endif
