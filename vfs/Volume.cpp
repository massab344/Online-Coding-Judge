#include"Volume.h"
#include<cstdio>
// top level authority for the VFS

Volume::Volume(const char *name){
  int len = str_len(name);
  volumeName = new char[len + 1];
  str_cpy(volumeName, name);

  mediaCapacity = 4;
  mediaCount = 0;
  media = new StorageMedium *[mediaCapacity];
  for(int i = 0; i < mediaCapacity; i++)
    media[i] = 0;

  userCapacity = 8;
  userCount = 0;
  userRegistry = new User *[userCapacity];
  for(int i = 0; i < userCapacity; i++)
    userRegistry[i] = 0;

  mountCapacity = 4;
  mountCount = 0;
  mountedPartitions = new Partition *[mountCapacity];
  mountPoints = new MountPoint *[mountCapacity];
  for(int i = 0; i < mountCapacity; i++){
    mountedPartitions[i] = 0;
    mountPoints[i] = 0;
  }

  primaryPartition = 0;
}

Volume::~Volume(){
  delete[] volumeName;

  for(int i = 0; i < userCount; i++){
    delete userRegistry[i];
  }
  delete[] userRegistry;

  for(int i = 0; i < mediaCount; i++){
    delete media[i];
  }
  delete[] media;

  delete[] mountedPartitions;
  delete[] mountPoints;
}

void Volume::resizeMedia(){
  // double the capacity when full
  int newCap = mediaCapacity * 2;
  StorageMedium **newArr = new StorageMedium *[newCap];
  for(int i = 0; i < mediaCount; i++)
    newArr[i] = media[i];
  for(int i = mediaCount; i < newCap; i++)
    newArr[i] = 0;
  delete[] media;
  media = newArr;
  mediaCapacity = newCap;
}

void Volume::resizeUsers(){
  int newCap = userCapacity * 2;
  User **newArr = new User *[newCap];
  for(int i = 0; i < userCount; i++)
    newArr[i] = userRegistry[i];
  for(int i = userCount; i < newCap; i++)
    newArr[i] = 0;
  delete[] userRegistry;
  userRegistry = newArr;
  userCapacity = newCap;
}

void Volume::resizeMounts(){
  int newCap = mountCapacity * 2;
  Partition **newParts = new Partition *[newCap];
  MountPoint **newMPs = new MountPoint *[newCap];
  for(int i = 0; i < mountCount; i++){
    newParts[i] = mountedPartitions[i];
    newMPs[i] = mountPoints[i];
  }
  for(int i = mountCount; i < newCap; i++){
    newParts[i] = 0;
    newMPs[i] = 0;
  }
  delete[] mountedPartitions;
  delete[] mountPoints;
  mountedPartitions = newParts;
  mountPoints = newMPs;
  mountCapacity = newCap;
}

void Volume::addMedia(StorageMedium *m){
  if(m == 0)
    return;
  if(mediaCount >= mediaCapacity)
    resizeMedia();
  media[mediaCount++] = m;
}

StorageMedium *Volume::getMedia(const char *mediaId) const {
  for(int i = 0; i < mediaCount; i++){
    if(str_cmp(media[i]->getMediaId(), mediaId) == 0){
      return media[i];
    }
  }
  return 0;
}

int Volume::getMediaCount() const { return mediaCount; }

bool Volume::registerUser(User *u){
  // check for duplicate username or id before adding
  if(u == 0)
    return false;

  for(int i = 0; i < userCount; i++){
    if(str_cmp(userRegistry[i]->getUsername(), u->getUsername()) == 0){
      cout<<"[ERROR] Username '"<<u->getUsername()
<<"' already registered."<<endl;
      return false;
    }
    if(userRegistry[i]->getUserId() == u->getUserId()){
      cout<<"[ERROR] User ID "<<u->getUserId()<<" already registered."
<<endl;
      return false;
    }
  }

  if(userCount >= userCapacity)
    resizeUsers();
  userRegistry[userCount++] = u;
  return true;
}

User *Volume::findUser(const char *username) const {
  for(int i = 0; i < userCount; i++){
    if(str_cmp(userRegistry[i]->getUsername(), username) == 0){
      return userRegistry[i];
    }
  }
  return 0;
}

User *Volume::findUserById(int uid) const {
  for(int i = 0; i < userCount; i++){
    if(userRegistry[i]->getUserId() == uid){
      return userRegistry[i];
    }
  }
  return 0;
}

int Volume::getUserCount() const { return userCount; }

void Volume::setPrimaryPartition(Partition *p){ primaryPartition = p; }

Partition *Volume::getPrimaryPartition() const { return primaryPartition; }

bool Volume::mountPartitionAt(Partition *p, MountPoint *mp){
  // cant mount same partition twice
  if(p == 0 || mp == 0){
    cout<<"[ERROR] Cannot mount: null partition or mount point."<<endl;
    return false;
  }

  for(int i = 0; i < mountCount; i++){
    if(mountedPartitions[i] == p){
      cout<<"[ERROR] Partition '"<<p->getLabel()
<<"' is already mounted at mount point '"
<<mountPoints[i]->getName()<<"'."<<endl;
      return false;
    }
  }

  if(!mp->mountPartition(p))
    return false;

  if(mountCount >= mountCapacity)
    resizeMounts();
  mountedPartitions[mountCount] = p;
  mountPoints[mountCount] = mp;
  mountCount++;

  return true;
}

bool Volume::unmountPartition(Partition *p){
  if(p == 0)
    return false;

  for(int i = 0; i < mountCount; i++){
    if(mountedPartitions[i] == p){
      mountPoints[i]->unmountPartition();
      for(int j = i; j < mountCount - 1; j++){
        mountedPartitions[j] = mountedPartitions[j + 1];
        mountPoints[j] = mountPoints[j + 1];
      }
      mountCount--;
      mountedPartitions[mountCount] = 0;
      mountPoints[mountCount] = 0;
      return true;
    }
  }
  cout<<"[ERROR] Partition '"<<p->getLabel()<<"' is not mounted."<<endl;
  return false;
}

File *Volume::createFile(Directory *parent, const char *name, User *owner,
                         Permission perm){
  // check permsisions before creating
  if(parent == 0 || name == 0 || owner == 0){
    cout<<"[ERROR] Cannot create file: null parameters."<<endl;
    return 0;
  }

  if(findUserById(owner->getUserId()) == 0){
    cout<<"[ERROR] Owner '"<<owner->getUsername()
<<"' is not a registered user."<<endl;
    return 0;
  }

  if(!parent->getPermissions()->canWrite(owner, parent->getOwner(),
                                          parent->getOwnerGroupId())){
    cout<<"[ERROR] Permission denied: user '"<<owner->getUsername()
<<"' cannot create files in directory '"<<parent->getName()<<"'."
<<endl;
    return 0;
  }

  File *file = new File(name, owner, perm);

  if(!parent->addChild(file)){
    delete file;
    return 0;
  }

  return file;
}

