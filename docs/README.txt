============================================================
  Citadel Financial MULTI-BRANCH BANKING MANAGEMENT SYSTEM
  PROGRAMMING 621 ASSIGNMENT
============================================================

HOW TO COMPILE
--------------
Requires a C++14 compatible compiler (g++ recommended).

Command (Windows with MinGW):
  g++ -std=c++14 -Iinclude -o banking_system.exe ^
    src/main.cpp src/Utils.cpp src/Account.cpp src/Branch.cpp src/Transaction.cpp ^
    src/Teller.cpp src/Customer.cpp src/FileHandler.cpp ^
    src/BankingSystem.cpp src/BankingSystem_Teller.cpp src/BankingSystem_Customer.cpp

HOW TO RUN
----------
Windows:    banking_system.exe

Data files (*.dat) are created automatically on first run.
The system seeds 3 branches and 4 default tellers at startup.

FILE STRUCTURE
--------------
Source Files:
  main.cpp                  - Entry point
  Utils.h / Utils.cpp       - Utility functions (encryption, validation, etc.)
  Records.h                 - Fixed-size structs for binary file I/O
  Account.h / Account.cpp   - Account base class + 4 derived account types
  Branch.h / Branch.cpp     - Branch class
  Transaction.h / Transaction.cpp - Transaction class
  Teller.h / Teller.cpp     - Teller class with encrypted password
  Customer.h / Customer.cpp - Customer class with encrypted PIN
  FileHandler.h / FileHandler.cpp - All binary and text file I/O
  BankingSystem.h           - Main system class declaration
  BankingSystem.cpp         - Core system, initialization, authentication
  BankingSystem_Teller.cpp  - All teller-side operations
  BankingSystem_Customer.cpp - Customer operations, reports, search

Data Files (auto-created):
  tellers.dat       - Teller credentials (encrypted passwords)
  customers.dat     - Customer accounts (encrypted PINs)
  transactions.dat  - Full transaction history
  branches.dat      - Branch information
  system_config.txt - System settings and account sequence

DEFAULT TELLER LOGIN CREDENTIALS (FOR TESTING)
-----------------------------------------------
  Teller ID: T001  |  Password: teller123  |  Branch: JHB (Johannesburg)
  Teller ID: T002  |  Password: teller456  |  Branch: CPT (Cape Town)
  Teller ID: T003  |  Password: teller789  |  Branch: DBN (Durban)
  Teller ID: ADMIN |  Password: admin123   |  Branch: JHB (Full access)

  The ADMIN account has access to additional functions:
  - Calculate interest for all accounts
  - Daily transaction reports
  - Export data to CSV
  - Backup all data files

HOW TO CREATE A CUSTOMER ACCOUNT
---------------------------------
1. Login as a Teller (e.g., T001 / teller123)
2. Select option 1 - "Register New Customer"
3. Enter the following details when prompted:
   - First Name and Surname
   - SA ID Number (13 digits - Validated using Luhn's Algorithm)
   - Contact Number (10 digits)
   - Email Address (must contain @ and domain)
   - Physical Address
   - Date of Birth (DD/MM/YYYY)
   - Account Type (1=Savings, 2=Cheque, 3=Fixed Deposit, 4=Student)
   - Initial Deposit (minimum depends on account type):
       Savings:       R 100
       Cheque:        R 500
       Fixed Deposit: R 1000
       Student:       R 50
4. The system will auto-generate:
   - Account Number (format: ACC-BRANCH-XXXXX, e.g. ACC-JHB-00001)
   - A 5-digit PIN displayed ONCE - give this to the customer
5. The account is created and saved to customers.dat

HOW CUSTOMERS LOG IN AND PERFORM TRANSACTIONS
----------------------------------------------
1. From the main menu, select option 2 - "Customer Login"
2. Enter:
   - Account Number (e.g., ACC-JHB-00001)
   - 5-digit PIN
3. After successful login, the customer menu offers:
   - View Account Balance
   - Deposit funds
   - Withdrawal
   - Fund Transfer (to another account)
   - View Account Statement (full transaction history)
   - Change PIN (requires current PIN)
4. Note: Accounts are locked after 3 failed PIN attempts.
   The customer must visit their branch to unlock.

ACCOUNT TYPES AND RULES
------------------------
  Savings Account:
    - Minimum deposit: R100
    - Interest rate: 3.5% per year
    - No overdraft facility

  Cheque Account:
    - Minimum deposit: R500
    - Interest rate: 1% per year
    - Overdraft limit: R1000

  Fixed Deposit Account:
    - Minimum deposit: R1000
    - Interest rate: 7% per year (applied at maturity)
    - Withdrawals not permitted before maturity (12-month term)

  Student Account:
    - Minimum deposit: R50
    - Interest rate: 2% per year
    - Monthly withdrawal limit: R5000

SECURITY FEATURES
-----------------
  - All passwords stored encrypted using XOR cipher
  - All PINs stored encrypted (never plain text)
  - Login lockout after 3 failed attempts
  - Tellers restricted to their own branch
  - PIN verification required for all transactions

BRANCHES
--------
  JHB - Johannesburg Central  | 100 Commissioner St, JHB | 0117890001
  CPT - Cape Town City Bowl   | 10 Adderley St, CPT      | 0214560002
  DBN - Durban Beachfront     | 45 Marine Parade, DBN    | 0312340003

=============================================================

ADDITIONAL C++ FEATURES USED
-----------------------------
HEADER GUARDS
-------------
  Used in header files to prevent multiple inclusion of the same file, which avoids redefinition errors and compilation issues.

DESTRUCTOR
----------
  Is auto called when an object is destroyed. Used to clean up resources like memory, file handles, or saving final data before exit.
  Has a '~' before calling

STRUCT
------
  Used for file storage

FILE MODES
-----------
  ios::binary, ios::in, ios::out, ios::app, ios::trunc
  Used for controlling file operations. Binary mode ensures raw data storage without text formatting changes.

STRING SEARCHING
----------------
  Used to check if a substring is not found in a string.

FORMATTING OUTPUT
-----------------
  setw(), setfill('0')
  Used to align console output and format numbers (e.g. account numbers and tables).

TYPE HANDLING
-------------
  size_t used for unsigned indexing
  Type casting used for safe conversions
  auto used for automatic type inference

POINTERS
--------
  Used for object referencing and dynamic access with null checks to avoid crashes.

SAFE POINTERS
-------------
  nullptr
  Used instead of NULL to prevent dangling pointer issues.

LAMBDA FUNCTIONS
----------------
  Used for inline functions like file copying in backup operations.

VECTORS
-------
  Used for dynamic storage of data such as transactions and records.

C-STRING CONVERSIONS
--------------------
  c_str()
  Used to convert std::string to C-style strings when required.

UTILITY FUNCTIONS
-----------------
  isNumeric() used for input validation
  memset() used for memory initialization/reset
  ternary operators used for compact condition handling

STRING STREAMS
--------------
  ostringstream
  Used for building formatted strings like account numbers cleanly.

============================================================
