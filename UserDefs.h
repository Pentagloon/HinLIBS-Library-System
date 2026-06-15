#ifndef USERDEFS_H
#define USERDEFS_H
#include <string>
#include <iostream>
#include <memory>
#include <vector>
#include <algorithm> 
#include "ObjectDefs.h"
#include "Loan.h"
using namespace std;

class Patron {
  private:
    int patronId;

    string username;
    string password;
    string name;
    string email;
    string phoneNumber;
    vector<Loan*> activeLoans;

    //Holds
    
    

  public:
  Patron(int id, const string& username, const string& password, 
    const string& name, const string& email, const string& phoneNumber) 
    : patronId(id),
      username(username),
      password(password),
      name(name),
      email(email),
      phoneNumber(phoneNumber) {}


    string getUsername() const {return username;}
    int getPatronId() const {return patronId;}
    // derive from the vector instead of tracking a separate int
    int getActiveLoanCount() const { 
        return static_cast<int>(activeLoans.size()); 
    }
    // pointer to an existing loan
    void addActiveLoan(Loan* loan) { if (!loan) return; activeLoans.push_back(loan); }
    void removeActiveLoan(int itemID) {
        auto it = std::remove_if(
            activeLoans.begin(), activeLoans.end(),
            [itemID](Loan* loan) { return loan->getItemId() == itemID; }
        );
        activeLoans.erase(it, activeLoans.end());
    }
    bool validateLogin(string p){ return p==password;}
    void printPatron(ostream& os) const {
      os << " ID: " << patronId << "\n Username: " << username << "\n Password: " << password << "\n Name: " << name
        << "\n Email: " << email << "\n phoneNumber: " << phoneNumber;
    }

    vector<Loan*>& getLoans() { return activeLoans; }
    const vector<Loan*>& getLoans() const { return activeLoans; } // const version
    
};




class Librarian {
private:
  int LibId; //make this more meaningful (tie it to the fake "authentication" for the session maybe)

  string username;
  string password;




public:
  Librarian(int id, const string& username, const string& password) : LibId(id), username(username), password(password){}
      bool validateLogin(string p){ return p==password;}
      string getUsername() const {return username;}
      int getLibId() const {return LibId;}
};

class SysAdm {
private:
  int SysAdmId; //make this more meaningful (tie it to the fake "authentication" for the session maybe)

  string username;
  string password;

public:

  SysAdm(int id, const string& username, const string& password) : SysAdmId(id), username(username), password(password){}
    bool validateLogin(string p){ return p==password;}
    string getUsername() const {return username;}
};

#endif
