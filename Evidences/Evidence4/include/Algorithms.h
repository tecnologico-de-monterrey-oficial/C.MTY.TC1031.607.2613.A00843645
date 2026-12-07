#ifndef Algorithms_h
#define Algorithms_h

#include <string>
#include <vector>
#include "Graph.h"

using namespace std;

enum class TipoMedio {
    TREN,
    CARRO
};

enum class TipoMetrica {
    KM,
    MINUTOS
};

struct NodoDijkstra {
    int vertice = -1;
    int costo = 0;

    bool operator<(const NodoDijkstra& otro) const {
        return costo < otro.costo;
    }
};

// Min-Heap
class MinHeapDijkstra {
private:
    vector<NodoDijkstra> datos;

    void siftUp(int idx) {
        while (idx > 0) {
            int padre = (idx - 1) / 2;
            if (datos[idx] < datos[padre]) {
                NodoDijkstra temp = datos[idx];
                datos[idx] = datos[padre];
                datos[padre] = temp;
                idx = padre;
            } else {
                break;
            }
        }
    }

    void siftDown(int idx) {
        int n = static_cast<int>(datos.size());
        while (true) {
            int menor = idx;
            int izq = 2 * idx + 1;
            int der = 2 * idx + 2;

            if (izq < n && datos[izq] < datos[menor]) {
                menor = izq;
            }
            if (der < n && datos[der] < datos[menor]) {
                menor = der;
            }
            if (menor != idx) {
                NodoDijkstra temp = datos[idx];
                datos[idx] = datos[menor];
                datos[menor] = temp;
                idx = menor;
            } else {
                break;
            }
        }
    }

public:
    bool empty() const { return datos.empty(); }
    int size() const { return static_cast<int>(datos.size()); }

    void push(const NodoDijkstra& nodo) {
        datos.push_back(nodo);
        siftUp(static_cast<int>(datos.size()) - 1);
    }

    NodoDijkstra top() const {
        return datos[0];
    }

    void pop() {
        if (datos.empty()) return;
        datos[0] = datos.back();
        datos.pop_back();
        if (!datos.empty()) {
            siftDown(0);
        }
    }
};

struct ResultadoDijkstra {
    bool existeRuta = false;
    int costoTotal = 0;       // En km o en minutos
    int totalKm = 0;          // Distancia total de la ruta encontrada
    int totalMinutos = 0;     // Tiempo total en minutos de la ruta encontrada
    int numTramos = 0;
    vector<int> caminoIndices;

    // Contadores obligatorios
    int pushes = 0;
    int pops = 0;
    int popsDescartados = 0;
    int relajaciones = 0;
};

inline ResultadoDijkstra dijkstraConHeap(const Graph& grafo,
                                         int origenIdx,
                                         int destinoIdx,
                                         TipoMedio medio,
                                         TipoMetrica metrica) {
    ResultadoDijkstra res;
    int n = grafo.size();
    if (origenIdx < 0 || origenIdx >= n || destinoIdx < 0 || destinoIdx >= n) {
        return res;
    }

    const int INF = 1000000000;
    vector<int> dist(n, INF);
    vector<int> padre(n, -1);

    MinHeapDijkstra pq;
    dist[origenIdx] = 0;
    pq.push({origenIdx, 0});
    res.pushes++;

    while (!pq.empty()) {
        NodoDijkstra actual = pq.top();
        pq.pop();
        res.pops++;

        int u = actual.vertice;
        int d = actual.costo;

        // Eliminacion perezosa: si esta entrada ya quedo obsoleta, se descarta
        if (d > dist[u]) {
            res.popsDescartados++;
            continue;
        }

        if (u == destinoIdx) {
            break;
        }

        const vector<AristaRuta>& ady = grafo.getAdj(u);
        for (size_t i = 0; i < ady.size(); i++) {
            const AristaRuta& arista = ady[i];
            const MedioTransporte& info = (medio == TipoMedio::TREN) ? arista.tren : arista.carro;

            if (!info.existe) {
                continue;
            }

            int peso = (metrica == TipoMetrica::KM) ? info.km : info.minutos;
            int v = arista.destinoIdx;

            if (dist[u] + peso < dist[v]) {
                dist[v] = dist[u] + peso;
                padre[v] = u;
                pq.push({v, dist[v]});
                res.pushes++;
                res.relajaciones++;
            }
        }
    }

    if (dist[destinoIdx] == INF) {
        return res;
    }

    // Reconstruir camino desde destinoIdx hasta origenIdx
    vector<int> reverso;
    int curr = destinoIdx;
    while (curr != -1) {
        reverso.push_back(curr);
        curr = padre[curr];
    }

    for (int i = static_cast<int>(reverso.size()) - 1; i >= 0; i--) {
        res.caminoIndices.push_back(reverso[i]);
    }

    res.existeRuta = true;
    res.costoTotal = dist[destinoIdx];
    res.numTramos = static_cast<int>(res.caminoIndices.size()) - 1;

    // Sumar tanto km totales como minutos totales de la ruta elegida
    int sumaKm = 0;
    int sumaMin = 0;
    for (size_t i = 0; i + 1 < res.caminoIndices.size(); i++) {
        int u = res.caminoIndices[i];
        int v = res.caminoIndices[i + 1];
        const AristaRuta* arista = grafo.getEdge(u, v);
        if (arista != nullptr) {
            const MedioTransporte& info = (medio == TipoMedio::TREN) ? arista->tren : arista->carro;
            sumaKm += info.km;
            sumaMin += info.minutos;
        }
    }
    res.totalKm = sumaKm;
    res.totalMinutos = sumaMin;

    return res;
}

// Merge Sort para ordenar indices de vertices por nombre normalizado (desempate por original)
inline void mergeVertices(const Graph& grafo, vector<int>& arr, int izq, int med, int der, long long& comparaciones) {
    int n1 = med - izq + 1;
    int n2 = der - med;

    vector<int> L(n1);
    vector<int> R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[izq + i];
    for (int j = 0; j < n2; j++) R[j] = arr[med + 1 + j];

    int i = 0, j = 0, k = izq;
    while (i < n1 && j < n2) {
        comparaciones++;
        const CiudadVertice& cL = grafo.getVertex(L[i]);
        const CiudadVertice& cR = grafo.getVertex(R[j]);

        bool menorIgual = false;
        if (cL.normalizada != cR.normalizada) {
            menorIgual = (cL.normalizada < cR.normalizada);
        } else {
            menorIgual = (cL.original <= cR.original);
        }

        if (menorIgual) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

inline void mergeSortVertices(const Graph& grafo, vector<int>& arr, int izq, int der, long long& comparaciones) {
    if (izq >= der) return;
    int med = izq + (der - izq) / 2;
    mergeSortVertices(grafo, arr, izq, med, comparaciones);
    mergeSortVertices(grafo, arr, med + 1, der, comparaciones);
    mergeVertices(grafo, arr, izq, med, der, comparaciones);
}

#endif /* Algorithms_h */