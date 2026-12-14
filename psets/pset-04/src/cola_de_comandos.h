#pragma once

#include <mutex>
#include <optional>
#include <queue>

// Las teclas que deja el hilo del teclado y saca el hilo del juego. Cada
// operacion toma el candado con lock_guard: agregar y sacar tocan la misma
// std::queue desde dos hilos, y sacar es varios pasos (mirar si hay, leer la
// primera, quitarla) que no pueden mezclarse con un agregar.
class ColaDeComandos {
private:
    std::queue<char> teclas;
    mutable std::mutex candado;

public:
    void agregar(char tecla) {
        std::lock_guard<std::mutex> guardia(candado);
        teclas.push(tecla);
    }

    // La tecla mas antigua, o vacio si no hay ninguna.
    std::optional<char> sacar() {
        std::lock_guard<std::mutex> guardia(candado);
        if (teclas.empty()) {
            return std::nullopt;
        }
        char tecla = teclas.front();
        teclas.pop();
        return tecla;
    }

    int tamano() const {
        std::lock_guard<std::mutex> guardia(candado);
        return static_cast<int>(teclas.size());
    }
};
