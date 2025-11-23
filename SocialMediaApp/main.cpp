#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

//-----------------------------------------------------------------------------------//
class BaseUser { 
protected:
  string name;
  string username;
  string password;
  string email;
  string bio;

  bool isdeveloper;

public:
  BaseUser(string name, string username, string password, string email, bool isdeveloper = false) {
    this->name = name;
    this->username = username;
    this->password = password;
    this->email = email;
    this->isdeveloper = isdeveloper;
  }

  BaseUser() {}

  //  virtual void showProfile() = 0;
  // virtual void login() = 0;
  // virtual void signup() = 0;
  // virtual void logout() = 0;

  bool authenticate(string &username, string &password) {
    if (this->username == username && this->password == password) {
      return true;
    } else {
      return false;
    }
  }
  bool isDeveloper() { return isdeveloper; }
};

//-----------------------------------------------------------------------------------//

class Comment {
private:
  // int id;
  string user;
  string comment;

public:
  Comment(string user, string comment) {
    // this->id = id;
    this->user = user;
    this->comment = comment;
  }

  Comment() {}

  string getUser() { return user; }

  string getComment() { return comment; }

  // int getId() { return id; }

  void displayComment() {
    cout << "  +-------------------------------------+\n";
    cout << "  | " << left << setw(15) << user << ": " << setw(20) << comment << "|\n";
    cout << "  +-------------------------------------+\n";

  }

  friend class FileManager;
};

//-------------------------------------------------------------------------------------//

class Post {
private:
  int id;
  static int nextId;
  string content;
  string user;
  set<string> likes; // har ek user ek baar hi like kar sakta hai
  vector<Comment> comments;

  bool pinned = false;

public:
  Post(string content, string user) {
    this->content = content;
    this->user = user;
    this->id = nextId++;
  }

  Post() {}

  int getId() { return id; }

  string getContent() { return content; }

  string getUser() { return user; }

  void like(string &username) {
    likes.insert(username);
    cout << "Post liked by " << username << endl;
  }

  void dislike(string &username) {
    likes.erase(username);
    cout << "Post disliked " << username << endl;
  }

  void viewLikes() {
    cout << "\n======================================";
    cout << "\n|           POST LIKES               |";
    cout << "\n======================================";
    cout << "\n  Total Likes: " << likes.size() << endl;

    for (const auto &l : likes) {
      cout << l << endl;
    }
  }

  void display() {
    cout << "\n******************************************************* " << endl;
    if (pinned) {
      cout << "\n  PINNED POST";
    }
    cout << "\n  Post ID    : " << id;
    cout << "\n  User       : " << user;
    cout << "\n  Content     " ;
    cout << "\n---------------------------------------------- " << endl;
    cout << "\n  "<<content << endl;
    cout << "\n-----------------------------------------------";
    cout << "\n  Likes : "<<likes.size()<< "   " << " Comments :" << comments.size();
    cout << "\n--------------------------------------\n";
    cout << "Comments: " << endl;

    if(!comments.empty()){
      for (int i = 0; i < comments.size(); i++) {
        comments[i].displayComment();
      }
    }
    

    cout << "\n******************************************************* " << endl;
  }

  int getLikesSize() { return likes.size(); }

  int getCommentsSize() { return comments.size(); }

  bool isPinned() { return pinned; }

  void setPinned(bool pinned) { this->pinned = pinned; }

  friend class Manage;
  friend class FileManager;
};

int Post::nextId = 1;

//---------------------------------------------------------------------------------------//

class User : public BaseUser {
private:
  // vector<Post*> posts;
  vector<Comment> comments;
  vector<int> postids;

public:
  User(string name, string username, string password, string email,bool isdeveloper = false)
      : BaseUser(name, username, password, email, isdeveloper) {}

  User() {}

  friend class Manage;
  friend class FileManager;

  string getUsername() { return username; }

  void showProfile() {
    cout << "   Name      : " << name << endl;
    cout << "   Bio       : " << bio << endl;
    cout << "   Username  : " << username << endl;
    cout << "   Email     : " << email << endl;
    cout << "   Posts     : " << postids.size() << endl;
    cout << "   Comments  : " << comments.size() << endl; // kitney comments kiye hai
  }

  // void login();

  // void signup();

  // void logout();

  void setName(string name) { this->name = name; }

  void setUsername(string username) { this->username = username; }

  void setPassword(string password) { this->password = password; }

  void setEmail(string email) { this->email = email; }

  void setBio(string bio) { this->bio = bio; }

  string getBio() { return bio; }

