#include "header.h"

const char *RECORDS = "./data/records.txt";

// Helper function to get next record ID
int getNextRecordId()
{
    FILE *pf = fopen(RECORDS, "r");
    if (pf == NULL) return 0;

    struct Record r;
    char userName[50];
    int maxId = -1;

    while (getAccountFromFile(pf, userName, &r))
    {
        if (r.id > maxId) maxId = r.id;
    }
    fclose(pf);
    return maxId + 1;
}

int getAccountFromFile(FILE *ptr, char name[50], struct Record *r)
{
    return fscanf(ptr, "%d %d %s %d %d/%d/%d %s %d %lf %s",
                  &r->id,
		  &r->userId,
		  name,
                  &r->accountNbr,
                  &r->deposit.month,
                  &r->deposit.day,
                  &r->deposit.year,
                  r->country,
                  &r->phone,
                  &r->amount,
                  r->accountType) != EOF;
}

void saveAccountToFile(FILE *ptr, struct User u, struct Record r)
{
    fprintf(ptr, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n\n",
            r.id,
            u.id,
            u.name,
            r.accountNbr,
            r.deposit.month,
            r.deposit.day,
            r.deposit.year,
            r.country,
            r.phone,
            r.amount,
            r.accountType);
}

void stayOrReturn(int notGood, void f(struct User u), struct User u)
{
    int option;
    if (notGood == 0)
    {
        system("clear");
        printf("\n✖ Record not found!!\n");
    invalid:
        printf("\nEnter 0 to try again, 1 to return to main menu and 2 to exit:");
        scanf("%d", &option);
        if (option == 0)
            f(u);
        else if (option == 1)
            mainMenu(u);
        else if (option == 2)
            exit(0);
        else
        {
            printf("Insert a valid operation!\n");
            goto invalid;
        }
    }
    else
    {
        printf("\nEnter 1 to go to the main menu and 0 to exit:");
        scanf("%d", &option);
    }
    if (option == 1)
    {
        system("clear");
        mainMenu(u);
    }
    else
    {
        system("clear");
        exit(1);
    }
}

void success(struct User u)
{
    int option;
    printf("\n✔ Success!\n\n");
invalid:
    printf("Enter 1 to go to the main menu and 0 to exit!\n");
    scanf("%d", &option);
    system("clear");
    if (option == 1)
    {
        mainMenu(u);
    }
    else if (option == 0)
    {
        exit(1);
    }
    else
    {
        printf("Insert a valid operation!\n");
        goto invalid;
    }
}

void createNewAcc(struct User u)
{
    struct Record r;
    struct Record cr;
    char userName[50];
    FILE *pf = fopen(RECORDS, "a+");

noAccount:
    system("clear");
    printf("\t\t\t===== New record =====\n");

    // Set record ID and user ID
    r.id = getNextRecordId();
    r.userId = u.id;

    printf("\nEnter today's date(mm/dd/yyyy):");
    scanf("%d/%d/%d", &r.deposit.month, &r.deposit.day, &r.deposit.year);
    printf("\nEnter the account number:");
    scanf("%d", &r.accountNbr);

    // Check if account number already exists for this user
    rewind(pf);
    while (getAccountFromFile(pf, userName, &cr))
    {
        if (strcmp(userName, u.name) == 0 && cr.accountNbr == r.accountNbr)
        {
            printf("✖ This Account already exists for this user\n\n");
            goto noAccount;
        }
    }
    printf("\nEnter the country:");
    scanf("%s", r.country);
    printf("\nEnter the phone number:");
    scanf("%d", &r.phone);
    printf("\nEnter amount to deposit: $");
    scanf("%lf", &r.amount);
    printf("\nChoose the type of account:\n\t-> saving\n\t-> current\n\t-> fixed01(for 1 year)\n\t-> fixed02(for 2 years)\n\t-> fixed03(for 3 years)\n\n\tEnter your choice:");
    scanf("%s", r.accountType);

    saveAccountToFile(pf, u, r);

    fclose(pf);
    success(u);
}

void checkAllAccounts(struct User u)
{
    char userName[100];
    struct Record r;

    FILE *pf = fopen(RECORDS, "r");

    system("clear");
    printf("\t\t====== All accounts from user, %s =====\n\n", u.name);
    while (getAccountFromFile(pf, userName, &r))
    {
        if (strcmp(userName, u.name) == 0)
        {
            printf("_____________________\n");
            printf("\nAccount number:%d\nDeposit Date:%d/%d/%d \ncountry:%s \nPhone number:%d \nAmount deposited: $%.2f \nType Of Account:%s\n",
                   r.accountNbr,
                   r.deposit.day,
                   r.deposit.month,
                   r.deposit.year,
                   r.country,
                   r.phone,
                   r.amount,
                   r.accountType);
        }
    }
    fclose(pf);
    success(u);
}

