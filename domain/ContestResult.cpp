#include "ContestResult.h"
#include "../ds/StringPtrArray.h"

ContestResult::ContestResult(const char *sid, const char *uname, char group,
                             int score, int pcount, int psolved,
                             int twrong, long long mins,
                             const IntArray &pids,
                             const IntArray &pscores,
                             const IntArray &pwrong,
                             long long endEp)
    : sessionId(sid), username(uname), groupLabel(group),
      totalScore(score), problemCount(pcount), problemsSolved(psolved),
      totalWrongAttempts(twrong), minutesElapsed(mins),
      problemIds(pids), perProblemScores(pscores), perProblemWrong(pwrong),
      endEpoch(endEp) {}

ContestResult::ContestResult()
    : groupLabel('A'), totalScore(0), problemCount(0), problemsSolved(0),
      totalWrongAttempts(0), minutesElapsed(0), endEpoch(0) {}

ContestResult::ContestResult(const ContestResult &o)
    : sessionId(o.sessionId), username(o.username), groupLabel(o.groupLabel),
      totalScore(o.totalScore), problemCount(o.problemCount),
      problemsSolved(o.problemsSolved), totalWrongAttempts(o.totalWrongAttempts),
      minutesElapsed(o.minutesElapsed), problemIds(o.problemIds),
      perProblemScores(o.perProblemScores), perProblemWrong(o.perProblemWrong),
      endEpoch(o.endEpoch) {}

ContestResult &ContestResult::operator=(const ContestResult &o) {
  if (this == &o) return *this;
  sessionId = o.sessionId;
  username = o.username;
  groupLabel = o.groupLabel;
  totalScore = o.totalScore;
  problemCount = o.problemCount;
  problemsSolved = o.problemsSolved;
  totalWrongAttempts = o.totalWrongAttempts;
  minutesElapsed = o.minutesElapsed;
  problemIds = o.problemIds;
  perProblemScores = o.perProblemScores;
  perProblemWrong = o.perProblemWrong;
  endEpoch = o.endEpoch;
  return *this;
}

ContestResult::~ContestResult() {}

const char *ContestResult::getSessionId() const { return sessionId.cstr(); }
const char *ContestResult::getUsername() const { return username.cstr(); }
char ContestResult::getGroupLabel() const { return groupLabel; }
int ContestResult::getTotalScore() const { return totalScore; }
int ContestResult::getProblemCount() const { return problemCount; }
int ContestResult::getProblemsSolved() const { return problemsSolved; }
int ContestResult::getTotalWrongAttempts() const { return totalWrongAttempts; }
long long ContestResult::getMinutesElapsed() const { return minutesElapsed; }
const IntArray &ContestResult::getProblemIds() const { return problemIds; }

int ContestResult::getPerProblemScore(int i) const {
  if (i < 0 || i >= perProblemScores.size()) return 0;
  return perProblemScores.get(i);
}

int ContestResult::getPerProblemWrong(int i) const {
  if (i < 0 || i >= perProblemWrong.size()) return 0;
  return perProblemWrong.get(i);
}

long long ContestResult::getEndEpoch() const { return endEpoch; }

void ContestResult::serialize(MyString &out) const {
  out.append("USERNAME:");
  out.append(username);
  out.appendChar('\n');
  out.append("GROUP:");
  out.appendChar(groupLabel);
  out.appendChar('\n');
  out.append("TOTAL_SCORE:");
  out.appendInt(totalScore);
  out.appendChar('\n');
  out.append("PROBLEM_COUNT:");
  out.appendInt(problemCount);
  out.appendChar('\n');
  out.append("PROBLEMS_SOLVED:");
  out.appendInt(problemsSolved);
  out.appendChar('\n');
  out.append("TOTAL_WRONG:");
  out.appendInt(totalWrongAttempts);
  out.appendChar('\n');
  out.append("MINUTES_ELAPSED:");
  MyString minBuf;
  MyString::fromLong(minutesElapsed, minBuf);
  out.append(minBuf);
  out.appendChar('\n');
  out.append("PROBLEM_IDS:");
  for (int i = 0; i < problemIds.size(); i++) {
    if (i > 0) out.appendChar(',');
    out.appendInt(problemIds.get(i));
  }
  out.appendChar('\n');
  out.append("PROBLEM_SCORES:");
  for (int i = 0; i < perProblemScores.size(); i++) {
    if (i > 0) out.appendChar(',');
    out.appendInt(perProblemScores.get(i));
  }
  out.appendChar('\n');
  out.append("PROBLEM_WRONG:");
  for (int i = 0; i < perProblemWrong.size(); i++) {
    if (i > 0) out.appendChar(',');
    out.appendInt(perProblemWrong.get(i));
  }
  out.appendChar('\n');
  out.append("END_EPOCH:");
  MyString epBuf;
  MyString::fromLong(endEpoch, epBuf);
  out.append(epBuf);
  out.appendChar('\n');
}

bool ContestResult::deserialize(const char *data) {
  if (!data) return false;
  MyString raw(data);
  StringPtrArray lines;
  raw.split('\n', lines);

  bool gotUser = false, gotGroup = false, gotScore = false;

  for (int i = 0; i < lines.size(); i++) {
    const char *line = lines.get(i)->cstr();
    if (lines.get(i)->startsWith("USERNAME:")) {
      username.assign(line + 9);
      gotUser = true;
    } else if (lines.get(i)->startsWith("GROUP:")) {
      groupLabel = line[6];
      gotGroup = true;
    } else if (lines.get(i)->startsWith("TOTAL_SCORE:")) {
      totalScore = MyString(line + 12).toInt();
      gotScore = true;
    } else if (lines.get(i)->startsWith("PROBLEM_COUNT:")) {
      problemCount = MyString(line + 14).toInt();
    } else if (lines.get(i)->startsWith("PROBLEMS_SOLVED:")) {
      problemsSolved = MyString(line + 16).toInt();
    } else if (lines.get(i)->startsWith("TOTAL_WRONG:")) {
      totalWrongAttempts = MyString(line + 12).toInt();
    } else if (lines.get(i)->startsWith("MINUTES_ELAPSED:")) {
      minutesElapsed = MyString(line + 16).toLong();
    } else if (lines.get(i)->startsWith("PROBLEM_IDS:")) {
      MyString ids(line + 12);
      StringPtrArray parts;
      ids.split(',', parts);
      problemIds.clear();
      for (int j = 0; j < parts.size(); j++) {
        problemIds.push(parts.get(j)->toInt());
        delete parts.get(j);
      }
    } else if (lines.get(i)->startsWith("PROBLEM_SCORES:")) {
      MyString sc(line + 15);
      StringPtrArray parts;
      sc.split(',', parts);
      perProblemScores.clear();
      for (int j = 0; j < parts.size(); j++) {
        perProblemScores.push(parts.get(j)->toInt());
        delete parts.get(j);
      }
    } else if (lines.get(i)->startsWith("PROBLEM_WRONG:")) {
      MyString wr(line + 14);
      StringPtrArray parts;
      wr.split(',', parts);
      perProblemWrong.clear();
      for (int j = 0; j < parts.size(); j++) {
        perProblemWrong.push(parts.get(j)->toInt());
        delete parts.get(j);
      }
    } else if (lines.get(i)->startsWith("END_EPOCH:")) {
      endEpoch = MyString(line + 10).toLong();
    }
  }

  for (int i = 0; i < lines.size(); i++) delete lines.get(i);
  return gotUser && gotGroup && gotScore;
}
