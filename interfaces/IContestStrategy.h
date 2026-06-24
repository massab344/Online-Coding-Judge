#ifndef ICONTESTSTRATEGY_H
#define ICONTESTSTRATEGY_H

#include "../ds/IntArray.h"

class ProblemBank;

class IContestStrategy {
public:
  virtual ~IContestStrategy() = default;
  virtual const char *getGroupLabel() const = 0;
  virtual int getProblemCount() const = 0;
  virtual int getMinDifficulty() const = 0;
  virtual int getMaxDifficulty() const = 0;
  virtual int getTimeLimitSeconds() const = 0;
  virtual void buildQuestionSet(ProblemBank *bank, IntArray &outProblemIds) = 0;
};

#endif
