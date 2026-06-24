#ifndef APPUSER_H
#define APPUSER_H

#include "../ds/MyString.h"
#include "../interfaces/ISerializable.h"
#include "../vfs/User.h"

class AppUser : public ISerializable {
private:
  User *vfsUser;
  MyString email;
  MyString salt;
  MyString passwordHash;
  bool isVerified;
  MyString verificationToken;

public:
  AppUser(User *vfsUser, const char *email, const char *salt,
          const char *hash, bool isVerified, const char *token);
  AppUser(const AppUser &other);
  AppUser &operator=(const AppUser &other);
  ~AppUser();

  const char *getUsername() const;
  User *getVfsUser() const;
  const char *getEmail() const;
  const char *getPasswordHash() const;
  const char *getSalt() const;
  bool getIsVerified() const;
  const char *getVerificationToken() const;

  void setVerified();
  void setEmail(const char *e);
  void setPasswordHash(const char *h);

  void serialize(MyString &out) const override;
  bool deserialize(const char *data) override;
};

#endif