  vector<int> getPostIds() { return postids; }

  // void addPost(Post* post) { posts.push_back(post); }
  // vector<Post*>& getPosts() { return posts; }
};

//----------------------------------------------------------------------------------------//

/*
class Developer : public BaseUser {
public:
  Developer(string name, string username, string password, string email)
      : BaseUser(name, username, password, email) {
    isdeveloper = true;
  }

  Developer() { isdeveloper = true; }

  void deleteAnyPost(vector<int> &posts, int postId) {
    cout << "========================================" << endl;
    cout << "             DELETE POST             " << endl;
    cout << "========================================" << endl;

    for (int i = 0; i < posts.size(); i++) {
      if (posts[i].getId() == postId) {
        posts.erase(posts.begin() + i);
        cout << "\n✅ Post deleted successfully!" << endl;
        return;
      }
    }

    cout << "❌ Post not found!" << endl;
    cout << "======================================" << endl;
  }

  void viewAllUsers(vector<User> &users) {
    cout << "========================================" << endl;
    cout << "             ALL REGISTERED USERS             " << endl;
    cout << "========================================" << endl;

    cout << "Total Users: " << users.size() << endl;

    for (int i = 0; i < users.size(); i++) {
      users[i].showProfile();
      cout << "---------------------------------------" << endl;
      cout << endl;
    }
  }

  void viewStats(vector<User> &users, vector<Post> &posts) {
    cout << "========================================" << endl;
    cout << "             STATISTICS             " << endl;
    cout << "========================================" << endl;

    cout << "Total Users: " << users.size() << endl;
    cout << "Total Posts: " << posts.size() << endl;

    int likeCnt = 0;
    int commentCnt = 0;

    for (int i = 0; i < posts.size(); i++) {
      likeCnt += posts[i].getLikesSize();
      commentCnt += posts[i].getCommentsSize();
    }

    cout << "Total Likes: " << likeCnt << endl;
    cout << "Total Comments: " << commentCnt << endl;
  }

  void pinPost(vector<Post> &posts, int postId) {
    cout << "========================================" << endl;
    cout << "             PIN/UNPIN POST             " << endl;
    cout << "========================================" << endl;

    for (int i = 0; i < posts.size(); i++) {
      if (posts[i].getId() == postId) {
        if (posts[i].isPinned()) {
          posts[i].setPinned(false);
        } else {
          posts[i].setPinned(true);
        }
        cout << "✅ Post " << postId
             << (posts[i].isPinned() ? " pinned" : " unpinned") << endl;
        return;
      }
    }
    cout << "❌ Post not found!" << endl;
    cout << "======================================" << endl;
  }
};
*/

//-----------------------------------------------------------------------------------------//

class FileManager {
private:
  string userFile;
  string postFile;

  // for writing strings
  void writeString(ofstream &outFile, string &str) {

    int len = str.length(); // Step 1: String ka size (kitne characters hain nikaal lo
    outFile.write((char *)&len,sizeof(len)); // Step 2: File mein length save karo
    outFile.write(&str[0],len); // Step 3: String ke actual characters ko file mein save karo

  }

  // for reading strings
  string readString(ifstream &inFile) {

    int len;
    inFile.read((char *)&len,sizeof(len)); // Step 1: File se pehle string ki length uthao
    string str(len, ' '); // Step 2:  len jitni lambi khali string banao (filled with spaces)
    inFile.read(&str[0],len); // Step 3: File se characters uthao aur string mein daal do
    return str;
  }

public:
  FileManager(string userFile, string postFile) {
    this->userFile = userFile;
    this->postFile = postFile;
  }

  FileManager() {
    this->userFile = "users.dat";
    this->postFile = "posts.dat";
  }

