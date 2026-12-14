#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <utility>

#include "arma.h"
#include "grilla.h"
#include "marcador.h"
#include "vector2d.h"

TEST(Vector2DTest, SumaComponenteAComponente) {
    Vector2D suma = Vector2D(2, 3) + Vector2D(-1, 5);
    EXPECT_EQ(suma.x, 1);
    EXPECT_EQ(suma.y, 8);
}

TEST(Vector2DTest, IgualdadCompara) {
    EXPECT_TRUE(Vector2D(4, 7) == Vector2D(4, 7));
    EXPECT_FALSE(Vector2D(4, 7) == Vector2D(7, 4));
}

TEST(Vector2DTest, SalidaTieneElFormatoEsperado) {
    std::ostringstream salida;
    salida << Vector2D(3, 9);
    EXPECT_EQ(salida.str(), "(3, 9)");
}

TEST(GrillaTest, EscribeYLee) {
    Grilla<int> g(4, 3);
    g.at(2, 1) = 42;
    EXPECT_EQ(g.at(2, 1), 42);
    EXPECT_EQ(g.at(0, 0), 0);
}

TEST(GrillaTest, FueraDeRangoLanzaOutOfRange) {
    Grilla<char> g(4, 3);
    EXPECT_THROW(g.at(4, 0), std::out_of_range);
    EXPECT_THROW(g.at(0, 3), std::out_of_range);
    EXPECT_THROW(g.at(-1, 0), std::out_of_range);
}

TEST(GrillaTest, DimensionesInvalidasLanzanInvalidArgument) {
    EXPECT_THROW(Grilla<int>(0, 5), std::invalid_argument);
    EXPECT_THROW(Grilla<int>(5, -1), std::invalid_argument);
}

TEST(GrillaTest, MoverDejaVaciaLaOrigen) {
    Grilla<int> a(3, 3);
    a.at(1, 1) = 7;
    Grilla<int> b(std::move(a));
    EXPECT_EQ(b.at(1, 1), 7);
    EXPECT_TRUE(a.estaVacia());
    EXPECT_EQ(a.getAncho(), 0);

    Grilla<int> c(2, 2);
    c = std::move(b);
    EXPECT_EQ(c.at(1, 1), 7);
    EXPECT_TRUE(b.estaVacia());
}

TEST(ArmaTest, RespetaLaCadencia) {
    Arma arma(5);
    EXPECT_TRUE(arma.intentarDisparar(0));
    EXPECT_FALSE(arma.intentarDisparar(4));
    EXPECT_TRUE(arma.intentarDisparar(5));
}

TEST(ArmaTest, CadenciaMenorQueUnoSeRechazaSinCambiarla) {
    Arma arma(5);
    EXPECT_THROW(arma.setCadencia(0), std::invalid_argument);
    EXPECT_EQ(arma.getCadencia(), 5);
    EXPECT_THROW(Arma(-3), std::invalid_argument);
}

TEST(MarcadorTest, PuntosNegativosSeRechazanSinCambiarElPuntaje) {
    Marcador m;
    m.sumar(30);
    EXPECT_THROW(m.sumar(-1), std::invalid_argument);
    EXPECT_EQ(m.getPuntaje(), 30);
}

TEST(MarcadorTest, MejorPuntajeEsOptionalVacioSinPartidas) {
    Marcador m;
    EXPECT_FALSE(m.mejorPuntaje().has_value());
    m.sumar(50);
    m.terminarPartida();
    m.nuevaPartida();
    m.sumar(20);
    m.terminarPartida();
    ASSERT_TRUE(m.mejorPuntaje().has_value());
    EXPECT_EQ(*m.mejorPuntaje(), 50);
}
