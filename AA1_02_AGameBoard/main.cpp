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
    // Inicializar la semilla de números aleatorios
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
    cout << "Puntuacion (Score): " << player.score << endl;

    while (isPlaying) {
        // Leer entrada del usuario
        char input = _getch();
        PlayerMovement move;

        //WASD
        if (input == 'w' || input == 'W') move = PlayerMovement::UP;
        else if (input == 's' || input == 'S') move = PlayerMovement::DOWN;
        else if (input == 'a' || input == 'A') move = PlayerMovement::LEFT;
        else if (input == 'd' || input == 'D') move = PlayerMovement::RIGHT;
        else if (input == 'q' || input == 'Q') break; // Q para salir
        else continue; // Ignorar otras teclas

        // Solo si el movimiento es válido (no es pared)
        if (checkMovement(player.pos, move, board, rows, cols)) {

            //Calcular la casilla destino
            int nr = player.pos.row;
            int nc = player.pos.col;
            if (move == PlayerMovement::UP) nr--;
            else if (move == PlayerMovement::DOWN) nr++;
            else if (move == PlayerMovement::LEFT) nc--;
            else if (move == PlayerMovement::RIGHT) nc++;

            // Comprobar si hay un pincho
            bool steppedOnSpike = (board[nr][nc] == BoardCell::SPIKE);

            // Comprobar si hay gema y sumar puntos
            if (existGem(player.pos, move, board)) {
                addScore(player);
            }

            movePlayer(player, move, board);

            //Renderizar (Draw)
            system("cls"); // Limpiar la consola
            printBoard(board, rows, cols); // Dibujar mapa
            cout << "Puntuacion (Score): " << player.score << endl; // Mostrar puntos 

            //Comprobar Game Over
            if (gameOver(board, rows, cols, steppedOnSpike)) {
                if (steppedOnSpike) {
                    cout << "\n>>> HAS PISADO UN PINCHO! GAME OVER <<<\n";
                }
                else {
                    cout << "\n>>> ¡HAS RECOGIDO TODAS LAS GEMAS! ¡GANASTE! <<<\n";
                }
                isPlaying = false;
            }
        }
    }
   

    destroyBoard(board, rows);
    return 0;
}
