#include "../include/Utils.h"
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <iostream>
using namespace std;

namespace Utils {

    // Simple XOR encryption - symmetric so decrypt == encrypt
    string encrypt(const string& data) {
        string result = data;
        for (size_t i = 0; i < result.size(); i++)
            result[i] ^= static_cast<char>(0x4B + (i % 7));
        return result;
    }

    string decrypt(const string& data) {
        return encrypt(data);
    }

    // Validates a 13-digit South African ID number using Luhn algorithm
    bool validateSAID(const string& id) {
        if (id.length() != 13) return false;
        for (char c : id)
            if (!isdigit(c)) return false;

        int sum = 0;
        for (int i = 0; i < 13; i++) {
            int d = id[i] - '0';
            if (i % 2 != 0) {
                d *= 2;
                if (d > 9) { d -= 9; }
            }
            sum += d;
        }
        return (sum % 10 == 0);
    }

    bool validateEmail(const string& email) {
        size_t at = email.find('@');
        if (at == string::npos || at == 0) return false;
        size_t dot = email.find('.', at);
        return (dot != string::npos && dot < email.length() - 1);
    }

    bool validatePhone(const string& phone) {
        if (phone.length() != 10) return false;
        for (char c : phone)
            if (!isdigit(c)) return false;
        return true;
    }

    string generateAccountNumber(const string& branch, int seq) {
        ostringstream oss;
        oss << "ACC-" << branch << "-" << setw(5) << setfill('0') << seq;
        return oss.str();
    }

    string generatePIN() {
        srand(static_cast<unsigned>(time(nullptr)) ^ (rand() + clock()));
        int pin = 10000 + rand() % 90000;
        return to_string(pin);
    }

    string generateTxnID() {
        time_t now = time(nullptr);
        ostringstream oss;
        oss << "TXN" << now << setw(3) << setfill('0') << (rand() % 1000);
        return oss.str();
    }

    string getDate() {
        time_t now = time(nullptr);
        char buf[20];
        strftime(buf, sizeof(buf), "%d/%m/%Y", localtime(&now));
        return string(buf);
    }

    string getTime() {
        time_t now = time(nullptr);
        char buf[10];
        strftime(buf, sizeof(buf), "%H:%M:%S", localtime(&now));
        return string(buf);
    }

    void printDivider(int len) {
        cout << string(len, '-') << endl;
    }

    void printHeader(const string& title) {
        printDivider();
        int pad = (60 - (int)title.length()) / 2;
        cout << string(pad, ' ') << title << endl;
        printDivider();
    }

    // Clear console
    void clearScreen() {

        system("cls");

    }

    string toUpper(string s) {
        transform(s.begin(), s.end(), s.begin(), ::toupper);
        return s;
    }

    bool isNumeric(const string& s) {
        if (s.empty()) return false;
        for (char c : s)
            if (!isdigit(c)) return false;
        return true;
    }

    string formatCurrency(double amount) {
        ostringstream oss;
        oss << "R " << fixed << setprecision(2) << amount;
        return oss.str();
    }

}