  // save user data to file
  void saveUserData(vector<User> &users) {

    try {

      ofstream outFile(userFile, ios::binary | ios::trunc);

      if (!outFile.is_open()) {
        throw runtime_error("Error opening file!");
      }

      int length = users.size(); // Step 1: Kitne users hain unki count nikaal lo
      outFile.write((char *)&length,sizeof(length)); // Step 2: File mein count save karo

      if (outFile.fail()) {
        throw runtime_error("Error writing file!");
      }

      for (int i = 0; i < length;i++) { // Step 3: Har ek user ko file mein save karo
        writeString(outFile, users[i].name);
        writeString(outFile, users[i].username);
        writeString(outFile, users[i].password);
        writeString(outFile, users[i].email);
        writeString(outFile, users[i].bio);
        outFile.write((char *)&users[i].isdeveloper,sizeof(users[i].isdeveloper));

        // save postids
        int postidsSize = users[i].postids.size();
        outFile.write((char *)&postidsSize, sizeof(postidsSize));

        for(int j = 0; j < postidsSize; j++){
          outFile.write((char *)&users[i].postids[j], sizeof(users[i].postids[j]));
        }

        // save comments
        int commentsSize = users[i].comments.size();
        outFile.write((char *)&commentsSize, sizeof(commentsSize));

        for(int j = 0; j < commentsSize; j++){
          writeString(outFile, users[i].comments[j].user);
          writeString(outFile, users[i].comments[j].comment);
        }
        
        if (outFile.fail()) {
          throw runtime_error("Error writing file!");
        }
      }

      outFile.close();
    }

    catch (exception &e) {
      cout << e.what() << endl;
    }
  }

  // load user data from file
  void loadUserData(vector<User> &users) {
    
    try {
      ifstream inFile(userFile, ios::binary);

      if (!inFile.is_open()) {
        throw runtime_error("Error opening file!");
      }

      int length;
      inFile.read((char *)&length,sizeof(length)); // Step 1: File se pehle count uthao

      if (inFile.fail()) {
        throw runtime_error("Error reading file!");
      }

      for (int i = 0; i < length; i++) { // Step 2: Har ek user ko file se uthao aur vector mein daal do
        User user;
        user.name = readString(inFile);
        user.username = readString(inFile);
        user.password = readString(inFile);
        user.email = readString(inFile);
        user.bio = readString(inFile);
        inFile.read((char *)&user.isdeveloper, sizeof(user.isdeveloper));

        // load postids
        int postidsSize;
        inFile.read((char *)&postidsSize, sizeof(postidsSize));

        for(int j = 0; j < postidsSize; j++){
          int postid;
          inFile.read((char *)&postid, sizeof(postid));
          user.postids.push_back(postid);
        }

        // load comments
        int commentsSize;
        inFile.read((char *)&commentsSize, sizeof(commentsSize));

        for(int j = 0; j < commentsSize; j++){
          Comment comment;
          comment.user = readString(inFile);
          comment.comment = readString(inFile);
          user.comments.push_back(comment);
        }

        if (inFile.fail()) {
          throw runtime_error("Error reading file!");
        }

        users.push_back(user);
      }

      inFile.close();
    }

    catch (exception &e) {
      cout << e.what() << endl;
    }
  }

  // save post data to file
  void savePostData(vector<Post> &posts){
    
    try{
      ofstream outFile(postFile, ios::binary | ios::trunc);

      if (!outFile.is_open()){
        throw runtime_error("Error opening file!");
      }

      int length = posts.size();  // Step 1: Kitne posts hain unki count nikaal lo
      outFile.write((char *)&length, sizeof(length)); // Step 2: File mein count save karo

      if (outFile.fail()){
        throw runtime_error("Error writing file!");
      }

      for (auto &post : posts){  // Step 3: Har ek post ko file mein save karo)
        // simple data members
        outFile.write((char *)&post.id, sizeof(post.id));
        writeString(outFile, post.content);
        writeString(outFile, post.user);
        outFile.write((char *)&post.pinned, sizeof(post.pinned));

        // likes set<string>likes
        int likesSize = post.likes.size();
        outFile.write((char *)&likesSize, sizeof(likesSize));
        
        for (auto &like : post.likes){
          string copy = like;
          writeString(outFile, copy);
        }

        // comments vector<Comment>comments
        int commentsSize = post.comments.size();
        outFile.write((char *)&commentsSize, sizeof(commentsSize));

        for (auto &comment : post.comments){
          writeString(outFile, comment.user);
          writeString(outFile, comment.comment);
        } 
      }

      // save nextId
      outFile.write((char *)&Post::nextId, sizeof(Post::nextId));
      outFile.close();
      
    }

      catch (exception &e){
        cout << e.what() << endl;
      }
    
  }

