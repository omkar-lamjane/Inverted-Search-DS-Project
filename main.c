/*
 * =============================================================================
 *  Project : Inverted Search (Inverted Index for File Word Occurrences)
 *  Title   : Inverted Search — Build & Query Inverted Index from Text Files
 *  Author  : Omkar Lamjane
 *  Date    : 07-Dec-2025
 *
 *  Description:
 *    This program builds an inverted index from one or more text files supplied
 *    as command-line arguments. For each distinct word encountered, it stores
 *    the list of files that contain the word and the number of occurrences in
 *    each file. The program supports:
 *      - reading and validating input files,
 *      - creating the inverted index (hash table of word lists),
 *      - displaying the full index,
 *      - searching for a word and listing files/occurrences,
 *      - saving the index to a backup file,
 *      - updating the index from a saved backup file.
 *
 *    The data structures used:
 *      - hash_t     : hash table with 27 buckets (a-z + others),
 *      - main_node  : main list node storing the word and pointer to sub-list,
 *      - sub_node   : sub-list node storing filename and word count,
 *      - f_name     : linked list of filenames provided on the command line.
 *
 *    Usage:
 *      ./program file1.txt file2.txt ...
 *
 *  Notes:
 *    - File name lengths and word lengths use fixed-size buffers; be cautious of
 *      overflow when integrating with other inputs.
 *    - Backup files use a simple delimiters-based format ( '#' and ';' ) — do
 *      not use those characters inside filenames or words, or implement escaping.
 * =============================================================================
 */
 


#include <stdio.h>
#include "file.h"
#include <string.h>
#include <stdlib.h>
int main(int argc, char *argv[])
{
    f_name *files = NULL;
    read_and_validate(argc, argv, &files);                      // validate input files

    if(files == NULL)                                           // no valid files added
    {
        printf("-> Error : Files not added in Linked list\n");
        printf("-> Usage : ./program file1.txt file2.txt ...\n");
        return 0;
    }
    else
    {
        int database_flag = 0;
        hash_t arr[27];

        for(int i = 0; i < 27; i++)                             // initialize hash table
        {
            arr[i].index = i;
            arr[i].link = NULL;
        }

        

        while(1)                                                // main application loop
        {  
            printf("\n\t\tInverted Search Menu\n");
            printf("---------------------------------------------------\n");
            printf("1. Create Database\n2. Display Database\n3. Search Database\n4. Save Database\n5. Update Database\n6. Exit\n");

            int choice;
            printf("Enter your choice : ");
            scanf("%d", &choice);

            int flag = 0;

            switch (choice)
            {
                case 1:
                    if(create_database(files, arr) == SUCCESS)  // create inverted index
                    {
                        printf("---------------------------------------------------\n");
                        printf("Created Database successfully\n");
                        printf("---------------------------------------------------\n");
                        database_flag = 1;                      // mark DB created
                    }
                    else
                        printf("-> Error : List is empty\n");
                    break;

                case 2:
                    if(database_flag)                           // show DB only if created
                    {
                        printf("---------------------------------------------------\n");
                        printf("\t\tDatabase\n");
                        printf("---------------------------------------------------\n");
                        display_database(arr);
                        printf("---------------------------------------------------\n");
                    }  
                    else
                    {
                        printf("---------------------------------------------------\n");
                        printf("\t-> Hash table is empty\n");
                        printf("---------------------------------------------------\n");
                    }
                    break;

                case 3:
                    char word[50];
                    printf("Enter the word you want to search : ");
                    scanf("%s", word);
                    search_database(word, arr);                 // search word
                    break;

                case 4:
                    if(database_flag)                           // save only if DB exists
                    {
                        char filename[20];
                        printf("Enter file name to save database : ");
                        scanf("%s", filename);

                        if(save_database(filename, arr) == SUCCESS)
                            printf("-> Saved database successfully\n");
                        else
                            printf("-> Error : Database not saved\n");
                    }
                    else
                    {
                        printf("---------------------------------------------------\n");
                        printf("\t-> Database is empty\n");
                        printf("---------------------------------------------------\n");
                    }
                    break;

                case 5:
                    if(!database_flag)                           // update only before DB creation
                    {
                        char file_name[20];
                        printf("Enter database file name : ");
                        scanf("%s", file_name);

                        if(update_database(file_name, &files, arr) == SUCCESS)
                        {
                            database_flag = 1;                   // DB updated
                            printf("-> Updated successfully\n");
                        }
                        else
                            printf("-> Error : Database not updated\n");
                    }
                    else
                        printf("-> Error : Cannot update database after creating database\n");
                    break;

                case 6:
                    flag = 1;                                    // exit choice
                    break;

                default:
                    printf("Enter correct input !\n");           // invalid user input
                    break;
            }

            if(flag == 1)                                        // break loop on exit
                break;
        }

        free_list(&files);                                       // free file list memory
        free_database(arr);                                      // free hash table memory
        printf("-> Successfully freed allocated memory for database\n");
    }

    return 0;
}


