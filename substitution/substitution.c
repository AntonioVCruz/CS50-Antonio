#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// protótipos
int identify(string argv);
int cipher(string e, string s);

// recebe argumentos do comando e roda o cipher
int main(int argc, string argv[])
{
    if (argc == 2)
    {
        if (identify(argv[1]) == 0)
        {
            string s = get_string("plaintext:  ");
            cipher(argv[1], s);
            return 0;
        }
        else
        {
            printf("invalid Key\n");
            return 1;
        }
    }
    else
    {
        printf("Invalid key\n");
        return 1;
    }
}

// verifica se a chave composta por 26 letras, sem duplicatas
int identify(string e)
{
    int n = strlen(e);
    if (n < 26)
    {
        return 1;
    }
    else
    {
        for (int i = 0; i < n; i++)
        {
            if (isalpha(e[i]) == 0)
            {
                return 1;
            }
        }
        for (int x = 0; x < 26; x++)
        {
            for (int y = x + 1; y < 26; y++)
            {
                if (e[y] == e[x])
                {
                    return 1;
                }
            }
        }
        return 0;
    }
}

// rotaciona as letras de acordo com a chave
int cipher(string e, string s)
{
    int n = strlen(s);
    int c[n];
    printf("ciphertext: ");
    for (int i = 0; i < n; i++)
    {
        char m = toupper(s[i]);
        int z = m - 65;
        char x = toupper(e[z]);
        int k = x - m;
        if (isalpha(s[i]) != 0)
        {
            c[i] = s[i] + k % 26;
            if (s[i] < 91 && c[i] > 90)
            {
                printf("%c", (c[i] - 26));
            }
            else if (s[i] > 91 && c[i] > 122)
            {
                printf("%c", (c[i] - 26));
            }
            else
            {
                printf("%c", c[i]);
            }
        }
        else
        {
            printf("%c", s[i]);
        }
    }
    printf("\n");
    return 0;
}