  // load post data from file
  void loadPostData(vector<Post> &posts){

    try{
      ifstream inFile(postFile, ios::binary);

      if (!inFile.is_open()){
        throw runtime_error("Error opening file!");
      }

      int length;
      inFile.read((char *)&length, sizeof(length));  // Step 1: File se pehle count uthao

      for(int i = 0; i < length; i++){  // Step 2: Har ek post ko file se uthao aur vector mein daal do

        Post post;
        
        // simple data members
        inFile.read((char *)&post.id, sizeof(post.id));
        post.content = readString(inFile);
        post.user = readString(inFile);
        inFile.read((char *)&post.pinned, sizeof(post.pinned));

        // likes set<string>likes
        int likesSize;
        inFile.read((char *)&likesSize, sizeof(likesSize));

        for (int j = 0; j < likesSize; j++){
          string liker = readString(inFile);
          post.likes.insert(liker);
        }

        // comments vector<Comment>comments
        int commentsSize;
        inFile.read((char *)&commentsSize, sizeof(commentsSize));

        for (int j = 0; j < commentsSize; j++){

          Comment comment;
          comment.user = readString(inFile);
          comment.comment = readString(inFile);
          post.comments.push_back(comment);
        }

        posts.push_back(post);
        
      }

      // load nextId
      inFile.read((char *)&Post::nextId, sizeof(Post::nextId));

      inFile.close();
      
    }
      catch (exception &e){
        cout << e.what() << endl;
      }
    
  }
};

//--------------------------------------------------------------------------------------------//

class Manage {
private:
  User *currentUser = NULL;
  // BaseUser *currentUser = NULL;
  int userIdx = -1;
  vector<User> users;
  vector<Post> posts;
  // const string developerUsername = "admin";
  FileManager fm;

public:
  Manage() {
    // users.emplace_back("DEVELOPER", developerUsername, "Admin@123","admin619@admin.com", true);
    fm.loadUserData(users);
    fm.loadPostData(posts);
  }

  // MAIN MENUS
  void loginMenu();
  void MainMenu();
  void DeveloperMenu();

  /// USER FUNCTIONS

  void signup();
  void login();
  void showProfile();
  void createPost();
  void viewOwnPosts();
  void viewAllPosts();
  void likePost();
  void addComment();
  void viewComments();
  void viewLikes();
  void setBio();
  void updateProfile();
  void deletePost();
  void dislike();
  void editPost();
  void logout();

  bool checkDeveloper() { return currentUser && currentUser->isDeveloper(); }

  // developer functions
  void deleteAnyPost();
  void viewAllUsers();
  void viewStats();
  void pin_UnpinPost();
};

//*******************************************************************************************************************************

void Manage::loginMenu() {

  int choice;

  while (true) {
    cout << "\n========================================";
    cout << "\n|          Welcome to MyApp            |";
    cout << "\n========================================\n";
    cout << "|  1. Login                            |" << endl;
    cout << "|  2. Signup                           |" << endl;
    cout << "|  3. Exit                             |" << endl;
    cout << "========================================\n";

    cout << "\nEnter your choice: ";
    cin >> choice;
    // cin.ignore();

    switch (choice) {
    case 1:
      login();
      break;

    case 2:
      signup();
      break;

    case 3:
      cout << "Exiting..." << endl;
      exit(0);
      break;

    default:
      cout << "Invalid choice. Please try again." << endl;
    }

    cout << endl;
  }
}

bool strongPassword(string pass) {
  int len = pass.length();
  if (len < 8) {
    return false;
  }
  int capital = 0;
  int special = 0;
  int digit = 0;

  for (int i = 0; i < len; i++) {
    if (pass[i] >= 'A' && pass[i] <= 'Z') {
      capital++;
    } else if (pass[i] >= '0' && pass[i] <= '9') {
      digit++;
    } else if (ispunct(pass[i])) {
      special++;
    }
  }

  if (capital >= 1 && digit >= 1 && special >= 1) {
    return true;
  } else {
    return false;
  }
}

void Manage::signup() {

  string name, username, password, email;

  cout << "\n========================================";
  cout << "\n|               SIGN UP                |";
  cout << "\n========================================\n";

  cout << "Enter your name       : ";
  cin.ignore();
  getline(cin, name);

  cout << "Enter your username   : ";
  getline(cin, username);

  for (int i = 0; i < users.size(); i++) {
    if (users[i].getUsername() == username) {
      cout << "Username already exists. Please try again." << endl;
      return;
    }
  }

  cout << "Enter your Email      : ";
  getline(cin, email);

  while (true) {
    cout << "Enter your password   : ";
    getline(cin, password);
    if (strongPassword(password)) {
      break;
    } else {
      cout << "  Weak Password! Try again: " << endl;
    }
  }

  User newUser(name, username, password, email);
  users.push_back(newUser);

  cout << "\n----------------------------------------";
  cout << "\n|     Signup successful! Welcome!      |";
  cout << "\n----------------------------------------\n";

  currentUser = &users.back();
  userIdx = users.size() - 1;
  MainMenu();
}

