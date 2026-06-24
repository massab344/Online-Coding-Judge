#include"Partition.h"
// logical subdivision of a storage medium
#include"StorageMedium.h"

// VFS stuff
Partition::Partition(const char *lbl, int cap, FileSystemType fmt,
                     StorageMedium *parent){
  int len = str_len(lbl);
  label = new char[len + 1];
  str_cpy(label, lbl);

  allocatedCapacityMB = cap;
  formatType = fmt;
  parentMedium = parent;

  Permission rootPerm;
  rootDirectory = new Directory("/", 0, rootPerm, 0);

  usedSpace = 0;
}

Partition::Partition(const Partition &other){
  int len = str_len(other.label);
  label = new char[len + 1];
  str_cpy(label, other.label);

  allocatedCapacityMB = other.allocatedCapacityMB;
  formatType = other.formatType;
  parentMedium = other.parentMedium;

  if(other.rootDirectory){
    rootDirectory = new Directory(*other.rootDirectory);
  }else{
    rootDirectory = 0;
  }

  usedSpace = other.usedSpace;
}

Partition::~Partition(){
  delete rootDirectory;
  delete[] label;
}

char *Partition::getLabel() const { return label; }
int Partition::getCapacity() const { return allocatedCapacityMB; }
FileSystemType Partition::getFormatType() const { return formatType; }
StorageMedium *Partition::getParentMedium() const { return parentMedium; }
Directory *Partition::getRootDirectory() const { return rootDirectory; }
int Partition::getUsedSpace() const { return usedSpace; }

int Partition::getRemainingSpaceMB() const {
  int usedMB = usedSpace / (1024 * 1024);
  return allocatedCapacityMB - usedMB;
}

// check if the partition has enugh space for the given bytes
bool Partition::canAccommodate(int sizeBytes) const {
  long long totalCapacityBytes = (long long)allocatedCapacityMB * 1024 * 1024;
  long long newUsedBytes = (long long)usedSpace + sizeBytes;
  return newUsedBytes <= totalCapacityBytes;
}

bool Partition::addToUsedSpace(int sizeBytes){
  if(!canAccommodate(sizeBytes)){
    long long totalCapacityBytes = (long long)allocatedCapacityMB * 1024 * 1024;
    long long availableBytes = totalCapacityBytes - usedSpace;
    cout<<"[ERROR] Capacity exceeded on partition '"<<label
<<"'. Available: "<<availableBytes<<" bytes, "
<<"Required: "<<sizeBytes<<" bytes"<<endl;
    return false;
  }
  usedSpace += sizeBytes;
  return true;
}

void Partition::subtractFromUsedSpace(int sizeBytes){
  usedSpace -= sizeBytes;
  if(usedSpace < 0)
    usedSpace = 0; // dont go negative
}

void Partition::setRootDirectory(Directory *root){
  if(rootDirectory)
    delete rootDirectory;
  rootDirectory = root;
}

void Partition::printInfo() const {
  cout<<"Partition: "<<label<<" | Capacity: "<<allocatedCapacityMB
<<"MB"
<<" | Used: "<<usedSpace<<" bytes"
<<" | Remaining: "<<getRemainingSpaceMB()<<"MB"
<<" | Format: "<<fs_type_to_str(formatType)<<endl;
}
