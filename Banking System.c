#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int accountNumber;
    char name[50];
    double balance;
} Account;

void createAccount() {
    FILE *fp = fopen("accounts.txt", "a");
    if (!fp) { printf("File error!\n"); return; }

    Account acc;
    printf("Enter New Account Number: "); scanf("%d", &acc.accountNumber);
    printf("Enter Account Holder Name: "); scanf(" %[^\n]", acc.name);
    printf("Enter Initial Deposit Amount: "); scanf("%lf", &acc.balance);

    fwrite(&acc, sizeof(Account), 1, fp);
    fclose(fp);
    printf("Account created successfully!\n");
}

void depositMoney() {
    FILE *fp = fopen("accounts.txt", "r+");
    if (!fp) { printf("No accounts found.\n"); return; }

    int accNum, found = 0;
    double amount;
    printf("Enter Account Number: "); scanf("%d", &accNum);

    Account acc;
    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNum) {
            printf("Current Balance: $%.2lf\n", acc.balance);
            printf("Enter Amount to Deposit: "); scanf("%lf", &amount);
            
            acc.balance += amount;
            fseek(fp, -sizeof(Account), SEEK_CUR);
            fwrite(&acc, sizeof(Account), 1, fp);
            
            printf("Deposit successful! New Balance: $%.2lf\n", acc.balance);
            found = 1;
            break;
        }
    }
    if (!found) printf("Account number not found.\n");
    fclose(fp);
}

void withdrawMoney() {
    FILE *fp = fopen("accounts.txt", "r+");
    if (!fp) { printf("No accounts found.\n"); return; }

    int accNum, found = 0;
    double amount;
    printf("Enter Account Number: "); scanf("%d", &accNum);

    Account acc;
    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNum) {
            printf("Current Balance: $%.2lf\n", acc.balance);
            printf("Enter Amount to Withdraw: "); scanf("%lf", &amount);
            
            if (amount <= acc.balance) {
                acc.balance -= amount;
                fseek(fp, -sizeof(Account), SEEK_CUR);
                fwrite(&acc, sizeof(Account), 1, fp);
                printf("Withdrawal successful! New Balance: $%.2lf\n", acc.balance);
            } else {
                printf("Insufficient balance!\n");
            }
            found = 1;
            break;
        }
    }
    if (!found) printf("Account number not found.\n");
    fclose(fp);
}

void checkBalance() {
    FILE *fp = fopen("accounts.txt", "r");
    if (!fp) { printf("No accounts found.\n"); return; }

    int accNum, found = 0;
    printf("Enter Account Number: "); scanf("%d", &accNum);

    Account acc;
    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNum) {
            printf("\n--- Account Details ---\n");
            printf("Account Number: %d\n", acc.accountNumber);
            printf("Holder Name: %s\n", acc.name);
            printf("Current Balance: $%.2lf\n", acc.balance);
            found = 1;
            break;
        }
    }
    if (!found) printf("Account number not found.\n");
    fclose(fp);
}

int main() {
    int choice;
    while (1) {
        printf("\n*** Bank Account Management System ***\n");
        printf("1. Create New Account\n2. Deposit Money\n3. Withdraw Money\n4. Balance Enquiry\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: printf("Thank you for using our banking system. Goodbye!\n"); exit(0);
            default: printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
