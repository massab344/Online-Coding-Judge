#include"Directory.h"
// directory class - container for children entities
#include"File.h"
#include"MountPoint.h"
#include"SymLink.h"

Directory::Directory(const char *n, User *own, Permission perm, Directory *par)
    : FileSystemEntity(n, own, perm){
  parent = par;

  childCapacity = 8;
  childCount = 0;
  children = new FileSystemEntity *[childCapacity];
  for(int i = 0; i < childCapacity; i++)
    children[i] = 0;
}

// copy constructor - deep copies all child entites
Directory::Directory(const Directory &other)
    : FileSystemEntity(other.name, other.owner, other.permissions){
  parent = 0;

  childCapacity = other.childCapacity;
  childCount = 0;
  children = new FileSystemEntity *[childCapacity];
  for(int i = 0; i < childCapacity; i++)
    children[i] = 0;

  for(int i = 0; i < other.attributeCount; i++){
    addAttribute(new ExtendedAttribute(*other.attributes[i]));
  }

  for(int i = 0; i < other.childCount; i++){
    FileSystemEntity *child = other.children[i];
    const char *type = child->getType();

    if(str_cmp(type, "File") == 0){
      File *origFile = (File *)child;
      File *newFile = new File(*origFile);
      addChild(newFile);
    }else if(str_cmp(type, "Directory") == 0){
      Directory *origDir = (Directory *)child;
      Directory *newDir = new Directory(*origDir);
      newDir->setParent(this);
      addChild(newDir);
    }else if(str_cmp(type, "SymLink") == 0){
      SymLink *origLink = (SymLink *)child;
      SymLink *newLink =
          new SymLink(origLink->getName(), origLink->getOwner(),
                      *origLink->getPermissions(), origLink->getTarget());
      addChild(newLink);
    }else if(str_cmp(type, "MountPoint") == 0){
      MountPoint *origMP = (MountPoint *)child;
      MountPoint *newMP = new MountPoint(origMP->getName(), origMP->getOwner(),
                                         *origMP->getPermissions(), this);
      addChild(newMP);
    }
  }
}

Directory::~Directory(){
  // recusively delete all children since we own them
  for(int i = 0; i < childCount; i++){
    delete children[i];
  }
  delete[] children;
}

void Directory::resizeChildren(){
  // double array capacity
  int newCap = childCapacity * 2;
  FileSystemEntity **newArr = new FileSystemEntity *[newCap];
  for(int i = 0; i < childCount; i++)
    newArr[i] = children[i];
  for(int i = childCount; i < newCap; i++)
    newArr[i] = 0;
  delete[] children;
  children = newArr;
  childCapacity = newCap;
}

int Directory::getSize() const {
  // symlinks dont add to total size
  int total = 0;
  for(int i = 0; i < childCount; i++){
    const char *type = children[i]->getType();
    if(str_cmp(type, "SymLink") == 0){
      total += 0;
    }else{
      total += children[i]->getSize();
    }
  }
  return total;
}

const char *Directory::getType() const { return "Directory"; }

bool Directory::addChild(FileSystemEntity *entity){
  // check for duplicate name at same level
  for(int i = 0; i < childCount; i++){
    if(str_cmp(children[i]->getName(), entity->getName()) == 0){
      cout<<"[ERROR] An entity named '"<<entity->getName()
<<"' already exists in directory '"<<name<<"'."<<endl;
      return false;
    }
  }

  if(childCount >= childCapacity){
    resizeChildren();
  }
  children[childCount++] = entity;
  return true;
}

// removes and deletes the child
bool Directory::removeChild(const char *childName){
  for(int i = 0; i < childCount; i++){
    if(str_cmp(children[i]->getName(), childName) == 0){
      delete children[i];
      for(int j = i; j < childCount - 1; j++){
        children[j] = children[j + 1];
      }
      childCount--;
      children[childCount] = 0;
      return true;
    }
  }
  cout<<"[ERROR] Child '"<<childName<<"' not found in directory '"<<name
<<"'."<<endl;
  return false;
}

FileSystemEntity *Directory::detachChild(const char *childName){
  // detach without deleting - used for move operations
  for(int i = 0; i < childCount; i++){
    if(str_cmp(children[i]->getName(), childName) == 0){
      FileSystemEntity *detached = children[i];
      for(int j = i; j < childCount - 1; j++){
        children[j] = children[j + 1];
      }
      childCount--;
      children[childCount] = 0;
      return detached;
    }
  }
  return 0;
}

FileSystemEntity *Directory::getChild(const char *childName) const {
  for(int i = 0; i < childCount; i++){
    if(str_cmp(children[i]->getName(), childName) == 0){
      return children[i];
    }
  }
  return 0;
}

FileSystemEntity *Directory::getChildAt(int index) const {
  if(index < 0 || index >= childCount)
    return 0;
  return children[index];
}

int Directory::getChildCount() const { return childCount; }

