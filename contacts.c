#include <cs50.h>
#include <stdio.h>

int main(void)
{
    string name = get_string("What's your name? ");
    string age = get_string("What's your age? ");
    string number = get_string("What's your phone number? ");

    printf("Name: %s;\n Age: %s;\n Number: %s;\n", name, age, number);
}
