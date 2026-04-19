#include "header.h"

// Helper function to clear input buffer (prevents infinite loops if user enters letters instead of numbers)
void clear_input_buffer() 
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main(int argc, char *argv[])
{
    Flist *head = NULL;
    int opt;
    hash_t arr[27];
    
    // Initialize hash array
    for(int i = 0; i < 27; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }
    // Check if the command line arguments are valid text files
    if(read_and_validate(argc, argv, &head) == SUCCESS)
    {
        printf("\nInputs are validated and files added in database successfully\n\n");
        
        while(1)
        {
            printf("--------------------------------------------------\n");
            printf("Select your choice among following options:\n");
            printf("1. Create Database\n");
            printf("2. Display Database\n");
            printf("3. Search Database\n");
            printf("4. Update Database\n");
            printf("5. Save Database\n");
            printf("6. Exit\n");
            printf("--------------------------------------------------\n");
            printf("Enter your choice: ");
            
            if (scanf("%d", &opt) != 1)
            {
                printf("\nInvalid input! Please enter a number.\n\n");
                clear_input_buffer();
                continue; //show menu again
            }
            
            
            switch(opt)
            {
                case 1:
                    if(create_database(arr, head) == SUCCESS) 
                    {
                        printf("\nCreate Database Selected\n\n");
                        printf("Database created successfully\n\n");
                    }
                    break;
                case 2:
                    printf("\nDisplay Database selected\n");
                    display_database(arr);
                    printf("\n");
                    break;
                case 3:
                    search_database(arr);
                    break;
                case 4:
                    update_database(arr, &head);
                    break;
                case 5:
                    save_database(arr);
                    break;
                case 6:
                    printf("\nExiting program......\n");
                    return 0;
                default:
                    printf("please enter valid option (1-6).\n\n");
            }
        }
    }
    else
    {
        printf("Error : read and validation is not done completely\n");
    }
    return 0;
}