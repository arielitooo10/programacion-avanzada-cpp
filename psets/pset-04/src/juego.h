#pragma once

#include <algorithm>
#include <map>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "constantes.h"
#include "enemigo.h"
#include "fabrica.h"
#include "grilla.h"
#include "marcador.h"
#include "nave.h"
#include "nivel.h"
#include "proyectil.h"

enum class Comando { Izquierda, Derecha, Disparar, Reiniciar, Salir };

enum class EstadoDePartida { Jugando, Perdida, Ganada };

// La partida completa. No sabe nada de la terminal: recibe teclas, avanza
// cuadros y entrega el texto del cuadro.
class Juego {
private:
    std::vector<Nivel> oleadas;
    int indiceDeOleada;
    int cuadro;
    EstadoDePartida estado;
    NaveJugador nave;
    Marcador marcador;
    Grilla<int> bunkers;
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    std::vector<std::unique_ptr<Proyectil>> proyectiles;
    std::map<char, Comando> teclas;

    void cargarOleada() {
        proyectiles.clear();
        enemigos.clear();
        bunkers.llenar(0);
        const Nivel& nivel = oleadas.at(indiceDeOleada);
        for (int y = 0; y < nivel.getFilas(); y++) {
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                char c = nivel.celda(x, y);
                if (c == '#') {
                    bunkers.at(x, y) = RESISTENCIA_DE_UN_BUNKER;
                } else if (auto enemigo = crearEnemigo(c, Vector2D(x, y))) {
                    enemigos.push_back(std::move(*enemigo));
                }
            }
        }
    }

    void empezarPartida() {
        indiceDeOleada = 0;
        cuadro = 0;
        estado = EstadoDePartida::Jugando;
        nave = NaveJugador();
        marcador.nuevaPartida();
        cargarOleada();
    }

    // El indice del enemigo que ocupa la celda, o vacio si no hay ninguno.
    std::optional<std::size_t> buscarEnemigoEn(Vector2D posicion) const {
        auto it = std::find_if(enemigos.begin(), enemigos.end(), [&](const auto& e) {
            return e->getPosicion() == posicion;
        });
        if (it == enemigos.end()) {
            return std::nullopt;
        }
        return static_cast<std::size_t>(it - enemigos.begin());
    }

    void terminarPartida(EstadoDePartida resultado) {
        estado = resultado;
        marcador.terminarPartida();
    }

    void resolverColisiones() {
        for (auto& p : proyectiles) {
            Vector2D pos = p->getPosicion();
            if (!bunkers.contiene(pos.x, pos.y)) {
                p->destruir();
                continue;
            }
            int& resistencia = bunkers.at(pos.x, pos.y);
            if (resistencia > 0) {
                resistencia--;
                p->destruir();
                continue;
            }
            if (p->esDeLaNave()) {
                if (auto indice = buscarEnemigoEn(pos)) {
                    Enemigo& enemigo = *enemigos[*indice];
                    enemigo.recibirImpacto();
                    if (enemigo.estaDestruida()) {
                        marcador.sumar(enemigo.puntos());
                    }
                    p->destruir();
                }
            } else if (pos == nave.getPosicion()) {
                nave.recibirImpacto();
                p->destruir();
            }
        }
        for (auto& e : enemigos) {
            Vector2D pos = e->getPosicion();
            if (bunkers.contiene(pos.x, pos.y)) {
                bunkers.at(pos.x, pos.y) = 0;
            }
            if (pos.y >= FILA_DE_LA_NAVE) {
                nave.destruir();
            }
        }
    }

