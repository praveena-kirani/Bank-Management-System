#include "bank.h"

//removes trailing new line
void nonewline(char *str)
{
    int len=strlen(str);
    if(len > 0 && str[len - 1] == '\n')
    {
        str[len - 1] = '\0';
    }
} 

//Do you want to continue
int askContinue()
{
    char ureply[10];
    while(1)
    {
        printf("\nDo you want to continue? (Y/N): ");
        fgets(ureply, sizeof(ureply), stdin);
        nonewline(ureply);
        if(ureply[0] == 'Y' || ureply[0] == 'y')
        {
            return 1;
        }
        if(ureply[0] == 'N' || ureply[0] == 'n')
        {
            return 0;
        }
        printf("\t\t\t-----Invalid choice. Enter Y or N.-----\n");
    }
}
//Security questions text for a given choice
char* secQue(int index, int qu)
{
    if(qu == 1){
        printf("What is your birth city? ");
        return acc_list[index].ans_city;
    }
    else if(qu == 2){
        printf("What is your nickname? ");
        return acc_list[index].ans_nickname;
    }
    else{
        printf("What is your favorite pet's name? ");
        return acc_list[index].ans_pet;
    }
}

//compare security ans by converting them to lower case
int sameAnswer(char answer1[], char answer2[])
{
    int i = 0;
    while(answer1[i] != '\0' && answer2[i] != '\0')
    {
        if(tolower(answer1[i]) != tolower(answer2[i]))
        {
            return 0;
        }
        i++;
    }
    if(answer1[i] == '\0' && answer2[i] == '\0')
    {
        return 1;
    }
    return 0;
}


//SignUp
void signUp()
{
    char pinStr[10];
    char confirmPinstr[10];
    int confirmPin;
    //name
    while(1)
    {
        printf("Enter name: ");
        fgets(acc_list[count].name, sizeof(acc_list[count].name), stdin);
        int len = strlen(acc_list[count].name);
        if(acc_list[count].name[len - 1] == '\n')
        {
            acc_list[count].name[len - 1] = '\0';
        }
        if(!validName(acc_list[count].name))
        {
            printf("\t\t\t-----Invalid name. Please enter again-----\n\n");
            continue;
        }
        break;
    }
    //email
    while(1)
    {
        printf("Enter email: ");
        fgets(acc_list[count].email, sizeof(acc_list[count].email), stdin);
        int len = strlen(acc_list[count].email);
        if(acc_list[count].email[len - 1] == '\n')
        {
            acc_list[count].email[len - 1] = '\0';
        }
        if(!validEmail(acc_list[count].email))
        {
            printf("\t\t\t-----Invalid email format.-----\n\n");
            continue;
        }

        if(uniqueEmail(acc_list[count].email))
        {
            printf("\t\t\t-----Email already registered.-----\n\n");
            continue;
        }
        break;
    }
    //phone
    while(1)
    {
        printf("Enter 10 digit phone number: ");
        fgets(acc_list[count].phone, sizeof(acc_list[count].phone), stdin);
        int len = strlen(acc_list[count].phone);
        if(acc_list[count].phone[len - 1] == '\n')
        {
            acc_list[count].phone[len - 1] = '\0';
        }
        if(!validPhone(acc_list[count].phone))
        {
            printf("\t\t\t-----Invalid phone number. Must be exactly 10 digits-----\n\n");
            continue;
        }
        if(uniquePhone(acc_list[count].phone))
        {
            printf("\t\t\t-----Phone number already registered.-----\n\n");
            continue;
        }
        break;
    }
    //pin
    while(1)
    {
        printf("Enter 4-digit PIN: ");
        fgets(pinStr, sizeof(pinStr), stdin);
        acc_list[count].pin = atoi(pinStr);
        if(!validPin(acc_list[count].pin))
        {
            printf("\t\t\t-----Invalid PIN, try again .PIN must be 4 digits (1000-9999)-----\n\n");
            continue;
        }
        printf("Confirm PIN: ");
        fgets(confirmPinstr, sizeof(confirmPinstr), stdin);
        confirmPin = atoi(confirmPinstr);
        if(acc_list[count].pin != confirmPin)
        {
            printf("\t\t\t-----Wrong PIN, Try again-----\n\n");
            continue;
        }
        break;
    }
    //balance
    char balanceStr[20];
    while(1)
    {
        printf("Enter initial balance: ");
        fgets(balanceStr, sizeof(balanceStr), stdin);
        nonewline(balanceStr);
        if(!validAmount(balanceStr))
        {
            printf("\t\t\t-----Please enter a valid amount.-----\n\n");
            continue;
        }
        acc_list[count].balance = atof(balanceStr);
        if(acc_list[count].balance < 500)
        {
            printf("\t\t\t-----Minimum initial balance must be Rs. 500.-----\n\n");
            continue;
        }

        break;
    }
    //Set security ans for all the que (if acc is locked, use it to unlock)
    printf("Set security answer for all 3 questions (used later if account gets locked): \n");
    while(1)
    {
        printf("1. What is your birth city? ");
        fgets(acc_list[count].ans_city, sizeof(acc_list[count].ans_city), stdin);
        nonewline(acc_list[count].ans_city);
        if(!validAnswer(acc_list[count].ans_city))
        {
            printf("\t\t\t-----Invalid answer. Only alphabets are allowed. No spaces or special characters.-----\n\n");
            continue;
        }
    break;
    }
    while(1)
    {
        printf("2. What is your nickname? ");
        fgets(acc_list[count].ans_nickname, sizeof(acc_list[count].ans_nickname), stdin);
        nonewline(acc_list[count].ans_nickname);
        if(!validAnswer(acc_list[count].ans_nickname))
        {
            printf("\t\t\t-----Invalid answer. Only alphabets are allowed. No spaces or special characters.-----\n\n");
            continue;
        }
    break;
    }
    while(1)
    {
    printf("3. What is your favorite pet name? ");
    fgets(acc_list[count].ans_pet, sizeof(acc_list[count].ans_pet), stdin);
    nonewline(acc_list[count].ans_pet);
    if(!validAnswer(acc_list[count].ans_pet))
        {
            printf("\t\t\t-----Invalid answer. Only alphabets are allowed. No spaces or special characters.-----\n\n");
            continue;
        }
    break;
    }
    if(count == 0)
    {
        acc_list[count].acc_number=10001;
    }
    else
    {
        acc_list[count].acc_number = acc_list[count - 1].acc_number+1;
    }
    acc_list[count].failed_attempts=0;
    acc_list[count].locked=0;
    acc_list[count].lock_time=0;

    printf("\n=============================================\n");
    printf("         ACCOUNT REGISTRATION SUMMARY        \n");
    printf("=============================================\n");
    printf("Account Number : %ld\n", acc_list[count].acc_number);
    printf("Full Name      : %s\n", acc_list[count].name);
    printf("Email Address  : %s\n", acc_list[count].email);
    printf("Phone Number   : %s\n", acc_list[count].phone);
    printf("Initial Balance: Rs. %.2f\n", acc_list[count].balance);
    printf("=============================================\n");

    count++;
    saveAcc();

    printf("\n\t\t\t-----Account created Successfully!-----\n");
}

