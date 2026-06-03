#include "../include/Teller.h"
#include "../include/Utils.h"
#include <iostream>
using namespace std;

Teller::Teller() : active(true) {}

Teller::Teller(const string& i, const string& n, const string& pwd, const string& branch)
      : id(i), fullName(n), branchCode(branch), active(true) {
    encryptedPassword = Utils::encrypt(pwd);
}

bool Teller::authenticate(const string& pwd) const {
    return (Utils::encrypt(pwd) == encryptedPassword);
}

void Teller::display() const {
    Utils::printDivider();
    cout << "Teller ID: " << id << endl
              << "Name: " << fullName << endl
              << "Branch: " << branchCode << endl
              << "Status: " << (active ? "Active" : "Inactive") << endl;
    Utils::printDivider();
}
