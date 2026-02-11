/*Load and merge new file data into the existing inverted 
index without resetting or rebuilding from scratch.*/
#include"inverted_search.h"
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

status update_database(Slist *head, hash_t arr[])
{
    char database_fname[1000];
    printf("Enter the Backup file name\n");
    scanf("%s", database_fname);

    FILE *fptr = fopen(database_fname, "r");
    if (fptr == NULL)
    {
        printf("ERROR: File %s doesn't exist\n", database_fname);
        return failure;
    }
    
    char line[1000];
    while (fgets(line, sizeof(line), fptr) != NULL)
    {
        //checking if the startchar is # or not
        if (line[0] != '#')
            continue;

        //  Get index
        int index = atoi(strtok(&line[1], ";"));

        // Get word
        char *word = strtok(NULL, ";");

        // Get file count
        int file_count = atoi(strtok(NULL, ";"));

        // Check if word already exists
        int flag = 0;
        main_node *check = arr[index].main_link;
        while (check)
        {
            if (strcmp(check->word, word) == 0)
            {
                flag = 1;
                break;
            }
            check = check->link;
        }
        if (flag)
            continue;

        // Allocate memory for main_node
        main_node *mnode = malloc(sizeof(main_node));
        if (mnode == NULL)
        {
            printf("Memory allocation failed\n");
            fclose(fptr);
            return failure;
        }
        /*Storing into the structure*/
        strcpy(mnode->word, word);
        mnode->file_count = file_count;
        mnode->link = NULL;
        mnode->sublink = NULL;

        sub_node *prev = NULL;

        for (int i = 0; i < file_count; i++)
        {
            // Get file name
            char *filename = strtok(NULL, ";");

            // Get word count
            int word_count = atoi(strtok(NULL, ";"));

            // Allocating memory for sub_node
            sub_node *snode = malloc(sizeof(sub_node));
            if (snode == NULL)
            {
                printf("Memory allocation failed\n");
                fclose(fptr);
                return failure;
            }

            strcpy(snode->filename, filename);
            snode->word_count = word_count;
            snode->link = NULL;

            if (prev == NULL)
                mnode->sublink = snode;
            else
                prev->link = snode;

            prev = snode;
        }

        // Insert main_node into hash table
        if (arr[index].main_link == NULL)
        {
            arr[index].main_link = mnode;
        }
        else
        {
            main_node *temp = arr[index].main_link;
            while (temp->link != NULL)
                temp = temp->link;
            temp->link = mnode;
        }
    }

    fclose(fptr);

    // Recreate DB from new files (from head)
    Slist *temp = head;
    while (temp)
    {
        /*If the file not presented in the SLl means->*/
        if (!file_already_presented(temp->filename, arr))
        {
            create_database(temp->filename, arr);
        }
        else
        {
            printf("INFO: Skipping '%s' as it is already in the database\n", temp->filename);
        }
        temp = temp->Slink;
    }

    return success;
}
