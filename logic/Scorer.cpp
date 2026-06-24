#include "Scorer.h"
#include "ProblemBank.h"
#include <ctime>

static const int basePoints[6] = {0, 100, 150, 200, 300, 500};

void Scorer::score(const ContestSession *session, const ProblemBank *bank,
                   ContestResult &out) {
  int n = session->getProblemCount();
  const IntArray &pids = session->getProblemIds();
  IntArray scores;
  IntArray wrongs;
  int totalScore = 0;
  int totalSolved = 0;
  int totalWrong = 0;

  long long minutes = session->getElapsedSeconds() / 60;

  for (int i = 0; i < n; i++) {
    int wrong = session->getWrongAttempts(i);
    wrongs.push(wrong);
    totalWrong += wrong;

    if (!session->isProblemSolved(i)) {
      scores.push(0);
      continue;
    }
    totalSolved++;
    Problem *prob = bank->getById(pids.get(i));
    int diff = prob ? prob->getDifficulty() : 1;
    int base = (diff >= 1 && diff <= 5) ? basePoints[diff] : 100;
    int raw = base - (10 * wrong) - (int)(1 * minutes);
    if (raw < 10) raw = 10;
    scores.push(raw);
    totalScore += raw;
  }

  long long endEp = (long long)time(0);
  out = ContestResult(session->getSessionId(), session->getUsername(),
                      session->getGroupLabel(), totalScore, n, totalSolved,
                      totalWrong, minutes, pids, scores, wrongs, endEp);
}
