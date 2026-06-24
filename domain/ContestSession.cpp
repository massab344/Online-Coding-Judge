#include "ContestSession.h"
#include <ctime>

void ContestSession::freeCode() {
  for (int i = 0; i < currentCode.size(); i++)
    delete currentCode.get(i);
  currentCode.clear();
}

ContestSession::ContestSession(const char *uname, char group,
                               const IntArray &pids, long long start,
                               int timeLimit)
    : username(uname), groupLabel(group), problemIds(pids),
      startEpoch(start), timeLimitSeconds(timeLimit),
      elapsedSeconds(0), isEnded(false) {
  MyString::fromLong(start, sessionId);
  int n = pids.size();
  for (int i = 0; i < n; i++) {
    solved.push(false);
    wrongAttempts.push(0);
    currentCode.push(new MyString());
  }
}

ContestSession::ContestSession(const ContestSession &o)
    : sessionId(o.sessionId), username(o.username), groupLabel(o.groupLabel),
      problemIds(o.problemIds), startEpoch(o.startEpoch),
      timeLimitSeconds(o.timeLimitSeconds), elapsedSeconds(o.elapsedSeconds),
      solved(o.solved), wrongAttempts(o.wrongAttempts), isEnded(o.isEnded) {
  for (int i = 0; i < o.currentCode.size(); i++)
    currentCode.push(new MyString(*o.currentCode.get(i)));
}

ContestSession &ContestSession::operator=(const ContestSession &o) {
  if (this == &o) return *this;
  freeCode();
  sessionId = o.sessionId;
  username = o.username;
  groupLabel = o.groupLabel;
  problemIds = o.problemIds;
  startEpoch = o.startEpoch;
  timeLimitSeconds = o.timeLimitSeconds;
  elapsedSeconds = o.elapsedSeconds;
  solved = o.solved;
  wrongAttempts = o.wrongAttempts;
  isEnded = o.isEnded;
  for (int i = 0; i < o.currentCode.size(); i++)
    currentCode.push(new MyString(*o.currentCode.get(i)));
  return *this;
}

ContestSession::~ContestSession() { freeCode(); }

const char *ContestSession::getSessionId() const { return sessionId.cstr(); }
const char *ContestSession::getUsername() const { return username.cstr(); }
char ContestSession::getGroupLabel() const { return groupLabel; }
int ContestSession::getProblemCount() const { return problemIds.size(); }
const IntArray &ContestSession::getProblemIds() const { return problemIds; }
long long ContestSession::getStartEpoch() const { return startEpoch; }
int ContestSession::getTimeLimitSeconds() const { return timeLimitSeconds; }
long long ContestSession::getElapsedSeconds() const { return elapsedSeconds; }

long long ContestSession::getRemainingSeconds() const {
  long long now = (long long)time(0);
  long long endTime = startEpoch + timeLimitSeconds;
  long long rem = endTime - now;
  return rem > 0 ? rem : 0;
}

bool ContestSession::isProblemSolved(int i) const {
  if (i < 0 || i >= solved.size()) return false;
  return solved.get(i);
}

int ContestSession::getWrongAttempts(int i) const {
  if (i < 0 || i >= wrongAttempts.size()) return 0;
  return wrongAttempts.get(i);
}

const char *ContestSession::getCurrentCode(int i) const {
  if (i < 0 || i >= currentCode.size()) return "";
  return currentCode.get(i)->cstr();
}

void ContestSession::setCurrentCode(int i, const char *code) {
  if (i < 0 || i >= currentCode.size()) return;
  currentCode.get(i)->assign(code);
}

void ContestSession::markSolved(int i) {
  if (i < 0 || i >= solved.size()) return;
  solved.set(i, true);
}

void ContestSession::incrementWrong(int i) {
  if (i < 0 || i >= wrongAttempts.size()) return;
  wrongAttempts.set(i, wrongAttempts.get(i) + 1);
}

void ContestSession::setElapsedSeconds(long long e) { elapsedSeconds = e; }
void ContestSession::setEnded() { isEnded = true; }
bool ContestSession::getIsEnded() const { return isEnded; }

int ContestSession::findProblemIndex(int problemId) const {
  for (int i = 0; i < problemIds.size(); i++)
    if (problemIds.get(i) == problemId) return i;
  return -1;
}

