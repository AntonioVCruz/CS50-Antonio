#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// protótipos
int identify(string argv);
int cipher(string e, string s);
int choice(void);
int decript(string e, string s);

// recebe argumentos do comando e roda o cipher
int main(int argc, string argv[])
{
    if (argc == 2)
    {
        if (identify(argv[1]) == 0)
        {
            string s = get_string("plaintext:  ");
            int d = choice();
            if (d == 'E')
            {
                cipher(argv[1], s);
                return 0;
            }
            else if (d == 'D')
            {
                decript(argv[1], s);
                return 0;
            }
            else
            {
                printf("Invalid command\n");
                return 1;
            }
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

// verifica se vai codificar ou decodificar
int choice(void)
{
    char c = get_char("Decript [d] or Encript [e]? ");

    while (c != 'd' && c != 'D' && c != 'e' && c != 'E')
    {
        c = get_char("Enter [d] or [e]: ");
    }

    if (c == 'e' || c == 'E')
    {
        printf("Encripting.\n");
        char a = toupper(c);
        return a;
    }
    else if (c == 'd' || c == 'D')
    {
        printf("Decripting\n");
        char a = toupper(c);
        return a;
    }
    return 1;
}

// restaura mensagem encripitada. e = chave, s = texto
int decript(string e, string s)
{
    int n = strlen(s);
    int c[n];
    string a = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    printf("ciphertext: ");

    for (int i = 0; i < n; i++)
    {
        int y;
        if (isalpha(s[i]) != 0)
        {
            for (y = 0; y < 26; y++)
            {
                if (s[i] == toupper(e[y]))
                {
                    printf("s[i] %i  &  e[y] %i", s[i], toupper(e[y]));
                    char m = toupper(s[i]);
                    int z = m - 65;
                    char x = a[y];
                    int k = x - m;
                    c[i] = s[i] + k % 26;
                    printf("C = %i", c[i]);

                    if (s[i] < 91 && c[i] > 90)
                    {
                        printf("%c", (c[i] - 26));
                    }
                    else if (s[i] > 91 && c[i] > 122)
                    {
                        printf("%c", (c[i] - 26));
                    }
                }
            }
            y -= y;
        }
        else
        {
            printf("%c", s[i]);
        }
    }

    printf("\n");
    return 0;
}
