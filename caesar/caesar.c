#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// protótipos
int identify(string argv);
int cipher(string s, int k);

// recebe argumentos do comando e roda o cipher
int main(int argc, string argv[])
{
    if (argc == 2)
    {
        if (identify(argv[1]) == 0)
        {
            unsigned int k = atoi(argv[1]);
            string m = get_string("plaintext:  ");
            cipher(m, k);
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

// verifica se a chave é numérica
int identify(string s)
{
    int n = strlen(s);
    for (int i = 0; i < n; i++)
    {
        if (isdigit(s[i]) == 0)
        {
            return 1;
        }
    }
    return 0;
}

// rotaciona as letras de acordo com a chave
int cipher(string s, int k)
{
    int n = strlen(s);
    int c[n];
    printf("ciphertext: ");
    for (int i = 0; i < n; i++)
    {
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
