#ifndef BANK_H
#define BANK_H

#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#include <time.h>

typedef struct
{
    long acc_number;
    char name[50];
    char email[70];
    char phone[15];
    int pin;
    double balance;
    int failed_attempts;
    int locked;
    long lock_time;
    char ans_city[50];
    char ans_nickname[50];
    char ans_pet[50];
}Accounts;

extern Accounts acc_list[1000];
extern int count;

//prototypes of funtions
int loadAcc();
void saveAcc();
//functions in validation.c
int validName(char *name);
int validEmail(char *email);
int validPhone(char *phone);
int validPin(int pin);
int uniquePhone(char *phone);
int uniqueEmail(char *email);
int sameEmail(char email1[], char email2[]);
int validAmount(char amount[]);
int validAnswer(char *answer);

//functions in signup file
void signUp();
void nonewline(char *str);
int accLocked(int index);
void accUnlock(int index);
int askContinue();
int sameAnswer(char answer1[], char answer2[]);

//functions in signin file
void signIn();

void logTran(long accNum, char type[], double amount, double balanceAfter, long otherAcc);
void viewTranhis(long accNum);

#endif