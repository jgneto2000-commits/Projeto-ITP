#include "terreno.h"

#include <cmath>
#include <cstdlib>
#include <fstream>
#include <string>

using namespace std;

static int calcularDimensao(int n) {
  if (n < 0) {
    return 0;
  }
  if (n == 0) {
    return 1;
  }
  int pot = 1;
  for (int i = 0; i < n; i++) {
    pot *= 2;
  }
  return pot + 1;
}

void Terreno::alocar(int dimensao, double valorInicial) {
    if (dimensao > 0) {
        largura = dimensao;
        profundidade = dimensao;

        altitudes = new double*[profundidade];
        for (int r = 0; r < profundidade; r++) {
            altitudes[r] = new double [largura];
            for (int c = 0; c < largura; c++) {
                altitudes[r][c] = valorInicial;
            }
        }
    } else{
        largura = 0;
        profundidade = 0;
        altitudes = nullptr;
    }
}

void Terreno::liberar() {
    if (altitudes != nullptr) {
        for (int r = 0; r < profundidade; r++) {
            delete[] altitudes[r];
        }
        delete[] altitudes;
        altitudes = nullptr;
    }
    largura = 0;
    profundidade = 0;
}

Terreno::Terreno() : largura(0), profundidade(0), altitudes(nullptr) {}

Terreno::Terreno(int n) : largura(0), profundidade(0), altitudes(nullptr) {
    int dim = calcularDimensao(n);
    alocar(dim, 0.0);
}

Terreno::Terreno(const Terreno& outro) : largura(0), profundidade(0), altitudes(nullptr) {
    if (outro.altitudes != nullptr && outro.largura > 0 && outro.profundidade > 0) {
        largura = outro.largura;
        profundidade = outro.profundidade;

        altitudes = new double*[profundidade];
        for (int r = 0; r < profundidade; r++) {
            altitudes[r] = new double[largura];
            for (int c = 0; c < largura; c++) {
                altitudes[r][c] = outro.altitudes[r][c];
            }
        }
    }
}

Terreno& Terreno::operator=(const Terreno& outro) {
    if (this != &outro) {
        liberar();
        if (outro.altitudes != nullptr && outro.largura > 0 && outro.profundidade > 0) {
            largura = outro.largura;
            profundidade = outro.profundidade;

            altitudes = new double*[profundidade];
            for (int r = 0; r < profundidade; r++) {
                altitudes[r] = new double[largura];
                for (int c = 0; c < largura; c++) {
                    altitudes[r][c] = outro.altitudes[r][c];
                }
            }
        }
    }
    return *this;
}

Terreno::~Terreno() {
    liberar();
}

int Terreno::obterLargura() const {
    return largura;
}

int Terreno::obterProfundidade() const {
    return profundidade;
}

double Terreno::obterAltitude(int lin, int col) const {
    if (altitudes == nullptr || lin < 0 || lin >= profundidade || col < 0 || col >= largura) {
        return 0.0;
    }
    return altitudes[lin][col];
}

void Terreno::definirAltitude(int lin, int col, double valor) {
    if (altitudes == nullptr || lin < 0 || lin >= profundidade || col < 0 || col >= largura) {
        return;
    }
    altitudes[lin][col] = valor;
}

double Terreno::deslocamentoAleatorio(double amplitude) const {
    if (amplitude <= 0.0) {
        return 0.0;
    }
    double normalizado = static_cast<double>(rand()) / static_cast<double>(RAND_MAX);
    return (normalizado * 2.0 - 1.0) * amplitude;
}

void Terreno::etapaDiamond(int linhaIni, int colIni, int tamanhoPasso, double deslocamentoMax) {
    int meio = tamanhoPasso / 2;
    int linCentro = linhaIni + meio;
    int colCentro = colIni + meio;

    double c1 = obterAltitude(linhaIni, colIni);
    double c2 = obterAltitude(linhaIni, colIni + tamanhoPasso);
    double c3 = obterAltitude(linhaIni + tamanhoPasso, colIni);
    double c4 = obterAltitude(linhaIni + tamanhoPasso, colIni + tamanhoPasso);

    double media = (c1 + c2 + c3 + c4) / 4.0;
    definirAltitude(linCentro, colCentro, media + deslocamentoAleatorio(deslocamentoMax));
}

