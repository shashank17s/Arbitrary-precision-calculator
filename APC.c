#include<stdio.h>
#include<stdlib.h>
#include "header.h"

/*Logic to handel signness and perform calculator operation*/
int Calculator(char *argv[])
{
    Dl_list *head1 = NULL, *head2 = NULL;
    Dl_list *tail1 = NULL ,*tail2 = NULL;
    Dl_list * reshead = NULL, *restail = NULL;
    
    int sign1 = +1, sign2 = +1;

    if(argv[1][0] == '-')
        sign1 = -1;

    if(argv[3][0] == '-')
        sign2 = -1;

    if(convert_string(argv[1],&head1,&tail1) == FAILURE)
     return FAILURE;
    if(convert_string(argv[3],&head2,&tail2) == FAILURE)
     return FAILURE;

    char ch = argv[2][0];

    int res_sign;
    switch(ch)
    {
        case '+' : 
                
                if(sign1 == sign2)
                {
                  Addition(head1, tail1, head2, tail2, &reshead, &restail);
                  res_sign = sign1;
                }
                else
                {
                  int cmp = compare(head1, head2);

                  if(cmp == 0)
                  {
                    insert_at_first(&reshead, &restail, 0);
                    res_sign = +1;
                  } 
                  else if(cmp > 0)
                  {
                    Subtraction(head1, tail1, head2, tail2, &reshead, &restail);
                    res_sign = sign1;
                  }
                  else
                  {
                    Subtraction(head2, tail2, head1, tail1, &reshead, &restail);
                    res_sign = sign2;
                  }           
                }
                printf("%s %c %s = ", argv[1], argv[2][0], argv[3]);

                if(res_sign == -1 && !(reshead->data == 0 && reshead->next == NULL))
                  printf("-");
                  
                print_list(reshead);
                break;
        case '-' : 
                sign2 = -sign2;

                if(sign1 == sign2)
                {
                  Addition(head1, tail1, head2, tail2, &reshead, &restail);
                  res_sign = sign1;
                }
                else
                {
                   int cmp = compare(head1, head2);

                  if(cmp == 0)
                  {
                     insert_at_first(&reshead, &restail, 0);
                     res_sign = +1;
                  }
                  else if(cmp > 0)
                  {
                    Subtraction(head1, tail1, head2, tail2, &reshead, &restail);
                    res_sign = sign1;
                  }
                  else
                  {
                    Subtraction(head2, tail2, head1, tail1, &reshead, &restail);
                    res_sign = sign2;
                  }
                }

                printf("%s %c %s = ", argv[1], argv[2][0], argv[3]);

                if(res_sign == -1 && !(reshead->data == 0 && reshead->next == NULL))
                printf("-");

                print_list(reshead);
                break;
        case 'x' :
        case 'X' :
                Multiplication(head1,tail1,head2,tail2,&reshead,&restail);

                res_sign = (sign1 == sign2) ? +1 : -1;

                printf("%s %c %s = ", argv[1], argv[2][0], argv[3]);

                if(res_sign == -1 && !(reshead->data == 0 && reshead->next == NULL))
                printf("-");

                print_list(reshead);
                break;
        case '/' : 
                Division(head1,tail1,head2,tail2,&reshead,&restail);

                res_sign = (sign1 == sign2) ? +1 : -1;

                printf("%s %c %s = ", argv[1], argv[2][0], argv[3]);

                if(res_sign == -1 && !(reshead->data == 0 && reshead->next == NULL))
                printf("-");

                print_list(reshead);
                break;
        case '%' :
                Modulus(head1, tail1, head2, tail2, &reshead, &restail);
                
                printf("%s %c %s = ", argv[1], argv[2][0], argv[3]);

                 if (reshead == NULL)
                 {
                  printf("0\n");
                  break;
                 }

                if (sign1 == -1 && !(reshead->data == 0 && reshead->next == NULL))
                printf("-");

                print_list(reshead);
                break;
         default :
         printf("\033[31mWrong operator selected!! Enter valid operator('+','-','*','/','^','%%')\033[0m\n");

    }
    return SUCCESS;
}

/*Logic to perform Addition operation*/
int Addition(Dl_list *head1,Dl_list *tail1,Dl_list *head2,Dl_list *tail2,Dl_list **reshead,Dl_list **restail)
{
    int res,carry = 0;
    while(tail1 != NULL || tail2 != NULL)
    {
        int digit1 = 0, digit2 = 0;
        
        if(tail1 != NULL)
        {
            digit1 = tail1->data;
            tail1 = tail1->prev;
        }

        if(tail2 != NULL)
        {
            digit2 = tail2->data;
            tail2 = tail2->prev;
        }
        res = digit1 + digit2 + carry;
         
        // updating carry;
        if(res > 9)
            carry = 1;
        else
            carry = 0;
        
        insert_at_first(reshead,restail,res%10);
    }

    if(carry)
    {
       insert_at_first(reshead,restail,carry); 
    }
    return SUCCESS;

}

/*Logic to perform Subtraction operation*/
int Subtraction(Dl_list *head1,Dl_list *tail1,Dl_list *head2,Dl_list *tail2,Dl_list **reshead,Dl_list **restail)
{
     int res = 0 ,borrow = 0;

    while(tail1 != NULL || tail2 != NULL)
    {
        int digit1 = 0, digit2 = 0;

        if(tail1 != NULL)
        {
            digit1 =  tail1->data;
            tail1 = tail1->prev;
        }
        if (tail2 != NULL)
        {
            digit2 = tail2->data;
            tail2 = tail2->prev;
        }
        
        digit1 = digit1 - borrow;
        if(digit1 < digit2)
        {
            digit1 += 10;
            borrow = 1; 
        }
        else
        {
            borrow = 0;
        }

        res = digit1 - digit2;

        insert_at_first(reshead,restail,res);
    }
    return SUCCESS;
}