void updateAccount(struct User u)
{
    struct Record r;
    char userName[50];
    int accountId, found = 0, choice;
    char newCountry[100];
    int newPhone;

    system("clear");
    printf("\t\t====== Update Account Information =====\n\n");
    printf("Enter the account ID you want to update: ");
    scanf("%d", &accountId);

    FILE *pf = fopen(RECORDS, "r");
    FILE *temp = fopen("./data/temp.txt", "w");

    if (pf == NULL || temp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    while (getAccountFromFile(pf, userName, &r))
    {
        if (strcmp(userName, u.name) == 0 && r.accountNbr == accountId)
        {
            found = 1;
            printf("\nAccount found!\n");
            printf("Current Country: %s\n", r.country);
            printf("Current Phone: %d\n", r.phone);

            printf("\nWhat do you want to update?\n");
            printf("[1] Country\n");
            printf("[2] Phone number\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);

            switch(choice)
            {
                case 1:
                    printf("Enter new country: ");
                    scanf("%s", newCountry);
                    strcpy(r.country, newCountry);
                    break;
                case 2:
                    printf("Enter new phone number: ");
                    scanf("%d", &newPhone);
                    r.phone = newPhone;
                    break;
                default:
                    printf("Invalid choice!\n");
                    fclose(pf);
                    fclose(temp);
                    remove("./data/temp.txt");
                    return;
            }
        }

        // Write record to temp file
        fprintf(temp, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n\n",
                r.id, r.userId, userName, r.accountNbr,
                r.deposit.month, r.deposit.day, r.deposit.year,
                r.country, r.phone, r.amount, r.accountType);
    }

    fclose(pf);
    fclose(temp);

    if (found)
    {
        remove(RECORDS);
        rename("./data/temp.txt", RECORDS);
        success(u);
    }
    else
    {
        remove("./data/temp.txt");
        stayOrReturn(0, updateAccount, u);
    }
}

void checkAccountDetails(struct User u)
{
    struct Record r;
    char userName[50];
    int accountId, found = 0;
    double interestRate = 0.0, monthlyInterest = 0.0;

    system("clear");
    printf("\t\t====== Account Details =====\n\n");
    printf("Enter the account ID you want to check: ");
    scanf("%d", &accountId);

    FILE *pf = fopen(RECORDS, "r");
    if (pf == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    while (getAccountFromFile(pf, userName, &r))
    {
        if (strcmp(userName, u.name) == 0 && r.accountNbr == accountId)
        {
            found = 1;
            printf("\n====== Account Information ======\n");
            printf("Account Number: %d\n", r.accountNbr);
            printf("Account Holder: %s\n", userName);
            printf("Country: %s\n", r.country);
            printf("Phone: %d\n", r.phone);
            printf("Account Type: %s\n", r.accountType);
            printf("Balance: $%.2f\n", r.amount);
            printf("Date Created: %d/%d/%d\n", r.deposit.month, r.deposit.day, r.deposit.year);

            // Calculate interest based on account type
            if (strcmp(r.accountType, "saving") == 0)
            {
                interestRate = 0.07; // 7%
                monthlyInterest = r.amount * interestRate / 12;
                printf("\nInterest Information:\n");
                printf("Interest Rate: 7%% per year\n");
                printf("You will get $%.2f as interest on day %d of every month\n",
                       monthlyInterest, r.deposit.day);
            }
            else if (strcmp(r.accountType, "fixed01") == 0)
            {
                interestRate = 0.04; // 4%
                double annualInterest = r.amount * interestRate;
                printf("\nInterest Information:\n");
                printf("Interest Rate: 4%% per year (1 year fixed)\n");
                printf("You will get $%.2f as interest on %d/%d/%d\n",
                       annualInterest, r.deposit.month, r.deposit.day, r.deposit.year + 1);
            }
            else if (strcmp(r.accountType, "fixed02") == 0)
            {
                interestRate = 0.05; // 5%
                double totalInterest = r.amount * interestRate * 2; // 2 years
                printf("\nInterest Information:\n");
                printf("Interest Rate: 5%% per year (2 year fixed)\n");
                printf("You will get $%.2f as interest on %d/%d/%d\n",
                       totalInterest, r.deposit.month, r.deposit.day, r.deposit.year + 2);
            }
            else if (strcmp(r.accountType, "fixed03") == 0)
            {
                interestRate = 0.08; // 8%
                double totalInterest = r.amount * interestRate * 3; // 3 years
                printf("\nInterest Information:\n");
                printf("Interest Rate: 8%% per year (3 year fixed)\n");
                printf("You will get $%.2f as interest on %d/%d/%d\n",
                       totalInterest, r.deposit.month, r.deposit.day, r.deposit.year + 3);
            }
            else if (strcmp(r.accountType, "current") == 0)
            {
                printf("\nInterest Information:\n");
                printf("You will not get interests because the account is of type current\n");
            }

            break;
        }
    }

    fclose(pf);

    if (found)
    {
        success(u);
    }
    else
    {
        stayOrReturn(0, checkAccountDetails, u);
    }
}

void makeTransaction(struct User u)
{
    struct Record r;
    char userName[50];
    int accountId, found = 0, transactionType;
    double amount;

    system("clear");
    printf("\t\t====== Make Transaction =====\n\n");
    printf("Enter the account ID for transaction: ");
    scanf("%d", &accountId);

    FILE *pf = fopen(RECORDS, "r");
    FILE *temp = fopen("./data/temp.txt", "w");

    if (pf == NULL || temp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    while (getAccountFromFile(pf, userName, &r))
    {
        if (strcmp(userName, u.name) == 0 && r.accountNbr == accountId)
        {
            found = 1;

            // Check if account type allows transactions
            if (strcmp(r.accountType, "fixed01") == 0 ||
                strcmp(r.accountType, "fixed02") == 0 ||
                strcmp(r.accountType, "fixed03") == 0)
            {
                printf("\n✖ Error: Transactions are not allowed on fixed accounts!\n");
                printf("Fixed accounts (fixed01, fixed02, fixed03) do not allow deposits or withdrawals.\n");
                fclose(pf);
                fclose(temp);
                remove("./data/temp.txt");
                printf("Press Enter to continue...");
                getchar();
                getchar();
                return;
            }

            printf("\nAccount found!\n");
            printf("Current Balance: $%.2f\n", r.amount);
            printf("Account Type: %s\n", r.accountType);

            printf("\nSelect transaction type:\n");
            printf("[1] Deposit\n");
            printf("[2] Withdraw\n");
            printf("Enter your choice: ");
            scanf("%d", &transactionType);

            printf("Enter amount: $");
            scanf("%lf", &amount);

            if (amount <= 0)
            {
                printf("✖ Invalid amount! Amount must be positive.\n");
                fclose(pf);
                fclose(temp);
                remove("./data/temp.txt");
                return;
            }

            switch(transactionType)
            {
                case 1: // Deposit
                    r.amount += amount;
                    printf("\n✔ Deposit successful!\n");
                    printf("New Balance: $%.2f\n", r.amount);
                    break;
                case 2: // Withdraw
                    if (amount > r.amount)
                    {
                        printf("\n✖ Insufficient funds!\n");
                        printf("Available Balance: $%.2f\n", r.amount);
                        fclose(pf);
                        fclose(temp);
                        remove("./data/temp.txt");
                        return;
                    }
                    r.amount -= amount;
                    printf("\n✔ Withdrawal successful!\n");
                    printf("New Balance: $%.2f\n", r.amount);
                    break;
                default:
                    printf("✖ Invalid transaction type!\n");
                    fclose(pf);
                    fclose(temp);
                    remove("./data/temp.txt");
                    return;
            }
        }

        // Write record to temp file
        fprintf(temp, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n\n",
                r.id, r.userId, userName, r.accountNbr,
                r.deposit.month, r.deposit.day, r.deposit.year,
                r.country, r.phone, r.amount, r.accountType);
    }

    fclose(pf);
    fclose(temp);

    if (found)
    {
        remove(RECORDS);
        rename("./data/temp.txt", RECORDS);
        success(u);
    }
    else
    {
        remove("./data/temp.txt");
        stayOrReturn(0, makeTransaction, u);
    }
}

void removeAccount(struct User u)
{
    struct Record r;
    char userName[50];
    int accountId, found = 0, confirm;

    system("clear");
    printf("\t\t====== Remove Account =====\n\n");
    printf("Enter the account ID you want to remove: ");
    scanf("%d", &accountId);

    FILE *pf = fopen(RECORDS, "r");
    FILE *temp = fopen("./data/temp.txt", "w");

    if (pf == NULL || temp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    while (getAccountFromFile(pf, userName, &r))
    {
        if (strcmp(userName, u.name) == 0 && r.accountNbr == accountId)
        {
            found = 1;
            printf("\nAccount found!\n");
            printf("Account Number: %d\n", r.accountNbr);
            printf("Account Type: %s\n", r.accountType);
            printf("Balance: $%.2f\n", r.amount);

            printf("\n⚠️  WARNING: This action cannot be undone!\n");
            printf("Are you sure you want to delete this account?\n");
            printf("[1] Yes, delete the account\n");
            printf("[2] No, cancel\n");
            printf("Enter your choice: ");
            scanf("%d", &confirm);

            if (confirm != 1)
            {
                printf("\nAccount deletion cancelled.\n");
                fclose(pf);
                fclose(temp);
                remove("./data/temp.txt");
                return;
            }

            printf("\n✔ Account deleted successfully!\n");
            // Skip writing this record to temp file (effectively deleting it)
        }
        else
        {
            // Write all other records to temp file
            fprintf(temp, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n\n",
                    r.id, r.userId, userName, r.accountNbr,
                    r.deposit.month, r.deposit.day, r.deposit.year,
                    r.country, r.phone, r.amount, r.accountType);
        }
    }

    fclose(pf);
    fclose(temp);

    if (found)
    {
        remove(RECORDS);
        rename("./data/temp.txt", RECORDS);
        success(u);
    }
    else
    {
        remove("./data/temp.txt");
        stayOrReturn(0, removeAccount, u);
    }
}

void transferOwnership(struct User u)
{
    struct Record r;
    char userName[50], newOwnerName[50];
    int accountId, found = 0, newOwnerId = -1, confirm;

    system("clear");
    printf("\t\t====== Transfer Account Ownership =====\n\n");
    printf("Enter the account ID you want to transfer: ");
    scanf("%d", &accountId);

    printf("Enter the username of the new owner: ");
    scanf("%s", newOwnerName);

    // Check if new owner exists
    if (!userExists(newOwnerName))
    {
        printf("\n✖ Error: User '%s' does not exist!\n", newOwnerName);
        printf("Press Enter to continue...");
        getchar();
        getchar();
        return;
    }

    // Get new owner's ID
    struct User newOwner;
    strcpy(newOwner.name, newOwnerName);
    newOwnerId = getUserId(newOwner);

    FILE *pf = fopen(RECORDS, "r");
    FILE *temp = fopen("./data/temp.txt", "w");

    if (pf == NULL || temp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    while (getAccountFromFile(pf, userName, &r))
    {
        if (strcmp(userName, u.name) == 0 && r.accountNbr == accountId)
        {
            found = 1;
            printf("\nAccount found!\n");
            printf("Account Number: %d\n", r.accountNbr);
            printf("Account Type: %s\n", r.accountType);
            printf("Balance: $%.2f\n", r.amount);
            printf("Current Owner: %s\n", userName);
            printf("New Owner: %s\n", newOwnerName);

            printf("\nAre you sure you want to transfer this account?\n");
            printf("[1] Yes, transfer the account\n");
            printf("[2] No, cancel\n");
            printf("Enter your choice: ");
            scanf("%d", &confirm);

            if (confirm != 1)
            {
                printf("\nTransfer cancelled.\n");
                fclose(pf);
                fclose(temp);
                remove("./data/temp.txt");
                return;
            }

            // Update ownership
            r.userId = newOwnerId;
            strcpy(userName, newOwnerName);

            printf("\n✔ Account ownership transferred successfully!\n");
            printf("Account %d now belongs to %s\n", accountId, newOwnerName);
        }

        // Write record to temp file
        fprintf(temp, "%d %d %s %d %d/%d/%d %s %d %.2lf %s\n\n",
                r.id, r.userId, userName, r.accountNbr,
                r.deposit.month, r.deposit.day, r.deposit.year,
                r.country, r.phone, r.amount, r.accountType);
    }

    fclose(pf);
    fclose(temp);

    if (found)
    {
        remove(RECORDS);
        rename("./data/temp.txt", RECORDS);
        success(u);
    }
    else
    {
        remove("./data/temp.txt");
        stayOrReturn(0, transferOwnership, u);
    }
}
