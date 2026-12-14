#pragma once

#include <optional>
#include <stdexcept>

#include "constantes.h"

// La cadencia de disparo de la nave. Invariante: la cadencia nunca es menor
// que 1. Un valor invalido lanza std::invalid_argument y no cambia nada.
class Arma {
private:
    int cadencia;
    std::optional<int> ultimoDisparo;  // vacio mientras no se haya disparado

public:
    explicit Arma(int c = CADENCIA_INICIAL) {
        if (c < 1) {
            throw std::invalid_argument("cadencia menor que 1");
        }
        cadencia = c;
    }

    void setCadencia(int c) {
        if (c < 1) {
            throw std::invalid_argument("cadencia menor que 1");
        }
        cadencia = c;
    }

    int getCadencia() const {
        return cadencia;
    }

    // Despues de un disparo en el cuadro c, el siguiente se permite desde el
    // cuadro c + cadencia. Devuelve true si el disparo se hizo.
    bool intentarDisparar(int cuadro) {
        if (ultimoDisparo.has_value() && cuadro < *ultimoDisparo + cadencia) {
            return false;
        }
        ultimoDisparo = cuadro;
        return true;
    }
};
