#include "bank.h"

//signin: perform withdraw, deposit, check balance, logout
void signIn()
{
    char accStr[20];
    char pinStr[10];
    char userrep[10];
    int index = -1;
    long accNum;
    int enteredPin;
    int attempts=0;

    printf("Enter account number: ");
    fgets(accStr, sizeof(accStr), stdin);
    accNum = atoi(accStr);

    //find the account number
    for(int i=0; i<count; i++)
    {
        if(acc_list[i].acc_number == accNum)
        {
            index = i;
            break;
        }
    }
    if(index == -1)
    {
        printf("\t\t\t-----Account not found------\n\n");
        return;
    }

    //check of account is locked
    if(accLocked(index))
    {
        printf("\t\t\t-----Account is locked for 1hr due to multiple failed attempts!-----\n");
        printf("Verify identity using security questions to unlock? (Y/N): ");
        fgets(userrep, sizeof(userrep), stdin);
        nonewline(userrep);
        if(strcmp(userrep, "Y") == 0 || strcmp(userrep, "y") == 0 || strcmp(userrep, "yes")==0)
        {
            accUnlock(index);
        }
        else
        {
            printf("\t\t\t-----Please try again later.-----\n\n");
        }
        return;
    }

    //pin checking 
    while(attempts < 3)
    {
        printf("Enter PIN: ");
        fgets(pinStr, sizeof(pinStr), stdin);
        enteredPin =atoi(pinStr);
        if(enteredPin == acc_list[index].pin)
        {
            break;
        }
        attempts++;
        acc_list[index].failed_attempts++;
        printf("\t\t\t-----Wrong PIN.-----\n");
        printf("Attempts left: %d\n", 3 - attempts);
    }

    //lock account after 3 wrong attempts 
    if(attempts == 3)
    {
        acc_list[index].locked = 1;
        acc_list[index].lock_time = time(NULL);
        saveAcc();
        printf("\t\t-----Account locked for 1 hour.-----\n\n");
        return;
    }
    printf("\n\t\t\t-----Login successful!------\n");

    //account menu
    while(1)
    {
        int choice;
        char choiceStr[10];
        printf("\n=============================================\n");
        printf("         ACCOUNT MENU        \n");
        printf("=============================================\n");
        printf("1. Deposit\n2. Withdraw\n3. Fund Transfer\n4. Check Balance\n5. Edit Account Information\n6. Transaction History\n7. Delete Account\n8. Logout\n");
         printf("=============================================\n");
        printf("Enter your choice: ");
        fgets(choiceStr, sizeof(choiceStr), stdin);
        choice = atoi(choiceStr);

        switch(choice)
        {
            //Deposit
            case 1:
            {
                char amountStr[20];
                double amount;
                printf("Enter amount to deposit: ");
                fgets(amountStr, sizeof(amountStr), stdin);
                amount = atof(amountStr);
                if(amount <= 0)
                {
                    printf("Amount must be positive.\n");
                }
                else
                {
                    acc_list[index].balance += amount;
                    logTran(acc_list[index].acc_number, "DEPOSIT", amount, acc_list[index].balance, 0);
                    saveAcc();
                    printf("\t\t\t-----Deposit Successful.-----\n");
                    printf("Balance: Rs. %.2f\n", acc_list[index].balance);
                }
                if(askContinue() == 0)
                {
                    return;
                }
                break;
            }
            //Withdraw
            case 2:
            {
                char amountStr[20];
                double amount;
                printf("Enter amount to withdraw: ");
                fgets(amountStr, sizeof(amountStr), stdin);
                amount = atof(amountStr);
                if(amount <= 0)
                {
                    printf("\t\t\t-----Amount must be positive.-----\n");
                }
                else if(amount > acc_list[index].balance)
                {
                    printf("\t\t\t----Insufficient balance.-----\n");
                }
                else
                {
                    acc_list[index].balance -= amount;
                    logTran(acc_list[index].acc_number, "WITHDRAW", amount, acc_list[index].balance, 0);
                    saveAcc();
                    printf("\t\t\t-----Withdraw Successful.-----\n");
                    printf("Balance: Rs. %.2f\n", acc_list[index].balance);
                }
                if(askContinue() == 0)
                {
                    return;
                }
                break;
            }
            //fund transfer
            case 3:
            {
                char amountStr[20];
                long desAcc;
                int desInd = -1;
                double amount;

                printf("Enter destination account number: ");
                fgets(accStr, sizeof(accStr), stdin);
                desAcc = atoi(accStr);
                for(int i = 0; i < count; i++)
                {
                    if(acc_list[i].acc_number == desAcc)
                    {
                        desInd = i;
                        break;
                    }
                }
                if(desInd == -1)
                {
                    printf("\t\t\t-----Account not found.-----\n");
                }
                else if(desInd == index)
                {
                    printf("\t\t\t-----You cannot transfer to your own account.-----\n");
                }
                else{
                    printf("Enter amount to transfer: ");
                    fgets(amountStr, sizeof(amountStr), stdin);
                    amount = atof(amountStr);
                    if(amount <= 0)
                    {
                        printf("\t\t\t-----Amount must be positive.-----\n");
                    }
                    else if(amount > acc_list[index].balance)
                    {
                        printf("\t\t\t-----Insufficient balance.-----\n");
                    }
                    else
                    {
                        acc_list[index].balance -=amount;
                        acc_list[desInd].balance += amount;
                        logTran(acc_list[index].acc_number, "TRANSFER OUT", amount, acc_list[index].balance, acc_list[desInd].acc_number);
                        logTran(acc_list[desInd].acc_number, "TRANSFER IN" , amount, acc_list[desInd].balance, acc_list[index].acc_number);
                        saveAcc();
                        printf("\t\t\t-----Transfer successful.-----\n");
                    }
                }
                if(askContinue() == 0)
                {
                    return;
                }
                break;
            }
            //check balance
            case 4:
            {
                printf("Current balance: Rs. %.2f\n", acc_list[index].balance);
                break;
            }
            //edit info
            case 5:
            {
                char editStr[20];
                int editChoice;
                printf("\n1. Change Name\n2. Change Email\n3. Change Phone\n4. Change PIN\n5. Back to main menu\n");
                printf("Enter choice: ");
                fgets(editStr, sizeof(editStr), stdin);
                editChoice = atoi(editStr);
                switch (editChoice)
                {
                    case 1:
                    {
                        char newName[50];
                        printf("Enter new name: ");
                        fgets(newName, sizeof(newName), stdin);
                        nonewline(newName);
                        if(validName(newName))
                        {
                            strcpy(acc_list[index].name, newName);
                            saveAcc();
                            printf("\t\t\t-----Name update successfully.-----\n");
                        }
                        else
                        {
                            printf("Invalid name.\n");
                        }
                        break;
                    }
                    case 2:
                    {
                        char newEmail[70];
                        printf("Enter new Email: ");
                        fgets(newEmail, sizeof(newEmail), stdin);
                        nonewline(newEmail);
                        if(!validEmail(newEmail))
                        {
                            printf("\t\t\t-----Invalid email.-----\n");
                        }
                        else if(uniqueEmail(newEmail))
                        {
                            printf("\t\t\t-----Email already registered.-----\n");
                        }
                        else
                        {
                            strcpy(acc_list[index].email, newEmail);
                            saveAcc();
                            printf("\t\t\t-----Email updated Successfully.-----\n");
                        }
                        break;
                    }
                    case 3:
                    {
                        char newPhone[15];
                        printf("Enter new phone number: ");
                        fgets(newPhone, sizeof(newPhone), stdin);
                        nonewline(newPhone);
                        if(!validPhone(newPhone))
                        {
                            printf("\t\t\t-----Invalid phone number.-----\n");
                        }
                        else if(uniquePhone(newPhone))
                        {
                            printf("\t\t\t-----Phone number already resgistered.-----\n");
                        }
                        else
                        {
                            strcpy(acc_list[index].phone, newPhone);
                            saveAcc();
                            printf("\t\t\t-----Phone updated successfully.-----\n");
                        }
                        break;
                    }
                    case 4:
                    {
                        char oldPinStr[10];
                        char newPinStr[10];
                        int oldPin;
                        int newPin;
                        printf("Enter current PIN: ");
                        fgets(oldPinStr, sizeof(oldPinStr), stdin);
                        oldPin = atoi(oldPinStr);
                        if(oldPin != acc_list[index].pin)
                        {
                            printf("\t\t\t-----Incorrect PIN.-----\n");
                        }
                        else
                        {
                            printf("Enter new PIN: ");
                            fgets(newPinStr, sizeof(newPinStr), stdin);
                            newPin = atoi(newPinStr);
                            if (validPin(newPin))
                            {
                                acc_list[index].pin = newPin;
                                saveAcc();
                                printf("\t\t\t-----PIN updated successfully.-----\n");
                            }
                            else
                            {
                                printf("\t\t\t-----PIN must be 4 digits.-----\n");
                            }
                        }
                        break;
                    }
                    // back
                    case 5:
                    {
                        break;
                    }
                    default:
                        printf("\t\t\t-----Invalid choice.-----\n");
                }
                    if (askContinue() == 0)
                    {
                        return;
                    }
                break;
            }
            //to see transaction history
            case 6: 
            {
                viewTranhis(acc_list[index].acc_number);
                if (askContinue() == 0)
                {
                    return;
                }
                break;
            }
            //Delete account
            case 7:
            {
                char deleteAcc[10];
                printf("Confirm if you want to delete your account? (Y/N): ");
                fgets(deleteAcc, sizeof(deleteAcc), stdin);
                nonewline(deleteAcc);
                if(deleteAcc[0] == 'Y' || deleteAcc[0] == 'y')
                {
                    for(int i = index; i < count - 1; i++)
                    {
                        acc_list[i] = acc_list[i+1];
                    }
                    count--;
                    saveAcc();
                    printf("\t\t\t-----Account deleted successfully.-----\n");
                    return ;
                }
                else
                {
                    printf("\t\t\t-----Account deletion cancelled.-----\n");
                }
                break;
            }
            //log out
            case 8:
            {
                printf("\t\t\t-----Logged out successfully.\n");
                return;
            }
            default:
                printf("Invalid choice.\n");
        }      
    }
}