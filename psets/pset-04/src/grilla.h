#pragma once

#include <algorithm>
#include <stdexcept>

// Una grilla de ancho por alto celdas de tipo T, en un solo bloque de memoria.
// Es el unico lugar del proyecto con new[] y delete[]. No se copia (copiarla
// seria duplicar el bloque sin que nadie lo haya pedido); se mueve, y el
// objeto de origen queda vacio.
template <typename T>
class Grilla {
private:
    int ancho;
    int alto;
    T* celdas;

public:
    Grilla(int a, int h) {
        if (a <= 0 || h <= 0) {
            throw std::invalid_argument("dimensiones no positivas");
        }
        ancho = a;
        alto = h;
        celdas = new T[a * h]();  // () deja todas las celdas en 0 / '\0'
    }

    ~Grilla() {
        delete[] celdas;
    }

    Grilla(const Grilla&) = delete;
    Grilla& operator=(const Grilla&) = delete;

    Grilla(Grilla&& otra) noexcept {
        ancho = otra.ancho;
        alto = otra.alto;
        celdas = otra.celdas;
        otra.ancho = 0;
        otra.alto = 0;
        otra.celdas = nullptr;
    }

    Grilla& operator=(Grilla&& otra) noexcept {
        if (this != &otra) {
            delete[] celdas;
            ancho = otra.ancho;
            alto = otra.alto;
            celdas = otra.celdas;
            otra.ancho = 0;
            otra.alto = 0;
            otra.celdas = nullptr;
        }
        return *this;
    }

    bool contiene(int x, int y) const {
        return x >= 0 && x < ancho && y >= 0 && y < alto;
    }

    T& at(int x, int y) {
        if (!contiene(x, y)) {
            throw std::out_of_range("celda fuera de la grilla");
        }
        return celdas[y * ancho + x];
    }

    const T& at(int x, int y) const {
        if (!contiene(x, y)) {
            throw std::out_of_range("celda fuera de la grilla");
        }
        return celdas[y * ancho + x];
    }

    void llenar(const T& valor) {
        std::fill(celdas, celdas + ancho * alto, valor);
    }

    int getAncho() const {
        return ancho;
    }

    int getAlto() const {
        return alto;
    }

    bool estaVacia() const {
        return celdas == nullptr;
    }
};
