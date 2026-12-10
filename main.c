#include "bank.h"

int main()
{
    count = loadAcc();
    int choice;
    char choiceStr[10];

    while(1)
    {
        printf("-------------------------------------------\n");
        printf("*****WELCOME TO BANK MANAGEMENT SYSTEM*****\n");
        printf("-------------------------------------------\n");
        printf("1. Sign Up (Create Account)\n");
        printf("2. Sign In (Access Account)\n");
        printf("3. View all accounts\n");
        printf("4. Exit\n");
        printf("-------------------------------------------\n");
        printf("Enter your choice (1-3): ");

        fgets(choiceStr, sizeof(choiceStr), stdin);
        choice=atoi(choiceStr);
        
        switch(choice)
        {
            case 1:
                signUp();
                break;
            case 2:
                signIn();
                break;
            case 3:
                printf("\n========== ALL ACCOUNTS ==========\n");
                for(int i = 0; i < count; i++)
                {
                    printf("Account Number: %ld\nName: %s\nEmail: %s\nPhone: %s\nBalance: Rs. %.2f\n", acc_list[i].acc_number, acc_list[i].name, acc_list[i].email, acc_list[i].phone, acc_list[i].balance);
                    printf("---------------------------------------------\n");
                }
                break;
            case 4:
                printf("\t\t\t*****Thank You for choosing our bank.*****\n");
                return 0;
            default:
                printf("\t\t\t-----Invalid choice, try again-----\n\n");
                break;
        }if(!askContinue())
        {
            printf("\t\t\t*****Goodbye!*****\n");
            return 0;
        }
    }
    return 0;
}