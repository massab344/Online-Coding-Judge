#ifndef PARTITION_H
#define PARTITION_H

#include"Directory.h"
#include"helpers.h"

class StorageMedium;

class Partition {
private:
  char *label;
  int allocatedCapacityMB;
  FileSystemType formatType;
  StorageMedium *parentMedium;
  Directory *rootDirectory;
  int usedSpace;

public:
  Partition(const char *lbl, int cap, FileSystemType fmt,
            StorageMedium *parent);

  Partition(const Partition &other);

  ~Partition();

  char *getLabel() const;
  int getCapacity() const;
  FileSystemType getFormatType() const;
  StorageMedium *getParentMedium() const;
  Directory *getRootDirectory() const;
  int getUsedSpace() const;

  int getRemainingSpaceMB() const;

  bool canAccommodate(int sizeBytes) const;

  bool addToUsedSpace(int sizeBytes);

  void subtractFromUsedSpace(int sizeBytes);

  void setRootDirectory(Directory *root);

  void printInfo() const;
};

#endif
