#ifndef VERSIONRECORD_H
#define VERSIONRECORD_H

#include"helpers.h"

class User;

class VersionRecord {
private:
  char *content;
  char *timestamp;
  User *modifiedBy;

public:
  VersionRecord(const char *cont, const char *ts, User *user);

  VersionRecord(const VersionRecord &other);

  ~VersionRecord();

  char *getContent() const;
  char *getTimestamp() const;
  User *getModifiedBy() const;

  void printInfo() const;
};

#endif
