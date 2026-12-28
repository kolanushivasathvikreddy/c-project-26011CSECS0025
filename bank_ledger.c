#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define SAVINGS_MIN  1000.0
#define CURRENT_MIN  5000.0

struct Account {
    int accNo;
    char name[50];
    int type;                /* 1 = Savings, 2 = Current */
    double balance;
    struct Date {            /* nested structure */
        int day, month, year;
    } lastTxn;
};

struct Account accounts[MAX_ACCOUNTS];
int count = 0;

/* ---------- Input helpers ---------- */

void readLine(char *s, int size) {
    if (fgets(s, size, stdin) == NULL)
        exit(0);                        /* input ended */
    s[strcspn(s, "\n")] = '\0';         /* remove newline */
}

int readInt(const char *msg) {
    char line[100];
    int x;
    while (1) {
        printf("%s", msg);
        readLine(line, sizeof(line));
        if (sscanf(line, "%d", &x) == 1)
            return x;
        printf("Please enter a number.\n");
    }
}

double readAmount(const char *msg) {
    char line[100];
    double x;
    while (1) {
        printf("%s", msg);
        readLine(line, sizeof(line));
        if (sscanf(line, "%lf", &x) == 1 && x > 0 && x <= 1000000000)
            return x;
        printf("Enter an amount between 0 and 1000000000.\n");
    }
}

struct Date readDate(void) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    char line[100];
    struct Date d;
    while (1) {
        printf("Date (dd mm yyyy): ");
        readLine(line, sizeof(line));
        if (sscanf(line, "%d %d %d", &d.day, &d.month, &d.year) == 3
            && d.year >= 1900 && d.month >= 1 && d.month <= 12) {
            int max = days[d.month - 1];
            int leap = (d.year % 4 == 0 && d.year % 100 != 0) || d.year % 400 == 0;
            if (d.month == 2 && leap)
                max = 29;
            if (d.day >= 1 && d.day <= max)
                return d;
        }
        printf("Invalid date.\n");
    }
}

/* ---------- Account helpers ---------- */

int findAccount(int accNo) {
    for (int i = 0; i < count; i++)
        if (accounts[i].accNo == accNo)
            return i;
    return -1;                          /* not found */
}

int askAccount(const char *msg) {
    int i = findAccount(readInt(msg));
    if (i == -1)
        printf("Account not found.\n");
    return i;
}

double minBalance(int type) {
    return (type == 1) ? SAVINGS_MIN : CURRENT_MIN;
}

int canWithdraw(int i, double amount) {
    return accounts[i].balance - amount >= minBalance(accounts[i].type);
}

void printAccount(int i) {
    struct Account a = accounts[i];
    printf("%-8d %-20s %-8s %12.2f   %02d-%02d-%04d\n",
           a.accNo, a.name, a.type == 1 ? "Savings" : "Current",
           a.balance, a.lastTxn.day, a.lastTxn.month, a.lastTxn.year);
}

/* ---------- Operations ---------- */

void openAccount(void) {
    struct Account a;

    if (count == MAX_ACCOUNTS) {
        printf("Ledger is full.\n");
        return;
    }

    a.accNo = readInt("Account number: ");
    if (a.accNo <= 0 || findAccount(a.accNo) != -1) {
        printf("Number must be positive and not already used.\n");
        return;
    }

    do {
        printf("Holder name: ");
        readLine(a.name, sizeof(a.name));
    } while (a.name[0] == '\0');

    do {
        a.type = readInt("Type (1 = Savings, 2 = Current): ");
    } while (a.type != 1 && a.type != 2);

    a.balance = readAmount("Opening deposit: ");
    if (a.balance < minBalance(a.type)) {
        printf("Opening deposit must be at least %.2f\n", minBalance(a.type));
        return;
    }

    a.lastTxn = readDate();
    accounts[count++] = a;
    printf("Account opened.\n");
}

void deposit(void) {
    int i = askAccount("Account number: ");
    if (i == -1)
        return;

    accounts[i].balance += readAmount("Amount to deposit: ");
    accounts[i].lastTxn = readDate();
    printf("New balance: %.2f\n", accounts[i].balance);
}

void withdraw(void) {
    int i = askAccount("Account number: ");
    if (i == -1)
        return;

    double amount = readAmount("Amount to withdraw: ");
    if (!canWithdraw(i, amount)) {
        printf("Denied: minimum balance of %.2f must remain.\n",
               minBalance(accounts[i].type));
        return;
    }

    accounts[i].balance -= amount;
    accounts[i].lastTxn = readDate();
    printf("New balance: %.2f\n", accounts[i].balance);
}

void transfer(void) {
    int from = askAccount("From account: ");
    if (from == -1)
        return;

    int to = askAccount("To account: ");
    if (to == -1)
        return;

    if (from == to) {
        printf("Cannot transfer to the same account.\n");
        return;
    }

    double amount = readAmount("Amount to transfer: ");
    if (!canWithdraw(from, amount)) {
        printf("Denied: minimum balance of %.2f must remain.\n",
               minBalance(accounts[from].type));
        return;
    }

    struct Date d = readDate();
    accounts[from].balance -= amount;
    accounts[to].balance += amount;
    accounts[from].lastTxn = d;
    accounts[to].lastTxn = d;
    printf("Transfer successful.\n");
}

void listBelow(void) {
    double limit = readAmount("Threshold balance: ");
    int found = 0;

    printf("\n%-8s %-20s %-8s %12s   %s\n",
           "AccNo", "Name", "Type", "Balance", "Last Txn");
    for (int i = 0; i < count; i++) {
        if (accounts[i].balance < limit) {
            printAccount(i);
            found = 1;
        }
    }
    if (!found)
        printf("No accounts below %.2f\n", limit);
}

int main(void) {
    int choice;
    do {
        printf("\n===== BANK LEDGER =====\n");
        printf("1. Open account\n2. Deposit\n3. Withdraw\n");
        printf("4. Transfer\n5. List below threshold\n0. Exit\n");
        choice = readInt("Choice: ");

        switch (choice) {
            case 1: openAccount(); break;
            case 2: deposit();     break;
            case 3: withdraw();    break;
            case 4: transfer();    break;
            case 5: listBelow();   break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
