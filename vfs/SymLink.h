#ifndef SYMLINK_H
#define SYMLINK_H

#include"FileSystemEntity.h"

class SymLink : public FileSystemEntity {
private:
  FileSystemEntity *target;

public:
  SymLink(const char *n, User *own, Permission perm, FileSystemEntity *tgt);

  SymLink(const SymLink &other);

  virtual ~SymLink();

  virtual int getSize() const;

  virtual const char *getType() const;

  FileSystemEntity *getTarget() const;

  void setTarget(FileSystemEntity *tgt);

  bool isDangling() const;

  FileSystemEntity *resolve() const;

  void printInfo() const;
};

#endif
