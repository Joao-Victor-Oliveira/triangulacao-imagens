#include "controlador_fluxo.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <unordered_set>
#include <utility>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>



bool controlador_fluxo::iniciar() {
    if (!todos_algoritmos_definidos()) {
        std::cerr << "Erro: defina todos os algoritmos antes de iniciar.\n";
        return false;
    }
    if (numero_de_vertices < 4) {
        std::cerr << "Erro: sao necessarios pelo menos 4 vertices (os cantos da imagem).\n";
        return false;
    }
    if (!ler_imagem_original()) {
        std::cerr << "Erro: nao foi possivel ler a imagem '" << caminho_imagem << "'.\n";
        return false;
    }

    Pontos vertices = escolher_vertices();
    if (vertices.size() < 3) {
        std::cerr << "Erro: sao necessarios pelo menos 3 vertices.\n";
        return false;
    }
    if (!triangular(vertices)) {
        std::cerr << "Erro: a triangulacao falhou.\n";
        return false;
    }
    guardar_valores_dos_pixels();

    Triangulos triangulos = separar_triangulos();
    if (triangulos.empty()) {
        std::cerr << "Erro: a triangulacao nao tem nenhum triangulo.\n";
        return false;
    }

    Matriz imagem_aproximada = rasterizar(triangulos);
    if (!salvar(imagem_aproximada)) {
        std::cerr << "Erro: nao foi possivel salvar '" << caminho_saida << "'.\n";
        return false;
    }

    std::cout << "RMSE: " << calcular_rmse(imagem_original, imagem_aproximada) << '\n';
    return true;
}





controlador_fluxo::controlador_fluxo(std::string caminho_imagem, int numero_de_vertices)
    : caminho_imagem(std::move(caminho_imagem)), numero_de_vertices(numero_de_vertices) {}

controlador_fluxo::~controlador_fluxo() {
    liberar_triangulacao();
}

void controlador_fluxo::set_algoritmo_normalizacao(AlgoritmoNormalizacao algoritmo) {
    normalizacao = std::move(algoritmo);
}

void controlador_fluxo::set_algoritmo_escolha(AlgoritmoEscolha algoritmo) {
    escolha = std::move(algoritmo);
}

void controlador_fluxo::set_algoritmo_delaunay(AlgoritmoDelaunay algoritmo) {
    delaunay = std::move(algoritmo);
}

void controlador_fluxo::set_algoritmo_interpolacao(AlgoritmoInterpolacao algoritmo) {
    interpolacao = std::move(algoritmo);
}

void controlador_fluxo::set_caminho_saida(std::string caminho) {
    caminho_saida = std::move(caminho);
}


bool controlador_fluxo::todos_algoritmos_definidos() const {
    return normalizacao && escolha && delaunay && interpolacao;
}

bool controlador_fluxo::ler_imagem_original() {
    imagem_original = cv::imread(caminho_imagem, cv::IMREAD_GRAYSCALE);
    return !imagem_original.empty();
}

Pontos controlador_fluxo::escolher_vertices() {
    const int altura  = imagem_original.rows;
    const int largura = imagem_original.cols;

    Matriz laplaciano;
    cv::Laplacian(imagem_original, laplaciano, CV_32F);

    Matriz laplaciano_normalizado = normalizacao(laplaciano, numero_de_vertices);
    return escolha(laplaciano_normalizado, altura, largura, numero_de_vertices);
}

bool controlador_fluxo::triangular(const Pontos& vertices) {
    liberar_triangulacao();
    triangulacao = delaunay(vertices, imagem_original.rows, imagem_original.cols);
    return triangulacao != nullptr;
}

void controlador_fluxo::guardar_valores_dos_pixels() {
    for (halfedge* aresta : all_halfedges(triangulacao)) {
        aresta->valor = valor_do_pixel(aresta->vertex);
    }
}

double controlador_fluxo::valor_do_pixel(const Point& ponto) const {
    int linha  = std::clamp(static_cast<int>(std::lround(ponto.y())), 0, imagem_original.rows - 1);
    int coluna = std::clamp(static_cast<int>(std::lround(ponto.x())), 0, imagem_original.cols - 1);
    return imagem_original.at<uchar>(linha, coluna);
}

Triangulos controlador_fluxo::separar_triangulos() const {
    Triangulos triangulos;
    std::unordered_set<const halfedge*> ja_visitadas;

    for (halfedge* inicio : all_halfedges(triangulacao)) {
        if (ja_visitadas.count(inicio)) continue;

        std::vector<const halfedge*> face;
        const halfedge* atual = inicio;
        do {
            ja_visitadas.insert(atual);
            face.push_back(atual);
            atual = atual->next;
        } while (atual && atual != inicio && !ja_visitadas.count(atual));

        bool eh_triangulo = face.size() == 3 && atual == inicio;
        if (eh_triangulo) triangulos.push_back({face[0], face[1], face[2]});
    }
    return triangulos;
}

Matriz controlador_fluxo::rasterizar(const Triangulos& triangulos) {
    Matriz imagem_aproximada = Matriz::zeros(imagem_original.rows, imagem_original.cols, CV_8UC1);
    for (const Triangulo& triangulo : triangulos) {
        interpolacao(triangulo, imagem_original, imagem_aproximada);
    }
    return imagem_aproximada;
}

bool controlador_fluxo::salvar(const Matriz& imagem_aproximada) {
    return cv::imwrite(caminho_saida, imagem_aproximada);
}

void controlador_fluxo::liberar_triangulacao() {
    if (triangulacao) {
        destroy_halfedges(triangulacao);
        triangulacao = nullptr;
    }
}

double controlador_fluxo::calcular_rmse(const Matriz& original, const Matriz& aproximada) {
    Matriz original_double, aproximada_double, diferenca;
    original.convertTo(original_double, CV_64F);
    aproximada.convertTo(aproximada_double, CV_64F);

    cv::subtract(original_double, aproximada_double, diferenca);
    double media_dos_quadrados = cv::mean(diferenca.mul(diferenca))[0];
    return std::sqrt(media_dos_quadrados);
}
