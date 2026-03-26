#include <iostream>
#include <string>

using namespace std;

class IDatabase
{
public:
  virtual void query() = 0;
  virtual ~IDatabase() {}
};

class RealDatabase : public IDatabase
{
public:
  RealDatabase()
  {
    cout << "[DB] Connecting to database..." << endl;
  }

  void query() override {}
};

class DatabaseProxy : public IDatabase
{
private:
  RealDatabase *realDb;
  string password;
  string correctPassword = "admin";

public:
  DatabaseProxy(string pass)
  {
    password = pass;
    realDb = nullptr;
  }
  ~DatabaseProxy()
  {
    delete realDb;
  }
  void query() override
  {
    if (password == correctPassword)
    {
      if (realDb == nullptr)
      {
        cout << "[Proxy] Password is correct. Creating database object." << endl;
        realDb = new RealDatabase();
      }
      realDb->query();
    }
    else
    {
      cout << "[Proxy] Access denied! Wrong password." << endl;
    }
  }
};

int main()
{
  cout << "Attempt #1 with wrong password:" << endl;
  IDatabase *db1 = new DatabaseProxy("qwerty");
  db1->query();
  delete db1;
  cout << "\n-------------------------\n"
       << endl;
  cout << "Attempt #2 with correct password:" << endl;
  IDatabase *db2 = new DatabaseProxy("admin");
  db2->query();
  delete db2;
}