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

void dibujarBotonMenu(Rectangle boton, const char* texto, Color fondo)
{
    const int tamanoLetra = 22;
    int anchoTexto = MeasureText(texto, tamanoLetra);
    int textoX = int(boton.x + (boton.width - anchoTexto) / 2);
    int textoY = int(boton.y + (boton.height - tamanoLetra) / 2);

    DrawRectangleRounded(boton, 0.30f, 8, fondo);
    DrawText(texto, textoX, textoY, tamanoLetra, RAYWHITE);
}

int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1000, 700, "Conecta 4");
    SetTargetFPS(60);

    Tablero tablero;
    int turno = 1;

    int ganador = 0;
    int victoriasJugador1 = 0;
    int victoriasJugador2 = 0;

    const int tableroY = 135;

    Pantalla pantallaActual = MENU;
    Rectangle botonJugar = {240, 175, 320, 46};
    Rectangle botonComoJugar = {240, 287, 320, 46};
    Rectangle botonVolver = {50, 120, 180, 50};
    Rectangle botonReiniciar = {230, 440, 160, 42};
    Rectangle botonSalir = {240, 343, 320, 46};

    int filasElegidas = 6;
    int columnasElegidas = 7;

    Rectangle botonTamano = {240, 231, 320, 46};

    Rectangle botonMenosFilas = {245, 170, 46, 46};
    Rectangle botonMasFilas = {509, 170, 46, 46};

    Rectangle botonMenosColumnas = {245, 260, 46, 46};
    Rectangle botonMasColumnas = {509, 260, 46, 46};

    Rectangle botonVolverAJugar = {240, 282, 320, 46};
    Rectangle botonMenuPrincipal = {240, 344, 320, 46};
    Rectangle botonMenuPartida = {410, 440, 160, 42};
    const Color grisBoton = {37, 50, 70, 255};
    
    while (!WindowShouldClose())
    {
        if (IsKeyPressed(KEY_F11))
        {
            ToggleBorderlessWindowed();
        }

        int anchoVentana = GetScreenWidth();
        int altoVentana = GetScreenHeight();

        float escalaX = anchoVentana / 800.0f;
        float escalaY = altoVentana / 500.0f;

        Camera2D vista = {};
        vista.zoom = (escalaX < escalaY) ? escalaX : escalaY;
        vista.offset = {
            (anchoVentana - 800 * vista.zoom) / 2.0f,
            (altoVentana - 500 * vista.zoom) / 2.0f
        };

        Vector2 mouse = GetScreenToWorld2D(GetMousePosition(), vista);

        int ladoCasilla = 290 / filasElegidas;

        if (ladoCasilla > 46)
        {
            ladoCasilla = 46;
        }

        int anchoTablero = columnasElegidas * ladoCasilla;
        int tableroX = (800 - anchoTablero) / 2;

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
            else if ((pantallaActual == JUEGO &&
            CheckCollisionPointRec(mouse, botonMenuPartida)) ||
            ((pantallaActual == INSTRUCCIONES || pantallaActual == CONFIGURACION) &&
            CheckCollisionPointRec(mouse, botonVolver)))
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
        ClearBackground(Color{17, 24, 39, 255});
        BeginMode2D(vista);
        if (pantallaActual == MENU)
        {
            const Color rojoFicha = {239, 68, 68, 255};
            const Color azulFicha = {59, 130, 246, 255};
            const Color azulBoton = {37, 99, 235, 255};

            DrawCircle(325, 65, 18, rojoFicha);
            DrawCircle(375, 65, 18, azulFicha);
            DrawCircle(425, 65, 18, rojoFicha);
            DrawCircle(475, 65, 18, azulFicha);

            const char* titulo = "CONECTA 4";
            int anchoTitulo = MeasureText(titulo, 48);
            DrawText(titulo, (800 - anchoTitulo) / 2, 100, 48, RAYWHITE);

            dibujarBotonMenu(botonJugar, "Iniciar partida", azulBoton);
            dibujarBotonMenu(botonTamano, "Configuracion", grisBoton);
            dibujarBotonMenu(botonComoJugar, "Como jugar", grisBoton);
            dibujarBotonMenu(botonSalir, "Salir", grisBoton);
        }
        else if (pantallaActual == JUEGO)
        {
            DrawText("Partida", (800 - MeasureText("Partida", 32)) / 2,
            24, 32, RAYWHITE);

            DrawText(TextFormat("Jugador 1: %d", victoriasJugador1),
                    50, 72, 20, RED);

            const char* marcadorAzul = TextFormat("Jugador 2: %d", victoriasJugador2);
            DrawText(marcadorAzul, 750 - MeasureText(marcadorAzul, 20),
                    72, 20, SKYBLUE);

            const char* textoTurno = TextFormat("Turno del jugador %d", turno);
            Color colorTurno = (turno == 1) ? RED : SKYBLUE;
            DrawText(textoTurno, (800 - MeasureText(textoTurno, 22)) / 2,
                    102, 22, colorTurno);

            DrawRectangleRounded(areaTablero, 0.08f, 8, GOLD);
            dibujarBotonMenu(botonReiniciar, "Reiniciar", grisBoton);
            dibujarBotonMenu(botonMenuPartida, "Menu", grisBoton);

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
                        colorFicha = SKYBLUE;
                    }

                    DrawCircle(centroX, centroY, ladoCasilla * 0.36f, colorFicha);
                }
            }
        }
        else if (pantallaActual == INSTRUCCIONES)
        {
            const char* titulo = "Como jugar";
            int anchoTitulo = MeasureText(titulo, 36);
            DrawText(titulo, (800 - anchoTitulo) / 2, 50, 36, RAYWHITE);

            dibujarBotonMenu(botonVolver, "Volver", grisBoton);

            DrawText("1. Haz clic en una columna para soltar tu ficha.", 50, 205, 20, RAYWHITE);
            DrawText("2. Los dos jugadores se alternan.", 50, 240, 20, RAYWHITE);
            DrawText("3. Conecta cuatro fichas en horizontal, vertical o diagonal.", 50, 275, 20, RAYWHITE);
            DrawText("4. Si el tablero se llena sin ganador, hay empate.", 50, 310, 20, RAYWHITE);
        }
        else if (pantallaActual == CONFIGURACION)
        {
            const char* titulo = "Configuracion";
            int anchoTitulo = MeasureText(titulo, 36);
            DrawText(titulo, (800 - anchoTitulo) / 2, 50, 36, RAYWHITE);

            dibujarBotonMenu(botonVolver, "Volver", grisBoton);

            DrawText("Filas", 240, 140, 22, RAYWHITE);
            DrawRectangleRounded({240, 170, 320, 46}, 0.30f, 8, grisBoton);
            dibujarBotonMenu(botonMenosFilas, "-", BLUE);
            dibujarBotonMenu(botonMasFilas, "+", BLUE);

            const char* textoFilas = TextFormat("%d", filasElegidas);
            DrawText(textoFilas, (800 - MeasureText(textoFilas, 24)) / 2,
                    181, 24, RAYWHITE);

            DrawText("Columnas", 240, 230, 22, RAYWHITE);
            DrawRectangleRounded({240, 260, 320, 46}, 0.30f, 8, grisBoton);
            dibujarBotonMenu(botonMenosColumnas, "-", BLUE);
            dibujarBotonMenu(botonMasColumnas, "+", BLUE);

            const char* textoColumnas = TextFormat("%d", columnasElegidas);
            DrawText(textoColumnas, (800 - MeasureText(textoColumnas, 24)) / 2,
                    271, 24, RAYWHITE);
        }
        else if (pantallaActual == FIN_PARTIDA)
        {
            const char* resultado = "Empate";
            Color colorResultado = RAYWHITE;

            if (ganador != 0)
            {
                resultado = TextFormat("Gana el jugador %d", ganador);
                colorResultado = (ganador == 1) ? RED : SKYBLUE;

                DrawCircleLines(380, 62, 12, GOLD);
                DrawCircleLines(420, 62, 12, GOLD);
                DrawRectangleRounded({380, 48, 40, 34}, 0.35f, 8, GOLD);
                DrawRectangle(397, 82, 6, 12, GOLD);
                DrawRectangle(385, 94, 30, 5, GOLD);

                for (int i = 0; i < 4; i++)
                {
                    int fichaX = 316 + i * 56;
                    DrawCircle(fichaX, 190, 23, GOLD);
                    DrawCircle(fichaX, 190, 19, colorResultado);
                }

                const char* detalle = "4 fichas consecutivas";
                DrawText(detalle, (800 - MeasureText(detalle, 20)) / 2,
                        230, 20, RAYWHITE);
            }

            DrawText(resultado, (800 - MeasureText(resultado, 36)) / 2,
                    116, 36, colorResultado);

            const Color azulBoton = {37, 99, 235, 255};
            dibujarBotonMenu(botonVolverAJugar, "Volver a jugar", azulBoton);
            dibujarBotonMenu(botonMenuPrincipal, "Menu principal", grisBoton);
        }
        EndMode2D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}



