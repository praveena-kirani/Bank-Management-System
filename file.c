#include "bank.h"

Accounts acc_list[1000];
int count=0;

// Account load fuction, will store the texts in file into computer's memory
int loadAcc()
{
    FILE* fp = fopen("User.txt", "r");
    if(fp == NULL)
    {
        count = 0;
        return 0;
    }
    count = 0;
    while(count < 1000 && fscanf(fp,"%ld, %49[^,], %69[^,], %14[^,], %d, %lf, %d, %d, %ld, %49[^,], %49[^,], %49[^\n]\n", 
        &acc_list[count].acc_number, acc_list[count].name, 
        acc_list[count].email, acc_list[count].phone, 
        &acc_list[count].pin, &acc_list[count].balance, 
        &acc_list[count].failed_attempts, &acc_list[count].locked, 
        &acc_list[count].lock_time, acc_list[count].ans_city, 
        acc_list[count].ans_nickname, acc_list[count].ans_pet) == 12)
    {
        count++;
    }
    fclose(fp);
    return count;
}

//Save accounts function, will help write the current data in RAM into hard drive
void saveAcc()
{
    FILE* fp = fopen("User.txt", "w");
    if(fp == NULL)
    {
        printf("Error saving data.\n");
        return;
    }
    for(int i = 0; i < count; i++)
    {
        fprintf(fp, "%ld, %s, %s, %s, %d, %.2f, %d, %d, %ld, %s, %s, %s\n",
        acc_list[i].acc_number, acc_list[i].name, acc_list[i].email,
        acc_list[i].phone, acc_list[i].pin, acc_list[i].balance, 
        acc_list[i].failed_attempts, acc_list[i].locked, 
        acc_list[i].lock_time, acc_list[i].ans_city,
        acc_list[i].ans_nickname,acc_list[i].ans_pet);
    }
    fclose(fp);
}
