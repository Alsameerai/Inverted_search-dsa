/***************************************************************************************************************************************************
*Author         :Alsameera
*Date           :July 13/2025
*File           :store_word.c
*Title          :To store the words one by one
*Description    :This function process word by word and stores it in the data base.
****************************************************************************************************************************************************/
#include <stdio.h>
#include<string.h>
#include "inverted_search.h"

status save_database(hash_t arr[])
{
	/* Definition here */
    char database_filename[20];
    printf("Enter the file name to save to Database:\n");
    scanf("%s",database_filename);

    if(strstr(database_filename,".txt")== NULL)
    {
        printf("Error: please provide valid .txt file\n");
        return failure;
    }
    
    FILE *fp;
    fp=fopen(database_filename,"w");
    if(fp==NULL)
    {
        printf("File doesn't exist\n");
        return failure;
    }
    for(int index=0;index < 27 ;index++)
    {
        main_node *temp=arr[index].main_link;
    
        while(temp!= NULL)//traversing all the main node
        {
            //printf("Writing\n");
            fprintf(fp,"#");
            fprintf(fp,"%d;",index);
            fprintf(fp,"%s;",temp->word);
            fprintf(fp,"%d;",temp->file_count);
            sub_node *subtemp=temp->sublink;
            while(subtemp!=NULL)
            {
                fprintf(fp,"%s;",subtemp->filename);
                fprintf(fp,"%d;",subtemp->word_count);
                subtemp=subtemp->link;//updating the subnode to taraverse
            }
            fprintf(fp,"#\n");
            temp=temp->link;//updating the mainnode
        }   

    }
     fclose(fp);
    return success;
}

