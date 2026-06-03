#include "../include/Branch.h"
#include "../include/Utils.h"
#include <iostream>
#include <iomanip>
using namespace std;

Branch::Branch() : active(true) {}

Branch::Branch(const string& c, const string& n, const string& a, const string& p, const string& m)
      : code(c), name(n), address(a), phone(p), manager(m), active(true) {}

void Branch::display() const {
    Utils::printDivider();
    cout << "Branch Code: " << code << endl
              << "Branch Name: " << name << endl
              << "Address: " << address << endl
              << "Phone: " << phone   << endl
              << "Manager: " << manager << endl
              << "Status: " << (active ? "Active" : "Inactive") << endl;
    Utils::printDivider();
}
