#pragma once

#include <algorithm>
#include <numeric>
#include <optional>
#include <vector>

// Cuanto tardo cada cuadro, en microsegundos, y lo que se calcula con eso.
// Todo con algoritmos de <algorithm> y <numeric>.
class TiemposDeCuadro {
private:
    std::vector<long long> microsegundos;

public:
    void registrar(long long tiempo) {
        microsegundos.push_back(tiempo);
    }

    int cantidad() const {
        return static_cast<int>(microsegundos.size());
    }

    // Promedio entero; 0 si no hay cuadros.
    long long promedio() const {
        if (microsegundos.empty()) {
            return 0;
        }
        long long suma = std::accumulate(microsegundos.begin(), microsegundos.end(), 0LL);
        return suma / static_cast<long long>(microsegundos.size());
    }

    // El cuadro mas lento, o vacio si no hay cuadros.
    std::optional<long long> peor() const {
        auto mayor = std::max_element(microsegundos.begin(), microsegundos.end());
        if (mayor == microsegundos.end()) {
            return std::nullopt;
        }
        return *mayor;
    }

    // Cuantos cuadros tardaron mas que el limite.
    int sobre(long long limite) const {
        return static_cast<int>(std::count_if(microsegundos.begin(), microsegundos.end(),
                                              [limite](long long t) { return t > limite; }));
    }
};