/*Logic to perform Multiplication operation*/
int Multiplication(Dl_list *head1, Dl_list *tail1, Dl_list *head2, Dl_list *tail2,Dl_list **reshead, Dl_list **restail)
{
    // result = 0
    insert_at_first(reshead, restail, 0);

    int shift = 0;

    while(tail2 != NULL)
    {
        // temp = current result
        Dl_list *tempHead = *reshead;
        Dl_list *tempTail = *restail;

        // new = multiplication result
        Dl_list *newHead = NULL, *newTail = NULL;

        Dl_list *temp1 = tail1;
        int carry = 0;

        // multiply
        while(temp1 != NULL)
        {
            int prod = temp1->data * tail2->data + carry;

            insert_at_first(&newHead, &newTail, prod % 10);
            carry = prod / 10;

            temp1 = temp1->prev;
        }

        if(carry)
            insert_at_first(&newHead, &newTail, carry);

        //making alignment proper so that addition can be performed properly
        for(int i = 0; i < shift; i++)
        {
            insert_at_last(&newHead, &newTail, 0);
        }

        // result = temp + new
        Dl_list *finalHead = NULL, *finalTail = NULL;

        Addition(tempHead, tempTail, newHead, newTail, &finalHead, &finalTail);

        *reshead = finalHead;
        *restail = finalTail;

        shift++;
        tail2 = tail2->prev;
    }
    return SUCCESS;
}

// /*Logic to perform Division operation*/

int Division(Dl_list *head1, Dl_list *tail1,Dl_list *head2, Dl_list *tail2,Dl_list **reshead, Dl_list **restail)
{
    if (is_zero(head2))
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    }

    if (compare(head1, head2) < 0)
    {
        insert_at_last(reshead, restail, 0);
        return SUCCESS;
    }

    if (compare(head1, head2) == 0) 
    {
        insert_at_last(reshead, restail, 1);
        return SUCCESS;
    }

    Dl_list *temp = head1;
    Dl_list *head_OPR1 = NULL, *tail_OPR1 = NULL;

    insert_at_last(&head_OPR1, &tail_OPR1, temp->data);
    temp = temp->next;

    while (temp && compare(head_OPR1, head2) < 0)
    {
        insert_at_last(&head_OPR1, &tail_OPR1, temp->data);
        temp = temp->next;

        remove_pre_zeros(&head_OPR1);
    }

    while (temp || compare(head_OPR1, head2) >= 0)
    {
        int count = 0;

        while (compare(head_OPR1, head2) >= 0)
        {
            Dl_list *new_head = NULL, *new_tail = NULL;

            Subtraction(head_OPR1, tail_OPR1, head2, tail2, &new_head, &new_tail);

            remove_pre_zeros(&new_head);

            free_list(&head_OPR1, &tail_OPR1);

            head_OPR1 = new_head;
            tail_OPR1 = new_tail;

            count++;
        }

        if (count == 0)
        {
            insert_at_last(reshead, restail, 0);
        }
        else
        {
            int digits[20], i = 0;

            while (count > 0)
            {
                digits[i++] = count % 10;
                count /= 10;
            }

            for (int j = i - 1; j >= 0; j--)
            {
                insert_at_last(reshead, restail, digits[j]);
             }
        }

        if (temp)
        {
            insert_at_last(&head_OPR1, &tail_OPR1, temp->data);
            temp = temp->next;

            remove_pre_zeros(&head_OPR1);   
        }

        remove_pre_zeros(&head_OPR1);
    }

    remove_pre_zeros(reshead);
    return SUCCESS;
}

/*Logic to perform Moduls operation*/
int Modulus(Dl_list *head1,Dl_list *tail1,Dl_list *head2,Dl_list *tail2,Dl_list **reshead,Dl_list **restail)
{
    //operand2 (divisor) is 0
    if (is_zero(head2))
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    }

    // operand1 (dividend) is 0
    if (is_zero(head1))
    {
        insert_at_last(reshead, restail, 0);
        return SUCCESS;
    }

    // operand1 < operand2
    if (compare(head1, head2) == -1)
    {
        Dl_list *curr = head1;
        while (curr != NULL)
        {
            insert_at_last(reshead, restail, curr->data);
            curr = curr->next;
        }
        return SUCCESS;
    }

    Dl_list *temp_head = head1;
    Dl_list *temp_tail = tail1;

    int first = 1;

    while (compare(temp_head, head2) >= 0)
    {
    
        Dl_list *new_head = NULL, *new_tail = NULL;

        Subtraction(temp_head, temp_tail, head2, tail2, &new_head, &new_tail);

        //to removing leading zeros.
        while (new_head && new_head->data == 0 && new_head->next != NULL)
        {
            Dl_list *rmv = new_head;
            new_head = new_head->next;
            new_head->prev = NULL;
            free(rmv);
        }

        // Free old temp list except first iteration
        if (!first)
        {
            free_list(&temp_head, &temp_tail);
        }

        temp_head = new_head;
        temp_tail = new_tail;

        first = 0;
    }
    // Final remainder
    *reshead = temp_head;
    *restail = temp_tail;

    return SUCCESS;
 
}
