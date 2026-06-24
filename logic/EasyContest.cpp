#include "EasyContest.h"

EasyContest::EasyContest(ProblemBank *b, EvaluationEngine *e, PersistenceManager *p)
    : Contest(b, e, p) {}

const char *EasyContest::getGroupLabel() const { return "A"; }
int EasyContest::getProblemCount() const { return 3; }
int EasyContest::getMinDifficulty() const { return 1; }
int EasyContest::getMaxDifficulty() const { return 2; }
int EasyContest::getTimeLimitSeconds() const { return 3600; }

void EasyContest::buildQuestionSet(ProblemBank *b, IntArray &out) {
  b->getRandomSet(3, 1, 2, out);
}
