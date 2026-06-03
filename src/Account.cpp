#include "../include/Account.h"
#include "../include/Utils.h"
#include <iostream>
#include <stdexcept>
using namespace std;

// === Base Account ===
Account::Account() : balance(0), interestRate(0), type(SAVINGS) {}

Account::Account(const string& accNum, const string& branch, double initBalance, AccountType t): 
        accountNumber(accNum), branchCode(branch),
        balance(initBalance), type(t) {

            openDate = Utils::getDate();
            interestRate = 0;

}

bool Account::deposit(double amount) {

    if (amount <= 0)
        throw invalid_argument("Deposit amount must be positive.");
    
    balance += amount;
    return true;
}

bool Account::withdraw(double amount) {

    if (amount <= 0)
        throw invalid_argument("Withdrawal amount must be positive.");
    if (amount > balance)
        throw runtime_error("Insufficient funds.");

    balance -= amount;
    return true;
}

void Account::applyInterest() {

    double interest = balance * (interestRate / 100.0);
    balance += interest;

}

// === Savings Account ===
SavingsAccount::SavingsAccount() : Account() {
    
    type = SAVINGS;
    interestRate = 3.5;

}

SavingsAccount::SavingsAccount(const string& accNum, const string& branch, double init)
    : Account(accNum, branch, init, SAVINGS) {
    interestRate = 3.5;
}

// === Cheque Account ===
ChequeAccount::ChequeAccount() : Account(), overdraftLimit(1000.0) {
    
    type = CHEQUE;
    interestRate = 1.0;

}

ChequeAccount::ChequeAccount(const string& accNum, const string& branch, double init)
    : Account(accNum, branch, init, CHEQUE), overdraftLimit(1000.0) {
    interestRate = 1.0;
}

bool ChequeAccount::withdraw(double amount) {

    if (amount <= 0)
        throw invalid_argument("Withdrawal amount must be positive.");
    if (amount > balance + overdraftLimit)
        throw runtime_error("Exceeds overdraft limit of R1000.");
    
    balance -= amount;
    return true;
}

// === Fixed Deposit Account ===
FixedDepositAccount::FixedDepositAccount() : Account(), termMonths(12) {
    
    type = FIXED_DEPOSIT;
    interestRate = 7.0;

}

FixedDepositAccount::FixedDepositAccount(const string& accNum, const string& branch, double init)
    : Account(accNum, branch, init, FIXED_DEPOSIT), termMonths(12) {
    interestRate = 7.0;
}

// We comment out the name to avoid a warning from the compiler that says we are not using it and to make things clear, about what we're doing with Fixed Deposit accounts.
bool FixedDepositAccount::withdraw(double /*amount*/) {
    // The amount is left blank on purpose. This is because Fixed Deposit accounts do not let you take out money.
    throw runtime_error("Withdrawals not permitted on Fixed Deposit accounts before maturity.");
}

// === Student Account ===
StudentAccount::StudentAccount()
    : Account(), monthlyWithdrawalLimit(5000.0), withdrawnThisMonth(0) {
    
    type = STUDENT;
    interestRate = 2.0;

}

StudentAccount::StudentAccount(const string& accNum, const string& branch, double init)
    : Account(accNum, branch, init, STUDENT),
      monthlyWithdrawalLimit(5000.0), withdrawnThisMonth(0) {
    interestRate = 2.0;
}

bool StudentAccount::withdraw(double amount) {
    
    if (amount <= 0)
        throw invalid_argument("Withdrawal amount must be positive.");
    if (withdrawnThisMonth + amount > monthlyWithdrawalLimit)
        throw runtime_error("Monthly withdrawal limit of R5000 exceeded.");
    if (amount > balance)
        throw runtime_error("Insufficient funds.");
    
    balance -= amount;
    withdrawnThisMonth += amount;
    return true;
}

// === Factory ===
Account* createAccount(AccountType type, const string& accNum, const string& branch, double initBalance) {
    switch (type) {
        case SAVINGS:      
            return new SavingsAccount(accNum, branch, initBalance);
        case CHEQUE:
            return new ChequeAccount(accNum, branch, initBalance);
        case FIXED_DEPOSIT:
            return new FixedDepositAccount(accNum, branch, initBalance);
        case STUDENT: 
            return new StudentAccount(accNum, branch, initBalance);
        default:           
            return new SavingsAccount(accNum, branch, initBalance);
    }
}

string accountTypeName(int type) {
    switch (type) {
        case 0: 
            return "Savings";
        case 1: 
            return "Cheque";
        case 2: 
            return "Fixed Deposit";
        case 3: 
            return "Student";
        default: 
            return "Unknown";
    }
}
