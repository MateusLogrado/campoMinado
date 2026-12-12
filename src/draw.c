#include <stdio.h>
#include "../include/draw.h"

void drawField(int Sx, int Sy, int **field){
    // system("clear");
    for(int j = 0; j < Sy; j++){
        for(int i = 0; i < Sx; i++){
            if(field[j][i] == 10){
                printf(" # ");
            } else if(field[j][i] == 0) {
              printf(" X ");
            } else if (field[j][i] == 11) {
              printf(" B ");
            } else {
              printf(" %d ", field[j][i]);
	    }
        }
        printf("\n");
    }
}
