#pragma once

#include <cmath>

#include <opencv2/core.hpp>

#include "controlador_fluxo.h"
#include "interpolacao.cpp"

struct Plano {
    double constante;
    double inclinacao_x;
    double inclinacao_y;

    double valor_em(double x, double y) const {
        return constante + inclinacao_x * x + inclinacao_y * y;
    }
};

static Plano ajustar_plano(const Triangulo& triangulo, const Matriz& original) {
    cv::Matx33d somas_das_coordenadas = cv::Matx33d::zeros();
    cv::Vec3d somas_com_intensidade = cv::Vec3d::all(0);

    para_cada_pixel_dentro(triangulo, original, [&](int x, int y, [[maybe_unused]] const Pesos& pesos) {
        cv::Vec3d termos(1, x, y);
        double intensidade = original.at<uchar>(y, x);
        somas_das_coordenadas += termos * termos.t();
        somas_com_intensidade += termos * intensidade;
    });

    cv::Vec3d coeficientes;
    cv::solve(somas_das_coordenadas, somas_com_intensidade, coeficientes, cv::DECOMP_SVD);
    return {coeficientes[0], coeficientes[1], coeficientes[2]};
}

void interpolar_minimos_quadrados(const Triangulo& triangulo, const Matriz& original, Matriz& saida) {
    Plano plano = ajustar_plano(triangulo, original);

    para_cada_pixel_dentro(triangulo, saida, [&](int x, int y, [[maybe_unused]] const Pesos& pesos) {
        saida.at<uchar>(y, x) = cv::saturate_cast<uchar>(std::lround(plano.valor_em(x, y)));
    });
}
