#ifndef MEDIUMCONTEST_H
#define MEDIUMCONTEST_H

#include "Contest.h"

class MediumContest : public Contest {
public:
  MediumContest(ProblemBank *b, EvaluationEngine *e, PersistenceManager *p);
  const char *getGroupLabel() const override;
  int getProblemCount() const override;
  int getMinDifficulty() const override;
  int getMaxDifficulty() const override;
  int getTimeLimitSeconds() const override;
  void buildQuestionSet(ProblemBank *bank, IntArray &outProblemIds) override;
};

#endif
