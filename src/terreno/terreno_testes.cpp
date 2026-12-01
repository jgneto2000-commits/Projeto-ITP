#define DOCTEST_CONFIG_IMPLEMENT
#include <cstdlib>
#include "../doctest.h"
#include "terreno.h"  // veja que esse arquivo não existe ainda, você precisará criá-lo para definir a classe Terreno.
#include <cstdio>
#include <fstream>
#include <string>

using namespace std;

TEST_CASE("Testa a criação de um terreno de uma única célula") {
  Terreno terreno(0); // 2^0 + 1 = 1
  CHECK(terreno.obterLargura() == 1);
  CHECK(terreno.obterProfundidade() == 1);
}

TEST_CASE("Testa a geração aleatória de altitudes") {
  Terreno terreno(2);
  CHECK(terreno.obterLargura() == 5);
  CHECK(terreno.obterProfundidade() == 5);
  terreno.gerarDiamondSquare(2, 0.5, 10.0);
}

// Você precisará criar testes adicionais para cobrir os métodos privados da classe.
// Os testes vão depender de como você estruturou o algoritmo de geração do terreno (Square e Diamond).
// Então, escreva seus próprios testes para os métodos das etapas Square e Diamond.
// Você pode torná-los públicos temporariamente para fins de teste.


// o main foi implementado aqui para inicializar o gerador de números aleatórios antes dos testes.
int main(int argc, char** argv) {
  // inicializa o gerador de números aleatórios uma única vez no programa.
  // o valor é fixo para que os testes sejam reprodutíveis, ou seja, que sempre gerem os mesmos resultados.
  // isso é importante para debugar. você pode alterar o valor para gerar diferentes terrenos aleatórios.
  std::srand(100);

  doctest::Context context;
  context.applyCommandLine(argc, argv);
  return context.run(); 
}

TEST_CASE("1. Mapa 5x5 criado possui valores default esperados") {
    // n = 2 -> 2^2 + 1 = 5 (5x5)
    Terreno mapa(2);

    REQUIRE(mapa.obterLargura() == 5);
    REQUIRE(mapa.obterProfundidade() == 5);

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            CHECK(mapa.obterAltitude(r, c) == doctest::Approx(0.0));
        }
    }
}

TEST_CASE("2. Salvar mapa 5x5 em arquivo e verificar dados gravados") {
    const string nomeArquivo = "mapa_5x5_default.txt";
    Terreno mapa(2);

    REQUIRE(mapa.salvarEmArquivo(nomeArquivo));

    ifstream arquivo(nomeArquivo);
    REQUIRE(arquivo.is_open());

    int profundidade = 0;
    int largura = 0;
    bool leuDimensoes = static_cast<bool>(arquivo >> profundidade >> largura);
    REQUIRE(leuDimensoes);
    CHECK(profundidade == 5);
    CHECK(largura == 5);

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            double valor = -1.0;
            bool leuValor = static_cast<bool>(arquivo >> valor);
            REQUIRE(leuValor);
            CHECK(valor == doctest::Approx(0.0));
        }
    }

    arquivo.close();
    remove(nomeArquivo.c_str());
}

TEST_CASE("3. Ler matriz 3x3 de arquivo e verificar altitudes carregadas") {
    const string nomeArquivo = "mapa_3x3_entrada.txt";
    const double esperado[3][3] = {
        {1.5, 2.5, 3.5},
        {4.0, 5.0, 6.0},
        {7.25, 8.5, 9.75}
    };

    {
        ofstream arquivo(nomeArquivo);
        REQUIRE(arquivo.is_open());
        arquivo << "3 3\n";
        for (int r = 0; r < 3; ++r) {
            arquivo << esperado[r][0] << " " << esperado[r][1] << " " << esperado[r][2] << "\n";
        }
    }

    Terreno mapa;
    REQUIRE(mapa.lerDeArquivo(nomeArquivo));
    REQUIRE(mapa.obterProfundidade() == 3);
    REQUIRE(mapa.obterLargura() == 3);

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            CHECK(mapa.obterAltitude(r, c) == doctest::Approx(esperado[r][c]));
        }
    }

    remove(nomeArquivo.c_str());
}

TEST_CASE("4. Mapa 9x9 com cantos iguais e rugosidade 0.0 mantem a mesma altitude em todas as celulas") {
    // n = 3 -> 2^3 + 1 = 9 (9x9)
    Terreno mapa(3);
    const double alturaInicial = 10.0;

    // Inicializa os 4 cantos com a mesma altura
    mapa.definirAltitude(0, 0, alturaInicial);
    mapa.definirAltitude(0, 8, alturaInicial);
    mapa.definirAltitude(8, 0, alturaInicial);
    mapa.definirAltitude(8, 8, alturaInicial);

    // Gera com rugosidade 0.0 e deslocamentoInicial 0.0 (sem deslocamento do ponto medio)
    mapa.gerarDiamondSquare(3, 0.0, 0.0);

    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            CHECK(mapa.obterAltitude(r, c) == doctest::Approx(alturaInicial));
        }
    }
}