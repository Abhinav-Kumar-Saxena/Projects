/*
Name: Abhinav Kumar Saxena
Date: 15-11-26
Project Title: Arbitrary Precision Calculator (APC)

Developed an Arbitrary Precision Calculator (APC) using C to perform arithmetic operations on large numbers.
Implemented addition, subtraction, multiplication, and division.
Used doubly linked lists to handle numbers beyond standard data type limits.
Implemented positive and negative number handling.
Applied dynamic memory allocation, pointers, and data structures.
*/
#include "apc.h"
int main(int argc, char *argv[])
{
	node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;

	// Validation

	if (cla_validation(argc, argv) == FAILURE)
	{
		printf("Not Valid Formate \n");

		printf("USE: ./a.out (number) (operator) (number)");
		return FAILURE;
	}

	create_list(argv[1], &head1, &tail1);
	create_list(argv[3], &head2, &tail2);

	int sign1 = 1, sign2 = 1, res_sign = 1;

	if (*argv[1] == '-' || *argv[1] == '+')
	{
		if (*argv[1] == '-')
		{
			sign1 = -1;
		}
	}
	if (*argv[3] == '-' || *argv[3] == '+')
	{
		if (*argv[3] == '-')
		{
			sign2 = -1;
		}
	}

	char oper = argv[2][0];
	switch (oper)
	{
	case '+':
		if (sign1 == sign2)
		{
			addition(tail1, tail2, &headR, &tailR);
			res_sign = sign1;
		}
		else if (sign1 != sign2)
		{
			if (compare_list(head1, head2) == OPERAND1)
			{
				subtraction(tail1, tail2, &headR, &tailR);
				res_sign = sign1;
			}
			else if (compare_list(head1, head2) == OPERAND2)
			{
				subtraction(tail2, tail1, &headR, &tailR);
				res_sign = sign2;
			}
			else
			{
				insert_first(&headR, &tailR, 0);
			}
		}
		printf("Addition is : ");
		break;

	case '-':
		if (sign1 == sign2)
		{
			if (compare_list(head1, head2) == OPERAND1)
			{
				subtraction(tail1, tail2, &headR, &tailR);
				res_sign = sign1;
			}
			else if (compare_list(head1, head2) == OPERAND2)
			{
				subtraction(tail2, tail1, &headR, &tailR);
				res_sign = -sign1;
			}
			else
			{
				insert_first(&headR, &tailR, 0);
			}
		}
		else if (sign1 != sign2)
		{

			addition(tail1, tail2, &headR, &tailR);
			res_sign = sign1;
		}
		printf("Subtraction is : ");
		break;
	case 'x':
	case 'X':
		res_sign = sign1 * sign2;
		multiplication(tail1, tail2, &headR, &tailR);
		printf("Multiplication is : ");
		break;
	case '/':
		res_sign = sign1 * sign2;
		division(head1, tail2, &headR, &tailR);
		printf("Division is : ");
		break;

		break;

	default:
		printf("Invalid operator\n");
	}
	if (res_sign == -1 && headR != NULL && headR->data != 0)
	{
		printf("-");
	}
	print_list(headR);

	// to delete all the list
	delete_list(&head1, &tail1);
	delete_list(&head2, &tail2);
	delete_list(&headR, &tailR);
}