Directory *Volume::createDirectory(Directory *parent, const char *name,
                                   User *owner, Permission perm){
  if(parent == 0 || name == 0 || owner == 0){
    cout<<"[ERROR] Cannot create directory: null parameters."<<endl;
    return 0;
  }

  if(findUserById(owner->getUserId()) == 0){
    cout<<"[ERROR] Owner '"<<owner->getUsername()
<<"' is not a registered user."<<endl;
    return 0;
  }

  if(!parent->getPermissions()->canWrite(owner, parent->getOwner(),
                                          parent->getOwnerGroupId())){
    cout<<"[ERROR] Permission denied: user '"<<owner->getUsername()
<<"' cannot create directories in '"<<parent->getName()<<"'."
<<endl;
    return 0;
  }

  Directory *dir = new Directory(name, owner, perm, parent);

  if(!parent->addChild(dir)){
    delete dir;
    return 0;
  }

  return dir;
}

SymLink *Volume::createSymLink(Directory *parent, const char *name, User *owner,
                               Permission perm, FileSystemEntity *target){
  if(parent == 0 || name == 0 || owner == 0){
    cout<<"[ERROR] Cannot create symlink: null parameters."<<endl;
    return 0;
  }

  if(findUserById(owner->getUserId()) == 0){
    cout<<"[ERROR] Owner '"<<owner->getUsername()
<<"' is not a registered user."<<endl;
    return 0;
  }

  if(!parent->getPermissions()->canWrite(owner, parent->getOwner(),
                                          parent->getOwnerGroupId())){
    cout<<"[ERROR] Permission denied: user '"<<owner->getUsername()
<<"' cannot create symlinks in '"<<parent->getName()<<"'."
<<endl;
    return 0;
  }

  SymLink *link = new SymLink(name, owner, perm, target);

  if(!parent->addChild(link)){
    delete link;
    return 0;
  }

  return link;
}

MountPoint *Volume::createMountPoint(Directory *parent, const char *name,
                                     User *owner, Permission perm){
  if(parent == 0 || name == 0 || owner == 0){
    cout<<"[ERROR] Cannot create mount point: null parameters."<<endl;
    return 0;
  }

  if(findUserById(owner->getUserId()) == 0){
    cout<<"[ERROR] Owner '"<<owner->getUsername()
<<"' is not a registered user."<<endl;
    return 0;
  }

  if(!parent->getPermissions()->canWrite(owner, parent->getOwner(),
                                          parent->getOwnerGroupId())){
    cout<<"[ERROR] Permission denied: user '"<<owner->getUsername()
<<"' cannot create mount points in '"<<parent->getName()<<"'."
<<endl;
    return 0;
  }

  MountPoint *mp = new MountPoint(name, owner, perm, parent);

  if(!parent->addChild(mp)){
    delete mp;
    return 0;
  }

  return mp;
}

bool Volume::deleteEntity(FileSystemEntity *entity, User *requester){
  // need ownership or superuser to delete
  if(entity == 0 || requester == 0)
    return false;

  Directory *parentDir = findParentOf(entity);

  if(parentDir != 0){
    if(!parentDir->getPermissions()->canWrite(requester, parentDir->getOwner(),
                                               parentDir->getOwnerGroupId())){
      cout<<"[ERROR] Permission denied: user '"<<requester->getUsername()
<<"' cannot delete from directory '"<<parentDir->getName()<<"'."
<<endl;
      return false;
    }
  }

  if(entity->getOwner() != 0 &&
      entity->getOwner()->getUserId() != requester->getUserId() &&
      !requester->isSuperUser()){
    cout<<"[ERROR] Permission denied: user '"<<requester->getUsername()
<<"' cannot delete entity owned by '"
<<entity->getOwner()->getUsername()<<"'."<<endl;
    return false;
  }

  if(parentDir != 0){
    int sizeToFree = entity->getSize();
    Partition *part = findPartitionForEntity(entity);
    bool removed = parentDir->removeChild(entity->getName());
    if(removed && part != 0 && sizeToFree > 0){
      part->subtractFromUsedSpace(sizeToFree);
    }
    return removed;
  }

  cout<<"[WARN] Cannot determine parent directory for '"<<entity->getName()
<<"'."<<endl;
  return false;
}

// detach from source and attach to destination
bool Volume::moveEntity(FileSystemEntity *entity, Directory *dest,
                        User *requester){
  if(entity == 0 || dest == 0 || requester == 0)
    return false;

  const char *type = entity->getType();

  if(str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0){
    if(entity == dest){
      cout<<"[ERROR] Cannot move directory '"<<entity->getName()
<<"' into itself."<<endl;
      return false;
    }
    Directory *walker = dest;
    while(walker != 0){
      if(walker == (Directory *)entity){
        cout<<"[ERROR] Cannot move directory '"<<entity->getName()
<<"' into its own descendant '"<<dest->getName()<<"'."<<endl;
        return false;
      }
      walker = walker->getParent();
    }
  }

  Directory *sourceDir = findParentOf(entity);

  if(sourceDir != 0){
    if(!sourceDir->getPermissions()->canWrite(requester, sourceDir->getOwner(),
                                               sourceDir->getOwnerGroupId())){
      cout<<"[ERROR] Permission denied: user '"<<requester->getUsername()
<<"' cannot remove from source directory '"<<sourceDir->getName()
<<"'."<<endl;
      return false;
    }
  }

  if(!dest->getPermissions()->canWrite(requester, dest->getOwner(),
                                        dest->getOwnerGroupId())){
    cout<<"[ERROR] Permission denied: user '"<<requester->getUsername()
<<"' cannot add to destination directory '"<<dest->getName()<<"'."
<<endl;
    return false;
  }

  if(dest->getChild(entity->getName()) != 0){
    cout<<"[ERROR] An entity named '"<<entity->getName()
<<"' already exists in destination directory '"<<dest->getName()
<<"'."<<endl;
    return false;
  }

  if(sourceDir != 0){
    FileSystemEntity *detached = sourceDir->detachChild(entity->getName());
    if(detached == 0){
      cout<<"[ERROR] Could not detach entity '"<<entity->getName()
<<"' from source directory."<<endl;
      return false;
    }
  }

  if(!dest->addChild(entity)){
    if(sourceDir != 0)
      sourceDir->addChild(entity);
    return false;
  }

  if(str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0){
    ((Directory *)entity)->setParent(dest);
  }

  cout<<"[OK] Moved entity '"<<entity->getName()<<"' to directory '"
<<dest->getName()<<"'."<<endl;
  return true;
}

