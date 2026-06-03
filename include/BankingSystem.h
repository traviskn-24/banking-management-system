#ifndef BANKINGSYSTEM_H
#define BANKINGSYSTEM_H

#include <vector>
#include <string>
#include "Customer.h"
#include "Teller.h"
#include "Transaction.h"
#include "Branch.h"
using namespace std;

class BankingSystem {
private:
    vector<Customer*> customers;
    vector<Teller> tellers;
    vector<Transaction> transactions;
    vector<Branch> branches;
    int nextAccSeq;

    // Initialization
    void seedInitialData();
    void loadAllData();
    void saveAllData();

    // Authentication
    Teller* tellerLogin();
    Customer* customerLogin();

    // Teller menu and functions
    void tellerMenu(Teller& teller);
    void registerCustomer(const string& branchCode);
    void viewCustomerDetails();
    void tellerAssistTransaction(Teller& teller);
    void generateBranchReport(const string& branchCode);

    // Customer menu and functions
    void customerMenu(Customer& customer);
    void doDeposit(Customer& customer, const string& tellerID = "");
    void doWithdraw(Customer& customer, const string& tellerID = "");
    void doTransfer(Customer& customer, const string& tellerID = "");
    void viewStatement(const string& accNum);
    void changePIN(Customer& customer);

    // Branch operations
    void viewAllBranches();
    void viewBranchDetails();
    void interBranchComparison();

    // Advanced features
    void calculateInterest();
    void searchCustomer();

    // Reports
    void dailyTransactionReport();
    void customerAccountSummary();
    void branchPerformanceReport();
    void exportMenu();

    // Helpers
    Customer* findCustomerByAccount(const string& accNum);
    Customer* findCustomerByID(const string& idNum);
    Branch* findBranch(const string& code);
    void recordTransaction(const string& accNum, const string& type, double amount, double before, double after,
                           const string& tellerID = "", const string& target = "");
    void printReceipt(const Transaction& txn);
    string getInput(const string& prompt);
    double getAmount(const string& prompt);
    bool confirmAction(const string& msg);

public:
    BankingSystem();
    ~BankingSystem();
    void run();
};

#endif
