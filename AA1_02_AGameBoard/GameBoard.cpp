#include "GameBoard.h"
#include <iostream>

using std::cout;
using std::endl;

// 1. Inicializa el tablero
void initializeBoard(BoardCell**& board, int rows, int cols, Player& player) {
    // a) Asignar memoria para las filas (Array de punteros)
    board = new BoardCell*[rows];
    
    // b) Asignar memoria para las columnas de cada fila
    for (int i = 0; i < rows; ++i) {
        board[i] = new BoardCell[cols];
    }

    // c) Llenar con paredes en los bordes y vac¨ªo en el centro
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            // Si es la primera/¨²ltima fila, o primera/¨²ltima columna -> Es PARED
            if (i == 0 || i == rows - 1 || j == 0 || j == cols - 1) {
                board[i][j] = BoardCell::WALL;
            } else {
                board[i][j] = BoardCell::EMPTY;
            }
        }
    }
}

//Imprime el tablero
void printBoard(BoardCell** board, int rows, int cols) {
    cout << "=== TABLERO ACTUAL ===" << endl;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (board[i][j] == BoardCell::WALL) {
                cout << " # "; // Wall
            } else {
				cout << " . "; // Empty
            }
        }
        cout << endl;
    }
    cout << "======================" << endl;
}

//Destruye el tablero
void destroyBoard(BoardCell**& board, int rows) {
    if (board != nullptr) {
        for (int i = 0; i < rows; ++i) {
            delete[] board[i];
        }
        delete[] board;
        board = nullptr;
    }
}