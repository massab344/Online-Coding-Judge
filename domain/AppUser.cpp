#include "AppUser.h"
#include "../ds/StringPtrArray.h"

AppUser::AppUser(User *vfs, const char *em, const char *s,
                 const char *h, bool ver, const char *tok)
    : vfsUser(vfs), email(em), salt(s), passwordHash(h),
      isVerified(ver), verificationToken(tok) {}

AppUser::AppUser(const AppUser &o)
    : vfsUser(o.vfsUser), email(o.email), salt(o.salt),
      passwordHash(o.passwordHash), isVerified(o.isVerified),
      verificationToken(o.verificationToken) {}

AppUser &AppUser::operator=(const AppUser &o) {
  if (this == &o) return *this;
  vfsUser = o.vfsUser;
  email = o.email;
  salt = o.salt;
  passwordHash = o.passwordHash;
  isVerified = o.isVerified;
  verificationToken = o.verificationToken;
  return *this;
}

AppUser::~AppUser() {}

const char *AppUser::getUsername() const { return vfsUser->getUsername(); }
User *AppUser::getVfsUser() const { return vfsUser; }
const char *AppUser::getEmail() const { return email.cstr(); }
const char *AppUser::getPasswordHash() const { return passwordHash.cstr(); }
const char *AppUser::getSalt() const { return salt.cstr(); }
bool AppUser::getIsVerified() const { return isVerified; }
const char *AppUser::getVerificationToken() const { return verificationToken.cstr(); }

void AppUser::setVerified() {
  isVerified = true;
  verificationToken.clear();
}

void AppUser::setEmail(const char *e) { email.assign(e); }
void AppUser::setPasswordHash(const char *h) { passwordHash.assign(h); }

void AppUser::serialize(MyString &out) const {
  out.append("EMAIL:");
  out.append(email);
  out.appendChar('\n');
  out.append("SALT:");
  out.append(salt);
  out.appendChar('\n');
  out.append("HASH:");
  out.append(passwordHash);
  out.appendChar('\n');
  out.append("VERIFIED:");
  out.appendInt(isVerified ? 1 : 0);
  out.appendChar('\n');
  out.append("TOKEN:");
  out.append(verificationToken);
  out.appendChar('\n');
}

bool AppUser::deserialize(const char *data) {
  if (!data) return false;
  MyString raw(data);
  StringPtrArray lines;
  raw.split('\n', lines);

  bool gotEmail = false, gotSalt = false, gotHash = false, gotVer = false;

  for (int i = 0; i < lines.size(); i++) {
    const char *line = lines.get(i)->cstr();
    if (lines.get(i)->startsWith("EMAIL:")) {
      email.assign(line + 6);
      gotEmail = true;
    } else if (lines.get(i)->startsWith("SALT:")) {
      salt.assign(line + 5);
      gotSalt = true;
    } else if (lines.get(i)->startsWith("HASH:")) {
      passwordHash.assign(line + 5);
      gotHash = true;
    } else if (lines.get(i)->startsWith("VERIFIED:")) {
      isVerified = (line[9] == '1');
      gotVer = true;
    } else if (lines.get(i)->startsWith("TOKEN:")) {
      verificationToken.assign(line + 6);
    }
  }

  for (int i = 0; i < lines.size(); i++) delete lines.get(i);
  return gotEmail && gotSalt && gotHash && gotVer;
}
