#include"Permission.h"
// rwx permissions for owner group and others
#include"User.h"

Permission::Permission(){
  ownerRead = true;
  ownerWrite = true;
  ownerExecute = true;
  groupRead = true;
  groupWrite = true;
  groupExecute = true;
  othersRead = true;
  othersWrite = true;
  othersExecute = true;
}

Permission::Permission(bool oRead, bool oWrite, bool oExec, bool gRead,
                       bool gWrite, bool gExec, bool othRead, bool othWrite,
                       bool othExec){
  ownerRead = oRead;
  ownerWrite = oWrite;
  ownerExecute = oExec;
  groupRead = gRead;
  groupWrite = gWrite;
  groupExecute = gExec;
  othersRead = othRead;
  othersWrite = othWrite;
  othersExecute = othExec;
}

Permission::Permission(const Permission &other){
  ownerRead = other.ownerRead;
  ownerWrite = other.ownerWrite;
  ownerExecute = other.ownerExecute;
  groupRead = other.groupRead;
  groupWrite = other.groupWrite;
  groupExecute = other.groupExecute;
  othersRead = other.othersRead;
  othersWrite = other.othersWrite;
  othersExecute = other.othersExecute;
}

Permission::~Permission(){
}

// superuser bypasses all checks
bool Permission::canRead(User *requester, User *owner, int ownerGroupId) const {
  if(requester != 0 && requester->isSuperUser())
    return true;

  if(requester == 0 || owner == 0)
    return false;

  if(requester->getUserId() == owner->getUserId()){
    return ownerRead;
  }

  if(requester->getGroupId() == ownerGroupId){
    return groupRead;
  }

  return othersRead;
}

bool Permission::canWrite(User *requester, User *owner,
                          int ownerGroupId) const {
  if(requester != 0 && requester->isSuperUser())
    return true;
  if(requester == 0 || owner == 0)
    return false;

  if(requester->getUserId() == owner->getUserId()){
    return ownerWrite;
  }

  if(requester->getGroupId() == ownerGroupId){
    return groupWrite;
  }

  return othersWrite;
}

bool Permission::canExecute(User *requester, User *owner,
                            int ownerGroupId) const {
  if(requester != 0 && requester->isSuperUser())
    return true;
  if(requester == 0 || owner == 0)
    return false;

  if(requester->getUserId() == owner->getUserId()){
    return ownerExecute;
  }

  if(requester->getGroupId() == ownerGroupId){
    return groupExecute;
  }

  return othersExecute;
}

// only owner or superuser can modify permissions
bool Permission::modifyPermission(User *requester, User *owner, int accessLevel,
                                  int permType, bool value){
  if(requester == 0 || owner == 0)
    return false;
  if(requester->getUserId() != owner->getUserId() &&
      !requester->isSuperUser()){
    cout<<"[ERROR] Permission denied: only the owner or superuser can modify "
            "permissions."
<<endl;
    return false;
  }

  if(accessLevel == 0){
    if(permType == 0)
      ownerRead = value;
    else if(permType == 1)
      ownerWrite = value;
    else if(permType == 2)
      ownerExecute = value;
    else
      return false;
  }else if(accessLevel == 1){
    if(permType == 0)
      groupRead = value;
    else if(permType == 1)
      groupWrite = value;
    else if(permType == 2)
      groupExecute = value;
    else
      return false;
  }else if(accessLevel == 2){
    if(permType == 0)
      othersRead = value;
    else if(permType == 1)
      othersWrite = value;
    else if(permType == 2)
      othersExecute = value;
    else
      return false;
  }else{
    return false;
  }

  return true;
}

void Permission::toString(char *buf, int bufSize) const {
  if(bufSize < 10){
    buf[0] = '\0';
    return;
  }
  buf[0] = ownerRead ? 'r' : '-';
  buf[1] = ownerWrite ? 'w' : '-';
  buf[2] = ownerExecute ? 'x' : '-';
  buf[3] = groupRead ? 'r' : '-';
  buf[4] = groupWrite ? 'w' : '-';
  buf[5] = groupExecute ? 'x' : '-';
  buf[6] = othersRead ? 'r' : '-';
  buf[7] = othersWrite ? 'w' : '-';
  buf[8] = othersExecute ? 'x' : '-';
  buf[9] = '\0';
}

bool Permission::getOwnerRead() const { return ownerRead; }
bool Permission::getOwnerWrite() const { return ownerWrite; }
bool Permission::getOwnerExecute() const { return ownerExecute; }
bool Permission::getGroupRead() const { return groupRead; }
bool Permission::getGroupWrite() const { return groupWrite; }
bool Permission::getGroupExecute() const { return groupExecute; }
bool Permission::getOthersRead() const { return othersRead; }
bool Permission::getOthersWrite() const { return othersWrite; }
bool Permission::getOthersExecute() const { return othersExecute; }
