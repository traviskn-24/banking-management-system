#include <iostream>
#include "../include/BankingSystem.h"
using namespace std;

int main() {

    try {

        BankingSystem bank;
        bank.run();

    } catch (const exception& e) {

        // cerr == standard error stream
        cerr << "Fatal error: " << e.what() << endl;
        return 1;
        
    }
    return 0;
}
