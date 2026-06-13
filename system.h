
/* General precondition for inputs: Inputs that require integer input 
	must only be filled with integer input*/

#include "util.h"

#define CLASSIC_HARD 2
#define CLASSIC_EASY 1

#define CUSTOM 0


#define EASY_ROWS 8
#define EASY_COLS 8
#define EASY_BOMBS 10

#define HARD_ROWS 10
#define HARD_COLS 15
#define HARD_BOMBS 35

#define READY_TO_CREATE 0
#define QUIT_CREATE 2
#define UNABLE_TO_CREATE 1

#define MAX_PROFILES 10

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h>


#define MAXSIZE 15

typedef char string20[21]; 
typedef char string40[41];

struct Grid
{
	int rowSize;
	int colSize;
	int selectedX;
	int selectedY;
	
	int bombSquares[MAXSIZE][MAXSIZE];
	int numberSquares[MAXSIZE][MAXSIZE];
	int coveredSquares[MAXSIZE][MAXSIZE];
	int flaggedSquares[MAXSIZE][MAXSIZE];
	
	string20 gameType;
	string20 gameOutcome;
	string20 owner;
	
	int minutes;
	int seconds;
	int totalTime;
};

struct Profile
{
	string20 name;
	
	int won;
	int lost;

	
	struct Grid recent1;
	struct Grid recent2;
	struct Grid recent3;	
};

struct PlayerList
{
	struct Profile player[10];
	int numProfiles;
	int chosenProfile;
};

struct Leaderboard
{
	struct Grid bestTimesEasy[10];
	
	struct Grid bestTimesHard[10];
	
	
	int totalGamesInEasyLeaderboard;
	int totalGamesInHardLeaderboard;
	
};

/*  This function calculates the time taken to solve a board.
	@param timeStart - point of time where the player begins solving the board
    @param timeEnd - point of time where the player finishes solving the board
    @param grid - represents the game board
	@return none
	Pre-condition: 'timeStart' and 'timeEnd' are of data type time_t that represent the value gotten from time() function for 
 	starting and finishing a board respectively */

void timeTaken(time_t timeStart, time_t timeEnd, struct Grid* grid)
{
	int time = difftime(timeEnd, timeStart);
	//since difftime returns the time taken in seconds, we must do the ff operations to get the minutes and seconds to be displayed
	int minutes = time/60; 
	int seconds = time%60;

	//stores the values in the struct, to be used later in other functions
	grid->minutes = minutes;
	grid->seconds = seconds;
	grid->totalTime = time; 

	//prints the time taken
	printf("%40s Time Taken: %d minutes and %d seconds", " ", minutes, seconds);
}

/*  This function counts the number of bombs in the vicinity of a square.
    @param x - an x-coordinate on the board
    @param y - a y-coordinate on the board
	@param grid - represents the game board
	@param rowSize - number of rows in the board
	@param colSize - number of columns in the board
	@return none
	Pre-condition: 'x' and 'y' represent valid coordinates on the board
                   'rowSize' and 'colSize' are positive integers representing the dimensions of the board */

void countVicinityBomb(int x, int y, struct Grid* grid, int rowSize, int colSize)
{
	grid->numberSquares[y][x] = 0;
	
        	for (int i = y - 1; i<=y + 1; i++) 
		{
 	           for (int j = x - 1; j<=x + 1; j++) 
			{
				if(i>=0 && j>=0 && i<rowSize && j<colSize) //makes it so that we don't access index beyond the grid size
        	        		grid->numberSquares[y][x] += grid->bombSquares[i][j]; //sums up the bombs in vicinity of (x,y) tile
            		}
        	}
}

/*  This function assigns the numbers of the tiles based on the bombs that are in their vicinity.
	@param rowSize - number of rows in the board
	@param colSize - number of columns in the board
	@param grid - represents the game board
	@return nothing
	Pre-condition: 'rowSize' and 'colSize' should be positive integers representing the dimensions of the board */

void setNumbers(int rowSize, int colSize, struct Grid* grid)
{
	//this basically initiates the countVicinityBomb function to all grid tiles so that there is a number for each tile
	for(int i = 0; i<rowSize; i++)
	{
		for(int j = 0; j<colSize; j++)
		{
			countVicinityBomb(j, i, grid, rowSize, colSize);//assigns a number based on bombs around it on coordinate (j,i)
		}
	}
}

/*  This function calculates the total number of bombs in the grid.
	@param rowSize - number of rows on the board
	@param colSize - number of columns on the board
	@param numBomb - number of bombs
	@param grid - represents the game board
	@return total number of bombs across the board
	Pre-condition: 'rowSize' and 'colSize' should be positive integers representing the dimensions of the board */

int getTotalBomb(int rowSize, int colSize, struct Grid* grid)
{
	int total = 0;
	for(int i=0; i<rowSize; i++)
	{
		for(int j=0; j<colSize; j++)
		{
			total += grid->bombSquares[i][j];//sums up the bombs
		}
	}
	return total;
}

/*  This function randomly places bombs on the board based on its dimensions.
	@param rowSize - number of rows on the board
	@param colSize - number of columns on the board
	@param numBomb - number of bombs
	@param grid - represents the grid and determines the types of squares on the board
	@return none
	Pre-condition: 'rowSize' and 'colSize' should be positive integers representing the dimensions of the board
                   the random number generator must only generate numbers from 0 to the number of rows or columns */

void placeBomb(int rowSize, int colSize, int numBomb, struct Grid* grid)
{
	int i;

	for(i=0; i<rowSize; i++)
	{
		for(int j=0; j<colSize; j++)
		{	
			grid->bombSquares[i][j] = 0;//initiates all tiles to have 0 bombs instead of garbage value
		}		
	}
    i=0; //resets i
    //in the unlikely event that there are more bombs than the total amount of tiles in the grid, this wouldn't allow the function to place bombs
	//thus preventing an infinite loop later on
    if(colSize * rowSize > numBomb)
	while(i<numBomb)
	{
	
		int randCol = rand() % colSize;
		int randRow = rand() % rowSize;
		/*there is a chance that both the current randRow and randCol is the same as those before it.
  		This condition makes it so that it will not place a bomb nor increment i. Thus, it prevents 
    		the bombs from placing a bomb in a tile where there is already a bomb*/
		if(grid->bombSquares[randRow][randCol] == 0)
		{
			grid->bombSquares[randRow][randCol] = 1;//places a bomb
			i++;
		}
	}
}

/*  This function initializes the squares on the board based on their type. This ensures that there is no garbage value.
	@param rowSize - number of rows on the board
	@param colSize - number of columns on the board
	@param grid - used to determine the type of squares on the board
	@return none
	Pre-condition: 'rowSize' and 'colSize' should be positive integers representing the dimensions of the board */

void initializeSquares(int rowSize, int colSize, struct Grid* grid)
{
	int i;
	int j;
	
	for(i = 0; i<rowSize; i++)
	{
		for(j=0; j<colSize; j++)
		{
			grid->coveredSquares[i][j] = 1;//makes it so that the tiles are covered
			grid->flaggedSquares[i][j] = 0;//makes it so that the tiles are unflagged
		}
	}
}

/*  This function reveals tiles on the game board and their neighboring tiles.
	@param x - represents an x-coordinate of a tile
	@param y - represents a y-coordinate of a tile
	@param grid - represents the game board
	@param rowSize - number of rows on the board
	@param colSize - number of columns on the board
	@return 0 to indicate completion
	Pre-condition: 'x' and 'y' represent valid coordinates on the grid
                   'rowSize' and 'colSize' should be positive integers representing the dimensions of the board */

void showTiles(int x, int y, struct Grid* grid, int rowSize, int colSize)
{
	int runState = 1;
	
	if (x < 0 || x >= colSize || y < 0 || y >= rowSize)
    runState = 0;
   
    if (grid->coveredSquares[y][x] == 0 || grid->flaggedSquares[y][x] == 1) //this stops the function when 
    runState = 0;
    	   
	while(runState)
	{
    	// stop recursion conditions
    	grid->coveredSquares[y][x] = 0;
		runState = 0;
   
  	  if (grid->numberSquares[y][x] == 0) 
		{
       		//adjacent loop
        	for (int i = y - 1; i<=y + 1; i++) 
			{
 	           for (int j = x - 1; j<=x + 1; j++) 
				{
					if(grid->coveredSquares[i][j])
					{
						
						showTiles(j, i, grid, rowSize, colSize);//recursion so that the adjacent zeros will keep revealing until there is no longer an adjacent zero
					}
        	        
            	}
        	}
    	}
	}
}