Status read_and_validate(int argc, char *argv[], f_name** head)
{
    for(int i = 1; i < argc; i++)                                // iterate through command-line arguments
    {
        printf("%d -> %s -> ", i, argv[i]);

        if(strstr(argv[i], ".txt") && argv[i][0] != '.')         // validate .txt file and no hidden file
        {
            FILE *fp = fopen(argv[i], "r");
            if(fp != NULL)                                       // check if file exists
            {  
                fseek(fp , 0, SEEK_END);
                long size = ftell(fp);
                rewind(fp);

                if(size != 0)                                    // check file is not empty
                {
                    if(check_file_exist(*head, argv[i]) == SUCCESS)   // check duplicate entry
                    {
                        create_file_list(head, argv[i]);         // add valid file to list
                        printf("Successfully added file name in Linked list\n");
                    }
                    else                                          // file already added
                    {
                        printf("%s file already saved \n", argv[i]);
                    }
                }
                else                                              // empty file
                {
                    printf("%s file doesn't have any content in file\n", argv[i]);
                }

                fclose(fp);                                       // close file after validation
            }
            else                                                   // file does not exist on disk
            {
                printf("%s file not present\n", argv[i]);
            }
        }
        else                                                      // invalid extension or missing filename
        {
            if(strstr(argv[i], ".txt") == NULL)                   // missing .txt extension
                printf("%s don't have .txt extension\n", argv[i]);
            else                                                  // filename starts with dot
                printf("missing file name in %s\n", argv[i]);
        }
    }

    return SUCCESS;
}


Status check_file_exist(f_name* head, char *file_name)
{
    if(head == NULL)                                      // list empty → file does not exist
        return SUCCESS;
    else
    {
        while(head != NULL)                               // traverse list
        {
            if(strcmp(head->fileName, file_name) == 0)    // file found → return failure
                return FAILURE;
            else
                head = head->f_link;                      // move to next node
        }
    }

    return SUCCESS;                                       // file not found in list
}


Status create_file_list(f_name** head, char *file_name)
{
    f_name *new = malloc(sizeof(f_name));
    strcpy(new->fileName, file_name);
    new->f_link = NULL;

    if(*head == NULL)                                      // if list is empty, insert first node
    {
        *head = new;
    }
    else
    {
        f_name *temp = *head;

        while(temp->f_link != NULL)                        // move to last node
        {
            temp = temp->f_link;
        }

        temp->f_link = new;                                // add node at end
    }

    return SUCCESS;
}


Status print_file_list(f_name** head)
{
    if(*head == NULL)                                    // check if list is empty
        printf("List is empty\n");
    else
    {
        f_name *temp = *head;

        while(temp != NULL)                              // traverse and print file names
        {
            printf("-> %s added\n", temp->fileName);
            temp = temp->f_link;                         // move to next node
        }
    }

    return SUCCESS;
}


void free_database(hash_t *arr)
{
    for (int i = 0; i < 27; i++)                         // iterate through hash table
    {
        main_node *m = arr[i].link;

        while (m != NULL)                                // free all main nodes
        {
            sub_node *s = m->s_link;

            while (s != NULL)                            // free all sub-nodes
            {
                sub_node *temp_s = s;
                s = s->sub_link;
                free(temp_s);                            // free sub-node
            }

            main_node *temp_m = m;
            m = m->m_link;
            free(temp_m);                                // free main-node
        }

        arr[i].link = NULL;                              // reset hash index pointer
    }
}


void free_list(f_name **files)
{
    f_name *temp;

    while(*files != NULL)                             // traverse and free each node
    {
        temp = *files;
        *files = (*files)->f_link;                    // move to next node
        free(temp);                                   // delete current node
    }

    if(*files == NULL)                                // confirm list is empty
        printf("-> Successfully freed linked list of files name\n");
}
