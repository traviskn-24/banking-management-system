#ifndef RECORDS_H
#define RECORDS_H

// Fixed-size structs used for binary file storage
struct TellerRecord {
    char id[10];
    char name[60];
    char encPwd[60];
    char branchCode[10];
    bool active;
};

struct CustomerRecord {
    char accNum[25];
    char firstName[35];
    char surname[35];
    char idNum[15];
    char phone[12];
    char email[60];
    char address[120];
    char dob[12];
    int accType; // 0=Savings 1=Cheque 2=FixedDeposit 3=Student
    double balance;
    char encPIN[10];
    char branchCode[10];
    bool locked;
    int loginAttempts;
    bool active;
    double interestRate;
    char openDate[12];
};

struct TxnRecord {
    char txnID[25];
    char accNum[25];
    char txnType[20];
    double amount;
    double balBefore;
    double balAfter;
    char date[12];
    char txnTime[10];
    char tellerID[10];
    char targetAcc[25];
    char description[60];
};

struct BranchRecord {
    char code[10];
    char name[60];
    char address[120];
    char phone[12];
    char manager[60];
    bool active;
};

#endif
