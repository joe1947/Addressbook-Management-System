#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook)
{
    FILE *fptr = fopen("contacts.csv", "w"); 
    if (fptr == NULL) 
    {
        printf("Error opening file for writing!\n");
        return;
    }

    for (int i = 0; i < addressBook->contactCount; i++) {
        fprintf(fptr, "%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }

    fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fptr = fopen("contacts.csv", "r"); 
     if (fptr == NULL)
    {
        return;
    }

    while (fscanf(fptr, "%49[^,],%19[^,],%49[^\n]\n",addressBook->contacts[addressBook->contactCount].name,addressBook->contacts[addressBook->contactCount].phone,addressBook->contacts[addressBook->contactCount].email) == 3) 
    {
        addressBook->contactCount++;
        if (addressBook->contactCount >= MAX_CONTACTS) 
        {
        printf("Contacts full!");
        break;
        }
    }

    fclose(fptr);
}
