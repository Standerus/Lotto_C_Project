/*
Lotto C Project		Hugo Standera

Generates a main Lotto draw and two Lotto Plus draws (six numbers plus a bonus,
from 1 to 47), takes the user's six numbers or a quick pick, and shows the
prize won in each draw.
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define USERSIZE 6		// numbers the user picks
#define LOTTOSIZE 7		// six main numbers plus the bonus number
#define BONUS (LOTTOSIZE - 1)	// position of the bonus number in a draw
#define LOWEST 1		// range of numbers used in every draw
#define HIGHEST 47

// Function prototypes
void fillUnique(short numbers[], short size);
short isInArray(short numbers[], short count, short value);
void getUserNumbers(short userNumbers[]);
void printNumbers(const char *label, short numbers[], short size);
void checkDraw(const char *drawName, short draw[], short userNumbers[]);
void clearInput(void);
char askYesNo(const char *question);

int main()
{
    srand((unsigned) time(NULL));		// Seed with the time so each run gives different draws

    short lotto[LOTTOSIZE], lottoPlus1[LOTTOSIZE], lottoPlus2[LOTTOSIZE];
    short userNumbers[USERSIZE];
    short userChoice;
    char checkPlus;

    // Generate the three draws once, so every check in this run uses the same results
    fillUnique(lotto, LOTTOSIZE);
    fillUnique(lottoPlus1, LOTTOSIZE);
    fillUnique(lottoPlus2, LOTTOSIZE);

    do
    {
        printf("\nWELCOME TO THE LOTTO RESULTS PROGRAMME!\n\n");

        // Input method: manual or quick pick
        while (1)
        {
            printf("Please choose an input method:\n1. Enter own numbers\n2. Quick pick\n");
            if (scanf("%hd", &userChoice) == 1 && (userChoice == 1 || userChoice == 2))
            {
                clearInput();
                break;		// Valid choice
            }

            printf("Invalid selection. Please try again.\n");
            clearInput();
        }

        if (userChoice == 1)
        {
            getUserNumbers(userNumbers);
        }

        else
        {
            fillUnique(userNumbers, USERSIZE);
        }

        checkPlus = askYesNo("\nDo you want to check Lotto Plus draws as well? (Y/N): ");

        // Display user and draw numbers
        printNumbers("\nYour numbers are: ", userNumbers, USERSIZE);
        printNumbers("\nMain lotto draw:   ", lotto, LOTTOSIZE);

        if (checkPlus == 'Y')
        {
            printNumbers("Lotto plus 1 draw: ", lottoPlus1, LOTTOSIZE);
            printNumbers("Lotto plus 2 draw: ", lottoPlus2, LOTTOSIZE);
        }

        // Check each draw
        checkDraw("main lotto", lotto, userNumbers);

        if (checkPlus == 'Y')
        {
            checkDraw("lotto plus 1", lottoPlus1, userNumbers);
            checkDraw("lotto plus 2", lottoPlus2, userNumbers);
        }

    } while (askYesNo("\nWould you like to check another set of numbers? (Y/N): ") == 'Y');

    printf("\nThank you for using my programme, exiting now...\n");
    return 0;
}

// Fill an array with random numbers from LOWEST to HIGHEST, with no duplicates
void fillUnique(short numbers[], short size)
{
    short i, newNumber;

    for (i = 0; i < size; i++)
    {
        do
        {
            newNumber = (rand() % (HIGHEST - LOWEST + 1)) + LOWEST;
        } while (isInArray(numbers, i, newNumber));		// pick again if already used

        numbers[i] = newNumber;
    }
}

// Return 1 if value is in the first count elements of the array, otherwise 0
short isInArray(short numbers[], short count, short value)
{
    short i;

    for (i = 0; i < count; i++)
    {
        if (numbers[i] == value)
        {
            return 1;
        }
    }

    return 0;
}

// Read the user's six numbers, rejecting anything out of range or repeated
void getUserNumbers(short userNumbers[])
{
    short i, number;

    for (i = 0; i < USERSIZE; i++)
    {
        while (1)
        {
            printf("Enter user number %hd (%d-%d): ", i + 1, LOWEST, HIGHEST);

            if (scanf("%hd", &number) != 1)
            {
                printf("Non-numeric input detected. Please try again.\n");
                clearInput();
            }

            else if (number < LOWEST || number > HIGHEST)
            {
                printf("Number must be between %d and %d.\n", LOWEST, HIGHEST);
            }

            else if (isInArray(userNumbers, i, number))
            {
                printf("Number already entered. Please try again.\n");
            }

            else
            {
                userNumbers[i] = number;
                break;		// Valid number entered
            }
        }
    }

    clearInput();		// Remove the newline left after the last number
}

// Print a label followed by the numbers in an array
void printNumbers(const char *label, short numbers[], short size)
{
    short i;

    printf("%s", label);
    for (i = 0; i < size; i++)
    {
        printf("%hd ", numbers[i]);
    }
    printf("\n");
}

// Count matches against one draw and print the prize
void checkDraw(const char *drawName, short draw[], short userNumbers[])
{
    short i;
    short numMatches = 0, bonusMatch = 0;

    for (i = 0; i < USERSIZE; i++)
    {
        if (isInArray(draw, BONUS, userNumbers[i]))		// main numbers only
        {
            numMatches++;
        }

        if (userNumbers[i] == draw[BONUS])
        {
            bonusMatch = 1;
        }
    }

    printf("\nResults for the %s draw:\n", drawName);

    if (numMatches == 6)
        printf("JACKPOT WINNER!\n");

    else if (numMatches == 5 && bonusMatch)
        printf("Winner: 5 numbers + bonus (Cash Prize)\n");

    else if (numMatches == 5)
        printf("Winner: 5 numbers (Cash Prize)\n");

    else if (numMatches == 4 && bonusMatch)
        printf("Winner: 4 numbers + bonus (Cash Prize)\n");

    else if (numMatches == 4)
        printf("Winner: 4 numbers (Cash Prize)\n");

    else if (numMatches == 3 && bonusMatch)
        printf("Winner: 3 numbers + bonus (Cash Prize)\n");

    else if (numMatches == 3)
        printf("Winner: 3 numbers (Scratch Card)\n");

    else
        printf("No prize.\n");
}

// Discard everything left on the current input line
void clearInput(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF);
}

// Ask a yes/no question until the user answers Y or N, and return 'Y' or 'N'
char askYesNo(const char *question)
{
    int answer;

    while (1)
    {
        printf("%s", question);
        answer = getchar();

        if (answer == EOF)
        {
            return 'N';		// No more input, so treat it as no
        }

        if (answer != '\n')
        {
            clearInput();
        }

        if (answer == 'Y' || answer == 'y')
        {
            return 'Y';
        }

        if (answer == 'N' || answer == 'n')
        {
            return 'N';
        }

        printf("Invalid input. Please enter Y or N.\n");
    }
}