public:
    // Cada oleada ya viene validada por Nivel. Sin oleadas no hay juego.
    explicit Juego(std::vector<Nivel> niveles)
        : oleadas(std::move(niveles)),
          indiceDeOleada(0),
          cuadro(0),
          estado(EstadoDePartida::Jugando),
          bunkers(ANCHO_CAMPO, ALTO_CAMPO) {
        if (oleadas.empty()) {
            throw std::invalid_argument("el juego necesita al menos una oleada");
        }
        teclas = {{'a', Comando::Izquierda}, {'A', Comando::Izquierda},
                  {'d', Comando::Derecha},   {'D', Comando::Derecha},
                  {' ', Comando::Disparar},  {'r', Comando::Reiniciar},
                  {'R', Comando::Reiniciar}, {'q', Comando::Salir},
                  {'Q', Comando::Salir}};
        cargarOleada();
    }

    // La tecla traducida a comando; vacio si la tecla no hace nada.
    std::optional<Comando> traducir(char tecla) const {
        auto it = teclas.find(tecla);
        if (it == teclas.end()) {
            return std::nullopt;
        }
        return it->second;
    }

    // Aplica una tecla. Devuelve false si el jugador pidio salir.
    bool aplicarTecla(char tecla) {
        auto comando = traducir(tecla);
        if (!comando) {
            return true;
        }
        if (*comando == Comando::Salir) {
            return false;
        }
        if (estado != EstadoDePartida::Jugando) {
            if (*comando == Comando::Reiniciar) {
                empezarPartida();
            }
            return true;
        }
        switch (*comando) {
            case Comando::Izquierda:
                nave.moverIzquierda();
                break;
            case Comando::Derecha:
                nave.moverDerecha();
                break;
            case Comando::Disparar:
                if (nave.disparar(cuadro)) {
                    proyectiles.push_back(std::make_unique<Proyectil>(nave.origenDelDisparo(), true));
                }
                break;
            default:
                break;
        }
        return true;
    }

    // Un cuadro completo, en el orden del enunciado (las teclas ya se aplicaron).
    void avanzarCuadro() {
        if (estado != EstadoDePartida::Jugando) {
            return;
        }
        cuadro++;
        for (auto& p : proyectiles) {
            p->actualizar(cuadro);
        }
        for (auto& e : enemigos) {
            e->actualizar(cuadro);
            if (e->dispara(cuadro)) {
                proyectiles.push_back(std::make_unique<Proyectil>(e->getPosicion() + Vector2D(0, 1), false));
            }
        }
        resolverColisiones();
        std::erase_if(proyectiles, [](const auto& p) { return p->estaDestruida(); });
        std::erase_if(enemigos, [](const auto& e) { return e->estaDestruida(); });
        if (nave.estaDestruida()) {
            terminarPartida(EstadoDePartida::Perdida);
        } else if (enemigos.empty()) {
            if (indiceDeOleada + 1 < static_cast<int>(oleadas.size())) {
                indiceDeOleada++;
                cargarOleada();
            } else {
                terminarPartida(EstadoDePartida::Ganada);
            }
        }
    }

    void dibujar(Grilla<char>& pantalla) const {
        pantalla.llenar(' ');
        for (int y = 0; y < bunkers.getAlto(); y++) {
            for (int x = 0; x < bunkers.getAncho(); x++) {
                int r = bunkers.at(x, y);
                if (r > 0) {
                    pantalla.at(x, y) = (r == 3) ? '#' : (r == 2 ? '+' : '.');
                }
            }
        }
        for (const auto& e : enemigos) {
            e->dibujar(pantalla);
        }
        for (const auto& p : proyectiles) {
            p->dibujar(pantalla);
        }
        nave.dibujar(pantalla);
    }

    // Lo que se imprime en cada cuadro: encabezado, campo y una linea final.
    std::string textoDelCuadro() const {
        Grilla<char> pantalla(ANCHO_CAMPO, ALTO_CAMPO);
        dibujar(pantalla);
        std::ostringstream salida;
        salida << "Puntos: " << marcador.getPuntaje() << "  Vidas: " << nave.getVidas()
               << "  Oleada: " << getOleada() << "/" << totalDeOleadas() << "        \n";
        for (int y = 0; y < ALTO_CAMPO; y++) {
            for (int x = 0; x < ANCHO_CAMPO; x++) {
                salida << pantalla.at(x, y);
            }
            salida << '\n';
        }
        if (estado == EstadoDePartida::Perdida) {
            salida << "PERDISTE. r: otra partida, q: salir                    \n";
        } else if (estado == EstadoDePartida::Ganada) {
            salida << "GANASTE. r: otra partida, q: salir                     \n";
        } else {
            salida << "a/d: mover, espacio: disparar, q: salir                 \n";
        }
        return salida.str();
    }

    EstadoDePartida getEstado() const {
        return estado;
    }

    int getCuadro() const {
        return cuadro;
    }

    // Numero de la oleada actual, desde 1.
    int getOleada() const {
        return indiceDeOleada + 1;
    }

    int totalDeOleadas() const {
        return static_cast<int>(oleadas.size());
    }

    int getPuntaje() const {
        return marcador.getPuntaje();
    }

    int getVidas() const {
        return nave.getVidas();
    }

    const NaveJugador& getNave() const {
        return nave;
    }

    int cantidadDeEnemigos() const {
        return static_cast<int>(enemigos.size());
    }

    int cantidadDeProyectiles() const {
        return static_cast<int>(proyectiles.size());
    }

    int partidasTerminadas() const {
        return marcador.partidasTerminadas();
    }

    std::optional<int> mejorPuntaje() const {
        return marcador.mejorPuntaje();
    }
};
