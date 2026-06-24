#ifndef VOLUME_H
#define VOLUME_H

#include"Directory.h"
#include"File.h"
#include"MountPoint.h"
#include"Partition.h"
#include"StorageMedium.h"
#include"SymLink.h"
#include"User.h"
#include"helpers.h"
#include<cstdio>

class Volume {
private:
  char *volumeName;
  StorageMedium **media;
  int mediaCount;
  int mediaCapacity;
  User **userRegistry;
  int userCount;
  int userCapacity;
  Partition **mountedPartitions;
  MountPoint **mountPoints;
  int mountCount;
  int mountCapacity;
  Partition *primaryPartition;

  void resizeMedia();
  void resizeUsers();
  void resizeMounts();

  Partition *findPartitionForEntity(FileSystemEntity *entity) const;

  bool isEntityInTree(Directory *root, FileSystemEntity *target) const;

  Directory *findParentOf(FileSystemEntity *entity) const;

  Directory *findParentInTree(Directory *dir, FileSystemEntity *target) const;

  // links is reference-to-pointer so we can grow the buffer and caller sees new addr
  void collectSymLinks(Directory *dir, SymLink **&links, int *count,
                       int *cap) const;

  void buildEntityPath(FileSystemEntity *entity, Partition *part, char *buf, int bufSize) const;
  void saveDirectory(FILE *fp, Directory *dir, Partition *part) const;
  bool readLine(FILE *fp, char *buf, int bufSize) const;
  Directory *getOrCreateDir(Directory *root, const char *path, User *owner, Permission perm);

public:
  Volume(const char *name);

  ~Volume();

  void addMedia(StorageMedium *m);
  StorageMedium *getMedia(const char *mediaId) const;
  int getMediaCount() const;

  bool registerUser(User *u);
  User *findUser(const char *username) const;
  User *findUserById(int uid) const;
  int getUserCount() const;

  void setPrimaryPartition(Partition *p);
  Partition *getPrimaryPartition() const;

  bool mountPartitionAt(Partition *p, MountPoint *mp);
  bool unmountPartition(Partition *p);

  File *createFile(Directory *parent, const char *name, User *owner,
                   Permission perm);
  Directory *createDirectory(Directory *parent, const char *name, User *owner,
                             Permission perm);
  SymLink *createSymLink(Directory *parent, const char *name, User *owner,
                         Permission perm, FileSystemEntity *target);
  MountPoint *createMountPoint(Directory *parent, const char *name, User *owner,
                               Permission perm);

  bool deleteEntity(FileSystemEntity *entity, User *requester);

  bool moveEntity(FileSystemEntity *entity, Directory *dest, User *requester);

  FileSystemEntity *copyEntity(FileSystemEntity *entity, Directory *dest,
                               User *requester);

  bool modifyFile(File *file, const char *newContent, User *requester);

  void searchRecursive(Directory *start, const char *pattern) const;

  int computeSubtreeSize(FileSystemEntity *entity) const;

  void listShallow(Directory *dir) const;

  void listDeep(Directory *dir, int depth) const;

  void detectDanglingLinks() const;

  bool validateGlobalConstraints() const;

  bool removeUser(const char *username);

  FileSystemEntity *getEntity(const char *path) const;

  bool save(const char *path) const;
  bool load(const char *path);

  char *getVolumeName() const;

  void printStorageSummary() const;
  void printUserRegistry() const;
  void printDirectoryTree() const;
  void printFullState() const;
};

#endif
