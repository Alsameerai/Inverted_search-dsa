/*Header files*/

/*Structure for sub node*/
typedef struct subnode
{
    int word_count;
    char filename[50];
    struct subnode* link;
}sub_node;

/*Structure  for main node*/
typedef struct mainnode
{
    int file_count;
    char word[20];
    sub_node* sublink;//subnode link
    struct mainnode* link;//main node
}main_node;

/*Single linked list*/
typedef struct node
{
    char filename[25];//for stroing the filenames into the single Ll
    struct node* Slink;
}Slist;

/*Structure for Hash table*/
typedef struct hash
{
    int key;//index
    main_node* main_link;//main node link
}hash_t;

typedef enum{
    failure,
    success,
}status;
/*For inserting the data into the SLL*/
int insert_last(char argv[],Slist **head);

void print_list(Slist *head);

int is_duplicate(const char *filename,Slist *head);

int file_validation(int argc, char *argv[], Slist **head);

int create_database(const char* filename,hash_t arr[]);;
/*Displaying the output*/
void display_output(hash_t arr[]);
/*Saving the data's into the hashtable*/
status save_database(hash_t arr[]);
/*To search for a particular word from the hashtable*/
status search(hash_t arr[]);

status update_database(Slist *head,hash_t arr[]);

int file_already_presented(const char *filename, hash_t arr[]);


