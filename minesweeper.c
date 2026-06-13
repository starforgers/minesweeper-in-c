#include <stdio.h>
#include <string.h>

#define MAX_PROFILES 10
#define MAX_NAME_LENGTH 21

void 
displayDivider()
{
    printf("*************************************************\n");
}

char
mainMenu(char menuChoice)
{
        printf("\n******************* MAIN MENU *******************\n");

        printf("\nSelect action:\n\n");
        printf("[S]tart Game\n");
        printf("[C]reate Level\n");
        printf("[P]rofiles\n");
        printf("[V]iew Statistics\n");
        printf("[Q]uit\n\n");

        displayDivider();
        printf("\nWhat would you like to do?\n");
        printf("Enter choice: ");
        scanf(" %c", &menuChoice);
        printf("\n");

    return menuChoice;
}

void
arrangeAlphabetically(char profileNames[][MAX_NAME_LENGTH], int numProfiles) // For arranging profile names in profiles() function alphabetically 
{
    int i, j;
    char temp[MAX_NAME_LENGTH];

    for (i = 0; i < numProfiles - 1; i++)
    {
        for (j = i + 1; j < numProfiles; j++)
        {
            if (strcmp(profileNames[j], profileNames[i]) < 0)
            {
                strcpy(temp, profileNames[i]);
                strcpy(profileNames[i], profileNames[j]);
                strcpy(profileNames[j], temp);
            }
        }
    }
}

int
checkExistingProfiles(char nameHolder[], char profileNames[][MAX_NAME_LENGTH], int numProfiles)
{
    int j = 0;
    while (nameHolder[j] != '\0')
    {
        if (nameHolder[j] >= 'a' && nameHolder[j] <= 'z')
            return -1; // Name contains a lowercase letter
        j++;
    }

    for (int i = 0; i < numProfiles; i++)
    {
        if (strcmp(nameHolder, profileNames[i]) == 0)
            return 0; // Name already exists
    }
    return 1; // Name is unique
}

void
profiles(char profileChoice, char profileNames[][MAX_NAME_LENGTH], char nameHolder[], int *numProfiles, char toDelete[])
{
    displayDivider();
    printf("\nSelect action:\n\n");
    printf("[C]reate New Profile\n");
    printf("[S]elect Existing Profile\n");
    printf("[D]elete a Profile\n");
    printf("[B]ack to Main Menu\n\n");

    displayDivider();

    printf("\nWhat would you like to do?\n");
    printf("Enter choice: ");
    scanf(" %c", &profileChoice);
    printf("\n");

    if (profileChoice == 'C' || profileChoice == 'c') // Create profile
    {
        displayDivider();
        printf("\nYou have selected to CREATE a new profile.\n");
        printf("\nNote that profile names must be:\n");
        printf(">> Unique\n>> 3 to 20 characters in length\n>> In uppercase letters\n\n");
        displayDivider();
        
        if (*numProfiles < MAX_PROFILES)
        {
            printf("\nWhat's your name, player?\n");
            printf("Enter name: ");
            scanf("%s", nameHolder);
            printf("\n");
            displayDivider();

            if (strlen(nameHolder) >= 3 && strlen(nameHolder) <= 20)
            {
                if (checkExistingProfiles(nameHolder, profileNames, *numProfiles) == 1)
                {
                    printf("\nWelcome, %s!\nYour profile has been successfully created.\n", nameHolder);
                    strcpy(profileNames[*numProfiles], nameHolder);
                    (*numProfiles)++;
                }
                else if (checkExistingProfiles(nameHolder, profileNames, *numProfiles) == 0)
                {
                    printf("\nProfile creation unsuccessful.\nProfile name '%s' already exists.\n", nameHolder);
                }
                else if (checkExistingProfiles(nameHolder, profileNames, *numProfiles) == -1)
                {
                    printf("\nProfile creation unsuccessful.\nProfile name must be in uppercase letters.\n");
                }
            }
            else
            {
                printf("Profile creation unsuccessful.\nProfile name must be between 3 and 20 characters.\n");
            }
        }
        else
        {
            printf("Maximum number of profiles reached. Please delete one first.\n");
        }
    }

    else if (profileChoice == 'S' || profileChoice == 's') // Select profile
    {
        if (*numProfiles == 0)
        {
            printf("\nNo profiles currently exist.\n");
        }

        else
        {
            arrangeAlphabetically(profileNames, *numProfiles);
            printf("\nExisting Profiles: \n\n");
        
            for (int i = 0; i < *numProfiles; i++)
            {
                printf("%d) %s\n", i + 1, profileNames[i]);
            }
        }
    }

    else if (profileChoice == 'D' || profileChoice == 'd') // Delete profile
    {
        char toDelete[MAX_NAME_LENGTH];
        char confirmDelete;
        if (*numProfiles > 0)
        {
            displayDivider();
            printf("\nYou have selected to DELETE a profile.\n");
            printf("Please enter the profile name you wish to delete.\n(Press '0' to go back.)\n\n");
            arrangeAlphabetically(profileNames, *numProfiles);

            for (int i = 0; i < *numProfiles; i++)
            {
                printf("%d) %s\n", i + 1, profileNames[i]); 
            }

            printf("\nEnter profile name: ");
            scanf("%s", toDelete);

        for (int j = 0; j < *numProfiles; j++)
        {
            if (strcmp(toDelete, profileNames[j]) == 0)
            {
                printf("\nAre you sure you want to delete profile %s?\n", profileNames[j]);
                printf("Enter [Y/N]: ");
                scanf(" %c", &confirmDelete);
                if (confirmDelete == 'Y' || confirmDelete == 'y')
                {
                    for (int i = j - 1; i < *numProfiles - 1; i++)
                    {   
                        strcpy(profileNames[i], profileNames[i + 1]);
                    }
                    (*numProfiles)--; // Decrease the number of profiles
                    printf("\nProfile successfully deleted!\n");
                }                
                else if (confirmDelete == 'N' || confirmDelete == 'n')
                printf("\nNo profile deleted.\n");
            }
            else if (strcmp(toDelete, "0") == 0)
                printf("\nReturned to main menu.\n");
            else
                printf("\nInvalid input. Please try again.\n");
        }    
        }  
        else if (*numProfiles == 0)
            printf("\nThere are currently no profiles you can delete.\n");
    }
    else
        printf("Invalid input. Please try again.\n");
}


int main()
{
    int game = 0; // Program loops while this flag is set to 0
    int numProfiles = 0; // Number of currently existing profiles

    char toDelete[MAX_NAME_LENGTH];
    char profileChoice = 0; // Player input in profiles() function
    char menuChoice = 0; // Player input in mainMenu() function
    char nameHolder[MAX_NAME_LENGTH]; // Temp variable used to check profile name validity
    char profileNames[MAX_PROFILES][MAX_NAME_LENGTH]; // Stores all profiles
    char option; // Stores return value of mainMenu() function
    
    while (game != 1)
    {
        option = mainMenu(menuChoice);
        /*if (option == 'S' || option == 's')*/
        /*if (option == 'C' || option == 'c')*/
        if (option == 'P' || option == 'p') // If player chooses option PROFILES
            profiles(profileChoice, profileNames, nameHolder, &numProfiles, toDelete);
        /*if (option == 'V' || option == 'v')*/
        else if (option == 'Q' || option == 'q') // If player chooses option QUIT
        { 
            printf("You have exited the game. Thank you for playing!");
            game = 1; // Exit loop and terminate program
        }
        else
            printf("Invalid input. Please try again.\n");
    }
    return 0;
}