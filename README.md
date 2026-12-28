# Bank Account & Transaction Ledger

A menu-driven C program that manages bank accounts. It uses a `Date` structure nested inside an `Account` structure.

## Features

- Open a Savings or Current account
- Deposit and withdraw money
- Enforce a minimum balance (Savings: 1000, Current: 5000)
- Transfer money between accounts
- List accounts with a balance below a given amount

Data is kept in memory (up to 100 accounts) and is lost when the program exits.

## How to compile and run

```
gcc bank_ledger.c -o bank
./bank
```

On Windows, run it with `bank.exe`.

## Sample input and output

The menu is shown before each choice. It is printed only once below to keep the sample short.

```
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
