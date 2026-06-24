#include "HardContest.h"

HardContest::HardContest(ProblemBank *b, EvaluationEngine *e, PersistenceManager *p)
    : Contest(b, e, p) {}

const char *HardContest::getGroupLabel() const { return "C"; }
int HardContest::getProblemCount() const { return 5; }
int HardContest::getMinDifficulty() const { return 4; }
int HardContest::getMaxDifficulty() const { return 5; }
int HardContest::getTimeLimitSeconds() const { return 7200; }

void HardContest::buildQuestionSet(ProblemBank *b, IntArray &out) {
  b->getRandomSet(5, 4, 5, out);
}
