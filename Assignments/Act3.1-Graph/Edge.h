#pragma once

#include <string>

using namespace std;

template <typename T>
struct Edge {
    T source;
    T target;
    int weight;

    Edge() : weight(0) {}

    Edge(T source, T target, int weight) {
        this->source = source;
        this->target = target;
        this->weight = weight;
    }
};