//Security lock and unlock
int accLocked(int index)
{
    if(acc_list[index].locked == 0)
    {
        return 0;
    }
    long currentTime;
    currentTime = time(NULL);
    if(currentTime - acc_list[index].lock_time >= (60*60))
    {
        acc_list[index].locked = 0;
        acc_list[index].failed_attempts = 0;
        acc_list[index].lock_time = 0;
        saveAcc();
        return 0;
    }
    return 1;
}

//Unlock account
void accUnlock(int index)
{
    char ans[100];
    char pinStr[10];
    char quStr[10];
    int quChoice, newPin;
    while(1)
    {
        printf("\nChoose which security question to answer:\n");
        printf("1. What is your birth city?\n");
        printf("2. What is your nickname?\n");
        printf("3. What is your favorite pet's name?\n");
        printf("Enter your choice(1-3): ");
        fgets(quStr, sizeof(quStr), stdin);
        quChoice = atoi(quStr);
        if(quChoice < 1 || quChoice > 3)
        {
            printf("\t\t\t-----Invalid choice. Select 1,2 or 3-----\n\n");
            continue;
        }
        break;
    }
    char *storedAns= secQue(index, quChoice);
    fgets(ans, sizeof(ans), stdin);
    nonewline(ans);
    if(sameAnswer(storedAns, ans) == 1)
    {
        while(1)
        {
            printf("Enter new 4 digit PIN: ");
            fgets(pinStr, sizeof(pinStr), stdin);
            newPin = atoi(pinStr);
            if(!validPin(newPin))
            {
                printf("\t\t\t-----PIN must be 4 digits(1000-9999)-----\n\n");
                continue;
            }
            break;
        }
        acc_list[index].pin = newPin;
        acc_list[index].locked = 0;
        acc_list[index].failed_attempts = 0;
        acc_list[index].lock_time = 0;
        saveAcc();
        printf("\t\t\t-----Account unlocked! Please login again-----\n\n");
        printf("Please login again.\n");
    }
    else{
        printf("\t\t\t-----Incorrect answer. Try again after 1 hour-----\n\n");
    }
}

