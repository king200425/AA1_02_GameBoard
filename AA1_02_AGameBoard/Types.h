#pragma once

// Enumeraci¨®n para los movimientos
enum class PlayerMovement {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

// Elementos que pueden existir en el tablero
enum class BoardCell {
    EMPTY,
    WALL,
    SPIKE,
    GEM,
    PLAYER
};

// Estructura para coordenadas de fila y columna
struct Position {
    int row = 0;
    int col = 0;
};

// Estructura avanzada para el jugador
struct Player {
    Position pos;      // Posici¨®n actual
    int score = 0;     // Puntuaci¨®n actual
};