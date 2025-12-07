#include <iostream>
#include <conio.h>  
#include <windows.h> 
#include <ctime>     
#include <string>

using namespace std;


const int ANCHO = 40;
const int ALTO = 20;
const int MAX_LONGITUD = 100; 
const int MAX_JUGADORES = 50; 


bool finJuego;
int x, y; 
int frutaX, frutaY;
int puntaje;
int cuerpoX[MAX_LONGITUD]; 
int cuerpoY[MAX_LONGITUD]; 
int nCola; 
enum eDireccion { PARAR = 0, IZQUIERDA, DERECHA, ARRIBA, ABAJO };
eDireccion dir;
int nivelActual = 1;

// Variables para obstáculos 
int mapa[ALTO][ANCHO]; 

// Variables para guardar ganadores
string ganadores[MAX_JUGADORES];
int totalGanadores = 0;
string nombreJugadorActual;



// Función para mover el cursor en la consola 
void gotoxy(int x, int y) {
    HANDLE hCon;
    hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD dwPos;
    dwPos.X = x;
    dwPos.Y = y;
    SetConsoleCursorPosition(hCon, dwPos);
}

// Función para cambiar color del texto
void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}


void ocultarCursor() {
    HANDLE hCon;
    hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cci;
    cci.dwSize = 2;
    cci.bVisible = FALSE;
    SetConsoleCursorInfo(hCon, &cci);
}

//  LÓGICA DEL JUEGO 

void generarFruta() {
    bool posicionValida = false;
    while (!posicionValida) {
        frutaX = rand() % (ANCHO - 2) + 1; 
        frutaY = rand() % (ALTO - 2) + 1;
        
        if (mapa[frutaY][frutaX] == 0) {
            posicionValida = true;
            // Verificar que no caiga en el cuerpo de la serpiente
            for (int k = 0; k < nCola; k++) {
                if (cuerpoX[k] == frutaX && cuerpoY[k] == frutaY) {
                    posicionValida = false;
                    break;
                }
            }
        }
    }
}

void generarObstaculos(int cantidad) {
    for(int i=0; i<ALTO; i++) {
        for(int j=0; j<ANCHO; j++) {
            mapa[i][j] = 0;
        }
    }

    // Colocar obstáculos aleatorios
    int colocados = 0;
    while (colocados < cantidad) {
        int obsX = rand() % (ANCHO - 2) + 1;
        int obsY = rand() % (ALTO - 2) + 1;

        // No poner obstáculo en el centro (donde empieza la snake)
        if (obsX == ANCHO / 2 && obsY == ALTO / 2) continue;

        if (mapa[obsY][obsX] == 0) {
            mapa[obsY][obsX] = 1;
            colocados++;
        }
    }
}

void Setup() {
    finJuego = false;
    dir = PARAR; 
    x = ANCHO / 2;
    y = ALTO / 2;
    nCola = 0; 
    puntaje = 0; // Frutas comidas en este nivel
    
    // Generar obstáculos según nivel
    int numObstaculos = (nivelActual - 1) * 5; 
    generarObstaculos(numObstaculos);
    
    generarFruta();
}

void Draw() {
    gotoxy(0, 0); // Dibujar desde el inicio sin limpiar pantalla completa (evita parpadeo)
    
    color(15); 
    for (int i = 0; i < ANCHO + 2; i++) cout << "#";
    cout << endl;

    for (int i = 0; i < ALTO; i++) {
        for (int j = 0; j < ANCHO; j++) {
            if (j == 0) cout << "#"; 

            if (i == y && j == x) {
                color(10); 
                cout << "O";
                color(15);
            }
            else if (i == frutaY && j == frutaX) {
                color(12); 
                cout << "F";
                color(15);
            }
            else {
                bool print = false;
                
                // Dibujar obstáculos
                if (mapa[i][j] == 1) {
                    color(8); 
                    cout << "X"; 
                    color(15);
                    print = true;
                }

                // Dibujar cola
                if (!print) {
                    for (int k = 0; k < nCola; k++) {
                        if (cuerpoX[k] == j && cuerpoY[k] == i) {
                            cout << "o";
                            print = true;
                        }
                    }
                }
                
                if (!print) cout << " ";
            }

            if (j == ANCHO - 1) cout << "#"; 
        }
        cout << endl;
    }


    for (int i = 0; i < ANCHO + 2; i++) cout << "#";
    cout << endl;


    cout << "Nivel: " << nivelActual << " | Meta: " << puntaje << "/5" << endl;
    cout << "Jugador: " << nombreJugadorActual << endl;
}

void Input() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a': if(dir != DERECHA) dir = IZQUIERDA; break;
        case 'd': if(dir != IZQUIERDA) dir = DERECHA; break;
        case 'w': if(dir != ABAJO) dir = ARRIBA; break;
        case 's': if(dir != ARRIBA) dir = ABAJO; break;
        case 'x': finJuego = true; break; // Salir de emergencia
        }
    }
}

