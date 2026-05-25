#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// protótipos
int letter_count(string s);
int word_count(string s);
int sentence_count(string s);

// determina nível de comprrensão
int main(void)
{
    string text = get_string("Text: ");
    int c = letter_count(text);
    int w = word_count(text);
    int f = sentence_count(text);
    float l = (float) c / (float) w * 100.0;
    float s = (float) f / (float) w * 100.0;
    int index = round(0.0588 * l - 0.296 * s - 15.8);

    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index > 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}

// Conta o número de letras no texto
int letter_count(string s)
{
    int sum = 0;
    for (int i = 0, n = strlen(s); i < n; i++)
    {
        if (isalpha(s[i]) != 0)
        {
            sum++;
        }
    }
    return sum;
}

// Conta o número de palavras
int word_count(string s)
{
    int sum = 0;
    for (int i = 0, n = strlen(s); i < n; i++)
    {
        if (s[i] == ' ')
        {
            sum++;
        }
    }
    return sum + 1;
}

// Conta o número de frases
int sentence_count(string s)
{
    int sum = 0;
    for (int i = 0, n = strlen(s); i < n; i++)
    {
        if (s[i] == '.' || s[i] == '!' || s[i] == '?')
        {
            sum++;
        }
    }
    return sum;
}
