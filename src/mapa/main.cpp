/**
 * Arquivo com a função principal do programa, que executa os testes das classes Paleta, Imagem e Terreno.
 */
#include <string>
#include <iostream>
#include "../imagem/imagem.h"
#include "../paleta/paleta.h"
#include "../terreno/terreno.h"
#include "mapa.h"
#include <cstdlib>
#include <ctime>

using namespace std;

// integre aqui as demais classes para criar o seu programa, conforme especificado no enunciado da última etapa do projeto.

int main() {
    // inicializa o gerador de números aleatórios uma única vez no programa.
    std::srand(time(nullptr));
    string arquivoPaleta;
    int n = 0;
    string arquivoSaida;

    cout << "Nome do arquivo da paleta de cores: ";
    cin >> arquivoPaleta;

    cout << "Valor de N (mapa de tamanho 2^N + 1): ";
    cin >> n;

    cout << "Nome do arquivo PPM de saida: ";
    cin >> arquivoSaida;

    if (n < 0) {
        cerr << "Erro: N deve ser maior ou igual a 0.\n";
        return 1;
    }

    Paleta paleta(arquivoPaleta);
    if (paleta.obterQuantidade() <= 0) {
        cerr << "Erro: nao foi possivel carregar as cores da paleta '" << arquivoPaleta << "'.\n";
        return 1;
    }

    srand(static_cast<unsigned int>(time(nullptr)));

    Terreno terreno;
    terreno.gerarDiamondSquare(n, 0.5, 50.0);

    Imagem imagem = gerarImagemMapa(terreno, paleta, true, 0.5);
    if (!imagem.salvarPPM(arquivoSaida)) {
        cerr << "Erro ao salvar a imagem PPM em '" << arquivoSaida << "'.\n";
        return 1;
    }

    cout << "Imagem do mapa gerada e salva em '" << arquivoSaida << "' (" << imagem.obterLargura() << "x" << imagem.obterAltura() << ").\n";

    return 0;
}