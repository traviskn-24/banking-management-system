#ifndef BRANCH_H
#define BRANCH_H

#include <string>
using namespace std;

class Branch {
private:
    string code;
    string name;
    string address;
    string phone;
    string manager;
    bool active;

public:
    Branch();
    Branch(const string& code, const string& name, const string& address, const string& phone, const string& manager);

    string getCode() const { return code; }
    string getName() const { return name; }
    string getAddress() const { return address; }
    string getPhone() const { return phone; }
    string getManager() const { return manager; }
    bool isActive() const { return active; }

    void setCode(const string& c) { code = c; }
    void setName(const string& n) { name = n; }
    void setAddress(const string& a) { address = a; }
    void setPhone(const string& p) { phone = p; }
    void setManager(const string& m) { manager = m; }
    void setActive(bool a) { active = a; }

    void display() const;
};

#endif