/*  This function saves leaderboard struct/data to a binary file.
    @param rankings - the leaderboard data
    @return none
    Pre-condition: the data contained in 'rankings' is properly formatted
                   'rankings.bin' is accessible for editing */

void saveLeaderboardFile(struct Leaderboard* rankings)
{
	FILE *file;
	
	file = fopen("rankings.bin", "wb");
	
	fwrite(rankings, sizeof(struct Leaderboard), 1, file);
	
	fclose(file);
}

/*  This function saves the PlayerList struct/data to a file
	@param list - contains profile data
	@return none
	Pre-condition: the data in 'list' is properly formatted 
                   'game.bin' is accessible for editing  */

void saveToFile(struct PlayerList* list)
{
	FILE *file;
	
	file = fopen("game.bin", "wb");
	
	fwrite(list, sizeof(struct PlayerList), 1, file);
	
	fclose(file);
}

/*  This function creates a binary file to save leaderboard data if it does not yet exist.
	It also initiates some necessary values.
    @param rankings - the leaderboard struct/data
    @return none
    Pre-condition: the data contained in 'rankings' is properly formatted
                   'rankings.bin' is accessible for editing */

void createLeaderboardFile(struct Leaderboard* rankings)
{
	FILE *file;
	
	file = fopen("rankings.bin", "rb");
	
	if(file == NULL)
	{
		rankings->totalGamesInEasyLeaderboard = 0;
		rankings->totalGamesInHardLeaderboard = 0;
		rankings->bestTimesEasy[0].totalTime = 0;
		rankings->bestTimesHard[0].totalTime = 0;
		
		file = fopen("rankings.bin", "wb");		
		fwrite(rankings, sizeof(struct Leaderboard), 1, file);
	}
	
	fclose(file);
}

/*  This function loads the data from the leaderboard file into the game.
    @param rankings - the leaderboard data
    @return none
    Pre-condition: the data contained in 'rankings' is properly formatted
                   'rankings.bin' is accessible for editing */

void loadFromLeaderboardFile(struct Leaderboard* rankings)
{
	FILE *file;
	
	file = fopen("rankings.bin", "rb");
	
	fread(rankings, sizeof(struct Leaderboard), 1, file);
	
	fclose(file);
}

/*  This function loads the saved PlayerList data from the game file into the game.
    @param list - the profile data
    @return none
    Pre-condition: the data contained in 'list' is properly formatted
                   'game.bin' is accessible for editing */

void loadFromFile(struct PlayerList* list)
{
	FILE *file;
	
	file = fopen("game.bin", "rb");
	
	fread(list, sizeof(struct PlayerList), 1, file);
	
	fclose(file);
}

/*  This function arranges the list of profiles in alphabetical order in the selection menu.
	@param PlayerList - list of profiles that currently exist
	@return none
	Pre-condition: all names are in uppercase letters, 3-20 characters in length, and do not contain numbers or special characters */

void
arrangeAlphabetically(struct PlayerList* PlayerList) // For arranging profile names in profiles() function alphabetically 
{
    int i, j;
	struct Profile temp;
	
	//selection sort
    for (i = 0; i < PlayerList->numProfiles - 1; i++)
    {
        for (j = i + 1; j < PlayerList->numProfiles; j++)
        {
            if (strcmp(PlayerList->player[j].name, PlayerList->player[i].name) < 0)
            {
                temp = PlayerList->player[i];
                PlayerList->player[i] = PlayerList->player[j];
                PlayerList->player[j] = temp;
            }
        }
    }
}

/*  This function gets the index of a profile.
	@param list - contains profile data
	@param selectedName - the name of the selected profile
	@return the index of the selected profile and -1 if it does not exist
	Pre-condition: 'selectedName' must be in uppercase letters, 3-20 characters in length, and do not contain numbers or special characters */

int getSelectedProfileIndex(struct PlayerList *list, char* selectedName)
{
	for(int i=0; i<list->numProfiles; i++)
	{
		if(strcmp(list->player[i].name, selectedName) == 0)//checks if there is a match among the profiles
		{
			return i;//returns the index
		}	
	}
	return -1;//profile with the selectedName does not exist
}

/*  This function checks if a certain file already exists.
    @param fileName - name of the file to be checked
    @return 1 if file exists, 0 otherwise
    Pre-condition: filename must be, at most, 50 characters long */

int doesFileExist(char fileName[]) {
    
    char actualFile[65]; // + 5 for ".txt\0"
    if (strlen(fileName) > 50) {
        printf("Filename is too long.\n");
        return -1; // error
    }
    //puts the folder name and .txt
    strcpy(actualFile, "levels\\");
    strcat(actualFile, fileName);
    strcat(actualFile, ".txt");    
    
    FILE *fp = fopen(actualFile, "r");
    if (fp != NULL) {
        fclose(fp);
        return 1; // file exists
    }

    return 0; // file does not exist
}

/*  This function validates a profile name.
	@param list - contains profile data
	@param name - temporary variable that contains the string to be checked
	@return -1 if the name contains a character that is not an uppercase letter, 0 if the name already exists in the list of profiles, and 1 if the name is unique
	Pre-condition: 'name' is in all uppercase letters, 3-20 characters in length, and does not contain numbers or special characters */

int
checkProfiles(struct PlayerList* list, string20 name)
{
    int j = 0;
    
    while (name[j] != '\0')
    {
        if (name[j] < 'A' || name[j] > 'Z')
            return -1; // Name contains a character that is not an uppercase letter
        j++;
    }

    for (int i = 0; i < list->numProfiles; i++)
    {
        if (strcmp(name, list->player[i].name) == 0)
            return 0; // Name already exists
    }
    return 1; // Name is unique
}

/*  This function checks if a custom level is valid by counting the number of mines in it.
    @param grid - represents the game board
    @param rowSize - number of rows in the board
    @param colSize - number of columns in the board
    @return 0 to indicate an invalid level, 1 otherwise
    Pre-condition: 'rowSize' and 'colSize' should be positive integers representing the dimensions of the board */

int checkValidityCreateLevel(struct Grid* grid, int rowSize, int colSize)
{
	int totalMines = 0;
	
	for(int i=0; i<rowSize; i++)
	{
		for(int j=0; j<colSize; j++)
		{
			totalMines += grid->bombSquares[i][j]; //gets the total number of mines
		}
	}
	
	if(totalMines == rowSize * colSize || totalMines == 0)//checks if there is atleast one bomb or atleast one tile without a bomb
		return 0; //invalid level
	else
		return 1;//valid level
}

/*  This function accepts user inputs for the row and column size of the board and checks their validity.
    @param grid - represents the game board
    @return none
    Pre-condition: the row and column sizes must be positive integers representing the dimensions of the board */

void inputRowCol(struct Grid* grid)
{
	int rowSize;
	int colSize;
	int inputStateX = 1;
	int inputStateY = 1;
	
		while(inputStateY)//kept inside the loop
		{
			system("cls");
			displayLevelCreatorBanner();
			printf(" \n");
			centerAlign("How many rows do you want to have: ");
			scanf("%d", &rowSize);
			
			
			if(rowSize > 10 || rowSize < 5)//limits of rowSize as per MP specs
			{
				system("cls");
				displayPrompt("Invalid Row Size, Row Size must be from 5 to 10");
			}
			else
			{
				inputStateY = 0;//terminates the loop once there is a valid input
				grid->rowSize = rowSize;
			}
		}
		while(inputStateX)
		{
			system("cls");
			displayLevelCreatorBanner();
			printf(" \n");
			centerAlign("How many columns do you want to have: ");
			scanf("%d", &colSize);
			if(colSize > 15 || colSize < 5)//limits of colSize as per MP specs
			{
				system("cls");
				displayPrompt("Invalid Column Size, Column Size must be from 5 to 15");
			}
			else
				{
					inputStateX = 0;//terminates the loop once there is a valid input
					grid->colSize = colSize;
				}
		}

}

/*  This function searches for the filename of a custom level a player wants to open.
    @param fileName - the name of the file to be searched
    @param runState - determines if the game should return to the main menu
    @return none
    Pre-condition: the custom level files should be located in a directory named "levels" */

