#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;
    
    int digit1, digit2;
    int sum;
    int carry = 0;

    while (temp1 != NULL || temp2 != NULL || carry != 0)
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

       sum = digit1 + digit2 + carry;

       carry = sum / 10;

       int digit = sum % 10;

       if (insert_first(headR, tailR, digit) == FAILURE)
       {
        printf("Memory allocation failed\n");
        delete_list(headR, tailR);
        return;
       }
    }
}
