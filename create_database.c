#include<stdio.h>
#include "file.h"
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

Status create_database(f_name* file, hash_t *arr)
{
    if(file == NULL)                                         // no files to process
    {
        return FAILURE;
    }

    while(file != NULL)                                      // iterate through each file in list
    {
        FILE *fp = fopen(file->fileName, "r");               // open current file
        if(fp == NULL)                                       // file open error
        {
            printf("-> Error : while opening the file %s", file->fileName);
        }
        else
        {
            char word[50];
            while((fscanf(fp, "%s", word)) == 1)             // read each word from file
            {
                int index = 0;
                if(islower(word[0]))                         // lowercase initial -> map to 0-25
                {
                    index = word[0] - 97;
                }
                else if(isupper(word[0]))                    // uppercase initial -> map to 0-25
                {
                    index = word[0] - 65;
                }
                else
                    index = 26;                              // non-alpha -> index 26

                if((arr[index]).link == NULL)                // first main node at this hash index
                {
                    main_node *main_new = malloc(sizeof(main_node));
                    if(main_new == NULL)                    // main_node allocation failure
                    {
                        printf("-> Error : while allocating memory for main_node\n");
                    }
                    else
                    {
                        main_new->file_count = 1;
                        strcpy(main_new->word, word);
                        main_new->s_link = NULL;
                        main_new->m_link = NULL;

                        sub_node *sub = malloc(sizeof(sub_node));
                        if(sub == NULL)                      // sub_node allocation failure for new main
                        {
                            printf("-> Error : while allocating memory for sub_node in main\n");
                        }
                        else
                        {
                            sub->word_count = 1;
                            strcpy(sub->file_name, file->fileName);
                            sub->sub_link = NULL;

                            main_new->s_link = sub;          // attach sub-node to main
                            arr[index].link = main_new;     // insert main node into hash
                        }
                    }
                }
                else
                {
                    main_node *main_temp = arr[index].link;
                    int main_flag = 0;
                    main_node *main_backup = NULL;
                    main_node *main_prev = NULL;

                    while(main_temp != NULL)                // search main list for the word
                    {
                        if(strcmp(word, main_temp->word) == 0)  // word exists in main list
                        {
                            main_flag = 1;
                            main_backup = main_temp;         // remember matching main node
                        }
                        main_prev = main_temp;
                        main_temp = main_temp->m_link;      // move to next main node
                    }

                    if(main_flag)                          // word found -> handle sub-list
                    {
                        sub_node *sub_temp = main_backup->s_link;
                        int sub_flag = 0;
                        sub_node *sub_backup = NULL;
                        sub_node *sub_prev = NULL;

                        while(sub_temp != NULL)           // search sub-list for current file
                        {
                            if(strcmp(file->fileName, sub_temp->file_name) == 0) // file exists for this word
                            {
                                sub_flag = 1;
                                sub_backup = sub_temp;  // remember matching sub node
                            }
                            sub_prev = sub_temp;
                            sub_temp = sub_temp->sub_link; // move to next sub node
                        }

                        if(sub_flag)                    // file entry exists -> increment count
                        {
                            (sub_backup->word_count)++;
                        }
                        else                             // file entry not present -> create sub-node
                        {
                            sub_node *sub_new = malloc(sizeof(sub_node));
                            if(sub_new == NULL)         // allocation failure for new sub-node
                            {
                                printf("-> Error :while allocating memory of sub_node\n");
                            }
                            else
                            {
                                sub_new->word_count = 1;
                                strcpy(sub_new->file_name, file->fileName);
                                (main_backup->file_count)++; // increment main file count
                                sub_new->sub_link = NULL;
                                sub_prev->sub_link = sub_new; // attach new sub-node
                            }
                        }
                    }
                    else                                 // word not in main list -> create new main + sub
                    {
                        main_node *main_new = malloc(sizeof(main_node));
                        if(main_new == NULL)             // allocation failure for main node
                        {
                            printf("-> Error occured while allocating memory for main_node structure\n");
                        }
                        else
                        {
                            main_new->file_count = 1;
                            strcpy(main_new->word, word);
                            main_new->s_link = NULL;
                            main_new->m_link = NULL;

                            sub_node *sub_new = malloc(sizeof(sub_node));
                            if(sub_new == NULL)         // allocation failure for sub node
                            {
                                printf("-> Error occured while allocating memory for sub_node structure\n");
                            }
                            else
                            {
                                sub_new->word_count = 1;
                                strcpy(sub_new->file_name, file->fileName);
                                sub_new->sub_link = NULL;

                                main_new->s_link = sub_new;    // attach sub-node to new main
                                main_prev->m_link = main_new;  // link new main at end of main list
                            }
                        }
                    }
                }
            }
        }
        file = file->f_link;                                   // move to next file in list
        fclose(fp);                                            // close current file
    }
    return SUCCESS;
}
