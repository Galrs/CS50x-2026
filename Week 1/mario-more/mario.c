#include <cs50.h>
#include <stdio.h>

int get_size(void);
void build_pyramids(int height);

int main(void)
{
    int size = get_size();

    build_pyramids(size);
}

int get_size(void)
{
    int size;
    do
    {
        size = get_int("Input Pyramids Size: \n");
    }
    while (size > 8 || size < 1);

    return size;
}

void build_pyramids(int height)
{
    for (int row = 1; row < height + 1; row++)
    {
        for (int spaces = 0; spaces < (height - row); spaces++)
        {
            printf(" ");
        }

        for (int left_bricks = 0; left_bricks < row; left_bricks++)
        {
            printf("#");
        }

        printf("  ");

        for (int right_bricks = 0; right_bricks < row; right_bricks++)
        {
            printf("#");
        }

        printf("\n");
    }
}
