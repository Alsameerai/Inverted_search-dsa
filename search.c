#include<stdio.h>
#include<string.h>
#include"inverted_search.h"

status search(hash_t arr[])
{
	
    char word[50];
    printf("Enter the word:\n");
    scanf("%s",word);
    //finding the index
        int index;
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
		main_node* temp= arr[index].main_link;//creating a var for main_node
        while(temp!=NULL)
        {
			//checking if the word matches or not
            if(strcmp(word,temp->word)==0)
			{
				printf("Word '%s' presents in %d files\n",temp->word,temp->file_count);
				sub_node* sub_temp=temp->sublink;
				while(sub_temp!=NULL)
				{
					printf("In ->%s word is present %d times\n",sub_temp->filename,sub_temp->word_count);
					sub_temp=sub_temp->link;
				}
				return success;
				
			}
			temp=temp->link;//if not matches updating the link
        }  
		return failure;
}

