#pragma once

#include <functional>
#include <map>
#include <memory>
#include <optional>

#include "enemigos.h"

// El unico lugar donde un caracter de un nivel se convierte en un enemigo.
// Para agregar un enemigo nuevo: escribir su clase en enemigos.h y agregar una
// linea al catalogo. Ni Juego ni Nivel cambian.

using ConstructorDeEnemigo = std::function<std::unique_ptr<Enemigo>(Vector2D)>;

inline const std::map<char, ConstructorDeEnemigo>& catalogoDeEnemigos() {
    static const std::map<char, ConstructorDeEnemigo> catalogo = {
        {'W', [](Vector2D p) { return std::make_unique<EnemigoRaso>(p); }},
        {'M', [](Vector2D p) { return std::make_unique<EnemigoZigzag>(p); }},
        {'N', [](Vector2D p) { return std::make_unique<Nodriza>(p); }},
        {'K', [](Vector2D p) { return std::make_unique<Kamikaze>(p); }},
    };
    return catalogo;
}

inline bool esSimboloDeEnemigo(char simbolo) {
    return catalogoDeEnemigos().count(simbolo) > 0;
}

// Vacio si el caracter no es un enemigo.
inline std::optional<std::unique_ptr<Enemigo>> crearEnemigo(char simbolo, Vector2D posicion) {
    auto it = catalogoDeEnemigos().find(simbolo);
    if (it == catalogoDeEnemigos().end()) {
        return std::nullopt;
    }
    return it->second(posicion);
}
