#include "mapa.h"
#include <cmath>

int limitarCanalRGB(double valor) {
    if (valor < 0.0) return 0;
    if (valor > 255.0) return 255;
    return static_cast<int>(std::round(valor));
}

Imagem gerarImagemMapa(const Terreno& terreno, const Paleta& paleta, bool aplicarSombreamento, double fatorSombra) {
    int largura = terreno.obterLargura();
    int profundidade = terreno.obterProfundidade();

    if(largura <= 0 || profundidade <= 0) {
        return Imagem();
    }
    
    Imagem imagem(largura, profundidade);
    int totalCores = paleta.obterQuantidade();
    if (totalCores < 2) {
        return imagem;
    }

    double minAlt = terreno.obterAltitude(0, 0);
    double maxAlt = terreno.obterAltitude(0, 0);

    for (int r = 0; r < profundidade; r++) {
        for (int c = 0; c < largura; c++) {
            double alt = terreno.obterAltitude(r, c);
            if (alt < minAlt) minAlt = alt;
            if (alt > maxAlt) maxAlt = alt;
        }
    }

    double amplitudeAlt = maxAlt - minAlt;

    for (int r = 0; r < profundidade; r++) {
        for (int c = 0; c < largura; c++) {
            double altAtual = terreno.obterAltitude(r, c);

            int indiceCor = 0;
            if (amplitudeAlt > 0.0 && totalCores > 1) {
                double normalizado = (altAtual - minAlt) / amplitudeAlt;
                indiceCor = static_cast<int>(normalizado * (totalCores));
                if (indiceCor >= totalCores) {
                    indiceCor = totalCores - 1;
                }
                if (indiceCor < 0) {
                    indiceCor = 0;
                }
            }

            Cor corBase = paleta.obterCor(indiceCor);
            Pixel pixel = corBase;

            if (aplicarSombreamento && r > 0 && c > 0) {
                double altNoroeste = terreno.obterAltitude(r - 1, c - 1);
                if (altAtual < altNoroeste) {
                    pixel.r = limitarCanalRGB(static_cast<int>(round(corBase.r * fatorSombra)));
                    pixel.g = limitarCanalRGB(static_cast<int>(round(corBase.g * fatorSombra)));
                    pixel.b = limitarCanalRGB(static_cast<int>(round(corBase.b * fatorSombra)));
                }
            }

            imagem.definePixel(c, r, pixel);
        }
    }

    return imagem;
}