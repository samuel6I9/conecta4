#include <iostream>
#include "raylib.h"
using namespace std;
enum Pantalla
{
    MENU,
    JUEGO,
    INSTRUCCIONES,
    CONFIGURACION,
    FIN_PARTIDA
};

class Tablero 
{
    private:
        int m[12][12] = {};
        int filas = 6;
        int columnas = 7;

        bool buscadorSecuencia(int f, int c, int jugador, int faltan, int diferf, int diferc)
        {
            if (faltan == 0)
            {
                return true;
            }

            if (f < 0 || f >= filas || c < 0 || c >= columnas)
            {
                return false;
            }

            if (m[f][c] != jugador)
            {
                return false;
            }

            return buscadorSecuencia(f + diferf, c + diferc, jugador, faltan - 1, diferf, diferc);
        }
    public:
        void imprimir() 
        {
            for (int f = 0; f < filas; f++) 
            {
                for (int c = 0; c < columnas; c++) 
                {
                    cout << m[f][c] << " ";
                }
                cout << endl;
            }
        }
        void elegirTamano()
        {
            int nuevasFilas, nuevasColumnas;

            cout << "Ingresa filas y columnas (de 4 a 12): ";
            cin >> nuevasFilas >> nuevasColumnas;
            
            if (nuevasFilas >= 4 and nuevasFilas <= 12 and nuevasColumnas >= 4 and nuevasColumnas <= 12)
            {
                filas = nuevasFilas;
                columnas = nuevasColumnas;
            }   
        }
        bool colocarFicha(int columna, int jugador)
        {
            if (columna < 1 || columna > columnas)
            {
                return false;
            }

            int c = columna - 1;

            for (int f = filas - 1; f >= 0; f--)
            {
                if (m[f][c] == 0)
                {
                    m[f][c] = jugador;
                    return true;
                }
            }

            return false;
        }
        bool gano(int jugador)
        {
            for (int f = 0; f < filas; f++)
            {
                for (int c = 0; c < columnas; c++)
                {
                    if (buscadorSecuencia(f, c, jugador, 4, 0, 1) or //horizontal derecha
                        buscadorSecuencia(f, c, jugador, 4, 1, 0) or //vertical abajo
                        buscadorSecuencia(f, c, jugador, 4, 1, 1) or //diagonal abajo derecha
                        buscadorSecuencia(f, c, jugador, 4, 1, -1))  //diagonal abajo izquierda 
                    {
                        return true;
                    }
                }
            }

            return false;
        }
        bool estaLleno()
        {
            for (int c = 0; c < columnas; c++)
            {
                if (m[0][c] == 0)
                {
                    return false;
                }
            }

            return true;
        }
        //
        void iniciarPartida(int nuevasFilas, int nuevasColumnas)
        {
            filas = nuevasFilas;
            columnas = nuevasColumnas;

            for (int f = 0; f < filas; f++)
            {
                for (int c = 0; c < columnas; c++)
                {
                    m[f][c] = 0;
                }
            }
        }

        int obtenerCasilla(int f, int c)
        {
            return m[f][c];
        }
};

