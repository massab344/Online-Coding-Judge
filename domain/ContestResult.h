#ifndef CONTESTRESULT_H
#define CONTESTRESULT_H

#include "../ds/MyString.h"
#include "../ds/IntArray.h"
#include "../interfaces/ISerializable.h"

class ContestResult : public ISerializable {
private:
  MyString sessionId;
  MyString username;
  char groupLabel;
  int totalScore;
  int problemCount;
  int problemsSolved;
  int totalWrongAttempts;
  long long minutesElapsed;
  IntArray problemIds;
  IntArray perProblemScores;
  IntArray perProblemWrong;
  long long endEpoch;

public:
  ContestResult(const char *sessionId, const char *username, char groupLabel,
                int totalScore, int problemCount, int problemsSolved,
                int totalWrongAttempts, long long minutesElapsed,
                const IntArray &problemIds,
                const IntArray &perProblemScores,
                const IntArray &perProblemWrong,
                long long endEpoch);
  ContestResult();
  ContestResult(const ContestResult &other);
  ContestResult &operator=(const ContestResult &other);
  ~ContestResult();

  const char *getSessionId() const;
  const char *getUsername() const;
  char getGroupLabel() const;
  int getTotalScore() const;
  int getProblemCount() const;
  int getProblemsSolved() const;
  int getTotalWrongAttempts() const;
  long long getMinutesElapsed() const;
  const IntArray &getProblemIds() const;
  int getPerProblemScore(int i) const;
  int getPerProblemWrong(int i) const;
  long long getEndEpoch() const;

  void serialize(MyString &out) const override;
  bool deserialize(const char *data) override;
};

#endif
