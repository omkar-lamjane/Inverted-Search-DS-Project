#include<stdio.h>
#include "file.h"
#include<string.h>
#include<stdlib.h>
#include<ctype.h>


Status update_database(char *datafile , f_name **file, hash_t *arr)
{
    if(validate_backup_file(datafile) == FAILURE)           // validate backup filename
    {
        return FAILURE;
    }

    FILE *fp = fopen(datafile , "r");                       // open database file for reading
    if(fp == NULL)                                          // file not present
    {
        printf("-> Error : File is not present\n");
        return FAILURE;
    }

    if(fseek(fp , 0 , SEEK_END) != 0)                       // move to end to get size
    {
        printf("-> Error in fseek\n");
        return FAILURE;
    }

    long size = ftell(fp);
    if(size <= 1)                                           // file too small to be valid DB
    {
        printf("-> Error : File is too small\n");
        return FAILURE;
    }
    fseek(fp , 0 , SEEK_SET);                               // rewind to start

    char buffer[size + 1];
    fread(buffer , 1 , size ,fp);                           // read entire file into buffer
    fseek(fp , 0 , SEEK_SET);
    buffer[size] = '\0';

    if(buffer[0] != '#' || buffer[size-2] != '#')           // basic DB format validation
    {
        printf("-> Error %s is not database file\n", datafile);
        return FAILURE;
    }
    else
    {
        f_name *backup_file = NULL;
        char buf[1024];

        while(fscanf(fp, "%s", buf) != -1)                  // read each record token
        {
            char *token = NULL;
            token = strtok(&buf[1], ";");

            int index = atoi(token);

            if(arr[index].link == NULL)                    // insert as first main node at index
            {
                main_node *m_new = malloc(sizeof(main_node));
                strcpy(m_new->word , strtok(NULL , ";"));
                m_new->file_count = atoi(strtok(NULL , ";"));
                m_new->m_link = NULL;
                sub_node *prev = NULL;

                for(int i = 0; i < m_new->file_count; i++) // create sub-nodes for this main node
                {
                    sub_node *s_new = malloc(sizeof(sub_node));
                    strcpy(s_new->file_name, strtok(NULL , ";"));
                    backup_file_list(&backup_file , s_new->file_name); // record file in backup list
                    s_new->word_count = atoi(strtok(NULL, ";"));
                    s_new->sub_link = NULL;

                    if(i == 0)                              // first sub-node for this main node
                    {
                        m_new->s_link = s_new;
                    }
                    else                                     // attach subsequent sub-nodes
                    {
                        prev->sub_link = s_new;
                    }
                    prev = s_new;
                }
                arr[index].link = m_new;                    // attach main node to hash index
            }
            else                                             // append new main node to existing list
            {
                main_node *mtemp = arr[index].link;
                while(mtemp->m_link != NULL)               // find last main node
                {
                    mtemp = mtemp->m_link;
                }

                main_node *m_new = malloc(sizeof(main_node));
                strcpy(m_new->word , strtok(NULL , ";"));
                m_new->file_count = atoi(strtok(NULL , ";"));
                m_new->m_link = NULL;
                sub_node *prev = NULL;

                for(int i = 0; i < m_new->file_count; i++) // create sub-nodes for the appended main node
                {
                    sub_node *s_new = malloc(sizeof(sub_node));
                    strcpy(s_new->file_name, strtok(NULL , ";"));
                    backup_file_list(&backup_file , s_new->file_name); // record file in backup list
                    s_new->word_count = atoi(strtok(NULL, ";"));
                    s_new->sub_link = NULL;

                    if(i == 0)                              // first sub-node for this main node
                    {
                        m_new->s_link = s_new;
                    }
                    else                                     // attach subsequent sub-nodes
                    {
                        prev->sub_link = s_new;
                    }
                    prev = s_new;
                }
                mtemp->m_link = m_new;                      // attach new main node at end
            }
        }

        compare_list(file , &backup_file);                  // remove files present in backup from original list
        print_file_list(file);                              // print updated file list
        free_list(&backup_file);                            // free temporary backup list
    }

    return SUCCESS;
}



Status validate_backup_file(char *backup_file)
{
    if(strstr(backup_file , ".txt") != NULL)                        // check if .txt exists in name
    {
        if(((strstr(backup_file , ".txt") - backup_file ) == (strlen(backup_file) - 4)) 
            && backup_file[0] != '.')                               // check .txt at end and name not starting with dot
        {
            return SUCCESS;
        }
        else                                                         // invalid name format
        {
            printf("-> Error : file name is invalid\n");
            return FAILURE;
        }
    }
    else                                                             // missing .txt extension
    {
        printf("-> Error : only .txt extension file valid\n");
        return FAILURE;
    }
}




Status backup_file_list(f_name **file , char *file_name)
{
    if(*file == NULL)                                           // if list is empty, add first file
    {
        f_name *n_file = malloc(sizeof(f_name));
        strcpy(n_file->fileName , file_name);
        n_file->f_link = NULL; 
        *file = n_file;
    }
    else
    {
        f_name *t_file = *file;
        f_name *p_file = NULL;

        while(t_file != NULL)                                  // traverse list to find duplicates or last node
        {
            if(strcmp(t_file->fileName , file_name) == 0)       // if file already exists, reject
            {
                return FAILURE;
            }
            p_file = t_file;
            t_file = t_file->f_link;                            // move to next node
        }

        f_name *n_file = malloc(sizeof(f_name));                // create new file node
        strcpy(n_file->fileName , file_name);
        n_file->f_link = NULL;
        p_file->f_link = n_file;                                // insert at end
    }

    return SUCCESS;
}


Status compare_list(f_name **file , f_name **backup_file)
{
    f_name *t_backup = *backup_file;

    while(t_backup != NULL)                                     // iterate through backup list
    {
        f_name *prev = NULL;
        f_name *t_file = *file;

        while(t_file != NULL)                                   // iterate through main file list
        {
            if(strcmp(t_file->fileName , t_backup->fileName) == 0)  // match found → delete node
            {
                if(prev == NULL)                                // deleting head node
                {
                    f_name *temp = t_file;
                    *file = t_file->f_link;
                    t_file = *file;
                    free(temp);
                }
                else                                             // deleting middle or last node
                {
                    prev->f_link = t_file->f_link;
                    f_name *temp = t_file;
                    t_file = prev->f_link;
                    free(temp);
                }
            }
            else                                                 // no match → move forward
            {
                prev = t_file;
                t_file = t_file->f_link;
            }
        }

        t_backup = t_backup->f_link;                             // move to next backup node
    }

    return SUCCESS;
}
