#ifndef FILESYSTEMENTITY_H
#define FILESYSTEMENTITY_H

#include"ExtendedAttribute.h"
#include"Permission.h"
#include"User.h"
#include"helpers.h"

class FileSystemEntity {
protected:
  char *name;
  char *creationTimestamp;
  char *lastModifiedTimestamp;
  User *owner;
  Permission permissions;
  ExtendedAttribute *
      *attributes;
  int attributeCount;
  int attributeCapacity;

  void resizeAttributes();

public:
  FileSystemEntity(const char *n, User *own, Permission perm);

  virtual ~FileSystemEntity();

  virtual int getSize() const = 0;
  virtual const char *
  getType() const = 0;

  char *getName() const;
  char *getCreationTimestamp() const;
  char *getLastModifiedTimestamp() const;
  User *getOwner() const;
  Permission *getPermissions();
  int getOwnerGroupId() const;

  void setOwner(User *newOwner);
  void updateTimestamp(const char *newTime);

  void addAttribute(ExtendedAttribute *attr);
  ExtendedAttribute *getAttribute(const char *key) const;
  bool removeAttribute(const char *key);
  int getAttributeCount() const;
  ExtendedAttribute *getAttributeByIndex(int index) const;
  void printAttributes() const;
};

#endif