void findLevelFileName(char* fileName, int* runState)
{
	int inputState = 1;
	char tempFileName[65];
	
	do{
		system("cls");
		displayCustomLevelBanner();
		printf(" \n");
		printf(" \n");
		centerAlign("Type the filename you want to play. Type 0 to go back"); printf(" \n");
		
		printf(" \n");
		printf("%47s Enter filename: ", " ");
		scanf("%s", tempFileName);
		
		if(strcmp(tempFileName, "0") == 0)//if the user selected 0 to quit
		{
			inputState = 0;
			*runState = 0;
		}
		else if(doesFileExist(tempFileName) == 0) //if the file does not exist
		{
			system("cls");
			displayPrompt("Filename not found.");
		}
		else
		{
			//put the folder name and .txt extension
			strcpy(fileName, "levels\\");
			strcat(fileName, tempFileName);
			strcat(fileName, ".txt");
			inputState = 0;//ends the loop
		}
	}while(inputState);
	

}

/*  This function checks the validity of a custom level filename.
	@param fileName - the player's desired filename for checking
    @param runState - determines if the game should return to the main menu
	@return none
	Pre-condition: the file name must not be greater than 50 characters and it must not contain
					any file name or characters that is within Windows Reserved file name and characters*/

void inputFileName(char* fileName, int* runState)
{
	int inputState = 1;
	char tempFileName[65];
	
	do{
		system("cls");
		displayLevelCreatorBanner();
		printf(" \n");
		centerAlign("Type the filename for this custom level. Type 0 to go back"); printf(" \n");
		
		printf(" \n");
		printf("%47s Enter filename: ", " ");
		scanf("%s", tempFileName);

		if(strcmp(tempFileName, "0") == 0)//if the user inputs 0 to quit
		{
			inputState = 0;
			*runState = 0;
		}
		else if(doesFileExist(tempFileName))//if there is already a file with the name
		{
			system("cls");
			displayPrompt("Filename already exists. ");
		}
		else
		{
			//puts folder name and .txt for file manipulation purposes
			strcpy(fileName, "levels\\");
			strcat(fileName, tempFileName);
			strcat(fileName, ".txt");
			inputState = 0;
		}
	}while(inputState);
	
}

/*  This function prompts the player to create a profile upon running the program for the first time.
    @param list - stores profile data
    @return none
    Pre-condition: the player has no saved profiles to the game yet */

void createStartingProfile(struct PlayerList* list)
{
	string20 nameHolder;
	int createState = 1;
	
	int currentNum = 0;
	
	while(createState)
	{
		
		system("cls");
		printf(" \n");
		printf(" \n");
		printf(" \n");
		printDoubleHorizontalLine(40);
        centerAlign("In order to play the game, you must create a profile."); printf(" \n"); printf(" \n");
        centerAlign("Note that profile names must be:");printf(" \n");
        centerAlign(">> Unique                      "); printf(" \n");
        centerAlign(">> 3 to 20 characters in length"); printf(" \n");
        centerAlign(">> In uppercase letters        "); printf(" \n");
        printDoubleHorizontalLine(40);
        

            centerAlign("What's your name, player?");printf(" \n");
            
            printf("%47sEnter name: ", " ");
            scanf("%s", nameHolder);
            printf(" \n");
           	printDoubleHorizontalLine(40);

            if (strlen(nameHolder) >= 3 && strlen(nameHolder) <= 20)
            {
                if (checkProfiles(list, nameHolder) == 1)
                {
                    printf("\n%47sWelcome, %s!\n", " ", nameHolder);
                    centerAlign("Your profile has been successfully created.");printf(" \n");
                    
                    currentNum = list->numProfiles;
                    strcpy(list->player[currentNum].name, nameHolder);//this makes it so that it takes the next available index
                    list->numProfiles++;//adds 1 to number of profiles
                   
                    arrangeAlphabetically(list); //arranging of the profiles alphabetically
                    
                    //to update the chosen profile, after creation, the newly created profile is the one selected
                    list->chosenProfile = getSelectedProfileIndex(list, nameHolder);
					
					//initializes won and lost values of the newly created profile 
                    list->player[list->chosenProfile].won = 0;
                    list->player[list->chosenProfile].lost = 0;   
					     
	                createState = 0;
                    getch();   
                }
                else if (checkProfiles(list, nameHolder) == -1)//the name is not all capital letters
                {
                	system("cls");
                	printDoubleHorizontalLine(40);
                   	centerAlign("Profile creation unsuccessful"); printf(" \n");
                   	centerAlign("Profile name must be in uppercase letters"); printf(" \n");
                    printDoubleHorizontalLine(40);
                    getch();
                }
            }
            else//name is too long
            {
            		system("cls");
                	printDoubleHorizontalLine(40);
                   	centerAlign("Profile creation unsuccessful."); printf(" \n");
                   	centerAlign("Profile name must be between 3 and 20 characters."); printf(" \n");
                    printDoubleHorizontalLine(40);
                    getch();
            }
        }
}

/*  This function creates a file for storing player information.
	@param list - contains profile data
	@return none
	Pre-condition: 'game.bin' should not already exist */

void createFile(struct PlayerList* list)
{
	FILE *file;
	
	file = fopen("game.bin", "rb");
	
	if(file == NULL)
	{
		fclose(file);
		
		//initiates necessary values
		list->numProfiles = 0;
		list->chosenProfile = 0;
		
		//makes the user create a profile first before playing
		createStartingProfile(list);
		
		file = fopen("game.bin", "wb");		
		fwrite(list, sizeof(struct PlayerList), 1, file);//saves the whole PlayerList struct named list to the file
	}
	
	fclose(file);
}

/*  This function saves the final state of a board to a player profile.
	@param save - contains details of the final snapshot of the board upon winning/losing
	@param list - contains profile data
	@return none
	Pre-condition: the player must win, lose, or quit for a board to be saved to their recent games */

void saveGrid(struct Grid* save, struct PlayerList* list)
{
	int n = list->chosenProfile;//index of the current player
	
	//update of a new saved recent game
	list->player[n].recent3 = list->player[n].recent2;
	list->player[n].recent2 = list->player[n].recent1;
	list->player[n].recent1 = *save;
}

/*  This function displays the game board.
	@param print - represents the tile to be displayed
	@param rowSize - number of columns on the board
	@param colSize - number of rows on the board
	@param selectedX - the x-coordinate of the tile that the player has selected
	@param selectedY - the y-coordinate of the tile that the player has selected
	@return none
	Pre-condition: 'rowSize' and 'colSize' are positive integers that represent the dimensions of the board 
                   'selectedX' and 'selectedY' are positive integers that represent valid coordinates on the board */

void displayBoard(struct Grid* print, int rowSize, int colSize, int selectedX, int selectedY)
{
	char filledSquare[10] = "\xe2\x96\x89";
	char HorizontalLine[11] = "\xe2\x8e\xaf\xe2\x8e\xaf\xe2\x8e\xaf";
	print->selectedX = selectedX;
	print->selectedY = selectedY;
	print->colSize = colSize;
	print->rowSize = rowSize;
	
	int k = 1;//for the position of the cursor later
	
	
	iMoveCursor(60 - 3*colSize/2 - 1, k);//to center align the board
	
	for(int l = 0; l<colSize; l++)
		printf("%s", HorizontalLine);//print a horizontal line above the board
		
	k+=1;//updates the Y axis of the cursor
	
	for(int i = 0; i<rowSize; i++)
	{	
		iMoveCursor(60 - 3*colSize/2, k);//updates the cursor location 
		for(int j = 0; j<colSize; j++)
		{
			if(print->coveredSquares[i][j] == 1)
			{
				if(print->flaggedSquares[i][j])
				{
					iSetColor(I_COLOR_RED);
					printf("%s%s", filledSquare, (selectedX == j && selectedY == i) ? "< " : "  ");//if there is a flagged covered tile
				}
				else
				{
					iSetColor(I_COLOR_WHITE);
					printf("%s%s", filledSquare, (selectedX == j && selectedY == i) ? "< " : "  ");	//if there is an unflagged covered tile
				}
				iSetColor(I_COLOR_WHITE);
			}
			else if(print->coveredSquares[i][j] == 0 && print->bombSquares[i][j] == 0)
			{
				iSetColor((print->numberSquares[i][j] == 0) ? 0 : print->numberSquares[i][j] % 3 + 4);
				printf("%d%s", print->numberSquares[i][j], (selectedX == j && selectedY == i) ? "< " : "  ");//if there is an uncovered tile with no bombs, we print the number
				iSetColor(I_COLOR_WHITE);
			}
			else if(print->coveredSquares[i][j] == 0 && print->bombSquares[i][j] == 1)
			{
				if(i == selectedY && j == selectedX)
					iSetColor(I_COLOR_RED);//to highlight which bomb made the player lose
				if(print->flaggedSquares[i][j])
					iSetColor(I_COLOR_GREEN);//to highlight the bombs that the player had flagged
				
				printf("%s%s", "X", (selectedX == j && selectedY == i) ? "< " : "  ");//if the tile has a bomb and is uncovered
				iSetColor(I_COLOR_WHITE);
			}
			
		}
		k+=1;
		iMoveCursor(60 - 3*colSize/2 - 1, k);
		for(int l = 0; l<colSize; l++)
			printf("%s", HorizontalLine);//prints the horizontal line below each row
			
		k+=1;
			
	}
	printf(" \n");
	printf(" \n");
	printf(" \n");
}

