#include<stdio.h>
#include<string.h>
#include <stdlib.h>
#include "inverted_search.h"

#define FAILURE 0
#define SUCCESS 1

int file_validation(int argc, char *argv[], Slist **head)
{
	int i = 1;
	FILE *fp;

	while(i < argc)
	{
		/*Checking if the file contains valid extension or not*/
		if(strstr(argv[i],".txt") == NULL)
		{
			printf("Error : %s\nPlease enter a valid .txt file\n", argv[i]);	
		}
		else
		{
			fp = fopen(argv[i], "r");
			if(fp == NULL)
			{
				printf("The %s doesn't exist in our database\n", argv[i]);
				i++;
				continue;
			}
			else
			{
				/*move to the end of the file"*/
				fseek(fp, 0, SEEK_END);
				long f_size = ftell(fp);
				fclose(fp);
				/*Checking whether the file is having contents or empty*/
				if(f_size == 0)
				{
					printf("The %s doesn't have any contents\n", argv[i]);
					i++;
					continue;
				}
				else
				{
					/*Duplicate files are not allowed so it will skip those*/
					if(is_duplicate(argv[i], *head) == 0)
					{
						printf("This %s is repeated, so it will not store into the linked list\n", argv[i]);
						i++;
						continue;
					}
					else
					{
						/*Inserting the filename into the SLL*/
						insert_last(argv[i], head);
						printf("INFO : Successfull: Inserting file name %s into the file Linked List\n", argv[i]);	
					}	
				}	
			}
		}
		i++;
	}
	return SUCCESS;
}

/*Checking if the file is repeated or not*/
int is_duplicate(const char *filename, Slist *head)
{
	while(head)
	{
		if(strcmp(head->filename, filename) == 0)
			return 0;
		else
			head = head->Slink;
	}
	return 1;
}

/*Inserting the filename into the SLL*/
int insert_last(char argv[], Slist **head)
{
	Slist *new = malloc(sizeof(Slist));//memory allocated dynamically for single linked list
	if(new == NULL)
	{
		printf("Memory allocation failed\n");
		return FAILURE;
	}
	/*copying the filename into the new node*/
	strcpy(new->filename, argv);
	new->Slink = NULL;

	/*For inserting the first filename at first occurence*/
	if (*head == NULL)
	{
		*head = new;
		return SUCCESS;
	}
	else
	{
		Slist *temp = *head; //for traversing 
		while(temp->Slink != NULL)
		{
			temp = temp->Slink;
		}
		temp->Slink = new;
		return SUCCESS;
	}
}

/*Printing the Single linked List*/
void print_list(Slist *head)
{
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
	else
	{
		while (head)		
		{
			printf("%s -> ", head->filename);
			head = head->Slink;
		}
		printf("NULL\n");
	}
}
/*Checking if the file already presented */
int file_already_presented(const char *filename, hash_t arr[])
{
	/*traversing the hash table*/
    for (int i = 0; i < 27; i++)
    {
        main_node *main = arr[i].main_link;
        while (main)
        {
            sub_node *sub = main->sublink;
            while (sub)
            {
				/*if both thefile name matches*/
                if (strcmp(sub->filename, filename) == 0)
                    return 1;
                sub = sub->link;
            }
            main = main->link;
        }
    }
    return 0;
}
