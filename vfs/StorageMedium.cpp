#include"StorageMedium.h"
// physical storage device, owns its partitions
#include"Partition.h"

StorageMedium::StorageMedium(const char *id, int cap, MediaType type){
  int len = str_len(id);
  mediaId = new char[len + 1];
  str_cpy(mediaId, id);

  totalCapacityMB = cap;
  techType = type;
  isMountedFlag = false;

  partitionCapacity = 4;
  partitionCount = 0;
  partitions = new Partition *[partitionCapacity];
  for(int i = 0; i < partitionCapacity; i++)
    partitions[i] = 0;
}

StorageMedium::StorageMedium(const StorageMedium &other){
  int len = str_len(other.mediaId);
  mediaId = new char[len + 1];
  str_cpy(mediaId, other.mediaId);

  totalCapacityMB = other.totalCapacityMB;
  techType = other.techType;
  isMountedFlag = other.isMountedFlag;

  partitionCapacity = other.partitionCapacity;
  partitionCount = 0;
  partitions = new Partition *[partitionCapacity];
  for(int i = 0; i < partitionCapacity; i++)
    partitions[i] = 0;

  for(int i = 0; i < other.partitionCount; i++){
    Partition *orig = other.partitions[i];
    Partition *copy = new Partition(orig->getLabel(), orig->getCapacity(),
                                    orig->getFormatType(), this);
    partitions[partitionCount++] = copy;
  }
}

StorageMedium::~StorageMedium(){
  // we own the partitions so delete them all
  for(int i = 0; i < partitionCount; i++){
    delete partitions[i];
  }
  delete[] partitions;
  delete[] mediaId;
}

void StorageMedium::resizePartitions(){
  int newCap = partitionCapacity * 2;
  Partition **newArr = new Partition *[newCap];
  for(int i = 0; i < partitionCount; i++)
    newArr[i] = partitions[i];
  for(int i = partitionCount; i < newCap; i++)
    newArr[i] = 0;
  delete[] partitions;
  partitions = newArr;
  partitionCapacity = newCap;
}

int StorageMedium::getRemainingSpace() const {
  int allocated = 0;
  for(int i = 0; i < partitionCount; i++){
    allocated += partitions[i]->getCapacity();
  }
  return totalCapacityMB - allocated;
}

bool StorageMedium::addPartition(Partition *p){
  if(p == 0)
    return false;

  if(p->getCapacity() > getRemainingSpace()){
    cout<<"[ERROR] Partition '"<<p->getLabel()<<"' requires "
<<p->getCapacity()<<"MB but only "<<getRemainingSpace()
<<"MB remaining on medium '"<<mediaId<<"'."<<endl;
    return false;
  }

  for(int i = 0; i < partitionCount; i++){
    if(str_cmp(partitions[i]->getLabel(), p->getLabel()) == 0){
      cout<<"[ERROR] Partition '"<<p->getLabel()
<<"' already exists on medium '"<<mediaId<<"'."<<endl;
      return false;
    }
  }

  if(partitionCount >= partitionCapacity){
    resizePartitions();
  }
  partitions[partitionCount++] = p;
  return true;
}

bool StorageMedium::removePartition(const char *label){
  for(int i = 0; i < partitionCount; i++){
    if(str_cmp(partitions[i]->getLabel(), label) == 0){
      delete partitions[i];
      for(int j = i; j < partitionCount - 1; j++){
        partitions[j] = partitions[j + 1];
      }
      partitionCount--;
      partitions[partitionCount] = 0;
      return true;
    }
  }
  cout<<"[ERROR] Partition '"<<label<<"' not found on medium '"<<mediaId
<<"'."<<endl;
  return false;
}

Partition *StorageMedium::getPartition(const char *label) const {
  for(int i = 0; i < partitionCount; i++){
    if(str_cmp(partitions[i]->getLabel(), label) == 0){
      return partitions[i];
    }
  }
  return 0;
}

Partition *StorageMedium::getPartitionAt(int index) const {
  if(index < 0 || index >= partitionCount)
    return 0;
  return partitions[index];
}

int StorageMedium::getPartitionCount() const { return partitionCount; }

void StorageMedium::setMounted(bool state){ isMountedFlag = state; }

bool StorageMedium::getIsMounted() const { return isMountedFlag; }

char *StorageMedium::getMediaId() const { return mediaId; }
int StorageMedium::getTotalCapacity() const { return totalCapacityMB; }
MediaType StorageMedium::getTechType() const { return techType; }

void StorageMedium::printInfo() const {
  cout<<"StorageMedium: "<<mediaId
<<" | Type: "<<media_type_to_str(techType)
<<" | Capacity: "<<totalCapacityMB<<"MB"
<<" | Remaining: "<<getRemainingSpace()<<"MB"
<<" | Mounted: "<<(isMountedFlag ? "Yes" : "No")
<<" | Partitions: "<<partitionCount<<endl;
  for(int i = 0; i < partitionCount; i++){
    cout<<"  Partition "<<i<<": "<<partitions[i]->getLabel()<<" ("
<<partitions[i]->getCapacity()<<"MB, "
<<fs_type_to_str(partitions[i]->getFormatType())<<")"<<endl;
  }
}
