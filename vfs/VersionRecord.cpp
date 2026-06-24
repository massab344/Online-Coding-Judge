#include"VersionRecord.h"
// stores a snapshot of file content at a point in time
#include"User.h"

VersionRecord::VersionRecord(const char *cont, const char *ts, User *user){
  int len = str_len(cont);
  content = new char[len + 1];
  str_cpy(content, cont);

  len = str_len(ts);
  timestamp = new char[len + 1];
  str_cpy(timestamp, ts);

  modifiedBy = user;
}

VersionRecord::VersionRecord(const VersionRecord &other){
  int len = str_len(other.content);
  content = new char[len + 1];
  str_cpy(content, other.content);

  len = str_len(other.timestamp);
  timestamp = new char[len + 1];
  str_cpy(timestamp, other.timestamp);

  modifiedBy = other.modifiedBy;
}

VersionRecord::~VersionRecord(){
  delete[] content;
  delete[] timestamp;
}

char *VersionRecord::getContent() const { return content; }
char *VersionRecord::getTimestamp() const { return timestamp; }
User *VersionRecord::getModifiedBy() const { return modifiedBy; }

void VersionRecord::printInfo() const {
  cout<<"  [Version] Timestamp: "<<timestamp<<" | Modified by: "
<<(modifiedBy ? modifiedBy->getUsername() : "unknown")
<<" | Content length: "<<str_len(content)<<endl;
}
