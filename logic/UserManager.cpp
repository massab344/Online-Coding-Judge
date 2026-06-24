#include "UserManager.h"
#include <ctime>
#include <cstdlib>

UserManager::UserManager(Volume *vol, PersistenceManager *pm)
    : volume(vol), persistence(pm), nextUserId(1) {
  srand((unsigned int)time(0));
}

UserManager::~UserManager() {
  StringPtrArray keys;
  usersByName.keys(keys);
  for (int i = 0; i < keys.size(); i++) {
    AppUser *u = 0;
    usersByName.get(keys.get(i)->cstr(), u);
    delete u;
    delete keys.get(i);
  }

  StringPtrArray skeys;
  sessions.keys(skeys);
  for (int i = 0; i < skeys.size(); i++) {
    delete skeys.get(i);
  }

  StringPtrArray dkeys;
  pendingDeletions.keys(dkeys);
  for (int i = 0; i < dkeys.size(); i++) {
    delete dkeys.get(i);
  }
}

// djb2 hash by Daniel Bernstein: seed 5381, multiply by 33 then add each byte.
// Fast non-cryptographic hash used for bucket distribution and password stretching.
unsigned long long UserManager::djb2_64(const char *s) {
  unsigned long long h = 5381;
  while (*s) {
    h = h * 33 + (unsigned char)*s;
    s++;
  }
  return h;
}

void UserManager::hashPassword(const char *salt, const char *password, char *outHex) {
  // Salted multi-round djb2: concatenate salt+password, hash 1000 iterations
  MyString combine(salt);
  combine.append(password);
  unsigned long long hash = djb2_64(combine.cstr());

  // Rehash 999 more times (1000 total) to slow brute-force
  char buf[17];
  for (int round = 1; round < 1000; round++) {
    for (int i = 15; i >= 0; i--) {
      unsigned long long tmp = hash;
      int nibble = (int)(tmp % 16);
      buf[i] = nibble < 10 ? ('0' + nibble) : ('a' + nibble - 10);
      hash = tmp / 16;
    }
    buf[16] = '\0';
    hash = djb2_64(buf);
  }

  for (int i = 15; i >= 0; i--) {
    int nibble = (int)(hash % 16);
    outHex[i] = nibble < 10 ? ('0' + nibble) : ('a' + nibble - 10);
    hash = hash / 16;
  }
  outHex[16] = '\0';
}

void UserManager::generateSalt(char *buf) {
  const char *pool = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
  int poolLen = 62;
  for (int i = 0; i < 8; i++) {
    buf[i] = pool[rand() % poolLen];
  }
  buf[8] = '\0';
}

// random 32 char hex token
void UserManager::generateSessionToken(char *buf) {
  for (int i = 0; i < 32; i++) {
    int nibble = rand() % 16;
    buf[i] = nibble < 10 ? ('0' + nibble) : ('a' + nibble - 10);
  }
  buf[32] = '\0';
}

void UserManager::generateVerificationToken(char *buf) {
  int val = rand() % 1000000;
  buf[0] = '0' + (val / 100000) % 10;
  buf[1] = '0' + (val / 10000) % 10;
  buf[2] = '0' + (val / 1000) % 10;
  buf[3] = '0' + (val / 100) % 10;
  buf[4] = '0' + (val / 10) % 10;
  buf[5] = '0' + val % 10;
  buf[6] = '\0';
}

bool UserManager::validateUsername(const char *name) const {
  if (!name) return false;
  int len = MyString(name).length();
  if (len < 3 || len > 20) return false;
  if (name[0] >= '0' && name[0] <= '9') return false;
  for (int i = 0; i < len; i++) {
    char c = name[i];
    bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') || c == '_';
    if (!ok) return false;
  }
  return true;
}

