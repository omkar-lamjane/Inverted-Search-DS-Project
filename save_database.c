#include<stdio.h>
#include "file.h"
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

Status save_database(char *filename, hash_t *arr)
{
    if(validate_backup_file(filename) == FAILURE)       //validate file name 
    {
        printf("-> Error : Enter valid file name to save\n");
        return FAILURE;
    }
    FILE *fp = fopen(filename , "w");                   //open file in write mode to write
    if(fp == NULL)                                      
    {
        printf("-> Error occured while opening the file\n");
        return FAILURE;
    }
    printf("-> Saving database...\n"); 
    for(int i = 0; i<27; i++)                           //run loop to save database from hash to file for 26 times
    {
        if(arr[i].link != NULL)                         //if hash table link is not empty then save data
        {
            main_node *mtemp = arr[i].link;
            while(mtemp != NULL)                        //run main node link upto null and save word and file count
            {
                fprintf(fp , "#%d;%s;%d;", arr[i].index,mtemp->word,mtemp->file_count);
                sub_node *stemp = mtemp->s_link;
                while(stemp != NULL)                    //run sub node link upto null and save file name and word count
                {
                    fprintf(fp, "%s;%d;",stemp->file_name,stemp->word_count);
                    stemp = stemp->sub_link;
                }
                fprintf(fp,"#\n");
                mtemp = mtemp->m_link;
            }
        }
    }
    fclose(fp);                                         //close file
    return SUCCESS;
}