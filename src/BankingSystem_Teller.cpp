#include "../include/BankingSystem.h"
#include "../include/FileHandler.h"
#include "../include/Utils.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <stdexcept>
using namespace std;

// === Teller Menu ===
void BankingSystem::tellerMenu(Teller& teller) {
    int choice = 0;
    bool isAdmin = (teller.getID() == "ADMIN");


    do {
        Utils::printHeader("TELLER MENU - " + teller.getBranchCode());
        cout << "  1. Register New Customer\n"
                  << "  2. View Customer Details\n"
                  << "  3. Process Transaction\n"
                  << "  4. Generate Branch Report\n"
                  << "  5. View All Branches\n"
                  << "  6. Branch Comparison\n";
        if (isAdmin) {
            cout << "  7. Calculate Interest (All Accounts)\n"
                      << "  8. Daily Transaction Report\n"
                      << "  9. Export Data to CSV\n"
                      << " 10. Backup Data\n";
        }
        cout << "  0. Logout\n\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1: 
                registerCustomer(teller.getBranchCode());     
                break;
            case 2: 
                viewCustomerDetails();                        
                break;
            case 3: 
                tellerAssistTransaction(teller);              
                break;
            case 4: 
                generateBranchReport(teller.getBranchCode()); 
                break;
            case 5: 
                viewAllBranches();                            
                break;
            case 6: 
                interBranchComparison();                      
                break;
            case 7: 
                if (isAdmin) calculateInterest();             
                break;
            case 8: 
                if (isAdmin) dailyTransactionReport();        
                break;
            case 9: 
                if (isAdmin) exportMenu();                    
                break;
            case 10: 
                if (isAdmin) FileHandler::backupData();      
                break;
            case 0: 
                cout << "Logging out...\n";                   
                break;
            default: 
                cout << "Invalid option.\n";
        }
        if (choice != 0) saveAllData();
    } while (choice != 0);
}

