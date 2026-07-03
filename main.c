/* 
name : Shashank S
Batch ID : 250_40A
Date : 27/04/2026.
Project Name : Arbitrary Precision Calculator.
Description : An Arbitrary Precision Calculator is a program that can handle very large numbers without any size limits and perform arithmetic operations on them. 
Instead of using normal data types, it stores numbers using methods like strings or linked lists, so the results stay accurate and don’t overflow.
*/

#include<stdio.h>
#include<stdlib.h>
#include "header.h"

int convert_string(char *str,Dl_list **head,Dl_list **tail)
{
      int i = 0;

      if(str[0] == '+' || str[0] == '-')
        i = 1;

      while (str[i] != '\0')
      {
        int data = str[i] - '0'; // converting string to digit.

        i++;

        if(insert_at_last(head,tail,data) != SUCCESS) //inserting converted data to list
           return FAILURE;

      }
      return SUCCESS;
}

int main(int argc,char* argv[])
{
    /*Checking for correct input*/
    if(validate(argc,argv) != SUCCESS)
    {
       printf("\033[31mInput usage : ./a.out <operand1> <operator> <operand2>\033[0m\n"); 
       return FAILURE;
    }
     
    if((Calculator(argv))== FAILURE)
     return FAILURE;

    return SUCCESS;
}