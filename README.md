# **Bank Account & Transaction Ledger**

## **1. Project Overview**

The Bank Account & Transaction Ledger is a menu-driven application developed using the C programming language. It works like a simple banking system that allows users to manage bank accounts and perform basic banking operations.

Users can open bank accounts, deposit money, withdraw money, transfer funds between accounts, and check accounts with low balances.

The program can store up to 100 accounts while it is running. All account information is stored temporarily and is cleared when the program is closed.

## **2. Features**

- Open a new bank account.
- Deposit money into an account.
- Withdraw money from an account.
- Transfer money between two accounts.
- Check accounts below a specified balance.
- Maintain minimum balance requirements.
- Validate account details and transaction dates.
- Display account information in a tabular format.

## **3. Technologies Used**

- **Programming Language:** C
- **Compiler:** GCC
- **Header Files:** `stdio.h`, `stdlib.h`, `string.h`
- **Concepts Used:** Structures, arrays, functions, loops, conditional statements, and input validation.

## **4. Built-in Tools and Basic Limits**

- `#include <stdio.h>`: Allows the program to display messages and read user input.
- `#include <stdlib.h>`: Provides standard utility functions and allows safe program termination.
- `#include <string.h>`: Helps handle and clean up string input.
- `MAX_ACCOUNTS 100`: The program can store up to 100 accounts.
- `SAVINGS_MIN 1000.0`: A Savings account must maintain a minimum balance of ₹1,000.
- `CURRENT_MIN 5000.0`: A Current account must maintain a minimum balance of ₹5,000.

## **5. Account Details and Data Storage**

The program uses a structure to store account information.

```c
struct Account {
    int accNo;
    char name[50];
    int type;                /* 1 = Savings, 2 = Current */
    double balance;

    struct Date {
        int day, month, year;
    } lastTxn;
};

struct Account accounts[MAX_ACCOUNTS];
int count = 0;
```

Each account stores the following information:

- Account number.
- Account holder's name.
- Account type (Savings or Current).
- Current account balance.
- Date of the last transaction.

The `accounts[MAX_ACCOUNTS]` array stores all account details, while `count` keeps track of the number of accounts created.

## **6. Helper Functions for Input Validation**

These functions ensure that the user enters valid information.

- `readLine()`: Reads text input and removes the extra Enter key character.
- `readInt()`: Accepts valid integer input.
- `readAmount()`: Accepts valid positive money amounts up to 1,000,000,000.
- `readDate()`: Accepts a valid date in `dd mm yyyy` format. It checks the year, month, number of days, and leap years.

## **7. Helper Functions for Account Management**

- `findAccount()`: Searches for an account using its account number.
- `askAccount()`: Requests an account number and checks whether it exists.
- `minBalance()`: Returns the minimum balance required for Savings and Current accounts.
- `canWithdraw()`: Checks whether a withdrawal is possible without violating the minimum balance.
- `printAccount()`: Displays account details in a formatted row.

## **8. Main Banking Operations**

### **8.1 Open Account**

The `openAccount()` function creates a new bank account. It checks:

- Whether the account limit has been reached.
- Whether the account number is positive and unique.
- Whether the account holder's name is valid.
- Whether the account type is Savings or Current.
- Whether the opening deposit meets the minimum balance.
- Whether the transaction date is valid.

### **8.2 Deposit**

The `deposit()` function allows users to add money to an existing account. It updates the account balance and last transaction date.

### **8.3 Withdraw**

The `withdraw()` function allows users to take money out of their accounts.

Before completing the withdrawal, it checks whether sufficient money is available above the required minimum balance. If the withdrawal is not possible, the transaction is cancelled.

### **8.4 Transfer**

The `transfer()` function allows users to transfer money between two accounts.

It checks:

- Whether both accounts exist.
- Whether the sender and receiver accounts are different.
- Whether the sender has sufficient available balance.
- Whether the minimum balance requirement is maintained.

After a successful transfer, both account balances and transaction dates are updated.

### **8.5 List Accounts Below Threshold**

The `listBelow()` function asks the user to enter a balance limit and displays all accounts whose current balance is below that limit.

If no accounts match the condition, the program displays an appropriate message.

## **9. Main Menu**

The `main()` function controls the entire program. It displays a menu and executes the selected operation.

```text
===== BANK LEDGER =====
1. Open account
2. Deposit
3. Withdraw
4. Transfer
5. List below threshold
0. Exit
```

The program continues running until the user selects option `0` to exit.

## **10. How to Compile and Run**

### **On Linux / macOS**

Compile the program using GCC:

```bash
gcc bank_ledger.c -o bank
```

Run the program:

```bash
./bank
```

### **On Windows**

Compile the program:

```bash
gcc bank_ledger.c -o bank.exe
```

Run the program:

```bash
bank.exe
```

## **11. Sample Input and Output**

The following example demonstrates opening an account, attempting a withdrawal, and listing accounts below a specified balance.

```text
===== BANK LEDGER =====
1. Open account
2. Deposit
3. Withdraw
4. Transfer
5. List below threshold
0. Exit

Choice: 1
Account number: 101
Holder name: Asha Rao
Type (1 = Savings, 2 = Current): 1
Opening deposit: 2000
Date (dd mm yyyy): 28 12 2026

Account opened.

Choice: 3
Account number: 101
Amount to withdraw: 1500

Denied: minimum balance of 1000.00 must remain.

Choice: 5
Threshold balance: 3000

AccNo    Name                 Type          Balance   Last Txn
101      Asha Rao             Savings       2000.00   28-12-2026

Choice: 0
Goodbye!
```

## **12. Limitations**

- The program supports a maximum of 100 accounts.
- Account information is stored only during program execution.
- Data is not permanently saved in a file or database.
- It is a basic banking simulation developed for learning C programming concepts.

## **13. Conclusion**

The Bank Account & Transaction Ledger project demonstrates the practical use of C programming concepts such as structures, arrays, functions, loops, and conditional statements.

It provides a simple way to understand how basic banking operations can be implemented using the C programming language.
