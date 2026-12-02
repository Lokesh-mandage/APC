#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
   node *temp1 = tail1;
   node *temp2 = tail2;
   node *head1 = tail1;
   node *head2 = tail2;

   int digit1, digit2;
   int sub;
   int borrow_flag = 0;
   

   while (head1 != NULL && head1->prev != NULL)
      head1 = head1->prev;

   while (head2 != NULL && head2->prev != NULL)
      head2 = head2->prev;

   int compare = compare_list(head1, head2);

   if (compare == SAME)
   {
     insert_first(headR, tailR, 0);
     return;
   }

   if (compare == OPERAND2)
   {
     node *temp = temp1;
     temp1 = temp2;
     temp2 = temp;

     printf("-");
   }
   
   //moves backward no more digits, it uses zero.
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
      
     //previous digit required borrowing, we reduce the current digit by one.
     if (borrow_flag == 1)
     {
        digit1 = digit1 - 1;
        borrow_flag = 0;
     }

     if (digit1 < digit2)
     {
        digit1 = digit1 + 10;
        borrow_flag = 1;
     }

     sub = digit1 - digit2;

     if (insert_first(headR, tailR, sub) == FAILURE)
     {
        printf("\nMemory allocation failed\n");
        delete_list(headR, tailR);
        return;
     }
   }

   remove_pre_zeros(headR);
}
