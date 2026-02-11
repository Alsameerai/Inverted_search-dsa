/***************************************************************************************************************************************************
 Name 		  :	Alsameera. I
*File		  :	main.c
*Date		  : 13/07/2025
*Description  :  Developed an inverted index system for fast full-text search across multiple files..
****************************************************************************************************************************************************/


#include<stdio.h>
#include"inverted_search.h"

#define FAILURE 0
#define SUCCESS 1

int main(int argc, char *argv[])
{
	Slist *head=NULL;
	
	/* Define the main function here */
	if (argc < 2)
	{
		printf("INFO : Insufficient arguments\n");
		printf("Please provide enough files to perform the operation\n");
		return 0;
	}
	/*calling the file validation function*/
	if (file_validation(argc, argv, &head) == FAILURE)
    {
        printf("File validation failed.\n");
        return 0;
    }
	/*Printing the SLL*/
	print_list(head);
	int choice;
	hash_t arr[27];
	int create_flag=0,update_flag=0;
	Slist* temp = head;
	for(int index=0 ;index < 27;index ++)
		{
			arr[index].key=index;//initializing the key
			arr[index].main_link=NULL;
		}

	do
	{
		/* code */
		printf("--------Menu-------\n");
		printf("1.Create Databae\n");
		printf("2.Display Database\n");
		printf("3.Save Database\n");
		printf("4.Search Database\n");
		printf("5.Update Database\n");
		printf("6.Exit\n");
		printf("Enter your choice:\n");
		scanf("%d",&choice);
		/*Initilizing the hash table link with NULL*/

		switch(choice)
		{
			case 1:
			if(create_flag==0)
			{
				temp=head;
				while(temp)
				{
					
					if(create_database(temp->filename,arr))
					{
						printf("INFO: Successful: Creation of DataBase for %s \n",temp->filename);
						create_flag=1;
					}
					else
					{
						printf("DataBase creation failed\n");
					}
					temp=temp-> Slink;
				}
			}
			else
			printf("Create database is performed we can't perfrom it again\n");	
			break;
			case 2:
				display_output(arr);
				break;
			case 3:
				if(save_database(arr))
				{
					printf("Database saved successfully\n");
				}
				else
				{
					printf("Failed to save the database\n");
				}	
			break;
			case 4:
				if(search(arr)==FAILURE)
				{
					printf("The word not found in the database\n");
				}
				break;	
			case 5:
			if(create_flag==0 && update_flag==0)
			{
				update_database(head,arr);
				update_flag=1;
			}	
			else
			{
				printf("Can't perform Update Database once Created or Updated\n");
			}
			break;
			default:
			printf("Invalid input\n");

		}

	} while (choice!=6);
	
}	