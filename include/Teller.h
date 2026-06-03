#ifndef TELLER_H
#define TELLER_H

#include <string>
using namespace std;

class Teller {
private:
    string id;
    string fullName;
    string encryptedPassword;
    string branchCode;
    bool active;

public:
    Teller();
    Teller(const string& id, const string& name, const string& pwd, const string& branch);

    bool authenticate(const string& pwd) const;

    string getID() const { return id; }
    string getFullName() const { return fullName; }
    string getBranchCode() const { return branchCode; }
    string getEncPwd() const { return encryptedPassword; }
    bool isActive() const { return active; }

    void setID(const string& i) { id = i; }
    void setFullName(const string& n) { fullName = n; }
    void setEncPwd(const string& p) { encryptedPassword = p; }
    void setBranchCode(const string& b) { branchCode = b; }
    void setActive(bool a) { active = a; }

    void display() const;
};

#endif
