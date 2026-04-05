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
    char accountType[20];
} Account;

Account accounts[MAX_ACCOUNTS];
int totalAccounts = 0;

// 🔥 OTP FUNCTIONS
int generateOTP() {
    return 1000 + rand() % 9000;
}

int verifyOTP() {
    int otp = generateOTP();
    int userOtp;

    printf("\n[OTP SENT]: %d\n", otp);

    printf("Enter OTP: ");
    scanf("%d", &userOtp);
    clearInputBuffer();

    if (userOtp == otp) {
        printf("*** OTP Verified Successfully ***\n");
        return 1;
    } else {
        printf("*** Invalid OTP! Transaction Cancelled ***\n");
        return 0;
    }
}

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

// MAIN
int main() {
    srand(time(NULL));  // 🔥 FIX

    int choice;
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
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: checkBalance(); break;
            case 5:
                saveAccountsToFile();
                printf("Thank you! visit again...\n");
                return 0;
            default:
                printf("Invalid choice!\n");
        }
    }
}

// MENU
int displayMenu() {
    printf("\n1. Create Account\n2. Deposit\n3. Withdraw\n4. Check Balance\n5. Exit\n");
    return 1;
}

int clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return 1;
}

// 🔥 FIXED (no srand here)
int generateAccountNumber() {
    return 10000 + rand() % 90000;
}

int findAccountByNumber(int accountNumber) {
    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].accountNumber == accountNumber)
            return i;
    }
    return -1;
}

// CREATE ACCOUNT
int createAccount() {
    if (totalAccounts >= MAX_ACCOUNTS) return 0;

    Account newAccount;
    newAccount.accountNumber = generateAccountNumber();

    printf("Enter Name: ");
    fgets(newAccount.accountHolder, 50, stdin);
    newAccount.accountHolder[strcspn(newAccount.accountHolder, "\n")] = 0;

    printf("Enter Mobile Number: ");
    fgets(newAccount.phone, 15, stdin);
    newAccount.phone[strcspn(newAccount.phone, "\n")] = 0;

    printf("Enter Email: ");
    fgets(newAccount.email, 50, stdin);
    newAccount.email[strcspn(newAccount.email, "\n")] = 0;

    printf("Enter Balance: ");
    scanf("%lf", &newAccount.balance);
    clearInputBuffer();

    if (newAccount.balance < 0) return 0;

    // 🔥 OTP HERE
    if (!verifyOTP()) return 0;

    accounts[totalAccounts++] = newAccount;

    printf("Account Created! Number: %d\n", newAccount.accountNumber);
    saveAccountsToFile();
    return 1;
}

// DEPOSIT
int deposit() {
    int acc;
    printf("Enter Account: ");
    scanf("%d", &acc);
    clearInputBuffer();

    int i = findAccountByNumber(acc);
    if (i == -1) return 0;

    double amt;
    printf("Enter Amount: ");
    scanf("%lf", &amt);
    clearInputBuffer();

    if (amt <= 0) return 0;

    // 🔥 OTP HERE
    if (!verifyOTP()) return 0;

    accounts[i].balance += amt;

    printf("Deposit Success! Balance: %.2lf\n", accounts[i].balance);
    saveAccountsToFile();
    return 1;
}

// WITHDRAW
int withdraw() {
    int acc;
    printf("Enter Account: ");
    scanf("%d", &acc);
    clearInputBuffer();

    int i = findAccountByNumber(acc);
    if (i == -1) return 0;

    double amt;
    printf("Enter Amount: ");
    scanf("%lf", &amt);
    clearInputBuffer();

    if (amt <= 0 || amt > accounts[i].balance) return 0;

    // 🔥 OTP HERE
    if (!verifyOTP()) return 0;

    accounts[i].balance -= amt;

    printf("Withdraw Success! Balance: %.2lf\n", accounts[i].balance);
    saveAccountsToFile();
    return 1;
}

// CHECK BALANCE
int checkBalance() {
    int acc;
    printf("Enter Account: ");
    scanf("%d", &acc);
    clearInputBuffer();

    int i = findAccountByNumber(acc);
    if (i == -1) return 0;

    printf("Balance: %.2lf\n", accounts[i].balance);
    return 1;
}

// FILE SAVE/LOAD
int saveAccountsToFile() {
    FILE *f = fopen(FILENAME, "wb");
    if (!f) return 0;

    fwrite(&totalAccounts, sizeof(int), 1, f);
    fwrite(accounts, sizeof(Account), totalAccounts, f);
    fclose(f);
    return 1;
}

int loadAccountsFromFile() {
    FILE *f = fopen(FILENAME, "rb");
    if (!f) return 0;

    fread(&totalAccounts, sizeof(int), 1, f);
    fread(accounts, sizeof(Account), totalAccounts, f);
    fclose(f);
    return 1;
}
