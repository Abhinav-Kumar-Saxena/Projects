#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    int carry = 0;

    while (tail1 != NULL && tail2 != NULL) //Adding when both operands have digits 
    {
        int sum = tail1->data +tail2->data +carry;

        insert_first(headR, tailR, sum % 10);

        if (sum > 9)
        {
            carry = 1;
        }
        else
        {
            carry = 0;
        }

        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }

    while (tail1 != NULL)// for remaining digit of operand 1
    {
        int sum = tail1->data + carry;

        insert_first(headR, tailR, sum % 10);

        if (sum > 9)
        {
            carry = 1;
        }
        else
        {
            carry = 0;
        }

        tail1 = tail1->prev;
    }
    while (tail2 != NULL) // for remaining digit of operand 2
    {
        int sum = tail2->data + carry;

        insert_first(headR, tailR, sum % 10);

        if (sum > 9)
        {
            carry = 1;
        }
        else
        {
            carry = 0;
        }

        tail2 = tail2->prev;
    }
    if (carry == 1) // for the last remaining carry
    {
        insert_first(headR, tailR, 1);
    }

}
