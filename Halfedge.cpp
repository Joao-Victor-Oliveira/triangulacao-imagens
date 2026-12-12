#include "Halfedge.h"

#include <unordered_set>
#include <vector>

static bool same_point(const Point& first, const Point& second) {
    return first.x() == second.x() && first.y() == second.y();
}

static bool valid_cycle(const halfedge* start, const halfedge* target = nullptr) {
    if (!start) return false;
    std::unordered_set<const halfedge*> visited;
    const halfedge* current = start;
    do {
        if (!current || !current->next || !current->prev) return false;
        if (target && current == target) return true;
        if (!visited.insert(current).second) return false;
        current = current->next;
    } while (current != start);
    return !target;
}

static bool same_face(halfedge* first, halfedge* second) {
    return valid_cycle(first, second);
}

std::vector<halfedge*> all_halfedges(halfedge* start) {
    std::vector<halfedge*> component;
    if (!start) return component;

    std::vector<halfedge*> pending{start};
    std::unordered_set<halfedge*> visited;
    while (!pending.empty()) {
        halfedge* current = pending.back();
        pending.pop_back();
        if (!current || !visited.insert(current).second) continue;
        component.push_back(current);
        pending.push_back(current->next);
        pending.push_back(current->prev);
        pending.push_back(current->twin);
    }
    return component;
}

halfedge* add_edge(halfedge* e1, halfedge* e2) {
    if (!e1 || !e2 || e1 == e2 || !same_face(e1, e2) ||
        e1->next == e2 || e2->next == e1 || same_point(e1->vertex, e2->vertex)) {
        return nullptr;
    }
    halfedge* e1_prev = e1->prev;
    halfedge* e2_prev = e2->prev;
    halfedge* novo      = new halfedge(e1->vertex, e1->valor, nullptr, e2, e1_prev);
    halfedge* novo_twin = new halfedge(e2->vertex, e2->valor, novo, e1, e2_prev);
    novo->twin = novo_twin;

    e1_prev->next = novo;
    e2_prev->next = novo_twin;
    e1->prev = novo_twin;
    e2->prev = novo;
    return novo;
}

halfedge* remove_edge(halfedge* e) {
    if (!e || !e->twin || e->twin == e || !e->next || !e->prev ||
        e->twin->twin != e || !e->twin->next || !e->twin->prev) return nullptr;
    halfedge* twin = e->twin;
    halfedge* edge1 = e->prev;
    halfedge* edge2 = e->next;
    edge1->next = twin->next;
    twin->next->prev = edge1;
    twin->prev->next = edge2;
    edge2->prev = twin->prev;
    if (edge1->next == edge1) edge1->next = nullptr;
    if (edge2->prev == edge2) edge2->prev = nullptr;
    delete e;
    delete twin;
    return edge1;
}

void destroy_halfedges(halfedge* start) {
    for (halfedge* edge : all_halfedges(start)) delete edge;
}

halfedge* halfedge::next_edge() const { return next; }
halfedge* halfedge::previous_edge() const { return prev; }
halfedge* halfedge::connect_to(halfedge* e) { return add_edge(this, e); }

bool halfedge::operator==(const halfedge* e) const {
    return e && same_point(vertex, e->vertex);
}

bool halfedge::operator!=(const halfedge* e) const { return !(*this == e); }
