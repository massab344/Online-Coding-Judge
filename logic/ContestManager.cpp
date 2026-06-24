#include "ContestManager.h"
#include "EasyContest.h"
#include "MediumContest.h"
#include "HardContest.h"
#include <ctime>

ContestManager::ContestManager(ProblemBank *b, EvaluationEngine *e,
                               PersistenceManager *p, Volume *v)
    : bank(b), evaluator(e), persistence(p), volume(v) {}

ContestManager::~ContestManager() {
  StringPtrArray keys;
  activeByUser.keys(keys);
  for (int i = 0; i < keys.size(); i++) {
    Contest *c = 0;
    activeByUser.get(keys.get(i)->cstr(), c);
    delete c;
    delete keys.get(i);
  }
}

// initalize new contest for user
StartResult ContestManager::startContest(const char *username, char groupLabel,
                                         MyString &outSessionId) {
  if (activeByUser.contains(username)) return ALREADY_ACTIVE;

  Contest *c = 0;
  if (groupLabel == 'A')
    c = new EasyContest(bank, evaluator, persistence);
  else if (groupLabel == 'B')
    c = new MediumContest(bank, evaluator, persistence);
  else if (groupLabel == 'C')
    c = new HardContest(bank, evaluator, persistence);
  else
    return INVALID_GROUP;

  ContestSession *sess = c->startContest(username);
  outSessionId.assign(sess->getSessionId());
  activeByUser.put(username, c);
  return START_OK;
}

Contest *ContestManager::getActive(const char *username) {
  Contest *c = 0;
  activeByUser.get(username, c);
  if (!c) {
    MyString sId, group;
    long long rem;
    if (detectResumable(username, sId, group, rem)) {
      if (resumeContest(username, sId.cstr())) {
        activeByUser.get(username, c);
      }
    }
  }
  return c;
}

bool ContestManager::submit(const char *username, int problemId,
                            const char *code, Submission &out) {
  Contest *c = getActive(username);
  if (!c) return false;
  c->submit(problemId, code, out);
  return true;
}

bool ContestManager::saveState(const char *username) {
  Contest *c = getActive(username);
  if (!c || !c->getSession()) return false;
  c->saveState();
  return true;
}

bool ContestManager::endContest(const char *username, ContestResult &out) {
  Contest *c = 0;
  if (!activeByUser.get(username, c) || !c) return false;
  c->endContest(out);
  activeByUser.remove(username);
  delete c; // free contest object
  return true;
}

bool ContestManager::keepCode(const char *username, const char *sessionId) {
  MyString srcDir("/users/");
  srcDir.append(username);
  srcDir.append("/contests/");
  srcDir.append(sessionId);
  srcDir.append("/code");

  StringPtrArray files;
  if (!persistence->listChildren(srcDir.cstr(), files)) return false;

  for (int i = 0; i < files.size(); i++) {
    MyString srcPath(srcDir);
    srcPath.appendChar('/');
    srcPath.append(*files.get(i));

    MyString code;
    persistence->readFile(srcPath.cstr(), code);

    MyString dstPath("/users/");
    dstPath.append(username);
    dstPath.append("/saved_code/");
    dstPath.append(sessionId);
    dstPath.appendChar('/');
    dstPath.append(*files.get(i));

    persistence->writeFile(dstPath.cstr(), code.cstr(), persistence->getSuperUser());
    delete files.get(i);
  }
  return true;
}

bool ContestManager::discardCode(const char *username, const char *sessionId) {
  MyString contestDir("/users/");
  contestDir.append(username);
  contestDir.append("/contests/");
  contestDir.append(sessionId);
  persistence->deleteEntity(contestDir.cstr(), persistence->getSuperUser());

  MyString resultPath("/users/");
  resultPath.append(username);
  resultPath.append("/results/");
  resultPath.append(sessionId);
  resultPath.append(".txt");
  persistence->deleteEntity(resultPath.cstr(), persistence->getSuperUser());
  return true;
}

bool ContestManager::detectResumable(const char *username, MyString &outSessionId,
                                     MyString &outGroup,
                                     long long &outRemainingSeconds) const {
  MyString contestsDir("/users/");
  contestsDir.append(username);
  contestsDir.append("/contests");

  StringPtrArray dirs;
  if (!persistence->listChildren(contestsDir.cstr(), dirs)) return false;

  bool found = false;
  for (int i = 0; i < dirs.size(); i++) {
    const char *sid = dirs.get(i)->cstr();

    MyString resultPath("/users/");
    resultPath.append(username);
    resultPath.append("/results/");
    resultPath.append(sid);
    resultPath.append(".txt");
    MyString dummy;
    if (persistence->readFile(resultPath.cstr(), dummy)) {
      delete dirs.get(i);
      continue;
    }

    MyString sessContent;
    if (!persistence->readContestSession(username, sid, sessContent)) {
      delete dirs.get(i);
      continue;
    }

    ContestSession temp("", 'A', IntArray(), 0, 0);
    if (!temp.deserialize(sessContent.cstr()) || temp.getIsEnded()) {
      delete dirs.get(i);
      continue;
    }

    // check if contest timed out already
    long long now = (long long)time(0);
    long long elapsed = now - temp.getStartEpoch();
    long long remaining = temp.getTimeLimitSeconds() - elapsed;
    if (remaining <= 0) {
      delete dirs.get(i);
      continue;
    }

    outSessionId.assign(sid);
    char g[2];
    g[0] = temp.getGroupLabel();
    g[1] = '\0';
    outGroup.assign(g);
    outRemainingSeconds = remaining;
    found = true;
    delete dirs.get(i);
  }

  return found;
}

bool ContestManager::resumeContest(const char *username, const char *sessionId) {
  if (activeByUser.contains(username)) return false;

  MyString sessContent;
  if (!persistence->readContestSession(username, sessionId, sessContent))
    return false;

  ContestSession temp("", 'A', IntArray(), 0, 0);
  if (!temp.deserialize(sessContent.cstr())) return false;

  char group = temp.getGroupLabel();
  Contest *c = 0;
  if (group == 'A')
    c = new EasyContest(bank, evaluator, persistence);
  else if (group == 'B')
    c = new MediumContest(bank, evaluator, persistence);
  else if (group == 'C')
    c = new HardContest(bank, evaluator, persistence);
  else
    return false;

  if (!c->loadFromVfs(username, sessionId)) {
    delete c;
    return false;
  }
  activeByUser.put(username, c);
  return true;
}

void ContestManager::getHistory(const char *username,
                                ResultPtrArray &out) const {
  MyString resultsDir("/users/");
  resultsDir.append(username);
  resultsDir.append("/results");

  StringPtrArray files;
  if (!persistence->listChildren(resultsDir.cstr(), files)) return;

  for (int i = 0; i < files.size(); i++) {
    MyString name(*files.get(i));
    int nlen = name.length();
    if (nlen > 4 && name.endsWith(".txt")) {
      MyString sid;
      name.substring(0, nlen - 4, sid);

      MyString content;
      if (persistence->readContestResult(username, sid.cstr(), content)) {
        ContestResult *r = new ContestResult();
        if (r->deserialize(content.cstr()))
          out.push(r);
        else
          delete r;
      }
    }
    delete files.get(i);
  }

  // Reverse to get newest-first (session IDs are epoch timestamps)
  int n = out.size();
  for (int i = 0; i < n / 2; i++) {
    ContestResult *tmp = out.get(i);
    out.set(i, out.get(n - 1 - i));
    out.set(n - 1 - i, tmp);
  }
}
