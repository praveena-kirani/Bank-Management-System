#include"bank.h"

//Save transaction in the file
void logTran(long accNum, char type[], double amount, double balanceAfter, long otherAcc)
{
    FILE *fp = fopen("transactions.txt", "a");
    if(fp == NULL)
    {
        return;
    }
    time_t ts;
    ts = time(NULL);
    fprintf(fp, "%ld, %s, %.2f, %.2f, %lld, %ld\n", accNum, type , amount, balanceAfter, (long long)ts, otherAcc);
    fclose(fp);
}

//
void viewTranhis(long accNum)
{
    FILE* fp = fopen("transactions.txt","r");
    if(fp == NULL)
    {
        printf("\t\t\t-----NO TRANSACTIONS YET-----\n\n");
        return;
    }
    long fileAcc, otherAcc;
    char type[30];
    double amount, balanceAfter;
    long long ts;
    time_t realTime;
    int found = 0;
    printf("\t\t\t------Transaction History (Acc: %ld)-----\n",accNum);
    while(fscanf(fp, "%ld, %[^,], %lf, %lf, %lld, %ld\n",&fileAcc, type, &amount, &balanceAfter, &ts, &otherAcc) == 6)
    {
        if(fileAcc == accNum)
        {
            realTime = (time_t)ts;
            printf("Type: %s\n", type);
            printf("Amount: Rs. %.2f\n", amount);
            printf("Balance After: Rs. %.2f\n", balanceAfter);
            printf("Time: %s", ctime(&realTime));
            if(otherAcc != 0)
            {
                printf("(Acc: %ld)", otherAcc);
            }
            printf("\n");
            found = 1;
        }
    }
    fclose(fp);
    if(!found)
    {
        printf("No transactions found for this account.\n");
    }
    printf("\n");
} 