// creates independent copy, different handling per type
FileSystemEntity *Volume::copyEntity(FileSystemEntity *entity, Directory *dest,
                                     User *requester){
  if(entity == 0 || dest == 0 || requester == 0)
    return 0;

  if(!entity->getPermissions()->canRead(requester, entity->getOwner(),
                                         entity->getOwnerGroupId())){
    cout<<"[ERROR] Permission denied: user '"<<requester->getUsername()
<<"' cannot read entity '"<<entity->getName()<<"'."<<endl;
    return 0;
  }

  if(!dest->getPermissions()->canWrite(requester, dest->getOwner(),
                                        dest->getOwnerGroupId())){
    cout<<"[ERROR] Permission denied: user '"<<requester->getUsername()
<<"' cannot write to directory '"<<dest->getName()<<"'."<<endl;
    return 0;
  }

  const char *type = entity->getType();

  if(str_cmp(type, "File") == 0){
    File *origFile = (File *)entity;
    int copySize = origFile->getSize();

    Partition *destPart = findPartitionForEntity(dest);
    if(destPart != 0 && !destPart->canAccommodate(copySize)){
      cout<<"[ERROR] Capacity constraint: partition '"<<destPart->getLabel()
<<"' cannot accommodate copy of "<<copySize<<" bytes."<<endl;
      return 0;
    }

    File *newFile =
        new File(origFile->getName(), requester, *origFile->getPermissions());
    newFile->setContent(origFile->getContent(), requester);

    if(!dest->addChild(newFile)){
      delete newFile;
      return 0;
    }
    if(destPart != 0 && copySize > 0){
      destPart->addToUsedSpace(copySize);
    }
    cout<<"[OK] Copied file '"<<entity->getName()<<"' to directory '"
<<dest->getName()<<"'."<<endl;
    return newFile;

  }else if(str_cmp(type, "Directory") == 0 ||
             str_cmp(type, "MountPoint") == 0){
    Directory *origDir = (Directory *)entity;
    Directory *newDir = origDir->deepCopy(requester);
    newDir->setParent(dest);

    if(!dest->addChild(newDir)){
      delete newDir;
      return 0;
    }
    cout<<"[OK] Deep-copied directory '"<<entity->getName()
<<"' to directory '"<<dest->getName()<<"'."<<endl;
    return newDir;

  }else if(str_cmp(type, "SymLink") == 0){
    SymLink *origLink = (SymLink *)entity;
    SymLink *newLink =
        new SymLink(origLink->getName(), requester, *origLink->getPermissions(),
                    origLink->getTarget());

    if(!dest->addChild(newLink)){
      delete newLink;
      return 0;
    }
    cout<<"[OK] Copied symlink '"<<entity->getName()<<"' to directory '"
<<dest->getName()<<"'."<<endl;
    return newLink;
  }

  return 0;
}

bool Volume::modifyFile(File *file, const char *newContent, User *requester){
  // checks write permission and capacity before modifying
  if(file == 0 || requester == 0)
    return false;

  if(!file->getPermissions()->canWrite(requester, file->getOwner(),
                                        file->getOwnerGroupId())){
    cout<<"[ERROR] Permission denied: user '"<<requester->getUsername()
<<"' cannot modify file '"<<file->getName()<<"'."<<endl;
    return false;
  }

  int oldSize = file->getSize();
  int newSize = str_len(newContent);
  int delta = newSize - oldSize;

  if(delta > 0){
    Partition *part = findPartitionForEntity(file);
    if(part != 0 && !part->canAccommodate(delta)){
      cout<<"[ERROR] Capacity constraint: partition '"<<part->getLabel()
<<"' cannot accommodate "<<delta<<" additional bytes. "
<<"Available: "<<part->getRemainingSpaceMB()<<"MB."<<endl;
      return false;
    }
    if(part != 0)
      part->addToUsedSpace(delta);
  }else if(delta < 0){
    Partition *part = findPartitionForEntity(file);
    if(part != 0)
      part->subtractFromUsedSpace(-delta);
  }

  file->setContent(newContent, requester);
  cout<<"[OK] File '"<<file->getName()<<"' modified by '"
<<requester->getUsername()<<"'."<<endl;
  return true;
}

void Volume::searchRecursive(Directory *start, const char *pattern) const {
  if(start == 0 || pattern == 0)
    return;

  int resultCapacity = 16;
  int resultCount = 0;
  FileSystemEntity **results = new FileSystemEntity *[resultCapacity];

  start->findByName(pattern, results, &resultCount, &resultCapacity);

  cout<<"Search results for pattern '"<<pattern<<"' (found "
<<resultCount<<" matches):"<<endl;
  for(int i = 0; i < resultCount; i++){
    char permStr[10];
    results[i]->getPermissions()->toString(permStr, 10);
    cout<<"  "<<results[i]->getType()<<": "<<results[i]->getName()
<<" | Size: "<<results[i]->getSize()<<" bytes"
<<" | Owner: "
<<(results[i]->getOwner() ? results[i]->getOwner()->getUsername()
                                    : "none")
<<" | Permissions: "<<permStr<<endl;
  }

  delete[] results;
}

int Volume::computeSubtreeSize(FileSystemEntity *entity) const {
  if(entity == 0)
    return 0;
  return entity->getSize();
}

void Volume::listShallow(Directory *dir) const {
  if(dir == 0)
    return;

  cout<<"Shallow listing of directory '"<<dir->getName()<<"' ("
<<dir->getChildCount()<<" items):"<<endl;
  for(int i = 0; i < dir->getChildCount(); i++){
    FileSystemEntity *child = dir->getChildAt(i);
    char permStr[10];
    child->getPermissions()->toString(permStr, 10);
    cout<<"  "<<child->getType()<<": "<<child->getName()
<<" | Size: "<<child->getSize()<<" bytes"
<<" | Owner: "
<<(child->getOwner() ? child->getOwner()->getUsername() : "none")
<<" | Permissions: "<<permStr<<endl;
  }
}

void Volume::listDeep(Directory *dir, int depth) const {
  if(dir == 0)
    return;

  for(int i = 0; i < depth; i++)
    cout<<"  ";
  char permStr[10];
  dir->getPermissions()->toString(permStr, 10);
  cout<<"[D] "<<dir->getName()<<" ("<<dir->getSize()<<" bytes, "
<<(dir->getOwner() ? dir->getOwner()->getUsername() : "none")<<", "
<<permStr<<")"<<endl;

  for(int i = 0; i < dir->getChildCount(); i++){
    FileSystemEntity *child = dir->getChildAt(i);
    const char *type = child->getType();

    if(str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0){
      listDeep((Directory *)child, depth + 1);
    }else{
      for(int j = 0; j <= depth; j++)
        cout<<"  ";
      child->getPermissions()->toString(permStr, 10);
      if(str_cmp(type, "File") == 0){
        cout<<"[F] "<<child->getName()<<" ("<<child->getSize()
<<" bytes, "
<<(child->getOwner() ? child->getOwner()->getUsername() : "none")
<<", "<<permStr<<")"<<endl;
      }else if(str_cmp(type, "SymLink") == 0){
        SymLink *sl = (SymLink *)child;
        cout<<"[L] "<<child->getName()<<" -> "
<<(sl->getTarget() ? sl->getTarget()->getName() : "DANGLING")
<<" ("
<<(child->getOwner() ? child->getOwner()->getUsername() : "none")
<<", "<<permStr<<")"<<endl;
      }
    }
  }
}

// scan all partitions for symlinks pointing to null
void Volume::detectDanglingLinks() const {
  if(primaryPartition == 0 || primaryPartition->getRootDirectory() == 0){
    cout<<"[WARN] No primary partition or root directory."<<endl;
    return;
  }

  int linkCap = 16;
  int linkCount = 0;
  SymLink **links = new SymLink *[linkCap];
  collectSymLinks(primaryPartition->getRootDirectory(), links, &linkCount,
                  &linkCap);

  for(int m = 0; m < mountCount; m++){
    if(mountPoints[m] != 0 && mountPoints[m]->isMounted()){
      Directory *mountedRoot = mountPoints[m]->getMountedRoot();
      if(mountedRoot){
        collectSymLinks(mountedRoot, links, &linkCount, &linkCap);
      }
    }
  }

  cout<<"Dangling link detection ("<<linkCount
<<" symlinks scanned):"<<endl;
  int danglingCount = 0;
  for(int i = 0; i < linkCount; i++){
    if(links[i]->isDangling()){
      cout<<"  DANGLING: "<<links[i]->getName()<<" (owner: "
<<(links[i]->getOwner() ? links[i]->getOwner()->getUsername()
                                    : "none")
<<")"<<endl;
      danglingCount++;
    }
  }
  if(danglingCount == 0){
    cout<<"  No dangling links found."<<endl;
  }

  delete[] links;
}