/*  This function uncovers all the tiles on the board regardless of its contents.
	@param reveal - represents the tile to be revealed
	@param colSize - number of columns on the board
	@param rowSize - number of rows on the board
	@return none
	Pre-condition: 'rowSize' and 'colSize' are positive integers that represent the dimensions of the board  */

void revealAllTiles(struct Grid* reveal, int colSize, int rowSize)
{
	for(int i = 0; i < rowSize; i++)
	{
		for(int j = 0; j < colSize; j++)
		{
			reveal->coveredSquares[i][j] = 0;
		}
	}
}

/*  This function arranges the leaderboard data according to the players' best times.
    @param rankings - the leaderboard data
    @return none
    Pre-condition: only deals with 10 games (up to index 9) only */
void sortLeaderboard(struct Leaderboard* rankings)
{
	int i,j;
	
	struct Leaderboard temp;
	
	//selection sort
	for(i = 0; i<rankings->totalGamesInEasyLeaderboard - 1; i++)
	{
		for(j = i+1; j<rankings->totalGamesInEasyLeaderboard; j++)
		{
			if(rankings->bestTimesEasy[j].totalTime < rankings->bestTimesEasy[i].totalTime)
			{
				//swap
				temp.bestTimesEasy[0] = rankings->bestTimesEasy[i];
				rankings->bestTimesEasy[i] = rankings->bestTimesEasy[j];
				rankings->bestTimesEasy[j] = temp.bestTimesEasy[0];
			}
		}
		
	}

	//selection sort
	for(i = 0; i<rankings->totalGamesInHardLeaderboard; i++)
	{
		for(j = i+1; j<rankings->totalGamesInHardLeaderboard; j++)
		{
			if(rankings->bestTimesHard[j].totalTime < rankings->bestTimesHard[i].totalTime)
			{
				//swap
				temp.bestTimesHard[0] = rankings->bestTimesHard[i];
				rankings->bestTimesHard[i] = rankings->bestTimesHard[j];
				rankings->bestTimesHard[j] = temp.bestTimesHard[0];
			}
				
		}
		
	}
	
	saveLeaderboardFile(rankings);//save to file
}

/*  This function records players' best times to a leaderboard.
    @param save - game data to be saved
    @param list - profile data
    @param rankings - leaderboard data
    @param gameMode - the mode of difficulty of a game
    @return none
    Pre -condition: 'gameMode' must only be either 'CLASSIC_EASY' or 'CLASSIC_HARD'
                    leaderboard data is properly formatted */

void saveToLeaderboard(struct Grid* save, struct PlayerList* list, struct Leaderboard* rankings, int gameMode)
{
	int n = rankings->totalGamesInEasyLeaderboard - 1;
	strcpy(save->owner, list->player[list->chosenProfile].name);
	
	if(gameMode == CLASSIC_EASY)
	{
		if(rankings->totalGamesInEasyLeaderboard<10)
		{
			rankings->bestTimesEasy[rankings->totalGamesInEasyLeaderboard] = *save;
			rankings->totalGamesInEasyLeaderboard++;//direct save to the last index when there are less than 10 wins
		}
		else if(save->totalTime < rankings->bestTimesEasy[n].totalTime)
			rankings->bestTimesEasy[n] = *save;	//direct save if the game was faster than the current top 10 time.
		sortLeaderboard(rankings);//now this will determine what rank will that game have among the top 10
	}
	else if(gameMode == CLASSIC_HARD)//same logic as easy
	{
		if(rankings->totalGamesInHardLeaderboard<10)
		{
			rankings->bestTimesHard[rankings->totalGamesInHardLeaderboard] = *save;
			rankings->totalGamesInHardLeaderboard++;
		}
		else if(save->totalTime < rankings->bestTimesHard[n].totalTime)
			rankings->bestTimesHard[n] = *save;	
		sortLeaderboard(rankings);	
	}
	saveLeaderboardFile(rankings);//save to file after all the process
}

/*  This function determines if the player has won the game by counting the number of covered tiles that do not contain a mine.
	@param check - represents the tile inpsected by the player
	@param runState - determines if the game is still running
	@param x - represents an x-coordinate
	@param y - represents a y-coordinate
	@param rowSize - number of rows on the board
	@param colSize - number of columns on the board
	@param list - contains player information
	@param menuState - represents current state of the menu 
    @param timeStart - point of time a player begins solving the board
    @param rankings - contains the data on the overall player rankings in the game
    @param gameMode - mode of difficulty of the game
	@return none
	Pre-condition: 'x' and 'y' are positive integers that represent valid coordinates on the board
                   rowSize and colSize are positive integers that represent the dimensions of the board */

void 
winCondition(struct Grid* check, int* runState, int x, int y, int rowSize, int colSize, 
				struct PlayerList* list, int* menuState, time_t timeStart, struct Leaderboard* rankings, int gameMode)
{
	time_t timeEnd;
		
	int possibleTiles = 0;
	for(int i=0; i<rowSize; i++)
	{
		for(int j=0; j<colSize; j++)
		{
			possibleTiles += (!(check->bombSquares[i][j]) && check->coveredSquares[i][j]);
		}
	}
	
	if(possibleTiles == 0)
	{	
		
		time(&timeEnd);//gets the time when the player won
		
		list->player[list->chosenProfile].won++;//adds 1 win for the player
		
		strcpy(check->gameOutcome, "won");//saves the game outcome to the struct
		
		revealAllTiles(check, colSize, rowSize);//uncovers all the tiles
		
		displayWinAnimation();
		system("cls");
		displayBoard(check, rowSize, colSize, x, y);//since all the tiles are uncovered, this will now show where the bombs were and if they were flagged or not
		
		displayWinPrompt();
		timeTaken(timeStart, timeEnd, check);//displays the time taken
		
		saveToLeaderboard(check, list, rankings, gameMode);//checks if the game is good enough to be on the leaderboard
		saveGrid(check, list);//saves the grid into the recent games of the player
		//saves the file
		saveLeaderboardFile(rankings);
		saveToFile(list);
		
		
		
		//sets the "states" of the previous menus to 0 in order to be back on the main menu after the game
		*runState = !(*runState);
		*menuState = 0;
		getch();
	}
}

/*  This function determines if the player has lost the game by checking if the tile they inspected is a bomb square.
	@param check - represents the tile inpsected by the player
	@param runState - determines if the game is still running
	@param x - represents an x-coordinate
	@param y - represents a y-coordinate
	@param rowSize - number of rows on the board
	@param colSize - number of columns on the board
	@param list - contains player information
	@param menuState - represents the current state of the menu
	@return none
	Pre-condition: 'x' and 'y' are positive integers that represent valid coordinates on the board
                   rowSize and colSize are positive integers that represent the dimensions of the board */

void loseCondition(struct Grid* check, int* runState, int x, int y, int rowSize, int colSize, struct PlayerList* list, int* menuState)
{
	if(check->bombSquares[y][x] == 1 && check->flaggedSquares[y][x] == 0)//if the player revealed a bomb 
	{
		list->player[list->chosenProfile].lost++;//adds a loss to the player
		
		revealAllTiles(check, colSize, rowSize);
		
		strcpy(check->gameOutcome, "lost");//saves the outcome
		displayLoseAnimation();//a pretty nice animation
		system("cls");
		
		displayBoard(check, rowSize, colSize, x, y);//since all the tiles are uncovered, this will now show where the bombs were and if they were flagged or not, and which bomb exploded
		displayLosePrompt();
		
		
		saveGrid(check, list);//saves it on the recent games
		saveToFile(list);//saves the all the updated values of the list struct to the file
		
		//sets the "states" of the previous menus to 0 in order to be back on the main menu after the game
		*runState = !(*runState);
		*menuState = 0;
		getch();
	}
	
}

