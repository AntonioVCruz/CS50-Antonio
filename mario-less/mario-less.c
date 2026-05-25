#include <cs50.h>
#include <stdio.h>

void print_row(int spaces, int bricks);
void print_bricks(int bricks);
void print_spaces(int spaces);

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
        print_row(height,h);
    }
}

// makes a left aligned pyramid
void print_row(int spaces, int bricks)
{
    print_spaces(spaces-bricks-1), print_bricks(bricks+1);
}

// makes bricks top to bottom
void print_bricks(int bricks)
{
    for (int j = 0; j < bricks; j++)
    {
        printf("#");
    }
    printf("\n");
}

// makes blank spaces
void print_spaces(int spaces)
{
    for (int k = 0; k < spaces; k++)
    {
        printf(" ");
    }
}
