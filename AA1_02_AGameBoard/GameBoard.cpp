#include "GameBoard.h"
#include <iostream>

using std::cout;
using std::endl;

//Inicializa el tablero
void initializeBoard(BoardCell**& board, int rows, int cols, Player& player) {
    board = new BoardCell*[rows];
    
    //Asignar memoria para las columnas de cada fila
    for (int i = 0; i < rows; ++i) {
        board[i] = new BoardCell[cols];
    }

    //Llenar bordes con paredes y el centro vac¨ªo
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (i == 0 || i == rows - 1 || j == 0 || j == cols - 1) {
                board[i][j] = BoardCell::WALL;
            } else {
                board[i][j] = BoardCell::EMPTY;
            }
        }
    }


    //Calcular cantidad de casillas jugables (restando las paredes)
    int playableCells = (rows - 2) * (cols - 2);

    int maxSpikes = static_cast<int>(playableCells * 0.10f);
    int maxGems = static_cast<int>(playableCells * 0.25f);

    //Colocar pinchos (^) aleatoriamente
    int spikesPlaced = 0;
    while (spikesPlaced < maxSpikes) {
     int r = (std::rand() % (rows - 2)) + 1;
        int c = (std::rand() % (cols - 2)) + 1;

        // Solo colocar si la casilla est¨¢ vac¨ªa
        if (board[r][c] == BoardCell::EMPTY) {
            board[r][c] = BoardCell::SPIKE;
            spikesPlaced++;
        }
    }

    //Colocar gemas (*) aleatoriamente
    int gemsPlaced = 0;
    while (gemsPlaced < maxGems) {
        int r = (std::rand() % (rows - 2)) + 1;
        int c = (std::rand() % (cols - 2)) + 1;
        if (board[r][c] == BoardCell::EMPTY) {
            board[r][c] = BoardCell::GEM;
            gemsPlaced++;
        }
    }

    //Colocar al jugador (P) aleatoriamente
    int pr = (std::rand() % (rows - 2)) + 1;
    int pc = (std::rand() % (cols - 2)) + 1;

    player.pos.row = pr;
    player.pos.col = pc;
    board[pr][pc] = BoardCell::PLAYER; // Colocar en el mapa
}

//Imprime el tablero actualizado
void printBoard(BoardCell** board, int rows, int cols) {
    cout << "=== TABLERO DE JUEGO ===" << endl;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            switch (board[i][j]) {
            case BoardCell::WALL:   cout << " # "; break;
            case BoardCell::EMPTY:  cout << " . "; break;
            case BoardCell::SPIKE:  cout << " ^ "; break;
            case BoardCell::GEM:    cout << " * "; break;
            case BoardCell::PLAYER: cout << " P "; break;
            }
        }
        cout << endl;
    }
    cout << "========================" << endl;
}

//Destruye el tablero (Sin cambios)
void destroyBoard(BoardCell**& board, int rows) {
    if (board != nullptr) {
        for (int i = 0; i < rows; ++i) {
            delete[] board[i];
        }
        delete[] board;
        board = nullptr;
    }
}

// Comprueba si el movimiento es v¨¢lido
bool checkMovement(const Position& pos, PlayerMovement move, BoardCell** board, int rows, int cols) {
    int nextRow = pos.row;
    int nextCol = pos.col;

    if (move == PlayerMovement::UP) nextRow--;
    else if (move == PlayerMovement::DOWN) nextRow++;
    else if (move == PlayerMovement::LEFT) nextCol--;
    else if (move == PlayerMovement::RIGHT) nextCol++;

    // Evitar salir del mapa o chocar con muros
    if (nextRow < 0 || nextRow >= rows || nextCol < 0 || nextCol >= cols) return false;
    if (board[nextRow][nextCol] == BoardCell::WALL) return false;

    return true;
}

// Mueve al jugador
void movePlayer(Player& player, PlayerMovement move, BoardCell** board) {
    //Vaciar la casilla actual
    board[player.pos.row][player.pos.col] = BoardCell::EMPTY;

    if (move == PlayerMovement::UP) player.pos.row--;
    else if (move == PlayerMovement::DOWN) player.pos.row++;
    else if (move == PlayerMovement::LEFT) player.pos.col--;
    else if (move == PlayerMovement::RIGHT) player.pos.col++;

    //Dibujar al jugador en la nueva casilla
    board[player.pos.row][player.pos.col] = BoardCell::PLAYER;
}

// Suma 1 a la puntuaci¨®n del jugador
void addScore(Player& player) {
    player.score += 1;
}

// Verifica si hay una gema en la siguiente casilla
bool existGem(const Position& playerPos, PlayerMovement move, BoardCell** board) {
    int r = playerPos.row;
    int c = playerPos.col;
    if (move == PlayerMovement::UP) r--;
    else if (move == PlayerMovement::DOWN) r++;
    else if (move == PlayerMovement::LEFT) c--;
    else if (move == PlayerMovement::RIGHT) c++;

    return board[r][c] == BoardCell::GEM;
}

// Condici¨®n de Game Over
bool gameOver(BoardCell** board, int rows, int cols, bool isSpikeStepped) {
    //Si pis¨® un pincho, pierde autom¨¢ticamente
    if (isSpikeStepped) {
        return true;
    }

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (board[i][j] == BoardCell::GEM) {
                return false;
            }
        }
    }

    //Si no hay gemas, gana el juego
    return true;
}