#include "header.h"

int create_database(hash_t *arr, Flist *head)
{
   
    //take the file one by one
    Flist *temp = head;
    char input_word[20];
    while(temp != NULL)
    {
        //read word one by one from the file
        FILE *fptr = fopen(temp->filename, "r");
        if(fptr == NULL)
        {
            temp = temp->link;
            continue;
        }

        while(fscanf(fptr, "%s", input_word) != EOF) //-1 = EOF
        {
            //find the index
            int index;
            if(islower(input_word[0]))
            {
                index = input_word[0] - 97;// 'a' is 97
            }
            else if(isupper(input_word[0]))
            {
                index = input_word[0] - 65;// 'A' is 65
            }
            else
            {
                index = 26;// special characters/numbers
            }

            //check index link is null or not
            if(arr[index].link == NULL)
            {
                //create mainnode
                //create subnode
                //update the values

                M_node *mnew = malloc(sizeof(M_node));
                if(mnew == NULL)
                {
                    return FAILURE;
                }
                S_node *snew = malloc(sizeof(S_node));
                if(snew == NULL)
                {
                    return FAILURE;
                }
                mnew->filecount = 1;
                strcpy(mnew->word, input_word);
                mnew->slink = snew;
                mnew->mlink = NULL;

                snew->wordcount = 1;
                strcpy(snew->filename, temp->filename);
                snew->sublink = NULL;

                arr[index].link = mnew;

            }
            else
            {
                //take two pinters temp, prev
                M_node *mtemp = arr[index].link;
                M_node *mprev = NULL;
                int word_found = 0;

                while(mtemp != NULL)
                {
                    if(strcmp(mtemp->word, input_word) == 0)
                    {
                        //word same
                        //check file name is same or not
                        word_found = 1;
                        S_node *stemp = mtemp->slink;
                        S_node *sprev = NULL;
                        int file_found = 0;

                        while(stemp != NULL)
                        {
                            if(strcmp(stemp->filename, temp->filename) == 0)
                            {
                                file_found = 1;
                                (stemp->wordcount)++;
                                break;
                            }
                            else
                            {
                                sprev = stemp;
                                stemp = stemp->sublink;
                            }

                        }
                        //file is different
                        if(file_found == 0)
                        {

                            S_node *snew = malloc(sizeof(S_node));
                            if(snew == NULL)
                            {
                                return FAILURE;
                            }
                            snew->wordcount = 1;
                            strcpy(snew->filename, temp->filename);
                            snew->sublink = NULL;

                            sprev->sublink = snew;

                            (mtemp->filecount)++;
                            
                        }
                        break;
                    }
                    else
                    {
                        mprev = mtemp;
                        mtemp = mtemp->mlink;
                    }
                }

                //word is different
                //create mainnode, subnode
                if(word_found == 0)
                {

                    M_node *mnew = malloc(sizeof(M_node));
                    if(mnew == NULL)
                    {
                        return FAILURE;
                    }
                    S_node *snew = malloc(sizeof(S_node));
                    if(snew == NULL)
                    {
                        return FAILURE;
                    }
                    mnew->filecount = 1;
                    strcpy(mnew->word, input_word);
                    mnew->slink = snew;
                    mnew->mlink = NULL;

                    snew->wordcount = 1;
                    strcpy(snew->filename, temp->filename);
                    snew->sublink = NULL;

                    mprev->mlink = mnew;
                }
            }
        }
        fclose(fptr);
        temp = temp->link;
    }
    return SUCCESS;
}