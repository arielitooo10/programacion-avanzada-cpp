#pragma once

#include <string>
#include <utility>
#include <vector>

#include "nivel.h"

// Las oleadas del juego. Cada una es una lista de filas de 60 caracteres:
// espacio, '#' (bunker), 'W', 'M', 'N' o 'K' (el kamikaze de la extension).

inline std::vector<std::string> campoVacio(int filas) {
    return std::vector<std::string>(filas, filaDeNivel(""));
}

inline void ponerBunkers(std::vector<std::string>& filas, int fila) {
    for (int inicio : {6, 20, 34, 48}) {
        colocarEnNivel(filas, inicio, fila, "#####");
        colocarEnNivel(filas, inicio, fila + 1, "#####");
    }
}

// Oleada 1: dos filas de rasos.
inline Nivel oleadaUno() {
    auto filas = campoVacio(17);
    for (int x = 10; x <= 46; x += 4) {
        colocarEnNivel(filas, x, 1, "W");
    }
    for (int x = 12; x <= 44; x += 4) {
        colocarEnNivel(filas, x, 3, "W");
    }
    ponerBunkers(filas, 14);
    return Nivel(filas);
}

// Oleada 2: zigzags arriba y rasos abajo.
inline Nivel oleadaDos() {
    auto filas = campoVacio(17);
    for (int x = 8; x <= 44; x += 6) {
        colocarEnNivel(filas, x, 1, "M");
    }
    for (int x = 10; x <= 46; x += 6) {
        colocarEnNivel(filas, x, 3, "W");
    }
    ponerBunkers(filas, 14);
    return Nivel(filas);
}

// Oleada 3: dos nodrizas, zigzags y kamikazes.
inline Nivel oleadaTres() {
    auto filas = campoVacio(17);
    colocarEnNivel(filas, 15, 1, "N");
    colocarEnNivel(filas, 40, 1, "N");
    for (int x = 12; x <= 42; x += 6) {
        colocarEnNivel(filas, x, 3, "M");
    }
    colocarEnNivel(filas, 14, 5, "K");
    colocarEnNivel(filas, 30, 5, "K");
    colocarEnNivel(filas, 46, 5, "K");
    ponerBunkers(filas, 13);
    return Nivel(filas);
}

// Todas las oleadas; cada Nivel valida su descripcion al construirse.
inline std::vector<Nivel> oleadasDelJuego() {
    std::vector<Nivel> oleadas;
    oleadas.push_back(oleadaUno());
    oleadas.push_back(oleadaDos());
    oleadas.push_back(oleadaTres());
    return oleadas;
}
