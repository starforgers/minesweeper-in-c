
/*  This function triggers the exit from a certain part of the game and clears the console.
	@param start - determines the activity of a state of selection and is adjusted according to the player's input
	@return none
	Pre -condition: the integer variable pointed to by 'start' must be initialized to a positive integer value before calling this function */
void quitPrompt(int *start)
{
	system("cls");
	*start = 0;
}

/*  This function simulates a time delay
	@param miliseconds - time in miliseconds to delay
	@return none
	Pre -condition: miliseconds must be an integer */
void delayMS(int miliseconds)
{
	clock_t timeStart;
	
	clock_t timeEnd;
	
	timeStart = clock();
	
	timeEnd = timeStart + miliseconds; //CLOCKS_PER_SECOND is defined in time.h as 1000 so 1ms = 1 clock
	
	//since time.h states that there are 1 clock per ms we will run the while loop until time1 reaches time2*miliseconds
	while(clock() < timeEnd)
	{
		//forces process to have a delay since the loop goes on and does nothing until clock() returns a value not less than timeEnd
	}
}

/*  This function prints a double horizontal line to organize and enhance the game's overall appearance.
	@param length - the length of the double horizontal line to be printed
	@return none
	Pre-condition: - 'length' must be a positive integer that represents the desired length of the horizontal line */
void printDoubleHorizontalLine(int length) {
    // UTF-8 encoded horizontal line
    char DoubleHorizontalLine[7] = "\xe2\x95\x90\xe2\x95\x90";
    int i;
    
	for (i = 0; i < (60 - (length)); i++) 
	{
        printf(" ");
    }
    
    // Print UTF-8 double horizontal line
    for (i = 0; i < length; i++) 
	{
        printf("%s", DoubleHorizontalLine);
    }
    printf(" \n");
}

/*  This function aligns text to the center of the terminal.
	@param text - the text to be aligned
	@return none
	Pre-condition: - 'text' cannot contain escape characters or format specifiers */
void centerAlign(char* text)
{
	for(int i=0; i< 60 - strlen(text)/2 - 1  ;i++)
	{
		printf(" ");
	}
	printf(text);
}

/*  This function displays the name "Minesweeper" using ASCII art.
	@return none
	Pre-condition: - the terminal should be wide enough to not distort the formatting of the text */
void displayGameName()
{
    centerAlign("   __  ________  ___________      _____________  _______   "); printf("\n");
    centerAlign("  /  |/  /  _/ |/ / __/ __/ | /| / / __/ __/ _ \\/ __/ _ \\  "); printf("\n");
    centerAlign(" / /|_/ // //    / _/_\\ \\ | |/ |/ / _// _// ___/ _//   /   "); printf("\n");
    centerAlign("/_/  /_/___/_/|_/___/___/ |__/|__/___/___/_/  /___/_/|_|   "); printf("\n");
    printf("\n");
}

/*  This function displays the main menu options.
	@param selectedOption - the menu option the player wants to execute
	@return none
	Pre-condition: - none */
void displayMainMenu(int selectedOption) 
{
	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	iSetColor(I_COLOR_RED);
	printf(" ");	
    centerAlign("Main Menu:"); 
	printf(" \n");

	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	printf(" \n");
    printf("%53s Start Game\n", (selectedOption == 1) ? "->" : "  ");
    printf("%53s Create Level\n", (selectedOption == 2) ? "->" : "  ");
    printf("%53s Change Profile \n", (selectedOption == 3) ? "->" : "  ");
    printf("%53s View Statistics \n", (selectedOption == 4) ? "->" : "  ");
    printf("%53s View Leaderboards \n", (selectedOption == 5) ? "->" : "  ");
    printf("%53s Quit \n", (selectedOption == 6) ? "->" : "  ");
    printf(" \n");
	printf(" \n");
	printDoubleHorizontalLine(40);
    centerAlign("Select an option using [W] and [S] keys and press [space] to select");
    printf(" \n");
    printDoubleHorizontalLine(40);
}

/*  This function displays the profile menu options.
	@param selectedOption - the profile menu option the player wants to execute
	@return none
	Pre-condition: - none */
