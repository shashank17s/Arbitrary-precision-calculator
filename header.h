#ifndef HEADER_H
#define HEADER_H

#include<stdio.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct linked_list
{
    int data;
    struct linked_list * prev;
    struct linked_list * next;
}Dl_list;

/*function which insert a node to double linked list*/
int insert_at_first(Dl_list **head,Dl_list **tail,int data);    
int insert_at_last(Dl_list **head,Dl_list **tail,int data);

/*Function to print list*/
void print_list(Dl_list* head);

/*Function used to free list*/
void free_list(Dl_list **head, Dl_list **tail);

/*function which validates the input entered through CLA*/
int validate(int argc ,char *argv[]);

/*function coverts string to integer and stores into linked list*/
int convert_string(char *str,Dl_list **head,Dl_list **tail);

/*function which comapares which opeand is greater*/
int compare(Dl_list*head1,Dl_list*head2);

/* function to check operand is 0 */
int is_zero(Dl_list *head);

/*function to remove leading zeros*/
void remove_pre_zeros(Dl_list **head);

/*function which handels signness and calls calculation operations*/
int Calculator(char *argv[]);

/*The below functions which performs calculator operations*/
int Addition(Dl_list *head1,Dl_list *tail1,Dl_list *head2,Dl_list *tail2,Dl_list **reshead,Dl_list **restail);
int Subtraction(Dl_list *head1,Dl_list *tail1,Dl_list *head2,Dl_list *tail2,Dl_list **reshead,Dl_list **restail);
int Multiplication(Dl_list *head1,Dl_list *tail1,Dl_list *head2,Dl_list *tail2,Dl_list **reshead,Dl_list **restail);
int Division(Dl_list *head1,Dl_list *tail1,Dl_list *head2,Dl_list *tail2,Dl_list **reshead,Dl_list **restail);
int Modulus(Dl_list *head1,Dl_list *tail1,Dl_list *head2,Dl_list *tail2,Dl_list **reshead,Dl_list **restail);


#endif