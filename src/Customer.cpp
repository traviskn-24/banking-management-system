#include "../include/Customer.h"
#include "../include/Utils.h"
#include <iostream>
#include <stdexcept>
using namespace std;

Customer::Customer()
    : locked(false), loginAttempts(0), active(true), account(nullptr) {}

Customer::Customer(const string& fn, const string& sn, const string& id, const string& ph, const string& em, const string& addr,
                   const string& d, const string& branch,
                   Account* acc, const string& plainPIN)
    : firstName(fn), surname(sn), idNumber(id), phone(ph),
      email(em), address(addr), dob(d), branchCode(branch),
      locked(false), loginAttempts(0), active(true), account(acc) {
    encryptedPIN = Utils::encrypt(plainPIN);
}

Customer::~Customer() {
    delete account;
}

bool Customer::authenticatePIN(const string& pin) {
    return (Utils::encrypt(pin) == encryptedPIN);
}

void Customer::incrementAttempts() {
    loginAttempts++;
    if (loginAttempts >= 3)
        locked = true;
}

void Customer::resetAttempts() {
    loginAttempts = 0;
    locked = false;
}

void Customer::changePIN(const string& oldPIN, const string& newPIN) {
    if (!authenticatePIN(oldPIN))
        throw runtime_error("Incorrect current PIN.");
    if (newPIN.length() != 5 || !Utils::isNumeric(newPIN))
        throw invalid_argument("New PIN must be exactly 5 digits.");
    encryptedPIN = Utils::encrypt(newPIN);
}

void Customer::display() const {
    Utils::printDivider();
    cout << "Account Number: " << getAccountNumber() << endl
              << "Name: " << firstName << " " << surname << endl
              << "ID Number: " << idNumber << endl
              << "Phone: " << phone << endl
              << "Email: " << email << endl
              << "Address: " << address << endl
              << "Date of Birth: " << dob << endl
              << "Branch: " << branchCode << endl
              << "Account Type: " << (account ? account->getTypeName() : "N/A") << endl
              << "Balance: " << Utils::formatCurrency(account ? account->getBalance() : 0) << endl
              << "Status: " << (locked ? "LOCKED" : (active ? "Active" : "Inactive")) << endl;
    Utils::printDivider();
}
