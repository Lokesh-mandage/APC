#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
  //to traverse the original operands
  node *temp1 = tail1;
  node *temp2 = tail2;

  //to find the first nodes of both linked lists
  node *head1 = tail1;
  node *head2 = tail2;

  int len1 = 0, len2 = 0;
  int i, j;

  //Moves from the tail to the first node opr1
  while (head1 != NULL && head1->prev != NULL)
    head1 = head1->prev;

  //same for oprand2
  while (head2 != NULL && head2->prev != NULL)
     head2 = head2->prev;

  //calculate length
  len1 = list_len(head1);
  len2 = list_len(head2);

  int *num1 = calloc(len1, sizeof(int));
  int *num2 = calloc(len2, sizeof(int));
  int *result = calloc(len1 + len2, sizeof(int)); //allocate space for multiplication result

  //checks three memory failed
  if (num1 == NULL || num2 == NULL || result == NULL)
  {
    printf("Memory allocation failed\n");
    free(num1);
    free(num2);
    free(result);
    return;
  }

  //original order traversing
  for (i = len1 - 1; i >= 0; i--)
  {
    num1[i] = temp1->data;
    temp1 = temp1->prev;
  }

  for (i = len2 - 1; i >= 0; i--)
  {
    num2[i] = temp2->data;
    temp2 = temp2->prev;
  }
  
    //multi inner & outer
  for (i = len1 - 1; i >= 0; i--)
  {
    int carry = 0;

    for (j = len2 - 1; j >= 0; j--)
    {
        int sum = num1[i] * num2[j] + result[i + j + 1] + carry;

        result[i + j + 1] = sum % 10;
        carry = sum / 10;
    }
    result[i] += carry;
  }

  for (i = 0; i < len1 + len2; i++)
  {
    if (insert_last(headR, tailR, result[i]) == FAILURE)
    {
        printf("Memory allocation failed\n");
        delete_list(headR, tailR);
        break;
    }
  }

  remove_pre_zeros(headR);

  free(num1);
  free(num2);
  free(result);
}
