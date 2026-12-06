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

char suits[4][10] = {"Clubs","Diamonds","Hearts","Spades"};
char ranks[8][3] = {"7","8","9","10","J","Q","K","A"};

int main(void)
{
	srand(time(NULL));
	Card deck[32];	// space for all 32 cards
	Player players[4];
	int trumpSuit = -1;
	int team1Tricks = 0; // tracking tricks won by Player 1 and Player 3
        int team2Tricks = 0; // tracking tricks won by Player 2 and Player 4


        initDeck(deck);	// fill the deck with all 32 cards
	shuffleDeck(deck, 32);   // shuffle it
	
	for (int p=0; p<4; p++)
	{
        	players[p].numCards = 0;        //starting every hand empty
	}
	dealCards(deck, players, 0,4);	// first deal
	
	// new trump selection phase
        printf("\n--- Trump Selection Phase ---\n");
	printf("Player 1's initial 4 cards:\n");
	displayHand(players[0]);
	
	int validTrump = 0;
        while (!validTrump)
        {
                printf("\nChoose Trump Suit (0: Clubs, 1: Diamonds, 2: Hearts, 3: Spades): ");
                scanf("%d", &trumpSuit);

                // Relational validation check: ensures input is strictly between 0 and 3
                if (trumpSuit >= 0 && trumpSuit <= 3)
                {
                        validTrump = 1; // input is safe, exit loop
                }
                else
                {
                        printf("Invalid suit code! Please enter a number from 0 to 3.\n");
                }
        }
	
	printf("Trump suit set to: %s\n\n", suits[trumpSuit]);
        
        dealCards(deck, players, 16, 4);
	for (int p = 0; p < 4; p++)
	{
		printf("Player %d:\n", p + 1);
		displayHand(players[p]);
	}
	printf("Player 1 has %d cards\n",players[0].numCards);
	int nextLeader = 0; // Player 1 leads the very first trick
        for (int trick = 1; trick <= 8; trick++)
        {
		printf("\n===================================\n");
                printf("          PLAYING TRICK %d          \n", trick);
                printf("===================================\n");

                nextLeader = playTrick(players, nextLeader, trumpSuit);

                // Check which team won the trick round
                if (nextLeader == 0 || nextLeader == 2)
                {
                        team1Tricks++; // Team 1 wins the trick
                }
                else
                {
                        team2Tricks++; // Team 2 wins the trick
                }

                // Print the running trick totals on screen
                printf("Current Score -> Team 1: %d | Team 2: %d\n", team1Tricks, team2Tricks);
        }
	
	// Print final deal results
        printf("\n===================================\n");
        printf("           DEAL RESULTS            \n");
        printf("===================================\n");
        printf("Team 1 total tricks: %d\n", team1Tricks);
        printf("Team 2 total tricks: %d\n", team2Tricks);

        if (team1Tricks >= 5)
        {
                printf(">>> Team 1 wins the deal! <<<\n");
        }
        else
        {
                printf(">>> Team 2 wins the deal! <<<\n");
        }

	return 0;
}

void dealCards(Card deck[], Player players[], int from, int perPlayer)
{
	for(int p =0; p<4; p++)	// each of the 4 players
	{
		for( int i=0; i < perPlayer; i++)	// each card they get
		{
			players[p].hand[players[p].numCards] = deck[from + p * perPlayer + i];
			players[p].numCards++ ;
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




