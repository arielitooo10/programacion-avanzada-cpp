#pragma once

#include "arma.h"
#include "constantes.h"
#include "entidad.h"

// La nave del jugador. Compone su Arma (la tiene como atributo). Se mueve solo
// por columnas y nunca sale de la fila 19.
class NaveJugador : public Entidad {
private:
    Arma arma;

public:
    NaveJugador()
        : Entidad(Vector2D(COLUMNA_INICIAL_DE_LA_NAVE, FILA_DE_LA_NAVE), VIDAS_INICIALES) {}

    void moverIzquierda() {
        if (posicion.x > 0) {
            posicion = posicion + Vector2D(-1, 0);
        }
    }

    void moverDerecha() {
        if (posicion.x < ANCHO_CAMPO - 1) {
            posicion = posicion + Vector2D(1, 0);
        }
    }

    // true si la cadencia del arma permite disparar en este cuadro.
    bool disparar(int cuadro) {
        return arma.intentarDisparar(cuadro);
    }

    // La celda de arriba de la nave, donde nace el proyectil.
    Vector2D origenDelDisparo() const {
        return posicion + Vector2D(0, -1);
    }

    const Arma& getArma() const {
        return arma;
    }

    // La nave se mueve con las teclas, no por si sola.
    void actualizar(int) override {}

    void dibujar(Grilla<char>& pantalla) const override {
        if (!estaDestruida()) {
            ponerSimbolo(pantalla, 'A');
        }
    }
};
