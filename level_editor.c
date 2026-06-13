#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "interface.c"

#define TRUE 1

#define MINE 1

#define FULL 10
#define EMPTY -10

void displayGameName()
{
    printf("   __  ________  ___________      _____________  _______ "); printf("\n");
    printf("  /  |/  /  _/ |/ / __/ __/ | /| / / __/ __/ _ \\/ __/ _ \\"); printf("\n");
    printf(" / /|_/ // //    / _/_\\ \\ | |/ |/ / _// _// ___/ _//  _/"); printf("\n");
    printf("/_/  /_/___/_/|_/___/___/ |__/|__/___/___/_/  /___/_/|_| "); printf("\n");
    printf("\n");
}

int doesFileExist(char fileName[]) {
    
    char actualFile[55]; // + 5 for ".txt\0"
    if (strlen(fileName) > 55) {
        printf("Filename is too long.\n");
        return -1; // error
    }
    
    strcpy(actualFile, fileName);
    strcat(actualFile, ".txt");    
    
    FILE *fp = fopen(actualFile, "r");
    if (fp != NULL) {
        fclose(fp);
        return 1; // file exists
    } else {
        return 0; // file does not exist
    }
}

int saveFileName(char fileName[])
{
    printf("Please enter a file name: ");
    scanf("%50s", fileName);

    if (strlen(fileName) == 0) {
        printf("\nYou entered an empty file name. Please try again.\n");
        return FALSE; // unsuccessful
    }

    if (doesFileExist(fileName) == TRUE) {
        printf("\nThis file name already exists. Please choose a different one.\n");
        return FALSE; // unsuccessful
    }

    printf("\nFile name successfully saved!\n");

    return TRUE; // successful save
}

void printBombGrid(int *numRows, int *numCols, int *numMines, int mine_loc[][15]) {
    int n2 = 1;

    printf("       ");
    for (int i = 0; i < *numCols; i++) {
        iSetColor(I_COLOR_CYAN);
        printf("%3d   ", i + 1);
        iSetColor(I_COLOR_WHITE);
    }
    printf("\n");
    printf("      ");
    for (int k = 0; k < *numCols; k++) {
        printf("------");
    }
    printf("-");
    printf("\n");
    for (int i = 0; i < *numRows; i++) {
        for (int j = 0; j < *numCols + 1; j++) {
            if (j == 0 && i != 9) {
                iSetColor(I_COLOR_CYAN);
                printf("%d   ", n2++);
                iSetColor(I_COLOR_WHITE);
                printf("  |");
            }
            else if (j == 0 && i == 9) {
                iSetColor(I_COLOR_CYAN);
                printf("%d", n2++);
                iSetColor(I_COLOR_WHITE);
            }
            else if (i == 9) {
                printf("    | ");
            }
            else if (i == *numRows) {
                printf("    |");
            }
            else if (i == 9 && j == *numCols) {
            printf("|");
        }
            else if (mine_loc[i][j - 1] == MINE) {
                iSetColor(I_COLOR_RED);
                printf("  X");
                iSetColor(I_COLOR_WHITE);
                printf("  |");
            }
            else {
                printf("     |");
            }
        }
        printf("\n");
    }
    printf("      ");
    for (int l = 0; l < *numCols; l++) {
        printf("------");
    }
    printf("-");
}

void reset(int *numRows, int *numCols, int *numMines, int mine_loc[][15])
{
    system("cls");
    displayGameName();
    printBombGrid(numRows, numCols, numMines, mine_loc);
}

