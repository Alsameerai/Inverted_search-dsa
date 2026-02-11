#include <stdio.h>
#include "inverted_search.h"

void display_output(hash_t arr[])
{
    printf("---------Displaying Inverted Index Database--------\n");
    printf("%-7s %-15s %-15s %-15s %-15s\n", "Index", "Word", "File Count", "Filename", "Word Count");

    for (int i = 0; i < 27; i++)
    {
        main_node* main = arr[i].main_link;
        if (main != NULL)
        {
            printf("[%2d]:\n", i);
            while (main != NULL)
            {
                sub_node* sub = main->sublink;

                if (sub != NULL)
                {
                    // First line with word and file count
                    printf("       %-15s %-15d %-15s %-15d\n", 
                           main->word, main->file_count, 
                           sub->filename, sub->word_count);
                    sub = sub->link;

                    // Remaining sub-nodes
                    while (sub != NULL)
                    {
                        printf("       %-15s %-15s %-15s %-15d\n", 
                               "", "", sub->filename, sub->word_count);
                        sub = sub->link;
                    }
                }
                else
                {
                    // No sub-nodes
                    printf("       %-15s %-15d %-15s %-15s\n", 
                           main->word, main->file_count, "-", "-");
                }

                main = main->link;
            }
        }
    }

}

