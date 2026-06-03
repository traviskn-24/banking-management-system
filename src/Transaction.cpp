#include "../include/Transaction.h"
#include "../include/Utils.h"
#include <iostream>
#include <iomanip>
using namespace std;

Transaction::Transaction()
    : amount(0), balanceBefore(0), balanceAfter(0) {
    txnID = Utils::generateTxnID();
    date  = Utils::getDate();
    time  = Utils::getTime();
}

Transaction::Transaction(const string& accNum, const string& type, double amt, double before, double after,
                         const string& teller, const string& target)
    : accountNumber(accNum), txnType(type), amount(amt),
      balanceBefore(before), balanceAfter(after),
      tellerID(teller), targetAccount(target) {

    txnID = Utils::generateTxnID();
    date  = Utils::getDate();
    time  = Utils::getTime();
    
}

void Transaction::display() const {
    cout << left
              << setw(18) << txnID
              << setw(12) << date
              << setw(10) << time
              << setw(14) << txnType
              << right << fixed << setprecision(2)
              << setw(12) << amount
              << setw(14) << balanceAfter;
    if (!targetAccount.empty())
        cout << "  -> " << targetAccount;
    cout << endl;
}
