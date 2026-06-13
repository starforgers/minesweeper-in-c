#include <stdio.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

void
deleteMine(int *numRows, int *numCols, int *numMines, int mineLoc[][100])
{
    int rowDelete, colDelete; // row and column of mine to delete

    printf("\nYou have selected to DELETE a mine.\n");
    printf("Enter row: ");
    scanf("%d", &rowDelete);
    printf("Enter column: ");
    scanf("%d", &colDelete);

    if (rowDelete >= 1 && rowDelete <= *numRows && colDelete >= 1 && colDelete <= *numCols) {
        if (mineLoc[rowDelete - 1][colDelete - 1] == TRUE) {
            mineLoc[rowDelete - 1][colDelete - 1] = FALSE;
            printf("\nMine deletion successful.\n");
        } else {
            printf("\nNo mine detected at this location. Please try again.\n");
        }
    } else {
        printf("\nInvalid coordinates. Please enter values that are within range.\n");
    }

}

int
isValidLevel(int *numRows, int *numCols, int *numMines, int mineLoc[][100])
{
    /* 
        invalid levels:
            1. if all cells have mines
            2. if no cell contains a mine
    */

   int i, j;
   int count = 0;

   for (i = 0; i < *numRows; i++){
        for (j = 0; j < *numCols; j++){
            if (mineLoc[i][j] == TRUE){
                count++;
        }
    }
   }

   if (count == *numRows * *numCols || count == 0){ // check if all cells have mines or none at all
        return FALSE;
   }

   return TRUE;
}

void
printValidLevel(int *numRows, int *numCols, int *numMines, int mineLoc[][100])
{
    int mineFlag; // 1 - is a mine
                  // 0 - is not a mine
    int n1 = 1;
    int n2 = 1;

            for (int i = 0; i < *numRows + 1; i++){
                for (int j = 0; j < *numCols + 1; j++){
                    mineFlag = 0;
                    
                    if (i == 0 && j == 0){
                        printf("  ");
                    }
                    else if (i == 0){
                    printf("%d ", n1++); 
                    }
                    else if (j == 0){
                        printf("%d ", n2++);
                    }
                    
                    for (int k = 0; k < *numMines; k++){
                        if (mineLoc[i - 1][j - 1] == TRUE){
                            mineFlag = 1; // set a mine when input matches index
                        }
                    }

                    if (mineFlag && i != 0 && j != 0){
                        printf("X ");
                    }
                    else if (i != 0 && j != 0)
                        printf(". ");                    
                }
                printf("\n");
            }
}

void
printValidLevelToFILE(FILE *fp, int *numRows, int *numCols, int *numMines, int mineLoc[][100])
{
    int mineFlag; // 1 - is a mine
                  // 0 - is not a mine
    int n1 = 1;
    int n2 = 1;

    fprintf(fp, "%d %d\n\n", *numRows, *numCols);

            for (int i = 0; i < *numRows + 1; i++){
                for (int j = 0; j < *numCols + 1; j++){
                    mineFlag = 0;
                    
                    if (i == 0 && j == 0){
                        fprintf(fp, "  ");
                    }
                    else if (i == 0){
                        fprintf(fp, "%d ", n1++); 
                    }
                    else if (j == 0){
                        fprintf(fp, "%d ", n2++);
                    }
                    
                    for (int k = 0; k < *numMines; k++){
                        if (mineLoc[i - 1][j - 1] == TRUE){
                            mineFlag = 1; // set a mine when input matches index
                        }
                    }

                    if (mineFlag && i != 0 && j != 0){
                        fprintf(fp, "X ");
                    }
                    else if (i != 0 && j != 0)
                        fprintf(fp, ". ");                    
                }
                fprintf(fp, "\n");
            }
}

void
printGrid(int numRows, int numCols)
{
    int n1 = 1;
    int n2 = 1;
    if (numRows <= 10 && numRows >= 5 && numCols <= 15 && numCols >= 5){
        for (int i = 0; i < numRows + 1; i++){
            for (int j = 0; j < numCols + 1; j++){
                if (i == 0 && j == 0)
                    printf("  "); 
                else if (i == 0){
                    printf("%d ", n1++);
                }
                else if (j == 0) 
                    printf("%d ", n2++);
                else   
                    printf(". ");
            }
            printf("\n");
        }
    }
}

