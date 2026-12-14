// La misma logica del juego, sin terminal, para correrla con sanitizers.
#include <atomic>
#include <iostream>
#include <string>
#include <thread>

#include "cola_de_comandos.h"
#include "juego.h"
#include "oleadas.h"

namespace {

constexpr int CUADROS_A_JUGAR = 3000;
constexpr int TECLAS_DEL_GUION = 5400;

// El guion fijo: mueve a la izquierda y a la derecha, dispara y, cada 150
// teclas, pide otra partida con 'r' (solo hace efecto si la anterior termino).
char teclaDelGuion(int i) {
    if (i % 150 == 149) {
        return 'r';
    }
    switch (i % 12) {
        case 0: case 1: case 2: case 3:
            return 'a';
        case 4: case 5:
            return ' ';
        case 6: case 7: case 8: case 9:
            return 'd';
        default:
            return ' ';
    }
}

}  // namespace

int main() {
    Juego juego(oleadasDelJuego());
    ColaDeComandos cola;
    std::atomic<int> enviadas{0};
    int procesadas = 0;

    std::thread guion([&]() {
        for (int i = 0; i < TECLAS_DEL_GUION; i++) {
            cola.agregar(teclaDelGuion(i));
            enviadas++;
        }
    });

    for (int cuadro = 0; cuadro < CUADROS_A_JUGAR; cuadro++) {
        while (auto tecla = cola.sacar()) {
            juego.aplicarTecla(*tecla);
            procesadas++;
        }
        juego.avanzarCuadro();
    }

    guion.join();
    while (auto tecla = cola.sacar()) {
        juego.aplicarTecla(*tecla);
        procesadas++;
    }

    std::cout << "Teclas enviadas: " << enviadas << "\n";
    std::cout << "Teclas procesadas: " << procesadas << "\n";
    std::cout << "Partidas terminadas: " << juego.partidasTerminadas() << "\n";
    std::cout << "Oleada actual: " << juego.getOleada() << "\n";
    if (enviadas == procesadas) {
        std::cout << "Cuadra\n";
        return 0;
    }
    std::cout << "No cuadra\n";
    return 1;
}
