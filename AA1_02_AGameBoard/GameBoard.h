#pragma once
#include "Types.h"


void initializeBoard(BoardCell**& board, int rows, int cols, Player& player);

//Imprime el tablero en la consola
void printBoard(BoardCell** board, int rows, int cols);

void destroyBoard(BoardCell**& board, int rows);