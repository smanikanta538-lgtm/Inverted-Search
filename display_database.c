#include "header.h"

void display_database(hash_t *arr) 
{
    printf("\n======================================================================\n");
    printf("%-7s | %-15s | %-12s | %s\n", "Index", "Word", "File Count", "File Details");
    printf("======================================================================\n");
    int empty = 1;
    for(int i = 0; i < 27; i++) 
    {
        if(arr[i].link != NULL) 
        {
            empty = 0;
            M_node *mtemp = arr[i].link;
            while(mtemp != NULL) 
            {
                printf(" [%-3d]  | %-15s | %-12d | ", i, mtemp->word, mtemp->filecount);
                
                S_node *stemp = mtemp->slink;
                while(stemp != NULL) 
                {
                    printf("%s [Word Count: %d]  ", stemp->filename, stemp->wordcount);
                    stemp = stemp->sublink;
                }
                printf("\n");
                mtemp = mtemp->mlink;
            }
        }
    }
   if(empty) 
   {
        printf("                       Database is currently empty.                   \n");
   }
   printf("======================================================================\n\n");
}