void displayProfileMenu(int selectedOption) 
{
	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	iSetColor(I_COLOR_RED);
	printf(" ");	
    centerAlign("Profile Menu"); 
	printf(" \n");

	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	printf(" \n");
    printf("%53s Create a Profile\n", (selectedOption == 1) ? "->" : "  ");
    printf("%53s Select Existing Profile\n", (selectedOption == 2) ? "->" : "  ");
    printf("%53s Delete Profile \n", (selectedOption == 3) ? "->" : "  ");
    printf("%53s Quit \n", (selectedOption == 4) ? "->" : "  ");
    printf(" \n");
	printf(" \n");
	printDoubleHorizontalLine(40);
    centerAlign("Select an option using [W] and [S] keys and press [space] to select");
    printf(" \n");
    printDoubleHorizontalLine(40);
}

/*  This function displays the leaderboard menu options.
	@param selectedOption - the exit option or the level of difficulty a player wants to check the leaderboard stats of
	@return none
	Pre-condition: - none */
void displayLeaderboardMenu(int selectedOption) 
{
	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	iSetColor(I_COLOR_RED);
	printf(" ");	
    centerAlign("Leaderboard"); 
	printf(" \n");

	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	printf(" \n");
    printf("%53s Easy\n", (selectedOption == 1) ? "->" : "  ");
    printf("%53s Hard\n", (selectedOption == 2) ? "->" : "  ");
    printf("%53s Quit \n", (selectedOption == 3) ? "->" : "  ");
    printf(" \n");
	printf(" \n");
	printDoubleHorizontalLine(40);
    centerAlign("Select an option using [W] and [S] keys and press [space] to select");
    printf(" \n");
    printDoubleHorizontalLine(40);
}

/*  This function displays the available options for game modes of a classic game.
	@param selectedOption - the desired game mode or exit option
	@return none
	Pre-condition: - none */
void displayGameChoices(int selectedOption) 
{
	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	iSetColor(I_COLOR_RED);
	printf(" ");	
    centerAlign("Choose Game Type:"); 
	printf(" \n");

	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	printf(" \n");
    printf("%53s Classic Game\n", (selectedOption == 1) ? "->" : "  ");
    printf("%53s Custom Game\n", (selectedOption == 2) ? "->" : "  ");
    printf("%53s Quit \n", (selectedOption == 3) ? "->" : "  ");
    printf(" \n");
	printf(" \n");
	printDoubleHorizontalLine(40);
    centerAlign("Select an option using [W] and [S] keys and press [space] to select");
    printf(" \n");
    printDoubleHorizontalLine(40);
}

/*  This function displays the difficulty levels of a classic game.
	@param selectedOption - the desired level of difficulty or exit option
	@return none
	Pre-condition: - none */
void displayDifficulty(int selectedOption) 
{
	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	iSetColor(I_COLOR_RED);
	printf(" ");	
    centerAlign("Choose Mode:"); 
	printf(" \n");

	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	printf(" \n");
    printf("%53s Easy\n", (selectedOption == 1) ? "->" : "  ");
    printf("%53s Difficult\n", (selectedOption == 2) ? "->" : "  ");
    printf("%53s Quit \n", (selectedOption == 3) ? "->" : "  ");
    printf(" \n");
	printf(" \n");
	printDoubleHorizontalLine(40);
    centerAlign("Select an option using [W] and [S] keys and press [space] to select");
    printf(" \n");
    printDoubleHorizontalLine(40);
}

/*  This function displays the player's most recently completed games.
	@param selectedOption - a snapshot of the final state of the board after the game was completed
	@return none
	Pre-condition: - a 'game.bin' file must exist to store the game data */
void displayPastGames(int selectedOption) 
{
	iSetColor(I_COLOR_WHITE);
	printDoubleHorizontalLine(10);
	printf(" ");	
    centerAlign("Choose Recent Game:"); 
	printf(" \n");
	printDoubleHorizontalLine(10);
	printf(" \n");
    printf("%55s  Recent[1]\n", (selectedOption == 1) ? "->" : "  ");
    printf("%55s  Recent[2]\n", (selectedOption == 2) ? "->" : "  ");
    printf("%55s  Recent[3]\n", (selectedOption == 3) ? "->" : "  ");
    printf("%55s  Quit\n", (selectedOption == 4) ? "->" : "  ");
    printf(" \n");
	printf(" \n");
	printDoubleHorizontalLine(40);
    centerAlign("Select an option using [W] and [S] keys and press [space] to select");
    printf(" \n");
    printDoubleHorizontalLine(40);
}

/*  This function displays the different controls used throughout the game.
	@return none
	Pre-condition: - none */
