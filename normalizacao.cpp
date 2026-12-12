#pragma once

#include "controlador_fluxo.h"

Matriz normalizar(const Matriz& laplaciano, int numero_de_vertices) {
    Matriz intensidade_das_bordas = cv::abs(laplaciano);
    intensidade_das_bordas.convertTo(intensidade_das_bordas, CV_64F);

    double soma_total = cv::sum(intensidade_das_bordas)[0];
    if (soma_total == 0) {
        return Matriz::zeros(intensidade_das_bordas.size(), CV_64F);
    }

    int vertices_a_distribuir = numero_de_vertices - 3;
    return intensidade_das_bordas * vertices_a_distribuir / soma_total;
}
