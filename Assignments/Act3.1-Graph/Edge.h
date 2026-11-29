# pragma once //es lo mismo que el ifndef pero se usa mas para estructuras
#include <string> 

using namespace std;

struct Edge {
    string source;
    string target;
    int weight;
    Edge() : source(""), target(""), weight(0) {};

};