#include "apc.h"
#include <ctype.h>

// Function definitions
int cla_validation(int argc, char *argv[])
{
    int i;

    if (argc != 4)
    {
        printf("Usage: ./a.out operand1 operator operand2\n");
        return FAILURE;
    }

    // validate operand 1
    if (argv[1][0] == '\0')
        return FAILURE;

    // to check curr char is not digit(A)
    for (i = 0; argv[1][i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)argv[1][i]))
        {
            printf("Invalid operand 1\n");
            return FAILURE;
        }
    }

    // validate operand 2
    if (argv[3][0] == '\0')
       return FAILURE;

    for (i = 0; argv[3][i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)argv[3][i]))
        {
            printf("Invalid operand 2\n");
            return FAILURE;
        }
    }

    // validate opertor
    if (strlen(argv[2]) != 1 ||
        (argv[2][0] != '+' &&
         argv[2][0] != '-' &&
         argv[2][0] != 'x' &&
         argv[2][0] != 'X' &&
         argv[2][0] != '/'))
         {
            printf("Invalid operator\n");
            return FAILURE;
         }

        return SUCCESS;
}

// Create Linked List for operand
void create_list(char *opr, node **head, node **tail)
{
    int i;

    for (i = 0; opr[i] != '\0'; i++)
    {  
      //convert numeric char into int
        int digit = opr[i] - '0';

        if (insert_last(head, tail, digit) == FAILURE)
        {
            printf("Memory allocation failed\n");
            delete_list(head, tail);
            return;
        }
    }
}

//Insert node at beginning
int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
        *tail = new;
    else 
      (*head)->prev = new;

    *head = new;

    return SUCCESS;
}

//Insert node at end
int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));

    if (new == NULL)
    return FAILURE;
    
    new->data = data;
    new->next = NULL;
    new->prev = *tail;
    

    if (*head == NULL)
    {
        *head = new;
    } 
    else  
    {
        (*tail)->next = new;
    } 

    *tail = new;
    return SUCCESS;


}


// Delete complete linked list
int delete_list(node **head, node **tail)
{
    node *temp = *head;

    while (temp != NULL)
    {
        node *next = temp->next;

        free(temp);

        temp = next;
    }

    *head = NULL;
    *tail = NULL;

    return SUCCESS;
}

// Print linked list
void print_list(node *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }

    printf("\n");
}

// Find length of linked list
int list_len(node *head)
{
    int len = 0;

    while (head != NULL)
    {
        len++;
        head = head->next;
    }

    return len;
}

// Compare two linked lists
int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    if (len1 > len2)
        return OPERAND1;

    else if (len1 < len2)
        return OPERAND2;

    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return OPERAND1;

        else if (head1->data < head2->data)
            return OPERAND2;

        head1 = head1->next;
        head2 = head2->next;
    }

    return SAME;
}

// Remove leading zeros
void remove_pre_zeros(node **head)
{
    node *temp;

    while (*head != NULL &&
           (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        temp = *head;

        *head = temp->next;

        (*head)->prev = NULL;

        free(temp);
    }
}