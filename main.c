// Last Modified: 03/31/2024


#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <conio.h>
#include <time.h>
#include <stdlib.h>
#include "interface.c"	

#include "system.h"


int main()
{
	time_t t;
   	
   
   	
   	   	
   	/* Intializes random number generator */
  	srand((unsigned) time(&t));
   
	SetConsoleOutputCP(CP_UTF8);
	//displayLoseAnimation();
	mainMenu();
}