void
inputMine(int *numRows, int *numCols, int *numMines, int mineLoc[][100])
{
    int tempX;
    int tempY;

    printf("\nHow many mines do you want to place?\nAmount: ");
    scanf("%d", numMines);
    printf("\n");

    for (int i = 0; i < *numMines; i++){
        int validMineX = FALSE;
        int validMineY = FALSE;

        while (validMineX == FALSE){
            printf("Enter x-coordinate of Mine #%d: ", i + 1);
            scanf("%d", &tempX);

            if (tempX <= *numRows && tempX > 0){
                validMineX = TRUE;
            }
            else
                printf("\nInvalid coordinate. Try again.\n");
        }
        
        while (validMineY == FALSE){
            printf("Enter y-coordinate of Mine #%d: ", i + 1);
            scanf("%d", &tempY);

            if (tempY <= *numCols && tempY > 0){
                validMineY = TRUE;
            }
            else
                printf("\nInvalid coordinate. Try again.\n");
        }
       
        // check if there is already a mine at the entered location
        if (mineLoc[tempX - 1][tempY - 1] == TRUE)
        {
            printf("\nThere is already a mine at this location. Please try again.\n");
            i--; // decrement i to allow the user to input new mine location
            continue;
        }
        else
            mineLoc[tempX - 1][tempY - 1] = TRUE; // set mine to location if valid
        printf("\n");
    }
}

void
customGame(int *numRows, int *numCols, int *numMines, int mineLoc[][100])
{
    char file_name[21];
    char confirmLevel;

    int validAmountROW = FALSE; 
    int validAmountCOL = FALSE;

    printf("\nYou have selected to create a custom level!\n");

    while (validAmountROW == FALSE){
        printf("\nEnter number of ROWS: ");
        scanf("%d", numRows);
        if (*numRows < 5 || *numRows > 10){
            printf("You have entered an invalid amount.\n");
        }
        else
            validAmountROW = TRUE;
    }

    while (validAmountCOL == FALSE){
        printf("\nEnter number of COLUMNS: ");
        scanf("%d", numCols);
        if (*numCols < 5 || *numCols > 15){
            printf("You have entered an invalid amount.\n");
        }
        else
            validAmountCOL = TRUE;
    }

    printf("\n");
    printGrid(*numRows, *numCols);
    inputMine(numRows, numCols, numMines, mineLoc);

    // preview placed mines
    if (*numRows <= 10 && *numRows >= 5 && *numCols <= 15 && *numCols >= 5){
        if (isValidLevel(numRows, numCols, numMines, mineLoc) == FALSE){
            printf("\nYou have created an invalid level. Please try again.\n");
        }
        else{
            printf("\nLEVEL PREVIEW: \n\n");
            printValidLevel(numRows, numCols, numMines, mineLoc);

            printf("\nConfirm level creation? [Y/N]: ");
            scanf(" %c", &confirmLevel);
            if (confirmLevel == 'Y' || confirmLevel == 'y'){
                printf("Please enter a file name: ");
                scanf("%s", file_name);

                FILE *fp;
                fp = fopen(strcat(file_name, ".txt"), "w");
                if (fp == NULL)
                {
                    printf("Error reading file!\n");
                    return 0;
                }
                printValidLevelToFILE(fp, numRows, numCols, numMines, mineLoc);

                fclose(fp);
                printf("Level saved as %s.", file_name);
            }
            else if (confirmLevel == 'N' || confirmLevel == 'n'){
                deleteMine(numRows, numCols, numMines, mineLoc);
                printf("\n***Updated level:***\n\n");
                printValidLevel(numRows, numCols, numMines, mineLoc);
            }
        }
    }
}

int main ()
{
    int numRows = 0;
    int numCols = 0;
    int numMines = 0;
    int mineLoc[100][100]; // for custom game

    customGame(&numRows, &numCols, &numMines, mineLoc);
    return 0;
}
