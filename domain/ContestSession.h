#ifndef CONTESTSESSION_H
#define CONTESTSESSION_H

#include "../ds/MyString.h"
#include "../ds/IntArray.h"
#include "../ds/BoolArray.h"
#include "../ds/StringPtrArray.h"
#include "../interfaces/ISerializable.h"

class ContestSession : public ISerializable {
private:
  MyString sessionId;
  MyString username;
  char groupLabel;
  IntArray problemIds;
  long long startEpoch;
  int timeLimitSeconds;
  long long elapsedSeconds;
  BoolArray solved;
  IntArray wrongAttempts;
  StringPtrArray currentCode;
  bool isEnded;

  void freeCode();

public:
  ContestSession(const char *username, char groupLabel,
                 const IntArray &problemIds, long long startEpoch,
                 int timeLimitSeconds);
  ContestSession(const ContestSession &other);
  ContestSession &operator=(const ContestSession &other);
  ~ContestSession();

  const char *getSessionId() const;
  const char *getUsername() const;
  char getGroupLabel() const;
  int getProblemCount() const;
  const IntArray &getProblemIds() const;
  long long getStartEpoch() const;
  int getTimeLimitSeconds() const;
  long long getElapsedSeconds() const;
  long long getRemainingSeconds() const;

  bool isProblemSolved(int i) const;
  int getWrongAttempts(int i) const;
  const char *getCurrentCode(int i) const;

  void setCurrentCode(int i, const char *code);
  void markSolved(int i);
  void incrementWrong(int i);
  void setElapsedSeconds(long long e);
  void setEnded();
  bool getIsEnded() const;

  int findProblemIndex(int problemId) const;

  void serialize(MyString &out) const override;
  bool deserialize(const char *data) override;
};

#endif
