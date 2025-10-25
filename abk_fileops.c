#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "abk.h"


#define MAX_BUF 32

void savecontactstofile(abk_t *Book)
{
  Book->fp=fopen("telephon.csv","w+");
  fprintf(Book->fp,"#%d#\n",Book->count);
  for(int i=0;i<Book->count;i++)
  {
    fprintf(Book->fp,"%s,",Book->list[i].name);
    fprintf(Book->fp,"%s,",Book->list[i].phone_numbers);
    fprintf(Book->fp,"%s\n",Book->list[i].email_address);
  }
  fclose(Book->fp);
  printf("Contacts exported \n");

}


void strip_newline(char *str)
{
  char *p = strchr(str,'\n');
  if(p)
  *p = '\0';
}


void loadcontactsfromfile(abk_t *Book)
{
 char str[10];
 int num=0;
 if(fgets(str,sizeof(str),Book->fp))
 sscanf(str,"#%d#",&num);
 
 Book->count = num;
 
 char line[256];
 while(fgets(line,sizeof(line),Book->fp))
 {
   //strip_newline(line);
  contact_detail_t contact={0};

  char *token = strtok(line,",");
  if(token)
  {
  strcpy(contact.name,token);
  //strncpy(contact.name, token, NAME_SIZE - 1);
  }
  token=strtok(NULL,",");
  
  if(token)
  {
   strcpy(contact.phone_numbers,token);
   //strncpy(contact.phone_numbers, token, NUMBER_SIZE - 1);
  }
  token=strtok(NULL,",");
  
  if(token)
  {
    strcpy(contact.email_address,token);
   contact.email_address[strcspn(contact.email_address, "\n")] = 0;
   //strncpy(contact.email_address, token, EMAIL_SIZE - 1);
  }
   abk_add_contacts(Book,&contact);
 }

 printf("Contacts loaded from .csv file\n");
}