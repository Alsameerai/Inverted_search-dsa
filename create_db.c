#include<stdio.h>
#include<ctype.h>
#include<stdlib.h>
#include<string.h>
#include "inverted_search.h"

int create_database(const char* filename,hash_t arr[])
{
	/* Definition here */
	
	FILE *fp;
	char word[50];
	int index;
	fp = fopen(filename,"r");
	if (fp==NULL)
	{
		printf("File doesn't exist\n");
		
	}
	// printf("Success in create database\n");
	while(fscanf(fp,"%s",word)!=EOF)/*Reading from the file*/
	{
		int file_found=0;
		
		if(word[0] >= 65 && word[0] <= 90)
		{
			index=word[0]- 'A';
		}
		else if (word[0] >= 97 && word[0] <= 122)
		{
			index=word[0]-'a';				
		}
		else 
		{
			index=26;
		}
		//printf("%s-> ",word);	
		//printf("%d ",index);
		/*if the hash table link is null directly updating the contents*/
		if(arr[index].main_link==NULL)
		{
			/*Creation of main node*/
			file_found=0;
			main_node *new=malloc(sizeof(main_node));
			main_node *prev=arr[index].main_link;
			if(new==NULL)
			{
				printf("Memory allocation failed\n");
				break;
			}
			//updating the contents in main node
			new->file_count=1;
			strcpy(new->word,word);
			new->link=NULL;
			new->sublink=NULL;
			// new->file_count++;
			// printf("File count is  %d & the word is  %s\n",new->file_count,new->word);

			/*creation of sub node contents*/
			sub_node *new_sub=malloc(sizeof(sub_node));
			if(new_sub==NULL)
			{
				printf("Memory allocation failed\n");
				break;
			}
			new_sub->word_count=1;
			strcpy(new_sub->filename,filename);
			new_sub->link=NULL;
			new->sublink=new_sub; //updating the sublink in main node

			//printf("Word count is: %d & filename is %s\n",new_sub->word_count,new_sub->filename);
			arr[index].main_link=new;
            file_found=1;
		}
		else
		{
			main_node* temp=arr[index].main_link;
			//printf("Hi from else block\n");
			while(temp!=NULL)
			{
				if(strcmp(word,temp->word)==0)
				{
					//printf("Both the words are same\n");

					// traversing all sub nodes for matching filename
					sub_node* sub_temp = temp->sublink;
					while(sub_temp != NULL)
					{
						if(strcmp(filename, sub_temp->filename) == 0)
						{
							//printf("both files are same\n");
							sub_temp->word_count++;
							file_found = 1;
							//printf("%d\n", sub_temp->word_count);
							break;
						}
						sub_temp = sub_temp->link;
					}

					// if file not found in subnodes, create new subnode
					if(file_found == 0)
					{
						//printf("Different files both are\n");
						temp->file_count++;
						sub_node* new = malloc(sizeof(sub_node));
						if(new == NULL)
						{
							printf("Memory allocation failed\n");
							break;
						}
						new->word_count = 1;
						strcpy(new->filename, filename);
						new->link = NULL;

						sub_temp = temp->sublink;
						while(sub_temp->link != NULL)
						{
							sub_temp = sub_temp->link;
						}
						sub_temp->link = new;
						//printf("Updated file count for word %s: %d\n", word, temp->file_count);
						file_found = 1;
					}
				}
				temp=temp->link;
			}
		}

		/*If the word not matches in our database
			Create new main and sub node*/
		if(!file_found)
		{
			//printf("From file not found  block\n");
			main_node* main_new=malloc(sizeof(main_node));
			if(main_new==NULL)
			{
				printf("Memory allocation failed\n");
			}
			main_new->file_count=1;
			strcpy(main_new->word,word);
			main_new->link=NULL;
			main_new->sublink=NULL;   

			/*Creation of sub node*/
			sub_node* sub_new=malloc(sizeof(sub_node));
			if(sub_new==NULL)
			{
				printf("Memory allocation failed\n");
			}
			sub_new->word_count=1;
			strcpy(sub_new->filename,filename);
			sub_new->link=NULL;
			/*Updatin the sublink in main*/
			main_new->sublink=sub_new;
			//printf("File count is  %d & the word is  %s\n",main_new->file_count,main_new->word);

			main_node *prev=arr[index].main_link;
			while(prev->link!=NULL)//until that main node link!=NULL
			{
				prev=prev->link;
			}
			prev->link=main_new;
		}
	} 
	return 1;
}