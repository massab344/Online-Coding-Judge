#include"User.h"
// user identity and group membership

User::User(const char *uname, int uid, const char *home, UserRole r, int gid){
  int len = str_len(uname);
  username = new char[len + 1];
  str_cpy(username, uname);

  userId = uid;

  len = str_len(home);
  homeDirectoryPath = new char[len + 1];
  str_cpy(homeDirectoryPath, home);

  role = r;
  groupId = gid;
}

User::User(const User &other){
  int len = str_len(other.username);
  username = new char[len + 1];
  str_cpy(username, other.username);

  userId = other.userId;

  len = str_len(other.homeDirectoryPath);
  homeDirectoryPath = new char[len + 1];
  str_cpy(homeDirectoryPath, other.homeDirectoryPath);

  role = other.role;
  groupId = other.groupId;
}

User::~User(){
  delete[] username;
  delete[] homeDirectoryPath;
}

char *User::getUsername() const { return username; }
int User::getUserId() const { return userId; }
char *User::getHomeDirectoryPath() const { return homeDirectoryPath; }
UserRole User::getRole() const { return role; }
int User::getGroupId() const { return groupId; }

bool User::isSuperUser() const { return role == SUPERUSER; }

void User::printInfo() const {
  cout<<"User: "<<username<<" | UID: "<<userId
<<" | Role: "<<user_role_to_str(role)<<" | GID: "<<groupId
<<" | Home: "<<homeDirectoryPath<<endl;
}
