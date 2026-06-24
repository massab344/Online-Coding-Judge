#include"SymLink.h"
// symbolic link - references another entity without owning it

SymLink::SymLink(const char *n, User *own, Permission perm,
                 FileSystemEntity *tgt)
    : FileSystemEntity(n, own, perm){
  target = tgt;
}

SymLink::SymLink(const SymLink &other)
    : FileSystemEntity(other.name, other.owner, other.permissions){
  target = other.target;

  for(int i = 0; i < other.attributeCount; i++){
    addAttribute(new ExtendedAttribute(*other.attributes[i]));
  }
}

SymLink::~SymLink(){
  target = 0;
}

int SymLink::getSize() const { return 0; }

const char *SymLink::getType() const { return "SymLink"; }

FileSystemEntity *SymLink::getTarget() const { return target; }

void SymLink::setTarget(FileSystemEntity *tgt){ target = tgt; }

bool SymLink::isDangling() const { return target == 0; }

FileSystemEntity *SymLink::resolve() const {
  if(isDangling()){
    return 0;
  }
  return target;
}

void SymLink::printInfo() const {
  char permStr[10];
  permissions.toString(permStr, 10);
  cout<<"SymLink: "<<name<<" -> "
<<(target ? target->getName() : "DANGLING")
<<" | Owner: "<<(owner ? owner->getUsername() : "none")
<<" | Permissions: "<<permStr<<endl;
}