/*  This function sets the selected game mode of a board.
    @param grid - represents the game board
    @param gameMode - the actual game mode
    @return none
    Pre-condition: 'gameMode' should be a valid integer representing the game mode (1, 2, or 0) */

void setGameMode(struct Grid* grid, int gameMode)
{
	switch(gameMode)
	{
		case 1:
			strcpy(grid->gameType, "Easy Classic");
			break;
		case 2:
			strcpy(grid->gameType, "Hard Classic");
			break;
		case 0:
			strcpy(grid->gameType, "Custom");
			break;
	}
	
}

/*  This function allows the player to manipulate the game board. 
	@param grid - represents the game board
	@param rowSize - the number of rows on the board
	@param colSize - the number of columns on the board
	@param maxBombs - the maximum number of bombs that a board can contain
	@param list - contains player information
	@param menuState - represents the current state of the menu
    @param gameMode - represents the game mode
    @param rankings - contains leaderboard data
	@return none
	Pre-condition: 'rowSize and 'colSize' are positive integers that represents the dimensions of the board
                   'maxBombs' is a positive integer that represents the maximum amount of bombs in a board */

void gamePlay(struct Grid* grid, int rowSize, int colSize, int maxBombs, 
				struct PlayerList* list, int* menuState, int gameMode, struct Leaderboard* rankings)
{
	int gameState = 1;
	int inputState = 1;
	char key;
	int x = 0, y=0;
	
	time_t timeStart;
	time(&timeStart);
	
	if(gameMode == CLASSIC_EASY || gameMode == CLASSIC_HARD)//random bomb placement
	placeBomb(rowSize, colSize, maxBombs, grid);
	
	setGameMode(grid, gameMode);
	
	initializeSquares(rowSize, colSize, grid);//eliminates garbage values
	setNumbers(rowSize, colSize, grid);//initiates the numbers in each tiles
	
	//saves the size of the grid
	grid->colSize = colSize;
	grid->rowSize = rowSize;
	
	//wasd controls index 0
	do
	{
		inputState = 1;
		
		while(inputState)
		{
		system("cls");
		displayBoard(grid, rowSize, colSize, x, y);
		displayControls();
    	// Retrieve user input
    	key = getch();  // Get the pressed key
        	switch (key) //same logic as with the level creator but this has [F]Flag and [I]Inspect instead of Place and Remove bombs
			{	
            	case 'w': case 'W':
                	y = (y > 0) ? y - 1 : rowSize-1;
        	        break;
    	        case 's': case 'S':
        	        y = (y < rowSize-1) ? y + 1 : 0;
                	break;
	            case 'a': case 'A':
    	            x = (x > 0) ? x - 1 : colSize-1;
            	    break;
	            case 'd': case 'D':
	                x = (x < colSize-1) ? x + 1 : 0;
	                break;
	            case 'i': case 'I':
	               	inputState = 0;
	               	break;
	            case 'f': case 'F':
	            	inputState = 0;
	            	break;
	            case 'q': case 'Q': //quit sequence
	            	list->player[list->chosenProfile].lost++;
					
					strcpy(grid->gameOutcome, "quit");
					
					displayBoard(grid, rowSize, colSize, x, y);//prints the board
					displayLosePrompt();
					saveGrid(grid, list);//saves as recent game
					saveToFile(list);
					
					//terminates loops
	            	inputState = 0;
	            	gameState = 0;
	            	*menuState = 0;
	            	break;
			}
		}
		switch(key)//checks if the player wanted inspect or flag
		{
			case 'i': case 'I':
				showTiles(x, y, grid, rowSize, colSize);
				winCondition(grid, &gameState, x, y, rowSize, colSize, list, menuState, timeStart, rankings, gameMode);
				loseCondition(grid, &gameState, x, y, rowSize, colSize, list, menuState);
				break;
			case 'f':  case 'F':
				grid->flaggedSquares[y][x] = !(grid->flaggedSquares[y][x]);//f can be used to flag and deflag
				break;
		}
		
	}while(gameState);

}


/*  This function displays the game options for the classic game mode and executes the main game based on the player's selected difficulty level.
	@param list - contains player information
    @param rankings - contains leaderboard data
	@return none
	Pre-condition: the grid is appropriately initialized before the start of the game proper
                   the chosen difficulty level must be only either Easy or Difficult */

void classicGame(struct PlayerList* list, struct Leaderboard* rankings)
{
	struct Grid mainGrid;
	int selectState = 1;
	int choiceDifficulty = 1;  // Default selected option
	
    do{
    	system("cls");
    
        // Display the game menu with the current selected option represented with ->
        displayDifficulty(choiceDifficulty);
        
        // Check for key press
            char key = _getch();//same logic as with the level creator but this one is limited to up and down

            switch (key) 
			{
                case 'w': case 'W':
                    choiceDifficulty = (choiceDifficulty > 1) ? choiceDifficulty - 1 : 3;
                    break;
                case 's': case 'S':
                    choiceDifficulty = (choiceDifficulty < 3) ? choiceDifficulty + 1 : 1;
                    break;
                case ' '://confirmation key
                	switch(choiceDifficulty)
                	{
                		//initialize game with the parameters in line with the difficulty specs
                		case 1: 
                			gamePlay(&mainGrid, EASY_ROWS, EASY_COLS, EASY_BOMBS, list, &selectState, CLASSIC_EASY, rankings);
                			break;
                		case 2:
                			gamePlay(&mainGrid, HARD_ROWS, HARD_COLS, HARD_BOMBS, list, &selectState, CLASSIC_HARD, rankings);
                			break;
                		case 3:
                			quitPrompt(&selectState);
                			break;
					}
                	break;
                default:
                    break;
            }
        
	}while(selectState);
}
/*  This function displays the game options for the custom game mode and executes the main game based on the player's chosen custom level.
	@param list - contains player information
    @param grid - represents the game board
    @param selectState - determines if the player is in a state of selecting an option
    @param rankings - contains leaderboard data
	@return none
	Pre-condition: the grid is appropriately initialized before the start of the game proper
                   the chosen custom level exists within the "levels" directory */
void customGame(struct PlayerList* list, struct Grid* grid, int* selectState, struct Leaderboard* rankings)
{
	FILE *fp;
	int runState = 1;
	int i,j;
	
	char fileName[65];
	char temp;
	int totalBombs;
	
	strcpy(grid->gameType, "custom");
	
	system("cls");
	displayCustomLevelBanner();
	printf(" \n");
	printf(" \n");
	findLevelFileName(fileName, &runState);
	
	
	if(runState)
	{
		fp = fopen(fileName, "r");
		
		//get the sizes
		fscanf(fp, "%d", &grid->rowSize);
		fscanf(fp, "%d", &grid->colSize);
		
		fseek(fp, sizeof(char)*2, SEEK_CUR);//newline in windows is actually \r\n so we skip 2 chars
	
		for(i = 0; i < grid->rowSize; i++)
		{
			for(j = 0; j<grid->colSize; j++)
			{
				fscanf(fp, "%c", &temp);
				if(temp == '.')
					grid->bombSquares[i][j] = 0;//no bomb is .
				else if(temp == 'X')
					grid->bombSquares[i][j] = 1;//with bomb is X
			}
			
			if(j==grid->colSize)
			fseek(fp, sizeof(char)*2, SEEK_CUR);//same as above, windows newline is actually \r\n
			
		}
		
			
	fclose(fp);
	
	totalBombs = getTotalBomb(grid->rowSize, grid->colSize, grid);//get the total bombs
	gamePlay(grid, grid->rowSize, grid->colSize, totalBombs, list, selectState, CUSTOM, rankings);
	
	}

}

/*  This function displays the game options and lets the user select a game mode
	@param list - contains player information
    @param rankings - contains leaderboard data
	@return none
	Pre-condition: the player's chosen game mode must be either classic or custom */
