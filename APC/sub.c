#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int borrow = 0;
    while (tail1 != NULL)//  subtracting both digits
    {
        int diff = tail1->data - borrow;

        if (tail2 != NULL)
        {
            diff -= tail2->data;
            tail2 = tail2->prev;
        }

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }
        tail1 = tail1->prev;
        insert_first(headR, tailR, diff);// Insert difference in the result list
    }

    while (*headR != NULL && (*headR)->data == 0 && (*headR)->next != NULL)  // for removing pre zeroes from result list
    {
        node *temp = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(temp);
    }
}
