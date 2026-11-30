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

// Limpio el estado de entrada cuando se recibe un dato incorrecto,
// para poder solicitar nuevamente la información sin detener el programa.
static void limpiarEntrada() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

//elimino espacios y saltos de linea 
static std::string recortarEspacios(const std::string& s) {
    size_t inicio = 0;
    while (inicio < s.size() && (s[inicio] == ' ' || s[inicio] == '\t' || s[inicio] == '\r' || s[inicio] == '\n')) {
        inicio++;
    }
    size_t fin = s.size();
    while (fin > inicio && (s[fin - 1] == ' ' || s[fin - 1] == '\t' || s[fin - 1] == '\r' || s[fin - 1] == '\n')) {
        fin--;
    }
    return s.substr(inicio, fin - inicio);
}

//validar fechas de febrero para ver si es bisiesto el año 
static bool esBisiesto(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int diasEnMes(int monthNum, int year) {
    if (monthNum == 1 || monthNum == 3 || monthNum == 5 || monthNum == 7 ||
        monthNum == 8 || monthNum == 10 || monthNum == 12) {
        return 31;
    }
    if (monthNum == 4 || monthNum == 6 || monthNum == 9 || monthNum == 11) {
        return 30;
    }
    if (monthNum == 2) {
        return esBisiesto(year) ? 29 : 28;
    }
    return 0;
}

//formato de hora y después revisar que esten dentro de los rangos permitidos
static bool validarHora(const std::string& t) {
    if (t.size() != 8 || t[2] != ':' || t[5] != ':') return false;
    for (size_t i = 0; i < t.size(); ++i) {
        if (i == 2 || i == 5) continue;
        if (t[i] < '0' || t[i] > '9') return false;
    }
    int hh = std::stoi(t.substr(0, 2));
    int mm = std::stoi(t.substr(3, 2));
    int ss = std::stoi(t.substr(6, 2));
    return (hh >= 0 && hh <= 23) && (mm >= 0 && mm <= 59) && (ss >= 0 && ss <= 59);
}

//busco el valor de la llave en el string que representa al objeto JSON
// distingo entre valores de texto sin comillas para recuperar datos 
static std::string extraerValorJson(const std::string& objStr, const std::string& key, bool& found) {
    found = false;
    std::string buscar = "\"" + key + "\"";
    size_t posKey = objStr.find(buscar);
    if (posKey == std::string::npos) return "";

    size_t posColon = objStr.find(':', posKey + buscar.size());
    if (posColon == std::string::npos) return "";

    size_t posVal = posColon + 1;
    while (posVal < objStr.size() && (objStr[posVal] == ' ' || objStr[posVal] == '\t' || objStr[posVal] == '\n' || objStr[posVal] == '\r')) {
        posVal++;
    }
    if (posVal >= objStr.size()) return "";

    if (objStr[posVal] == '"') {
        size_t endQuote = posVal + 1;
        while (endQuote < objStr.size()) {
            if (objStr[endQuote] == '\\' && endQuote + 1 < objStr.size()) {
                endQuote += 2;
                continue;
            }
            if (objStr[endQuote] == '"') {
                found = true;
                return objStr.substr(posVal + 1, endQuote - (posVal + 1));
            }
            endQuote++;
        }
        return "";
    } else {
        size_t endPos = posVal;
        while (endPos < objStr.size() && objStr[endPos] != ',' && objStr[endPos] != '}' && objStr[endPos] != '\n' && objStr[endPos] != '\r') {
            endPos++;
        }
        std::string raw = recortarEspacios(objStr.substr(posVal, endPos - posVal));
        if (raw.empty() || raw == "null") return "";
        found = true;
        return raw;
    }
}

// revisar que la cadena contenga solo digistos y un posible signo 
// antes de convertir a entero
static bool esEnteroPuro(const std::string& s, int& outVal) {
    if (s.empty()) return false;
    size_t i = 0;
    if (s[0] == '-' || s[0] == '+') i = 1;
    if (i == s.size()) return false;
    for (; i < s.size(); ++i) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    try {
        outVal = std::stoi(s);
        return true;
    } catch (...) {
        return false;
    }
}