void Terreno::etapaSquare(int linhaIni, int colIni, int tamanhoPasso, double deslocamentoMax) {
    int meio = tamanhoPasso / 2;
    int linFim = linhaIni + tamanhoPasso;
    int colFim = colIni + tamanhoPasso;

    int pontos[4][2] = {
        {linhaIni, colIni + meio}, // ponto superior
        {linhaIni + meio, colIni}, // ponto esquerdo
        {linhaIni + meio, colFim}, // ponto direito
        {linFim, colIni + meio}     // ponto inferior
    };

    for(int i = 0; i < 4; i++) {
        int r = pontos[i][0];
        int c = pontos[i][1];

        double soma = 0.0;
        int cont = 0;

        if (r - meio >= 0) { // ponto acima
            soma += obterAltitude(r - meio, c);
            cont++;
        }
        if (r + meio < profundidade) { // ponto abaixo
            soma += obterAltitude(r + meio, c);
            cont++;
        }
        if (c - meio >= 0) { // ponto à esquerda
            soma += obterAltitude(r, c - meio);
            cont++;
        }
        if (c + meio < largura) { // ponto à direita
            soma += obterAltitude(r, c + meio);
            cont++;
        }

        if (cont > 0) {
            double media = soma / static_cast<double>(cont);
            definirAltitude(r, c, media + deslocamentoAleatorio(deslocamentoMax));
        }
    }
}

void Terreno::gerarDiamondSquare(int n, double rugosidade, double deslocamentoInicial) {
    int dim = calcularDimensao(n);
    if (dim <= 0) {
        return;
    }

    if (dim != largura || dim != profundidade || altitudes == nullptr) {
        liberar();
        alocar(dim, 0.0);
    }

    if (deslocamentoInicial > 0.0) {
        definirAltitude(0, 0, deslocamentoAleatorio(deslocamentoInicial));
        definirAltitude(0, largura - 1, deslocamentoAleatorio(deslocamentoInicial));
        definirAltitude(profundidade - 1, 0, deslocamentoAleatorio(deslocamentoInicial));
        definirAltitude(profundidade - 1, largura - 1, deslocamentoAleatorio(deslocamentoInicial));
    }

    int tamanhoPasso = largura - 1;
    double deslocamentoMax = deslocamentoInicial;

    while (tamanhoPasso > 1) {
        for (int r = 0; r < profundidade - 1; r += tamanhoPasso) {
            for (int c = 0; c < largura - 1; c += tamanhoPasso) {
                etapaDiamond(r, c, tamanhoPasso, deslocamentoMax);
            }
        }

        for (int r = 0; r < profundidade - 1; r += tamanhoPasso) {
            for (int c = 0; c < largura - 1; c += tamanhoPasso) {
                etapaSquare(r, c, tamanhoPasso, deslocamentoMax);
            }
        }

        tamanhoPasso /= 2;
        deslocamentoMax *= rugosidade;
    }
}

bool Terreno::salvarEmArquivo(const string& nomeArquivo) const {
    if (altitudes == nullptr || largura <= 0 || profundidade <= 0) {
        return false;
    }

    ofstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        return false;
    }

    arquivo << profundidade << " " << largura << "\n";
    for (int r = 0; r < profundidade; ++r) {
        for (int c = 0; c < largura; ++c) {
            arquivo << altitudes[r][c];
            if (c < largura - 1) {
                arquivo << " ";
            }
        }
        arquivo << "\n";
    }

    arquivo.close();
    return !arquivo.fail();
}

bool Terreno::lerDeArquivo(const string& nomeArquivo) {
    ifstream arquivo(nomeArquivo);
    if (!arquivo.is_open()) {
        return false;
    }

    int novaProf = 0;
    int novaLarg = 0;
    if (!(arquivo >> novaProf >> novaLarg) || novaProf <= 0 || novaLarg <= 0) {
        return false;
    }

    if (novaProf != profundidade || novaLarg != largura || altitudes == nullptr) {
        liberar();
        profundidade = novaProf;
        largura = novaLarg;

        altitudes = new double*[profundidade];
        for (int r = 0; r < profundidade; ++r) {
            altitudes[r] = new double[largura];
        }
    }

    for (int r = 0; r < profundidade; ++r) {
        for (int c = 0; c < largura; ++c) {
            double val = 0.0;
            if (!(arquivo >> val)) {
                return false;
            }
            altitudes[r][c] = val;
        }
    }

    return true;
}
