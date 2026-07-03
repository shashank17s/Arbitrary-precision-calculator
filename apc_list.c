#include<stdio.h>
#include<stdlib.h>
#include "header.h"

int insert_at_first(Dl_list **head,Dl_list **tail,int data)
{
    Dl_list *new = malloc(sizeof(Dl_list));

    if(new == NULL)
       return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if(*head == NULL)
    {
        *head = *tail = new;
         return SUCCESS;
    }
    else
    {
        (*head)->prev = new;
         new->next = *head;
        *head = new;
        return SUCCESS;
    }    
}
int insert_at_last(Dl_list **head,Dl_list **tail,int data)
{
    Dl_list* new = malloc(sizeof(Dl_list));

    if(new == NULL)
     return FAILURE;
    
     new->data = data;
     new->prev = NULL;
     new->next = NULL;

    if(*tail == NULL)
    {
        *head = *tail = new;
        return SUCCESS;
    }
    else
    {
       (*tail)->next = new;
       new->prev = *tail;
       *tail = new;
    }
    return SUCCESS;
}

/*Function used to free list*/
void free_list(Dl_list **head, Dl_list **tail)
{
    Dl_list *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;  // since list is now empty
}

/*Logic to print list*/
void print_list(Dl_list *head)
{
    //To skip leading zeros.
    while (head != NULL && head->data == 0)
    {
        head = head->next;
    }

    if(head == NULL)
    {
        printf("0\n");
        return;
    }

    while(head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}

/*Logic to comapre two operands*/
int compare(Dl_list*head1,Dl_list* head2)
{

    Dl_list *l1 = head1;
    Dl_list*l2 = head2;

    // comparing the length of 2 list
    while(l1 != NULL && l2 != NULL)
    {
        l1 = l1->next;
        l2 = l2->next;
    }
    if(l1 != NULL) // if list one is greater.
     return 1;
    if(l2 != NULL)
     return -1;  // if list two is greater.

    //When both the lists are equal.
    while(head1 != NULL && head2 != NULL)
    {
        if(head1->data > head2->data)
         return 1;
        else if(head1->data < head2->data)
         return -1;

         head1 = head1->next;
         head2 = head2->next;
    }
    return 0;
}

/* function to check operand is 0 */
int is_zero(Dl_list *head)
{
    // Empty list treat as zero
    if (head == NULL)
        return 1;

    while (head != NULL)
    {
        if (head->data != 0)
            return 0;   // Not zero

        head = head->next;
    }

    return 1;  // All digits are 0
}

void remove_pre_zeros(Dl_list **head)
{
    if (*head == NULL)
        return;

    // remove leading zeros but keep at least one digit
    while ((*head)->data == 0 && (*head)->next != NULL)
    {
        Dl_list *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}
