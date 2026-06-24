#ifndef USER_H
#define USER_H

#include"helpers.h"

class User {
private:
  char *username;
  int userId;
  char *homeDirectoryPath;
  UserRole role;
  int groupId;

public:
  User(const char *uname, int uid, const char *home, UserRole r, int gid);

  User(const User &other);

  ~User();

  char *getUsername() const;
  int getUserId() const;
  char *getHomeDirectoryPath() const;
  UserRole getRole() const;
  int getGroupId() const;

  bool isSuperUser() const;

  void printInfo() const;
};

#endif
