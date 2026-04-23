#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

void createaccount(){
    char name[50];
    int pin;
    int balance;
    FILE *file;
    file = fopen("accounts.txt", "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    printf("Enter Name: ");
    scanf("%s", name);
    printf("Enter PIN: ");
    scanf("%d", &pin);
    printf("Enter initial balance: ");
    scanf("%d", &balance);
    printf("Account created successfully.\n\n");
    
    fprintf(file, "%d\t %s\t %d\n", pin, name, balance);
    fclose(file);
}

void checkbalance(int secretpin){
    FILE *file;
    char name[50];
    int pin;
    int balance;
    
    int found = 0;
    file = fopen("accounts.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return;
    }
    while (fscanf(file, "%d\t %s\t %d", &pin, name, &balance) != EOF) {
        if (pin == secretpin) {
            printf("Hey, %s.\nYour current Balance is: %d\n\n", name, balance);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Incorrect pin.\n");
    }
    fclose(file);
}

void withdrawcash(int secretpin){
    FILE *file, *tempfile;
    char name[50];
    int balance;
    int pin;
    int withdraw_cash;
    int found = 0;
    
    file = fopen("accounts.txt", "r");
    if (file == NULL) {
        printf("Error opening accounts file.\n");
        return;
    }
    tempfile = fopen("temp.txt", "w");
    if (tempfile == NULL) {
        printf("Error opening temporary file.\n");
        fclose(file);
        return;
    }
    while (fscanf(file, "%d\t %s\t %d", &pin, name, &balance) != EOF) {
        if (pin == secretpin) {
            found = 1;
            printf("\nHey, %s.\nYour current balance is %d\n", name, balance);
            printf("Enter amount to withdraw cash: ");
            scanf("%d", &withdraw_cash);
            if (withdraw_cash > 0 && withdraw_cash <= balance) {
                balance -= withdraw_cash;
                printf("\nYour remaining balance is %d\n", balance);
            } else {
                printf("\nInsufficient balance.\n");
            }
        }
        fprintf(tempfile, "%d\t %s\t %d\n", pin, name, balance);
    }
    if (!found) {
        printf("Incorrect pin.\n");
    }
    fclose(file);
    fclose(tempfile);
    if (remove("accounts.txt") != 0) {
        printf("Error deleting the original file.\n");
    } else {
        if (rename("temp.txt", "accounts.txt") != 0) {
            printf("Error renaming the temporary file.\n");
        }
    }
}

void depositcash(int secretpin){
    FILE *file, *tempfile;
    char name[50];
    int pin;
    int balance;
    int deposit_cash;
    int found = 0;
    
    file = fopen("accounts.txt", "r");
    if (file == NULL) {
        printf("Error opening accounts file.\n");
        return;
    }
    tempfile = fopen("temp.txt", "w");
    if (tempfile == NULL) {
        printf("Error opening temporary file.\n");
        fclose(file);
        return;
    }
    while (fscanf(file, "%d\t %s\t %d", &pin, name, &balance) != EOF) {
        if (secretpin == pin) {
            found = 1;
            printf("Hey, %s.\nYour current balance is %d\n", name, balance);
            printf("Enter amount to deposit cash: ");
            scanf("%d", &deposit_cash);
            balance += deposit_cash;
            printf("Your updated balance is %d\n", balance);
        }
        fprintf(tempfile, "%d\t %s\t %d\n", pin, name, balance);
    }
    if (!found) {
        printf("Incorrect PIN.\n");
    }
    fclose(file);
    fclose(tempfile);
    if (remove("accounts.txt") != 0) {
        printf("Error deleting the original file.\n");
    } else {
        if (rename("temp.txt", "accounts.txt") != 0) {
            printf("Error renaming the temporary file.\n");
        }
    }
}

int main(){
    int choice, secretpin;
    
    do {
        system("cls");
        printf("<==Welcome to ATM==>\n\n");
        printf("1. Create account.\n");
        printf("2. Check balance.\n");
        printf("3. Withdraw cash.\n");
        printf("4. Deposit cash.\n");
        printf("0. exit.\n\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                createaccount();
                break;
            case 2:
                printf("Enter your secret PIN: ");
                scanf("%d", &secretpin);
                checkbalance(secretpin);
                break;
            case 3:
                printf("Enter your secret PIN: ");
                scanf("%d", &secretpin);
                withdrawcash(secretpin);
                break;
            case 4:
                printf("Enter your secret PIN: ");
                scanf("%d", &secretpin);
                depositcash(secretpin);
                break;
            case 0:
                break;
            default:
                printf("\nEnter valid choice.\n");
        }
        printf("\nPress any key to continue...");
        getche();
    } while (choice != 0);
     
    return 0;
}