FileSystemEntity **Directory::getChildren() const { return children; }

Directory *Directory::getParent() const { return parent; }

void Directory::setParent(Directory *par){ parent = par; }

void Directory::findByName(const char *pattern, FileSystemEntity **&results,
                           int *resultCount, int *resultCapacity) const {
  for(int i = 0; i < childCount; i++){
    if(str_contains(children[i]->getName(), pattern)){
      if(*resultCount >= *resultCapacity){
        int newCap = *resultCapacity * 2;
        FileSystemEntity **newArr = new FileSystemEntity *[newCap];
        for(int j = 0; j < *resultCount; j++)
          newArr[j] = results[j];
        for(int j = *resultCount; j < newCap; j++)
          newArr[j] = 0;
        delete[] results;
        results = newArr;
        *resultCapacity = newCap;
      }
      results[*resultCount] = children[i];
      (*resultCount)++;
    }

    const char *type = children[i]->getType();
    if(str_cmp(type, "Directory") == 0){
      Directory *dir = (Directory *)children[i];
      dir->findByName(pattern, results, resultCount, resultCapacity);
    }else if(str_cmp(type, "MountPoint") == 0){
      MountPoint *mp = (MountPoint *)children[i];
      if(mp->isMounted()){
        Directory *mountedRoot = mp->getMountedRoot();
        if(mountedRoot){
          mountedRoot->findByName(pattern, results, resultCount,
                                  resultCapacity);
        }
      }
    }
  }
}

Directory *Directory::deepCopy(User *newOwner) const {
  // Creates an independent copy of the whole subtree
  Directory *copy = new Directory(name, newOwner, permissions, 0);

  for(int i = 0; i < childCount; i++){
    FileSystemEntity *child = children[i];
    const char *type = child->getType();

    if(str_cmp(type, "File") == 0){
      File *origFile = (File *)child;
      File *newFile =
          new File(origFile->getName(), newOwner, *origFile->getPermissions());
      newFile->setContent(origFile->getContent(), newOwner);
      copy->addChild(newFile);
    }else if(str_cmp(type, "Directory") == 0){
      Directory *origDir = (Directory *)child;
      Directory *newDir = origDir->deepCopy(newOwner);
      newDir->setParent(copy);
      copy->addChild(newDir);
    }else if(str_cmp(type, "SymLink") == 0){
      SymLink *origLink = (SymLink *)child;
      SymLink *newLink =
          new SymLink(origLink->getName(), newOwner,
                      *origLink->getPermissions(), origLink->getTarget());
      copy->addChild(newLink);
    }else if(str_cmp(type, "MountPoint") == 0){
      MountPoint *origMP = (MountPoint *)child;
      MountPoint *newMP = new MountPoint(origMP->getName(), newOwner,
                                         *origMP->getPermissions(), copy);
      copy->addChild(newMP);
    }
  }

  return copy;
}

void Directory::printInfo() const {
  char permStr[10];
  permissions.toString(permStr, 10);
  cout<<"Directory: "<<name<<" | Children: "<<childCount
<<" | Size: "<<getSize()<<" bytes"
<<" | Owner: "<<(owner ? owner->getUsername() : "none")
<<" | Permissions: "<<permStr<<endl;
}

void Directory::printTree(int depth) const {
  for(int i = 0; i < depth; i++)
    cout<<"  ";

  char permStr[10];
  permissions.toString(permStr, 10);
  cout<<"[D] "<<name<<" ("<<getSize()<<" bytes, "
<<(owner ? owner->getUsername() : "none")<<", "<<permStr<<")"
<<endl;

  for(int i = 0; i < childCount; i++){
    const char *type = children[i]->getType();
    if(str_cmp(type, "Directory") == 0 || str_cmp(type, "MountPoint") == 0){
      Directory *dir = (Directory *)children[i];
      dir->printTree(depth + 1);
    }else if(str_cmp(type, "File") == 0){
      for(int j = 0; j <= depth; j++)
        cout<<"  ";
      File *f = (File *)children[i];
      f->getPermissions()->toString(permStr, 10);
      cout<<"[F] "<<children[i]->getName()<<" ("<<children[i]->getSize()
<<" bytes, "
<<(children[i]->getOwner() ? children[i]->getOwner()->getUsername()
                                       : "none")
<<", "<<permStr<<")"<<endl;
    }else if(str_cmp(type, "SymLink") == 0){
      for(int j = 0; j <= depth; j++)
        cout<<"  ";
      SymLink *sl = (SymLink *)children[i];
      sl->getPermissions()->toString(permStr, 10);
      cout<<"[L] "<<children[i]->getName()<<" -> "
<<(sl->getTarget() ? sl->getTarget()->getName() : "DANGLING")
<<" ("
<<(children[i]->getOwner() ? children[i]->getOwner()->getUsername()
                                       : "none")
<<", "<<permStr<<")"<<endl;
    }
  }
}
