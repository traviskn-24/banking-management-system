#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include "Account.h"
using namespace std;

class Customer {
private:
    string firstName;
    string surname;
    string idNumber;
    string phone;
    string email;
    string address;
    string dob;
    string encryptedPIN;
    string branchCode;
    bool locked;
    int loginAttempts;
    bool active;
    Account* account;

public:
    Customer();
    Customer(const string& firstName, const string& surname, const string& idNum, const string& phone, const string& email, const string& address,
             const string& dob, const string& branch,
             Account* acc, const string& plainPIN);
    ~Customer();

    bool authenticatePIN(const string& pin);
    void incrementAttempts();
    void resetAttempts();

    string getFirstName() const { return firstName; }
    string getSurname() const { return surname; }
    string getFullName() const { return firstName + " " + surname; }
    string getIDNumber() const { return idNumber; }
    string getPhone() const { return phone; }
    string getEmail() const { return email; }
    string getAddress() const { return address; }
    string getDOB() const { return dob; }
    string getEncPIN() const { return encryptedPIN; }
    string getBranchCode() const { return branchCode; }
    string getAccountNumber() const { return account ? account->getAccountNumber() : ""; }
    bool isLocked() const { return locked; }
    int getLoginAttempts() const { return loginAttempts; }
    bool isActive() const { return active; }
    Account* getAccount() const { return account; }

    void setFirstName(const string& n) { firstName = n; }
    void setSurname(const string& s) { surname = s; }
    void setIDNumber(const string& id) { idNumber = id; }
    void setPhone(const string& p) { phone = p; }
    void setEmail(const string& e) { email = e; }
    void setAddress(const string& a) { address = a; }
    void setDOB(const string& d) { dob = d; }
    void setEncPIN(const string& p) { encryptedPIN = p; }
    void setBranchCode(const string& b) { branchCode = b; }
    void setLocked(bool l) { locked = l; }
    void setLoginAttempts(int a) { loginAttempts = a; }
    void setActive(bool a) { active = a; }
    void setAccount(Account* a) { account = a; }

    void changePIN(const string& oldPIN, const string& newPIN);
    void display() const;
};

#endif
