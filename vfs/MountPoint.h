#ifndef MOUNTPOINT_H
#define MOUNTPOINT_H

#include"Directory.h"

class Partition;

class MountPoint : public Directory {
private:
  Partition *mountedPartition;

public:
  MountPoint(const char *n, User *own, Permission perm, Directory *par);

  virtual ~MountPoint();

  virtual const char *getType() const;

  bool mountPartition(Partition *p);

  void unmountPartition();

  bool isMounted() const;

  Partition *getMountedPartition() const;

  Directory *getMountedRoot() const;

  virtual int getSize() const;

  void printMountInfo() const;
};

#endif
