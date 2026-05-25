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
    for (int i = 0, n = strlen(s); i < n; i++){
        if (s[i] == 'a' || s[i] == 'e' || s[i] == 'i' || s[i] == 'l' || s[i] == 'n' || s[i] == 'o' || s[i] == 'r' || s[i] == 's' || s[i] == 't' || s[i] == 'u'){
            sum ++;
        }
        else if (s[i] == 'A' || s[i] == 'E' || s[i] == 'I' || s[i] == 'L' || s[i] == 'N' || s[i] == 'O' || s[i] == 'R' || s[i] == 'S' || s[i] == 'T' || s[i] == 'U'){
            sum ++;
        }
        else if (s[i] == 'd' || s[i] == 'g' || s[i] == 'D' || s[i] == 'G'){
            sum += 2;
        }
        else if (s[i] == 'b' || s[i] == 'c' || s[i] == 'm' || s[i] == 'p' || s[i] == 'B' || s[i] == 'C' || s[i] == 'M' || s[i] == 'P'){
            sum += 3;
        }
        else if (s[i] == 'f' || s[i] == 'h' || s[i] == 'v' || s[i] == 'y' || s[i] == 'F' || s[i] == 'H' || s[i] == 'V' || s[i] == 'Y'){
            sum += 4;
        }
        else if (s[i] == 'j' || s[i] == 'x' || s[i] == 'J' || s[i] == 'X'){
            sum += 8;
        }
        else if (s[i] == 'z' || s[i] == 'Z'){
            sum += 10;
        }
        else{
            sum += 0;
        }
    }
    return sum;
}
