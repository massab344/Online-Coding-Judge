#ifndef DIRECTORY_H
#define DIRECTORY_H

#include"FileSystemEntity.h"

class Directory : public FileSystemEntity {
private:
  FileSystemEntity *
      *children;
  int childCount;
  int childCapacity;
  Directory *parent;

  void resizeChildren();

public:
  Directory(const char *n, User *own, Permission perm, Directory *par);

  Directory(const Directory &other);

  virtual ~Directory();

  virtual int getSize() const;

  virtual const char *getType() const;

  bool addChild(FileSystemEntity *entity);

  bool removeChild(const char *childName);

  FileSystemEntity *detachChild(const char *childName);

  FileSystemEntity *getChild(const char *childName) const;

  FileSystemEntity *getChildAt(int index) const;

  int getChildCount() const;

  FileSystemEntity **getChildren() const;

  Directory *getParent() const;

  void setParent(Directory *par);

  // results is reference-to-pointer so recursive calls can reallocate and caller sees new addr
  void findByName(const char *pattern, FileSystemEntity **&results,
                  int *resultCount, int *resultCapacity) const;

  Directory *deepCopy(User *newOwner) const;

  void printInfo() const;

  void printTree(int depth) const;
};

#endif
