#ifndef HELPERS_H
#define HELPERS_H

#include<iostream>
using namespace std;

enum MediaType { HDD, SSD, OPTICAL };

enum FileSystemType { FAT32, NTFS, EXT4 };

enum UserRole { STANDARD, SUPERUSER };

int str_len(const char *s);

void str_cpy(char *dest, const char *src);

int str_cmp(const char *a, const char *b);

int str_ncmp(const char *a, const char *b, int n);

bool str_contains(const char *haystack, const char *needle);

int int_to_str(int num, char *buf);

int str_to_int(const char *s);

void get_timestamp(char *buf, int bufSize);

const char *media_type_to_str(MediaType t);

const char *fs_type_to_str(FileSystemType t);

const char *user_role_to_str(UserRole r);

struct DynArray {
  void **data;
  int count;
  int capacity;

  DynArray();
  ~DynArray();
  void push(void *item);
  void remove_at(int index);
  void *get(int index) const;
  void clear();
};

#endif
