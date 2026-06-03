#include "../include/FileHandler.h"
#include "../include/Records.h"
#include "../include/Utils.h"
#include <fstream>
#include <iostream>
#include <cstring>
#include <ctime>
using namespace std;

// Helper to safely copy string into a fixed char array
static void safeCopy(char* dest, const string& src, size_t destSize) {
    strncpy(dest, src.c_str(), destSize - 1);
    dest[destSize - 1] = '\0';
}

bool FileHandler::fileExists(const string& filename) {
    ifstream f(filename);
    return f.good();
}

// === Tellers ===
bool FileHandler::saveTellers(const vector<Teller>& tellers, const string& filename) {
    ofstream f(filename, ios::binary | ios::trunc);
    if (!f) return false;
    for (const auto& t : tellers) {
        TellerRecord rec;
        memset(&rec, 0, sizeof(rec));
        safeCopy(rec.id, t.getID(), sizeof(rec.id));
        safeCopy(rec.name, t.getFullName(), sizeof(rec.name));
        safeCopy(rec.encPwd, t.getEncPwd(), sizeof(rec.encPwd));
        safeCopy(rec.branchCode, t.getBranchCode(), sizeof(rec.branchCode));
        rec.active = t.isActive();
        f.write(reinterpret_cast<char*>(&rec), sizeof(rec));
    }
    return true;
}

bool FileHandler::loadTellers(vector<Teller>& tellers, const string& filename) {
    ifstream f(filename, ios::binary);
    if (!f) return false;
    TellerRecord rec;
    while (f.read(reinterpret_cast<char*>(&rec), sizeof(rec))) {
        Teller t;
        t.setID(rec.id);
        t.setFullName(rec.name);
        t.setEncPwd(rec.encPwd);
        t.setBranchCode(rec.branchCode);
        t.setActive(rec.active);
        tellers.push_back(t);
    }
    return true;
}

// === Customers ===
bool FileHandler::saveCustomers(const vector<Customer*>& customers, const string& filename) {
    ofstream f(filename, ios::binary | ios::trunc);
    if (!f) return false;
    for (const auto* c : customers) {
        CustomerRecord rec;
        memset(&rec, 0, sizeof(rec));
        safeCopy(rec.accNum, c->getAccountNumber(), sizeof(rec.accNum));
        safeCopy(rec.firstName, c->getFirstName(), sizeof(rec.firstName));
        safeCopy(rec.surname, c->getSurname(), sizeof(rec.surname));
        safeCopy(rec.idNum, c->getIDNumber(), sizeof(rec.idNum));
        safeCopy(rec.phone, c->getPhone(), sizeof(rec.phone));
        safeCopy(rec.email, c->getEmail(), sizeof(rec.email));
        safeCopy(rec.address, c->getAddress(), sizeof(rec.address));
        safeCopy(rec.dob, c->getDOB(), sizeof(rec.dob));
        safeCopy(rec.encPIN, c->getEncPIN(), sizeof(rec.encPIN));
        safeCopy(rec.branchCode, c->getBranchCode(), sizeof(rec.branchCode));

        if (c->getAccount()) {
            rec.accType = static_cast<int>(c->getAccount()->getType());
            rec.balance = c->getAccount()->getBalance();
            rec.interestRate = c->getAccount()->getInterestRate();
            safeCopy(rec.openDate, c->getAccount()->getOpenDate(), sizeof(rec.openDate));
        }
        rec.locked = c->isLocked();
        rec.loginAttempts = c->getLoginAttempts();
        rec.active = c->isActive();
        f.write(reinterpret_cast<char*>(&rec), sizeof(rec));
    }
    return true;
}

