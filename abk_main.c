#include "abk.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main()
{
 int choose;
 char ch;
 abk_t Book;
if(abk_init(&Book)!=K_SUCCESS)
 return 1;
 Book.fp = fopen("telephon.csv","r");
 if(Book.fp==NULL)
 { 
  return log_error(K_FILE_NOT_AVAILABLE,"file doesn't exist.");
 }
 else
 {
 loadcontactsfromfile(&Book);
 fclose(Book.fp);
 }

while(1)
{
 printf("Address Book Menu:\n1.Create Contact\n2.Search Contact\n3.Edit Contact\n4.Delete Contact\n5.List all Contacts\n6.Exit\n");
 printf("Enter the choice: \n");
 scanf(" %d",&choose);
 switch(choose)
 {
  case 1:
  create_contact(&Book);
  break;
  case 2:search_contact(&Book);
  break;
  case 3:edit_contact(&Book);
  break;
  case 4:delete_contact(&Book);
  break;
  case 5:list(&Book);
  break;
  case 6:
         {
           printf("Do you want to  store the data inside the file (y/n)\n");
           scanf(" %c",&ch);
 	   if(ch=='y'||ch=='Y')
           savecontactstofile(&Book);
           return 0;
         }
  default:
  printf("%s\n",MSG_VALID_CHOICE);
  }
 }
 return 0;
}
