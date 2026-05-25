cd ..#include <cs50.h>
#include <stdio.h>

// Divide biggest to smallest coins
int main(void)
{
    int c;
    do
    {
        c = get_int("Change owned: ");
    }
    while (c < 0);

    int q = c / 25;
    c %= 25;
    int d = c / 10;
    c %= 10;
    int n = c / 5;
    c %= 5;
    int change = q + d + n + c;
    printf("%i\n", change);
}