bool FileHandler::loadCustomers(vector<Customer*>& customers, const string& filename) {
    ifstream f(filename, ios::binary);
    if (!f) return false;
    CustomerRecord rec;
    while (f.read(reinterpret_cast<char*>(&rec), sizeof(rec))) {
        Account* acc = createAccount(static_cast<AccountType>(rec.accType),
                                     rec.accNum, rec.branchCode, rec.balance);
        acc->setInterestRate(rec.interestRate);
        acc->setOpenDate(rec.openDate);

        Customer* c = new Customer();
        c->setFirstName(rec.firstName);
        c->setSurname(rec.surname);
        c->setIDNumber(rec.idNum);
        c->setPhone(rec.phone);
        c->setEmail(rec.email);
        c->setAddress(rec.address);
        c->setDOB(rec.dob);
        c->setEncPIN(rec.encPIN);
        c->setBranchCode(rec.branchCode);
        c->setLocked(rec.locked);
        c->setLoginAttempts(rec.loginAttempts);
        c->setActive(rec.active);
        c->setAccount(acc);
        customers.push_back(c);
    }
    return true;
}

// === Transactions ===
bool FileHandler::saveTransactions(const vector<Transaction>& txns, const string& filename) {
    ofstream f(filename, ios::binary | ios::trunc);
    if (!f) return false;
    for (const auto& t : txns) {
        TxnRecord rec;
        memset(&rec, 0, sizeof(rec));
        safeCopy(rec.txnID, t.getTxnID(), sizeof(rec.txnID));
        safeCopy(rec.accNum, t.getAccountNumber(), sizeof(rec.accNum));
        safeCopy(rec.txnType, t.getTxnType(), sizeof(rec.txnType));
        safeCopy(rec.date, t.getDate(), sizeof(rec.date));
        safeCopy(rec.txnTime, t.getTime(), sizeof(rec.txnTime));
        safeCopy(rec.tellerID, t.getTellerID(), sizeof(rec.tellerID));
        safeCopy(rec.targetAcc, t.getTargetAccount(), sizeof(rec.targetAcc));
        safeCopy(rec.description, t.getDescription(), sizeof(rec.description));
        rec.amount = t.getAmount();
        rec.balBefore = t.getBalanceBefore();
        rec.balAfter = t.getBalanceAfter();
        f.write(reinterpret_cast<char*>(&rec), sizeof(rec));
    }
    return true;
}

bool FileHandler::loadTransactions(vector<Transaction>& txns, const string& filename) {
    ifstream f(filename, ios::binary);
    if (!f) return false;
    TxnRecord rec;
    while (f.read(reinterpret_cast<char*>(&rec), sizeof(rec))) {
        Transaction t;
        t.setTxnID(rec.txnID);
        t.setAccountNumber(rec.accNum);
        t.setTxnType(rec.txnType);
        t.setDate(rec.date);
        t.setTime(rec.txnTime);
        t.setTellerID(rec.tellerID);
        t.setTargetAccount(rec.targetAcc);
        t.setDescription(rec.description);
        t.setAmount(rec.amount);
        t.setBalanceBefore(rec.balBefore);
        t.setBalanceAfter(rec.balAfter);
        txns.push_back(t);
    }
    return true;
}

// === Branches ===
bool FileHandler::saveBranches(const vector<Branch>& branches, const string& filename) {
    ofstream f(filename, ios::binary | ios::trunc);
    if (!f) return false;
    for (const auto& b : branches) {
        BranchRecord rec;
        memset(&rec, 0, sizeof(rec));
        safeCopy(rec.code, b.getCode(), sizeof(rec.code));
        safeCopy(rec.name, b.getName(), sizeof(rec.name));
        safeCopy(rec.address, b.getAddress(), sizeof(rec.address));
        safeCopy(rec.phone, b.getPhone(), sizeof(rec.phone));
        safeCopy(rec.manager, b.getManager(), sizeof(rec.manager));
        rec.active = b.isActive();
        f.write(reinterpret_cast<char*>(&rec), sizeof(rec));
    }
    return true;
}

bool FileHandler::loadBranches(vector<Branch>& branches, const string& filename) {
    ifstream f(filename, ios::binary);
    if (!f) return false;
    BranchRecord rec;
    while (f.read(reinterpret_cast<char*>(&rec), sizeof(rec))) {
        Branch b;
        b.setCode(rec.code);
        b.setName(rec.name);
        b.setAddress(rec.address);
        b.setPhone(rec.phone);
        b.setManager(rec.manager);
        b.setActive(rec.active);
        branches.push_back(b);
    }
    return true;
}

