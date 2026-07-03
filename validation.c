#include<stdio.h>
#include<stdlib.h>
#include"header.h"

//Logic to validate operand
int validate_cla(char *str)
{
    int i=0;
    if(str[0] == '+' || str[0] == '-')
    {
        i =1;
    }
    if(str[i] == '\0')
     return FAILURE;

     while(str[i]!='\0')
     {
        if(str[i] < '0' || str[i] > '9')
         return FAILURE;

         i++;
     }
     return SUCCESS;
}

void remove_leading_zeros(char *str)
{
    int i = 0,flag = 0;
    if(str[0] == '+' || str[0] == '-')
    {
      flag = 1;
      i=1;
    }
    while(str[flag] == '0' && str[flag+1] != '\0')
    {
        flag++;
    }

    while(str[flag] != '\0')
    {
        str[i] = str[flag];
        i++;
        flag++;
    }
    str[i] = '\0';
}

int validate(int argc,char *argv[])
{
    if(argc!=4)
     {
        printf("Invalid input entered!\n");
        return FAILURE;
     }

    //validating operand1
    if(validate_cla(argv[1]) != 0)
       return FAILURE;

    //validating operand2
    if(validate_cla(argv[3]) != 0)
       return FAILURE;

    if(argv[2][0] == '\0' || argv[2][1] != '\0') // checking there is exactly one operator.
       return FAILURE;
    

    //chech for validate operator.
    if(argv[2][0] != '+' && argv[2][0] != '-' && argv[2][0] != 'x' && argv[2][0] != 'X' && argv[2][0] != '/'
         && argv[2][0] != '^' && argv[2][0] != '%')
    {
        return FAILURE;
    }

    //function to remove leading zeros.
    remove_leading_zeros(argv[1]);
    remove_leading_zeros(argv[3]); 

    return SUCCESS;
}