bool UserManager::validateEmail(const char *email) const {
  if (!email) return false;
  MyString e(email);
  int at = e.indexOf('@');
  if (at < 0) return false;
  MyString after;
  e.substring(at + 1, e.length(), after);
  if (after.indexOf('.') < 0) return false;
  for (int i = 0; i < e.length(); i++)
    if (email[i] == ' ' || email[i] == '\t' || email[i] == '\n') return false;
  return true;
}

bool UserManager::validatePassword(const char *pw) const {
  if (!pw) return false;
  int len = MyString(pw).length();
  return len >= 6 && len <= 64;
}

int UserManager::loadAllFromVfs() {
  int loaded = 0;
  StringPtrArray userDirs;
  persistence->listChildren("/users", userDirs);

  for (int i = 0; i < userDirs.size(); i++) {
    const char *uname = userDirs.get(i)->cstr();
    MyString profileContent;
    if (persistence->readUserProfile(uname, profileContent)) {
      User *vfsUser = persistence->findUser(uname);
      if (vfsUser) {
        AppUser *app = new AppUser(vfsUser, "", "", "", false, "");
        if (app->deserialize(profileContent.cstr())) {
          usersByName.put(uname, app);
          if (vfsUser->getUserId() >= nextUserId)
            nextUserId = vfsUser->getUserId() + 1;
          loaded++;
        } else {
          delete app;
        }
      }
    }
    delete userDirs.get(i);
  }

  StringPtrArray sessionTokens;
  persistence->listAllSessions(sessionTokens);
  for (int i = 0; i < sessionTokens.size(); i++) {
    MyString username;
    if (persistence->readSession(sessionTokens.get(i)->cstr(), username)) {
      sessions.put(sessionTokens.get(i)->cstr(), new MyString(username));
    }
    delete sessionTokens.get(i);
  }

  return loaded;
}

RegisterResult UserManager::registerUser(const char *username, const char *email,
                                         const char *password, MyString &outToken) {
  // validate everything first
  if (!validateUsername(username)) return INVALID_USERNAME;
  if (!validateEmail(email)) return INVALID_EMAIL;
  if (!validatePassword(password)) return WEAK_PASSWORD;
  if (usersByName.contains(username)) return USERNAME_TAKEN;

  char salt[9];
  generateSalt(salt);

  char hash[17];
  hashPassword(salt, password, hash);

  char token[7];
  generateVerificationToken(token);

  MyString homePath("/users/");
  homePath.append(username);

  User *vfsUser = new User(username, nextUserId, homePath.cstr(), STANDARD, 100);
  if (!persistence->registerUser(vfsUser)) {
    delete vfsUser;
    return IO_ERROR;
  }
  nextUserId++;

  if (!persistence->createDirectory(homePath.cstr(), persistence->getSuperUser()))
    return IO_ERROR;

  MyString contestsPath(homePath); contestsPath.append("/contests");
  MyString savedPath(homePath);    savedPath.append("/saved_code");
  MyString practicePath(homePath); practicePath.append("/practice");
  MyString resultsPath(homePath);  resultsPath.append("/results");

  persistence->createDirectory(contestsPath.cstr(), persistence->getSuperUser());
  persistence->createDirectory(savedPath.cstr(), persistence->getSuperUser());
  persistence->createDirectory(practicePath.cstr(), persistence->getSuperUser());
  persistence->createDirectory(resultsPath.cstr(), persistence->getSuperUser());

  AppUser *app = new AppUser(vfsUser, email, salt, hash, false, token);
  usersByName.put(username, app);

  MyString serialized;
  app->serialize(serialized);
  persistence->writeUserProfile(username, serialized.cstr());
  persistence->writeVerificationToken(username, token);

  outToken.assign(token);
  return REG_OK;
}

bool UserManager::verifyEmail(const char *username, const char *token) {
  AppUser *app = 0;
  if (!usersByName.get(username, app) || !app) return false;
  if (app->getIsVerified()) return false;

  MyString stored(app->getVerificationToken());
  if (!stored.equals(token)) return false;

  app->setVerified();
  MyString serialized;
  app->serialize(serialized);
  persistence->writeUserProfile(username, serialized.cstr());
  persistence->deleteVerificationToken(username);
  return true;
}