// === Config / Sequence ===
bool FileHandler::saveConfig(const string& filename) {
    ofstream f(filename);
    if (!f) return false;
    f << "SYSTEM_NAME=Citadel Financial Multi-Branch System\n"
      << "VERSION=1.0\n"
      << "NEXT_ACC_SEQ=1\n"
      << "MAX_LOGIN_ATTEMPTS=3\n"
      << "INTEREST_RATE_SAVINGS=3.5\n"
      << "INTEREST_RATE_CHEQUE=1.0\n"
      << "INTEREST_RATE_FIXED=7.0\n"
      << "INTEREST_RATE_STUDENT=2.0\n";
    return true;
}

int FileHandler::loadNextSequence(const string& filename) {
    ifstream f(filename);
    if (!f) return 1;
    string line;
    while (getline(f, line)) {
        if (line.find("NEXT_ACC_SEQ=") == 0) {
            return stoi(line.substr(13));
        }
    }
    return 1;
}

bool FileHandler::saveNextSequence(int seq, const string& filename) {
    // Read all lines, update the sequence line, write back
    ifstream fin(filename);
    string content, line;
    while (getline(fin, line)) {
        if (line.find("NEXT_ACC_SEQ=") == 0)
            content += "NEXT_ACC_SEQ=" + to_string(seq) + "\n";
        else
            content += line + "\n";
    }
    fin.close();
    ofstream fout(filename);
    if (!fout) return false;
    fout << content;
    return true;
}

// === CSV Export ===
bool FileHandler::exportCustomersCSV(const vector<Customer*>& customers) {
    ofstream f("customers_export.csv");
    if (!f) return false;
    f << "AccountNumber,FirstName,Surname,IDNumber,Phone,Email,Branch,AccountType,Balance,Status\n";
    for (const auto* c : customers) {
        f << c->getAccountNumber() << ","
          << c->getFirstName() << ","
          << c->getSurname() << ","
          << c->getIDNumber() << ","
          << c->getPhone() << ","
          << c->getEmail() << ","
          << c->getBranchCode() << ","
          << (c->getAccount() ? c->getAccount()->getTypeName() : "") << ","
          << (c->getAccount() ? c->getAccount()->getBalance() : 0) << ","
          << (c->isActive() ? "Active" : "Inactive") << endl;
    }
    cout << "Customers exported to customers_export.csv\n";
    return true;
}

bool FileHandler::exportTransactionsCSV(const vector<Transaction>& txns) {
    ofstream f("transactions_export.csv");
    if (!f) return false;
    f << "TxnID,AccountNumber,Type,Amount,BalanceBefore,BalanceAfter,Date,Time,TellerID\n";
    for (const auto& t : txns) {
        f << t.getTxnID() << ","
          << t.getAccountNumber() << ","
          << t.getTxnType() << ","
          << t.getAmount() << ","
          << t.getBalanceBefore() << ","
          << t.getBalanceAfter() << ","
          << t.getDate() << ","
          << t.getTime() << ","
          << t.getTellerID() << endl;
    }
    cout << "Transactions exported to transactions_export.csv\n";
    return true;
}

// === Backup ===
bool FileHandler::backupData() {
    time_t now = time(nullptr);
    char ts[20];
    strftime(ts, sizeof(ts), "%Y%m%d_%H%M%S", localtime(&now));
    string suffix = string("_backup_") + ts;

    auto copyFile = [](const string& src, const string& dst) {
        ifstream in(src, ios::binary);
        ofstream out(dst, ios::binary);
        if (!in || !out) return false;
        out << in.rdbuf();
        return true;
    };

    bool ok = true;
    ok &= copyFile("customers.dat", "customers.dat" + suffix);
    ok &= copyFile("transactions.dat", "transactions.dat" + suffix);
    ok &= copyFile("branches.dat", "branches.dat" + suffix);
    ok &= copyFile("tellers.dat", "tellers.dat" + suffix);
    if (ok) cout << "Backup created with suffix: " << suffix << endl;
    return ok;
}