void Manage::login() {

  string uname, pass;

  cout << "\n========================================";
  cout << "\n|                LOGIN                 |";
  cout << "\n========================================\n";

  cin.ignore();
  cout << "Enter your username      : ";
  getline(cin, uname);

  cout << "Enter your password      : ";
  getline(cin, pass);

  for (int i = 0; i < users.size(); i++) {
    if (users[i].authenticate(uname, pass)) {
      currentUser = &users[i];
      userIdx = i;
      cout << "\n Login successful! Welcome back, " << uname;
      if (users[i].isDeveloper()) {
        cout << " [= Developer =]";
      }
      cout << endl;
      MainMenu();
      return;
    }
  }

  cout << "\n Invalid username or password. Please try again.\n";
}

//**********************************************************************************************************************************
void Manage::MainMenu() {

  int choice;
    while (true) {
        cout << "\n======================================";
        cout << "\n|           MAIN MENU                |";
        cout << "\n======================================";
        cout << "\n|  PROFILE OPTIONS:                  |";
        cout << "\n|  1. View My Profile                |";
        cout << "\n|  2. Update Profile                 |";
        cout << "\n|  3. Set Bio                        |";
        cout << "\n|                                    |";
        cout << "\n|  POST OPTIONS:                     |";
        cout << "\n|  4. Create New Post                |";
        cout << "\n|  5. View My Posts                  |";
        cout << "\n|  6. View All Posts                 |";
        cout << "\n|  7. Edit My Post                   |";
        cout << "\n|  8. Delete My Post                 |";
        cout << "\n|                                    |";
        cout << "\n|  INTERACTION OPTIONS:              |";
        cout << "\n|  9. Like a Post                    |";
        cout << "\n| 10. Dislike a Post                 |";
        cout << "\n| 11. Add Comment                    |";
        cout << "\n| 12. View My Comments               |";
        cout << "\n| 13. View Post Likes                |";
        cout << "\n|                                    |";
        cout << "\n|  ACCOUNT OPTIONS:                  |";
        cout << "\n| 14. Logout                         |";
        
        if (checkDeveloper()) {
            cout << "\n|                                    |";
            cout << "\n|  DEVELOPER OPTIONS:                |";
            cout << "\n| 15. Developer Tools                |";
        }
        
        cout << "\n======================================";
        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore();

    cout << "\n--------------------------------------" << endl;
    switch (choice) {
    case 1:
      showProfile();
      break;
    case 2:
      updateProfile();
      break;
    case 3:
      setBio();
      break;
    case 4:
      createPost();
      break;
    case 5:
      viewOwnPosts();
      break;
    case 6:
      viewAllPosts();
      break;
    case 7:
      editPost();
      break;
    case 8:
      deletePost();
      break;
    case 9:
      likePost();
      break;
    case 10:
      dislike();
      break;
    case 11:
      addComment();
      break;
    case 12:
      viewComments();
      break;
    case 13:
      viewLikes();
      break;
    case 14:
      logout();
      return;
    case 15:
      if (checkDeveloper()) {
        DeveloperMenu();
      } else {
        cout << " Invalid choice. Please try again." << endl;
      }
      break;
    default:
      cout << " Invalid choice. Please try again." << endl;
    }
  }
}

void Manage::DeveloperMenu() {

    int choice;
    while (true) {
        cout << "\n======================================";
        cout << "\n|       DEVELOPER TOOLS MENU         |";
        cout << "\n======================================";
        cout << "\n|  1. Delete Any Post                |";
        cout << "\n|  2. View All Users                 |";
        cout << "\n|  3. View Platform Statistics       |";
        cout << "\n|  4. Pin/Unpin Post                 |";
        cout << "\n|  5. Back to Main Menu              |";
        cout << "\n======================================";
        cout << "\nEnter your choice (1-5): ";
        cin >> choice;
        cin.ignore();


    cout << "\n--------------------------------------" << endl;
    switch (choice) {
    case 1:
      deleteAnyPost();
      break;
    case 2:
      viewAllUsers();
      break;
    case 3:
      viewStats();
      break;
    case 4:
      pin_UnpinPost();
      break;
    case 5:
      return;
    default:
      cout << " Invalid choice. Please try again." << endl;
    }
  }
}
//*********************************************************************************************************************************

void Manage::showProfile() {

  cout << "\n======================================";
  cout << "\n|           USER PROFILE             |";
  cout << "\n======================================\n";

  // users[userIdx].showProfile();
  currentUser->showProfile();

  if (currentUser->isDeveloper()) {
      cout << "\n  Role      : Developer";
  }

  cout << "\n======================================" << endl;
}

