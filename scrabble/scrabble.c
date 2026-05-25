//Determina o resultado de um jogo de Scrabble
#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

// protótipos
int pontos(string players);

// Global Values
const int P = 2;

//coleta palavras e determina vencendor
int main(void){
    string players[P];
    players[1] = get_string("Player 1: ");
    players[2] = get_string("Player 2: ");
    int a = pontos(players[1]);
    int b = pontos(players[2]);
if (a > b){
        printf("Player 1 wins!\n");
    }
    if (a < b){
        printf("Player 2 wins!\n");
    }
    if (a == b){
    printf("Tie!\n");
    }
}

// Quebra a palavra e soma os pontos
int pontos(string s){
    int sum = 0;
    int m[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};
    for (int i = 0, n = strlen(s); i < n; i++){
        if (s[i] >= 'a' && s[i] <= 'z'){
            int l = s[i];
            sum += m[l-97];
        }
        else if (s[i] >= 'A' && s[i] <= 'Z'){
            int l = s[i];
            sum += m[l-65];
        }
    }
    return sum;
}