void inputMine(int *numRows, int *numCols, int *numMines, int mine_loc[][15])
{
    int isValidMine = FALSE; 

    int mineRow;
    int mineCol;

    int minesToAdd;

    do {
        printf("\nHow many mines would you like to plant?\nEnter amount: ");
        scanf("%d", &minesToAdd);

        reset(numRows, numCols, numMines, mine_loc);

        if (minesToAdd <= 0) {
            printf("\nNo mines planted.\n");
            return;
        }

        else if (minesToAdd > (*numRows) * (*numCols) || minesToAdd > *numRows * *numCols - *numMines) {
            printf("\nYou have exceeded the maximum number of vacant cells for mine planting.\nPlease choose a smaller number.\n");
        }

        else {
            isValidMine = TRUE;
        }
    } while (isValidMine == FALSE);
    
    // plant mines
    for (int i = 0; i < minesToAdd; i++) {
        isValidMine = FALSE;

        while (isValidMine == FALSE) {            
            printf("\nEnter row number: ");
            scanf("%d", &mineRow);
            printf("Enter column number: ");
            scanf("%d", &mineCol);

            // when the row and column number of the mine to be placed is within the range of the board measurements provided by the user
            if (mineRow >= 1 && mineRow <= *numRows && mineCol >= 1 && mineCol <= *numCols) {
                // check if there is already a mine at the given location
                if (mine_loc[mineRow - 1][mineCol - 1] == MINE) {
                    reset(numRows, numCols, numMines, mine_loc);
                    printf("\nThere is already a mine at this location. Please try again.\n");
                }
                else {
                    mine_loc[mineRow - 1][mineCol - 1] = MINE; // plant mine at valid location
                    isValidMine = TRUE;
                    reset(numRows, numCols, numMines, mine_loc);
                    printf("\nMine successfully placed at (%d, %d)!\n", mineRow, mineCol);
                    //printBombGrid(numRows, numCols, numMines, mine_loc);
                }
            }
            // when desired row and column number of the mine are not within range
            else {
                reset(numRows, numCols, numMines, mine_loc);
                printf("\nThis location is out of the board's range. Please try again.\n");
            }
        }
    }
    *numMines += minesToAdd;
}

void deleteMine(int *numRows, int *numCols, int *numMines, int mine_loc[][15])
{
    int deleteRow;
    int deleteCol;
    int mine_del;
    
    int validMine = FALSE;
    int zeroMines = FALSE;

    while (zeroMines == FALSE) {
        if (*numMines == 0) {
            reset(numRows, numCols, numMines, mine_loc);
            printf("\nThere are no mines to delete.\n");
            zeroMines = TRUE;
            return;
        }
        
        else {
            printf("\nYou have selected to delete existing mines.\n");
            printf("How many mines would you like to delete?\n\nEnter amount: ");
            scanf("%d", &mine_del);

            if (mine_del > *numMines) {
                reset(numRows, numCols, numMines, mine_loc);
                printf("\nOnly %d mine(s) currently exist(s). Please enter a smaller number.\n", *numMines);
            }
            else if (mine_del == 0) {
                reset(numRows, numCols, numMines, mine_loc);
                printf("\nNo mines removed.\n");
            }
            else {
                for (int i = 0; i < mine_del; i++) {
                    do {
                    
                        printf("\nEnter the row and column number of the mine(s) you wish to delete.\n");
                        printf("Row #: ");
                        scanf("%d", &deleteRow);
                        printf("Column #: ");
                        scanf("%d", &deleteCol);

                        if (deleteRow < 1 || deleteRow > *numRows || deleteCol < 1 || deleteCol > *numCols) {
                            reset(numRows, numCols, numMines, mine_loc);
                            printf("\nYou have entered an invalid location. Please try again.\n");
                            //printBombGrid(numRows, numCols, numMines, mine_loc);
                        }
                        else {
                            if (mine_loc[deleteRow][deleteCol] != MINE) {
                                reset(numRows, numCols, numMines, mine_loc);
                                printf("\nNo mine detected at this location. Please try again.\n");
                                //printBombGrid(numRows, numCols, numMines, mine_loc);
                            }
                            else {
                                mine_loc[deleteRow][deleteCol] = 0;
                                reset(numRows, numCols, numMines, mine_loc);
                                printf("\nMine successfully removed!\n");
                                //printBombGrid(numRows, numCols, numMines, mine_loc);
                                (*numMines)--;
                                validMine = TRUE;
                                zeroMines = TRUE;
                            }
                        }
                    } while (validMine == FALSE);
                }
            }
        }
    }
}

void confirmLevelCreation(int *numRows, int *numCols, int *numMines, int mine_loc[][15], char confirmLvl)
{
    char editMine; // stores user's decision to either add mines or delete mines to edit the level

    do {
        reset(numRows, numCols, numMines, mine_loc);
        printf("\nAre you satisfied with this custom level?\n");
        printf("\n[Y]es! Save my level.\n");
        printf("[N]o. Go back.\n");
        printf("\nEnter option: ");
        scanf(" %c", &confirmLvl);

        if (confirmLvl == 'Y' || confirmLvl == 'y') {
            return;
        }
        else if (confirmLvl == 'N' || confirmLvl == 'n') {
            reset(numRows, numCols, numMines, mine_loc);
            printf("\nWhat would you like to do?\n");
            printf("\n[A]dd mines\n");
            printf("[D]elete mines\n");
            printf("\nEnter option: ");
            scanf(" %c", &editMine);

            if (editMine == 'A' || editMine == 'a') {
                reset(numRows, numCols, numMines, mine_loc);
                //printBombGrid(numRows, numCols, numMines, mine_loc);
                inputMine(numRows, numCols, numMines, mine_loc);
            }
            else if (editMine == 'D' || editMine == 'd') {
                reset(numRows, numCols, numMines, mine_loc);
                //printBombGrid(numRows, numCols, numMines, mine_loc);
                deleteMine(numRows, numCols, numMines, mine_loc);
            }
            else {
                printf("\nInvalid choice. Try again.\n");
            }
         }
        else {
            printf("\nInvalid choice. Try again.\n");
        }
    } while(1);
}

