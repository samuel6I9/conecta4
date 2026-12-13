#include <iostream>
using namespace std;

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
};

int main() 
{
    Tablero tablero;
    
    tablero.elegirTamano();

    const int jugador1 = 1;
    const int jugador2 = 2;
    int turno = jugador1;
    int columna;

    tablero.imprimir(); 

    
    while (true)
    {
        cout << "Jugador " << turno << ", elige columna (0 para salir): ";
        cin >> columna;

        if (columna == 0)
        {
            break;
        }

        if (tablero.colocarFicha(columna, turno))
        {
            tablero.imprimir();

            if (tablero.gano(turno))
            {
                cout << "Gano el jugador " << turno << endl;
                break;
            }

            if (tablero.estaLleno())
            {
                cout << "Empate. El tablero esta lleno. "<<endl;
                break;
            }

            if (turno == jugador1)
            {
                turno = jugador2;
            }
            else
            {
                turno = jugador1;
            }
        }
        else
        {
            cout << "Columna invalida o llena. Intenta otra vez.\n";
        }
    } 



    return 0;
}