int main()
{
    InitWindow(800, 500, "Conecta 4");
    SetTargetFPS(60);

    Tablero tablero;
    int turno = 1;

    int ganador = 0;
    int victoriasJugador1 = 0;
    int victoriasJugador2 = 0;

    const int tableroX = 260;
    const int tableroY = 110;
    const int ladoCasilla = 28;

    Pantalla pantallaActual = MENU;
    Rectangle botonJugar = {50, 120, 180, 50};
    Rectangle botonComoJugar = {50, 185, 180, 50};
    Rectangle botonVolver = {50, 120, 180, 50};
    Rectangle botonReiniciar = {50, 250, 180, 50};
    Rectangle botonSalir = {50, 315, 180, 50};

    int filasElegidas = 6;
    int columnasElegidas = 7;

    Rectangle botonTamano = {50, 250, 260, 50};

    Rectangle botonMenosFilas = {235, 200, 45, 45};
    Rectangle botonMasFilas = {345, 200, 45, 45};

    Rectangle botonMenosColumnas = {235, 270, 45, 45};
    Rectangle botonMasColumnas = {345, 270, 45, 45};

    Rectangle botonVolverAJugar = {270, 250, 260, 50};
    Rectangle botonMenuPrincipal = {270, 315, 260, 50};

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        Rectangle areaTablero = {
            float(tableroX),
            float(tableroY),
            float(columnasElegidas * ladoCasilla),
            float(filasElegidas * ladoCasilla)
        };



        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if ((pantallaActual == MENU && CheckCollisionPointRec(mouse, botonJugar)) ||
            (pantallaActual == JUEGO && CheckCollisionPointRec(mouse, botonReiniciar)) ||
            (pantallaActual == FIN_PARTIDA && CheckCollisionPointRec(mouse, botonVolverAJugar)))
            {
                tablero.iniciarPartida(filasElegidas, columnasElegidas);
                
                ganador = 0;
                turno = 1;

                pantallaActual = JUEGO;
            }
            else if (pantallaActual == MENU && CheckCollisionPointRec(mouse, botonComoJugar))
            {
                pantallaActual = INSTRUCCIONES;
            }
            else if (pantallaActual == MENU && CheckCollisionPointRec(mouse, botonTamano))
            {
                pantallaActual = CONFIGURACION;
            }
            else if (pantallaActual == JUEGO &&
            CheckCollisionPointRec(mouse, areaTablero))
            {
                int xDentro = int(mouse.x - tableroX);
                int columna = xDentro / ladoCasilla + 1;

                if (tablero.colocarFicha(columna, turno))
                {
                    if (tablero.gano(turno))
                    {
                        ganador = turno;

                        if (ganador == 1)
                        {
                            victoriasJugador1++;
                        }
                        else
                        {
                            victoriasJugador2++;
                        }

                        pantallaActual = FIN_PARTIDA;
                    }
                    else if (tablero.estaLleno())//empate
                    {
                        ganador = 0;
                        pantallaActual = FIN_PARTIDA;
                    }
                    else if (turno == 1)
                    {
                        turno = 2;
                    }
                    else
                    {
                        turno = 1;
                    }
                }
            }
            else if ((pantallaActual == JUEGO ||
            pantallaActual == INSTRUCCIONES ||
            pantallaActual == CONFIGURACION) &&
            CheckCollisionPointRec(mouse, botonVolver))
            {
                pantallaActual = MENU;
                victoriasJugador1=0;
                victoriasJugador2=0;
            }
            else if (pantallaActual == FIN_PARTIDA &&
            CheckCollisionPointRec(mouse, botonMenuPrincipal))
            {
                pantallaActual = MENU;
                victoriasJugador1=0;
                victoriasJugador2=0;
            }
            else if (pantallaActual == CONFIGURACION)
            {
                if (CheckCollisionPointRec(mouse, botonMenosFilas) && filasElegidas > 4)
                {
                    filasElegidas--;
                }
                else if (CheckCollisionPointRec(mouse, botonMasFilas) && filasElegidas < 12)
                {
                    filasElegidas++;
                }
                else if (CheckCollisionPointRec(mouse, botonMenosColumnas) && columnasElegidas > 4)
                {
                    columnasElegidas--;
                }
                else if (CheckCollisionPointRec(mouse, botonMasColumnas) && columnasElegidas < 12)
                {
                    columnasElegidas++;
                }
            }
            else if (pantallaActual == MENU && CheckCollisionPointRec(mouse, botonSalir))
            {
                break;
            }
        }



        BeginDrawing();
        ClearBackground(GRAY);
        if (pantallaActual == MENU)
        {
            DrawText("Conecta 4", 50, 40, 40, DARKBLUE);
            
            DrawRectangleRec(botonJugar, DARKBLUE);
            DrawText("Jugar", 65, 133, 24, RAYWHITE);

            DrawRectangleRec(botonComoJugar, DARKBLUE);
            DrawText("Como jugar", 65, 198, 24, RAYWHITE);

            DrawRectangleRec(botonTamano, DARKBLUE);
            DrawText("Tamano del tablero", 65, 263, 24, RAYWHITE);

            DrawRectangleRec(botonSalir, DARKBLUE);
            DrawText("Salir", 65, 328, 24, RAYWHITE);
        }
        else if (pantallaActual == JUEGO)
        {
            DrawText("Partida", 50, 40, 40, DARKBLUE);
            DrawRectangleRec(botonVolver, DARKBLUE);
            DrawText("Volver", 65, 133, 24, RAYWHITE);
            DrawRectangleRec(botonReiniciar, DARKBLUE);
            DrawText("Reiniciar", 65, 263, 24, RAYWHITE);
            DrawText(TextFormat("Jugador 1: %d", victoriasJugador1), 50, 320, 20, RED);
            DrawText(TextFormat("Jugador 2: %d", victoriasJugador2), 50, 350, 20, BLUE);
            Color colorTurno = (turno == 1) ? RED : BLUE;
            DrawText(TextFormat("Turno del jugador %d", turno), 50, 200, 18, colorTurno);
        
            DrawRectangleRec(areaTablero, GOLD);

            for (int f = 0; f < filasElegidas; f++)
            {
                for (int c = 0; c < columnasElegidas; c++)
                {
                    int centroX = tableroX + c * ladoCasilla + ladoCasilla / 2;
                    int centroY = tableroY + f * ladoCasilla + ladoCasilla / 2;

                    int ficha = tablero.obtenerCasilla(f, c);
                    Color colorFicha = DARKBLUE;

                    if (ficha == 1)
                    {
                        colorFicha = RED;
                    }
                    else if (ficha == 2)
                    {
                        colorFicha = BLUE;
                    }

                    DrawCircle(centroX, centroY, 10, colorFicha);
                }
            }
        }
        else if (pantallaActual == INSTRUCCIONES)
        {
            DrawText("Como jugar", 50, 40, 40, DARKBLUE);
            DrawRectangleRec(botonVolver, DARKBLUE);
            DrawText("Volver", 65, 133, 24, RAYWHITE);

            DrawText("1. Haz clic en una columna para soltar tu ficha.", 50, 205, 20, DARKBLUE);
            DrawText("2. Los dos jugadores se alternan.", 50, 240, 20, DARKBLUE);
            DrawText("3. Conecta cuatro fichas en linea para ganar.", 50, 275, 20, DARKBLUE);
            DrawText("4. Si el tablero se llena sin ganador, hay empate.", 50, 310, 20, DARKBLUE);
        }
        else if (pantallaActual == CONFIGURACION)
        {
            DrawText("Tamano del tablero", 50, 40, 40, DARKBLUE);

            DrawRectangleRec(botonVolver, DARKBLUE);
            DrawText("Volver", 65, 133, 24, RAYWHITE);

            DrawText("Filas", 50, 210, 24, DARKBLUE);
            DrawRectangleRec(botonMenosFilas, DARKBLUE);
            DrawText("-", 250, 210, 24, RAYWHITE);
            DrawText(TextFormat("%d", filasElegidas), 300, 210, 24, DARKBLUE);
            DrawRectangleRec(botonMasFilas, DARKBLUE);
            DrawText("+", 360, 210, 24, RAYWHITE);

            DrawText("Columnas", 50, 280, 24, DARKBLUE);
            DrawRectangleRec(botonMenosColumnas, DARKBLUE);
            DrawText("-", 250, 280, 24, RAYWHITE);
            DrawText(TextFormat("%d", columnasElegidas), 300, 280, 24, DARKBLUE);
            DrawRectangleRec(botonMasColumnas, DARKBLUE);
            DrawText("+", 360, 280, 24, RAYWHITE);
        }
        else if (pantallaActual == FIN_PARTIDA)
        {
            if (ganador == 0)
            {
                DrawText("Empate", 340, 130, 36, DARKBLUE);
            }
            else
            {
                Color colorGanador = (ganador == 1) ? RED : BLUE;
                DrawText(TextFormat("Gana el jugador %d", ganador), 240, 130, 36, colorGanador);
            }

            DrawRectangleRec(botonVolverAJugar, DARKBLUE);
            DrawText("Volver a jugar", 315, 263, 24, RAYWHITE);

            DrawRectangleRec(botonMenuPrincipal, DARKBLUE);
            DrawText("Menu principal", 315, 328, 24, RAYWHITE);
        }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}



