#ifndef PERSISTENCEMANAGER_H
#define PERSISTENCEMANAGER_H

#include "../ds/MyString.h"
#include "../ds/StringPtrArray.h"
#include "../vfs/Volume.h"

class ContestSession;
class ContestResult;

class PersistenceManager {
private:
  Volume *volume;
  User *superUser;

  void ensureDirectory(const char *path);
  void formatProblemId(int id, char *buf) const;

public:
  PersistenceManager(Volume *vol, User *su);
  ~PersistenceManager();

  bool writeFile(const char *path, const char *content, User *asUser);
  bool readFile(const char *path, MyString &outContent);
  bool deleteEntity(const char *path, User *asUser);
  bool directoryExists(const char *path) const;
  bool listChildren(const char *dirPath, StringPtrArray &outNames) const;
  bool createDirectory(const char *path, User *asUser);

  bool writeUserProfile(const char *username, const char *content);
  bool readUserProfile(const char *username, MyString &outContent);

  bool writeContestSession(const char *username, const char *sessionId, const char *content);
  bool readContestSession(const char *username, const char *sessionId, MyString &out);

  bool writeProblemCode(const char *username, const char *sessionId, int problemId, const char *code);
  bool readProblemCode(const char *username, const char *sessionId, int problemId, MyString &outCode);

  bool writeContestResult(const char *username, const char *sessionId, const char *content);
  bool readContestResult(const char *username, const char *sessionId, MyString &out);

  bool writePracticeCode(const char *username, int problemId, const char *code);
  bool readPracticeCode(const char *username, int problemId, MyString &outCode);

  bool writeSavedCode(const char *username, const char *sessionId, int problemId, const char *code);

  bool writeVerificationToken(const char *username, const char *token);
  bool readVerificationToken(const char *username, MyString &out);
  bool deleteVerificationToken(const char *username);

  bool writeSession(const char *token, const char *username);
  bool readSession(const char *token, MyString &outUsername);
  bool deleteSession(const char *token);
  bool listAllSessions(StringPtrArray &outTokens) const;

  bool registerUser(User *u);
  User *findUser(const char *username) const;
  bool removeUser(const char *username);

  Volume *getVolume() const;
  User *getSuperUser() const;
};

#endif