void displayControls()
{
	printDoubleHorizontalLine(40);
	centerAlign("CONTROLS");printf(" \n");
	centerAlign("[wasd] - navigation  [f] - flag"); printf(" \n");
	centerAlign("[i] - inspect        [q] - quit"); printf(" \n");
	printDoubleHorizontalLine(40);
}

/*  This function displays the different controls used throughout custom level creation.
	@return none
	Pre-condition: - none */
void displayCreatorControls()
{
	printDoubleHorizontalLine(40);
	centerAlign("CONTROLS");printf(" \n");
	centerAlign("[wasd] - navigation  [f] - finish editing"); printf(" \n");
	centerAlign("[p] - place mine     [q] - quit          "); printf(" \n");
	centerAlign("[r] - remove mine                        "); printf(" \n");
	printDoubleHorizontalLine(40);
}

/*  This function displays a message when a player steps on a mine and loses the game.
	@return none
	Pre-condition: - none */
void displayLosePrompt()
{
	printDoubleHorizontalLine(40);
	centerAlign("You Stepped on a Mine, You Lose!");printf(" \n");
	printDoubleHorizontalLine(40);
}

/*  This function displays ASCII art of a mine when a player loses a game.
	@return none
	Pre-condition: - none */
void displayDaBomb()
{	
centerAlign("                          ##                           "); printf(" \n");
centerAlign("                         ####                          "); printf(" \n");
centerAlign("                        #######                        "); printf(" \n");
centerAlign("    #             ######## ##########            #     "); printf(" \n");
centerAlign("    ##         ##########   ### ########        ##     "); printf(" \n");
centerAlign("    ####### ######    ###    ###     ###### ######     "); printf(" \n");
centerAlign("      ###  #####        ######        #####  ###       "); printf(" \n");
centerAlign("       ###    #####       ##       #####    ###        "); printf(" \n");
centerAlign("      ### #######         ##          ####### ###      "); printf(" \n");
centerAlign("     ###               #######                 ###     "); printf(" \n");
centerAlign(" #######              ###   ###                ####### "); printf(" \n");
centerAlign("########################     ##########################"); printf(" \n");
centerAlign(" ######               ###   ###               ######## "); printf(" \n");
centerAlign("    ####               #######                 ####    "); printf(" \n");
centerAlign("     #### #######         ##          ####### ####     "); printf(" \n");
centerAlign("      ######  #####       ##        ####  #######      "); printf(" \n");
centerAlign("      ####   ####       #####        ####   ####       "); printf(" \n");
centerAlign("    ############      ###   ####       ###########     "); printf(" \n");
centerAlign("    ##       #######   ##   ###     ######      ##     "); printf(" \n");
centerAlign("                ########## ############                "); printf(" \n");
centerAlign("                    ###### ########                    "); printf(" \n");
centerAlign("                        #####                          "); printf(" \n");
centerAlign("                         ###                           "); printf(" \n");
}

/*  This function displays ASCII art of an explosion when a player loses a game.
	@return none
	Pre-condition: - none */
void displayExplosion()
{
	                                                     
	centerAlign("                            -##                      "); printf(" \n");
	centerAlign("        .                    ###                     "); printf(" \n"); 
	centerAlign("      #                 ##  # ##           #         "); printf(" \n");
	centerAlign("                        ##### .#                     "); printf(" \n");
	centerAlign("          .            ## ##   ##               .    "); printf(" \n");
	centerAlign("                    ##.#       ##    ##              "); printf(" \n");
	centerAlign("         .     .#    ###   ##   #  ###     #      ## "); printf(" \n");
	centerAlign("  #             #### #   # ###  ###  # ############  "); printf(" \n");
	centerAlign("                 #  ### .### #      ###        ##    "); printf(" \n");
	centerAlign("                  #    ##    ####      ##    ##      "); printf(" \n");
	centerAlign("         ##########  ####    ###########   .######.  "); printf(" \n");
	centerAlign("           ##    ######             ###       ##     "); printf(" \n");
	centerAlign("             ##   ##                ##      ##       "); printf(" \n");
	centerAlign("      ######   #####              ##      ##         "); printf(" \n");
	centerAlign("    ######        ###               ##    -##        "); printf(" \n");
	centerAlign("          ###### .#.##-           ## #      ####.    "); printf(" \n");
	centerAlign("             #      ##          #####        #       "); printf(" \n");
	centerAlign("  #       +####### .# +  ######  #       ########    "); printf(" \n");
	centerAlign("                ## ######- ##- ####       #.         "); printf(" \n");
	centerAlign("                #  # ##-         ###  #######        "); printf(" \n");
	centerAlign("        #      ##                     ##   .#.       "); printf(" \n");
	centerAlign("               #         ###   ###     #             "); printf(" \n");
	centerAlign("              ##  ##   +## +#### ###   ##            "); printf(" \n");
	centerAlign("              # ###.  ##    ####   ##.  #       .    "); printf(" \n");
	centerAlign("        .    ###  # ##               ## ##           "); printf(" \n");
	centerAlign("             #   ###-                  ###   #       "); printf(" \n");
	centerAlign("                 +                       #           "); printf(" \n");
	
}

