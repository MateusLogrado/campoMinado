#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "../include/logic.h"

static void limpeza(Field *campo) {
  if (!campo->field || !campo)
    return;
  for (int i = 0; i < campo->Sy; i++) {
    free(campo->field[i]);
    campo->field[i] = NULL;
  }
  free(campo->field);
  campo->field = NULL;
}

void fieldCreate(Field *campo, int Sy, int Sx) {
  limpeza(campo);
  if(!campo || campo->Sy <= 0 || campo->Sx <= 0 ){
  }
  campo->Sx = Sx;
  campo->Sy = Sy;

  campo->field = malloc((size_t)campo->Sy * sizeof(int *));
  if (!campo->field) {
    return;
  }

  for (int y = 0; y < campo->Sy; y++) {
    campo->field[y] = malloc((size_t)campo->Sx * sizeof(int));
    if (!campo->field[y]) {
      for (int k = 0; k < y; k++) {
        free(campo->field[k]);
      }
      free(campo->field);
      campo->field = NULL;
      return;
    }

    for(int x = 0; x < campo->Sx; x++){
      campo->field[y][x] = 10;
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

void fieldModify(int x, int y, char d, Field *campo, Field *campoAlt, bool *inGame) {    
  int arrX[] = { -1, 0, 1, -1, 1, -1, 0, 1 };
  int arrY[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
  
    if (x < 0 || x >= campo->Sx || y < 0 || y >= campo->Sy) {
        return;
    }

    if (d == 'b') {
        if (campo->field[y][x] == 10)
            campo->field[y][x] = 11;
        else if(campo->field[y][x] == 11) campo->field[y][x] = 10;
    } else if (d == 'd') {
      if(campo->field[y][x] != 10) return;
       
      if (campoAlt->field[y][x] == -1) {
        *inGame = false;
      }else{
        int countBomb = 0;
        for (int i = 0; i < 8; i++){
          int nx = x + arrX[i];
          int ny = y + arrY[i];

          if (nx >= 0 && nx < campo->Sx && ny >= 0 && ny < campo->Sy) {

            if (campoAlt->field[ny][nx] == -1) {
              countBomb++;
	    }
          }
        }
        campo->field[y][x] = countBomb;
        if (countBomb == 0) {
          for(int i = 0; i < 8; i++){
	    fieldModify(x+ arrX[i], y + arrY[i], 'd', campo, campoAlt, inGame);
          }
	}
      }
    } else {
        // Tratamento de erro humano pro futuro
    }
}



void fieldFill(Field *campoAlt, int x, int y) {
    int bombsPlaced = 0;
    const int MAXINGBOMB = 25;
    while(bombsPlaced < MAXINGBOMB){
        for(int i = 0; i< campoAlt->Sx; i++){
            for(int j = 0; j < campoAlt->Sy; j++){
                if(bombsPlaced == MAXINGBOMB){
                // ele so vai ignorar    
                }else if( campoAlt->field[j][i] == -1 ){
                // ele so vai ignorar   
                }else if (i == y && j == x) {
                    campoAlt->field[j][i] = 0; // posição inicial segura
                    printf(" %d ", campoAlt->field[j][i]);
                } else if ((rand() % 100) < 15) { // ~15% de chance de bomba
                    campoAlt->field[j][i] = -1;
                    bombsPlaced++;
                    printf(" %d ", campoAlt->field[j][i]);
                } else {
                    campoAlt->field[j][i] = 0;
                    printf(" %d ", campoAlt->field[j][i]);
                }
            }
            printf("\n");
        }
    }
    // para debug
    for(int i = 0; i< campoAlt->Sx; i++){
        for(int j = 0; j < campoAlt->Sy; j++){
            printf(" %d ", campoAlt->field[j][i]);
        }
        printf("\n");
    }
}


