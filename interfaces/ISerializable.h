#ifndef ISERIALIZABLE_H
#define ISERIALIZABLE_H

#include "../ds/MyString.h"

class ISerializable {
public:
  virtual ~ISerializable() = default;
  virtual void serialize(MyString &out) const = 0;
  virtual bool deserialize(const char *data) = 0;
};

#endif
