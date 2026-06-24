#ifndef USERMANAGER_H
#define USERMANAGER_H

#include "../ds/MyString.h"
#include "../ds/UserMap.h"
#include "../ds/StringMap.h"
#include "../domain/AppUser.h"
#include "PersistenceManager.h"

enum RegisterResult { REG_OK, USERNAME_TAKEN, INVALID_USERNAME, INVALID_EMAIL, WEAK_PASSWORD, IO_ERROR };
enum LoginResult { LOGIN_OK, NO_SUCH_USER, WRONG_PASSWORD, NOT_VERIFIED };

class UserManager {
private:
  Volume *volume;
  PersistenceManager *persistence;
  UserMap usersByName;
  StringMap sessions;
  StringMap pendingDeletions;
  int nextUserId;

  void generateSalt(char *buf);
  void generateSessionToken(char *buf);
  void generateVerificationToken(char *buf);
  void hashPassword(const char *salt, const char *password, char *outHex);
  unsigned long long djb2_64(const char *s);

public:
  UserManager(Volume *vol, PersistenceManager *pm);
  ~UserManager();

  int loadAllFromVfs();

  RegisterResult registerUser(const char *username, const char *email,
                              const char *password, MyString &outToken);
  bool verifyEmail(const char *username, const char *token);
  LoginResult login(const char *username, const char *password,
                    MyString &outSessionToken);
  bool logout(const char *sessionToken);
  bool getUserBySession(const char *sessionToken, MyString &outUsername) const;
  AppUser *getAppUser(const char *username) const;
  bool verifyPassword(const char *username, const char *password);

  bool requestAccountDeletion(const char *username, MyString &outConfirmToken);
  bool confirmAccountDeletion(const char *username, const char *password,
                              const char *confirmToken);

  bool validateUsername(const char *name) const;
  bool validateEmail(const char *email) const;
  bool validatePassword(const char *pw) const;
};

#endif
