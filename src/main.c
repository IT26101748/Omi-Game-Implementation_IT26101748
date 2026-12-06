#include<stdio.h>
#include<stdlib.h>
#include<time.h>

typedef struct{
	int suit;	
	int rank;
}Card;

typedef struct{
	Card hand[8]; // each player hold 8 cards
	int numCards;
}Player;

void initDeck(Card deck[]);
void printDeck(Card deck[], int n);
void printCard(Card c);
void shuffleDeck(Card deck[], int n);
void dealCards(Card deck[], Player players[], int from, int perPlayer);
void displayHand(Player p);
int playTrick(Player players[], int startingPlayer, int trumpSuit);
void logEvent(const char *message);

char suits[4][10] = {"Clubs","Diamonds","Hearts","Spades"};
char ranks[8][3] = {"7","8","9","10","J","Q","K","A"};

int main(void)
{
	srand(time(NULL));
	// Match score tracking variables
        int team1MatchScore = 0;
        int team2MatchScore = 0;
        int dealNumber = 1;
	int currentDealer = 0;       
        int nextTrumpChooser = 0;    // Starts with Player 1 (index 0)
        int specialScoringDeal = 0;  // Flag for tracking 4-4 draws


        // Loop the game continuously until a team hits 10 points
        while (team1MatchScore < 10 && team2MatchScore < 10)
        {
                Card deck[32];  
                Player players[4];
                int trumpSuit = -1;
                int team1Tricks = 0; 
                int team2Tricks = 0;

                printf("\n===================================\n");
                printf("          STARTING DEAL %d          \n", dealNumber);
                printf("===================================\n");
                
		// to update file log match 
                char logBuffer[100];
                sprintf(logBuffer, "--- DEAL %d STARTED --- Match Score -> Team 1: %d | Team 2: %d", dealNumber, team1MatchScore, team2MatchScore);
                logEvent(logBuffer);


                initDeck(deck); 
                shuffleDeck(deck, 32);   

                for (int p = 0; p < 4; p++)
                {
                        players[p].numCards = 0;        
                }

                // First deal phase
                dealCards(deck, players, 0, 4);  

		// Safe Trump Selection Phase ( for rotating chooser)
		printf("\n--- Trump Selection Phase ---\n");

		if (nextTrumpChooser == 0) // Human Player
		{
        		printf("Player 1's (Your) initial 4 cards:\n");
        		displayHand(players[0]);
        
        		int validTrump = 0;
        		while (!validTrump)
        		{
                		printf("\nChoose Trump Suit (0: Clubs, 1: Diamonds, 2: Hearts, 3: Spades): ");
                		scanf("%d", &trumpSuit);
                
                		if (trumpSuit >= 0 && trumpSuit <= 3) validTrump = 1; 
                		else printf("Invalid suit code! Please enter a number from 0 to 3.\n");
        		}
		}		
		else // Computer Bots (Players 2, 3, or 4)
		{
       			 // Simple bot strategy: Pick a random suit or the suit of their first card
        		trumpSuit = players[nextTrumpChooser].hand[0].suit;
        		printf("Player %d (Computer) chooses Trump Suit based on strategy.\n", nextTrumpChooser + 1);
		}
		printf("Trump suit set to: %s\n\n", suits[trumpSuit]);


                // Second deal phase
                dealCards(deck, players, 16, 4);

                // Run all 8 trick rounds
                int nextLeader = 0; 
                for (int trick = 1; trick <= 8; trick++)
                {
                        printf("\n===================================\n");
                        printf("          PLAYING TRICK %d          \n", trick);
                        printf("===================================\n");
                        
                        nextLeader = playTrick(players, nextLeader, trumpSuit);

                        if (nextLeader == 0 || nextLeader == 2)
                        {
                                team1Tricks++; 
                        }
                        else
                        {
                                team2Tricks++; 
                        }

                        printf("Current Tricks -> Team 1: %d | Team 2: %d\n", team1Tricks, team2Tricks);
                }

                // Calculate and award match points at the end of the deal
                printf("\n===================================\n");
                printf("           DEAL %d RESULTS           \n", dealNumber);
                printf("===================================\n");
                printf("Team 1 total tricks: %d\n", team1Tricks);
                printf("Team 2 total tricks: %d\n", team2Tricks);

                int pointsAwarded = 0;

                // Handle Draw Rule (Section 4)
                if (team1Tricks == 4 && team2Tricks == 4) 
                {
                        printf(">>> Deal ended in a DRAW! Next deal is a Special Scoring Deal. <<<\n");
                        specialScoringDeal = 1; 
                }
                else if (team1Tricks > 4) 
                {
                        if (specialScoringDeal) {
                                pointsAwarded = 2; 
                                specialScoringDeal = 0;
                                printf(">>> Team 1 wins the Special Scoring Deal! (+2 points) <<<\n");
                        } else {
                                if (nextTrumpChooser == 0 || nextTrumpChooser == 2) {
                                        pointsAwarded = 1; 
                                        printf(">>> Team 1 (Trump Chooser) wins the deal! (+1 point) <<<\n");
                                } else {
                                        pointsAwarded = 2; 
                                        printf(">>> Team 1 defended successfully! Trump chooser lost. (+2 points) <<<\n");
                                }
                        }
                        team1MatchScore += pointsAwarded;
                }
                else 
                {
                        if (specialScoringDeal) {
                                pointsAwarded = 2;
                                specialScoringDeal = 0;
                                printf(">>> Team 2 wins the Special Scoring Deal! (+2 points) <<<\n");
                        } else {
                                if (nextTrumpChooser == 1 || nextTrumpChooser == 3) {
                                        pointsAwarded = 1;
                                        printf(">>> Team 2 (Trump Chooser) wins the deal! (+1 point) <<<\n");
                                } else {
                                        pointsAwarded = 2;
                                        printf(">>> Team 2 defended successfully! Trump chooser lost. (+2 points) <<<\n");
                                }
                        }
                        team2MatchScore += pointsAwarded;
                }

                // Rotate the responsibility for selecting the trump suit (Section 2)
                nextTrumpChooser = (nextTrumpChooser + 1) % 4;               

                dealNumber++; // update deal index for the next rotation loop
        }

	// file log match completion code
        logEvent("=========================================");
        if (team1MatchScore >= 10)
        {
                logEvent("MATCH COMPLETED: Team 1 wins the entire match!");
        }
        else
        {
                logEvent("MATCH COMPLETED: Team 2 wins the entire match!");
        }
        logEvent("=========================================");

        // Print final match graduation banner
        printf("\n===================================\n");
        printf("          MATCH COMPLETED          \n");
        printf("===================================\n");
        printf("Final Match Score -> Team 1: %d | Team 2: %d\n", team1MatchScore, team2MatchScore);

        if (team1MatchScore >= 10)
        {
                printf("*** CONGRATULATIONS! Team 1 wins the match! ***\n");
        }
        else
        {
                printf("*** GAME OVER! Team 2 wins the match! ***\n");
        }

        return 0;
  
}

