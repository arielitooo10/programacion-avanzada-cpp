#pragma once

#include "interfaces.h"

// La base de todo lo que se mueve en el campo. Abstracta: no implementa
// dibujar() ni actualizar().
class Entidad : public Dibujable, public Colisionable {
protected:
    Vector2D posicion;
    int vidas;

    // Pone un simbolo en la celda de la entidad, si esa celda esta en la pantalla.
    void ponerSimbolo(Grilla<char>& pantalla, char simbolo) const {
        if (pantalla.contiene(posicion.x, posicion.y)) {
            pantalla.at(posicion.x, posicion.y) = simbolo;
        }
    }

public:
    Entidad(Vector2D p, int v) : posicion(p), vidas(v) {}

    virtual ~Entidad() {}

    Vector2D getPosicion() const override {
        return posicion;
    }

    // Un impacto quita una vida, sin bajar de 0.
    void recibirImpacto() override {
        if (vidas > 0) {
            vidas--;
        }
    }

    bool estaDestruida() const {
        return vidas <= 0;
    }

    int getVidas() const {
        return vidas;
    }

    void destruir() {
        vidas = 0;
    }

    // Lo que la entidad hace en el cuadro que llega (moverse, por ejemplo).
    virtual void actualizar(int cuadro) = 0;
};
