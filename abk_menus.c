#include "abk.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int idx;
return_t abk_init(abk_t *Book)
{
  Book->list=(contact_detail_t *)calloc(INITIAL_SIZE,sizeof(contact_detail_t));
  if(Book->list==NULL)
  return log_error(K_MEMORY_ALLOCATION_FAILURE,"Memory allocation failed for address book list.\n");
  Book->size=INITIAL_SIZE;
  //Book->count=0; 
  return K_SUCCESS;
}
void create_contact(abk_t *Book)
{
  contact_detail_t contact;
  printf("enter Name: \n");
  scanf(" %[^\n]",contact.name); 
//for unique phone number 
  while(1)
   {
    char temp[NUMBER_SIZE];
    int unique=1;
    printf("enter Phone number: \n");
    scanf(" %[^\n]",temp);
    for(int i=0;i<Book->count;i++)
     {
       if(strcmp(temp,Book->list[i].phone_numbers)==0)
        {
           printf("Phone number already exists. Please enter a different one.\n");
            unique = 0;
            break;
        }
      }
      if(unique)
      {
       strcpy(contact.phone_numbers,temp);
       break;
      }
     }

//for unique Email address
   while(1)
   {
     char temp[EMAIL_SIZE];
     int unique=1;
     printf("enter E-mail Address: \n");
     scanf(" %[^\n]",temp);
      for(int i=0;i<Book->count;i++)
     {
       if(strcmp(temp,Book->list[i].email_address)==0)
        {
           printf("Email address already exists. Please enter a different one.\n");
            unique = 0;
            break;
        }
      }
      if(unique)
      {
       strcpy(contact.email_address,temp);
       break;
      }
     }
  abk_add_contacts(Book,&contact);
}
return_t abk_add_contacts(abk_t *Book,contact_detail_t *contact)
{
  if (Book==NULL || contact==NULL) 
  return log_error(K_ADDRESS_BOOK_NULL, "Null address book or contact provided.");
  
 if(Book->count >= Book->size)
  {
    int new_size = Book->size * 2;
    contact_detail_t *new_list = (contact_detail_t *)realloc(Book->list, new_size * sizeof(contact_detail_t));
        if (!new_list) return log_error(K_MEMORY_ALLOCATION_FAILURE, "Reallocation failed.");
        Book->list = new_list;
        Book->size = new_size;
   }

  Book->list[idx++]= *contact;
  Book->count=idx;
  return log_info(K_SUCCESS, "Contact added successfully");
}
void list(abk_t *Book)
{
  printf("Contacts lists:\n");
  printf("--------------------------------------------------------------------------\n");
  printf("%s\t\t\t%s\t\t\t%s\n", "Name", "Phone", "Email");
  printf("--------------------------------------------------------------------------\n");
  
  for(int i=0;i<Book->count;i++)
   {
      printf("%s\t\t%s\t\t%s\n",
               Book->list[i].name,
               Book->list[i].phone_numbers,
               Book->list[i].email_address);
    }
 printf("--------------------------------------------------------------------------\n"); 
} 

void search_contact(abk_t *Book)
{
  int select,flag;
  char data[32];
  
  char c='y';
  while(c!='n'&& c!='N')
 {
  flag=0;
  printf("1.Search_by_name\n2.Search_by_phone\n3.Search_by_email\n");
  scanf("%d",&select);
  printf("Enter Search Data:\n");
  scanf(" %[^\n]",data);  
  for(int i=0;i<Book->count;i++)
  {  
   if(select==1 && strcmp(Book->list[i].name,data)==0)
    flag=1;
   else if(select==2 && strcmp(Book->list[i].phone_numbers,data)==0)
   flag=1;
   else if(select==3 && strcmp(Book->list[i].email_address,data)==0)
   flag=1;
   else
   printf("Invalid selection\n");

    if(flag)
    {
     printf("\nContact found:\n------------------------------------\n");
            printf("Name : %s\t", Book->list[i].name);
            printf("Phone: %s\t", Book->list[i].phone_numbers);
            printf("Email: %s\n-------------------------------------\n", Book->list[i].email_address);
            break;
    }
    
   }
   if(!flag)
    printf("Contact not found:\n");
   printf("do you want to search again(y or n):\n");
   scanf(" %c",&c);
 }
}


void edit_contact(abk_t *Book)
{
  int select,flag;
  char data[32],new_data[32];
  char c='y';
  while(c!='n'&&c!='N')
  {
   flag=0;
  printf("1.Modify name\n2.Modify phone Number\n3.Modify email\n");
  scanf("%d",&select);
  printf("Enter Data:\n");
  scanf(" %[^\n]",data);  
  for(int i=0;i<Book->count;i++)
  {  
   if(select==1 && strcmp(Book->list[i].name,data)==0)
   { 
     flag=1; 
     printf("Editing contact name:\nEnter new name: \n");
     scanf(" %[^\n]",new_data);
     strcpy(Book->list[i].name,new_data);
     printf("Contact Updated\n");
     break;
   }
   else if(select==2 && strcmp(Book->list[i].phone_numbers,data)==0)
   {
	flag=1;
     printf("Editing contact phone number:\nEnter new phone number: \n");
     scanf(" %[^\n]",new_data);
     strcpy(Book->list[i].phone_numbers,new_data);
     printf("Contact Updated\n");
     break;
    }
   else if(select==3 && strcmp(Book->list[i].email_address,data)==0)
   { 
	flag=1;
     printf("Editing contact email address:\nEnter new email address: \n");
     scanf(" %[^\n]",new_data);
     strcpy(Book->list[i].email_address,new_data);
     printf("Contact Updated\n");
     break;
   }
  }
   if(!flag)
   printf("Contact not found.\n");

   printf("do you want to edit again(y or n):\n");
   scanf(" %c",&c);
  }
}
    
void delete_contact(abk_t *Book)
{
  int select,flag;
  char data[32];
  char c='y';
  while(c!='n'&&c!='N')
  {
   flag=0;
  printf("1. By name\n2.By phone Number\n3.By email\n");
  scanf("%d",&select);
  printf("Enter Data:\n");
  scanf(" %[^\n]",data);  
  for(int i=0;i<Book->count;i++)
  {  
   if(select==1 && strcmp(Book->list[i].name,data)==0)
   flag=1;
   else if(select==2 && strcmp(Book->list[i].phone_numbers,data)==0)
   flag=1;
   else if(select==3 && strcmp(Book->list[i].email_address,data)==0)
   flag=1;

     if(flag)
     {
       for(int j=i;j<Book->count-1;j++)
       {
        Book->list[j]=Book->list[j+1];
       }
       Book->count--;
        printf("Contact deleted.\n");
        break;
     }
     
    }
     if(!flag)
     printf("Contact not found.\n");

     printf("do you want to delete again(y or n):\n");
     scanf(" %c",&c);
 }
}