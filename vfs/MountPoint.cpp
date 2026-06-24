#include"MountPoint.h"
// mount point - directory that can have a partition mounted into it
#include"Partition.h"

MountPoint::MountPoint(const char *n, User *own, Permission perm,
                       Directory *par)
    : Directory(n, own, perm, par){
  mountedPartition = 0;
}

MountPoint::~MountPoint(){
  mountedPartition = 0;
}

const char *MountPoint::getType() const { return "MountPoint"; }

// link the partition to this mount point
bool MountPoint::mountPartition(Partition *p){
  if(p == 0){
    cout<<"[ERROR] Cannot mount a null partition."<<endl;
    return false;
  }

  if(mountedPartition != 0){
    cout<<"[ERROR] Mount point '"<<name
<<"' already has a partition mounted."<<endl;
    return false;
  }

  mountedPartition = p;
  cout<<"[OK] Partition mounted at mount point '"<<name<<"'."<<endl;
  return true;
}

void MountPoint::unmountPartition(){
  if(mountedPartition == 0){
    cout<<"[WARN] No partition mounted at '"<<name<<"'."<<endl;
    return;
  }
  cout<<"[OK] Partition unmounted from mount point '"<<name<<"'."<<endl;
  mountedPartition = 0;
}

bool MountPoint::isMounted() const { return mountedPartition != 0; }

Partition *MountPoint::getMountedPartition() const { return mountedPartition; }

Directory *MountPoint::getMountedRoot() const {
  if(mountedPartition == 0)
    return 0;
  return mountedPartition->getRootDirectory();
}

int MountPoint::getSize() const {
  int total = Directory::getSize();
  if(mountedPartition != 0 && mountedPartition->getRootDirectory() != 0){
    total += mountedPartition->getRootDirectory()->getSize();
  }
  return total;
}

void MountPoint::printMountInfo() const {
  char permStr[10];
  permissions.toString(permStr, 10);
  cout<<"MountPoint: "<<name
<<" | Mounted: "<<(mountedPartition ? "Yes" : "No")
<<" | Owner: "<<(owner ? owner->getUsername() : "none")
<<" | Permissions: "<<permStr<<endl;
  if(mountedPartition){
    cout<<"  Mounted partition: "<<mountedPartition->getLabel()<<endl;
  }
}
