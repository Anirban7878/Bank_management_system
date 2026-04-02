#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define FILENAME "accounts.dat"

// Structure for Account
typedef struct {
    int accountNumber;
    char accountHolder[50];
    double balance;
    char email[50];
    char phone[15];
    char accountType[20];  // Savings, Checking, etc.
} Account;

// Global array to store accounts
Account accounts[MAX_ACCOUNTS];
int totalAccounts = 0;

// Function prototypes
int displayMenu();
int createAccount();
int deposit();
int withdraw();
int checkBalance();
int saveAccountsToFile();
int loadAccountsFromFile();
int generateAccountNumber();
int findAccountByNumber(int accountNumber);
int clearInputBuffer();

// Main function
int main() {
    int choice;
    
    // Load existing accounts from file
    loadAccountsFromFile();
    
    printf("\n======================================\n");
    printf("  WELCOME TO BANK MANAGEMENT SYSTEM\n");
    printf("======================================\n\n");
    
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                checkBalance();
                break;
            case 5:
                printf("\nSaving accounts... ");
                saveAccountsToFile();
                printf("Thank you for using Bank Management System!\n");
                return 0;
            default:
                printf("\n*** Invalid choice! Please try again. ***\n");
        }
    }
    
    return 0;
}

// Display Main Menu
int displayMenu() {
    printf("\n======= MENU =======");
    printf("\n1. Create Account\n");
    printf("2. Deposit\n");
    printf("3. Withdraw Money\n");
    printf("4. Check Balance\n");
    printf("5. Exit\n");
    printf("====================\n");
    return 1;
}

// Clear input buffer
int clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return 1;
}

// Generate unique account number
int generateAccountNumber() {
    srand(time(NULL) + totalAccounts);
    return 10000 + rand() % 90000;
}

// Find account by account number
int findAccountByNumber(int accountNumber) {
    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            return i;
        }
    }
    return -1;
}

// Create a new account
int createAccount() {
    if (totalAccounts >= MAX_ACCOUNTS) {
        printf("\n*** Maximum accounts reached! Cannot create new account. ***\n");
        return 0;
    }
    
    printf("\n===== CREATE NEW ACCOUNT =====\n");
    
    Account newAccount;
    newAccount.accountNumber = generateAccountNumber();
    
    printf("Enter Account Holder Name: ");
    fgets(newAccount.accountHolder, sizeof(newAccount.accountHolder), stdin);
    newAccount.accountHolder[strcspn(newAccount.accountHolder, "\n")] = 0;
    
    printf("Enter Initial Balance: $");
    scanf("%lf", &newAccount.balance);
    clearInputBuffer();
    
    if (newAccount.balance < 0) {
        printf("\n*** Invalid balance! Balance cannot be negative. ***\n");
        return 0;
    }
    
    accounts[totalAccounts] = newAccount;
    totalAccounts++;
    
    printf("\n*** Account created successfully! ***\n");
    printf("Your Account Number: %d\n", newAccount.accountNumber);
    
    saveAccountsToFile();
    return 1;
}

// Deposit money
int deposit() {
    printf("\n===== DEPOSIT MONEY =====");
    printf("\nEnter Account Number: ");
    int accountNum;
    scanf("%d", &accountNum);
    clearInputBuffer();
    
    int index = findAccountByNumber(accountNum);
    
    if (index == -1) {
        printf("\n*** Account not found! ***\n");
        return 0;
    }
    
    printf("Current Balance: $%.2lf\n", accounts[index].balance);
    printf("Enter Amount to Deposit: $");
    double amount;
    scanf("%lf", &amount);
    clearInputBuffer();
    
    if (amount <= 0) {
        printf("\n*** Invalid amount! Amount must be positive. ***\n");
        return 0;
    }
    
    accounts[index].balance += amount;
    printf("\n*** Deposit successful! ***\n");
    printf("New Balance: $%.2lf\n", accounts[index].balance);
    
    saveAccountsToFile();
    return 1;
}

// Withdraw money
int withdraw() {
    printf("\n===== WITHDRAW MONEY =====");
    printf("\nEnter Account Number: ");
    int accountNum;
    scanf("%d", &accountNum);
    clearInputBuffer();
    
    int index = findAccountByNumber(accountNum);
    
    if (index == -1) {
        printf("\n*** Account not found! ***\n");
        return 0;
    }
    
    printf("Current Balance: $%.2lf\n", accounts[index].balance);
    printf("Enter Amount to Withdraw: $");
    double amount;
    scanf("%lf", &amount);
    clearInputBuffer();
    
    if (amount <= 0) {
        printf("\n*** Invalid amount! Amount must be positive. ***\n");
        return 0;
    }
    
    if (amount > accounts[index].balance) {
        printf("\n*** Insufficient balance! ***\n");
        printf("Available Balance: $%.2lf\n", accounts[index].balance);
        return 0;
    }
    
    accounts[index].balance -= amount;
    printf("\n*** Withdrawal successful! ***\n");
    printf("New Balance: $%.2lf\n", accounts[index].balance);
    
    saveAccountsToFile();
    return 1;
}

// Check balance
int checkBalance() {
    printf("\n===== CHECK BALANCE =====");
    printf("\nEnter Account Number: ");
    int accountNum;
    scanf("%d", &accountNum);
    clearInputBuffer();
    
    int index = findAccountByNumber(accountNum);
    
    if (index == -1) {
        printf("\n*** Account not found! ***\n");
        return 0;
    }
    
    printf("\n--- Account Details ---\n");
    printf("Account Number: %d\n", accounts[index].accountNumber);
    printf("Account Holder: %s\n", accounts[index].accountHolder);
    printf("Account Type: %s\n", accounts[index].accountType);
    printf("Balance: $%.2lf\n", accounts[index].balance);
    printf("Email: %s\n", accounts[index].email);
    printf("Phone: %s\n", accounts[index].phone);
    return 1;
}

// Save accounts to file
int saveAccountsToFile() {
    FILE *file = fopen(FILENAME, "wb");
    
    if (file == NULL) {
        printf("*** Error: Could not save accounts to file! ***\n");
        return 0;
    }
    
    fwrite(&totalAccounts, sizeof(int), 1, file);
    fwrite(accounts, sizeof(Account), totalAccounts, file);
    
    fclose(file);
    return 1;
}

// Load accounts from file
int loadAccountsFromFile() {
    FILE *file = fopen(FILENAME, "rb");
    
    if (file == NULL) {
        printf("No previous data found. Starting fresh...\n");
        totalAccounts = 0;
        return 0;
    }
    
    if (fread(&totalAccounts, sizeof(int), 1, file) != 1) {
        printf("Error reading file or file is empty.\n");
        totalAccounts = 0;
        fclose(file);
        return 0;
    }
    
    if (fread(accounts, sizeof(Account), totalAccounts, file) != totalAccounts) {
        printf("Error reading accounts from file.\n");
        totalAccounts = 0;
        fclose(file);
        return 0;
    }
    
    fclose(file);
    printf("Loaded %d account(s) from file.\n", totalAccounts);
    return 1;
}
