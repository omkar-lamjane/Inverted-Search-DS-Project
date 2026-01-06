#ifndef FILE_H
#define FILE_H

typedef struct sub
{
    int word_count;
    char file_name[20];
    struct sub* sub_link;
}sub_node;

typedef struct main
{
    int file_count;
    char word[50];
    sub_node* s_link;
    struct main* m_link;
}main_node;

typedef struct hash
{
    int index;
    main_node *link;
}hash_t;

typedef struct file
{
    char fileName[20];
    struct file* f_link;
}f_name;

typedef enum status
{
    SUCCESS,
    FAILURE
}Status;

Status check_file_exist(f_name* head, char *fname);
Status print_file_list(f_name** head);
Status read_and_validate(int argc, char* argv[],f_name** head);
Status create_file_list(f_name** head, char *filename);
Status validate_backup_file(char *backup_file);
Status backup_file_list(f_name **file , char *file_name);
Status compare_list(f_name **file , f_name **backup_file);
void free_database(hash_t *arr);
void free_list(f_name **file);

Status create_database(f_name* head, hash_t arr[]);
Status display_database(hash_t arr[]);
Status search_database(char *word, hash_t *arr);
Status save_database(char *word, hash_t *arr);
Status update_database(char *datafile , f_name **file, hash_t *arr);

#endif