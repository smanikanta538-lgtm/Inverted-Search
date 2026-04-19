#include "header.h"

int update_database(hash_t *arr, Flist **head) 
{
    char file_name[30];
    printf("\nUpdate Database Selected\n\n");
    printf("Enter new filename to add : ");
    if(scanf("%29s", file_name) != 1) return FAILURE;

    // 1. Check the extn .txt
    if(strstr(file_name, ".txt") == NULL)
    {
        printf("\nError: %s is not a .txt file.\n\n", file_name);
        return FAILURE;
    }

    // 2. Check file is present or not
    FILE *fptr = fopen(file_name, "r");
    if(fptr == NULL)
    {
        printf("\nError: %s file is not present in the directory.\n\n", file_name);
        return FAILURE;
    }

    // 3. Check the empty or not
    fseek(fptr, 0, SEEK_END);
    if(ftell(fptr) == 0)
    {
        printf("\nError: %s file is empty.\n\n", file_name);
        fclose(fptr);
        return FAILURE;
    }
    fclose(fptr); // Close after checking

    // 4. Check the duplicate or not (add in flist at last position)
    int ret = inseart_last(head, file_name);
    if(ret == DUPLICATE) 
    {
        printf("\nError: %s is already in the database.\n\n", file_name);
        return FAILURE;
    } 
    else if(ret == FAILURE) 
    {
        printf("\nError: Failed to add %s to file list.\n\n", file_name);
        return FAILURE;
    }

    printf("\nUpdating Database...\n\n");

    // 5. Find the last node we just inserted
    Flist *temp = *head;
    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    // 6. create_database(arr, lastnode)
    // By passing 'temp' (which has temp->link == NULL), it only processes this single new file!
    if(create_database(arr, temp) == SUCCESS) 
    {
        printf("\nFile %s is updated successfully to the database.\n\n", file_name);
        return SUCCESS;
    }
    else
    {
        printf("\nError: Failed to update database with %s\n\n", file_name);
        return FAILURE;
    }
}