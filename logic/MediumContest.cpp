#include "MediumContest.h"

MediumContest::MediumContest(ProblemBank *b, EvaluationEngine *e, PersistenceManager *p)
    : Contest(b, e, p) {}

const char *MediumContest::getGroupLabel() const { return "B"; }
int MediumContest::getProblemCount() const { return 4; }
int MediumContest::getMinDifficulty() const { return 2; }
int MediumContest::getMaxDifficulty() const { return 3; }
int MediumContest::getTimeLimitSeconds() const { return 5400; }

void MediumContest::buildQuestionSet(ProblemBank *b, IntArray &out) {
  b->getRandomSet(4, 2, 3, out);
}