void startGame(struct PlayerList* list, struct Leaderboard* rankings)
{
	struct Grid grid;
	int selectState = 1;
	int choiceGame = 1;  // Default selected option

    do{
    	system("cls");
    
        // Display the game menu with the current selected option represented with ->
        displayGameChoices(choiceGame);
        
        // Check for key press
            char key = _getch();//same logic as for the level creator but this one is limited to up and down

            switch (key) 
			{
                case 'w': case 'W':
                    choiceGame = (choiceGame > 1) ? choiceGame - 1 : 3;
                    break;
                case 's': case 'S':
                    choiceGame = (choiceGame < 3) ? choiceGame + 1 : 1;
                    break;
                case ' ':
                	switch(choiceGame)
                	{
                		case 1: 
                			classicGame(list, rankings);
                			selectState = 0;
                			break;
                		case 2:
                			customGame(list, &grid, &selectState, rankings);
                			break;
                		case 3:
                			quitPrompt(&selectState);
                			break;
					}
                	break;
                default:
                    break;
            }
        
	}while(selectState);
}

/*  This function displays the list of profiles that are currently saved into the game.
	@param selectedOption - the profile that the player has selected
	@param list - contains player information
	@return nothing
	Pre-condition: there must be at least one currently existing profile saved */	

void displayProfileList(int selectedOption, struct PlayerList* list) 
{
	int i;
	string20 temp[10];
	int n = list->chosenProfile;
	
	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	iSetColor(I_COLOR_RED);
	printf(" ");	
    centerAlign("Profile List:"); 
	printf(" \n");

	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	printf(" \n");
	
	displayUsernameWithStats(list->player[n].name, list->player[n].won, list->player[n].lost);
	
	
	centerAlign("Select Profiles:"); printf(" \n");
	printf(" \n");
	for(i=0; i< list->numProfiles; i++)
	{
		strcpy(temp[i], list->player[i].name);
		printf("%50s %s", (selectedOption == i+1) ? "->" : "  ", list->player[i].name);
		printf(" \n");
	}
	printf(" \n");
	printf("%50s  Quit", (selectedOption == i+1) ? "->" : "  ");
    printf(" \n");
	printf(" \n");
	printDoubleHorizontalLine(40);
    centerAlign("Select an option using [W] and [S] keys and press [space] to select");
    printf(" \n");
    printDoubleHorizontalLine(40);
}

/*  This function allows the player to delete a profile.
	@param list - contains player information
	@return nothing
	Pre-condition: there must be at least two existing profiles to be able to delete one.*/

void deleteProfile(struct PlayerList* list)
{
	string20 name;
	int selectedDelete = 1;
	char choice;
	int j;
	int foundMatch = 0;
	
	arrangeAlphabetically(list);
	
	if(list->numProfiles > 0)
	{
		
		
		system("cls");
		printf("\n\n\n ");
		printDoubleHorizontalLine(40);
    	centerAlign("You have selected to DELETE a profile."); printf(" \n");
    	printDoubleHorizontalLine(40);
    	 printf(" \n");
    	    
    	centerAlign("Type the name of the profile you wish to delete."); printf(" \n");
    	printf("%47s", " ");
    	scanf("%s", name);
    	
		    
		for (j = 0; j < list->numProfiles; j++)
        {
        	//will not delete if the name does not match any profile or if it matches the chosen profile
            if(strcmp(name, list->player[j].name) == 0 && strcmp(name, list->player[list->chosenProfile].name) != 0)
            {
            	printf(" \n");
            	centerAlign("Do you really wish to delete this profile? [Y/N]"); printf(" \n");
            	printf("%47s", " ");
            	scanf(" %c", &choice);
            	foundMatch = 1;
            	
            	switch(choice)
            	{
            		case 'y': case 'Y'://yes
            			for (int i = j; i < list->numProfiles  - selectedDelete; i++)
	                    {   
	                        list->player[i] = list->player[i+1]; //this gives the illusion of deleting, in reality it's just overwriting
	                    }
	                    
	                    if(j < list->chosenProfile)
	                    {
	                    	list->chosenProfile--;
						}
	                    
	                    	
		                list->numProfiles--; // Decrease the number of profiles
		                saveToFile(list);//saves the changes
		                
		                system("cls");
		              	displayPrompt("Profile successfully deleted!");
            			break;
            		case 'n': case 'N'://no
            			j = list->numProfiles;//ends loop
            			break;
            		default:
            			system("cls");
		              	displayPrompt("Invalid Input");
		                break;
				}
	        }
	        else if(strcmp(name, list->player[list->chosenProfile].name) == 0)//if it matches the chosen profile
	        {
	        	foundMatch = 1;
	        	j = list->numProfiles;
	        	system("cls");
		       	displayPrompt("You cannot delete the active profile.");
		       	
			}
	        
        }
        if(foundMatch == 0)//if no match
   		{
	    	system("cls");
	       	displayPrompt("No profile with that name exists.");
		}
            
    }
			
	else//in the unlikely event that there are no profiles
	{
		system("cls");
       	displayPrompt("There are currently no profiles you can delete.");
	}		
}

/*  This function allows players to create a profile.
	@param list - contains player information
	@return none
	Pre-condition: there must already be one existing profile saved into the game before creating another one 
					the name must not contain spaces, format specifiers or escape characters*/

void createProfile(struct PlayerList* list)
{
	string20 nameHolder;
	int n = list->numProfiles;
	
	int currentNum = 0;
		system("cls");
		printf(" \n");
		printDoubleHorizontalLine(40);
        centerAlign("You have selected to CREATE a new profile."); printf(" \n"); printf(" \n");
        centerAlign("Note that profile names must be:");printf(" \n");
        centerAlign(">> Unique                      "); printf(" \n");
        centerAlign(">> 3 to 20 characters in length"); printf(" \n");
        centerAlign(">> In uppercase letters        "); printf(" \n");
        printDoubleHorizontalLine(40);
        printf(" \n");
        
        if (n < MAX_PROFILES)
        {
            centerAlign("What's your name, player?");printf(" \n");
            printf("%47sEnter name: ", " ");
            scanf("%s", nameHolder);
            printf(" \n");
           	

            if (strlen(nameHolder) >= 3 && strlen(nameHolder) <= 20)
            {
                if (checkProfiles(list, nameHolder) == 1)
                {
                    printf("\n%47sWelcome, %s!\n", " ", nameHolder);
                    centerAlign("Your profile has been successfully created.");printf(" \n");
                    
                    currentNum = list->numProfiles;
                    strcpy(list->player[currentNum].name, nameHolder);//this takes the next available index
                    list->numProfiles++;//adds 1 to number of profiles
                   
                   
                    arrangeAlphabetically(list);
                    
                    list->chosenProfile = getSelectedProfileIndex(list, nameHolder);//set the chosen profile
                    
                    //initiates values needed
                    list->player[list->chosenProfile].won = 0;
                    list->player[list->chosenProfile].lost = 0;
                    
	                saveToFile(list);//save changes to the values
                    getch();                                       
                }
                else if (checkProfiles(list, nameHolder) == 0)//if name already taken
                {
                	system("cls");
                	printDoubleHorizontalLine(40);
                    printf("%44sProfile creation unsuccessful.\n%44sProfile name '%s' already exists.\n", " ", " ",nameHolder);
                    printDoubleHorizontalLine(40);
                    getch();
                }
                else if (checkProfiles(list, nameHolder) == -1)//if the name has a character that is not an uppercase letter
                {
                	system("cls");
                	printDoubleHorizontalLine(40);
                   	centerAlign("Profile creation unsuccessful"); printf(" \n");
                   	centerAlign("Profile name must be in all uppercase letters"); printf(" \n");
                    printDoubleHorizontalLine(40);
                    getch();
                }
            }
            else
            {
            		system("cls");
                	printDoubleHorizontalLine(40);
                   	centerAlign("Profile creation unsuccessful."); printf(" \n");
                   	centerAlign("Profile name must be between 3 and 20 characters."); printf(" \n");
                    printDoubleHorizontalLine(40);
                    getch();
            }
        }
        else
        {
        	system("cls");
            printDoubleHorizontalLine(40);
            centerAlign("Maximum number of profiles reached."); printf(" \n");
            centerAlign("Please delete one first."); printf(" \n");
            printDoubleHorizontalLine(40);
            getch();
        }
	
}

/*  This function displays the menu options for selecting a profile.
	@param list - contains player information
	@return none
	Pre-condition: there must be at least one currently existing profile */