void Volume::collectSymLinks(Directory *dir, SymLink **&links, int *count,
                             int *cap) const {
  if(dir == 0)
    return;
  for(int i = 0; i < dir->getChildCount(); i++){
    FileSystemEntity *child = dir->getChildAt(i);
    const char *type = child->getType();

    if(str_cmp(type, "SymLink") == 0){
      if(*count >= *cap){
        int newCap = *cap * 2;
        SymLink **newArr = new SymLink *[newCap];
        for(int j = 0; j < *count; j++)
          newArr[j] = links[j];
        for(int j = *count; j < newCap; j++)
          newArr[j] = 0;
        delete[] links;
        links = newArr;
        *cap = newCap;
      }
      links[*count] = (SymLink *)child;
      (*count)++;
    }else if(str_cmp(type, "Directory") == 0 ||
               str_cmp(type, "MountPoint") == 0){
      collectSymLinks((Directory *)child, links, count, cap);
    }
  }
}

bool Volume::validateGlobalConstraints() const {
  // Verify total data doesnt exceed combined media capacity
  bool valid = true;

  int totalUsedBytes = 0;
  for(int i = 0; i < mediaCount; i++){
    for(int j = 0; j < media[i]->getPartitionCount(); j++){
      Partition *p = media[i]->getPartitionAt(j);
      if(p)
        totalUsedBytes += p->getUsedSpace();
    }
  }

  int totalCapacityMB = 0;
  for(int i = 0; i < mediaCount; i++){
    totalCapacityMB += media[i]->getTotalCapacity();
  }

  int totalUsedMB = totalUsedBytes / (1024 * 1024);
  if(totalUsedMB > totalCapacityMB){
    cout<<"[VIOLATION] Total used space ("<<totalUsedMB
<<"MB) exceeds combined capacity ("<<totalCapacityMB<<"MB)."
<<endl;
    valid = false;
  }

  int danglingTotal = 0;
  int unregisteredOwners = 0;
  for(int i = 0; i < mediaCount; i++){
    for(int j = 0; j < media[i]->getPartitionCount(); j++){
      Partition *p = media[i]->getPartitionAt(j);
      if(p == 0 || p->getRootDirectory() == 0)
        continue;

      int linkCap = 16;
      int linkCount = 0;
      SymLink **links = new SymLink *[linkCap];
      collectSymLinks(p->getRootDirectory(), links, &linkCount, &linkCap);
      for(int k = 0; k < linkCount; k++){
        if(links[k]->isDangling())
          danglingTotal++;
      }
      delete[] links;
    }
  }

  if(danglingTotal > 0){
    cout<<"[INFO] Found "<<danglingTotal
<<" dangling symlink(s) across all partitions."<<endl;
  }

  if(primaryPartition != 0 && primaryPartition->getRootDirectory() != 0){
    Directory *root = primaryPartition->getRootDirectory();
    if(root->getOwner() != 0 &&
        findUserById(root->getOwner()->getUserId()) == 0){
      unregisteredOwners++;
    }
    for(int i = 0; i < root->getChildCount(); i++){
      FileSystemEntity *c = root->getChildAt(i);
      if(c != 0 && c->getOwner() != 0 &&
          findUserById(c->getOwner()->getUserId()) == 0){
        unregisteredOwners++;
      }
    }
  }

  if(unregisteredOwners > 0){
    cout<<"[VIOLATION] Found "<<unregisteredOwners
<<" entity owner(s) not in user registry."<<endl;
    valid = false;
  }

  if(valid){
    cout<<"[OK] All global constraints are satisfied."<<endl;
  }
  return valid;
}

// walk up to root dir then match against partition roots
Partition *Volume::findPartitionForEntity(FileSystemEntity *entity) const {
  if(entity == 0)
    return 0;

  Directory *rootDir = 0;
  FileSystemEntity *current = entity;
  while(current != 0){
    const char *type = current->getType();
    if(str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0){
      Directory *dir = (Directory *)current;
      if(dir->getParent() == 0){
        rootDir = dir;
        break;
      }
      current = (FileSystemEntity *)dir->getParent();
    }else{
      break;
    }
  }

  if(rootDir != 0){
    for(int i = 0; i < mediaCount; i++){
      StorageMedium *med = media[i];
      for(int j = 0; j < med->getPartitionCount(); j++){
        Partition *part = med->getPartitionAt(j);
        if(part != 0 && part->getRootDirectory() == rootDir)
          return part;
      }
    }
  }

  for(int i = 0; i < mediaCount; i++){
    StorageMedium *med = media[i];
    for(int j = 0; j < med->getPartitionCount(); j++){
      Partition *part = med->getPartitionAt(j);
      if(part != 0 && part->getRootDirectory() != 0){
        if(isEntityInTree(part->getRootDirectory(), entity))
          return part;
      }
    }
  }

  if(primaryPartition != 0)
    return primaryPartition;
  return 0;
}

bool Volume::isEntityInTree(Directory *root, FileSystemEntity *target) const {
  if(root == 0 || target == 0)
    return false;
  for(int i = 0; i < root->getChildCount(); i++){
    FileSystemEntity *child = root->getChildAt(i);
    if(child == target)
      return true;
    if(child != 0){
      const char *type = child->getType();
      if(str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0){
        if(isEntityInTree((Directory *)child, target))
          return true;
      }
    }
  }
  return false;
}

// search tree to find which directory contains this entity
Directory *Volume::findParentOf(FileSystemEntity *entity) const {
  if(entity == 0)
    return 0;
  const char *type = entity->getType();
  if(str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0){
    return ((Directory *)entity)->getParent();
  }
  for(int i = 0; i < mediaCount; i++){
    StorageMedium *med = media[i];
    for(int j = 0; j < med->getPartitionCount(); j++){
      Partition *part = med->getPartitionAt(j);
      if(part != 0 && part->getRootDirectory() != 0){
        Directory *root = part->getRootDirectory();
        for(int k = 0; k < root->getChildCount(); k++){
          if(root->getChildAt(k) == entity)
            return root;
        }
        Directory *found = findParentInTree(root, entity);
        if(found != 0)
          return found;
      }
    }
  }
  return 0;
}

Directory *Volume::findParentInTree(Directory *dir, FileSystemEntity *target) const {
  if(dir == 0)
    return 0;
  for(int i = 0; i < dir->getChildCount(); i++){
    FileSystemEntity *child = dir->getChildAt(i);
    if(child == target)
      return dir;
    const char *type = child->getType();
    if(str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0){
      Directory *found = findParentInTree((Directory *)child, target);
      if(found != 0)
        return found;
    }
  }
  return 0;
}