int printToFile(int *numRows, int *numCols, int *numMines, int mine_loc[][15], char fileName[])
{

    strcat(fileName, ".txt");
   
    FILE *fp;
    fp = fopen(fileName, "w");
    if (fp == NULL) {
        printf("\nError reading file.\n");
        return FALSE;
    }

    fprintf(fp, "%d %d\n", *numRows, *numCols);
    for (int i = 0; i < *numRows - 1; i++) {
        for (int j = 0; j < *numCols - 1; j++) {
            if (mine_loc[i][j] == MINE) {
                fprintf(fp, "X ");
            }
            else {
                fprintf(fp, ". ");
            }
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
    printf("\nSuccessfully created file %s!", fileName);
    return 1;
}

int isValidLevel(int *numRows, int *numCols, int *numMines, int mine_loc[][15])
{
    int mine_ctr = 0;

    // check if there are mines in every cell
    for (int i = 0; i < *numRows; i++) {
        for (int j = 0; j < *numCols; j++) {
            if (mine_loc[i][j] == MINE)
                mine_ctr++;
        }
    }

    if (mine_ctr == (*numRows - 1) * (*numCols - 1)) {
        return FULL; // invalid: a mine present in all cells
    }

    else if (mine_ctr == 0) {
        return EMPTY; // invalid: no mines in any cell
    }

    else {
        return TRUE; // valid level!
    }
}

void editLevelDeleteMine(int *numRows, int *numCols, int *numMines, int mine_loc[][15])
{
    int deleteRow;
    int deleteCol;
    int isValidDelete = FALSE;
    int mine_del;
    int max_tiles = (*numRows) * (*numCols);

    do {
        printf("\nHow many mines would you like to delete?\nEnter amount: ");
        scanf("%d", &mine_del);

        if (mine_del == 0) {
            printf("\nNo mines removed.\n");
            return;
        }
        else if (mine_del > max_tiles || mine_del < 0 || mine_del > *numMines) {
            printf("\nYou have entered an invalid amount. Please choose a smaller number.\n");
            return;
        }
        else if (mine_del <= *numMines) {
            for (int i = 0; i < mine_del; i++) {
                printf("\nEnter row number: ");
                scanf("%d", &deleteRow);
                printf("Enter column number: ");
                scanf("%d", &deleteCol);

                if (deleteRow < 1 || deleteRow > *numRows || deleteCol < 1 || deleteCol > *numCols) {
                    printf("\nYou have entered an invalid location. Please try again.\n");
                }
                else if (mine_loc[deleteRow][deleteCol] != MINE) {
                    printf("\nNo mine detected at this location. Please try again.\n");
                }
                else if (mine_loc[deleteRow][deleteCol] == MINE){
                    mine_loc[deleteRow][deleteCol] = 0;
                    printf("\nMine successfully removed!\n");
                    printBombGrid(numRows, numCols, numMines, mine_loc);
                    (*numMines)--;
                    isValidDelete = TRUE;
                }
            }
        }
    } while (isValidDelete == FALSE);
}
void editLevelAddMine(int *numRows, int *numCols, int *numMines, int mine_loc[][15])
{
    int addRow;
    int addCol;
    int isValidMineAmt = FALSE;
    int mine_add;
    int max_mines = (*numRows) * (*numCols) - (*numMines);

    do {
        printf("\nHow many mines would you like to add?\nEnter amount: ");
        scanf("%d", &mine_add);

        if (mine_add == 0) {
        printf("\nNo mines added.\n");
        return;
        }
        else if (mine_add > max_mines) {
                printf("\nYou have exceeded the number of maximum cells for mine planting. Please enter a smaller number.\n");
        }
        else if (mine_add < 0) {
            printf("\nInvalid input. Please enter a positive integer.\n");
        }
        else if (mine_add <= max_mines) {
            for (int i = 0; i < mine_add; i++) {
                printf("\nEnter row number: ");
                scanf("%d", &addRow);
                printf("Enter column number: ");
                scanf("%d", &addCol);
                
                if (addRow < 1 || addRow > *numRows || addCol < 1 || addCol > *numCols) {
                    printf("\nYou have entered an invalid location. Please try again.\n");
                }
                else if (mine_loc[addRow][addCol] == MINE) {
                    printf("\nThere is already a mine at this location. Please try again.\n");
                }
                else if (mine_loc[addRow][addCol] != MINE) {
                    mine_loc[addRow][addCol] = MINE; // set mine to location
                    printf("\nMine successfully placed at (%d, %d)!\n", addRow, addCol);
                    printBombGrid(numRows, numCols, numMines, mine_loc);
                }
            } 
            isValidMineAmt = TRUE;
            *numMines += mine_add;
        } 
    } while (isValidMineAmt == FALSE);
}

void createCustomLevel(int *numRows, int *numCols, int *numMines, int mine_loc[][15], char fileName[])
{
    int isValidX = FALSE;
    int isValidY = FALSE;

    int finalLvl = FALSE;
    
    char confirmLvl = '0';

    // initialize grid while the user has not planted any mines
        if (*numMines == 0) {
            for (int i = 0; i < *numRows; i++) {
                for (int j = 0; j < *numCols; j++) {
                    mine_loc[i][j] = 0;
                }
            }
        }

    // check first if number of rows is valid
    while (isValidX == FALSE){
        printf("\nEnter number of rows (max. 10): ");
        scanf("%d", numRows);

        if (*numRows < 5 || *numRows > 10) {
            printf("\nYou have chosen an invalid x-coordinate. Please select another one.\n");
        }
        else
            isValidX = TRUE; // exit this loop and proceed to y-coordinate input
    }

     while (isValidY == FALSE){
        printf("Enter number of columns (max. 15): ");
        scanf("%d", numCols);

        if (*numCols < 5 || *numCols > 15) {
            printf("\nYou have chosen an invalid y-coordinate. Please select another one.\n");
        }
        else
            isValidY = TRUE; // exit loop if valid column number
    }

    printf("\n");
    system("cls");
    displayGameName();
    printf("\n");

    //preview of grid with the user's choice of row and column numbers
    printBombGrid(numRows, numCols, numMines, mine_loc);

    // let user choose mine location(s)
    inputMine(numRows, numCols, numMines, mine_loc);

    // check if the level if it is valid before saving it to a .txt file
    do {
        confirmLevelCreation(numRows, numCols, numMines, mine_loc, confirmLvl);
        if (confirmLvl == 'Y' || 'y') {
            // if the level is valid
            isValidLevel(numRows, numCols, numMines, mine_loc);
            if (isValidLevel(numRows, numCols, numMines, mine_loc) == TRUE) {
                printToFile(numRows, numCols, numMines, mine_loc, fileName);
                finalLvl = TRUE;
            }
            else {
                // if the level contains a mine across all cells
                if (isValidLevel(numRows, numCols, numMines, mine_loc) == FULL) {
                    printf("\nYou have entered an invalid level. Unable to save file.\n");
                    printf("Please edit your level by deleting mines.\n");
                    editLevelDeleteMine(numRows, numCols, numMines, mine_loc);
                }

                // if the level has no mines at all
                else if (isValidLevel(numRows, numCols, numMines, mine_loc) == EMPTY) {
                    printf("\nYou have entered an invalid level. Unable to save file.\n");
                    printf("Please edit your level by adding mines.\n");
                    editLevelAddMine(numRows, numCols, numMines, mine_loc);
                }
            }
        } 
        else if (confirmLvl == 'N' || confirmLvl == 'n') {
            printBombGrid(numRows, numCols, numMines, mine_loc);
        }
        else {
            printf("\nInvalid input. Please try again.\n");
        }

    } while (finalLvl == FALSE);
}

// testing
int main()
{
    char fileName[51];

    int game = TRUE;

    int numRows = 0;
    int numCols = 0;
    int numMines = 0;
    int mine_loc[10][15]; // 10 rows and 15 columns max
    int successfulFile = FALSE;

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 15; j++) {
            mine_loc[i][j] = 0;
        }
    }
    
    while (game == TRUE && successfulFile == FALSE) {
        if (saveFileName(fileName) == TRUE) {
            createCustomLevel(&numRows, &numCols, &numMines, mine_loc, fileName);
            successfulFile = TRUE;
        }
    }
    return 0;
}
