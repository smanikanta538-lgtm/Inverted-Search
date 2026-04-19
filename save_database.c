#include "header.h"

void save_database(hash_t *arr) 
{
    char backup_file[30];
    printf("Enter the filename to save database (e.g., backup.txt): ");
    scanf("%s", backup_file);

    // Basic validation to ensure they type a .txt file
    if(strstr(backup_file, ".txt") == NULL) 
    {
        printf("Error: Please enter a valid .txt filename to save.\n");
        return;
    }

    FILE *fptr = fopen(backup_file, "w");
    if(fptr == NULL) 
    {
        printf("Error: Unable to open file to save database.\n");
        return;
    }

    // Traverse the entire array and write node data into the file
    for(int i = 0; i < 27; i++) 
    {
        if(arr[i].link != NULL) 
        {
            M_node *mtemp = arr[i].link;
            while(mtemp != NULL) 
            {
                fprintf(fptr, "#%d;%s;%d;", i, mtemp->word, mtemp->filecount);
                
                S_node *stemp = mtemp->slink;
                while(stemp != NULL) 
                {
                    fprintf(fptr, "%s;%d;", stemp->filename, stemp->wordcount);
                    stemp = stemp->sublink;
                }
                fprintf(fptr, "#\n"); // End of that specific word's entry
                mtemp = mtemp->mlink;
            }
        }
    }
    fclose(fptr);
    printf("Database saved successfully to %s\n\n", backup_file);
}