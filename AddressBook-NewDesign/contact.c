#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <ctype.h>

void listContacts(AddressBook *addressBook) // with this function we listing all the data and before listing it we do bubble shorting on it and then ptrinting
{
    AddressBook *ad = addressBook;

    for (int i = 0; i < ad->contactCount - 1; i++)
    {
        for (int j = 0; j < ad->contactCount - i - 1; j++)
        {
            if (strcmp(ad->contacts[j].name, ad->contacts[j + 1].name) > 0)
            {
                // swap contacts
                Contact temp = ad->contacts[j];
                ad->contacts[j] = ad->contacts[j + 1];
                ad->contacts[j + 1] = temp;
            }
        }
    }
    printf("-----------------------------------------------------------------------------\n");
    printf("|                               ADDRESS BOOK                                |\n");
    printf("-----------------------------------------------------------------------------\n");
    printf("| %-3s | %-25s | %-10s | %-25s |\n", "S.No", "Name", "Phone", "Email");
    printf("-----------------------------------------------------------------------------\n");

    for (int i = 0; i < ad->contactCount; i++)
    {
        printf("|  %-3d | %-25s | %-10s | %-25s |\n",
               i + 1,
               ad->contacts[i].name,
               ad->contacts[i].phone,
               ad->contacts[i].email);
    }
    printf("-----------------------------------------------------------------------------\n");
}

void initialize(AddressBook *addressBook) // here we initialize the loadcontacts function to load in terminal
{
    addressBook->contactCount = 0;

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) // from here we calling the funtion and save the data in the file and exit from the loop
{
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS);              // Exit the program
}

void createContact(AddressBook *addressBook) // here contactcreation is going to do
{
    char str[30], str1[11], str2[30];
    int res, ret, er;
    do
    {
        printf("Enter the name : ");
        scanf(" %s", str);

        res = validate_name(str); // here we check the name is valid or not

    } while (res == 0);

    do
    {
        printf("Enter the phone : ");
        scanf(" %s", str1);

        ret = validate_phone(str1, addressBook); // here we check the phone is valid or not

    } while (ret == 0);

    do
    {
        printf("Enter the email : ");
        scanf(" %s", str2);

        er = validate_email(addressBook, str2); // here we check the email is valid or not

    } while (er == 0);

    strcpy(addressBook->contacts[addressBook->contactCount].name, str);   // after validation we copy the name
    strcpy(addressBook->contacts[addressBook->contactCount].phone, str1); // after validation we copy the phone number
    strcpy(addressBook->contacts[addressBook->contactCount].email, str2); // after validation we copy the email

    addressBook->contactCount++; // after saving the contact increment in the contactcount

    printf("Contact creater succesfully.\n");
}

int searchContact(AddressBook *addressBook) // searching the perticular contact in the database
{
    /* Define the logic for search */

    int choice;

    printf("1.Search by name\n2.Search by phone number\n3.Search  by email.\n4.Go back\n");
    printf("Enter your choice:");

    scanf("%d", &choice);
 

    switch (choice)
    {
    case 1:
        return search_by_name(addressBook); //calling function for search by the name

    case 2:
        return search_by_phone(addressBook); //calling function for search by the phone number

    case 3:
        return search_by_email(addressBook); // calling function for search by the email

    case 4:
        return -1; // here we exit without any operation

    default:
        printf("Invalid choice\n"); // for wrong input
        return -1;
    }
}

