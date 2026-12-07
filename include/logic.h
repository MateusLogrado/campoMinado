#ifndef LOGIC_H
#define LOGIC_H

typedef struct{
  int **field;
  int Sy;
  int Sx;
} Field;

void fieldCreate(Field *campo, int Sy, int Sx);

void fieldModify(int x, int y, char d, int Sx, int Sy, int field[Sy][Sx], int fieldAlt[Sy][Sx], bool *inGame);

void inputAscertain(char input[20], int *x, int *y, char *d);

void fieldFill(int Sx, int Sy, int fieldAlt[Sy][Sx], int x, int y);

#endif
