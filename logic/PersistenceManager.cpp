#include "PersistenceManager.h"

PersistenceManager::PersistenceManager(Volume *vol, User *su)
    : volume(vol), superUser(su) {}

PersistenceManager::~PersistenceManager() {}

Volume *PersistenceManager::getVolume() const { return volume; }
User *PersistenceManager::getSuperUser() const { return superUser; }

bool PersistenceManager::registerUser(User *u) { return volume->registerUser(u); }
User *PersistenceManager::findUser(const char *username) const { return volume->findUser(username); }
bool PersistenceManager::removeUser(const char *username) { return volume->removeUser(username); }

void PersistenceManager::formatProblemId(int id, char *buf) const {
  buf[0] = 'p';
  buf[1] = '0' + (id / 100) % 10;
  buf[2] = '0' + (id / 10) % 10;
  buf[3] = '0' + id % 10;
  buf[4] = '\0';
}

void PersistenceManager::ensureDirectory(const char *path) {
  if (directoryExists(path)) return;

  MyString p(path);
  StringPtrArray parts;
  p.split('/', parts);

  MyString built;
  for (int i = 0; i < parts.size(); i++) {
    if (parts.get(i)->length() == 0) { delete parts.get(i); continue; }
    built.appendChar('/');
    built.append(*parts.get(i));
    if (!directoryExists(built.cstr())) {
      createDirectory(built.cstr(), superUser);
    }
    delete parts.get(i);
  }
}

bool PersistenceManager::createDirectory(const char *path, User *asUser) {
  if (!path || !asUser) return false;

  MyString p(path);
  int lastSlash = -1;
  for (int i = p.length() - 1; i >= 0; i--) {
    if (p.cstr()[i] == '/') { lastSlash = i; break; }
  }
  if (lastSlash < 0) return false;

  MyString parentPath;
  p.substring(0, lastSlash == 0 ? 1 : lastSlash, parentPath);
  MyString childName;
  p.substring(lastSlash + 1, p.length(), childName);

  FileSystemEntity *parentEnt = volume->getEntity(parentPath.cstr());
  if (!parentEnt) return false;

  const char *type = parentEnt->getType();
  if (str_cmp(type, "Directory") != 0 && str_cmp(type, "MountPoint") != 0)
    return false;

  Directory *parent = (Directory *)parentEnt;
  Permission perm(true, true, true, true, false, true, true, false, true);
  Directory *d = volume->createDirectory(parent, childName.cstr(), asUser, perm);
  return d != 0;
}

bool PersistenceManager::writeFile(const char *path, const char *content, User *asUser) {
  if (!path || !content || !asUser) return false;

  FileSystemEntity *existing = volume->getEntity(path);
  if (existing && str_cmp(existing->getType(), "File") == 0) {
    return volume->modifyFile((File *)existing, content, asUser);
  }

  MyString p(path);
  int lastSlash = -1;
  for (int i = p.length() - 1; i >= 0; i--) {
    if (p.cstr()[i] == '/') { lastSlash = i; break; }
  }
  if (lastSlash < 0) return false;

  MyString parentPath;
  p.substring(0, lastSlash == 0 ? 1 : lastSlash, parentPath);
  MyString fileName;
  p.substring(lastSlash + 1, p.length(), fileName);

  ensureDirectory(parentPath.cstr());

  FileSystemEntity *parentEnt = volume->getEntity(parentPath.cstr());
  if (!parentEnt) return false;

  const char *type = parentEnt->getType();
  if (str_cmp(type, "Directory") != 0 && str_cmp(type, "MountPoint") != 0)
    return false;

  Directory *parent = (Directory *)parentEnt;
  Permission perm(true, true, false, true, false, false, false, false, false);
  File *f = volume->createFile(parent, fileName.cstr(), asUser, perm);
  if (!f) return false;
  return volume->modifyFile(f, content, asUser);
}

bool PersistenceManager::readFile(const char *path, MyString &outContent) {
  if (!path) return false;
  FileSystemEntity *ent = volume->getEntity(path);
  if (!ent || str_cmp(ent->getType(), "File") != 0) return false;
  File *f = (File *)ent;
  outContent.assign(f->getContent());
  return true;
}

bool PersistenceManager::deleteEntity(const char *path, User *asUser) {
  if (!path || !asUser) return false;
  FileSystemEntity *ent = volume->getEntity(path);
  if (!ent) return false;
  return volume->deleteEntity(ent, asUser);
}

bool PersistenceManager::directoryExists(const char *path) const {
  if (!path) return false;
  FileSystemEntity *ent = volume->getEntity(path);
  if (!ent) return false;
  const char *type = ent->getType();
  return str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0;
}

bool PersistenceManager::listChildren(const char *dirPath, StringPtrArray &outNames) const {
  if (!dirPath) return false;
  FileSystemEntity *ent = volume->getEntity(dirPath);
  if (!ent) return false;
  const char *type = ent->getType();
  if (str_cmp(type, "Directory") != 0 && str_cmp(type, "MountPoint") != 0) return false;
  Directory *dir = (Directory *)ent;
  for (int i = 0; i < dir->getChildCount(); i++) {
    outNames.push(new MyString(dir->getChildAt(i)->getName()));
  }
  return true;
}

