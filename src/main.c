#include<stdio.h>

typedef struct{
	int suit;
	int rank;
}Card;

char suits[4][10] = {"Clubs","Diamonds","Hearts","Spades"};
char ranks[8][3] = {"7","8","9","10","J","Q","K","A"};

void printCard(Card c);

int main(void)
{
	Card myCard;

	myCard.suit = 3; //spades
	myCard.rank = 7; //ace
	printCard(myCard);

	return 0;
}

void printCard(Card c)
{
	printf("%s of %s\n", ranks[c.rank], suits[c.suit]);
}


