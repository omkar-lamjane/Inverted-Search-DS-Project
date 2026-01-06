#include<stdio.h>
#include "file.h"

Status display_database(hash_t arr[])
{
    for(int i = 0; i < 27; i++)                       // iterate through hash table indices
    {
        if(arr[i].link == NULL)                       // skip empty indices
        {
            continue;
        }
        else
        {
            main_node *main_temp = arr[i].link;

            while(main_temp != NULL)                  // iterate through main nodes at this index
            {
                printf("[%d] ", arr[i].index);
                printf("[%s]   %d ", main_temp->word, main_temp->file_count);
                printf("File/s -> ");

                sub_node *sub_temp = main_temp->s_link;
                while(sub_temp != NULL)               // iterate through sub-nodes to print file occurrences
                {
                    printf("File : %s  (%d) ", sub_temp->file_name, sub_temp->word_count);
                    sub_temp = sub_temp->sub_link;   // move to next sub-node
                }

                printf("\n");
                main_temp = main_temp->m_link;       // move to next main node
            }
        }
    }

    return SUCCESS;
}
