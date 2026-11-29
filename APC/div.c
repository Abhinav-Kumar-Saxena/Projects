#include "apc.h"

void division(node *head1, node *tail2, node **headR, node **tailR)
{
    if (tail2->data == 0 && tail2->prev == NULL)// to Checks division by zero.
    {
        printf("Error: Division by zero is not allowed.\n");
        return;
    }
    int count = 0;
    node *temp_head = NULL, *temp_tail = NULL;
    node *add_head = NULL, *add_tail = NULL;

    if (head1 == NULL || tail2 == NULL)
        return;

    insert_first(&temp_head, &temp_tail, 0);

    while (1)//	Repeats addition until quotient is found.
    {
        add_head = NULL;
        add_tail = NULL;

        addition(temp_tail, tail2, &add_head, &add_tail);//Adds divisor to accumulated value.

        if (compare_list(add_head, head1) == OPERAND1)//Compares accumulated value with dividend.
        {
            delete_list(&add_head, &add_tail);
            break;
        }

        count++;

        delete_list(&temp_head, &temp_tail);//	Frees temporary linked-list memory.
        temp_head = add_head;
        temp_tail = add_tail;

        if (compare_list(temp_head, head1) == SAME)
        {
            break;
        }
    }
    insert_first(headR, tailR, count);//Stores quotient in result list.
    delete_list(&temp_head, &temp_tail);
}
