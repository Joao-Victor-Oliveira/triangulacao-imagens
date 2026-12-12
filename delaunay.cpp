#pragma once

#include <vector>

#include "controlador_fluxo.h"

enum class Posicao { dentro_do_triangulo, sobre_aresta, sobre_vertice };

struct Localizacao {
    halfedge* aresta;
    Posicao posicao;
};

static double left(const Point& a, const Point& b, const Point& c) {
    return (b.x() - a.x()) * (c.y() - a.y()) - (b.y() - a.y()) * (c.x() - a.x());
}

static bool in_circle(const Point& a, const Point& b, const Point& c, const Point& d) {
    double adx = a.x() - d.x(), ady = a.y() - d.y();
    double bdx = b.x() - d.x(), bdy = b.y() - d.y();
    double cdx = c.x() - d.x(), cdy = c.y() - d.y();

    double determinante = (adx * adx + ady * ady) * (bdx * cdy - cdx * bdy)
                        + (bdx * bdx + bdy * bdy) * (cdx * ady - adx * cdy)
                        + (cdx * cdx + cdy * cdy) * (adx * bdy - bdx * ady);
    return determinante > 0;
}

static const Point& destino(const halfedge* aresta) {
    return aresta->next->vertex;
}

static bool eh_triangulo(const halfedge* aresta) {
    return aresta->next->next->next == aresta;
}

static halfedge* criar_aresta(const Point& origem, const Point& fim) {
    halfedge* ida   = new halfedge(origem);
    halfedge* volta = new halfedge(fim);
    ida->twin = volta;
    volta->twin = ida;
    return ida;
}

static void ligar_ciclo(const std::vector<halfedge*>& ciclo) {
    for (size_t i = 0; i < ciclo.size(); ++i) {
        halfedge* atual   = ciclo[i];
        halfedge* proxima = ciclo[(i + 1) % ciclo.size()];
        atual->next = proxima;
        proxima->prev = atual;
    }
}

static halfedge* retangulo_inicial(const Point& a, const Point& b, const Point& c, const Point& d) {
    halfedge* ab = criar_aresta(a, b);
    halfedge* bc = criar_aresta(b, c);
    halfedge* cd = criar_aresta(c, d);
    halfedge* da = criar_aresta(d, a);
    halfedge* ac = criar_aresta(a, c);

    ligar_ciclo({ab, bc, ac->twin});
    ligar_ciclo({ac, cd, da});
    ligar_ciclo({ab->twin, da->twin, cd->twin, bc->twin});
    return ab;
}

static Localizacao localizar(halfedge* triangulo_inicial, const Point& p) {
    halfedge* triangulo = triangulo_inicial;

    while (true) {
        halfedge* aresta_para_atravessar = nullptr;
        halfedge* aresta_colinear = nullptr;
        int arestas_colineares = 0;

        halfedge* aresta = triangulo;
        for (int lado = 0; lado < 3; ++lado, aresta = aresta->next) {
            double lado_de_p = left(aresta->vertex, destino(aresta), p);
            if (lado_de_p < 0) {
                aresta_para_atravessar = aresta;
                break;
            }
            if (lado_de_p == 0) {
                aresta_colinear = aresta;
                ++arestas_colineares;
            }
        }

        if (aresta_para_atravessar) {
            triangulo = aresta_para_atravessar->twin;
            continue;
        }
        if (arestas_colineares == 2) return {triangulo, Posicao::sobre_vertice};
        if (arestas_colineares == 1) return {aresta_colinear, Posicao::sobre_aresta};
        return {triangulo, Posicao::dentro_do_triangulo};
    }
}

static void flip_edge(halfedge* aresta) {
    halfedge* gemea = aresta->twin;
    halfedge* bc = aresta->next;
    halfedge* ca = aresta->prev;
    halfedge* ad = gemea->next;
    halfedge* db = gemea->prev;

    aresta->vertex = db->vertex;
    gemea->vertex  = ca->vertex;

    ligar_ciclo({ad, aresta, ca});
    ligar_ciclo({db, bc, gemea});
}

static void legalizar(halfedge* aresta) {
    halfedge* gemea = aresta->twin;
    if (!eh_triangulo(gemea)) return;

    const Point& a = aresta->vertex;
    const Point& b = destino(aresta);
    const Point& ponto_novo = aresta->prev->vertex;
    const Point& oposto = gemea->prev->vertex;
    if (!in_circle(a, b, ponto_novo, oposto)) return;

    halfedge* ad = gemea->next;
    halfedge* db = gemea->prev;
    flip_edge(aresta);
    legalizar(ad);
    legalizar(db);
}

static void dividir_triangulo(halfedge* ab, const Point& p) {
    halfedge* bc = ab->next;
    halfedge* ca = bc->next;

    halfedge* ap = criar_aresta(ab->vertex, p);
    halfedge* bp = criar_aresta(bc->vertex, p);
    halfedge* cp = criar_aresta(ca->vertex, p);

    ligar_ciclo({ab, bp, ap->twin});
    ligar_ciclo({bc, cp, bp->twin});
    ligar_ciclo({ca, ap, cp->twin});

    legalizar(ab);
    legalizar(bc);
    legalizar(ca);
}

static void dividir_aresta(halfedge* ab, const Point& p) {
    halfedge* ba = ab->twin;
    halfedge* bc = ab->next;
    halfedge* ca = ab->prev;
    halfedge* depois_de_ba = ba->next;
    halfedge* antes_de_ba  = ba->prev;
    bool tem_triangulo_do_outro_lado = eh_triangulo(ba);

    halfedge* pa = new halfedge(p);
    halfedge* pb = new halfedge(p);
    ab->twin = pa;  pa->twin = ab;
    ba->twin = pb;  pb->twin = ba;

    halfedge* pc = criar_aresta(p, ca->vertex);
    ligar_ciclo({ab, pc, ca});
    ligar_ciclo({pb, bc, pc->twin});

    if (tem_triangulo_do_outro_lado) {
        halfedge* ad = depois_de_ba;
        halfedge* db = antes_de_ba;
        halfedge* pd = criar_aresta(p, db->vertex);
        ligar_ciclo({ba, pd, db});
        ligar_ciclo({pa, ad, pd->twin});
        legalizar(ad);
        legalizar(db);
    } else {
        ba->next = pa;          pa->prev = ba;
        pa->next = depois_de_ba; depois_de_ba->prev = pa;
    }

    legalizar(bc);
    legalizar(ca);
}

halfedge* delaunay_incremental(const Pontos& pontos, int altura, int largura) {
    if (altura < 2 || largura < 2) return nullptr;

    halfedge* ultimo_triangulo = retangulo_inicial(
        Point(0, 0), Point(largura - 1, 0), Point(largura - 1, altura - 1), Point(0, altura - 1));

    for (const Point& p : pontos) {
        Localizacao local = localizar(ultimo_triangulo, p);
        switch (local.posicao) {
            case Posicao::sobre_vertice:       continue;
            case Posicao::sobre_aresta:        dividir_aresta(local.aresta, p); break;
            case Posicao::dentro_do_triangulo: dividir_triangulo(local.aresta, p); break;
        }
        ultimo_triangulo = local.aresta;
    }
    return ultimo_triangulo;
}
