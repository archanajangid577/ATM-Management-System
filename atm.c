
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 500
#define MIN_BALANCE 500.0
#define DAILY_LIMIT 10000.0

// Account structure
typedef struct {
    int accountNumber;
    char name[50];
    int pin;
    double balance;
} Account;

// Transaction structure
typedef struct {
    int transactionID;
    int accountNumber;
    char type[20];
    double amount;
    char date[30];
} Transaction;

// Global arrays
Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];

int accountCount = 0;
int transactionCount = 0;
int nextTransactionID = 1001;

// Function declarations
void createAccount();
void viewAndUpdateDetails();
void balanceAndDeposit();
void withdrawal();
void transactionHistory();
int findAccount(int accountNumber);
int verifyPIN(int index);
void addTransaction(int accountNumber, char type[], double amount);
void sortTransactionsByAmount(int accountNumber);
void sortTransactionsByDate(int accountNumber);
void searchTransactions(int accountNumber);
void showTransactions(int accountNumber);
void getCurrentDate(char date[]);
double getDailyWithdrawals(int accountNumber);
void clearInputBuffer();

// Main function
int main() {
    int choice;

    do {
        printf("\n====================================\n");
        printf("       ATM MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Account Creation and Account Details\n");
        printf("2. Balance Inquiry and Deposit\n");
        printf("3. Cash Withdrawal\n");
        printf("4. Transaction History\n");
        printf("5. Exit\n");
        printf("------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                balanceAndDeposit();
                break;

            case 3:
                withdrawal();
                break;

            case 4:
                transactionHistory();
                break;

            case 5:
                printf("Thank you for using ATM!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 5);

    return 0;
}

// Clear invalid input
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Find account using linear search
int findAccount(int accountNumber) {
    int i;

    for (i = 0; i < accountCount; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            return i;
        }
    }

    return -1;
}

// Get current date and time
void getCurrentDate(char date[]) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    if (t != NULL) {
        strftime(date, 30, "%Y-%m-%d %H:%M:%S", t);
    } else {
        strcpy(date, "Unknown");
    }
}

// Create new account
void createAccount() {
    if (accountCount >= MAX_ACCOUNTS) {
        printf("Account limit reached!\n");
        return;
    }

    Account a;

    printf("\n--- ACCOUNT CREATION ---\n");

    printf("Enter account number: ");
    if (scanf("%d", &a.accountNumber) != 1) {
        clearInputBuffer();
        printf("Invalid account number!\n");
        return;
    }

    if (findAccount(a.accountNumber) != -1) {
        printf("Account number already exists!\n");
        return;
    }

    clearInputBuffer();

    printf("Enter account holder name: ");
    fgets(a.name, sizeof(a.name), stdin);
    a.name[strcspn(a.name, "\n")] = '\0';

    printf("Set a 4-digit PIN: ");
    if (scanf("%d", &a.pin) != 1) {
        clearInputBuffer();
        printf("Invalid PIN!\n");
        return;
    }

    if (a.pin < 1000 || a.pin > 9999) {
        printf("PIN must be exactly 4 digits!\n");
        return;
    }

    printf("Enter initial balance (minimum Rs. 500): ");
    if (scanf("%lf", &a.balance) != 1) {
        clearInputBuffer();
        printf("Invalid balance!\n");
        return;
    }

    if (a.balance < MIN_BALANCE) {
        printf("Minimum balance must be Rs. 500.\n");
        return;
    }

    accounts[accountCount] = a;
    accountCount++;

    printf("\nAccount created successfully!\n");
    printf("Account Number: %d\n", a.accountNumber);
    printf("Account Holder: %s\n", a.name);
    printf("Balance: Rs. %.2f\n", a.balance);
}

// View and update account details
void viewAndUpdateDetails() {
    int accountNumber, index, choice;

    printf("\nEnter account number: ");
    if (scanf("%d", &accountNumber) != 1) {
        clearInputBuffer();
        printf("Invalid input!\n");
        return;
    }

    index = findAccount(accountNumber);

    if (index == -1) {
        printf("Account not found!\n");
        return;
    }

    if (!verifyPIN(index))
        return;

    printf("\n--- ACCOUNT DETAILS ---\n");
    printf("Account Number: %d\n", accounts[index].accountNumber);
    printf("Name: %s\n", accounts[index].name);
    printf("Balance: Rs. %.2f\n", accounts[index].balance);

    printf("\n1. Update Name\n");
    printf("2. Change PIN\n");
    printf("3. Back\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        printf("Invalid input!\n");
        return;
    }

    if (choice == 1) {
        clearInputBuffer();

        printf("Enter new name: ");
        fgets(accounts[index].name, sizeof(accounts[index].name), stdin);
        accounts[index].name[strcspn(accounts[index].name, "\n")] = '\0';

        printf("Name updated successfully!\n");
    }
    else if (choice == 2) {
        int newPIN;

        printf("Enter new 4-digit PIN: ");
        if (scanf("%d", &newPIN) != 1) {
            clearInputBuffer();
            printf("Invalid PIN!\n");
            return;
        }

        if (newPIN < 1000 || newPIN > 9999) {
            printf("PIN must be exactly 4 digits!\n");
            return;
        }

        accounts[index].pin = newPIN;
        printf("PIN changed successfully!\n");
    }
    else if (choice == 3) {
        return;
    }
    else {
        printf("Invalid choice!\n");
    }
}

// PIN verification
int verifyPIN(int index) {
    int enteredPIN;

    printf("Enter PIN: ");
    if (scanf("%d", &enteredPIN) != 1) {
        clearInputBuffer();
        printf("Invalid PIN input!\n");
        return 0;
    }

    if (enteredPIN == accounts[index].pin) {
        return 1;
    }

    printf("Incorrect PIN!\n");
    return 0;
}

// Balance inquiry and deposit
void balanceAndDeposit() {
    int accountNumber, index, choice;
    double amount;

    printf("\nEnter account number: ");
    if (scanf("%d", &accountNumber) != 1) {
        clearInputBuffer();
        printf("Invalid input!\n");
        return;
    }

    index = findAccount(accountNumber);

    if (index == -1) {
        printf("Account not found!\n");
        return;
    }

    if (!verifyPIN(index))
        return;

    printf("\n1. Balance Inquiry\n");
    printf("2. Deposit Cash\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        printf("Invalid input!\n");
        return;
    }

    if (choice == 1) {
        printf("\nCurrent Balance: Rs. %.2f\n",
               accounts[index].balance);
    }
    else if (choice == 2) {
        printf("Enter deposit amount: Rs. ");

        if (scanf("%lf", &amount) != 1) {
            clearInputBuffer();
            printf("Invalid amount!\n");
            return;
        }

        if (amount <= 0) {
            printf("Amount must be greater than zero!\n");
            return;
        }

        accounts[index].balance += amount;

        addTransaction(accountNumber, "Deposit", amount);

        printf("Deposit successful!\n");
        printf("Updated Balance: Rs. %.2f\n",
               accounts[index].balance);
    }
    else {
        printf("Invalid choice!\n");
    }
}

// Calculate today's withdrawals
double getDailyWithdrawals(int accountNumber) {
    double total = 0;
    char today[30];
    char transactionDate[30];
    int i;

    getCurrentDate(today);

    // Extract today's date (YYYY-MM-DD)
    today[10] = '\0';

    for (i = 0; i < transactionCount; i++) {
        if (transactions[i].accountNumber == accountNumber &&
            strcmp(transactions[i].type, "Withdrawal") == 0) {

            strncpy(transactionDate, transactions[i].date, 10);
            transactionDate[10] = '\0';

            if (strcmp(today, transactionDate) == 0) {
                total += transactions[i].amount;
            }
        }
    }

    return total;
}

// Cash withdrawal
void withdrawal() {
    int accountNumber, index;
    double amount, dailyTotal;

    printf("\nEnter account number: ");
    if (scanf("%d", &accountNumber) != 1) {
        clearInputBuffer();
        printf("Invalid input!\n");
        return;
    }

    index = findAccount(accountNumber);

    if (index == -1) {
        printf("Account not found!\n");
        return;
    }

    if (!verifyPIN(index))
        return;

    printf("Current Balance: Rs. %.2f\n",
           accounts[index].balance);

    printf("Enter withdrawal amount: Rs. ");

    if (scanf("%lf", &amount) != 1) {
        clearInputBuffer();
        printf("Invalid amount!\n");
        return;
    }

    if (amount <= 0) {
        printf("Amount must be greater than zero!\n");
        return;
    }

    if (amount > accounts[index].balance - MIN_BALANCE) {
        printf("Insufficient funds or minimum balance violation!\n");
        return;
    }

    dailyTotal = getDailyWithdrawals(accountNumber);

    if (dailyTotal + amount > DAILY_LIMIT) {
        printf("Daily withdrawal limit of Rs. %.2f exceeded!\n",
               DAILY_LIMIT);
        printf("Already withdrawn today: Rs. %.2f\n",
               dailyTotal);
        return;
    }

    accounts[index].balance -= amount;

    addTransaction(accountNumber, "Withdrawal", amount);

    printf("Withdrawal successful!\n");
    printf("Remaining Balance: Rs. %.2f\n",
           accounts[index].balance);
}

// Store transaction in array
void addTransaction(int accountNumber, char type[], double amount) {
    if (transactionCount >= MAX_TRANSACTIONS) {
        printf("Transaction history limit reached!\n");
        return;
    }

    Transaction t;

    t.transactionID = nextTransactionID++;
    t.accountNumber = accountNumber;
    strcpy(t.type, type);
    t.amount = amount;
    getCurrentDate(t.date);

    transactions[transactionCount] = t;
    transactionCount++;

    printf("Transaction ID: %d\n", t.transactionID);
}

// Show transactions
void showTransactions(int accountNumber) {
    int i, found = 0;

    printf("\n--- TRANSACTION HISTORY ---\n");

    printf("%-10s %-12s %-12s %-15s\n",
           "ID", "Type", "Amount", "Date");

    for (i = 0; i < transactionCount; i++) {
        if (transactions[i].accountNumber == accountNumber) {
            printf("%-10d %-12s Rs. %-9.2f %-15s\n",
                   transactions[i].transactionID,
                   transactions[i].type,
                   transactions[i].amount,
                   transactions[i].date);

            found = 1;
        }
    }

    if (!found) {
        printf("No transactions found!\n");
    }
}

// Sort by amount using bubble sort
void sortTransactionsByAmount(int accountNumber) {
    Transaction temp;
    int i, j, n = 0;
    Transaction arr[MAX_TRANSACTIONS];

    for (i = 0; i < transactionCount; i++) {
        if (transactions[i].accountNumber == accountNumber) {
            arr[n++] = transactions[i];
        }
    }

    if (n == 0) {
        printf("No transactions found!\n");
        return;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j].amount > arr[j + 1].amount) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    printf("\n--- TRANSACTIONS SORTED BY AMOUNT ---\n");

    for (i = 0; i < n; i++) {
        printf("ID: %d | Type: %s | Amount: Rs. %.2f | Date: %s\n",
               arr[i].transactionID,
               arr[i].type,
               arr[i].amount,
               arr[i].date);
    }
}

