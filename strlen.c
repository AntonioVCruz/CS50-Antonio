#include <cs50.h>
#include <stdio.h>

int string_lenght(string s);

int main(void){
    string name = get_string("Name: ");
    int lenght = string_lenght(name);
    printf("%i\n", lenght);
}

int string_lenght(string s){
    int n = 0;
    while (s[n] != '\0'){
        n++;
    }
    return n;
}
