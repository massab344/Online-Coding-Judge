#ifndef PERMISSION_H
#define PERMISSION_H

#include"helpers.h"

class User;

class Permission {
private:
  bool ownerRead;
  bool ownerWrite;
  bool ownerExecute;
  bool groupRead;
  bool groupWrite;
  bool groupExecute;
  bool othersRead;
  bool othersWrite;
  bool othersExecute;

public:
  Permission();

  Permission(bool oRead, bool oWrite, bool oExec, bool gRead, bool gWrite,
             bool gExec, bool othRead, bool othWrite, bool othExec);

  Permission(const Permission &other);

  ~Permission();

  bool canRead(User *requester, User *owner, int ownerGroupId) const;

  bool canWrite(User *requester, User *owner, int ownerGroupId) const;

  bool canExecute(User *requester, User *owner, int ownerGroupId) const;

  bool modifyPermission(User *requester, User *owner, int accessLevel,
                        int permType, bool value);

  void toString(char *buf, int bufSize) const;

  bool getOwnerRead() const;
  bool getOwnerWrite() const;
  bool getOwnerExecute() const;
  bool getGroupRead() const;
  bool getGroupWrite() const;
  bool getGroupExecute() const;
  bool getOthersRead() const;
  bool getOthersWrite() const;
  bool getOthersExecute() const;
};

#endif