void Manage::createPost() {

  cout << "\n======================================" << endl;
  cout << "             CREATE POST              " << endl;
  cout << "======================================" << endl;

  string content;
  cout << "Whats on Your Mind ? : ";
  getline(cin, content);

  string userName = currentUser->getUsername();

  Post newPost(content, userName);

  posts.push_back(newPost);

  // users[userIdx].posts.push_back(newPost);
  // currentUser->posts.push_back(newPost);

  // link user to post
  currentUser->postids.push_back(newPost.getId());
  /*
  for(auto &user : users){
    if(user.getUsername() == userName){
      user.postids.push_back(newPost.getId());
    }
  }
  */

  cout << "\n Post created successfully!" << endl;
  cout << "======================================" << endl;
}

void Manage::viewOwnPosts() {

  cout << "\n======================================" << endl;
  cout << "             YOUR POSTS                " << endl;
  cout << "======================================" << endl;

  if (currentUser->postids.size() == 0) {
    cout << "You have no posts yet!" << endl;
    return;
  }

  string userName = currentUser->getUsername();
  cout << "Your posts: " << endl;

  for (int i = 0; i < posts.size(); i++) {
    if (posts[i].getUser() == userName) {
      posts[i].display();
    }
  }

  cout << "======================================" << endl;
}

void Manage::viewAllPosts() {

  cout << "\n======================================";
  cout << "\n|           ALL POSTS                |";
  cout << "\n======================================";

  for (int i = 0; i < posts.size(); i++) {
    posts[i].display();
    cout << endl;
  }
  cout << "======================================" << endl;
}

void Manage::likePost() {

  cout << "\n======================================" << endl;
  cout << "             LIKE POST                " << endl;
  cout << "======================================" << endl;
  int id;
  cout << "Enter the post ID to like: ";
  cin >> id;
  cin.ignore();

  string userName = currentUser->getUsername();

  for (int i = 0; i < posts.size(); i++) {
    if (posts[i].getId() == id) {
      posts[i].like(userName);
      cout << "\n Post liked successfully!" << endl;
      return;
    }
  }

  cout << " Post not found!" << endl;
  cout << "======================================" << endl;
}

void Manage::addComment() {

  cout << "\n======================================" << endl;
  cout << "             ADD COMMENT              " << endl;
  cout << "======================================" << endl;

  int id;
  cout << "Enter the post ID to comment: ";
  cin >> id;
  cin.ignore();

  string comment;
  cout << "Enter your comment: ";
  getline(cin, comment);

  string userName = currentUser->getUsername();

  Comment newComment(userName, comment);

  for (int i = 0; i < posts.size(); i++) {
    if (posts[i].getId() == id) {
      posts[i].comments.push_back(newComment);
      currentUser->comments.push_back(newComment);
      cout << "\n Comment added successfully!" << endl;
      return;
    }
  }

  cout << " Post not found!" << endl;
  cout << "======================================" << endl;
}

void Manage::viewComments() {
    cout << "\n======================================";
    cout << "\n|           YOUR COMMENTS            |";
    cout << "\n======================================\n";

  if(currentUser->comments.size() == 0){
    cout << "You have no comments yet!" << endl;
    return;
  }

  cout << "Your comments: " << endl;
  for (int i = 0; i < currentUser->comments.size(); i++) {
    currentUser->comments[i].displayComment();
    cout << "--------------------------------------" << endl;
    cout << endl;
  }

  cout << "======================================" << endl;
}

void Manage::viewLikes() {

  cout << "\n======================================" << endl;
  cout << "             VIEWING LIKES             " << endl;
  cout << "======================================" << endl;

  int id;
  cout << "Enter the post ID to view likes: ";
  cin >> id;
  cin.ignore();

  for (int i = 0; i < posts.size(); i++) {
    if (posts[i].getId() == id) {
      posts[i].viewLikes();
      cout << "--------------------------------------" << endl;
      return;
    }
  }
  cout << " Post not found!" << endl;
  cout << "======================================" << endl;
}

void Manage::setBio() {

  cout << "\n======================================" << endl;
  cout << "             SET BIO             " << endl;
  cout << "======================================" << endl;

  string bio;
  cout << "Enter your bio: ";
  getline(cin, bio);

  // users[userIdx].setBio(bio);
  currentUser->setBio(bio);

  cout << "\n Bio set successfully!" << endl;
}

