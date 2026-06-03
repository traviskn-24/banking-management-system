#include "../include/BankingSystem.h"
#include "../include/FileHandler.h"
#include "../include/Utils.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <fstream>
using namespace std;

BankingSystem::BankingSystem() : nextAccSeq(1) {
    loadAllData();
}

BankingSystem::~BankingSystem() {
    saveAllData();
    for (auto* c : customers) delete c;
}

// Seeds default branches, tellers and config if files don't exist
void BankingSystem::seedInitialData() {
    branches.push_back(Branch("JHB", "Johannesburg Central",
        "100 Commissioner St, Johannesburg, 2001", "0117890001", "Sarah Dlamini"));
    branches.push_back(Branch("CPT", "Cape Town City Bowl",
        "10 Adderley St, Cape Town, 8001", "0214560002", "Michael van der Merwe"));
    branches.push_back(Branch("DBN", "Durban Beachfront",
        "45 Marine Parade, Durban, 4001", "0312340003", "Priya Naidoo"));
    FileHandler::saveBranches(branches);

    // Default tellers: password stored encrypted
    tellers.push_back(Teller("T001", "Thabo Mokoena",  "teller123", "JHB"));
    tellers.push_back(Teller("T002", "Lisa Botha",     "teller456", "CPT"));
    tellers.push_back(Teller("T003", "Raj Pillay",     "teller789", "DBN"));
    tellers.push_back(Teller("ADMIN","Admin User",     "admin123",  "JHB"));
    FileHandler::saveTellers(tellers);
    FileHandler::saveConfig();
}

void BankingSystem::loadAllData() {
    // Seed if tellers file is missing or empty (first run)
    bool needsSeed = !FileHandler::fileExists("tellers.dat");
    if (!needsSeed) {
        ifstream f("tellers.dat", ios::binary | ios::ate);
        needsSeed = (f.tellg() == 0);
    }
    if (needsSeed) {
        seedInitialData();
        nextAccSeq = 1;
        return;
    }
    nextAccSeq = FileHandler::loadNextSequence();
    FileHandler::loadBranches(branches);
    FileHandler::loadTellers(tellers);
    FileHandler::loadCustomers(customers);
    FileHandler::loadTransactions(transactions);
}

void BankingSystem::saveAllData() {
    FileHandler::saveNextSequence(nextAccSeq);
    FileHandler::saveBranches(branches);
    FileHandler::saveTellers(tellers);
    FileHandler::saveCustomers(customers);
    FileHandler::saveTransactions(transactions);
}

// === Helper Input Methods ===
string BankingSystem::getInput(const string& prompt) {
    cout << prompt;
    string input;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, input);
    return input;
}

double BankingSystem::getAmount(const string& prompt) {
    double amount = 0;
    cout << prompt;
    while (!(cin >> amount) || amount <= 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid amount. " << prompt;
    }
    return amount;
}

bool BankingSystem::confirmAction(const string& msg) {
    string resp;
    cout << msg << " (y/n): ";
    cin >> resp;
    return (resp == "y" || resp == "Y");
}

Customer* BankingSystem::findCustomerByAccount(const string& accNum) {
    for (auto* c : customers)
        if (c->getAccountNumber() == accNum && c->isActive())
            return c;
    return nullptr;
}

Customer* BankingSystem::findCustomerByID(const string& idNum) {
    for (auto* c : customers)
        if (c->getIDNumber() == idNum && c->isActive())
            return c;
    return nullptr;
}

Branch* BankingSystem::findBranch(const string& code) {
    for (auto& b : branches)
        if (b.getCode() == code)
            return &b;
    return nullptr;
}

void BankingSystem::recordTransaction(const string& accNum, const string& type, double amount, double before, double after,
                                      const string& tellerID, const string& target) {
    Transaction txn(accNum, type, amount, before, after, tellerID, target);
    transactions.push_back(txn);
}

void BankingSystem::printReceipt(const Transaction& txn) {
    Utils::printDivider();
    cout << "             TRANSACTION RECEIPT\n";
    Utils::printDivider();
    cout << "Transaction ID: " << txn.getTxnID() << endl
              << "Account: " << txn.getAccountNumber() << endl
              << "Type: " << txn.getTxnType() << endl
              << "Amount: " << Utils::formatCurrency(txn.getAmount()) << endl
              << "Balance Before: " << Utils::formatCurrency(txn.getBalanceBefore()) << endl
              << "Balance After: " << Utils::formatCurrency(txn.getBalanceAfter())  << endl
              << "Date: " << txn.getDate() << " " << txn.getTime() << endl;
    if (!txn.getTargetAccount().empty())
        cout << "Transferred To : " << txn.getTargetAccount() << endl;
    Utils::printDivider();
}

// === Teller Login ===
Teller* BankingSystem::tellerLogin() {
    Utils::printHeader("TELLER LOGIN");
    string id, pwd;
    cout << "Teller ID: "; cin >> id;
    cout << "Password: "; cin >> pwd;

    for (auto& t : tellers) {
        if (t.getID() == id && t.isActive() && t.authenticate(pwd)) {
            cout << "\nWelcome, " << t.getFullName()
                      << " [Branch: " << t.getBranchCode() << "]\n\n";
            return &t;
        }
    }
    cout << "Invalid credentials. Access denied.\n";
    return nullptr;
}

// === Customer Login ===
Customer* BankingSystem::customerLogin() {
    Utils::printHeader("CUSTOMER LOGIN");
    string accNum, pin;
    cout << "Account Number: "; cin >> accNum;
    cout << "PIN: "; cin >> pin;

    Customer* c = findCustomerByAccount(accNum);
    if (!c) {
        cout << "Account not found.\n";
        return nullptr;
    }
    if (c->isLocked()) {
        cout << "Account is locked. Please visit your branch.\n";
        return nullptr;
    }
    if (!c->authenticatePIN(pin)) {
        c->incrementAttempts();
        int remaining = 3 - c->getLoginAttempts();
        if (c->isLocked()) {
            cout << "Too many failed attempts. Account is now LOCKED.\n";
            saveAllData();
        } else {
            cout << "Incorrect PIN. " << remaining << " attempt(s) remaining.\n";
        }
        return nullptr;
    }
    c->resetAttempts();
    cout << "\nWelcome, " << c->getFullName() << "!\n\n";
    return c;
}

// === Main Run Loop ===
void BankingSystem::run() {
    int choice = 0;
    do {
        Utils::printHeader("CITADEL FINANCIAL - MULTI-BRANCH SYSTEM");
        cout << "1. Teller Login\n"
                  << "2. Customer Login\n"
                  << "cd0. Exit\n\n"
                  << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                Teller* t = tellerLogin();
                if (t) tellerMenu(*t);
                break;
            }
            case 2: {
                Customer* c = customerLogin();
                if (c) customerMenu(*c);
                break;
            }
            case 0:
                cout << "\nThank you for using Citadel Financial. Goodbye.\n";
                break;
            default:
                cout << "Invalid option.\n";
        }
    } while (choice != 0);
}