// Sort by date using bubble sort
void sortTransactionsByDate(int accountNumber) {
    Transaction temp;
    int i, j, n = 0;
    Transaction arr[MAX_TRANSACTIONS];

    for (i = 0; i < transactionCount; i++) {
        if (transactions[i].accountNumber == accountNumber) {
            arr[n++] = transactions[i];
        }
    }

    if (n == 0) {
        printf("No transactions found!\n");
        return;
    }

    // Date format is YYYY-MM-DD HH:MM:SS
    // Lexicographical comparison works for this format.
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (strcmp(arr[j].date, arr[j + 1].date) > 0) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    printf("\n--- TRANSACTIONS SORTED BY DATE ---\n");

    for (i = 0; i < n; i++) {
        printf("ID: %d | Type: %s | Amount: Rs. %.2f | Date: %s\n",
               arr[i].transactionID,
               arr[i].type,
               arr[i].amount,
               arr[i].date);
    }
}

// Search by type or transaction ID
void searchTransactions(int accountNumber) {
    int choice, id, i, found = 0;
    char type[20];

    printf("\n1. Search by Transaction ID\n");
    printf("2. Search by Transaction Type\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        clearInputBuffer();
        printf("Invalid input!\n");
        return;
    }

    if (choice == 1) {
        printf("Enter transaction ID: ");

        if (scanf("%d", &id) != 1) {
            clearInputBuffer();
            printf("Invalid ID!\n");
            return;
        }

        // Linear search
        for (i = 0; i < transactionCount; i++) {
            if (transactions[i].accountNumber == accountNumber &&
                transactions[i].transactionID == id) {

                printf("\nTransaction Found!\n");
                printf("ID: %d\n", transactions[i].transactionID);
                printf("Type: %s\n", transactions[i].type);
                printf("Amount: Rs. %.2f\n", transactions[i].amount);
                printf("Date: %s\n", transactions[i].date);

                found = 1;
                break;
            }
        }
    }
    else if (choice == 2) {
        printf("Enter type (Deposit/Withdrawal): ");
        scanf("%19s", type);

        // Linear search
        for (i = 0; i < transactionCount; i++) {
            if (transactions[i].accountNumber == accountNumber &&
                strcmp(transactions[i].type, type) == 0) {

                printf("ID: %d | Type: %s | Amount: Rs. %.2f | Date: %s\n",
                       transactions[i].transactionID,
                       transactions[i].type,
                       transactions[i].amount,
                       transactions[i].date);

                found = 1;
            }
        }
    }
    else {
        printf("Invalid choice!\n");
        return;
    }

    if (!found) {
        printf("Transaction not found!\n");
    }
}

// Transaction history module
void transactionHistory() {
    int accountNumber, index, choice;

    printf("\nEnter account number: ");
    if (scanf("%d", &accountNumber) != 1) {
        clearInputBuffer();
        printf("Invalid input!\n");
        return;
    }

    index = findAccount(accountNumber);

    if (index == -1) {
        printf("Account not found!\n");
        return;
    }

    if (!verifyPIN(index))
        return;

    do {
        printf("\n--- TRANSACTION HISTORY MENU ---\n");
        printf("1. View All Transactions\n");
        printf("2. Sort by Amount\n");
        printf("3. Sort by Date\n");
        printf("4. Search Transaction\n");
        printf("5. Back\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input!\n");
            continue;
        }

        switch (choice) {
            case 1:
                showTransactions(accountNumber);
                break;

            case 2:
                sortTransactionsByAmount(accountNumber);
                break;

            case 3:
                sortTransactionsByDate(accountNumber);
                break;

            case 4:
                searchTransactions(accountNumber);
                break;

            case 5:
                printf("Returning to main menu...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 5);
}
