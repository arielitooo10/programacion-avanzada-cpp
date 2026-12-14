#include <atomic>
#include <iostream>
#include <thread>

#include "cola_de_comandos.h"
#include "juego.h"
#include "modo_terminal.h"
#include "oleadas.h"
#include "tiempos.h"

namespace {

// El ciclo del juego: 20 cuadros por segundo hasta que llegue una 'q'.
void jugar(Juego& juego, ColaDeComandos& cola, TiemposDeCuadro& tiempos) {
    bool seguir = true;
    while (seguir) {
        long long inicio = microsegundos();
        while (auto tecla = cola.sacar()) {
            if (!juego.aplicarTecla(*tecla)) {
                seguir = false;
            }
        }
        if (!seguir) {
            break;
        }
        juego.avanzarCuadro();
        irAlInicio();
        std::cout << juego.textoDelCuadro() << std::flush;
        tiempos.registrar(microsegundos() - inicio);
        esperarMilisegundos(50);
    }
}

void imprimirEstadisticas(const Juego& juego, const TiemposDeCuadro& tiempos) {
    std::cout << "Cuadros: " << tiempos.cantidad() << "\n";
    std::cout << "Promedio por cuadro: " << tiempos.promedio() << " us\n";
    if (auto peor = tiempos.peor()) {
        std::cout << "Peor cuadro: " << *peor << " us\n";
    } else {
        std::cout << "Peor cuadro: sin cuadros\n";
    }
    std::cout << "Cuadros sobre 16,7 ms: " << tiempos.sobre(16700) << "\n";
    if (auto mejor = juego.mejorPuntaje()) {
        std::cout << "Mejor puntaje: " << *mejor << "\n";
    } else {
        std::cout << "Mejor puntaje: ninguna partida terminada\n";
    }
}

}  // namespace

int main() {
    try {
        Juego juego(oleadasDelJuego());
        TiemposDeCuadro tiempos;
        {
            ModoTerminal modo;
            limpiarPantalla();
            ColaDeComandos cola;
            std::atomic<bool> seguirLeyendo{true};
            std::thread teclado([&]() {
                while (seguirLeyendo) {
                    if (auto tecla = leerTecla(50)) {
                        cola.agregar(*tecla);
                    }
                }
            });
            try {
                jugar(juego, cola, tiempos);
            } catch (...) {
                seguirLeyendo = false;
                teclado.join();
                throw;
            }
            seguirLeyendo = false;
            teclado.join();
        }  // aqui se restaura la terminal
        imprimirEstadisticas(juego, tiempos);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
