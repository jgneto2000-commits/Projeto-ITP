#pragma once

#include "../imagem/imagem.h"
#include "../paleta/paleta.h"
#include "../terreno/terreno.h"

int limitarCanalRGB(double valor); // Limita o valor de um canal RGB para o intervalo [0, 255]

Imagem gerarImagemMapa(const Terreno& terreno, const Paleta& paleta, bool aplicarSombreamento = true, double fatorSombra = 0.5); // Gera uma imagem do mapa a partir do terreno e da paleta, com opção de aplicar sombreamento