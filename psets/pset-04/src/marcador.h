#pragma once

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

// El puntaje de la partida en curso y el de cada partida terminada.
class Marcador {
private:
    int puntaje;
    std::vector<int> puntajesFinales;

public:
    Marcador() {
        puntaje = 0;
    }

    // Sumar puntos negativos lanza std::invalid_argument sin cambiar el puntaje.
    void sumar(int puntos) {
        if (puntos < 0) {
            throw std::invalid_argument("puntos negativos");
        }
        puntaje += puntos;
    }

    int getPuntaje() const {
        return puntaje;
    }

    // Guarda el puntaje de la partida que acaba de terminar.
    void terminarPartida() {
        puntajesFinales.push_back(puntaje);
    }

    // Empieza una partida nueva: el puntaje vuelve a 0, las terminadas se conservan.
    void nuevaPartida() {
        puntaje = 0;
    }

    int partidasTerminadas() const {
        return static_cast<int>(puntajesFinales.size());
    }

    // Vacio si todavia no termino ninguna partida.
    std::optional<int> mejorPuntaje() const {
        auto mayor = std::max_element(puntajesFinales.begin(), puntajesFinales.end());
        if (mayor == puntajesFinales.end()) {
            return std::nullopt;
        }
        return *mayor;
    }
};
