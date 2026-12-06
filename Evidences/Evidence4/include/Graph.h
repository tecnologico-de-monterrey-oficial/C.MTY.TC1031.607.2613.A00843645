#ifndef Graph_h
#define Graph_h

#include <iostream>
#include <queue>
#include <stack>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

struct MedioTransporte {
    bool existe = false;
    int minutos = 0; // Duracion en minutos (desde h:mm)
    int km = 0;      // Distancia en km 
};

struct AristaRuta {
    int destinoIdx = -1;
    MedioTransporte tren;
    MedioTransporte carro;
};

struct CiudadVertice {
    string original;
    string normalizada;
};

struct ResultadoRecorrido {
    vector<int> ordenIndices;
    vector<int> niveles;       // Para BFS (-1 si no fue alcanzado)
    vector<int> noAlcanzables; // Indices ordenados alfabeticamente
};

class Graph {
private:
    vector<CiudadVertice> vertices;
    vector<vector<AristaRuta>> adjList;

    void dfsPreordenRec(int u, vector<bool>& visitado, vector<int>& orden) const;

public:
    Graph() {}

    int addVertex(const string& original, const string& normalizada);
    void addEdge(int origenIdx, int destinoIdx,
                 const MedioTransporte& tren,
                 const MedioTransporte& carro,
                 bool conservarPrimera = true);

    bool hasEdge(int origenIdx, int destinoIdx) const;
    const AristaRuta* getEdge(int origenIdx, int destinoIdx) const;

    int size() const { return static_cast<int>(vertices.size()); }
    const CiudadVertice& getVertex(int idx) const { return vertices.at(idx); }
    const vector<AristaRuta>& getAdj(int idx) const { return adjList.at(idx); }

    ResultadoRecorrido BFS(int startIdx, const vector<int>& ordenAlfabetico) const;
    ResultadoRecorrido DFSPreorden(int startIdx, const vector<int>& ordenAlfabetico) const;
};

int Graph::addVertex(const string& original, const string& normalizada) {
    for (int i = 0; i < static_cast<int>(vertices.size()); i++) {
        if (vertices[i].normalizada == normalizada) {
            return i;
        }
    }
    CiudadVertice v;
    v.original = original;
    v.normalizada = normalizada;
    vertices.push_back(v);
    adjList.push_back(vector<AristaRuta>());
    return static_cast<int>(vertices.size()) - 1;
}

void Graph::addEdge(int origenIdx, int destinoIdx,
                    const MedioTransporte& tren,
                    const MedioTransporte& carro,
                    bool conservarPrimera) {
    int n = static_cast<int>(vertices.size());
    if (origenIdx < 0 || origenIdx >= n || destinoIdx < 0 || destinoIdx >= n) {
        throw invalid_argument("La fuente o el destino no existen");
    }

    for (size_t i = 0; i < adjList[origenIdx].size(); i++) {
        if (adjList[origenIdx][i].destinoIdx == destinoIdx) {
            if (conservarPrimera) {
                return;
            }
            adjList[origenIdx][i].tren = tren;
            adjList[origenIdx][i].carro = carro;
            return;
        }
    }

    AristaRuta arista;
    arista.destinoIdx = destinoIdx;
    arista.tren = tren;
    arista.carro = carro;
    adjList[origenIdx].push_back(arista);
}

bool Graph::hasEdge(int origenIdx, int destinoIdx) const {
    return getEdge(origenIdx, destinoIdx) != nullptr;
}

const AristaRuta* Graph::getEdge(int origenIdx, int destinoIdx) const {
    int n = static_cast<int>(vertices.size());
    if (origenIdx < 0 || origenIdx >= n) {
        return nullptr;
    }
    for (size_t i = 0; i < adjList[origenIdx].size(); i++) {
        if (adjList[origenIdx][i].destinoIdx == destinoIdx) {
            return &adjList[origenIdx][i];
        }
    }
    return nullptr;
}

ResultadoRecorrido Graph::BFS(int startIdx, const vector<int>& ordenAlfabetico) const {
    int n = static_cast<int>(vertices.size());
    if (startIdx < 0 || startIdx >= n) {
        throw invalid_argument("El vertice inicial no existe");
    }

    ResultadoRecorrido res;
    res.niveles.assign(n, -1);

    vector<bool> visited(n, false);
    queue<int> q;

    visited[startIdx] = true;
    res.niveles[startIdx] = 0;
    q.push(startIdx);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        res.ordenIndices.push_back(current);

        // Recorrer vecinos en orden alfabetico segun el nombre normalizado
        for (size_t k = 0; k < ordenAlfabetico.size(); k++) {
            int cand = ordenAlfabetico[k];
            if (!visited[cand] && hasEdge(current, cand)) {
                const AristaRuta* arista = getEdge(current, cand);
                if (arista != nullptr && (arista->tren.existe || arista->carro.existe)) {
                    visited[cand] = true;
                    res.niveles[cand] = res.niveles[current] + 1;
                    q.push(cand);
                }
            }
        }
    }

    for (size_t k = 0; k < ordenAlfabetico.size(); k++) {
        int idx = ordenAlfabetico[k];
        if (!visited[idx]) {
            res.noAlcanzables.push_back(idx);
        }
    }

    return res;
}

void Graph::dfsPreordenRec(int u, vector<bool>& visited, vector<int>& orden) const {
    visited[u] = true;
    orden.push_back(u);

    for (size_t k = 0; k < adjList.size(); k++) {
        int cand = static_cast<int>(k);
        if (!visited[cand] && hasEdge(u, cand)) {
            const AristaRuta* arista = getEdge(u, cand);
            if (arista != nullptr && (arista->tren.existe || arista->carro.existe)) {
                dfsPreordenRec(cand, visited, orden);
            }
        }
    }
}

ResultadoRecorrido Graph::DFSPreorden(int startIdx, const vector<int>& ordenAlfabetico) const {
    int n = static_cast<int>(vertices.size());
    if (startIdx < 0 || startIdx >= n) {
        throw invalid_argument("El vertice inicial no existe");
    }

    ResultadoRecorrido res;
    vector<bool> visited(n, false);

    // Visita en orden alfabetico usando la lista ordenada
    auto dfsOrdenado = [&](auto& self, int u) -> void {
        visited[u] = true;
        res.ordenIndices.push_back(u);

        for (size_t k = 0; k < ordenAlfabetico.size(); k++) {
            int cand = ordenAlfabetico[k];
            if (!visited[cand] && hasEdge(u, cand)) {
                const AristaRuta* arista = getEdge(u, cand);
                if (arista != nullptr && (arista->tren.existe || arista->carro.existe)) {
                    self(self, cand);
                }
            }
        }
    };

    dfsOrdenado(dfsOrdenado, startIdx);

    for (size_t k = 0; k < ordenAlfabetico.size(); k++) {
        int idx = ordenAlfabetico[k];
        if (!visited[idx]) {
            res.noAlcanzables.push_back(idx);
        }
    }

    return res;
}

#endif /* Graph_h */