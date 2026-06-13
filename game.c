#include<stdio.h>
#include<string.h>
#include<time.h>
#include<conio.h>

#define MAXSIZE 15

struct Grid
{
	int bombSquares[MAXSIZE][MAXSIZE];
	int numberSquares[MAXSIZE][MAXSIZE];
	int coveredSquares[MAXSIZE][MAXSIZE];
	int revealedSquares[MAXSIZE][MAXSIZE];
};

void countVicintyBomb(int x, int y, struct Grid* grid, int rowSize, int colSize)
{
	if(y == 0 && x == 0)
		grid->numberSquares[y][x] = (grid->bombSquares[y+1][x] + grid->bombSquares[y][x+1] + grid->bombSquares[y+1][x+1]);// upper left corner or coordinate (0,0)
	else if(y == 0 && x == colSize - 1)
		grid->numberSquares[y][x] = (grid->bombSquares[y+1][x] + grid->bombSquares[y][x-1] + grid->bombSquares[y+1][x-1]);// upper right corner or coordinate (0, colSize)
	else if(y == rowSize - 1 && x == 0)
		grid->numberSquares[y][x] = (grid->bombSquares[y-1][x] + grid->bombSquares[y][x+1] + grid->bombSquares[y-1][x+1]);// lower left corner
	else if(y == rowSize - 1 && x == colSize - 1)
		grid->numberSquares[y][x] = (grid->bombSquares[y-1][x] + grid->bombSquares[y][x-1] + grid->bombSquares[y-1][x-1]);// lower right corner
	else if(y == 0 && x != 0)
		grid->numberSquares[y][x] = (grid->bombSquares[y+1][x] + grid->bombSquares[y][x+1] + grid->bombSquares[y+1][x+1] + grid->bombSquares[y][x-1] + grid->bombSquares[y+1][x-1]); //first row
	else if(y == rowSize - 1 && x != 0)
		grid->numberSquares[y][x] = (grid->bombSquares[y-1][x] + grid->bombSquares[y][x+1] + grid->bombSquares[y-1][x+1] + grid->bombSquares[y][x-1] + grid->bombSquares[y-1][x-1]);
	else if(y != 0 && x == 0)	
		grid->numberSquares[y][x] = (grid->bombSquares[y+1][x] + grid->bombSquares[y][x+1] + grid->bombSquares[y+1][x+1] + grid->bombSquares[y-1][x] + grid->bombSquares[y-1][x+1]); //second row first column
	else if(y != 0 && x == colSize - 1)
		grid->numberSquares[y][x] = (grid->bombSquares[y+1][x] + grid->bombSquares[y][x-1] + grid->bombSquares[y+1][x-1] + grid->bombSquares[y-1][x] + grid->bombSquares[y-1][x-1]); // second row last column
	else
		grid->numberSquares[y][x] = (grid->bombSquares[y+1][x+1] + grid->bombSquares[y-1][x-1] + grid->bombSquares[y+1][x-1] + grid->bombSquares[y-1][x+1] + grid->bombSquares[y-1][x] + grid->bombSquares[y][x-1] + grid->bombSquares[y+1][x] + grid->bombSquares[y][x+1]);	
}

int maxBomb(int rowSize, int colSize)
{
	if(rowSize * colSize > 150)
		return rowSize * colSize / 10;
	else if(rowSize * colSize > 100)
		return 13;
	else if(rowSize * colSize > 80)
		return 9;
	else if(rowSize * colSize > 60)
		return 7;
	else if(rowSize * colSize > 40)
		return 5;
	else if(rowSize * colSize > 20)
		return 3;
	else if(rowSize * colSize > 0)
		return 2;
}

void placeBomb(int rowSize, int colSize, int numBomb, struct Grid* grid)
{
	int i;

	for(i=0; i<colSize; i++)
	{
		for(int j=0; j<rowSize; j++)
		{
			grid->bombSquares[i][j] = 0;
		}		
	}
    i=0;
    
	while(i<numBomb+1)
	{
		int randCol = rand() % colSize;
		int randRow = rand() % rowSize;
		
		grid->bombSquares[randCol][randRow] = 1;
		i++;
	}
}

void hideAllSquares(int rowSize, int colSize, struct Grid* hide)
{
	int i;
	int j;
	
	for(i = 0; i<rowSize; i++)
	{
		for(j=0; j<colSize; j++)
		{
			hide->coveredSquares[i][j] = 1;
		}
	}
}

void showOneSquare(int x, int y, struct Grid* show)
{
	show->coveredSquares[y][x] = 0;
}

void showNeighborZeros(int x, int y, struct Grid* grid, int rowSize, int colSize)
{
	int runState = 1;
	while(runState)
	
	 // stop recursion conditions
    if (x < 0 || x >= colSize || y < 0 || y >= rowSize)
        runState = 0;
   
    if (grid->revealedSquares[y][x] || grid->bombSquares[y][x])
        runState = 0;

    
    grid->revealedSquares[y][x] = 1;

   
    if (grid->numberSquares[y][x] == 0) {
        // Check and reveal all eight neighbors
        for (int i = y - 1; i<=y + 1; ++i) 
		{
            for (int j = x - 1; j<=x + 1; ++j) 
			{
                showNeighborZeros(j, i, grid, rowSize, colSize);
            }
        }
    }
}

void displayBoard(struct Grid* print, int rowSize, int colSize, int selectedX, int selectedY)
{
	char filledSquare[10]= "\xe2\x96\x89";
	char leftTriangle[10] = "\xe2\x97\x84";
	
	for(int i = 0; i<rowSize; i++)
	{
		for(int j = 0; j<colSize; j++)
		{
			if(print->revealedSquares[j][i] == 0)
				printf("%c%c", filledSquare, (selectedX == j && selectedY == i) ? leftTriangle : " ");
			else if(print->revealedSquares[j][i])
				printf("%d%c", print->numberSquares[j][i], (selectedX == j && selectedY == i) ? leftTriangle : " ");
		}
	}
	
}

void gamePlay(struct Grid* grid, int rowSize, int colSize, int maxBombs)
{
	system("cls");
	int gameState = 1;
	int inputState = 1;
	char key;
	int x = 0, y=0;
	placeBomb(rowSize, colSize, 3, grid);
	hideAllSquares(rowSize, colSize, grid);
	

	do
	{
		while(inputState)
		{
		
    	// Retrieve user input
    	key = getch();  // Get the pressed key
        	switch (key) 
			{	
            	case 'w':
                	y = (y > 0) ? y - 1 : rowSize;
    	           
        	        break;
    	        case 's':
        	        y = (y < rowSize) ? y + 1 : 0;

    			
                	break;
	            case 'a':
    	            x = (x > 0) ? x - 1 : colSize;
    	            
    	            
            	    break;
	            case 'd':
	                x = (x < colSize) ? x + 1 : 0;
	                
	                
	                break;
	            case 'i':
	               	inputState = 0;
	               	break;
	            case 'f':
	            	inputState = 0;
	            	break;
	            case 'q':
	            	inputState=0;
	            	gameState = 0;
	            	break;
			}
		}
	}while(gameState);
	
}
