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

// Suma 1 a la puntuaci¨®n del jugador 
void addScore(Player& player);

// Verifica si hay una gema en la casilla destino
bool existGem(const Position& playerPos, PlayerMovement move, BoardCell** board);

// Determina si el juego termina (sin gemas o pisar pincho)
bool gameOver(BoardCell** board, int rows, int cols, bool isSpikeStepped);