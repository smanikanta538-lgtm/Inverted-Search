#include "header.h"

void search_database(hash_t *arr)
{
    char search_word[20];
    printf("\nSearch Database Selected\n\n");
    printf("Enter the word to search : ");
    if(scanf("%19s",search_word) != 1) return;

    //calculate index
    int index;
    if(islower(search_word[0]))
    {
        index = search_word[0] - 97;
    }
    else if(isupper(search_word[0]))
    {
        index = search_word[0] - 65;
    }
    else
    {
        index = 26;
    }

    //if no words exist at this index
    if(arr[index].link == NULL)
    {
        printf("\nWord '%s' is not found in the database.\n\n", search_word);
        return;
    }

    //traverse the nodes to find the exact word
    M_node *mtemp = arr[index].link;
    while(mtemp != NULL)
    {
        if(strcmp(mtemp->word, search_word) == 0)
        {
            printf("\nWord found: '%s'\n\n", mtemp->word);
            printf("Appears in %d file(s):\n", mtemp->filecount);
            printf("------------------------\n");

            S_node *stemp = mtemp->slink;
            while(stemp != NULL)
            {
               printf(" %-15s : %d time(s)\n", stemp->filename, stemp->wordcount);
                stemp = stemp->sublink;
            }
            printf("\n");
            return;
        }
        mtemp = mtemp->mlink;
    }
    // If we finished the loop and didn't find the word
    printf("\nWord '%s' is not found in the database.\n\n", search_word);
}