void dealCards(Card deck[], Player players[], int from, int perPlayer)
{
	int deckIndex = from; // start picking from the requested deck offset position
	for (int p = 0; p < 4; p++)	// each of the 4 players
	{
		for (int i = 0; i < perPlayer; i++)	// each card they get
		{
			players[p].hand[players[p].numCards] = deck[deckIndex];
			players[p].numCards++;
			deckIndex++; // step forward sequentially to the next fresh card
		}
	}
}


// prints one card, like "A of Spades"
void printCard(Card c)
{
	// c.rank and c.suit are used as positions in the word arrays
	printf("%s of %s\n", ranks[c.rank], suits[c.suit]);
}

// fills the deck array with all 32 cards
void initDeck(Card deck[])
{
        int k = 0;
        for (int s = 0; s < 4; s++)
        {
                for (int r = 0; r < 8; r++)
                {
                        deck[k].suit = s ;	// store the suit number in slot k
                        deck[k].rank = r ;	// store the rank number in slot k
                        k++;			// move on to the next slot
                }
        }
}

// prints n cards from the deck, one per line
void printDeck(Card deck[], int n)
{
        for (int i = 0; i < n; i++)
        {
                printCard(deck[i]);	// print the card in slot i
        }
}

// swaps two cards
void swapCards(Card *a, Card *b)	
{
	Card temp = *a;
	*a = *b;
	*b = temp;
}

