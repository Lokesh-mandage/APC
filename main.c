
#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    // Step 1: Validate command line arguments
    if (cla_validation(argc, argv) == FAILURE)
    {
        return FAILURE;
    }

    // Step 2: Create linked lists for both operands
    create_list(argv[1], &head1, &tail1);
    create_list(argv[3], &head2, &tail2);

    // Step 3: Remove leading zeros
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    // Step 4: Get operator
    char oper = argv[2][0];

    // Step 5: Perform arithmetic operation
    switch (oper)
    {
        case '+':
            addition(tail1, tail2, &headR, &tailR);
            break;

        case '-':
            subtraction(tail1, tail2, &headR, &tailR);
            break;

        case 'x':
        case 'X':
            multiplication(tail1, tail2, &headR, &tailR);
            break;

        case '/':
            // Check division by zero
            {
                node *temp = head2;

                while (temp != NULL && temp->data == 0)
                    temp = temp->next;

                if (temp == NULL)
                {
                    printf("Error: Division by zero\n");
                    delete_list(&head1, &tail1);
                    delete_list(&head2, &tail2);
                    return FAILURE;
                }
            }

            division(head1, head2, &headR, &tailR);
            break;

        default:
            printf("Invalid operator\n");
            break;
    }

    // Step 6: Print result
    if (headR != NULL)
    {
        print_list(headR);
    }

    // Step 7: Free all linked lists
    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return SUCCESS;
}
