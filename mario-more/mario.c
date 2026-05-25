#include <cs50.h>
#include <stdio.h>

void print_row(int spaces, int bricks);
void print_bricks(int bricks);
void print_spaces(int spaces);

// full pyramid, equal sides, gap in the middle
int main(void)
{
    int height;
    do
    {
        height = get_int("Height: ");
    }
    while (height < 1);

    for (int h = 0; h < height; h++)
    {
        print_row(height, h);
    }
}

// add all pieces together
void print_row(int spaces, int bricks)
{
    print_spaces(spaces - bricks-1), print_bricks(bricks + 1), printf("  "), print_bricks(bricks + 1), printf("\n");
}

// makes bricks top to bottom
void print_bricks(int bricks)
{
    for (int j = 0; j < bricks; j++)
    {
        printf("#");
    }
}

// makes blank spaces
void print_spaces(int spaces)
{
    for (int k = 0; k < spaces; k++)
    {
        printf(" ");
    }
}
