#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void sort_by_name(AddressBook *addressBook)
{
    int i,j;
    Contact temp;
    for(i =0; i< (addressBook-> contactCount) - 1; i++)
    {
        for(j = 0; j< (addressBook-> contactCount) -i -1; j++)
        {
            if(strcasecmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0)
            {
               temp = addressBook->contacts[j];
               addressBook->contacts[j] = addressBook->contacts[j + 1];
               addressBook->contacts[j + 1] = temp;
            }
        }
    }
}
void sort_by_phone(AddressBook *addressBook)
{
    int i,j;
    Contact temp;
    for(i =0; i< (addressBook-> contactCount) - 1; i++)
    {
        for(j = 0; j< (addressBook-> contactCount) -i -1; j++)
        {
            if(strcasecmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0)
            {
               temp = addressBook->contacts[j];
               addressBook->contacts[j] = addressBook->contacts[j + 1];
               addressBook->contacts[j + 1] = temp;
            }
        }
    }
}
void sort_by_email(AddressBook *addressBook)
{
    int i,j;
    Contact temp;
    for(i =0; i< (addressBook-> contactCount) - 1; i++)
    {
        for(j = 0; j< (addressBook-> contactCount) -i -1; j++)
        {
            if(strcasecmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0)
            {
               temp = addressBook->contacts[j];
               addressBook->contacts[j] = addressBook->contacts[j + 1];
               addressBook->contacts[j + 1] = temp;
            }
        }
    }
}
void listContacts(AddressBook *addressBook, int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    int i;
    switch (sortCriteria) {
        case 1:
            sort_by_name(addressBook);
            break;
        case 2:
            sort_by_phone(addressBook);
            break;
        case 3:
            sort_by_email(addressBook);
            break;
        default:
            printf("Invalid input!\n");
            return;
    }
    for (i = 0; i < addressBook->contactCount; i++) {
    printf("%s %s %s\n", addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    printf("\n");
}

    
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}


void createContact(AddressBook *addressBook)
{
	/* Define the logic to create a Contacts */
if(addressBook->contactCount >= MAX_CONTACTS)
{
   printf("Maximum limit reached\n");
   return;
}

Contact new_contact;              

printf("Enter the name: ");
scanf(" %[^\n]", new_contact.name);
for(int i = 0; new_contact.name[i] != '\0'; i++)
{
    if(!((new_contact.name[i] >= 65 && new_contact.name[i] <= 90 ) || (new_contact.name[i] >= 97 && new_contact.name[i] <= 122 ) || new_contact.name[i] == ' '))
    {
        printf("Enter name in valid format!\n");
        return;
    }
}
int count = 0;
printf("Enter mobile number: ");
scanf(" %[^\n]", new_contact.phone);
for(int i = 0; new_contact.phone[i] != '\0'; i++)
{
    if(!(new_contact.phone[i] >= 48 && new_contact.phone[i] <= 57 ))
    {
        printf("Enter phone number in valid format!\n");
        return;
    }
    count++;
}
if( count!= 10)
{
    printf("Enter phone number in 10 digit format!\n");
    return;
}

int flag1 = 0, flag2 = 0;
printf("Enter email: ");
scanf(" %[^\n]", new_contact.email);
for(int i = 0; new_contact.email[i] != '\0'; i++)
{
    if(new_contact.email[i] == ' ')
    {
        printf("Email must not contain spaces\n");
        return;
    }
    if(new_contact.email[i] == '@')
        flag1 = 1;
    if(new_contact.email[i] == '.')
        flag2 = 1;
}
if((flag1 && flag2) == 0)
{
    printf("Enter Email in valid format with '@' and '.'\n");
    return;
}

addressBook->contacts[addressBook->contactCount++] = new_contact;
}

void searchContact(AddressBook *addressBook) 
{
    /* Define the logic for search */
    char str[20];
    int temp, i, flag = 0;
    printf("In which format you want to search: \n1. Name\n2. Phone\n3. Email\n");
    scanf("%d", &temp);

    switch(temp)
    {
        case 1:
        printf("Enter the name you want to search: ");
        scanf(" %[^\n]", str);
        for(i = 0; i < addressBook -> contactCount; i++)
        {
            if(strcasestr(addressBook -> contacts[i].name, str) != 0 )
            {
                flag = 1;
                printf("%s\n", addressBook -> contacts[i].name);
                printf("%s\n", addressBook -> contacts[i].phone);
                printf("%s\n", addressBook -> contacts[i].email);
                printf("\n");
            }
        }
        break;

        case 2:
        printf("Enter the phone you want to search: ");
        scanf(" %[^\n]", str);
        for(i = 0; i < addressBook -> contactCount; i++)
        {
            if(strcasestr(addressBook -> contacts[i].phone, str) != 0 )
            {
                flag = 1;
                printf("%s\n", addressBook -> contacts[i].name);
                printf("%s\n", addressBook -> contacts[i].phone);
                printf("%s\n", addressBook -> contacts[i].email);
                printf("\n");
            }
        }
        break;

        case 3:
        printf("Enter the email you want to search: ");
        scanf(" %[^\n]", str);
        for(i = 0; i < addressBook -> contactCount; i++)
        {
            if(strcasestr(addressBook -> contacts[i].email, str) != 0 )
            {
                flag = 1;
                printf("%s\n", addressBook -> contacts[i].name);
                printf("%s\n", addressBook -> contacts[i].phone);
                printf("%s\n", addressBook -> contacts[i].email);
                printf("\n");
            }
        }
        break;

        default:
        printf("Invalid Input\n");
        flag = 2;
        break;
    }

    if(flag == 0)
    printf("Contact is not found\n");
    
}

void editContact(AddressBook *addressBook)
{
    int i, temp, flag = 0;
    printf("How do you want to search the contact to edit?\n1. Name\n2. Number\n3. Email\n");
    scanf("%d", &temp);
    char str[50];   

    switch (temp)
    {
        case 1:
            printf("Enter the name you want to edit: ");
            scanf(" %[^\n]", str);
            for (i = 0; i < addressBook->contactCount; i++) {
                if (strcasestr(addressBook->contacts[i].name, str) != 0) 
                {
                    printf("Contact found\n");
                    flag = 1;
                    break;
                }
            }
            break;

        case 2:
            printf("Enter the number you want to edit: ");
            scanf(" %[^\n]", str);
            for (i = 0; i < addressBook->contactCount; i++) {
                if (strcasestr(addressBook->contacts[i].phone, str) != 0) 
                {
                    printf("Contact found\n");
                    flag = 1;
                    break;
                }
            }
            break;

        case 3:
            printf("Enter the email you want to edit: ");
            scanf(" %[^\n]", str);
            for (i = 0; i < addressBook->contactCount; i++) {
                if (strcasestr(addressBook->contacts[i].email, str) != 0) 
                {
                    printf("Contact found\n");
                    flag = 1;
                    break;
                }
            }
            break;

        default:
            printf("Invalid input!\n");
            flag = 2;
            break;
    }

    if (flag == 1) {
        printf("Edit name: ");
        scanf(" %[^\n]", addressBook->contacts[i].name);
        for (int j = 0; addressBook->contacts[i].name[j] != '\0'; j++) {
            if (!((addressBook->contacts[i].name[j] >= 'A' && addressBook->contacts[i].name[j] <= 'Z') ||
                  (addressBook->contacts[i].name[j] >= 'a' && addressBook->contacts[i].name[j] <= 'z') ||
                   addressBook->contacts[i].name[j] == ' ')) {
                printf("Enter name in valid format!\n");
                return;
            }
        }

        printf("Edit phone: ");
        scanf(" %[^\n]", addressBook->contacts[i].phone);
        int count = 0;
        for (int j = 0; addressBook->contacts[i].phone[j] != '\0'; j++) {
            if (!(addressBook->contacts[i].phone[j] >= '0' && addressBook->contacts[i].phone[j] <= '9')) {
                printf("Enter phone number in valid format!\n");
                return;
            }
            count++;
        }
        if (count != 10) {
            printf("Enter phone number in 10 digit format!\n");
            return;
        }

        
        printf("Edit email: ");
        scanf(" %[^\n]", addressBook->contacts[i].email);
        int flag1 = 0, flag2 = 0;
        for (int j = 0; addressBook->contacts[i].email[j] != '\0'; j++) {
            if (addressBook->contacts[i].email[j] == ' ') {
                printf("Email must not contain spaces\n");
                return;
            }
            if (addressBook->contacts[i].email[j] == '@') flag1 = 1;
            if (addressBook->contacts[i].email[j] == '.') flag2 = 1;
        }
        if ((flag1 && flag2) == 0) {
            printf("Enter Email in valid format with '@' and '.'\n");
            return;
        }

        printf("Contact updated successfully!\n");
    }
    else if (flag == 0) {
        printf("Contact not found\n");
    }
}


void deleteContact(AddressBook *addressBook)
{
	/* Define the logic for deletecontact */
    char name[20];
    printf("Enter the name you want to delete:");
    scanf(" %[^\n]", name);
    int i, j, flag = 0;

    for(i= 0; i < addressBook->contactCount ; i++)
    {
     if((strcasestr(addressBook -> contacts[i].name, name)) != 0)
     {
        flag = 1;
        for(j = i; j < addressBook -> contactCount; j++)
        {
          addressBook -> contacts[j] = addressBook -> contacts[j+1];
        }
        addressBook -> contactCount--;

     break;
     }
    }
    if(flag == 1)
    printf("Contact found and deleted\n");
    else
    printf("Contact not found!\n");
}
