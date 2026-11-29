#include"apc.h"

int compare_list(node *head1, node *head2)
{
    while(head1 != NULL && head1->data == 0)
    {
        head1 = head1->next;
    }
    while(head2 != NULL && head2->data == 0)
    {
        head2 = head2->next;
    }

    if(list_len(head1) > list_len(head2))
    {
        return OPERAND1;
    }
    else if(list_len(head1) < list_len(head2))
    {
        return OPERAND2;
    }
    else
    {
        while(head1 != NULL && head2 != NULL)
        {
            if(head1->data > head2->data)
            {
                return OPERAND1;
            }
            else if(head1->data < head2->data)
            {
                return OPERAND2;
            }
            head1 = head1->next;
            head2 = head2->next;
        }
    }
    return SAME;
}

int list_len(node *head)
{
    int count = 0;
    while(head != NULL)
    {
        count++;
        head = head->next;
    }
    return count;
}