LoginResult UserManager::login(const char *username, const char *password,
                               MyString &outSessionToken) {
  AppUser *app = 0;
  if (!usersByName.get(username, app) || !app) return NO_SUCH_USER;
  if (!app->getIsVerified()) return NOT_VERIFIED;

  char hash[17];
  hashPassword(app->getSalt(), password, hash);
  if (!MyString(hash).equals(app->getPasswordHash())) return WRONG_PASSWORD;

  char tok[33];
  generateSessionToken(tok);
  sessions.put(tok, new MyString(username));
  persistence->writeSession(tok, username);

  outSessionToken.assign(tok);
  return LOGIN_OK;
}

bool UserManager::logout(const char *sessionToken) {
  MyString *uname = 0;
  if (!sessions.get(sessionToken, uname)) return false;
  delete uname;
  sessions.remove(sessionToken);
  persistence->deleteSession(sessionToken);
  return true;
}

bool UserManager::getUserBySession(const char *sessionToken, MyString &outUsername) const {
  MyString *uname = 0;
  if (!sessions.get(sessionToken, uname)) return false;
  outUsername.assign(uname->cstr());
  return true;
}

AppUser *UserManager::getAppUser(const char *username) const {
  AppUser *app = 0;
  usersByName.get(username, app);
  return app;
}

bool UserManager::verifyPassword(const char *username, const char *password) {
  AppUser *app = 0;
  if (!usersByName.get(username, app)) return false;
  if (!app) return false;
  char hash[17];
  hashPassword(app->getSalt(), password, hash);
  return MyString(hash).equals(app->getPasswordHash());
}

bool UserManager::requestAccountDeletion(const char *username, MyString &outConfirmToken) {
  AppUser *app = 0;
  if (!usersByName.get(username, app)) return false;

  char tok[13];
  tok[0] = 'D'; tok[1] = 'E'; tok[2] = 'L'; tok[3] = '-';
  const char *pool = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
  int poolLen = 36;
  for (int i = 0; i < 8; i++) {
    tok[4 + i] = pool[rand() % poolLen];
  }
  tok[12] = '\0';

  pendingDeletions.put(username, new MyString(tok));
  outConfirmToken.assign(tok);
  return true;
}

bool UserManager::confirmAccountDeletion(const char *username, const char *password,
                                         const char *confirmToken) {
  AppUser *app = 0;
  if (!usersByName.get(username, app) || !app) return false;

  char hash[17];
  hashPassword(app->getSalt(), password, hash);
  if (!MyString(hash).equals(app->getPasswordHash())) return false;

  MyString *stored = 0;
  if (!pendingDeletions.get(username, stored) || !stored) return false;
  if (!stored->equals(confirmToken)) return false;

  MyString userPath("/users/");
  userPath.append(username);
  persistence->deleteEntity(userPath.cstr(), persistence->getSuperUser());

  MyString tokPath("/system/tokens/");
  tokPath.append(username);
  tokPath.append(".txt");
  persistence->deleteEntity(tokPath.cstr(), persistence->getSuperUser());

  StringPtrArray sessionKeys;
  sessions.keys(sessionKeys);
  for (int i = 0; i < sessionKeys.size(); i++) {
    MyString *val = 0;
    sessions.peek(sessionKeys.get(i)->cstr(), val);
    if (val && val->equals(username)) {
      persistence->deleteSession(sessionKeys.get(i)->cstr());
      sessions.remove(sessionKeys.get(i)->cstr());
    }
    delete sessionKeys.get(i);
  }

  // cleanup memory
  persistence->removeUser(username);
  delete app;
  usersByName.remove(username);

  delete stored;
  pendingDeletions.remove(username);

  return true;
}
