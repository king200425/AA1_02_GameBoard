#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include "Types.h"
#include "GameBoard.h"

using std::cout;
using std::endl;

int main() {
    // Inicializar la semilla de n¨²meros aleatorios
    std::srand(static_cast<unsigned>(time(nullptr)));

    std::ifstream file("config.txt");
    if (!file.is_open()) {
        cout << "Error: No se pudo abrir config.txt\n";
        return 1;
    }

    int rows = 0;
    int cols = 0;
    file >> rows >> cols;
    file.close();

    BoardCell** board = nullptr;
    Player player;

    initializeBoard(board, rows, cols, player);   // Poner mapa
    printBoard(board, rows, cols);                // Dibujar mapa inicial

    bool isPlaying = true;
    while (isPlaying) {
        //Leer entrada del usuario
        char input = _getch();
        PlayerMovement move;

        //Mapear teclas a movimientos
        if (input == 'w' || input == 'W') move = PlayerMovement::UP;
        else if (input == 's' || input == 'S') move = PlayerMovement::DOWN;
        else if (input == 'a' || input == 'A') move = PlayerMovement::LEFT;
        else if (input == 'd' || input == 'D') move = PlayerMovement::RIGHT;
        else if (input == 'q' || input == 'Q') break;
        else continue;

        //Si el movimiento es v¨¢lido (no hay pared)
        if (checkMovement(player.pos, move, board, rows, cols)) {
            movePlayer(player, move, board); // Mover al jugador

            system("cls");
            printBoard(board, rows, cols);
        }
    }

    destroyBoard(board, rows); // Quitar mapa al salir
    return 0;
}