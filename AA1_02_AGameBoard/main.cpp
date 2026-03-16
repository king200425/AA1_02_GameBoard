#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include "Types.h"
#include "GameBoard.h"

using std::cout;
using std::endl;

int main() {
    std::srand(static_cast<unsigned>(time(nullptr)));
    // Inicializar la semilla de números aleatorios
    std::srand(static_cast<unsigned>(time(nullptr)));
    std::ifstream file("config.txt");
    
    // 2. Comprobar si hay error al abrir
    if (!file.is_open()) {
        cout << "Error: No se pudo abrir config.txt\n";
        return 1; // Devolver 1 significa que el programa falló
    }

    // 3. Leer filas y columnas / 读取行数和列数
    int rows = 0;
    int cols = 0;
    file >> rows >> cols;
    file.close();

    //Probar
    BoardCell** board = nullptr;
    Player player;

    initializeBoard(board, rows, cols, player);   // Poner mapa
	printBoard(board, rows, cols);                //Dibujar mapa
    destroyBoard(board, rows);                    //Quitar mapa

}