#ifndef STORAGEMEDIUM_H
#define STORAGEMEDIUM_H

#include"helpers.h"

class Partition;

class StorageMedium {
private:
  char *mediaId;
  int totalCapacityMB;
  MediaType techType;
  bool isMountedFlag;
  Partition **partitions;
  int partitionCount;
  int partitionCapacity;

  void resizePartitions();

public:
  StorageMedium(const char *id, int cap, MediaType type);

  StorageMedium(const StorageMedium &other);

  ~StorageMedium();

  int getRemainingSpace() const;

  bool addPartition(Partition *p);

  bool removePartition(const char *label);

  Partition *getPartition(const char *label) const;

  Partition *getPartitionAt(int index) const;

  int getPartitionCount() const;

  void setMounted(bool state);

  bool getIsMounted() const;

  char *getMediaId() const;
  int getTotalCapacity() const;
  MediaType getTechType() const;

  void printInfo() const;
};

#endif
