#include <cs50.h>
#include <stdio.h>

int add(int a, int b);
int subtract(int a, int b);

int main(void)
{
    int x = get_int("x: ");
    int y = get_int("y: ");
    char c = get_char("Add or Subtract(a/s)?\n");

    if( c == 'a' || c == 'A')
    {
        float z = add ((float)x, (float)y);
        printf("%f\n", z);
    }
    if( c == 's' || c == 'S')
    {
        float z = subtract ((float)x, (float)y);
        printf("%f\n", z);
    }
}

int add(int a, int b)
{
    return(a + b);
}

int subtract(int a, int b)
{
    return(a - b);
}