// === Register New Customer ===
void BankingSystem::registerCustomer(const string& branchCode) {
    Utils::printHeader("REGISTER NEW CUSTOMER");

    string firstName, surname, idNum, phone, email, address, dob;
    int accTypeInt;
    double initDeposit;

    try {
        // Input - cin.ignore needed because of previous cin >> calls
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "First Name: "; getline(cin, firstName);
        cout << "Surname: "; getline(cin, surname);

        // Validate SA ID
        do {
            cout << "SA ID Number: "; getline(cin, idNum);
            if (!Utils::validateSAID(idNum))
                cout << "Invalid SA ID. Must be 13 digits (Luhn-valid).\n";
        } while (!Utils::validateSAID(idNum));

        // Check duplicate ID
        if (findCustomerByID(idNum)) {
            cout << "A customer with this ID already exists.\n";
            return;
        }

        do {
            cout << "Contact Number: "; getline(cin, phone);
            if (!Utils::validatePhone(phone))
                cout << "Must be 10 digits.\n";
        } while (!Utils::validatePhone(phone));

        do {
            cout << "Email Address: "; getline(cin, email);
            if (!Utils::validateEmail(email))
                cout << "Invalid email format.\n";
        } while (!Utils::validateEmail(email));

        cout << "Physical Address: "; getline(cin, address);

        cout << "Date of Birth (DD/MM/YYYY): "; getline(cin, dob);

        cout << "Account Type:\n"
                  << "  1. Savings (min R100)\n"
                  << "  2. Cheque  (min R500)\n"
                  << "  3. Fixed Deposit (min R1000)\n"
                  << "  4. Student (min R50)\n"
                  << "Choice: ";
        cin >> accTypeInt;
        accTypeInt--; // 0 - indexed

        if (accTypeInt < 0 || accTypeInt > 3)
            throw invalid_argument("Invalid account type selected.");

        AccountType accType = static_cast<AccountType>(accTypeInt);

        // Create temp account just to get minimum deposit
        Account* tempAcc = createAccount(accType, "", branchCode, 0);
        double minDeposit = tempAcc->getMinDeposit();
        delete tempAcc;

        cout << "Initial Deposit (min " << Utils::formatCurrency(minDeposit) << "): R ";
        cin >> initDeposit;

        if (initDeposit < minDeposit)
            throw runtime_error("Initial deposit below minimum for this account type.");

        // Generate account number and PIN
        string accNum = Utils::generateAccountNumber(branchCode, nextAccSeq++);
        string pin    = Utils::generatePIN();

        Account* acc = createAccount(accType, accNum, branchCode, initDeposit);
        Customer* c  = new Customer(firstName, surname, idNum, phone, email,
                                    address, dob, branchCode, acc, pin);
        customers.push_back(c);

        // Record opening deposit as a transaction
        recordTransaction(accNum, "DEPOSIT", initDeposit, 0, initDeposit, "TELLER");

        Utils::printDivider();
        cout << "Account registered successfully!\n";
        cout << "Account Number : " << accNum << endl;
        cout << "Account Type   : " << acc->getTypeName() << endl;
        cout << "Initial Balance: " << Utils::formatCurrency(initDeposit) << endl;
        cout << "Generated PIN  : " << pin << "  (Display once - give to customer)\n";
        Utils::printDivider();

    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
}

// === View Customer Details ===
void BankingSystem::viewCustomerDetails() {
    Utils::printHeader("VIEW CUSTOMER DETAILS");
    searchCustomer();
}

// === Teller Assist Transaction ===
void BankingSystem::tellerAssistTransaction(Teller& teller) {
    Utils::printHeader("TELLER-ASSISTED TRANSACTION");
    string accNum;
    cout << "Customer Account Number: "; cin >> accNum;

    Customer* c = findCustomerByAccount(accNum);
    if (!c) { cout << "Account not found.\n"; return; }
    if (c->isLocked()) { cout << "Account is locked.\n"; return; }

    // Verify customer PIN
    string pin;
    cout << "Customer PIN: "; cin >> pin;
    if (!c->authenticatePIN(pin)) {
        cout << "PIN verification failed.\n";
        c->incrementAttempts();
        return;
    }

    int choice;
    cout << "\n  1. Deposit\n  2. Withdrawal\n  3. Transfer\n  4. View Statement\n  0. Cancel\n"
              << "Choice: ";
    cin >> choice;

    switch (choice) {
        case 1: 
            doDeposit(*c, teller.getID());  
            break;
        case 2: 
            doWithdraw(*c, teller.getID()); 
            break;
        case 3: 
            doTransfer(*c, teller.getID()); 
            break;
        case 4: 
            viewStatement(accNum);           
            break;
        default: 
            cout << "Cancelled.\n";
    }
}

// === Branch Report ===
void BankingSystem::generateBranchReport(const string& branchCode) {
    Utils::printHeader("BRANCH REPORT - " + branchCode);

    double totalBalance  = 0;
    int    totalAccounts = 0;
    int    savings = 0, cheque = 0, fixed = 0, student = 0;

    for (const auto* c : customers) {
        if (c->getBranchCode() == branchCode && c->isActive()) {
            totalAccounts++;
            double bal = c->getAccount() ? c->getAccount()->getBalance() : 0;
            totalBalance += bal;
            if (c->getAccount()) {
                switch (c->getAccount()->getType()) {
                    case SAVINGS:       
                        savings++;  
                        break;
                    case CHEQUE:        
                        cheque++;   
                        break;
                    case FIXED_DEPOSIT: 
                        fixed++;    
                        break;
                    case STUDENT:       
                        student++;  
                        break;
                }
            }
        }
    }

    Branch* b = findBranch(branchCode);
    if (b) b->display();

    cout << "Total Accounts: " << totalAccounts << endl
              << "Savings: " << savings  << endl
              << "Cheque: " << cheque   << endl
              << "Fixed Deposit: " << fixed    << endl
              << "Student: " << student  << endl
              << "Total Deposits: " << Utils::formatCurrency(totalBalance) << endl;
    Utils::printDivider();
}

// === View All Branches ===
void BankingSystem::viewAllBranches() {
    Utils::printHeader("ALL BRANCHES");
    for (const auto& b : branches) {
        b.display();
        cout << endl;
    }
}

// === Inter-Branch Comparison ===
void BankingSystem::interBranchComparison() {
    Utils::printHeader("BRANCH PERFORMANCE COMPARISON");
    cout << left
              << setw(8)  << "Branch"
              << setw(25) << "Name"
              << setw(10) << "Accounts"
              << setw(18) << "Total Balance"
              << endl;
    Utils::printDivider();

    for (const auto& b : branches) {
        double total = 0;
        int    count = 0;
        for (const auto* c : customers) {
            if (c->getBranchCode() == b.getCode() && c->isActive()) {
                count++;
                if (c->getAccount()) total += c->getAccount()->getBalance();
            }
        }
        cout << left
                  << setw(8)  << b.getCode()
                  << setw(25) << b.getName()
                  << setw(10) << count
                  << right << setw(14) << Utils::formatCurrency(total) << endl;
    }
    Utils::printDivider();
}

// === Calculate Interest ===
void BankingSystem::calculateInterest() {
    if (!confirmAction("Apply interest to all eligible accounts?")) return;
    int count = 0;
    for (auto* c : customers) {
        if (c->isActive() && c->getAccount()) {
            AccountType t = c->getAccount()->getType();
            if (t != FIXED_DEPOSIT) {  // Fixed Deposit interest applied at maturity
                double before = c->getAccount()->getBalance();
                c->getAccount()->applyInterest();
                double interest = c->getAccount()->getBalance() - before;
                if (interest > 0)
                    recordTransaction(c->getAccountNumber(), "INTEREST",
                                      interest, before, c->getAccount()->getBalance());
                count++;
            }
        }
    }
    cout << "Interest applied to " << count << " accounts.\n";
}

// === Export Menu ===
void BankingSystem::exportMenu() {
    cout << "  1. Export Customers to CSV\n"
              << "  2. Export Transactions to CSV\n"
              << "  3. Both\n"
              << "Choice: ";
    int ch; 
    cin >> ch;

    if (ch == 1 || ch == 3) FileHandler::exportCustomersCSV(customers);
    if (ch == 2 || ch == 3) FileHandler::exportTransactionsCSV(transactions);
}
