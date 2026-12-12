#pragma once

#include <functional>
#include <string>
#include <vector>

#include <opencv2/core.hpp>

#include "Halfedge.h"

using Matriz = cv::Mat;
using Pontos = std::vector<Point>;

struct Triangulo {
    const halfedge* a;
    const halfedge* b;
    const halfedge* c;
};
using Triangulos = std::vector<Triangulo>;

using AlgoritmoNormalizacao = std::function<Matriz(const Matriz& laplaciano, int numero_de_vertices)>;
using AlgoritmoEscolha      = std::function<Pontos(const Matriz& normalizada, int altura, int largura, int numero_de_vertices)>;
using AlgoritmoDelaunay     = std::function<halfedge*(const Pontos& pontos, int altura, int largura)>;
using AlgoritmoInterpolacao = std::function<void(const Triangulo& triangulo, const Matriz& original, Matriz& saida)>;

class controlador_fluxo {
public:
    controlador_fluxo(std::string caminho_imagem, int numero_de_vertices);
    ~controlador_fluxo();

    controlador_fluxo(const controlador_fluxo&) = delete;
    controlador_fluxo& operator=(const controlador_fluxo&) = delete;

    void set_algoritmo_normalizacao(AlgoritmoNormalizacao algoritmo);
    void set_algoritmo_escolha(AlgoritmoEscolha algoritmo);
    void set_algoritmo_delaunay(AlgoritmoDelaunay algoritmo);
    void set_algoritmo_interpolacao(AlgoritmoInterpolacao algoritmo);
    void set_caminho_saida(std::string caminho);

    bool iniciar();

private:
    bool todos_algoritmos_definidos() const;
    bool ler_imagem_original();
    Pontos escolher_vertices();
    bool triangular(const Pontos& vertices);
    void guardar_valores_dos_pixels();
    double valor_do_pixel(const Point& ponto) const;
    Triangulos separar_triangulos() const;
    Matriz rasterizar(const Triangulos& triangulos);
    bool salvar(const Matriz& imagem_aproximada);
    void liberar_triangulacao();

    static double calcular_rmse(const Matriz& original, const Matriz& aproximada);

    std::string caminho_imagem;
    std::string caminho_saida = "saida/output.png";
    int numero_de_vertices;

    AlgoritmoNormalizacao normalizacao;
    AlgoritmoEscolha      escolha;
    AlgoritmoDelaunay     delaunay;
    AlgoritmoInterpolacao interpolacao;

    Matriz imagem_original;
    halfedge* triangulacao = nullptr;
};
