#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    const int players = 2;

    int sum = 0;

    int participants[players];

    int points[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

    for (int turns = 0; turns < players; turns++)
    {
        string word = get_string("Player %i: ", turns + 1);

        for (int count = 0, len = strlen(word); count < len; count++)
        {
            if ((word[count] > 64 && word[count] < 91) || (word[count] > 96 && word[count] < 123))
            {
                sum += points[toupper(word[count]) - 65];
            }
            else
            {
                sum += 0;
            }
        }

        participants[turns + 1] = sum;
        sum = 0;
    }

    if (participants[1] > participants[2])
    {
        printf("Player 1 Wins!\n");
    }
    else if (participants[2] > participants[1])
    {
        printf("Player 2 Wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}

