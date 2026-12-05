# pragma once //es lo mismo que el ifndef pero se usa mas para estructuras
#include <string> 
#include <stdexcept>

template <typename T>
struct Edge {
    T source;
    T target;
    int weight;

    Edge() : source(T()), target(T()), weight(0) {}
    Edge(T src, T tgt, int w) : source(src), target(tgt), weight(w) {}
};