void Manage::updateProfile() {

  cout << "\n======================================" << endl;
  cout << "             UPDATE PROFILE             " << endl;
  cout << "======================================" << endl;

  while (true) {
    cout << "1. Update Name" << endl;
    cout << "2. Update Bio" << endl;
    cout << "3. Update Username" << endl;
    cout << "4. Update Password" << endl;
    cout << "5. Update Email" << endl;
    cout << "6. Exit" << endl;

    int choice;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.ignore();

    switch (choice) {
    case 1: {
      string name;
      cout << "Enter your new name: ";
      getline(cin, name);
      currentUser->setName(name);
      cout << "\n Name updated successfully!" << endl;
      break;
    }
    case 2:
      setBio();
      break;
    case 3: {
      string username;
      cout << "Enter your new username: ";
      getline(cin, username);
      currentUser->setUsername(username);
      break;
    }
    case 4: {
      string password;
      cout << "Enter your new password: ";
      getline(cin, password);
      if (strongPassword(password)) {
        currentUser->setPassword(password);
      } else {
        cout << " Weak Password! Try again: ";
      }
      break;
    }

    case 5: {
      string email;
      cout << "Enter your new email: ";
      getline(cin, email);
      currentUser->setEmail(email);
      break;
    }
    case 6:
      return;

    default:
      cout << " Invalid choice. Please try again." << endl;
    }
  }
}

void Manage::deletePost() {

  cout << "\n======================================" << endl;
  cout << "             DELETE POST             " << endl;
  cout << "======================================" << endl;

  int id;
  cout << "Enter the post ID to delete: ";
  cin >> id;
  cin.ignore();

  string userName = currentUser->getUsername();

  for (int i = 0; i < posts.size(); i++) {
    if (posts[i].getId() == id) {
      // check if user is owner of post
      if (posts[i].getUser() == userName) {
        // remove post from user's postids
        for (int j = 0; j < currentUser->postids.size(); j++) {
          if (currentUser->postids[j] == id) {
            currentUser->postids.erase(currentUser->postids.begin() + j);
            break;
          }
        }
        posts.erase(posts.begin() + i);
        cout << "\n Post deleted successfully!" << endl;
        return;
      } else {
        cout << " You are not the owner of this post!" << endl;
        return;
      }
    }
  }

  cout << " Post not found!" << endl;

  cout << "======================================" << endl;
}

void Manage ::dislike() {
  cout << "\n======================================" << endl;
  cout << "             DISLIKE POST             " << endl;
  cout << "======================================" << endl;

  int id;
  cout << "Enter the post ID to dislike: ";
  cin >> id;
  cin.ignore();

  string userName = currentUser->getUsername();

  for (int i = 0; i < posts.size(); i++) {
    if (posts[i].getId() == id) {
      posts[i].dislike(userName);
      cout << "\n Post disliked successfully!" << endl;
      return;
    }
  }
  cout << " Post not found!" << endl;
  cout << "======================================" << endl;
}

void Manage ::editPost() {

  cout << "\n======================================" << endl;
  cout << "             EDIT POST             " << endl;
  cout << "======================================" << endl;

  int id;
  cout << "Enter the post ID to edit: ";
  cin >> id;
  cin.ignore();

  string userName = currentUser->getUsername();

  for (int i = 0; i < posts.size(); i++) {
    if (posts[i].getId() == id) {
      // check user is owner of his post
      if(posts[i].getUser() == userName){
        string content;
        cout << "Enter your new post content: ";
        getline(cin, content);
        posts[i].content = content;
        cout << "\n Post edited successfully!" << endl;
        return;
      }
      else{
        cout << "You can only Edit Your Posts! " << endl;
        return;
      }
    }
  }

  cout << "Post not found!" << endl;

  cout << "======================================" << endl;
}

void Manage::logout() {

  fm.saveUserData(users);
  fm.savePostData(posts);

  currentUser = NULL;

  userIdx = -1;
  cout << "\n======================================" << endl;
  cout << "         Logout Successful         " << endl;
  cout << "======================================" << endl;
  loginMenu();
}

