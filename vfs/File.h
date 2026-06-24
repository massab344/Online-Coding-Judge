#ifndef FILE_H
#define FILE_H

#include"FileSystemEntity.h"
#include"VersionRecord.h"

class File : public FileSystemEntity {
private:
  char *content;
  int contentSize;
  VersionRecord *
      *versionHistory;
  int versionCount;
  int versionCapacity;

  void resizeVersionHistory();

public:
  File(const char *n, User *own, Permission perm);

  File(const File &other);

  virtual ~File();

  virtual int getSize() const;

  virtual const char *getType() const;

  char *getContent() const;

  void setContent(const char *newContent, User *modifier);

  bool restoreVersion(int versionIndex);

  int getVersionCount() const;
  VersionRecord *getVersionInfo(int index) const;

  void printVersionHistory() const;

  void printInfo() const;
};

#endif
