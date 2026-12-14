#include <gtest/gtest.h>

#include <string>
#include <tuple>
#include <vector>

#include "juego.h"

namespace {

// Un nivel de 'filas' filas vacias con 'texto' escrito en (x, y).
std::vector<std::string> nivelCon(int filas, std::initializer_list<std::tuple<int, int, std::string>> marcas) {
    std::vector<std::string> nivel(filas, filaDeNivel(""));
    for (const auto& [x, y, texto] : marcas) {
        colocarEnNivel(nivel, x, y, texto);
    }
    return nivel;
}

std::vector<Nivel> unaOleada(const std::vector<std::string>& filas) {
    std::vector<Nivel> niveles;
    niveles.push_back(Nivel(filas));
    return niveles;
}

void avanzar(Juego& juego, int cuadros) {
    for (int i = 0; i < cuadros; i++) {
        juego.avanzarCuadro();
    }
}

}  // namespace

TEST(JuegoTest, UnProyectilDeLaNaveDestruyeAUnEnemigoYSumaSusPuntos) {
    // Dos rasos: uno sobre la columna de la nave y otro lejos.
    Juego juego(unaOleada(nivelCon(17, {{30, 15, "W"}, {50, 2, "W"}})));
    juego.aplicarTecla(' ');
    EXPECT_EQ(juego.cantidadDeProyectiles(), 1);
    avanzar(juego, 3);
    EXPECT_EQ(juego.cantidadDeEnemigos(), 1);
    EXPECT_EQ(juego.getPuntaje(), 10);
    EXPECT_EQ(juego.cantidadDeProyectiles(), 0);
}

TEST(JuegoTest, UnProyectilEnemigoLeQuitaUnaVidaALaNave) {
    // La nodriza dispara en el cuadro 15, ya sobre la columna 30.
    Juego juego(unaOleada(nivelCon(17, {{25, 10, "N"}})));
    EXPECT_EQ(juego.getVidas(), 3);
    avanzar(juego, 23);
    EXPECT_EQ(juego.getVidas(), 2);
}

TEST(JuegoTest, SinEnemigosPasaALaOleadaSiguiente) {
    std::vector<Nivel> niveles;
    niveles.push_back(Nivel(nivelCon(17, {{30, 15, "W"}})));
    niveles.push_back(Nivel(nivelCon(17, {{10, 2, "W"}})));
    Juego juego(std::move(niveles));
    juego.aplicarTecla('d');
    juego.aplicarTecla('a');
    juego.aplicarTecla(' ');
    avanzar(juego, 3);
    EXPECT_EQ(juego.getOleada(), 2);
    EXPECT_EQ(juego.cantidadDeProyectiles(), 0);
    EXPECT_EQ(juego.cantidadDeEnemigos(), 1);
    EXPECT_EQ(juego.getPuntaje(), 10);
    EXPECT_EQ(juego.getEstado(), EstadoDePartida::Jugando);
}

TEST(JuegoTest, LaPartidaTerminaCuandoUnEnemigoLlegaALaFila19) {
    // Un kamikaze en la fila 17 baja una fila cada 20 cuadros.
    Juego juego(unaOleada(nivelCon(18, {{5, 17, "K"}})));
    avanzar(juego, 40);
    EXPECT_EQ(juego.getEstado(), EstadoDePartida::Perdida);
    EXPECT_EQ(juego.partidasTerminadas(), 1);
}

TEST(JuegoTest, DestruirTodosLosEnemigosDeLaUltimaOleadaGana) {
    Juego juego(unaOleada(nivelCon(17, {{30, 15, "W"}})));
    juego.aplicarTecla(' ');
    avanzar(juego, 3);
    EXPECT_EQ(juego.getEstado(), EstadoDePartida::Ganada);
    ASSERT_TRUE(juego.mejorPuntaje().has_value());
    EXPECT_EQ(*juego.mejorPuntaje(), 10);
}

TEST(JuegoTest, ConLaPartidaTerminadaSoloFuncionanRyQ) {
    Juego juego(unaOleada(nivelCon(18, {{5, 17, "K"}})));
    avanzar(juego, 40);
    ASSERT_EQ(juego.getEstado(), EstadoDePartida::Perdida);
    juego.aplicarTecla(' ');
    EXPECT_EQ(juego.cantidadDeProyectiles(), 0);
    juego.aplicarTecla('r');
    EXPECT_EQ(juego.getEstado(), EstadoDePartida::Jugando);
    EXPECT_EQ(juego.getVidas(), 3);
    EXPECT_EQ(juego.getPuntaje(), 0);
    EXPECT_EQ(juego.getOleada(), 1);
    EXPECT_FALSE(juego.aplicarTecla('q'));
}

TEST(JuegoTest, UnBunkerDetieneElProyectilYSeGasta) {
    Juego juego(unaOleada(nivelCon(17, {{30, 10, "#"}, {50, 2, "W"}})));
    juego.aplicarTecla(' ');
    avanzar(juego, 8);  // el proyectil nace en la fila 18 y llega a la 10 en 8 cuadros
    EXPECT_EQ(juego.cantidadDeProyectiles(), 0);
    Grilla<char> pantalla(ANCHO_CAMPO, ALTO_CAMPO);
    juego.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(30, 10), '+');
}

TEST(JuegoTest, SinOleadasNoHayJuego) {
    EXPECT_THROW(Juego(std::vector<Nivel>{}), std::invalid_argument);
}

TEST(JuegoTest, TeclasSeTraduccenAComandos) {
    Juego juego(unaOleada(nivelCon(2, {{5, 0, "W"}})));
    EXPECT_EQ(juego.traducir('a'), Comando::Izquierda);
    EXPECT_EQ(juego.traducir('D'), Comando::Derecha);
    EXPECT_EQ(juego.traducir(' '), Comando::Disparar);
    EXPECT_FALSE(juego.traducir('z').has_value());
}
