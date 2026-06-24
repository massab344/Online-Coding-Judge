#include"helpers.h"
#include<ctime>
// custom string functions and utilities

int str_len(const char *s){
  if(s == 0)
    return 0;
  int len = 0;
  while(s[len] != '\0')
    len++;
  return len;
}

void str_cpy(char *dest, const char *src){
  if(dest == 0 || src == 0)
    return;
  int i = 0;
  while(src[i] != '\0'){
    dest[i] = src[i];
    i++;
  }
  dest[i] = '\0';
}

int str_cmp(const char *a, const char *b){
  if(a == 0 && b == 0)
    return 0;
  if(a == 0)
    return -1;
  if(b == 0)
    return 1;
  int i = 0;
  while(a[i] != '\0' && b[i] != '\0'){
    if(a[i] != b[i])
      return a[i] - b[i];
    i++;
  }
  return a[i] - b[i];
}

int str_ncmp(const char *a, const char *b, int n){
  if(a == 0 && b == 0)
    return 0;
  if(a == 0)
    return -1;
  if(b == 0)
    return 1;
  for(int i = 0; i < n; i++){
    if(a[i] != b[i])
      return a[i] - b[i];
    if(a[i] == '\0')
      return 0;
  }
  return 0;
}

// checks if needle is found inside haystack
bool str_contains(const char *haystack, const char *needle){
  if(haystack == 0 || needle == 0)
    return false;
  if(needle[0] == '\0')
    return true;

  int hLen = str_len(haystack);
  int nLen = str_len(needle);

  for(int i = 0; i <= hLen - nLen; i++){
    if(str_ncmp(haystack + i, needle, nLen) == 0)
      return true;
  }
  return false;
}

int int_to_str(int num, char *buf){
  if(num == 0){
    buf[0] = '0';
    buf[1] = '\0';
    return 1;
  }
  bool negative = false;
  if(num < 0){
    negative = true;
    num = -num;
  }
  char temp[20];
  int idx = 0;
  while(num > 0){
    temp[idx++] = '0' + (num % 10);
    num /= 10;
  }
  int pos = 0;
  if(negative) // handle negattive sign
    buf[pos++] = '-';
  for(int i = idx - 1; i >= 0; i--){
    buf[pos++] = temp[i];
  }
  buf[pos] = '\0';
  return pos;
}

// converts string to integer, handles negative
int str_to_int(const char *s){
  if(s == 0)
    return 0;
  int result = 0;
  bool negative = false;
  int i = 0;
  if(s[0] == '-'){
    negative = true;
    i = 1;
  }
  while(s[i] >= '0' && s[i] <= '9'){
    result = result * 10 + (s[i] - '0');
    i++;
  }
  return negative ? -result : result;
}

void get_timestamp(char *buf, int bufSize){
  if(bufSize <= 0) return;
  time_t now = time(0);
  struct tm *t = localtime(&now);

  char year[6], month[4], day[4], hour[4], minute[4], second[4];
  int_to_str(1900 + t->tm_year, year);
  int_to_str(1 + t->tm_mon, month);
  int_to_str(t->tm_mday, day);
  int_to_str(t->tm_hour, hour);
  int_to_str(t->tm_min, minute);
  int_to_str(t->tm_sec, second);

  int pos = 0;
  for(int i = 0; year[i] && pos < bufSize - 1; i++)
    buf[pos++] = year[i];
  if(pos < bufSize - 1) buf[pos++] = '-';
  if(str_len(month) < 2 && pos < bufSize - 1) buf[pos++] = '0';
  for(int i = 0; month[i] && pos < bufSize - 1; i++)
    buf[pos++] = month[i];
  if(pos < bufSize - 1) buf[pos++] = '-';
  if(str_len(day) < 2 && pos < bufSize - 1) buf[pos++] = '0';
  for(int i = 0; day[i] && pos < bufSize - 1; i++)
    buf[pos++] = day[i];
  if(pos < bufSize - 1) buf[pos++] = ' ';
  if(str_len(hour) < 2 && pos < bufSize - 1) buf[pos++] = '0';
  for(int i = 0; hour[i] && pos < bufSize - 1; i++)
    buf[pos++] = hour[i];
  if(pos < bufSize - 1) buf[pos++] = ':';
  if(str_len(minute) < 2 && pos < bufSize - 1) buf[pos++] = '0';
  for(int i = 0; minute[i] && pos < bufSize - 1; i++)
    buf[pos++] = minute[i];
  if(pos < bufSize - 1) buf[pos++] = ':';
  if(str_len(second) < 2 && pos < bufSize - 1) buf[pos++] = '0';
  for(int i = 0; second[i] && pos < bufSize - 1; i++)
    buf[pos++] = second[i];
  buf[pos] = '\0';
}

const char *media_type_to_str(MediaType t){
  switch(t){
  case HDD:
    return "HDD";
  case SSD:
    return "SSD";
  case OPTICAL:
    return "Optical";
  default:
    return "Unknown";
  }
}

const char *fs_type_to_str(FileSystemType t){
  switch(t){
  case FAT32:
    return "FAT32";
  case NTFS:
    return "NTFS";
  case EXT4:
    return "ext4";
  default:
    return "Unknown";
  }
}

const char *user_role_to_str(UserRole r){
  switch(r){
  case STANDARD:
    return "Standard";
  case SUPERUSER:
    return "Superuser";
  default:
    return "Unknown";
  }
}

// dynamic array implementation
DynArray::DynArray(){
  capacity = 4;
  count = 0;
  data = new void *[capacity];
  for(int i = 0; i < capacity; i++)
    data[i] = 0;
}

DynArray::~DynArray(){ delete[] data; }

void DynArray::push(void *item){
  if(count >= capacity){
    int newCap = capacity * 2;
    void **newData = new void *[newCap];
    for(int i = 0; i < count; i++)
      newData[i] = data[i];
    for(int i = count; i < newCap; i++)
      newData[i] = 0;
    delete[] data;
    data = newData;
    capacity = newCap;
  }
  data[count++] = item;
}

void DynArray::remove_at(int index){
  if(index < 0 || index >= count)
    return;
  for(int i = index; i < count - 1; i++){
    data[i] = data[i + 1];
  }
  count--;
  data[count] = 0;
}

void *DynArray::get(int index) const {
  if(index < 0 || index >= count)
    return 0;
  return data[index];
}

void DynArray::clear(){ count = 0; }
