#include "apc.h"
#include <ctype.h>

int num(char *s)
{
    int i = 0;

    /* Optional sign */
    if (s[i] == '+' || s[i] == '-')
    {
        i++;
    }

    /* At least one digit */
    if (s[i] == '\0')
    {
        return FAILURE;
    }

    /* Check all characters */
    for (; s[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)s[i]))
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}
/* CLA vlidation*/
int cla_validation(int argc, char *argv[])
{
    // Check number of command line arguments
    if (argc != 4)
    {
        return FAILURE;
    }

    // Check first operand
    if (num(argv[1]) == FAILURE)
    {
        return FAILURE;
    }

    // Check operator length
    if (strlen(argv[2]) != 1)
    {
        return FAILURE;
    }

    // Check valid operator
    if (argv[2][0] != '+' && argv[2][0] != '-' && argv[2][0] != '*' && argv[2][0] != 'x' && argv[2][0] != 'X' && argv[2][0] != '/')
    {
        printf("Error: Unsupported operator '%s'.\n", argv[2]);
        printf("Supported operators: +  -  x  *  /\n");
        return FAILURE;
    }

    // Check second operand
    if (num(argv[3]) == FAILURE)
    {
        printf("Error: Invalid second operand.\n");
        printf("Please enter a valid integer.\n");
        return FAILURE;
    }

    return SUCCESS;
}

int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));

    if (new == NULL)
    {
        return FAILURE;
    }

    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        new->prev = *tail;
        (*tail)->next = new;

        *tail = new;
    }

    return SUCCESS;
}
int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));

    if (new == NULL)
    {
        printf("Memory allocation failed\n");
        return FAILURE;
    }

    new->next = *head;
    new->prev = NULL;
    new->data = data;

    if (*head == NULL && *tail == NULL)
    {
        *head = *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }
}

//
void create_list(char *opr, node **head, node **tail)
{
    int i = 0;

    // Skip positive or negative sign
    if (opr[i] == '+' || opr[i] == '-')
    {
        i++;
    }

    // Skip leading zeroes
    while (opr[i] == '0' && opr[i + 1] != '\0')
    {
        i++;
    }

    // Insert only numeric digits
    while (opr[i] != '\0')
    {
        insert_last(head, tail, opr[i] - '0');
        i++;
    }
}
int delete_list(node **head, node **tail)
{
    while (*head != NULL)
    {
        node *temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    *head = *tail = NULL;
}
void print_list(node *head)
{
    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}