/*  This function prints and animates an "explosion" of a mine.
	@return none
	Pre-condition: - none */
void displayLoseAnimation()
{
	int i = 0;
	system("cls");
	int miliseconds = 900;
	char message[30];
	
	strcpy(message, "The Mine Exploded!!");
	
	while(i<7)                                             
    {
		iSetColor(I_COLOR_RED);
		displayDaBomb();	
		delayMS(miliseconds);	
		system("cls");
		iSetColor(I_COLOR_WHITE);
		
		if(i<4)
		miliseconds-=120;	
			                             
    	displayDaBomb();
		iHideCursor();	
    	delayMS(miliseconds);
    	system("cls");
    	i++;
    	
    	if(i<5)
    	miliseconds-=100;
	}
	iSetColor(I_COLOR_YELLOW);
	displayExplosion();
	
	iSetColor(I_COLOR_WHITE);
	printf("%50s", " ");
	for(i=0; i<strlen(message); i++)
	{
		printf("%c", message[i]);
		delayMS(100);
	}
	printf(" \n\n");
	centerAlign("Press any key to continue");
	iHideCursor();
	getch();
}

/*  This function displays a message when a player wins the game.
	@return none
	Pre-condition: - none */
void displayWinPrompt()
{
	printDoubleHorizontalLine(40);
	centerAlign("You Cleared All Tiles, You Win!");printf(" \n");
	printDoubleHorizontalLine(40);
}

/*  This function displays ASCII art of a star when a player wins a game.
	@param option- which ASCII art is to be shown
	@return none
	Pre-condition: - none */
void displayStar(int option)
{
	if(option == 1)
	{
		printf(" \n");
		centerAlign("                   +                   "); printf(" \n");
		centerAlign("                  -++                  "); printf(" \n");
		centerAlign("                 .--#.                 "); printf(" \n");
		centerAlign("                .# -#+                 "); printf(" \n");
		centerAlign("                +. -##+.               "); printf(" \n");
		centerAlign("               -.  -###.               "); printf(" \n");
		centerAlign("              .+   -####.              "); printf(" \n");
		centerAlign(".+++++++++++++#.   -####+++++++++++++-."); printf(" \n");
		centerAlign("  ++..-++######-  -##.     ...-###-    "); printf(" \n");
		centerAlign("    .-+.    .--+#+.-+. .-++#####+.     "); printf(" \n");
		centerAlign("       .#-        -.+#########-.       "); printf(" \n");
		centerAlign("         .++.-+##+.-+.   .#+.          "); printf(" \n");
		centerAlign("          .#####.  -##.   -+           "); printf(" \n");
		centerAlign("          +####.   -###+.  +.          "); printf(" \n");
		centerAlign("         .###-    -+#####. .+          "); printf(" \n");
		centerAlign("         +##. ..++  .+####-...         "); printf(" \n");
		centerAlign("        .#+ .++.       .+##+.+.        "); printf(" \n");
		centerAlign("        +.-+.            ..##.+        "); printf(" \n");
		centerAlign("       .+.                  .-+.       "); printf(" \n");
		centerAlign("      ..                       .       "); printf(" \n");
	}
	
	if(option == 2)	
	{
		centerAlign("                      +.                     "); printf(" \n");
		centerAlign("                    .+++                     "); printf(" \n");
		centerAlign("                    .-.#-                    "); printf(" \n");
		centerAlign("                   .#..##.                   "); printf(" \n");
		centerAlign("                   +. .##+.                  "); printf(" \n");
		centerAlign("                  --  .###-                  "); printf(" \n");
		centerAlign("                 .#.  .####.                 "); printf(" \n");
		centerAlign("                .+.   .####+.                "); printf(" \n");
		centerAlign(".-++++++++++++++++    .#####+++++++++++++++-."); printf(" \n");
		centerAlign("  .-+..-++########+.  .###.        ..-++#-.  "); printf(" \n");
		centerAlign("    .-+-.  ..-++####- .#-    .--+#####+.     "); printf(" \n");
		centerAlign("       .+-.       .---..-++#########-.       "); printf(" \n");
		centerAlign("         .++.    .--+-.-..-++####+-          "); printf(" \n");
		centerAlign("           .-#+####+. .#+.    -+.            "); printf(" \n");
		centerAlign("            +#####+   .###.   .+.            "); printf(" \n");
		centerAlign("           .#####-    .####-.  -+.           "); printf(" \n");
		centerAlign("          .+###+.   ..+######.  +.           "); printf(" \n");
		centerAlign("          .###-  ..++- -+#####-..#.          "); printf(" \n");
		centerAlign("         .##+. .-+-      .-+###+.--          "); printf(" \n");
		centerAlign("         -#-.-+-.            -+#+.+.         "); printf(" \n");
		centerAlign("        .+.++.                 .-#+#.        "); printf(" \n");
		centerAlign("        -+.                       .+-        "); printf(" \n");
	}
}

