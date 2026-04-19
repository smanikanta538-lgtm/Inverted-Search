#include "header.h"

int read_and_validate(int argc, char *argv[], Flist **head)
{
    int flag = 0;
    //take CLA one by one
    for(int i=1; i<argc; i++)
    {
        //check argv[i] exten is .txt or not
        if(strstr(argv[i], ".txt") != NULL)
        {
            //check file is present or not
            FILE *fptr = fopen(argv[i], "r");
            if(fptr != NULL)
            {
                //check if file is empty or not
                fseek(fptr, 0, SEEK_END);
                if(ftell(fptr) > 0)
                {
                    if(inseart_last(head, argv[i]) == SUCCESS)
                    {
                        printf("%s file successfully added in list\n", argv[i]);
                        flag = 1;
                    }
                    else
                    {
                        printf("%s is duplicate file\n", argv[i]);
                    }
                }
                else
                {
                    printf("%s file is empty\n",argv[i]);
                }
                fclose(fptr); //close the file
            }
            else
            {
                printf("%s file is not present\n",argv[i]);
            }
        }
        else
        {
            printf("%s is not .txt file\n",argv[i]);
        }
    }
    if(flag)
    {
        return SUCCESS;
    }
    else
    {
        return FAILURE;
    }
}

int inseart_last(Flist **head, char *filename)
{
    //create the node and update the value
    Flist *new = malloc(sizeof(Flist));
    if(new == NULL)
    {
        return FAILURE;
    }
    strcpy(new->filename, filename);
    new->link = NULL;
    //check the list is empty or not
    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }
     // traverse list to check duplicates and reach last node
    Flist *temp = *head;
    while (temp->link != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            free(new); // avoid memory leak
            return DUPLICATE;
        }
        temp = temp->link;
    }

    // check last node also
    if (strcmp(temp->filename, filename) == 0)
    {
        free(new);
        return DUPLICATE;
    }

    // attach new node at the end
    temp->link = new;
    return SUCCESS;

}