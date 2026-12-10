#include "bank.h"

//Name validation: it will read only a-z, A-Z and space else rejects it
int validName(char *name)
{
    int len = strlen(name);
    int hasLetter = 0;
    if(len == 0)
        return 0;
    for(int i = 0; i < len; i++)
    {
        if(!isalpha(name[i]) && name[i] != ' ')
        {
            return 0;
        }
        if(isalpha(name[i]))
        {
            hasLetter = 1;
        }
    }
    if(hasLetter == 0)
    {
        return 0;
    }
    return 1;
}

//Phone number validation: it will check if the entered number is digit, isequal to 10 and unique 
int validPhone(char *phone)
{
    int len = strlen(phone);
    if(len != 10)
        return 0;
    for(int i = 0; i < len; i++)
    {
        if(!isdigit(phone[i]))
        {
            return 0;
        }
    }
    return 1;
}

//Unique phone number
int uniquePhone(char *phone)
{
    for (int i = 0; i < count; i++) {
        if (strcmp(acc_list[i].phone, phone) == 0) {
            return 1;   
        }
    }
    return 0;
}

//Email validation: checks for spaces, @, . and the email uniqueness
int validEmail(char *email)
{
    int len = strlen(email);
    int atCount = 0;
    int checkat = 0; //flag that checks the @
    int checkdot = 0; //flag that checks the . after @
    if(len == 0 || email[0] == '@' || email[len-1] == '.' || email[len - 1] == '@')
    {
        return 0;
    }
    for(int i = 0; i < len; i++)
    {
        if(email[i] == ' ')
        {
            return 0;
        }
        if(email[i] == '@')
        {
            checkat = 1;
        }
        if(email[i] == '.' && checkat == 1)
        {
            checkdot = 1;
        }
        if(email[i] == '@')
        {
            atCount++;
        }
         if(email[i] == '.' && checkat == 0)
        {
            return 0;
        }
        if(email[i] == '@' && i + 1 < len && email[i + 1] == '@')
        {
            return 0;
        }

        if(email[i] == '.' && i + 1 < len && email[i + 1] == '.')
        {
            return 0;
        }
        if(email[i] == '@' && i + 1 < len && email[i + 1] == '.')
        {
            return 0;
        }
    }
    if(atCount != 1)
    {
        return 0;
    }
    if(checkat == 1 && checkdot == 1)
    {
        return 1;
    }
    return 0;
}

//unique email validation if returns 1 already exists (not unique)
int uniqueEmail(char *email)
{
    for(int i = 0; i < count; i++)
    {
        if(sameEmail(acc_list[i].email, email) == 1)
        {
            return 1;
        }
    }
    return 0;
}

//Pin validation
int validPin(int pin)
{
    if(pin >= 1000 && pin <=9999)
    {
        return 1;
    }
    return 0;
}

//to compare we convert them into lowercase and compare the mails
int sameEmail(char email1[], char email2[])
{
    int i = 0;
    while(email1[i] != '\0' && email2[i] != '\0')
    {
        if(tolower(email1[i]) != tolower(email2[i]))
        {
            return 0;
        }
        i++;
    }
    if(email1[i] == '\0' && email2[i] == '\0')
    {
        return 1;
    }
    return 0;
}

int validAmount(char amount[])
{
    int dot = 0, digit = 0;
    if(amount[0] == '\0')
    {
        return 0;
    }
    for(int i = 0; amount[i] != '\0'; i++)
    {
        if(amount[i] == '.')
        {
            dot++;
            if(dot > 1)
            {
                return 0;
            }
        }
        else if(isdigit(amount[i]))
        {
            digit = 1;
        }
        else
        {
            return 0;
        }
    }
    if(digit == 0)
    {
        return 0;
    }
    return 1;
}
//validate the answer
int validAnswer(char *answer)
{
    int len = strlen(answer);
    if(len == 0)
    {
        return 0;
    }
    for(int i = 0; i < len; i++)
    {
        if(!isalpha((unsigned char)answer[i]))
        {
            return 0;
        }
    }
    return 1;
}
