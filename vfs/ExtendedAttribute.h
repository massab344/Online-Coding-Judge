#ifndef EXTENDEDATTRIBUTE_H
#define EXTENDEDATTRIBUTE_H

#include"helpers.h"

class ExtendedAttribute {
private:
  char *key;
  char *value;

public:
  ExtendedAttribute(const char *k, const char *v);

  ExtendedAttribute(const ExtendedAttribute &other);

  ~ExtendedAttribute();

  char *getKey() const;
  char *getValue() const;

  void setValue(const char *v);

  void print() const;
};

#endif
