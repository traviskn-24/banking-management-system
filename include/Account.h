#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <stdexcept>
using namespace std;

enum AccountType { SAVINGS = 0, CHEQUE = 1, FIXED_DEPOSIT = 2, STUDENT = 3 };

// Base account class
class Account {
protected:
    string accountNumber;
    string branchCode;
    double balance;
    double interestRate;
    AccountType type;
    string openDate;

public:
    Account();
    Account(const string& accNum, const string& branch, double initBalance, AccountType t);
    virtual ~Account() {}

    virtual double getMinDeposit() const = 0;
    virtual string getTypeName() const = 0;
    virtual void applyInterest();
    virtual bool withdraw(double amount);

    bool deposit(double amount);

    string getAccountNumber() const { return accountNumber; }
    string getBranchCode() const { return branchCode; }
    double getBalance() const { return balance; }
    double getInterestRate() const { return interestRate; }
    AccountType getType() const { return type; }
    string getOpenDate() const { return openDate; }

    void setBalance(double b) { balance = b; }
    void setAccountNumber(const string& n) { accountNumber = n; }
    void setBranchCode(const string& b) { branchCode = b; }
    void setOpenDate(const string& d) { openDate = d; }
    void setInterestRate(double r) { interestRate = r; }
};

// Savings account - 3.5% interest, min deposit R100
class SavingsAccount : public Account {
public:
    SavingsAccount();
    SavingsAccount(const string& accNum, const string& branch, double init);
    double getMinDeposit() const override { return 100.0; }
    string getTypeName() const override { return "Savings"; }
};

// Cheque account - 1% interest, min deposit R500, R1000 overdraft
class ChequeAccount : public Account {
private:
    double overdraftLimit;
public:
    ChequeAccount();
    ChequeAccount(const string& accNum, const string& branch, double init);
    double getMinDeposit() const override { return 500.0; }
    string getTypeName() const override { return "Cheque"; }
    bool withdraw(double amount) override;
    double getOverdraftLimit() const { return overdraftLimit; }
};

// Fixed deposit - 7% interest, min R1000, 12-month term (withdrawal restricted)
class FixedDepositAccount : public Account {
private:
    int termMonths;
public:
    FixedDepositAccount();
    FixedDepositAccount(const string& accNum, const string& branch, double init);
    double getMinDeposit() const override { return 1000.0; }
    string getTypeName() const override { return "Fixed Deposit"; }
    bool withdraw(double amount) override;
    int getTermMonths() const { return termMonths; }
};

// Student account - 2% interest, min R50, R5000/month withdrawal limit
class StudentAccount : public Account {
private:
    double monthlyWithdrawalLimit;
    double withdrawnThisMonth;
public:
    StudentAccount();
    StudentAccount(const string& accNum, const string& branch, double init);
    double getMinDeposit() const override { return 50.0; }
    string getTypeName() const override { return "Student"; }
    bool withdraw(double amount) override;
};

// Factory - creates the correct account type
Account* createAccount(AccountType type, const string& accNum, const string& branch, double initBalance);

string accountTypeName(int type);

#endif