//**********************************************************************************************************************************
// developer functions
void Manage::deleteAnyPost() {

  cout << "\n======================================" << endl;
  cout << "             DELETE POST             " << endl;
  cout << "======================================" << endl;

  int id;
  cout << "Enter the post ID to delete: ";
  cin >> id;
  cin.ignore();

  string postOwner;
  int postIdx = -1;
  int userIndex = -1;
  bool found = false;

  for (int i = 0; i < posts.size(); i++) {
    if (posts[i].getId() == id) {
      postOwner = posts[i].getUser();
      found = true;
      postIdx = i;
      break;
    }
  }

  if(!found){
    cout<<"Post Not Found! "<<endl;
    return;
  }

  for(int i = 0; i < users.size(); i++){
    if(users[i].getUsername() == postOwner){
      userIndex = i;
      break;
    }
  }

  if(postIdx != -1){
    posts.erase(posts.begin() + postIdx);
  }

  if(userIndex != -1){
    vector<int>& post_ids = users[userIndex].postids;

    for(int i = 0; i < post_ids.size(); i++){
      if(post_ids[i] == id){
        post_ids.erase(post_ids.begin() + i);
        break;
      }
    }
  }

  cout<<"Post Deleted Successfully" << endl;
  cout << "======================================" << endl;

}

void Manage::viewAllUsers() {
  cout << "\n======================================";
  cout << "\n|         REGISTERED USERS           |";
  cout << "\n======================================\n";

  if (users.size() == 1) {
    cout << "No users registered yet!" << endl;
    return;
  }

  cout << "Total Users: " << users.size() << endl;
  cout<< "******************************************************"<<endl;
  for (int i = 0; i < users.size(); i++) {
    users[i].showProfile();
    cout << "--------------------------------------" << endl;
    cout << endl;
  }
}

void Manage::viewStats() {

  cout << "\n======================================" << endl;
  cout << "             STATISTICS             " << endl;
  cout << "======================================" << endl;

  cout << "Total Users    : " << users.size() << endl;
  cout << "Total Posts    : " << posts.size() << endl;

  int likeCnt = 0;
  int commentCnt = 0;

  for (int i = 0; i < posts.size(); i++) {
    likeCnt += posts[i].getLikesSize();
    commentCnt += posts[i].getCommentsSize();
  }

  cout << "Total Likes    : " << likeCnt << endl;
  cout << "Total Comments : " << commentCnt << endl;

  cout << "======================================" << endl;
}

void Manage::pin_UnpinPost() {

  cout << "\n======================================" << endl;
  cout << "             PIN/UNPIN POST             " << endl;
  cout << "======================================" << endl;

  int id;
  cout << "Enter the post ID to pin/unpin: ";
  cin >> id;
  cin.ignore();

  for (int i = 0; i < posts.size(); i++) {
    if (posts[i].getId() == id) {
      if (posts[i].isPinned()) {
        posts[i].setPinned(false);
      } else {
        posts[i].setPinned(true);
      }
      cout << " Post " << id << (posts[i].isPinned() ? " pinned" : " unpinned") << endl;
      return;
    }
  }

  cout << " Post not found!" << endl;
  cout << "======================================" << endl;
}

//***********************************************************************************************************************************

int main() {
  Manage app;
  app.loginMenu();
  return 0;
}

//********************************************************************************************************************************************

/*

void Manage::createPost() {

  cout << "\n======================================" << endl;
  cout << "             CREATE POST              " << endl;
  cout << "======================================" << endl;

  string content;
  cout << "Enter your post content: ";
  getline(cin, content);

  string userName = currentUser->getUsername();

  Post newPost(content, userName);

  posts.push_back(newPost);

  currentUser->addPost(&posts.back());

  cout << "\n✅ Post created successfully!" << endl;
  cout << "======================================" << endl;
}

void Manage::viewOwnPosts() {
    cout << "\n======================================" << endl;
    cout << "             YOUR POSTS                " << endl;
    cout << "======================================" << endl;

    vector<Post*>& userPosts = currentUser->getPosts(); // Get reference to
the vector

    if (userPosts.empty()) {
        cout << " You have no posts yet! " << endl;
        return;
    }

    // Index-based loop
    for (int i = 0; i < userPosts.size(); i++) {
        userPosts[i]->display();  // Access post pointer by index and
dereference cout << "--------------------------------------" << endl; cout <<
endl;
    }
    cout << "======================================" << endl;
}

void Manage::likePost() {
    cout << "\n======================================" << endl;
    cout << "             LIKE POST                " << endl;
    cout << "======================================" << endl;
    int id;
    cout << "Enter the post ID to like: ";
    cin >> id;
    cin.ignore();

    // Index-based loop instead of range-based
    for (size_t i = 0; i < posts.size(); i++) {
        if (posts[i].getId() == id) {
            string userName = currentUser->getUsername();
            posts[i].like(userName);  // Access post by index
            cout << "\n✅ Post liked successfully!" << endl;
            return;
        }
    }
    cout << "❌ Post not found!" << endl;
    cout << "======================================" << endl;
}

*/