void Volume::printStorageSummary() const {
  cout<<"\n========== Storage Summary =========="<<endl;
  cout<<"Volume: "<<volumeName<<endl;
  for(int i = 0; i < mediaCount; i++){
    media[i]->printInfo();
  }
  cout<<"====================================="<<endl;
}

void Volume::printUserRegistry() const {
  cout<<"\n========== User Registry =========="<<endl;
  cout<<"Registered users: "<<userCount<<endl;
  for(int i = 0; i < userCount; i++){
    userRegistry[i]->printInfo();
  }
  cout<<"==================================="<<endl;
}

void Volume::printDirectoryTree() const {
  cout<<"\n========== Directory Tree =========="<<endl;
  if(primaryPartition != 0 && primaryPartition->getRootDirectory() != 0){
    primaryPartition->getRootDirectory()->printTree(0);
  }
  cout<<"===================================="<<endl;
}

void Volume::printFullState() const {
  cout<<"\n===================================================="<<endl;
  cout<<"  VIRTUAL FILE SYSTEM — Full State Report"<<endl;
  cout<<"  Volume: "<<volumeName<<endl;
  cout<<"===================================================="<<endl;
  printStorageSummary();
  printUserRegistry();
  printDirectoryTree();
  validateGlobalConstraints();
  cout<<"===================================================="<<endl;
}

char *Volume::getVolumeName() const { return volumeName; }

bool Volume::removeUser(const char *username){
  if(username == 0) return false;
  for(int i = 0; i < userCount; i++){
    if(str_cmp(userRegistry[i]->getUsername(), username) == 0){
      delete userRegistry[i];
      for(int j = i; j < userCount - 1; j++)
        userRegistry[j] = userRegistry[j + 1];
      userCount--;
      userRegistry[userCount] = 0;
      return true;
    }
  }
  return false;
}

// resolve path string to entity pointer
FileSystemEntity *Volume::getEntity(const char *path) const {
  if(path == 0 || path[0] != '/' || primaryPartition == 0)
    return 0;
  Directory *root = primaryPartition->getRootDirectory();
  if(root == 0) return 0;
  if(path[0] == '/' && path[1] == '\0')
    return root;

  const char *p = path + 1;
  Directory *current = root;

  while(*p != '\0'){
    char segment[256];
    int si = 0;
    while(*p != '\0' && *p != '/' && si < 255){
      segment[si++] = *p++;
    }
    segment[si] = '\0';
    if(*p == '/') p++;

    if(segment[0] == '\0') continue;

    FileSystemEntity *child = current->getChild(segment);
    if(child == 0) return 0;

    if(*p == '\0')
      return child;

    const char *type = child->getType();
    if(str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0){
      current = (Directory *)child;
    } else {
      return 0;
    }
  }
  return current;
}

// --- save helpers ---

void Volume::buildEntityPath(FileSystemEntity *entity, Partition *, char *buf, int bufSize) const {
  if(entity == 0 || bufSize <= 0){ buf[0] = '\0'; return; }

  const char *type = entity->getType();
  bool isDir = (str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0);

  if(isDir){
    Directory *d = (Directory *)entity;
    if(d->getParent() == 0){
      buf[0] = '/'; buf[1] = '\0';
      return;
    }
  }

  const char *names[128];
  int depth = 0;

  if(isDir){
    Directory *d = (Directory *)entity;
    while(d != 0 && d->getParent() != 0 && depth < 128){
      names[depth++] = d->getName();
      d = d->getParent();
    }
  } else {
    names[depth++] = entity->getName();
    Directory *par = findParentOf(entity);
    while(par != 0 && par->getParent() != 0 && depth < 128){
      names[depth++] = par->getName();
      par = par->getParent();
    }
  }

  int pos = 0;
  for(int i = depth - 1; i >= 0 && pos < bufSize - 1; i--){
    if(pos < bufSize - 1) buf[pos++] = '/';
    for(int j = 0; names[i][j] != '\0' && pos < bufSize - 1; j++)
      buf[pos++] = names[i][j];
  }
  buf[pos] = '\0';
}

static void writeStr(FILE *fp, const char *key, const char *val){
  fputs(key, fp);
  fputc(':', fp);
  if(val) fputs(val, fp);
  fputc('\n', fp);
}

static void writeInt(FILE *fp, const char *key, int val){
  char num[20];
  int_to_str(val, num);
  fputs(key, fp);
  fputc(':', fp);
  fputs(num, fp);
  fputc('\n', fp);
}

static void writeSep(FILE *fp){
  fputs("---\n", fp);
}

void Volume::saveDirectory(FILE *fp, Directory *dir, Partition *part) const {
  if(dir == 0) return;

  for(int i = 0; i < dir->getChildCount(); i++){
    FileSystemEntity *child = dir->getChildAt(i);
    if(child == 0) continue;
    const char *type = child->getType();

    char pathBuf[1024];
    buildEntityPath(child, part, pathBuf, 1024);

    char permStr[10];
    child->getPermissions()->toString(permStr, 10);

    if(str_cmp(type, "Directory") == 0){
      writeStr(fp, "TYPE", "DIRECTORY");
      writeStr(fp, "PARTITION", part->getLabel());
      writeStr(fp, "PATH", pathBuf);
      writeStr(fp, "NAME", child->getName());
      writeInt(fp, "OWNER_USER_ID", child->getOwner() ? child->getOwner()->getUserId() : -1);
      writeStr(fp, "PERMS", permStr);
      writeInt(fp, "ATTR_COUNT", child->getAttributeCount());
      for(int a = 0; a < child->getAttributeCount(); a++){
        ExtendedAttribute *attr = child->getAttributeByIndex(a);
        if(attr){
          writeStr(fp, "ATTR_KEY", attr->getKey());
          writeStr(fp, "ATTR_VALUE", attr->getValue());
        }
      }
      writeSep(fp);
      saveDirectory(fp, (Directory *)child, part);

    } else if(str_cmp(type, "MountPoint") == 0){
      MountPoint *mp = (MountPoint *)child;
      writeStr(fp, "TYPE", "MOUNTPOINT");
      writeStr(fp, "PARTITION", part->getLabel());
      writeStr(fp, "PATH", pathBuf);
      writeStr(fp, "NAME", child->getName());
      writeInt(fp, "OWNER_USER_ID", child->getOwner() ? child->getOwner()->getUserId() : -1);
      writeStr(fp, "PERMS", permStr);
      writeInt(fp, "ATTR_COUNT", child->getAttributeCount());
      Partition *mounted = mp->getMountedPartition();
      writeStr(fp, "MOUNTED_PARTITION", mounted ? mounted->getLabel() : "(null)");
      writeSep(fp);
      saveDirectory(fp, (Directory *)child, part);

    } else if(str_cmp(type, "File") == 0){
      File *file = (File *)child;
      writeStr(fp, "TYPE", "FILE");
      writeStr(fp, "PARTITION", part->getLabel());
      writeStr(fp, "PATH", pathBuf);
      writeStr(fp, "NAME", child->getName());
      writeInt(fp, "OWNER_USER_ID", child->getOwner() ? child->getOwner()->getUserId() : -1);
      writeStr(fp, "PERMS", permStr);
      writeInt(fp, "ATTR_COUNT", child->getAttributeCount());
      for(int a = 0; a < child->getAttributeCount(); a++){
        ExtendedAttribute *attr = child->getAttributeByIndex(a);
        if(attr){
          writeStr(fp, "ATTR_KEY", attr->getKey());
          writeStr(fp, "ATTR_VALUE", attr->getValue());
        }
      }
      writeInt(fp, "VERSION_COUNT", file->getVersionCount());
      for(int v = 0; v < file->getVersionCount(); v++){
        VersionRecord *vr = file->getVersionInfo(v);
        if(vr){
          int vlen = str_len(vr->getContent());
          writeInt(fp, "VERSION_LEN", vlen);
          writeStr(fp, "VERSION_TS", vr->getTimestamp());
          writeInt(fp, "VERSION_USER_ID", vr->getModifiedBy() ? vr->getModifiedBy()->getUserId() : -1);
          fputs("VERSION_CONTENT:", fp);
          fwrite(vr->getContent(), 1, vlen, fp);
          fputc('\n', fp);
        }
      }
      int clen = str_len(file->getContent());
      writeInt(fp, "CONTENT_LEN", clen);
      fputs("CONTENT:", fp);
      fwrite(file->getContent(), 1, clen, fp);
      fputc('\n', fp);
      writeSep(fp);

    } else if(str_cmp(type, "SymLink") == 0){
      SymLink *sl = (SymLink *)child;
      writeStr(fp, "TYPE", "SYMLINK");
      writeStr(fp, "PARTITION", part->getLabel());
      writeStr(fp, "PATH", pathBuf);
      writeStr(fp, "NAME", child->getName());
      writeInt(fp, "OWNER_USER_ID", child->getOwner() ? child->getOwner()->getUserId() : -1);
      writeStr(fp, "PERMS", permStr);
      writeInt(fp, "ATTR_COUNT", child->getAttributeCount());
      if(sl->getTarget()){
        char tpath[1024];
        buildEntityPath(sl->getTarget(), part, tpath, 1024);
        writeStr(fp, "TARGET_PATH", tpath);
      } else {
        writeStr(fp, "TARGET_PATH", "(null)");
      }
      writeSep(fp);
    }
  }
}

