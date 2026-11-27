
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function declarations
void displayMenu();
void showInstructions();
int readNumber(char message[], int min, int max);
int calculateScore(int attemptsLeft);
int playGame();

int main()
{
    int choice;

    srand(time(0));

    printf("\n====================================\n");
    printf("          WELCOME TO\n");
    printf("           NUMBER QUEST\n");
    printf("====================================\n");

    do
    {
        displayMenu();

        choice = readNumber("Enter your choice: ", 1, 3);

        switch (choice)
        {
            case 1:
                playGame();
                break;

            case 2:
                showInstructions();
                break;

            case 3:
                printf("\nThank you for playing NUMBER QUEST!\n");
                printf("Goodbye!\n");
                break;
        }

    } while (choice != 3);

    return 0;
}

// Main menu
void displayMenu()
{
    printf("\n========== MAIN MENU ==========\n");
    printf("1. Start Game\n");
    printf("2. Instructions\n");
    printf("3. Exit Game\n");
    printf("===============================\n");
}

// Instructions
void showInstructions()
{
    printf("\n========== GAME RULES ==========\n");
    printf("1. Select your difficulty level.\n");
    printf("2. Computer generates a secret number.\n");
    printf("3. Guess the number within limited attempts.\n");
    printf("4. You will receive Higher or Lower hints.\n");
    printf("5. Score depends on remaining attempts.\n");
    printf("================================\n");
}

// Input validation
int readNumber(char message[], int min, int max)
{
    int number;
    int result;
    int ch;

    while (1)
    {
        printf("%s", message);

        result = scanf("%d", &number);

        if (result != 1)
        {
            printf("Invalid input! Enter an integer.\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
        }
        else
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            if (number >= min && number <= max)
                return number;

            printf("Enter a number between %d and %d.\n", min, max);
        }
    }
}

// Score calculation
int calculateScore(int attemptsLeft)
{
    return attemptsLeft * 10;
}

// Game logic
int playGame()
{
    int difficulty;
    int maxNumber;
    int maxAttempts;
    int secretNumber;
    int guess;
    int attemptsLeft;
    int won = 0;

    printf("\n======= SELECT DIFFICULTY =======\n");
    printf("1. Easy   (1-50)\n");
    printf("2. Medium (1-100)\n");
    printf("3. Hard   (1-500)\n");

    difficulty = readNumber("Choose difficulty: ", 1, 3);

    switch (difficulty)
    {
        case 1:
            maxNumber = 50;
            maxAttempts = 10;
            break;

        case 2:
            maxNumber = 100;
            maxAttempts = 7;
            break;

        case 3:
            maxNumber = 500;
            maxAttempts = 5;
            break;
    }

    secretNumber = rand() % maxNumber + 1;
    attemptsLeft = maxAttempts;

    printf("\n================================\n");
    printf("        GAME STARTED!\n");
    printf("Guess a number between 1 and %d\n", maxNumber);
    printf("You have %d attempts.\n", maxAttempts);
    printf("================================\n");

    while (attemptsLeft > 0)
    {
        printf("\nAttempts remaining: %d\n", attemptsLeft);

        guess = readNumber("Enter your guess: ", 1, maxNumber);

        attemptsLeft--;

        if (guess == secretNumber)
        {
            won = 1;

            printf("\n*** CORRECT GUESS! ***\n");
            printf("Congratulations! You won!\n");
            printf("Your score: %d\n",
                   calculateScore(attemptsLeft + 1));

            break;
        }
        else if (guess < secretNumber)
        {
            printf("Too LOW! Try a higher number.\n");
        }
        else
        {
            printf("Too HIGH! Try a lower number.\n");
        }
    }

    if (won == 0)
    {
        printf("\nGAME OVER!\n");
        printf("The secret number was: %d\n", secretNumber);
        printf("Your score: 0\n");
    }

    return won;
}