/*  This function prints and animates a glowing star when a player wins
	@return none
	Pre-condition: - none */
void displayWinAnimation()
{
	int i = 0;
	system("cls");
	int miliseconds = 900;
	char message[30];
	
	strcpy(message, "All Tiles Cleared!!");
	
	while(i<7)                                             
    {
		iSetColor(I_COLOR_WHITE);
		displayStar(1);	
		delayMS(miliseconds);	
		system("cls");
		iSetColor(I_COLOR_WHITE);
		
		if(i<4)
		miliseconds-=120;	
			                             
    	displayStar(2);	
		iHideCursor();	
    	delayMS(miliseconds);
    	system("cls");
    	i++;
    	
    	if(i<5)
    	miliseconds-=100;
	}
	iSetColor(I_COLOR_GREEN);
	displayStar(2);
	
	iSetColor(I_COLOR_WHITE);
	printf("%50s", " ");
	for(i=0; i<strlen(message); i++)
	{
		printf("%c", message[i]);
		delayMS(100);
	}
	printf(" \n\n");
	centerAlign("Press any key to continue");
	getch();
}

/*  This function displays a message when a player successfully creates a valid level.
	@return none
	Pre-condition: - none */
void displayValidLevelPrompt()
{
	printDoubleHorizontalLine(40);
	centerAlign("Your file has been successfully saved");printf(" \n");
	printDoubleHorizontalLine(40);
	getch();
}

/*  This function displays a message to indicate that a player is in the process of playing a custom level.
	@return none
	Pre-condition: - none */
void displayCustomLevelBanner()
{
	printDoubleHorizontalLine(40);
	centerAlign("Custom Level");printf(" \n");
	printDoubleHorizontalLine(40);
}

/*  This function displays the active player's username along with the number of games they have won and lost.
	@return none
	Pre-condition: - none */
void displayUsernameWithStats(char* username, int wins, int loses)
{
		printDoubleHorizontalLine(20);
		printf("%53s Username: \n", " ");
		centerAlign(username); printf(" \n");printf(" \n");
		printf("%53s Games Won: %d\n", " ", wins);
		printf("%53s Games Lost: %d\n", " ", loses);
		printDoubleHorizontalLine(20);
		printf(" \n");
	
}

/*  This function displays a message and will prompt the user to proceed by pressing any key.
	@param message - the message inside the prompt
	@return none
	Pre-condition: - none */
void displayPrompt(char* message)
{
	printf(" \n\n");
	printDoubleHorizontalLine(40);
	centerAlign(message); printf(" \n");
	printDoubleHorizontalLine(40);
	printf(" \n");
	printf(" \n");
	centerAlign("Press any key to continue");
	iHideCursor();
	getch();
}

/*  This function displays a message to indicate that a player is in the process of creating and editing a custom level.
	@return none
	Pre-condition: - none */
void displayLevelCreatorBanner()
{
	printf(" \n");
	printDoubleHorizontalLine(40);
	centerAlign("Level Editor"); printf(" \n");
	printDoubleHorizontalLine(40);
	printf(" \n");
}