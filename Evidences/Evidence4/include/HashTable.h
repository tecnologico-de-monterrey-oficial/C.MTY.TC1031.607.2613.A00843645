#ifndef hashTable_h
#define hashTable_h

#include <cstddef>
#include <list>
#include <string>
#include <utility>
#include <vector>

using namespace std;

enum class TipoFuncionHash {
    POLINOMIAL_HORNER_31,
    PRIMER_CARACTER_MOD_M
};

struct EntradaHashCiudad {
    string claveNormalizada;
    int indiceVertice = -1;
};

struct ResultadoBusquedaHash {
    bool encontrada = false;
    int indiceVertice = -1;
    int comparaciones = 0;
};

struct EstadisticasTablaHash {
    int m = 0;
    int n = 0;
    double factorCarga = 0.0;
    int casillasVacias = 0;
    int listaMasLarga = 0;
    int totalRehashes = 0;
    double promedioComparacionesExitosas = 0.0;
};

class TablaHashCiudades {
private:
    int m;
    int n;
    int totalRehashes;
    TipoFuncionHash tipoHash;
    vector<list<EntradaHashCiudad>> tabla;

    static bool esPrimo(int num);
    static int siguientePrimoMayorIgual(int minimo);
    int calcularHash(const string& clave, int tamTabla) const;
    void rehashAlSiguientePrimo();

public:
    explicit TablaHashCiudades(int capacidadInicial = 11,
                               TipoFuncionHash funcion = TipoFuncionHash::POLINOMIAL_HORNER_31);

    void setTipoFuncionHash(TipoFuncionHash funcion);
    TipoFuncionHash getTipoFuncionHash() const { return tipoHash; }

    // Inserta si no existe. Devuelve true si se inserto nueva clave o si ya existia sin duplicar
    // Si ya existia actualiza o conserva el indice (no duplica))
    bool insertar(const string& claveNormalizada, int indiceVertice, int* comparaciones = nullptr);

    // Busca una clave normalizada y reporta indice + numero de comparaciones realizadas.
    ResultadoBusquedaHash buscar(const string& claveNormalizada) const;

    // Reconstruye la tabla con nuevo tamaño
    void rehashManual(int nuevoM);

    EstadisticasTablaHash obtenerEstadisticas() const;

    int getM() const { return m; }
    int getN() const { return n; }
    int getTotalRehashes() const { return totalRehashes; }
};

bool TablaHashCiudades::esPrimo(int num) {
    if (num < 2) return false;
    if (num == 2 || num == 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    for (int i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

int TablaHashCiudades::siguientePrimoMayorIgual(int minimo) {
    int cand = (minimo < 2) ? 2 : minimo;
    while (!esPrimo(cand)) {
        cand++;
    }
    return cand;
}

int TablaHashCiudades::calcularHash(const string& clave, int tamTabla) const {
    if (tamTabla <= 0) return 0;

    if (tipoHash == TipoFuncionHash::PRIMER_CARACTER_MOD_M) {
        if (clave.empty()) return 0;
        unsigned char primero = static_cast<unsigned char>(clave[0]);
        return static_cast<int>(primero) % tamTabla;
    }

    // Funcion hash polinomial base 31 con metodo de Horner aplicando mod m en cada paso
    long long h = 0;
    size_t mod64 = static_cast<size_t>(tamTabla);
    for (size_t i = 0; i < clave.size(); i++) {
        unsigned char c = static_cast<unsigned char>(clave[i]);
        h = ((h * 31LL) + static_cast<long long>(c)) % static_cast<long long>(mod64);
    }
    if (h < 0) {
        h += static_cast<long long>(mod64);
    }
    return static_cast<int>(h);
}

TablaHashCiudades::TablaHashCiudades(int capacidadInicial, TipoFuncionHash funcion)
    : m(capacidadInicial > 0 ? capacidadInicial : 11),
      n(0),
      totalRehashes(0),
      tipoHash(funcion),
      tabla(m) {}

void TablaHashCiudades::setTipoFuncionHash(TipoFuncionHash funcion) {
    tipoHash = funcion;
}

void TablaHashCiudades::rehashManual(int nuevoM) {
    if (nuevoM <= 0) return;

    vector<list<EntradaHashCiudad>> nuevaTabla(nuevoM);
    int nuevoN = 0;

    for (int i = 0; i < m; i++) {
        for (const auto& entrada : tabla[i]) {
            int nuevoIdx = calcularHash(entrada.claveNormalizada, nuevoM);
            nuevaTabla[nuevoIdx].push_back(entrada);
            nuevoN++;
        }
    }

    m = nuevoM;
    n = nuevoN;
    tabla = move(nuevaTabla);
}

void TablaHashCiudades::rehashAlSiguientePrimo() {
    int nuevoM = siguientePrimoMayorIgual(2 * m);
    rehashManual(nuevoM);
    totalRehashes++;
}

bool TablaHashCiudades::insertar(const string& claveNormalizada, int indiceVertice, int* comparaciones) {
    int comps = 0;
    int idx = calcularHash(claveNormalizada, m);

    for (const auto& entrada : tabla[idx]) {
        comps++;
        if (entrada.claveNormalizada == claveNormalizada) {
            if (comparaciones != nullptr) {
                *comparaciones = comps;
            }
            return false; // Ya existia, no se duplica
        }
    }

    EntradaHashCiudad nueva;
    nueva.claveNormalizada = claveNormalizada;
    nueva.indiceVertice = indiceVertice;
    tabla[idx].push_back(nueva);
    n++;

    if (comparaciones != nullptr) {
        *comparaciones = comps;
    }

    double alpha = static_cast<double>(n) / static_cast<double>(m);
    if (alpha > 0.75) {
        rehashAlSiguientePrimo();
    }

    return true;
}

ResultadoBusquedaHash TablaHashCiudades::buscar(const string& claveNormalizada) const {
    ResultadoBusquedaHash res;
    int idx = calcularHash(claveNormalizada, m);

    for (const auto& entrada : tabla[idx]) {
        res.comparaciones++;
        if (entrada.claveNormalizada == claveNormalizada) {
            res.encontrada = true;
            res.indiceVertice = entrada.indiceVertice;
            return res;
        }
    }

    return res;
}

EstadisticasTablaHash TablaHashCiudades::obtenerEstadisticas() const {
    EstadisticasTablaHash est;
    est.m = m;
    est.n = n;
    est.factorCarga = (m > 0) ? (static_cast<double>(n) / static_cast<double>(m)) : 0.0;
    est.totalRehashes = totalRehashes;

    int vacias = 0;
    int maxLista = 0;
    long long sumaComparacionesExitosas = 0;

    for (int i = 0; i < m; i++) {
        int tamLista = static_cast<int>(tabla[i].size());
        if (tamLista == 0) {
            vacias++;
        }
        if (tamLista > maxLista) {
            maxLista = tamLista;
        }
        // En encadenamiento, encontrar el k-esimo elemento de una cubeta toma k comparaciones
        for (int pos = 1; pos <= tamLista; pos++) {
            sumaComparacionesExitosas += pos;
        }
    }

    est.casillasVacias = vacias;
    est.listaMasLarga = maxLista;
    est.promedioComparacionesExitosas = (n > 0)
        ? (static_cast<double>(sumaComparacionesExitosas) / static_cast<double>(n))
        : 0.0;

    return est;
}

#endif /* hashTable_h */