#pragma once
#include "Types.h"


void initializeBoard(BoardCell**& board, int rows, int cols, Player& player);

//Imprime el tablero en la consola
void printBoard(BoardCell** board, int rows, int cols);

void destroyBoard(BoardCell**& board, int rows);

// Verifica si el movimiento es v¨¢lido (no choca con pared)
bool checkMovement(const Position& pos, PlayerMovement move, BoardCell** board, int rows, int cols);

// Mueve al jugador a la nueva casilla
void movePlayer(Player& player, PlayerMovement move, BoardCell** board);