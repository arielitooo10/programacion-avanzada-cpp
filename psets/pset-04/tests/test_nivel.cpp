#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "nivel.h"
#include "oleadas.h"

namespace {

std::string mensajeAlConstruir(const std::vector<std::string>& filas) {
    try {
        Nivel nivel(filas);
    } catch (const std::invalid_argument& error) {
        return error.what();
    }
    return "sin error";
}

}  // namespace

TEST(NivelTest, SinFilasOConDemasiadasLanza) {
    EXPECT_EQ(mensajeAlConstruir({}), "cantidad de filas invalida");
    EXPECT_EQ(mensajeAlConstruir(std::vector<std::string>(19, filaDeNivel(""))),
              "cantidad de filas invalida");
}

TEST(NivelTest, FilaDeLargoDistintoDe60Lanza) {
    EXPECT_EQ(mensajeAlConstruir({filaDeNivel(""), "W"}), "fila de largo distinto a 60");
}

TEST(NivelTest, CaracterDesconocidoLanza) {
    auto filas = std::vector<std::string>{filaDeNivel("W  X")};
    EXPECT_EQ(mensajeAlConstruir(filas), "caracter desconocido en el nivel");
}

TEST(NivelTest, DescripcionValidaSeLee) {
    Nivel nivel({filaDeNivel(" W#"), filaDeNivel("")});
    EXPECT_EQ(nivel.getFilas(), 2);
    EXPECT_EQ(nivel.celda(1, 0), 'W');
    EXPECT_EQ(nivel.celda(2, 0), '#');
}

TEST(NivelTest, SeMueve) {
    Nivel a({filaDeNivel("M")});
    Nivel b(std::move(a));
    EXPECT_EQ(b.celda(0, 0), 'M');
}

TEST(NivelTest, LasOleadasDelJuegoSonValidas) {
    std::vector<Nivel> oleadas;
    ASSERT_NO_THROW(oleadas = oleadasDelJuego());
    EXPECT_GE(oleadas.size(), 3u);
}