// VFS save to disk
bool Volume::save(const char *path) const {
  FILE *fp = fopen(path, "wb");
  if(!fp){
    cerr<<"[ERROR] Cannot open file for writing: "<<path<<endl;
    return false;
  }

  writeStr(fp, "TYPE", "VOLUME");
  writeStr(fp, "VOLUME_NAME", volumeName);
  writeInt(fp, "USER_COUNT", userCount);
  for(int i = 0; i < userCount; i++){
    writeStr(fp, "USER_NAME", userRegistry[i]->getUsername());
    writeInt(fp, "USER_ID", userRegistry[i]->getUserId());
    writeStr(fp, "USER_HOME", userRegistry[i]->getHomeDirectoryPath());
    writeInt(fp, "USER_ROLE", (int)userRegistry[i]->getRole());
    writeInt(fp, "USER_GROUP", userRegistry[i]->getGroupId());
  }
  User *su = findUserById(0);
  writeInt(fp, "SUPER_USER_ID", su ? su->getUserId() : 0);
  writeSep(fp);

  for(int m = 0; m < mediaCount; m++){
    StorageMedium *med = media[m];
    writeStr(fp, "TYPE", "MEDIUM");
    writeStr(fp, "MEDIA_ID", med->getMediaId());
    writeInt(fp, "TOTAL_CAPACITY_MB", med->getTotalCapacity());
    writeInt(fp, "TECH_TYPE", (int)med->getTechType());
    writeInt(fp, "IS_MOUNTED", med->getIsMounted() ? 1 : 0);
    writeSep(fp);

    for(int p = 0; p < med->getPartitionCount(); p++){
      Partition *part = med->getPartitionAt(p);
      writeStr(fp, "TYPE", "PARTITION");
      writeStr(fp, "PARENT_MEDIUM", med->getMediaId());
      writeStr(fp, "LABEL", part->getLabel());
      writeInt(fp, "ALLOCATED_CAPACITY_MB", part->getCapacity());
      writeInt(fp, "FORMAT_TYPE", (int)part->getFormatType());
      writeInt(fp, "USED_SPACE", part->getUsedSpace());
      writeSep(fp);

      if(part->getRootDirectory()){
        writeStr(fp, "TYPE", "DIRECTORY");
        writeStr(fp, "PARTITION", part->getLabel());
        writeStr(fp, "PATH", "/");
        writeStr(fp, "NAME", "/");
        Directory *root = part->getRootDirectory();
        writeInt(fp, "OWNER_USER_ID", root->getOwner() ? root->getOwner()->getUserId() : -1);
        char permStr[10];
        root->getPermissions()->toString(permStr, 10);
        writeStr(fp, "PERMS", permStr);
        writeInt(fp, "ATTR_COUNT", root->getAttributeCount());
        writeSep(fp);

        saveDirectory(fp, part->getRootDirectory(), part);
      }
    }
  }

  fclose(fp);
  return true;
}

// --- load helpers ---

bool Volume::readLine(FILE *fp, char *buf, int bufSize) const {
  int pos = 0;
  while(pos < bufSize - 1){
    int ch = fgetc(fp);
    if(ch == EOF){
      if(pos == 0) return false;
      break;
    }
    if(ch == '\n') break;
    buf[pos++] = (char)ch;
  }
  buf[pos] = '\0';
  return true;
}

Directory *Volume::getOrCreateDir(Directory *root, const char *path, User *owner, Permission perm){
  if(path == 0 || root == 0) return root;
  if(path[0] == '/' && path[1] == '\0') return root;

  const char *p = path;
  if(*p == '/') p++;
  Directory *current = root;

  while(*p != '\0'){
    char seg[256];
    int si = 0;
    while(*p != '\0' && *p != '/' && si < 255)
      seg[si++] = *p++;
    seg[si] = '\0';
    if(*p == '/') p++;
    if(seg[0] == '\0') continue;

    FileSystemEntity *child = current->getChild(seg);
    if(child != 0){
      const char *t = child->getType();
      if(str_cmp(t, "Directory") == 0 || str_cmp(t, "MountPoint") == 0)
        current = (Directory *)child;
      else
        return 0;
    } else {
      Directory *nd = new Directory(seg, owner, perm, current);
      current->addChild(nd);
      current = nd;
    }
  }
  return current;
}

static Permission parsePerms(const char *s){
  if(s == 0 || str_len(s) < 9)
    return Permission();
  return Permission(
    s[0] == 'r', s[1] == 'w', s[2] == 'x',
    s[3] == 'r', s[4] == 'w', s[5] == 'x',
    s[6] == 'r', s[7] == 'w', s[8] == 'x'
  );
}

static const char *afterColon(const char *line){
  while(*line != '\0' && *line != ':') line++;
  if(*line == ':') line++;
  return line;
}

