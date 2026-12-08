#include <iostream>
#include <string>
#include "../paleta/paleta.h"
#include "../imagem/imagem.h"
#include "../terreno/terreno.h"
#include "mapa.h"

using namespace std;

int main() {
    // 1. Carregar mapa 9x9 e paleta de 3 cores
    Terreno terreno9x9;
    if (!terreno9x9.lerDeArquivo("testes/mapa_teste_9x9.txt")) {
        cerr << "Erro ao carregar 'testes/mapa_teste_9x9.txt'.\n";
        return 1;
    }

    Paleta paleta3Cores("testes/paleta_teste_3cores.txt");
    if (paleta3Cores.obterQuantidade() <= 0) {
        cerr << "Erro ao carregar 'testes/paleta_teste_3cores.txt'.\n";
        return 1;
    }

    // 2. Gerar imagens 9x9 sem sombra e com sombra (fator 0.75)
    Imagem imgSemSombra = gerarImagemMapa(terreno9x9, paleta3Cores, false, 0.75);
    if (!imgSemSombra.salvarPPM("testes/saida_9x9_sem_sombra.ppm")) {
        cerr << "Erro ao salvar 'testes/saida_9x9_sem_sombra.ppm'.\n";
        return 1;
    }

    Imagem imgComSombra = gerarImagemMapa(terreno9x9, paleta3Cores, true, 0.75);
    if (!imgComSombra.salvarPPM("testes/saida_9x9_com_sombra.ppm")) {
        cerr << "Erro ao salvar 'testes/saida_9x9_com_sombra.ppm'.\n";
        return 1;
    }

    cout << "Imagens 9x9 geradas com sucesso em 'testes/'.\n";

    // 3. Teste opcional com terreno maior (N = 8 -> 257x257) e paleta completa
    string caminhoPaletaCompleta;
    cout << "Informe o caminho da paleta completa do projeto (ou ENTER para pular): ";
    getline(cin, caminhoPaletaCompleta);

    if (!caminhoPaletaCompleta.empty()) {
        Paleta paletaCompleta(caminhoPaletaCompleta);
        if (paletaCompleta.obterQuantidade() <= 0) {
            cerr << "Erro ao carregar a paleta completa em '" << caminhoPaletaCompleta << "'.\n";
            return 1;
        }

        const int N = 8; // 2^8 + 1 = 257x257
        Terreno terrenoGrande;
        // Ajuste os argumentos abaixo conforme a assinatura exata do seu método Diamond-Square
        terrenoGrande.gerarDiamondSquare(N, 0.65);

        Imagem imgGrande = gerarImagemMapa(terrenoGrande, paletaCompleta, true, 0.75);
        if (!imgGrande.salvarPPM("testes/saida_257x257_completa.ppm")) {
            cerr << "Erro ao salvar 'testes/saida_257x257_completa.ppm'.\n";
            return 1;
        }

        cout << "Imagem 257x257 salva em 'testes/saida_257x257_completa.ppm'.\n";
    }

    return 0;
}