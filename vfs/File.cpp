#include"File.h"
// file entity - holds content and version history

File::File(const char *n, User *own, Permission perm)
    : FileSystemEntity(n, own, perm){
  // start with empty null-terminated buffer so reads are always safe
  content = new char[1];
  content[0] = '\0';
  contentSize = 0;

  versionCapacity = 4;
  versionCount = 0;
  versionHistory = new VersionRecord *[versionCapacity];
  for(int i = 0; i < versionCapacity; i++)
    versionHistory[i] = 0;
}

File::File(const File &other)
    : FileSystemEntity(other.name, other.owner, other.permissions){
  // deep copy content - sharing buffer would double-free
  contentSize = other.contentSize;
  content = new char[contentSize + 1];
  str_cpy(content, other.content);

  // version history is composition - each record gets own copy
  versionCapacity = other.versionCapacity;
  versionCount = other.versionCount;
  versionHistory = new VersionRecord *[versionCapacity];
  for(int i = 0; i < versionCount; i++){
    versionHistory[i] = new VersionRecord(*other.versionHistory[i]);
  }
  for(int i = versionCount; i < versionCapacity; i++)
    versionHistory[i] = 0;

  // copy extended attributes so metadata survives duplication
  for(int i = 0; i < other.attributeCount; i++){
    addAttribute(new ExtendedAttribute(*other.attributes[i]));
  }
}

File::~File(){
  // free content buffer and every owned version snapshot
  delete[] content;
  for(int i = 0; i < versionCount; i++){
    delete versionHistory[i];
  }
  delete[] versionHistory;
}

// doubles version array capacity
void File::resizeVersionHistory(){
  int newCap = versionCapacity * 2;
  VersionRecord **newArr = new VersionRecord *[newCap];
  for(int i = 0; i < versionCount; i++)
    newArr[i] = versionHistory[i];
  for(int i = versionCount; i < newCap; i++)
    newArr[i] = 0;
  delete[] versionHistory;
  versionHistory = newArr;
  versionCapacity = newCap;
}

int File::getSize() const { return contentSize; }

const char *File::getType() const { return "File"; }

char *File::getContent() const { return content; }

void File::setContent(const char *newContent, User *modifier){
  if(contentSize > 0 || content[0] != '\0'){
    // save current content before overwrting
    char ts[30];
    get_timestamp(ts, 30);

    VersionRecord *record = new VersionRecord(content, ts, modifier);

    if(versionCount >= versionCapacity){
      resizeVersionHistory();
    }
    versionHistory[versionCount++] = record;
  }

  delete[] content;
  contentSize = str_len(newContent);
  content = new char[contentSize + 1];
  str_cpy(content, newContent);

  char ts[30];
  get_timestamp(ts, 30);
  updateTimestamp(ts);
}

bool File::restoreVersion(int versionIndex){
  // save current state first then restore the old one
  if(versionIndex < 0 || versionIndex >= versionCount){
    cout<<"[ERROR] Invalid version index: "<<versionIndex<<endl;
    return false;
  }

  char ts[30];
  get_timestamp(ts, 30);
  VersionRecord *record = new VersionRecord(content, ts, owner);
  if(versionCount >= versionCapacity){
    resizeVersionHistory();
  }
  versionHistory[versionCount++] = record;

  delete[] content;
  const char *oldContent = versionHistory[versionIndex]->getContent();
  contentSize = str_len(oldContent);
  content = new char[contentSize + 1];
  str_cpy(content, oldContent);

  updateTimestamp(ts);

  cout<<"[OK] Restored file '"<<name<<"' to version "<<versionIndex
<<endl;
  return true;
}

int File::getVersionCount() const { return versionCount; }

VersionRecord *File::getVersionInfo(int index) const {
  if(index < 0 || index >= versionCount)
    return 0;
  return versionHistory[index];
}

void File::printVersionHistory() const {
  cout<<"Version history for file '"<<name<<"' ("<<versionCount
<<" versions):"<<endl;
  for(int i = 0; i < versionCount; i++){
    cout<<"  Version "<<i<<": ";
    versionHistory[i]->printInfo();
  }
}

void File::printInfo() const {
  char permStr[10];
  permissions.toString(permStr, 10);
  cout<<"File: "<<name<<" | Size: "<<contentSize<<" bytes"
<<" | Owner: "<<(owner ? owner->getUsername() : "none")
<<" | Permissions: "<<permStr<<" | Versions: "<<versionCount
<<endl;
}
