#include "../include/BankingSystem.h"
#include "../include/FileHandler.h"
#include "../include/Utils.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <algorithm>
using namespace std;

// === Customer Menu ===
void BankingSystem::customerMenu(Customer& customer) {
    int choice = 0;
    do {
        Utils::printHeader("CUSTOMER MENU");
        cout << "  Account: " << customer.getAccountNumber()
                  << "  |  Balance: " << Utils::formatCurrency(
                       customer.getAccount() ? customer.getAccount()->getBalance() : 0) << "\n\n"
                  << "  1. View Account Balance\n"
                  << "  2. Deposit\n"
                  << "  3. Withdrawal\n"
                  << "  4. Fund Transfer\n"
                  << "  5. View Account Statement\n"
                  << "  6. Change PIN\n"
                  << "  0. Logout\n\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "\nCurrent Balance: "
                          << Utils::formatCurrency(customer.getAccount()->getBalance()) << "\n\n";
                break;
            case 2: doDeposit(customer);    saveAllData(); break;
            case 3: doWithdraw(customer);   saveAllData(); break;
            case 4: doTransfer(customer);   saveAllData(); break;
            case 5: viewStatement(customer.getAccountNumber()); break;
            case 6: changePIN(customer);    saveAllData(); break;
            case 0: cout << "Logging out. Goodbye!\n"; break;
            default: cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

// === Deposit ===
void BankingSystem::doDeposit(Customer& customer, const string& tellerID) {
    Utils::printHeader("DEPOSIT");
    try {
        double amount;
        cout << "Deposit amount: R ";
        cin >> amount;

        double before = customer.getAccount()->getBalance();
        customer.getAccount()->deposit(amount);
        double after = customer.getAccount()->getBalance();

        recordTransaction(customer.getAccountNumber(), "DEPOSIT",
                          amount, before, after, tellerID);
        Transaction receipt(customer.getAccountNumber(), "DEPOSIT",
                            amount, before, after, tellerID);
        printReceipt(receipt);

    } catch (const exception& e) {
        cout << "Deposit failed: " << e.what() << endl;
    }
}

// === Withdrawal ===
void BankingSystem::doWithdraw(Customer& customer, const string& tellerID) {
    Utils::printHeader("WITHDRAWAL");
    try {
        double amount;
        cout << "Withdrawal amount: R ";
        cin >> amount;

        double before = customer.getAccount()->getBalance();
        customer.getAccount()->withdraw(amount);
        double after = customer.getAccount()->getBalance();

        recordTransaction(customer.getAccountNumber(), "WITHDRAWAL",
                          amount, before, after, tellerID);
        Transaction receipt(customer.getAccountNumber(), "WITHDRAWAL",
                            amount, before, after, tellerID);
        printReceipt(receipt);

    } catch (const exception& e) {
        cout << "Withdrawal failed: " << e.what() << endl;
    }
}

// === Fund Transfer ===
void BankingSystem::doTransfer(Customer& customer, const string& tellerID) {
    Utils::printHeader("FUND TRANSFER");
    try {
        string targetAcc;
        double amount;

        cout << "Destination Account: "; cin >> targetAcc;
        Customer* target = findCustomerByAccount(targetAcc);
        if (!target) throw runtime_error("Destination account not found.");
        if (targetAcc == customer.getAccountNumber())
            throw runtime_error("Cannot transfer to the same account.");

        cout << "Confirm transfer to: " << target->getFullName() << " [" << targetAcc << "]\n";
        cout << "Amount: R "; cin >> amount;

        if (!confirmAction("Confirm transfer of " + Utils::formatCurrency(amount) + "?")) {
            cout << "Transfer cancelled.\n"; return;
        }

        double srcBefore  = customer.getAccount()->getBalance();
        double destBefore = target->getAccount()->getBalance();

        customer.getAccount()->withdraw(amount);
        target->getAccount()->deposit(amount);

        recordTransaction(customer.getAccountNumber(), "TRANSFER OUT",
                          amount, srcBefore, customer.getAccount()->getBalance(),
                          tellerID, targetAcc);
        recordTransaction(targetAcc, "TRANSFER IN",
                          amount, destBefore, target->getAccount()->getBalance(),
                          tellerID, customer.getAccountNumber());

        Transaction receipt(customer.getAccountNumber(), "TRANSFER OUT",
                            amount, srcBefore, customer.getAccount()->getBalance(),
                            tellerID, targetAcc);
        printReceipt(receipt);

    } catch (const exception& e) {
        cout << "Transfer failed: " << e.what() << endl;
    }
}

// === Account Statement ===
void BankingSystem::viewStatement(const string& accNum) {
    Utils::printHeader("ACCOUNT STATEMENT - " + accNum);

    Customer* c = findCustomerByAccount(accNum);
    if (c) {
        cout << "Name: " << c->getFullName() << endl
                  << "Branch: " << c->getBranchCode() << endl;
    }

    cout << left
              << setw(18) << "TxnID"
              << setw(12) << "Date"
              << setw(10) << "Time"
              << setw(14) << "Type"
              << right
              << setw(12) << "Amount"
              << setw(14) << "Balance"
              << endl;
    Utils::printDivider();

    bool found = false;
    for (const auto& t : transactions) {
        if (t.getAccountNumber() == accNum) {
            t.display();
            found = true;
        }
    }
    if (!found) cout << "No transactions found for this account.\n";
    Utils::printDivider();
}

// === Change PIN ===
void BankingSystem::changePIN(Customer& customer) {
    Utils::printHeader("CHANGE PIN");
    try {
        string oldPIN, newPIN, confirmPIN;
        cout << "Current PIN : "; cin >> oldPIN;
        cout << "New PIN : "; cin >> newPIN;
        cout << "Confirm PIN : "; cin >> confirmPIN;

        if (newPIN != confirmPIN)
            throw runtime_error("PINs do not match.");
        if (!Utils::isNumeric(newPIN) || newPIN.length() != 5)
            throw invalid_argument("PIN must be exactly 5 digits.");

        customer.changePIN(oldPIN, newPIN);
        cout << "PIN changed successfully." << endl;

    } catch (const exception& e) {
        cout << "PIN change failed: " << e.what() << endl;
    }
}

// === Customer Search ===
void BankingSystem::searchCustomer() {
    cout << "  Search by: " << endl;
    cout << "  1. Account Number\n" 
         << "  2. SA ID Number\n"
         << "  3. Name\n"
         << "Choice: ";
    int ch; cin >> ch;

    string term;
    cout << "Enter search term: "; cin >> term;
    term = Utils::toUpper(term);

    bool found = false;
    for (const auto* c : customers) {
        bool match = false;
        switch (ch) {
            case 1: 
                match = (Utils::toUpper(c->getAccountNumber()) == term); break;
            case 2: 
                match = (c->getIDNumber() == term); break;
            case 3: 
                match = (Utils::toUpper(c->getFullName()).find(term) != string::npos); break;
        }

        if (match) { c->display(); found = true; }
    }
    if (!found) cout << "No customer found matching: " << term << endl;
}

// === Daily Transaction Report ===
void BankingSystem::dailyTransactionReport() {
    string date = Utils::getDate();
    Utils::printHeader("DAILY TRANSACTION REPORT - " + date);

    double totalDeposits = 0, totalWithdrawals = 0, totalTransfers = 0;
    int count = 0;

    cout << left << setw(25) << "TxnID"
              << setw(12) << "Date"
              << setw(16) << "Type"
              << right << setw(14) << "Amount" << endl;
    Utils::printDivider();

    for (const auto& t : transactions) {
        if (t.getDate() == date) {
            cout << left << setw(25) << t.getTxnID()
                 << setw(12) << t.getDate()
                 << setw(16) << t.getTxnType()
                 << right << setw(12) << Utils::formatCurrency(t.getAmount()) << endl;
            count++;
            if (t.getTxnType() == "DEPOSIT") totalDeposits    += t.getAmount();
            else if (t.getTxnType() == "WITHDRAWAL") totalWithdrawals += t.getAmount();
            else if (t.getTxnType() == "TRANSFER OUT") totalTransfers += t.getAmount();
        }
    }
    Utils::printDivider();
    cout << "Total Transactions: " << count << endl
              << "Total Deposits: " << Utils::formatCurrency(totalDeposits) << endl
              << "Total Withdrawals: " << Utils::formatCurrency(totalWithdrawals) << endl
              << "Total Transfers Out: " << Utils::formatCurrency(totalTransfers) << endl;
    Utils::printDivider();
}

// === Customer Account Summary ===
void BankingSystem::customerAccountSummary() {
    Utils::printHeader("CUSTOMER ACCOUNT SUMMARY");
    cout << left
              << setw(22) << "Account Number"
              << setw(30) << "Name"
              << setw(16) << "Type"
              << setw(10) << "Branch"
              << right << setw(14) << "Balance" << endl;
    Utils::printDivider();
    for (const auto* c : customers) {
        if (!c->isActive()) continue;
        cout << left
                  << setw(22) << c->getAccountNumber()
                  << setw(30) << c->getFullName()
                  << setw(16) << (c->getAccount() ? c->getAccount()->getTypeName() : "")
                  << setw(10) << c->getBranchCode()
                  << right << setw(14)
                  << Utils::formatCurrency(c->getAccount() ? c->getAccount()->getBalance() : 0) << endl;
    }
    Utils::printDivider();
}

// === Branch Performance Report ===
void BankingSystem::branchPerformanceReport() {
    Utils::printHeader("BRANCH PERFORMANCE REPORT");
    for (const auto& b : branches) {
        generateBranchReport(b.getCode());
        cout << endl;
    }
}