void editContact(AddressBook *addressBook)// edit the exist contact
{
    char str[20], str1[11], str2[30];
    int choice;
    int index;

    index = searchContact(addressBook);

    if (index == -1)
    {
        return;
    }

    printf("\n");
    printf("1. Edit Name\n");
    printf("2. Edit Phone\n");
    printf("3. Edit Email\n");
    printf("4. Return without edit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

   

    switch (choice)
    {
    case 1:
        do
        {
            printf("Enter new name: ");
            scanf(" %[^\n]", str);

        } while (validate_name(str) == 0); // for validation of new name

        strcpy(addressBook->contacts[index].name, str);
        printf("Name updated successfully.\n");
        break;

    case 2:
        do
        {
            printf("Enter new phone: ");
            scanf("%s", str1);

        } while (validate_phone(str1, addressBook) == 0);// for validation of new phone number

        strcpy(addressBook->contacts[index].phone, str1);
        printf("Phone updated successfully.\n");
        break;

    case 3:
        do
        {
            printf("Enter new email: ");
            scanf(" %[^\n]", str2);

        } while (validate_email(addressBook, str2) == 0);// for validation of new email

        strcpy(addressBook->contacts[index].email, str2);
        printf("Email updated successfully.\n");
        break;

    case 4:
        return;

    default:
        printf("Invalid choice.\n");
        return;
    }


}

void deleteContact(AddressBook *addressBook) // for deleting the specific contact 
{
    int index = searchContact(addressBook); // for searching the contact

 
    if (index == -1)
    {
        return;
    }

    for (int i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }

    addressBook->contactCount--;


    printf("Contact deleted successfully.\n");
}

int

validate_name(char *name) // here we are checking the input name is valid or not
{

    for (int i = 0; name[i] != '\0'; i++)
    {
        if (!((name[i] >= 'A' && name[i] <= 'Z') ||
         (name[i] >= 'a' && name[i] <= 'z') || 
         (name[i] == ' ') || (name[i] == '.')))
        {
            printf("Invalid name\n");
            return 0;
        }
    }

    return 1; // valid
}

int validate_phone(char *str, AddressBook *addressBook) // here we are checking the input phone number is valid or not
{
    if (strlen(str) != 10)
    {
        printf("Phone no. should contain ten no.s\n");
        return 0;
    }

    for (int i = 0; str[i]; i++)
    {
        if (!(str[i] >= '0' && str[i] <= '9'))
        {
            printf("Enter only numbers.\n");
            return 0;
        }
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(str, addressBook->contacts[i].phone) == 0)
        {
            printf("Number allready exist.\n");
            return 0;
        }
    }

    return 1;
}
int validate_email(AddressBook *addressBook, char *str) // here we are checking the input email is valid or not
{
    int at_count = 0, at_pos = -1, dot_count = 0, dot_pos = -1;
    int len = strlen(str);

    if (len < 5)
    {
        return 0; // s@g.c
    }

    if (!(str[0] >= 'a' && str[0] <= 'z'))
    {
        printf("Email must start with a lowercase letter\n");
        return 0;
    }

    for (int i = 0; str[i]; i++)
    {
        if (str[i] == '@')
        {
            at_pos = i;
            at_count++;
        }
    }

    if ((at_pos < 1) || (at_count != 1))
    {
        printf("Invalid email id!!\n");
        return 0;
    }

    for (int i = at_pos; str[i]; i++)
    {
        if (str[i] == '.')
        {
            dot_pos = i;
            dot_count++;
        }
        else if (!((str[i] >= 'a' && str[i] <= 'z') ||
                   (str[i] >= '0' && str[i] <= '9') ||
                   str[i] == '.' || str[i] == '_' ||
                   str[i] == '-' || str[i] == '@'))
        {
            printf("Invalid email format!!\n");
            return 0;
        }
    }

    if ((dot_pos == -1) || (dot_pos == len - 1) || (dot_count != 1) || (dot_pos == at_pos + 1))
    {
        return 0;
    }

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].email, str) == 0)
        {
            printf("Email already exists\n");
            return 0;
        }
    }

    return 1;
}

void display(AddressBook *addressBook, int i) // after searching to display data in the terminal
{

    printf("-------------------------------------------------------------------\n");
    printf("                           CONTACT                                 \n");
    printf("-------------------------------------------------------------------\n");

    printf("|%-15s     |%-12s     |%-25s |", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
    printf("-------------------------------------------------------------------\n");
}

int search_by_name(AddressBook *addressBook) // for searching  name 
{
    int count = 0;
    int index = 0;
    char str[30];

    printf("Enter the name: ");
    scanf(" %[^\n]", str);

    printf("-------------------------------------------------------------------\n");
    printf("                           CONTACT                                 \n");
    printf("-------------------------------------------------------------------\n");

    for (int i = 0; i < addressBook->contactCount; i++)// for display after searching
    {
        if (strcmp(str, addressBook->contacts[i].name) == 0)
        {
            printf("|%-15s |%-12s |%-25s |\n",
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);

            count++;
            index = i; //returning the index value of the contact
        }
    }
    printf("-------------------------------------------------------------------\n");

    if (count == 0)
    {
        printf("No Contact found.\n");
        return -1;
    }

    if (count > 1)
    {
        printf("Enter the phone number to select.\n");
        return search_by_phone(addressBook);
    }

    return index;
}


int search_by_phone(AddressBook *addressBook)// for searching  phone number
{
    char str[11];

    printf("Enter number to search: ");
    scanf("%s", str);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(str, addressBook->contacts[i].phone) == 0)
        {
            display(addressBook, i);// for display after searching
            return i;//returning the index value of the contact
        }
    }

    printf("Contact Not Found.\n");
    return -1;
}


int search_by_email(AddressBook *addressBook)// for searching  email
{
    char str[30];

    printf("Enter the email to search: ");
    scanf(" %[^\n]", str);

    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(str, addressBook->contacts[i].email) == 0)
        {
            display(addressBook, i);// for display after searching
            return i;//returning the index value of the contact
        }
    }

    printf("Email Not Found.\n");
    return -1;
}