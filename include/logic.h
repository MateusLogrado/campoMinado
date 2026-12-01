#ifndef LOGIC_H
#define LOGIC_H

void field(int Sx, int Sy, int arr[Sy][Sx]);

void fieldModify(int x, int y, char d, int Sx, int Sy, int field[Sy][Sx], int fieldAlt[Sy][Sx], bool *inGame);

void inputAscertain(char input[20], int *x, int *y, char *d);

void fieldFill(int Sx, int Sy, int fieldAlt[Sy][Sx], int x, int y);

#endif