void Logic() {
    int prevX = cuerpoX[0];
    int prevY = cuerpoY[0];
    int prev2X, prev2Y;
    cuerpoX[0] = x;
    cuerpoY[0] = y;

    for (int i = 1; i < nCola; i++) {
        prev2X = cuerpoX[i];
        prev2Y = cuerpoY[i];
        cuerpoX[i] = prevX;
        cuerpoY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
    case IZQUIERDA: x--; break;
    case DERECHA: x++; break;
    case ARRIBA: y--; break;
    case ABAJO: y++; break;
    default: break;
    }

    // Colisión con bordes 
    if (x >= ANCHO || x < 0 || y >= ALTO || y < 0) {
        finJuego = true;
    }

    // Colisión con obstáculos internos
    if (mapa[y][x] == 1) {
        finJuego = true;
    }

    // Colisión con propia cola
    for (int i = 0; i < nCola; i++) {
        if (cuerpoX[i] == x && cuerpoY[i] == y)
            finJuego = true;
    }

    // Comer fruta
    if (x == frutaX && y == frutaY) {
        puntaje++;
        nCola++; 
        generarFruta();
    }
}

//  ANIMACIONES Y MENSAJES 

void animacionPerder() {
    system("cls");
    
    for(int i = 0; i < 4; i++) {
        system("cls");
        gotoxy(ANCHO/2 - 5, ALTO/2);
        
        if (i % 2 == 0) color(12); 
        else color(15); 

        if (i < 2) 
            cout << "YOU LOSE!";
        else 
            cout << "  YOU LOSE!  "; 

        Sleep(500);
    }
    color(15); 
    system("cls");
}

void animacionNivelSuperado() {
    system("cls");

    for(int i = 0; i < 6; i++) { 
        system("cls");
        gotoxy(ANCHO/2 - 5, ALTO/2);
        
        if (i % 2 == 0) color(10); 
        else color(15); 
        
        cout << "NIVEL " << nivelActual;
        
        Sleep(500);
    }
    color(15);
    system("cls");
}

//  ORDENAMIENTO DE GANADORES 

void ordenarAlfabetico() {
    for (int i = 0; i < totalGanadores - 1; i++) {
        for (int j = 0; j < totalGanadores - i - 1; j++) {
            if (ganadores[j] > ganadores[j + 1]) {
                string temp = ganadores[j];
                ganadores[j] = ganadores[j + 1];
                ganadores[j + 1] = temp;
            }
        }
    }
}

void ordenarPorLongitud() {
    for (int i = 0; i < totalGanadores - 1; i++) {
        for (int j = 0; j < totalGanadores - i - 1; j++) {
            if (ganadores[j].length() < ganadores[j + 1].length()) {
                string temp = ganadores[j];
                ganadores[j] = ganadores[j + 1];
                ganadores[j + 1] = temp;
            }
        }
    }
}

void mostrarGanadores() {
    system("cls");
    if (totalGanadores == 0) {
        cout << "Aun no hay ganadores registrados." << endl;
        system("pause");
        return;
    }

    cout << " GANADORES (Orden Alfabetico) " << endl;
    ordenarAlfabetico();
    for (int i = 0; i < totalGanadores; i++) {
        cout << i + 1 << ". " << ganadores[i] << endl;
    }
    cout << endl;

    cout << " GANADORES (Por Longitud de Nombre) " << endl;
    ordenarPorLongitud();
    for (int i = 0; i < totalGanadores; i++) {
        cout << i + 1 << ". " << ganadores[i] << " (" << ganadores[i].length() << " letras)" << endl;
    }
    
    cout << endl;
    system("pause");
}


int main() {
    ocultarCursor();
    srand(time(0));
    char opcionMenu;

    do {
        system("cls");
        cout << " SNAKE GAME  " << endl;
        cout << "1. Jugar" << endl;
        cout << "2. Ver Ganadores" << endl;
        cout << "3. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcionMenu;

        if (opcionMenu == '1') {
            cout << "Introduce tu nombre: ";
            cin >> nombreJugadorActual;

            bool juegoGanadoTotal = true; 
            nivelActual = 1;

            while (nivelActual <= 5) {
                Setup();
                
                int velocidad = 120 - (nivelActual * 20);
                if (velocidad < 10) velocidad = 10;

                while (!finJuego) {
                    Draw();
                    Input();
                    Logic();
                    Sleep(velocidad);

                    if (puntaje >= 5) {
                       
                        break;
                    }
                }

                if (finJuego) {
                    animacionPerder();
                    juegoGanadoTotal = false;
                    break; 
                } else {
                    
                    if (nivelActual < 5) {
                        animacionNivelSuperado();
                        nivelActual++;
                    } else {
                        
                        break; 
                    }
                }
            }

            if (juegoGanadoTotal) {
                system("cls");
                cout << "\n\n\t!!! YOU WIN !!!\n\n";
                Sleep(2000);
                
                
                if (totalGanadores < MAX_JUGADORES) {
                    ganadores[totalGanadores] = nombreJugadorActual;
                    totalGanadores++;
                }
            }
        }
        else if (opcionMenu == '2') {
            mostrarGanadores();
        }

    } while (opcionMenu != '3');

    return 0;
}
