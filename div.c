
#include "apc.h"

// Compare two positive linked list numbers
static int compare_numbers(node *head1, node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    while (head1 != NULL && head2 != NULL)
    {
        if (head1->data > head2->data)
            return 1;

        if (head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}

// Remove leading zeros from a temporary list
static void trim_zeros(node **head, node **tail)
{
    while (*head != NULL &&
           (*head)->data == 0 &&
           (*head)->next != NULL)
    {
        node *temp = *head;

        *head = temp->next;
        (*head)->prev = NULL;

        free(temp);
    }

    if (*head == NULL)
        *tail = NULL;
}

// Subtract head2 from head1      // Assumption: head1 >= head2
static int subtract_numbers(node **head1, node **tail1,
                            node *head2)
{
    node *temp1 = *tail1;
    node *temp2 = head2;

    while (temp2 != NULL && temp2->next != NULL)
        temp2 = temp2->next;

    node *newHead = NULL;
    node *newTail = NULL;

    int digit1, digit2;
    int borrow = 0;
    int sub;

    while (temp1 != NULL || temp2 != NULL)
    {
        if (temp1 != NULL)
        {
            digit1 = temp1->data;
            temp1 = temp1->prev;
        }
        else
        {
            digit1 = 0;
        }

        if (temp2 != NULL)
        {
            digit2 = temp2->data;
            temp2 = temp2->prev;
        }
        else
        {
            digit2 = 0;
        }

        digit1 = digit1 - borrow;
        borrow = 0;

        if (digit1 < digit2)
        {
            digit1 += 10;
            borrow = 1;
        }

        sub = digit1 - digit2;

        if (insert_first(&newHead, &newTail, sub) == FAILURE)
        {
            delete_list(&newHead, &newTail);
            return FAILURE;
        }
    }

    trim_zeros(&newHead, &newTail);

    delete_list(head1, tail1);

    *head1 = newHead;
    *tail1 = newTail;

    return SUCCESS;
}

// Division operation
void division(node *head1, node *head2,node **headR, node **tailR)
{
    node *temp = head1;

    node *remHead = NULL;
    node *remTail = NULL;

    int quotient_digit;

    // Check division by zero
    node *check = head2;

    while (check != NULL && check->data == 0)
        check = check->next;

    if (check == NULL)
    {
        printf("Error: Division by zero\n");
        return;
    }

    // Long division
    while (temp != NULL)
    {
        // Bring down the next digit
        if (insert_last(&remHead, &remTail,temp->data) == FAILURE)
        {
            printf("Memory allocation failed\n");
            delete_list(&remHead, &remTail);
            delete_list(headR, tailR);
            return;
        }

        trim_zeros(&remHead, &remTail);

        quotient_digit = 0;

        // Repeated subtraction
        while (compare_numbers(remHead, head2) >= 0)
        {
            if (subtract_numbers(&remHead, &remTail,head2) == FAILURE)
            {
                printf("Memory allocation failed\n");
                delete_list(&remHead, &remTail);
                delete_list(headR, tailR);
                return;
            }

            quotient_digit++;
        }

        // Store quotient digit
        if (insert_last(headR, tailR,quotient_digit) == FAILURE)
        {
            printf("Memory allocation failed\n");
            delete_list(&remHead, &remTail);
            delete_list(headR, tailR);
            return;
        }

        temp = temp->next;
    }

    // Remove leading zeros from quotient
    remove_pre_zeros(headR);

    // Free temporary remainder
    delete_list(&remHead, &remTail);
}