#ifndef SCORER_H
#define SCORER_H

#include "../domain/ContestSession.h"
#include "../domain/ContestResult.h"

class ProblemBank;

class Scorer {
public:
  static void score(const ContestSession *session, const ProblemBank *bank,
                    ContestResult &out);
};

#endif
