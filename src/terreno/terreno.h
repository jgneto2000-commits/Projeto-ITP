#pragma once

#include <string>

class Terreno {
private:
    int largura; //Quantidade de colunas da matriz
    int profundidade; //Quantidade de linhas da matriz
    double** altitudes; //Matriz bidimensional alocada dinamicaente [profundidade][largura]

    void alocar(int dimensao, double valorInicial = 0.0); //Aloca dinamicamente a matriz quadrada e inicializa com valorInicial
    void liberar(); //Libera a memória alocada para a matriz de altitudes

    void etapaDiamond(int linhaInicial, int colunaInicial, int tamanhoPasso, double deslocamentoMaximo); //Calcula e define o ponto central a partir dos 4 contos diagonais.
    void etapaSquare(int linhaInicial, int colunaInicial, int tamanhoPasso, double deslocamentoMaximo); // Calcula e define os pontos médios das bordas a partir dos vizinhos ortogonais
    double deslocamentoAleatorio(double amplitude) const; //Gera um deslocamento aleatório no intervalo [-amplitude, amplitude]

public:
    Terreno(); //Construtor padrão
    explicit Terreno(int n); //Construtor que cria um terreno quadrado de dimensão 2^n + 1
    Terreno(const Terreno& outro); //Construtor de cópia
    Terreno& operator=(const Terreno& outro); //Operador de atribuição
    ~Terreno(); //Destrutor que libera a memória alocada para a matriz de altitudes

    int obterLargura() const; //Retorna a largura (quantidade de colunas) do terreno
    int obterProfundidade() const; //Retorna a profundidade (quantidade de linhas) do terreno
    double obterAltitude(int lin, int col) const; //Consulta a altitude na cordenada (lin, col).
    void definirAltitude(int lin, int col, double valor); //Define a altitude na cordenada (lin, col).

    void gerarDiamondSquare(int n, double rugosidade, double deslocamentoinicial = 10.0); //Gera o mapa de altitudes usando o algoritmo Diamond-Square.

    bool salvarEmArquivo(const std::string& nomeArquivo) const; //Salva as dimensões e a matriz de altitudes em um arquivo de texto.
    bool lerDeArquivo(const std::string& nomeArquivo); //Lê as dimensões e a matriz de altitudes de um arquivo de texto, redimensionando de necessário.
};
