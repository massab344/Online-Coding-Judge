#include"FileSystemEntity.h"
// abstract base class for all fs entities

FileSystemEntity::FileSystemEntity(const char *n, User *own, Permission perm)
    : permissions(perm){
  // deep copy name - caller may free original
  int len = str_len(n);
  name = new char[len + 1];
  str_cpy(name, n);

  creationTimestamp = new char[30];
  get_timestamp(creationTimestamp, 30);

  lastModifiedTimestamp = new char[30];
  str_cpy(lastModifiedTimestamp, creationTimestamp);

  // owner is aggregation - User lives in Volume's registry, not here
  owner = own;

  attributeCapacity = 4;
  attributeCount = 0;
  attributes = new ExtendedAttribute *[attributeCapacity];
  for(int i = 0; i < attributeCapacity; i++)
    attributes[i] = 0;
}

FileSystemEntity::~FileSystemEntity(){
  // virtual dtor - subclass cleanup already ran before reaching here
  delete[] name;
  delete[] creationTimestamp;
  delete[] lastModifiedTimestamp;

  // own each attribute - must delete before freeing pointer array
  for(int i = 0; i < attributeCount; i++){
    delete attributes[i];
  }
  delete[] attributes;
}

void FileSystemEntity::resizeAttributes(){
  // double capacity - copy live pointers then free old array
  int newCap = attributeCapacity * 2;
  ExtendedAttribute **newArr = new ExtendedAttribute *[newCap];
  for(int i = 0; i < attributeCount; i++)
    newArr[i] = attributes[i];
  for(int i = attributeCount; i < newCap; i++)
    newArr[i] = 0;
  delete[] attributes;
  attributes = newArr;
  attributeCapacity = newCap;
}

char *FileSystemEntity::getName() const { return name; }
char *FileSystemEntity::getCreationTimestamp() const {
  return creationTimestamp;
}
char *FileSystemEntity::getLastModifiedTimestamp() const {
  return lastModifiedTimestamp;
}
User *FileSystemEntity::getOwner() const { return owner; }
Permission *FileSystemEntity::getPermissions(){ return &permissions; }
int FileSystemEntity::getOwnerGroupId() const {
  return owner ? owner->getGroupId() : -1;
}

void FileSystemEntity::setOwner(User *newOwner){ owner = newOwner; }

void FileSystemEntity::updateTimestamp(const char *newTime){
  delete[] lastModifiedTimestamp;
  int len = str_len(newTime);
  lastModifiedTimestamp = new char[len + 1];
  str_cpy(lastModifiedTimestamp, newTime);
}

// extended attributes like mime-type etc
void FileSystemEntity::addAttribute(ExtendedAttribute *attr){
  if(attributeCount >= attributeCapacity){
    resizeAttributes();
  }
  attributes[attributeCount++] = attr;
}

ExtendedAttribute *FileSystemEntity::getAttribute(const char *key) const {
  for(int i = 0; i < attributeCount; i++){
    if(str_cmp(attributes[i]->getKey(), key) == 0){
      return attributes[i];
    }
  }
  return 0;
}

bool FileSystemEntity::removeAttribute(const char *key){
  for(int i = 0; i < attributeCount; i++){
    if(str_cmp(attributes[i]->getKey(), key) == 0){
      delete attributes[i];
      for(int j = i; j < attributeCount - 1; j++){
        attributes[j] = attributes[j + 1];
      }
      attributeCount--;
      attributes[attributeCount] = 0;
      return true;
    }
  }
  return false;
}

int FileSystemEntity::getAttributeCount() const { return attributeCount; }

ExtendedAttribute *FileSystemEntity::getAttributeByIndex(int index) const {
  if (index < 0 || index >= attributeCount) return 0;
  return attributes[index];
}

void FileSystemEntity::printAttributes() const {
  if(attributeCount == 0){
    cout<<"  (no extended attributes)"<<endl;
    return;
  }
  for(int i = 0; i < attributeCount; i++){
    cout<<"  ";
    attributes[i]->print();
    cout<<endl;
  }
}
