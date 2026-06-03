#ifndef UTILS_H
#define UTILS_H

#include <string>
using namespace std;

namespace Utils {
    string encrypt(const string& data);
    string decrypt(const string& data);

    bool validateSAID(const string& id);
    bool validateEmail(const string& email);
    bool validatePhone(const string& phone);

    string generateAccountNumber(const string& branch, int seq);
    string generatePIN();
    string generateTxnID();

    string getDate();
    string getTime();

    void printDivider(int len = 60);
    void printHeader(const string& title);
    void clearScreen();

    string toUpper(string s);
    bool isNumeric(const string& s);
    string formatCurrency(double amount);
}

#endif
