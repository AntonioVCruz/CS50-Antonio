#include <stdio.h>
#include <cs50.h>

void meow(int n);

int main(void)
{
    int n = get_int("How many meows? ");
    if (n >= 10)
    {
        printf("cat ran away without meowing!\n");
    }
    else
    {
       meow(n);
    }
}

void meow(int n)
{
     for (int i = 0; i < n; i++)
     printf("meow\n");
}
