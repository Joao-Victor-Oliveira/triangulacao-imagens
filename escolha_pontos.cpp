#pragma once

#include "controlador_fluxo.h"

static bool eh_canto(int linha, int coluna, int altura, int largura) {
    bool linha_da_borda  = linha == 0 || linha == altura - 1;
    bool coluna_da_borda = coluna == 0 || coluna == largura - 1;
    return linha_da_borda && coluna_da_borda;
}

Pontos escolher_pontos(const Matriz& normalizada, int altura, int largura, int numero_de_vertices) {
    Pontos vertices = {
        Point(0, 0),
        Point(largura - 1, 0),
        Point(0, altura - 1),
        Point(largura - 1, altura - 1),
    };

    double acumulado = 0;
    for (int linha = 0; linha < altura; ++linha) {
        bool indo_para_direita = linha % 2 == 0;

        for (int passo = 0; passo < largura; ++passo) {
            int coluna = indo_para_direita ? passo : largura - 1 - passo;
            acumulado += normalizada.at<double>(linha, coluna);

            bool canto_ja_colocado = eh_canto(linha, coluna, altura, largura);
            if (acumulado >= 1 && !canto_ja_colocado) {
                bool ja_tem_todos = static_cast<int>(vertices.size()) == numero_de_vertices;
                if (ja_tem_todos) return vertices;

                vertices.push_back(Point(coluna, linha));
                acumulado -= 1;
            }
        }
    }
    return vertices;
}
