#pragma once

#include <algorithm>
#include <cmath>
#include <functional>

#include "controlador_fluxo.h"

struct Pesos {
    double a;
    double b;
    double c;
};

static double area_com_sinal(const Point& p, const Point& q, const Point& r) {
    return (q.x() - p.x()) * (r.y() - p.y()) - (q.y() - p.y()) * (r.x() - p.x());
}

using AcaoNoPixel = std::function<void(int x, int y, const Pesos& pesos)>;

static void para_cada_pixel_dentro(const Triangulo& triangulo, const Matriz& imagem, const AcaoNoPixel& acao) {
    const Point& pa = triangulo.a->vertex;
    const Point& pb = triangulo.b->vertex;
    const Point& pc = triangulo.c->vertex;

    double area_total = area_com_sinal(pa, pb, pc);
    if (area_total == 0) return;

    int x_minimo = std::max(0, static_cast<int>(std::floor(std::min({pa.x(), pb.x(), pc.x()}))));
    int x_maximo = std::min(imagem.cols - 1, static_cast<int>(std::ceil(std::max({pa.x(), pb.x(), pc.x()}))));
    int y_minimo = std::max(0, static_cast<int>(std::floor(std::min({pa.y(), pb.y(), pc.y()}))));
    int y_maximo = std::min(imagem.rows - 1, static_cast<int>(std::ceil(std::max({pa.y(), pb.y(), pc.y()}))));

    const double tolerancia = 1e-9;
    for (int y = y_minimo; y <= y_maximo; ++y) {
        for (int x = x_minimo; x <= x_maximo; ++x) {
            Point pixel(x, y);
            Pesos pesos;
            pesos.a = area_com_sinal(pixel, pb, pc) / area_total;
            pesos.b = area_com_sinal(pa, pixel, pc) / area_total;
            pesos.c = 1 - pesos.a - pesos.b;

            bool dentro = pesos.a >= -tolerancia && pesos.b >= -tolerancia && pesos.c >= -tolerancia;
            if (dentro) acao(x, y, pesos);
        }
    }
}

void interpolar(const Triangulo& triangulo, [[maybe_unused]] const Matriz& original, Matriz& saida) {
    para_cada_pixel_dentro(triangulo, saida, [&](int x, int y, const Pesos& pesos) {
        double intensidade = pesos.a * triangulo.a->valor
                           + pesos.b * triangulo.b->valor
                           + pesos.c * triangulo.c->valor;
        saida.at<uchar>(y, x) = cv::saturate_cast<uchar>(std::lround(intensidade));
    });
}
