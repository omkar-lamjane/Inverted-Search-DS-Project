#include<stdio.h>
#include "file.h"
#include<string.h>
#include<stdlib.h>
#include<ctype.h>


Status search_database(char *word, hash_t arr[])
{
    int i = 0, index = 0;
    if(islower(word[i]))                         // determine index for lowercase initial
    {
        index = word[i] - 97;
    }
    else if(isupper(word[i]))                    // determine index for uppercase initial
    {
        index = word[i] - 65;
    }
    else
        index = 26;                              // non-alpha characters map to index 26

    if(arr[index].link == NULL)                  // no entry at this hash index
    {
        printf("\n\033[1;31mData not found\033[0m\n");
        return FAILURE;
    }
    else
    {
        int flag = 0;
        main_node *main_temp = arr[index].link;

        while(main_temp != NULL)                 // search main list for the word
        {
            if(strcmp(main_temp->word, word) == 0)
            {
                flag = 1;
                break;
            }
            main_temp = main_temp->m_link;      // move to next main node
        }

        if(flag == 0)                           // word not found in main list
        {
            printf("\n\033[1;31mData not found\033[0m\n");
            return FAILURE;
        }
        else
        {
            printf("-------------------------------------------------------\n");
            printf("\n\033[1;34mWord %s is present in %d file/s\033[0m\n", word, main_temp->file_count);
            sub_node *sub_temp = main_temp->s_link;

            while(sub_temp != NULL)             // iterate through sub-nodes to print occurrences
            {
                printf("\033[1;35mIn file : %s  %d time/s\033[0m\n", sub_temp->file_name, sub_temp->word_count);
                sub_temp = sub_temp->sub_link;  // move to next sub node
            }
        }
    }
    return SUCCESS;
}
