#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp_head = NULL, *temp_tail = NULL;
    node *add_head = NULL, *add_tail = NULL;
    node *res_head = NULL, *res_tail = NULL;
    int carry = 0, shift = 0;

    insert_first(&add_head, &add_tail, 0); //inserting digit at the beginning.
    while(tail1 != NULL) //	Traversing first operand digits.
    {
        node *temp1 = tail2;
        while(temp1 != NULL)//	Multiplies second operand digits
        {
            int mul = tail1->data *temp1->data + carry;
            if(mul > 9) //to check whether carry is generated.
            {
                carry = mul / 10;
                mul = mul % 10;
            }
            else
            {
                carry = 0;
            }
            insert_first(&temp_head, &temp_tail, mul);
            temp1 = temp1->prev;
        }
        if(carry != 0) //it	inserts the remaining carry.
        {
            insert_first(&temp_head, &temp_tail, carry);
        }
        carry=0;//Resets carry for next multiplication.

        for(int i = 0; i < shift; i++) //here we appends zeros according to position
        {
            insert_last(&temp_head, &temp_tail, 0); // appends zeros at the end.
        }

        addition(temp_tail, add_tail, &res_head, &res_tail);// adds two partial products.

        delete_list(&add_head, &add_tail); //	Frees temporary linked-list memory.
        delete_list(&temp_head, &temp_tail);//	Frees temporary linked-list memory.

        add_head = res_head;
        add_tail = res_tail;

        res_head = NULL;
        res_tail = NULL;

        tail1 = tail1->prev;
        shift++;
    }

    *headR = add_head;
    *tailR = add_tail;
}
