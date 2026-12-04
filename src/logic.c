#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/logic.h"

static void limpeza(int Sy, int Sx, int arr[Sy][Sx]) {
  for (int i = 0; i < Sy; i++) {
    for (int j = 0; j < Sx; j++) {
      arr[j][i] = 0;
    }
  }
}

void field(int Sx, int Sy, int arr[Sy][Sx]){
    for(int i = 0; i < Sx; i++){
        for(int j = 0; j < Sy; j++){
            arr[j][i] = 10;
        }
    }
}

void inputAscertain(char input[20], int *x, int *y, char *d){
    int cont = 1;
    int i = 0;

    *x = 0;
    *y = 0;
    
    while(input[i] != '\0'){
        if(input[i] == ' '){
            i++;
        }else if(input[i] >= '0' && input[i] <= '9'){
            if(cont == 1){

                while(input[i] >= '0' && input[i] <= '9'){
                    *x = *x * 10 + (input[i] - '0') - 1;
                    i++;
                }
                cont++;
            }else if(cont == 2){
                while(input[i] >= '0' && input[i] <= '9'){
                    *y = *y * 10 + (input[i] - '0') - 1;
                    i++;
                }
                cont++;
            }
        }else {
            *d = input[i];
            i++;
        }
    }
}

void fieldModify(int x, int y, char d, int Sx, int Sy, int field[Sy][Sx], int fieldAlt[Sy][Sx], bool *inGame) {

  int arrX[] = { -1, 0, 1, -1, 1, -1, 0, 1 };
  int arrY[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
  
    if (x < 0 || x >= Sx || y < 0 || y >= Sy) {
        return;
    }

    if (d == 'b') {
        field[y][x] = 11;
    } else if (d == 'd') {
      if (fieldAlt[y][x] == -1) {
        *inGame = false;
      }else{
        int countBomb = 0;
        for (int i = 0; i < 8; i++){
          int nx = x + arrX[i];
          int ny = y + arrY[i];

          if ((nx < 8 && nx > -1) && (ny < 8 && ny > -1)) {

            if (fieldAlt[ny][nx] == -1) {
              countBomb++;
	    }
          }
        }
        field[y][x] = countBomb;
      }
    } else {
        // Tratamento de erro humano pro futuro
    }
}
void fieldFill(int Sx, int Sy, int fieldAlt[Sy][Sx], int x, int y) {
    limpeza(Sy, Sx, fieldAlt);
    int bombsPlaced = 0;
    const int MAXINGBOMB = 25;
    while(bombsPlaced < MAXINGBOMB){
        for(int i = 0; i< Sx; i++){
            for(int j = 0; j < Sy; j++){
                if(bombsPlaced == MAXINGBOMB){
                // ele so vai ignorar    
                }else if( fieldAlt[j][i] == -1 ){
                // ele so vai ignorar   
                }else if (i == y && j == x) {
                    fieldAlt[j][i] = 0; // posição inicial segura
                    printf(" %d ", fieldAlt[j][i]);
                } else if ((rand() % 100) < 15) { // ~15% de chance de bomba
                    fieldAlt[j][i] = -1;
                    bombsPlaced++;
                    printf(" %d ", fieldAlt[j][i]);
                } else {
                    fieldAlt[j][i] = 0;
                    printf(" %d ", fieldAlt[j][i]);
                }
            }
            printf("\n");
        }
    }
    // para debug
    for(int i = 0; i< Sx; i++){
        for(int j = 0; j < Sy; j++){
            printf(" %d ", fieldAlt[j][i]);
        }
        printf("\n");
    }
}