void ContestSession::serialize(MyString &out) const {
  out.append("USERNAME:");
  out.append(username);
  out.appendChar('\n');
  out.append("GROUP:");
  out.appendChar(groupLabel);
  out.appendChar('\n');
  out.append("START_EPOCH:");
  MyString epochBuf;
  MyString::fromLong(startEpoch, epochBuf);
  out.append(epochBuf);
  out.appendChar('\n');
  out.append("TIME_LIMIT:");
  out.appendInt(timeLimitSeconds);
  out.appendChar('\n');
  out.append("ELAPSED:");
  MyString elBuf;
  MyString::fromLong(elapsedSeconds, elBuf);
  out.append(elBuf);
  out.appendChar('\n');
  out.append("PROBLEM_COUNT:");
  out.appendInt(problemIds.size());
  out.appendChar('\n');
  out.append("PROBLEM_IDS:");
  for (int i = 0; i < problemIds.size(); i++) {
    if (i > 0) out.appendChar(',');
    out.appendInt(problemIds.get(i));
  }
  out.appendChar('\n');
  out.append("SOLVED:");
  for (int i = 0; i < solved.size(); i++) {
    if (i > 0) out.appendChar(',');
    out.appendInt(solved.get(i) ? 1 : 0);
  }
  out.appendChar('\n');
  out.append("WRONG:");
  for (int i = 0; i < wrongAttempts.size(); i++) {
    if (i > 0) out.appendChar(',');
    out.appendInt(wrongAttempts.get(i));
  }
  out.appendChar('\n');
  out.append("ENDED:");
  out.appendInt(isEnded ? 1 : 0);
  out.appendChar('\n');
}

bool ContestSession::deserialize(const char *data) {
  if (!data) return false;
  MyString raw(data);
  StringPtrArray lines;
  raw.split('\n', lines);

  bool gotUser = false, gotGroup = false, gotEpoch = false;
  freeCode();
  solved.clear();
  wrongAttempts.clear();
  problemIds.clear();

  for (int i = 0; i < lines.size(); i++) {
    const char *line = lines.get(i)->cstr();
    if (lines.get(i)->startsWith("USERNAME:")) {
      username.assign(line + 9);
      gotUser = true;
    } else if (lines.get(i)->startsWith("GROUP:")) {
      groupLabel = line[6];
      gotGroup = true;
    } else if (lines.get(i)->startsWith("START_EPOCH:")) {
      startEpoch = MyString(line + 12).toLong();
      MyString::fromLong(startEpoch, sessionId);
      gotEpoch = true;
    } else if (lines.get(i)->startsWith("TIME_LIMIT:")) {
      timeLimitSeconds = MyString(line + 11).toInt();
    } else if (lines.get(i)->startsWith("ELAPSED:")) {
      elapsedSeconds = MyString(line + 8).toLong();
    } else if (lines.get(i)->startsWith("PROBLEM_COUNT:")) {
      // skip, derived from PROBLEM_IDS
    } else if (lines.get(i)->startsWith("PROBLEM_IDS:")) {
      MyString ids(line + 12);
      StringPtrArray parts;
      ids.split(',', parts);
      for (int j = 0; j < parts.size(); j++) {
        problemIds.push(parts.get(j)->toInt());
        delete parts.get(j);
      }
    } else if (lines.get(i)->startsWith("SOLVED:")) {
      MyString sv(line + 7);
      StringPtrArray parts;
      sv.split(',', parts);
      for (int j = 0; j < parts.size(); j++) {
        solved.push(parts.get(j)->toInt() != 0);
        delete parts.get(j);
      }
    } else if (lines.get(i)->startsWith("WRONG:")) {
      MyString wv(line + 6);
      StringPtrArray parts;
      wv.split(',', parts);
      for (int j = 0; j < parts.size(); j++) {
        wrongAttempts.push(parts.get(j)->toInt());
        delete parts.get(j);
      }
    } else if (lines.get(i)->startsWith("ENDED:")) {
      isEnded = (line[6] == '1');
    }
  }

  for (int i = 0; i < problemIds.size(); i++)
    currentCode.push(new MyString());

  for (int i = 0; i < lines.size(); i++) delete lines.get(i);
  return gotUser && gotGroup && gotEpoch;
}
