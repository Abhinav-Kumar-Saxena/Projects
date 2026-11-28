#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)// to save the data in the file .
{
    FILE *fptr= fopen("contact.csv","w");
   
   fprintf(fptr,"#%d\n",addressBook->contactCount);

    for (int i=0; i<addressBook->contactCount;i++)
    {
        fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fptr);

  
}

void loadContactsFromFile(AddressBook *addressBook)// to read the data from the file to terminal.
{
     FILE *fptr=fopen ("contact.csv","r");
      
     if (fptr==NULL)
     {
        perror("");
        return ;
     }

     fscanf(fptr, "#%d\n", &addressBook->contactCount);
     
     for (int i=0;i<addressBook->contactCount;i++)
     {
        fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
     }
     fclose(fptr);
}