bool Volume::load(const char *path){
  FILE *fp = fopen(path, "rb");
  if(!fp) return false;

  for(int i = 0; i < userCount; i++)
    delete userRegistry[i];
  userCount = 0;

  for(int i = 0; i < mediaCount; i++){
    delete media[i];
  }
  mediaCount = 0;
  primaryPartition = 0;
  mountCount = 0;

  char line[4096];
  StorageMedium *curMedium = 0;
  Partition *curPartition = 0;

  struct SymLinkFixup {
    SymLink *link;
    char targetPath[1024];
  };
  int fixupCount = 0, fixupCap = 32;
  SymLinkFixup *fixups = new SymLinkFixup[fixupCap];

  while(readLine(fp, line, 4096)){
    if(str_cmp(line, "---") == 0) continue;
    if(str_len(line) == 0) continue;

    if(str_ncmp(line, "TYPE:", 5) != 0) continue;
    const char *recType = afterColon(line);

    if(str_cmp(recType, "VOLUME") == 0){
      while(readLine(fp, line, 4096)){
        if(str_cmp(line, "---") == 0) break;
        if(str_ncmp(line, "VOLUME_NAME:", 12) == 0){
          delete[] volumeName;
          const char *vn = afterColon(line);
          volumeName = new char[str_len(vn) + 1];
          str_cpy(volumeName, vn);
        } else if(str_ncmp(line, "USER_COUNT:", 11) == 0){
          // just skip, we read users as they come
        } else if(str_ncmp(line, "USER_NAME:", 10) == 0){
          const char *uname = afterColon(line);
          char nameB[256]; str_cpy(nameB, uname);
          int uid = 0; char homeB[512]; homeB[0] = '\0';
          int urole = 0; int gid = 0;

          if(readLine(fp, line, 4096) && str_ncmp(line, "USER_ID:", 8) == 0)
            uid = str_to_int(afterColon(line));
          if(readLine(fp, line, 4096) && str_ncmp(line, "USER_HOME:", 10) == 0)
            str_cpy(homeB, afterColon(line));
          if(readLine(fp, line, 4096) && str_ncmp(line, "USER_ROLE:", 10) == 0)
            urole = str_to_int(afterColon(line));
          if(readLine(fp, line, 4096) && str_ncmp(line, "USER_GROUP:", 11) == 0)
            gid = str_to_int(afterColon(line));

          User *u = new User(nameB, uid, homeB, (UserRole)urole, gid);
          registerUser(u);
        } else if(str_ncmp(line, "SUPER_USER_ID:", 14) == 0){
          // superuser tracked by id 0 convention
        }
      }

    } else if(str_cmp(recType, "MEDIUM") == 0){
      char mid[256]; mid[0] = '\0';
      int cap = 0; int tech = 0; int mounted = 0;
      while(readLine(fp, line, 4096)){
        if(str_cmp(line, "---") == 0) break;
        if(str_ncmp(line, "MEDIA_ID:", 9) == 0) str_cpy(mid, afterColon(line));
        else if(str_ncmp(line, "TOTAL_CAPACITY_MB:", 18) == 0) cap = str_to_int(afterColon(line));
        else if(str_ncmp(line, "TECH_TYPE:", 10) == 0) tech = str_to_int(afterColon(line));
        else if(str_ncmp(line, "IS_MOUNTED:", 11) == 0) mounted = str_to_int(afterColon(line));
      }
      curMedium = new StorageMedium(mid, cap, (MediaType)tech);
      curMedium->setMounted(mounted != 0);
      addMedia(curMedium);

    } else if(str_cmp(recType, "PARTITION") == 0){
      char pmid[256]; pmid[0] = '\0';
      char lbl[256]; lbl[0] = '\0';
      int cap = 0; int fmt = 0;
      while(readLine(fp, line, 4096)){
        if(str_cmp(line, "---") == 0) break;
        if(str_ncmp(line, "PARENT_MEDIUM:", 14) == 0) str_cpy(pmid, afterColon(line));
        else if(str_ncmp(line, "LABEL:", 6) == 0) str_cpy(lbl, afterColon(line));
        else if(str_ncmp(line, "ALLOCATED_CAPACITY_MB:", 22) == 0) cap = str_to_int(afterColon(line));
        else if(str_ncmp(line, "FORMAT_TYPE:", 12) == 0) fmt = str_to_int(afterColon(line));
        else if(str_ncmp(line, "USED_SPACE:", 11) == 0) { /* parsed but not needed at load */ }
      }
      StorageMedium *parent = getMedia(pmid);
      if(!parent) parent = curMedium;
      curPartition = new Partition(lbl, cap, (FileSystemType)fmt, parent);
      if(parent) parent->addPartition(curPartition);
      if(primaryPartition == 0) setPrimaryPartition(curPartition);

    } else if(str_cmp(recType, "DIRECTORY") == 0){
      char partLabel[256]; partLabel[0] = '\0';
      char dirPath[1024]; dirPath[0] = '\0';
      char dirName[256]; dirName[0] = '\0';
      int ownerId = -1;
      char permsStr[16]; permsStr[0] = '\0';

      while(readLine(fp, line, 4096)){
        if(str_cmp(line, "---") == 0) break;
        if(str_ncmp(line, "PARTITION:", 10) == 0) str_cpy(partLabel, afterColon(line));
        else if(str_ncmp(line, "PATH:", 5) == 0) str_cpy(dirPath, afterColon(line));
        else if(str_ncmp(line, "NAME:", 5) == 0) str_cpy(dirName, afterColon(line));
        else if(str_ncmp(line, "OWNER_USER_ID:", 14) == 0) ownerId = str_to_int(afterColon(line));
        else if(str_ncmp(line, "PERMS:", 6) == 0) str_cpy(permsStr, afterColon(line));
        else if(str_ncmp(line, "ATTR_KEY:", 9) == 0){
        }
      }

      if(dirPath[0] == '/' && dirPath[1] == '\0'){
        if(curPartition && curPartition->getRootDirectory()){
          Directory *root = curPartition->getRootDirectory();
          User *own = findUserById(ownerId);
          if(own) root->setOwner(own);
        }
        continue;
      }

      if(curPartition && curPartition->getRootDirectory()){
        User *own = findUserById(ownerId);
        Permission perm = parsePerms(permsStr);

        char parentPath[1024];
        int plen = str_len(dirPath);
        str_cpy(parentPath, dirPath);
        int last = plen - 1;
        while(last > 0 && parentPath[last] != '/') last--;
        if(last == 0) parentPath[1] = '\0';
        else parentPath[last] = '\0';

        Directory *parentDir = (Directory *)getOrCreateDir(
            curPartition->getRootDirectory(), parentPath, own, perm);
        if(parentDir){
          Directory *nd = new Directory(dirName, own, perm, parentDir);
          parentDir->addChild(nd);
        }
      }

    } else if(str_cmp(recType, "FILE") == 0){
      char partLabel[256]; partLabel[0] = '\0';
      char filePath[1024]; filePath[0] = '\0';
      char fileName[256]; fileName[0] = '\0';
      int ownerId = -1;
      char permsStr[16]; permsStr[0] = '\0';
      int contentLen = 0;

      char attrKeys[16][256];
      char attrVals[16][256];
      int attrIdx = 0;

      while(readLine(fp, line, 4096)){
        if(str_cmp(line, "---") == 0) break;
        if(str_ncmp(line, "PARTITION:", 10) == 0) str_cpy(partLabel, afterColon(line));
        else if(str_ncmp(line, "PATH:", 5) == 0) str_cpy(filePath, afterColon(line));
        else if(str_ncmp(line, "NAME:", 5) == 0) str_cpy(fileName, afterColon(line));
        else if(str_ncmp(line, "OWNER_USER_ID:", 14) == 0) ownerId = str_to_int(afterColon(line));
        else if(str_ncmp(line, "PERMS:", 6) == 0) str_cpy(permsStr, afterColon(line));
        else if(str_ncmp(line, "ATTR_KEY:", 9) == 0){
          if(attrIdx < 16) str_cpy(attrKeys[attrIdx], afterColon(line));
        }
        else if(str_ncmp(line, "ATTR_VALUE:", 11) == 0){
          if(attrIdx < 16){ str_cpy(attrVals[attrIdx], afterColon(line)); attrIdx++; }
        }
        else if(str_ncmp(line, "VERSION_LEN:", 12) == 0){
          readLine(fp, line, 4096);
          readLine(fp, line, 4096);
          readLine(fp, line, 4096);
        }
        else if(str_ncmp(line, "CONTENT_LEN:", 12) == 0){
          contentLen = str_to_int(afterColon(line));
          // next line starts with CONTENT:
          int mi = 0;
          while(mi < 8){
            int ch = fgetc(fp);
            if(ch == EOF) break;
            if(ch == ':') break;
            mi++;
          }
          // read exactly contentLen bytes
          char *content = new char[contentLen + 1];
          if(contentLen > 0)
            fread(content, 1, contentLen, fp);
          content[contentLen] = '\0';
          fgetc(fp); // trailing \n after content

          if(curPartition && curPartition->getRootDirectory()){
            User *own = findUserById(ownerId);
            Permission perm = parsePerms(permsStr);

            char parentPath[1024];
            str_cpy(parentPath, filePath);
            int plen = str_len(parentPath);
            int last = plen - 1;
            while(last > 0 && parentPath[last] != '/') last--;
            if(last == 0) parentPath[1] = '\0';
            else parentPath[last] = '\0';

            Directory *parentDir = (Directory *)getOrCreateDir(
                curPartition->getRootDirectory(), parentPath, own, perm);
            if(parentDir){
              File *f = new File(fileName, own, perm);
              f->setContent(content, own);
              parentDir->addChild(f);
              for(int a = 0; a < attrIdx; a++){
                f->addAttribute(new ExtendedAttribute(attrKeys[a], attrVals[a]));
              }
            }
          }
          delete[] content;
          break; // done with this FILE record
        }
      }

    } else if(str_cmp(recType, "SYMLINK") == 0){
      char partLabel[256]; partLabel[0] = '\0';
      char slPath[1024]; slPath[0] = '\0';
      char slName[256]; slName[0] = '\0';
      int ownerId = -1;
      char permsStr[16]; permsStr[0] = '\0';
      char targetPath[1024]; targetPath[0] = '\0';

      while(readLine(fp, line, 4096)){
        if(str_cmp(line, "---") == 0) break;
        if(str_ncmp(line, "PARTITION:", 10) == 0) str_cpy(partLabel, afterColon(line));
        else if(str_ncmp(line, "PATH:", 5) == 0) str_cpy(slPath, afterColon(line));
        else if(str_ncmp(line, "NAME:", 5) == 0) str_cpy(slName, afterColon(line));
        else if(str_ncmp(line, "OWNER_USER_ID:", 14) == 0) ownerId = str_to_int(afterColon(line));
        else if(str_ncmp(line, "PERMS:", 6) == 0) str_cpy(permsStr, afterColon(line));
        else if(str_ncmp(line, "TARGET_PATH:", 12) == 0) str_cpy(targetPath, afterColon(line));
      }

      if(curPartition && curPartition->getRootDirectory()){
        User *own = findUserById(ownerId);
        Permission perm = parsePerms(permsStr);

        char parentPath[1024];
        str_cpy(parentPath, slPath);
        int plen = str_len(parentPath);
        int last = plen - 1;
        while(last > 0 && parentPath[last] != '/') last--;
        if(last == 0) parentPath[1] = '\0';
        else parentPath[last] = '\0';

        Directory *parentDir = (Directory *)getOrCreateDir(
            curPartition->getRootDirectory(), parentPath, own, perm);
        if(parentDir){
          SymLink *sl = new SymLink(slName, own, perm, 0);
          parentDir->addChild(sl);

          if(str_cmp(targetPath, "(null)") != 0 && targetPath[0] != '\0'){
            if(fixupCount >= fixupCap){
              int newCap = fixupCap * 2;
              SymLinkFixup *nf = new SymLinkFixup[newCap];
              for(int i = 0; i < fixupCount; i++) nf[i] = fixups[i];
              delete[] fixups;
              fixups = nf;
              fixupCap = newCap;
            }
            fixups[fixupCount].link = sl;
            str_cpy(fixups[fixupCount].targetPath, targetPath);
            fixupCount++;
          }
        }
      }

    } else if(str_cmp(recType, "MOUNTPOINT") == 0){
      char partLabel[256]; partLabel[0] = '\0';
      char mpPath[1024]; mpPath[0] = '\0';
      char mpName[256]; mpName[0] = '\0';
      int ownerId = -1;
      char permsStr[16]; permsStr[0] = '\0';
      char mountedPart[256]; mountedPart[0] = '\0';

      while(readLine(fp, line, 4096)){
        if(str_cmp(line, "---") == 0) break;
        if(str_ncmp(line, "PARTITION:", 10) == 0) str_cpy(partLabel, afterColon(line));
        else if(str_ncmp(line, "PATH:", 5) == 0) str_cpy(mpPath, afterColon(line));
        else if(str_ncmp(line, "NAME:", 5) == 0) str_cpy(mpName, afterColon(line));
        else if(str_ncmp(line, "OWNER_USER_ID:", 14) == 0) ownerId = str_to_int(afterColon(line));
        else if(str_ncmp(line, "PERMS:", 6) == 0) str_cpy(permsStr, afterColon(line));
        else if(str_ncmp(line, "MOUNTED_PARTITION:", 18) == 0) str_cpy(mountedPart, afterColon(line));
      }

      if(curPartition && curPartition->getRootDirectory()){
        User *own = findUserById(ownerId);
        Permission perm = parsePerms(permsStr);

        char parentPath[1024];
        str_cpy(parentPath, mpPath);
        int plen = str_len(parentPath);
        int last = plen - 1;
        while(last > 0 && parentPath[last] != '/') last--;
        if(last == 0) parentPath[1] = '\0';
        else parentPath[last] = '\0';

        Directory *parentDir = (Directory *)getOrCreateDir(
            curPartition->getRootDirectory(), parentPath, own, perm);
        if(parentDir){
          MountPoint *mp = new MountPoint(mpName, own, perm, parentDir);
          parentDir->addChild(mp);
        }
      }
    }
  }

  // resolve symlink targets after everything loaded
  for(int i = 0; i < fixupCount; i++){
    FileSystemEntity *target = getEntity(fixups[i].targetPath);
    fixups[i].link->setTarget(target);
  }
  delete[] fixups;

  fclose(fp);
  return true;
}
