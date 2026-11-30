//Daniela Chavez Ibarra
// A00843645

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>
#include <chrono>
#include <cmath>
#include <limits>
#include <algorithm>
#include "../include/Registro.h"
#include "../include/Heap.h"
#include "../include/HeapSort.h"
#include "../include/BST.h"

//comparador para ordenar los registros de mayor a menor
//vieneAntesQue es para conservar el criterio de orden de la clase Registro
struct MaxRegComp {
    bool operator()(const Registro& a, const Registro& b) const {
        return b.vieneAntesQue(a);
    }
};

// comparador con el mismo criterio. invierte el orden para obtener los registrps de menor a mayor
struct MinRegComp {
    bool operator()(const Registro& a, const Registro& b) const {
        return a.vieneAntesQue(b);
    }
};

//guarda la info que necesito para identificar cada IP
//tambien para conocer cuantas veces aparece dentro de los registros
struct TopIPItem {
    uint32_t ipNum;
    std::string ipStr;
    int count;
};

//para obtener las IP mas frecuentes, doy prioridad a la que tenga mas apariciones
//si hay dos con la misma frecuencia uso el valor numerico para ordenarlas
// Mayor prioridad para el que tenga mayor count, si empatan, menor ipNum va primero
struct TopIPMaxComp {
    bool operator()(const TopIPItem& a, const TopIPItem& b) const {
        if (a.count != b.count) return a.count > b.count;
        return a.ipNum < b.ipNum;
    }
};

