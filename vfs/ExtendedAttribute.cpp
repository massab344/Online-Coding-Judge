#include"ExtendedAttribute.h"
// key-value metadata attached to files

ExtendedAttribute::ExtendedAttribute(const char *k, const char *v){
  int len = str_len(k);
  key = new char[len + 1];
  str_cpy(key, k);

  len = str_len(v);
  value = new char[len + 1];
  str_cpy(value, v);
}

ExtendedAttribute::ExtendedAttribute(const ExtendedAttribute &other){
  int len = str_len(other.key);
  key = new char[len + 1];
  str_cpy(key, other.key);

  len = str_len(other.value);
  value = new char[len + 1];
  str_cpy(value, other.value);
}

ExtendedAttribute::~ExtendedAttribute(){
  delete[] key;
  delete[] value;
}

char *ExtendedAttribute::getKey() const { return key; }
char *ExtendedAttribute::getValue() const { return value; }

void ExtendedAttribute::setValue(const char *v){
  delete[] value;
  int len = str_len(v);
  value = new char[len + 1];
  str_cpy(value, v);
}

void ExtendedAttribute::print() const { cout<<key<<"="<<value; }
