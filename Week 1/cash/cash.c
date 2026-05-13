#include <cs50.h>
#include <stdio.h>

int get_change(void);
void coins_number(int cents);

int main(void)
{
    int change = get_change();

    coins_number(change);
}

int get_change(void)
{
    int change;
    do
    {
        change = get_int("Input Change Owed: ");
    }
    while (change < 1);

    return change;
}

void coins_number(int cents)
{
    int coins = 0;

    while (cents >= 25)
    {
        cents = (cents - 25);
        coins++;
    }

    while (cents >= 10)
    {
        cents = (cents - 10);
        coins++;
    }

    while (cents >= 5)
    {
        cents = (cents - 5);
        coins++;
    }

    while (cents >= 1)
    {
        cents = (cents - 1);
        coins++;
    }

    printf("Coins: %i\n", coins);
}