bool PersistenceManager::writeUserProfile(const char *username, const char *content) {
  MyString path("/users/");
  path.append(username);
  path.append("/profile.txt");
  return writeFile(path.cstr(), content, superUser);
}

bool PersistenceManager::readUserProfile(const char *username, MyString &outContent) {
  MyString path("/users/");
  path.append(username);
  path.append("/profile.txt");
  return readFile(path.cstr(), outContent);
}

bool PersistenceManager::writeContestSession(const char *username, const char *sessionId, const char *content) {
  MyString path("/users/");
  path.append(username);
  path.append("/contests/");
  path.append(sessionId);
  path.append("/session.txt");
  return writeFile(path.cstr(), content, superUser);
}

bool PersistenceManager::readContestSession(const char *username, const char *sessionId, MyString &out) {
  MyString path("/users/");
  path.append(username);
  path.append("/contests/");
  path.append(sessionId);
  path.append("/session.txt");
  return readFile(path.cstr(), out);
}

bool PersistenceManager::writeProblemCode(const char *username, const char *sessionId, int problemId, const char *code) {
  char pid[8];
  formatProblemId(problemId, pid);
  MyString path("/users/");
  path.append(username);
  path.append("/contests/");
  path.append(sessionId);
  path.append("/code/");
  path.append(pid);
  path.append(".cpp");
  return writeFile(path.cstr(), code, superUser);
}

bool PersistenceManager::readProblemCode(const char *username, const char *sessionId, int problemId, MyString &outCode) {
  char pid[8];
  formatProblemId(problemId, pid);
  MyString path("/users/");
  path.append(username);
  path.append("/contests/");
  path.append(sessionId);
  path.append("/code/");
  path.append(pid);
  path.append(".cpp");
  return readFile(path.cstr(), outCode);
}

bool PersistenceManager::writeContestResult(const char *username, const char *sessionId, const char *content) {
  MyString path("/users/");
  path.append(username);
  path.append("/results/");
  path.append(sessionId);
  path.append(".txt");
  return writeFile(path.cstr(), content, superUser);
}

bool PersistenceManager::readContestResult(const char *username, const char *sessionId, MyString &out) {
  MyString path("/users/");
  path.append(username);
  path.append("/results/");
  path.append(sessionId);
  path.append(".txt");
  return readFile(path.cstr(), out);
}

bool PersistenceManager::writePracticeCode(const char *username, int problemId, const char *code) {
  char pid[8];
  formatProblemId(problemId, pid);
  MyString path("/users/");
  path.append(username);
  path.append("/practice/");
  path.append(pid);
  path.append(".cpp");
  return writeFile(path.cstr(), code, superUser);
}

bool PersistenceManager::readPracticeCode(const char *username, int problemId, MyString &outCode) {
  char pid[8];
  formatProblemId(problemId, pid);
  MyString path("/users/");
  path.append(username);
  path.append("/practice/");
  path.append(pid);
  path.append(".cpp");
  return readFile(path.cstr(), outCode);
}

bool PersistenceManager::writeSavedCode(const char *username, const char *sessionId, int problemId, const char *code) {
  char pid[8];
  formatProblemId(problemId, pid);
  MyString path("/users/");
  path.append(username);
  path.append("/saved_code/");
  path.append(sessionId);
  path.append("/");
  path.append(pid);
  path.append(".cpp");
  return writeFile(path.cstr(), code, superUser);
}

bool PersistenceManager::writeVerificationToken(const char *username, const char *token) {
  MyString path("/system/tokens/");
  path.append(username);
  path.append(".txt");
  return writeFile(path.cstr(), token, superUser);
}

bool PersistenceManager::readVerificationToken(const char *username, MyString &out) {
  MyString path("/system/tokens/");
  path.append(username);
  path.append(".txt");
  return readFile(path.cstr(), out);
}

bool PersistenceManager::deleteVerificationToken(const char *username) {
  MyString path("/system/tokens/");
  path.append(username);
  path.append(".txt");
  return deleteEntity(path.cstr(), superUser);
}

bool PersistenceManager::writeSession(const char *token, const char *username) {
  MyString path("/system/sessions/");
  path.append(token);
  path.append(".txt");
  return writeFile(path.cstr(), username, superUser);
}

bool PersistenceManager::readSession(const char *token, MyString &outUsername) {
  MyString path("/system/sessions/");
  path.append(token);
  path.append(".txt");
  return readFile(path.cstr(), outUsername);
}

bool PersistenceManager::deleteSession(const char *token) {
  MyString path("/system/sessions/");
  path.append(token);
  path.append(".txt");
  return deleteEntity(path.cstr(), superUser);
}

bool PersistenceManager::listAllSessions(StringPtrArray &outTokens) const {
  StringPtrArray names;
  if (!listChildren("/system/sessions", names)) return false;
  for (int i = 0; i < names.size(); i++) {
    int nlen = names.get(i)->length();
    if (nlen > 4) {
      MyString tok;
      names.get(i)->substring(0, nlen - 4, tok);
      outTokens.push(new MyString(tok));
    }
    delete names.get(i);
  }
  return true;
}