void selectProfile(struct PlayerList* list)
{
	int selectedProfile = 1;
	int selectState = 1;
	
	if (list->numProfiles == 0)
        {
            system("cls");
            printDoubleHorizontalLine(40);
            centerAlign("There are no profiles to select"); printf(" \n");
            centerAlign("Please create one first."); printf(" \n");
            printDoubleHorizontalLine(40);
            getch();
        }
    else
        {
            arrangeAlphabetically(list);     	
		    
			do{
		    	system("cls");
		    
		        // Display the profile list with the current selected option represented with ->
		        displayProfileList(selectedProfile, list);
		        
		        // Check for key press
		            char key = _getch();
		
		            switch (key) 
					{
		                case 'w': case 'W':
		                    selectedProfile = (selectedProfile > 1) ? selectedProfile - 1 : list->numProfiles+1;                  
		                    break;
		                case 's': case 'S':
		                    selectedProfile = (selectedProfile < list->numProfiles+1) ? selectedProfile + 1 : 1;
		                    break;
		                case ' ':
		                	selectState = 0;
		                	break;
		                default:
		                    break;
		            }
		        
				}while(selectState);
				
			if(selectedProfile < list->numProfiles+1)
		    list->chosenProfile = selectedProfile - 1;//chosenProfile is index 0, selectedProfile is index 1
        
			saveToFile(list);//saves the new profile to bin file
		}
}

/*  This function displays the menu options for profile management.
	@param list - contains player information
	@return none
	Pre-condition: */

void profileMenu(struct PlayerList* list)
{
	int selectState = 1;

	int choiceProfileMenu = 1;  // Default selected option

		
    do{
    	system("cls");
    
        // Display the game menu with the current selected option represented with ->
        displayProfileMenu(choiceProfileMenu);
        
        // Check for key press
            char key = _getch();

            switch (key) //same logic as for the level creator but this one is limited to up and down
			{
                case 'w': case 'W':
                    choiceProfileMenu = (choiceProfileMenu > 1) ? choiceProfileMenu - 1 : 4;
                    break;
                case 's': case 'S':
                    choiceProfileMenu = (choiceProfileMenu < 4) ? choiceProfileMenu + 1 : 1;
                    break;
                case ' ':
                	switch(choiceProfileMenu)
                	{
                		case 1: 
                			createProfile(list);
                			break;
                		case 2:
                			selectProfile(list);
                			break;
                		case 3:
                			deleteProfile(list);
                			break;
                		case 4:
                			selectState = 0;
                			break;
					}
                	break;
                default:
                    break;
            }
        
		}while(selectState);
}

/*  This function prints the current profile's game statistics.
	@param list - contains the player's information
	@return none
	Pre-condition: the player's board data from recent games is accessible */

void viewStatistics(struct PlayerList* list)
{
	int selectState = 1;
	int choiceGame = 1;
	int n = list->chosenProfile;
	
	do{
		iHideCursor();
		system("cls");
		displayUsernameWithStats(list->player[n].name, list->player[n].won, list->player[n].lost);

		displayPastGames(choiceGame);
		char key = _getch();

            switch (key) //same logic as for the level creator but this one is limited to up and down
            
			{
                case 'w': case 'W'://up
                    choiceGame = (choiceGame > 1) ? choiceGame - 1 : 4;
                    break;
                case 's': case 'S'://down
                    choiceGame = (choiceGame < 4) ? choiceGame + 1 : 1;
                    break;
                case ' ':
                	switch(choiceGame)
                	{
                		case 1: //shows the most recent game
                			system("cls");
                			if(list->player[n].won + list->player[n].lost >= 1)
                			{
                				displayBoard(&list->player[n].recent1, list->player[n].recent1.rowSize, 
												list->player[n].recent1.colSize, list->player[n].recent1.selectedX,
												list->player[n].recent1.selectedY);
								printf("%48s Game Type: %s\n", " ", list->player[n].recent1.gameType);
								printf("%48s Game Result: %s ", " ",list->player[n].recent1.gameOutcome);
								getch();
							}
							else
							{
								printf(" \n");
								displayPrompt("No Recorded Game to Show");
							}
                			break;
                		case 2://shows the second most recent game
                			system("cls");
                			if(list->player[n].won + list->player[n].lost >= 2)
	                		{
                				displayBoard(&list->player[n].recent2, list->player[n].recent2.rowSize, 
												list->player[n].recent2.colSize, list->player[n].recent2.selectedX,
												list->player[n].recent2.selectedY);
								printf("%48s Game Type: %s\n", " ", list->player[n].recent2.gameType);
								printf("%48s Game Result: %s ", " ",list->player[n].recent2.gameOutcome);
								getch();
							}
							else
							{
								printf(" \n");
								displayPrompt("No Recorded Game to Show");	
							}
                			break;
                		case 3://shows the third most recent game
                			system("cls");
                			if(list->player[n].won + list->player[n].lost >= 3)//checks if there are atleast 3 games
                			{
                				displayBoard(&list->player[n].recent3, list->player[n].recent3.rowSize, 
												list->player[n].recent3.colSize, list->player[n].recent3.selectedX,
												list->player[n].recent3.selectedY);
								printf("%48s Game Type: %s\n", " ", list->player[n].recent3.gameType);
								printf("%48s Game Result: %s ", " ",list->player[n].recent3.gameOutcome);
								getch();
							}
							else
							{
								printf(" \n");
								displayPrompt("No Recorded Game to Show");	
							}
                			break;
                		case 4:
                			selectState = 0;
                			break;
                		default:
                			break;
					}
                	break;
                default:
                    break;
            }
	}while(selectState);
}

/*  Displays the actual player rankings on the leaderboard based on game difficulty.
    @param rankings - contains leaderboard data
    @return none
    Pre-condition: there must be at least one profile that has one recorded game */

void viewLeaderboards(struct Leaderboard* rankings)
{
	int choiceLeaderboard = 1;
	int gameState = 1;
	int selectState = 1;
	system("cls");
	
	sortLeaderboard(rankings);
	
	
	while(gameState)
	do{
    	system("cls");
    
        // Display the game menu with the current selected option represented with ->
        displayLeaderboardMenu(choiceLeaderboard);
	
        // Check for key press
            char key = _getch();//same logic as for the level creator but this one is limited to up and down

            switch (key) 
			{
                case 'w': case 'W':
                    choiceLeaderboard = (choiceLeaderboard > 1) ? choiceLeaderboard - 1 : 3;
                    break;
                case 's': case 'S':
                    choiceLeaderboard = (choiceLeaderboard < 3) ? choiceLeaderboard + 1 : 1;
                    break;
                case ' ':
                	selectState = 0;
                	system("cls");
                	switch(choiceLeaderboard)
                	{
                		case 1: 
                			printDoubleHorizontalLine(40);
							centerAlign("Easy Leaderboard"); printf(" \n");
							printDoubleHorizontalLine(40);
							printf(" \n");
            				if(rankings->totalGamesInEasyLeaderboard == 0)
            				{
            					displayPrompt("No recorded wins yet");
							}
							else
							{
								
								for(int i = 0; i<rankings->totalGamesInEasyLeaderboard; i++)
								{
									if(i==0)
										iSetColor(I_COLOR_YELLOW);
									else
										iSetColor(I_COLOR_WHITE);
										
									printf("%42s [%d] %s \n %45sTime: %d minutes %d seconds\n\n", " ", i+1, rankings->bestTimesEasy[i].owner, " ", rankings->bestTimesEasy[i].minutes, rankings->bestTimesEasy[i].seconds);
								}
								printf("\n\n");
								centerAlign("Press any key to go back");
								getch();
							}
                			break;
                		case 2:
            				printDoubleHorizontalLine(40);
							centerAlign("Hard Leaderboard"); printf(" \n");
							printDoubleHorizontalLine(40);
							printf(" \n");
                			if(rankings->totalGamesInHardLeaderboard == 0)
                			{
                					displayPrompt("No recorded wins yet");
							}
							else
							{
								for(int i = 0; i<rankings->totalGamesInHardLeaderboard; i++)
								{
									if(i==0)
										iSetColor(I_COLOR_YELLOW);
									else
										iSetColor(I_COLOR_WHITE);
									
									printf("%42s [%d] %s \n %45s %d minutes %d seconds\n\n", " ", i+1, rankings->bestTimesHard[i].owner, " ", rankings->bestTimesHard[i].minutes, rankings->bestTimesHard[i].seconds);
								}
								printf("\n\n");
								centerAlign("Press any key to go back");
								getch();
							}
                			break;
                		case 3:
                			quitPrompt(&gameState);
                			break;
					}
                	break;
                default:
                    break;
            }
	}while(selectState);
	
}

/*  This function prints the layout of the custom level to a .txt file.
	@param grid - represents the game board
	@param fileName - the file name of the level to be saved in
	@return nothing
	Pre-condition: the grid is properly initialized
                   the filename qualifies as valid */

