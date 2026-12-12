#pragma once

#include <vector>

class Point {
public:
    Point(double x = 0, double y = 0) : coordenada_x(x), coordenada_y(y) {}

    double x() const { return coordenada_x; }
    double y() const { return coordenada_y; }

private:
    double coordenada_x;
    double coordenada_y;
};

class halfedge {
public:
    Point vertex;
    double valor;
    halfedge* twin;
    halfedge* next;
    halfedge* prev;

    halfedge(Point v, double valor = 0)
        : vertex(v), valor(valor), twin(nullptr), next(nullptr), prev(nullptr) {}

    halfedge(Point v, double valor, halfedge* t, halfedge* n, halfedge* p)
        : vertex(v), valor(valor), twin(t), next(n), prev(p) {}

    halfedge* next_edge() const;
    halfedge* previous_edge() const;
    halfedge* connect_to(halfedge* e);
    bool operator==(const halfedge* e) const;
    bool operator!=(const halfedge* e) const;
};

halfedge* add_edge(halfedge* e1, halfedge* e2);
halfedge* remove_edge(halfedge* e);
std::vector<halfedge*> all_halfedges(halfedge* start);
void destroy_halfedges(halfedge* start);
