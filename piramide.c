#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int height;
    do
    {
        height = get_int("Height: ");
    }
    while (height < 1);

    for(int h = 0; h < height; h++)
    {
        for (int j = 0; j < h + 1; j++)
        {
            printf("#");
        }
        printf("\n");
    }
}
