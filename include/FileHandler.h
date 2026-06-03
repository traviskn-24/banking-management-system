#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <vector>
#include <string>
#include "Customer.h"
#include "Teller.h"
#include "Transaction.h"
#include "Branch.h"
using namespace std;

class FileHandler {
public:
    // Binary file save/load
    static bool saveTellers(const vector<Teller>& tellers, const string& filename = "tellers.dat");
    static bool loadTellers(vector<Teller>& tellers, const string& filename = "tellers.dat");

    static bool saveCustomers(const vector<Customer*>& customers, const string& filename = "customers.dat");
    static bool loadCustomers(vector<Customer*>& customers, const string& filename = "customers.dat");

    static bool saveTransactions(const vector<Transaction>& txns, const string& filename = "transactions.dat");
    static bool loadTransactions(vector<Transaction>& txns, const string& filename = "transactions.dat");

    static bool saveBranches(const vector<Branch>& branches, const string& filename = "branches.dat");
    static bool loadBranches(vector<Branch>& branches, const string& filename = "branches.dat");

    // Text/config
    static bool saveConfig(const string& filename = "system_config.txt");
    static int  loadNextSequence(const string& filename = "system_config.txt");
    static bool saveNextSequence(int seq, const string& filename = "system_config.txt");

    // CSV export
    static bool exportCustomersCSV(const vector<Customer*>& customers);
    static bool exportTransactionsCSV(const vector<Transaction>& txns);

    // Backup
    static bool backupData();

    static bool fileExists(const string& filename);
};

#endif
