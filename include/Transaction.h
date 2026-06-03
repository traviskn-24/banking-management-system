#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
using namespace std;

enum TxnType { DEPOSIT, WITHDRAWAL, TRANSFER, STATEMENT };

class Transaction {
private:
    string txnID;
    string accountNumber;
    string txnType;
    double amount;
    double balanceBefore;
    double balanceAfter;
    string date;
    string time;
    string tellerID;
    string targetAccount;  // for transfers
    string description;

public:
    Transaction();
    Transaction(const string& accNum, const string& type, double amt, double before, double after,
                const string& teller = "", const string& target = "");

    string getTxnID() const { return txnID; }
    string getAccountNumber() const { return accountNumber; }
    string getTxnType() const { return txnType; }
    double getAmount() const { return amount; }
    double getBalanceBefore() const { return balanceBefore; }
    double getBalanceAfter() const { return balanceAfter; }
    string getDate() const { return date; }
    string getTime() const { return time; }
    string getTellerID() const { return tellerID; }
    string getTargetAccount() const { return targetAccount; }
    string getDescription() const { return description; }

    void setTxnID(const string& id) { txnID = id; }
    void setAccountNumber(const string& a) { accountNumber = a; }
    void setTxnType(const string& t) { txnType = t; }
    void setAmount(double a) { amount = a; }
    void setBalanceBefore(double b) { balanceBefore = b; }
    void setBalanceAfter(double a) { balanceAfter = a; }
    void setDate(const string& d) { date = d; }
    void setTime(const string& t) { time = t; }
    void setTellerID(const string& t) { tellerID = t; }
    void setTargetAccount(const string& a) { targetAccount = a; }
    void setDescription(const string& d) { description = d; }

    void display() const;
};

#endif
