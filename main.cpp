#include <cstdlib>
#include <iostream>
#include <string>

#include "controlador_fluxo.h"
#include "normalizacao.cpp"
#include "escolha_pontos.cpp"
#include "delaunay.cpp"
#include "interpolacao.cpp"
#include "interpolacao_minimos_quadrados.cpp"

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " <caminho_imagem> <numero_de_vertices>\n";
        return EXIT_FAILURE;
    }

    std::string caminho_imagem = argv[1];
    int numero_de_vertices = std::atoi(argv[2]);

    controlador_fluxo fluxo(caminho_imagem, numero_de_vertices);
    fluxo.set_algoritmo_normalizacao(normalizar);
    fluxo.set_algoritmo_escolha(escolher_pontos);
    fluxo.set_algoritmo_delaunay(delaunay_incremental);
    fluxo.set_algoritmo_interpolacao(interpolar);
    fluxo.set_caminho_saida("output.png");

    return fluxo.iniciar() ? EXIT_SUCCESS : EXIT_FAILURE;
}
