#pragma once

#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

#include "constantes.h"
#include "fabrica.h"
#include "grilla.h"

// Dos ayudas para armar la descripcion de un nivel a mano (en oleadas.h y en
// las pruebas): una fila completa de 60 celdas, y escribir texto en una celda.
inline std::string filaDeNivel(std::string texto) {
    texto.resize(ANCHO_CAMPO, ' ');
    return texto;
}

inline void colocarEnNivel(std::vector<std::string>& nivel, int x, int y, const std::string& texto) {
    nivel.at(y).replace(x, texto.size(), texto);
}

// La descripcion de una oleada, leida y validada. Guarda las celdas en una
// Grilla<char>, que no se copia: por eso el Nivel se mueve y no se copia.
class Nivel {
private:
    Grilla<char> celdas;

    // Valida la descripcion y devuelve su cantidad de filas. Se llama antes de
    // construir la Grilla, para que los errores salgan con el mensaje del
    // enunciado y no con el de la Grilla.
    static int validar(const std::vector<std::string>& filas) {
        if (filas.empty() || static_cast<int>(filas.size()) > MAXIMO_DE_FILAS_DE_UN_NIVEL) {
            throw std::invalid_argument("cantidad de filas invalida");
        }
        bool todasMiden60 = std::all_of(filas.begin(), filas.end(), [](const std::string& fila) {
            return static_cast<int>(fila.size()) == ANCHO_CAMPO;
        });
        if (!todasMiden60) {
            throw std::invalid_argument("fila de largo distinto a 60");
        }
        bool todosConocidos = std::all_of(filas.begin(), filas.end(), [](const std::string& fila) {
            return std::all_of(fila.begin(), fila.end(), [](char c) {
                return c == ' ' || c == '#' || esSimboloDeEnemigo(c);
            });
        });
        if (!todosConocidos) {
            throw std::invalid_argument("caracter desconocido en el nivel");
        }
        return static_cast<int>(filas.size());
    }

public:
    explicit Nivel(const std::vector<std::string>& filas) : celdas(ANCHO_CAMPO, validar(filas)) {
        for (int y = 0; y < celdas.getAlto(); y++) {
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                celdas.at(x, y) = filas[y][x];
            }
        }
    }

    Nivel(const Nivel&) = delete;
    Nivel& operator=(const Nivel&) = delete;
    Nivel(Nivel&&) = default;
    Nivel& operator=(Nivel&&) = default;

    int getFilas() const {
        return celdas.getAlto();
    }

    char celda(int x, int y) const {
        return celdas.at(x, y);
    }
};
