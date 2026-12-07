#include "../imagem/imagem.h"
#include "../paleta/paleta.h"
#include "../terreno/terreno.h"
#include "mapa.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

using namespace std;

int main() {
    const string caminhoPaletaSimples = "testes/paleta_teste_3cores.txt";
    const string caminhoMapa9x9 = "testes/mapa_teste_9x9.txt";

    Paleta paletaSimples(caminhoPaletaSimples);
    if (paletaSimples.obterQuantidade() <= 0) {
        cerr << "Falha ao carregar '" << caminhoPaletaSimples << "'.\n";
        return 1;
    }

    Terreno terreno9x9;
    if (!terreno9x9.lerDeArquivo(caminhoMapa9x9)) {
        cerr << "Falha ao carregar '" << caminhoMapa9x9 << "'.\n";
        return 1;
    }

    // 1. Teste 9x9 SEM sombreamento
    Imagem imgSemSombra = gerarImagemMapa(terreno9x9, paletaSimples, false, 0.5);
    if (!imgSemSombra.salvarPPM("testes/saida_9x9_sem_sombra.ppm")) {
        cerr << "Erro ao salvar 'testes/saida_9x9_sem_sombra.ppm'.\n";
        return 1;
    }

    // 2. Teste 9x9 COM sombreamento (fator 0.5, fonte de luz a noroeste)
    Imagem imgComSombra = gerarImagemMapa(terreno9x9, paletaSimples, true, 0.5);
    if (!imgComSombra.salvarPPM("testes/saida_9x9_com_sombra.ppm")) {
        cerr << "Erro ao salvar 'testes/saida_9x9_com_sombra.ppm'.\n";
        return 1;
    }

    // Resumo de pixels que sofreram sombreamento (altitude < vizinho (r-1, c-1))
    int pixelsEscurecidos = 0;
    int totalComparaveis = 0;
    for (int r = 1; r < terreno9x9.obterProfundidade(); ++r) {
        for (int c = 1; c < terreno9x9.obterLargura(); ++c) {
            ++totalComparaveis;
            Pixel antes = imgSemSombra.obterPixel(c, r);
            Pixel depois = imgComSombra.obterPixel(c, r);
            if (terreno9x9.obterAltitude(r, c) < terreno9x9.obterAltitude(r - 1, c - 1)) {
                ++pixelsEscurecidos;
                if (depois.r > antes.r || depois.g > antes.g || depois.b > antes.b) {
                    cerr << "Aviso: pixel (" << c << ", " << r << ") nao escureceu como esperado.\n";
                }
            }
        }
    }

    cout << "Teste 9x9 concluido. Pixels com sombreamento esperado: "
         << pixelsEscurecidos << " / " << totalComparaveis << " (regiao interior).\n";

    // 3. Teste com mapa maior (ex.: N = 7 -> 129x129) e paleta completa do projeto
    string caminhoPaletaCompleta;
    cout << "Informe o caminho da paleta completa do projeto (ou ENTER para pular): ";
    cin.ignore();
    getline(cin, caminhoPaletaCompleta);

    if (!caminhoPaletaCompleta.empty()) {
        Paleta paletaCompleta(caminhoPaletaCompleta);
        if (paletaCompleta.obterQuantidade() > 0) {
            srand(static_cast<unsigned int>(time(nullptr)));
            Terreno terrenoGrande;
            terrenoGrande.gerarDiamondSquare(7, 0.5, 50.0);

            Imagem imgGrande = gerarImagemMapa(terrenoGrande, paletaCompleta, true, 0.5);
            if (imgGrande.salvarPPM("testes/saida_129x129_completa.ppm")) {
                cout << "Imagem grande salva em 'testes/saida_129x129_completa.ppm' ("
                     << imgGrande.obterLargura() << "x" << imgGrande.obterAltura() << ").\n";
            }
        } else {
            cout << "Paleta completa nao carregada; pulando teste grande.\n";
        }
    }

    return 0;
}