void printToFile(struct Grid* grid, char* fileName)
{
	FILE *fp;
	
	fp = fopen(fileName, "w");
	
	fprintf(fp, "%d ", grid->rowSize);//prints rowSize
	fprintf(fp, "%d\n", grid->colSize);//prints colSize
	
	for(int i = 0; i<grid->rowSize; i++)
	{
		for(int j = 0; j<grid->colSize; j++)
		{
			if(grid->bombSquares[i][j] == 0)
				fprintf(fp, "%c", '.');// '.' for tiles with no bomb
			else if(grid->bombSquares[i][j])
				fprintf(fp, "%c", 'X');//'X' for tiles with bomb
		}
		fprintf(fp, "%c", '\n');//prints new line
	}
	
	fclose(fp);
	
}

/*  This function displays the player's editing space of a custom level.
	@param print - represents the row and column size of the board, and locations of the mines to be planted
	@param rowSize - number of rows in the board
	@param colSize - number of columns in the board
	@param selectedX - x-coordinate of the the player's desired mine location
	@param selectedY - y-coordinate of the the player's desired mine location
	@return nothing
	Pre-condition:  the board is properly initialized
                    'rowSize' and 'colSize' are positive integers that represent the dimensions of the board
                    'selectedX' and 'selectedY' are positive integers that represent valid coordinates on the board */

void displayLevelCreator(struct Grid* print, int rowSize, int colSize, int selectedX, int selectedY)
{
	int k = 4;

	printDoubleHorizontalLine(40);
	centerAlign("Place the mines"); printf(" \n");
	printDoubleHorizontalLine(40);

	for(int i = 0; i<rowSize; i++)
	{	
		iMoveCursor(60 - 3*colSize/2, k);
		for(int j = 0; j<colSize; j++)
		{
			if(print->bombSquares[i][j] == 1)
				printf("%s%s", "X", (selectedX == j && selectedY == i) ? "< " : "  ");	
			else if(print->bombSquares[i][j] == 0)
				printf("%s%s", ".", (selectedX == j && selectedY == i) ? "< " : "  ");
		}
		k+=2;
	}
	printf(" \n");
	printf(" \n");
	printf(" \n");
}

/*  This function allows the creation of a custom level.
	@param grid - represents the game board
    @param rowSize - number of rows in the board
    @param colSize - number of columns in the board
    @param createState - represents the state of level creation is active
	@return none
	Pre-condition: 'rowSize' and 'colSize' are positive integers that must represent valid dimensions for the game board */

void gridLevelCreator(struct Grid* grid, int rowSize, int colSize, int *createState)
{
	int levelState = 1;
	int inputState = 1;
	char choice;
	char key;
	int x = 0, y=0, i; //x=0 is the left most column, y=0 is the top most row
	

	for(i=0; i<colSize; i++)
	{
		for(int j=0; j<rowSize; j++)
		{
			grid->bombSquares[i][j] = 0;//initializes bombs to 0 to avoid garbage
		}		
	}
	
	do
	{
		inputState = 1;
		
		while(inputState)
		{
		system("cls");
		displayLevelCreator(grid, rowSize, colSize, x, y);
		displayCreatorControls();
    	// Retrieve user input
    	key = getch();  // Get the pressed key
        	switch (key) //for the up down left right user interface
			{	
            	case 'w': case 'W':
                	y = (y > 0) ? y - 1 : rowSize-1;//since w is up, it decrements y by 1, and if y = 0, it wraps around to the lowest tile
        	        break;
    	        case 's': case 'S':
        	        y = (y < rowSize-1) ? y + 1 : 0;//since s is down, it increments y by 1, and if y = rowSize-1 (index 0), it wraps around to the topmost tile
                	break;
	            case 'a': case 'A':
    	            x = (x > 0) ? x - 1 : colSize-1;//since a is left, it decrements x by 1 and if x = 0, it wraps around to the rightmost tile
            	    break;
	            case 'd': case 'D':
	                x = (x < colSize-1) ? x + 1 : 0;//since d is right, it increments x by 1 anf if x = colSize-1, it wraps around to the leftmost tile
	                break;
	            case 'p': case 'r': case 'P': case 'R':
	               	
	               	inputState = 0;//ends input loop
	               	break;
	            case 'f': case 'F'://initiates "finish" sequence
					centerAlign("Are you sure about this? [Y/N]:"); 
					
					scanf(" %c", &choice);//get confirmation
					if(choice == 'y' || choice == 'Y')//confirm sequence
					{
						if(checkValidityCreateLevel(grid, rowSize, colSize))
		            	{
		            		displayValidLevelPrompt();
		            		inputState = 0;//ends input loop
		            		levelState = 0;//ends the entire loop of level creation
		            		*createState = READY_TO_CREATE;//sets createState to proceed with file creation
						}
						else
						{
							system("cls");
							displayPrompt("Invalid Level.");
						}
					}
					else if(choice == 'n' || choice == 'N')
					{
						printf(" \n");
						displayPrompt("You selected No");
					}
					else if(!(choice == 'y' || choice == 'Y' || choice == 'n' || choice == 'N'))//handles user inputs other than y or n
					{
					 	printf(" \n");
						displayPrompt("Invalid Choice."); 
					}
	            	break;
	            case 'q': case 'Q'://quit key
	            	inputState = 0;
	            	levelState = 0;
	            	*createState = QUIT_CREATE;
	            	break;
	            default:
	            	break;
			}
		}
		switch(key)//after the user input, this checks for what the user wanted to do
		{
			case 'p': case 'P'://places bomb
				grid->bombSquares[y][x] = 1;
				break;
			case 'r': case 'R'://removes bomb
				grid->bombSquares[y][x] = 0;
				break;
			default:
				break;
		}
		
	}while(levelState);
}


/*  This function creates a custom Minesweeper level and saves it to a file.
	@return none
	Pre-condition: the player must input a valid filename, board size, and bomb placement during level creation
 		       the filename must not contain any spaces, and any forbidden file name reserved for OS
				(such as Windows Reserved File Names and Characters) */

void createNewLevel()
{
	struct Grid create;
	char fileName[65];
	int createState = 1;
	int runState = 1;
	
	
	system("cls");
	do{
		displayLevelCreatorBanner();
		
		inputFileName(fileName, &runState);//checks for valid filename and manipulates runState to either proceed with level creation or no
		
		if(runState)
		{
			inputRowCol(&create);//input rowsize and colsize
			
			//initiates the level creator, manipulates createState to either proceed with file creation or to terminate the function
			gridLevelCreator(&create, create.rowSize, create.colSize, &createState);
		}
		else
		{
			createState = QUIT_CREATE;
		}
			
		iHideCursor();
	}while(createState == 1);
	
	if(createState == READY_TO_CREATE)
		printToFile(&create, fileName);//creates the txt file
	
}

/*  This function displays the main menu interface and handles inputs from the user.
	@return none
	Pre-condition: */

void mainMenu()
{
	int menuStart = 1;
	int choiceMainMenu = 1;  // Default selected option
	struct PlayerList list;
	struct Leaderboard rankings;
	
	createFile(&list);
	createLeaderboardFile(&rankings);
	
	loadFromFile(&list);
	loadFromLeaderboardFile(&rankings);
	
	
    do{
    	iHideCursor();
    	system("cls");
    	printf(" \n");
    	printf(" \n");
    	displayGameName();
    	printf(" \n");
        // Display the main menu with the current selected option represented with ->
        displayMainMenu(choiceMainMenu);
        
        // Check for key press
            char key = _getch();

            switch (key) 
			{
                case 'w': case 'W'://up 
                    choiceMainMenu = (choiceMainMenu > 1) ? choiceMainMenu - 1 : 6;
                    break;
                case 's': case 'S'://down
                    choiceMainMenu = (choiceMainMenu < 6) ? choiceMainMenu + 1 : 1;
                    break;
                case ' ': //confirmation key
                	switch(choiceMainMenu)
                	{
                		case 1: 
                			startGame(&list, &rankings);
                			break;
                		case 2:
                			createNewLevel();
                			break;
                		case 3:
                			profileMenu(&list);
                			break;
                		case 4:
                			viewStatistics(&list);
                			break;
                		case 5:
                			viewLeaderboards(&rankings);
                			break;
                		case 6:
                			quitPrompt(&menuStart);
                			break;
					}
                	break;
                default:
                    break;
            }
        iHideCursor();
	}while(menuStart);
}
