#include <stdio.h>
#include "../include/draw.h"

void drawField(int Sx, int Sy, int arr[Sy][Sx]){
    // system("clear");
    for(int i = 0; i < Sy; i++){
        for(int j = 0; j < Sx; j++){
            if(arr[j][i] == 10){
                printf(" # ");
            } else if(arr[j][i] == 0) {
              printf(" X ");
            } else if (arr[j][i] == 11) {
              printf(" B ");
	    }
        }
        printf("\n");
    }
}
