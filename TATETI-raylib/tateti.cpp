#include "raylib.h"
#include <array>

/**
 * @file tateti.cpp
 * @brief Tateti usando Raylib
 * @author Eugenio
 * @date 2025
 */

// ------------------------------------------------------------------
// Configuración de la pantalla
// ------------------------------------------------------------------

/** @brief Ancho de la ventana en píxeles */
const int screenWidth = 600;

/** @brief Alto de la ventana en píxeles */
const int screenHeight = 700;

/** @brief Tamaño de cada celda del tablero (3x3) */
const int cellSize = 200;

// ------------------------------------------------------------------
// Enumeraciones y variables globales
// ------------------------------------------------------------------

/**
 * @enum Player
 * @brief Representa el estado de cada celda del tablero
 */
enum Player { 
    NONE,       /**< Celda vacía */
    PLAYER_X,   /**< Jugador X (rojo) */
    PLAYER_O    /**< Jugador O (verde oscuro) */
};

/** @brief Tablero 3x3 usando array de C++ */
std::array<std::array<Player, 3>, 3> board{};

/** @brief Jugador actual que tiene el turno */
Player currentPlayer = PLAYER_X;

/** @brief Estado del juego (true si terminó) */
bool gameOver = false;

/** @brief Ganador del juego */
Player winner = NONE;

// ------------------------------------------------------------------
// Funciones
// ------------------------------------------------------------------

/**
 * @brief Reinicia el juego y el tablero
 */
void ResetGame() {
    for (auto &row : board) row.fill(NONE); /**< Vacía todas las celdas */
    currentPlayer = PLAYER_X;               /**< X empieza */
    winner = NONE;                          /**< No hay ganador */
    gameOver = false;                        /**< Juego activo */
}

/**
 * @brief Verifica si hay un ganador
 * @return Player ganador (PLAYER_X, PLAYER_O o NONE)
 */
Player CheckWinner() {
    // Revisar filas
    for (int i = 0; i < 3; i++)
        if (board[i][0] != NONE && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
    
    // Revisar columnas
    for (int j = 0; j < 3; j++)
        if (board[0][j] != NONE && board[0][j] == board[1][j] && board[1][j] == board[2][j])
            return board[0][j];
    
    // Revisar diagonales
    if (board[0][0] != NONE && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];

    if (board[0][2] != NONE && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return NONE;
}

/**
 * @brief Verifica si el tablero está lleno y no hay ganador
 * @return true si es empate
 */
bool CheckDraw() {
    for (auto &row : board)
        for (auto &cell : row)
            if (cell == NONE) return false; /**< Todavía hay celdas vacías */
    return true; /**< Tablero lleno y no hay ganador */
}

// ------------------------------------------------------------------
// Función principal
// ------------------------------------------------------------------

/**
 * @brief Función principal del juego
 * @return int código de salida
 */
int main() {
    // Inicializar la ventana de Raylib
    InitWindow(screenWidth, screenHeight, "Ta-Te-Ti");
    SetTargetFPS(60); /**< Limitar FPS a 60 */

    ResetGame(); /**< Inicializar tablero */

    // Bucle principal del juego
    while (!WindowShouldClose()) {
        // ----------------------------------------------------------
        // Entrada de usuario
        // ----------------------------------------------------------
        if (!gameOver && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 mousePos = GetMousePosition(); /**< Obtener posición del mouse */
            int row = mousePos.y / cellSize;      /**< Calcular fila */
            int col = mousePos.x / cellSize;      /**< Calcular columna */

            // Si la celda es válida y está vacía
            if (row < 3 && col < 3 && board[row][col] == NONE) {
                board[row][col] = currentPlayer; /**< Colocar ficha */
                winner = CheckWinner();          /**< Verificar ganador */
                
                if (winner != NONE || CheckDraw()) gameOver = true; /**< Fin del juego */
                else currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X; /**< Cambiar turno */
            }
        }

        // Reiniciar con la tecla R
        if (IsKeyPressed(KEY_R)) ResetGame();

        // ----------------------------------------------------------
        // Dibujar
        // ----------------------------------------------------------
        BeginDrawing();
        
        // Fondo madera con gradiente
        ClearBackground(BLACK);
        DrawRectangleGradientV(0,0,screenWidth,screenHeight,(Color){60,30,10,255}, (Color){30,15,5,255});

        // Grilla dorada con efecto glow
        for (int i=1;i<3;i++){
            DrawLineEx({0.0f,(float)i*cellSize},{(float)screenWidth,(float)i*cellSize},5,(Color){230,200,100,200});
            DrawLineEx({(float)i*cellSize,0.0f},{(float)i*cellSize,(float)screenHeight-100},5,(Color){230,200,100,200});
        }

        // Dibujar fichas
        for (int i=0;i<3;i++){
            for (int j=0;j<3;j++){
                int cx = j*cellSize+cellSize/2; /**< Centro X de la celda */
                int cy = i*cellSize+cellSize/2; /**< Centro Y de la celda */

                if (board[i][j]==PLAYER_X){ /**< Ficha roja */
                    DrawCircle(cx,cy,70,(Color){180,0,0,230});          /**< Cuerpo de ficha */
                    DrawCircleLines(cx,cy,72,(Color){255,215,0,255});  /**< Borde dorado */
                    DrawText("X",cx-30,cy-50,90,(Color){255,215,0,255}); /**< Letra X dorada */
                } else if (board[i][j]==PLAYER_O){ /**< Ficha verde oscuro */
                    DrawCircle(cx,cy,70,(Color){0,80,0,230});          /**< Cuerpo de ficha */
                    DrawCircleLines(cx,cy,72,(Color){150,200,150,255}); /**< Borde verde */
                    DrawText("O",cx-30,cy-50,90,(Color){255,215,0,255}); /**< Letra O dorada */
                }
            }
        }

        // Barra inferior tipo HUD
        DrawRectangle(0,600,screenWidth,100,(Color){0,0,0,180}); /**< Fondo semi-transparente */
        if (gameOver){
            if (winner==PLAYER_X) DrawText("¡Ganó el Rojo (X)!",160,620,40,RED);
            else if (winner==PLAYER_O) DrawText("¡Ganó el Verde (O)!",150,620,40,DARKGREEN);
            else DrawText("¡Empate!",220,620,40,GOLD);
            DrawText("Presiona R para reiniciar",180,660,20,WHITE);
        } else {
            if (currentPlayer==PLAYER_X) DrawText("Turno: Rojo (X)",180,630,40,RED);
            else DrawText("Turno: Verde (O)",180,630,40,DARKGREEN);
        }

        EndDrawing();
    }

    CloseWindow(); /**< Cierra la ventana y libera recursos */
    return 0;
}