// shuffles the deck by swapping cards randomly
void shuffleDeck(Card deck[], int n)
{
	for(int i=n-1; i>0 ; i--)// start from the last card and go backwards to the second card
	{
		int j = rand()%(i+1);	// pick a random position from 0 to i
		swapCards(&deck[i], &deck[j]);// swap card i with the card at j
	}
}

void displayHand(Player p)
{
	for (int i=0; i<p.numCards; i++)
	{
		printf("%d. ",i+1);
		printCard(p.hand[i]); // -1 means no card played yet
	}
}

int playTrick(Player players[], int startingPlayer, int trumpSuit)
{
        int cardChoice;
        int leadSuit = -1; // -1 means no card played yet

        int winningPlayer = -1;
        int highestRank = -1;
        int trumpPlayed = 0; // 0 = false, 1 = true flag

        for (int i = 0; i < 4; i++)
        {
                int p = (startingPlayer + i) % 4; // clock rotation
                int chosenIdx = 0;
                
                printf("\nPlayer %d's Turn:\n", p + 1);

                if (p == 0) // Human player condition
                {
			displayHand(players[p]); // show our hand
                        
                        // Keep asking until they enter a valid card number
                        int validChoice = 0;
                        while (!validChoice)
                        {
                                printf("Choose a card to play (1-%d): ", players[p].numCards);
                                scanf("%d", &cardChoice);
                                
                                if (cardChoice >= 1 && cardChoice <= players[p].numCards)
                                {
                                        validChoice = 1; // input is clean, break validation loop
                                }
                                else
                                {
                                        printf("Invalid choice! Please pick a number from the list.\n");
                                }
                        }
                        
                        chosenIdx = cardChoice - 1; // convert to clean index safely
                }
                else // Computer bots tracking block
                {
                        chosenIdx = 0; // fallback standard choice

                        // Relational rule: Match lead suit if possible
                        if (i > 0 && leadSuit != -1)
                        {
                                for (int c = 0; c < players[p].numCards; c++)
                                {
                                        if (players[p].hand[c].suit == leadSuit)
                                        {
                                                chosenIdx = c; // found matching suit element
                                                break;
                                        }
                                }
                        }
                }
                
                Card playedCard = players[p].hand[chosenIdx];

                if (i == 0) // setup lead suit baseline
                {
                        leadSuit = playedCard.suit;
                }

                printf("Player %d played: ", p + 1);
                printCard(playedCard);

                // --- EVALUATE HIGHEST CARD (WINNER DETERMINATION) ---
                if (playedCard.suit == trumpSuit) // Check for trumps
                {
                        if (!trumpPlayed || playedCard.rank > highestRank)
                        {
                                trumpPlayed = 1;
                                highestRank = playedCard.rank;
                                winningPlayer = p;
                        }
                }
                else if (!trumpPlayed && playedCard.suit == leadSuit) // Check lead match
                {
                        if (playedCard.rank > highestRank)
                        {
                                highestRank = playedCard.rank;
                                winningPlayer = p;
                        }
                }

                // Shifting remainder array values left to erase played card slot
                for (int j = chosenIdx; j < players[p].numCards - 1; j++)
                {
                        players[p].hand[j] = players[p].hand[j + 1];
                }
                players[p].numCards--; // drop count tracking variable
        }

        // Output final round score calculation status
        printf("\n>>> Player %d wins the trick! <<<\n", winningPlayer + 1);

	return winningPlayer; // return the winner index to lead the next round

}

// opens a permanent log file in append mode to save match history safely
void logEvent(const char *message)
{
        FILE *logFile = fopen("gamelog.txt", "a"); // "a" appends without wiping past games
        
        if (logFile != NULL)
        {
		time_t rawTime;
                struct tm *timeInfo;
                char timeBuffer[30];

                // fetch current calendar time from system hardware
                time(&rawTime);
                timeInfo = localtime(&rawTime);

                // format time as [YYYY-MM-DD HH:MM:SS]
                strftime(timeBuffer, sizeof(timeBuffer), "[%Y-%m-%d %H:%M:%S]", timeInfo);

                // write timestamp along with the message to the file
                fprintf(logFile, "%s %s\n", timeBuffer, message);
                fclose(logFile); // flush buffer completely
        }
}


