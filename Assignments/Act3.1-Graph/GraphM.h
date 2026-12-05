#ifndef GraphM_h
#define GraphM_h

#include <algorithm>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <vector>
#include "Edge.h"

using namespace std;

template <typename T>
class GraphM {
private:
    vector<vector<int>> matrix;
    vector<T> vertices;
    int findVertex(const T& vertex) const;
    void dfsRec(int u, vector<bool>& visited) const;

public:
    GraphM() {}
    GraphM(const vector<T>& initialVertices, const vector<Edge<T>>& initialEdges);

    void addVertex(const T& vertex);
    void addEdge(const Edge<T>& edge);
    void addEdge(const T& source, const T& target, int weight = 1);

    void removeVertex(const T& vertex);
    void removeEdge(const Edge<T>& edge);
    void removeEdge(const T& source, const T& target);

    void print() const;
    void BFS(const T& startVertex) const;
    void DFS(const T& startVertex) const;
    void dijkstra(const T& startVertex) const;
};

template <typename T>
GraphM<T>::GraphM(const vector<T>& initialVertices, const vector<Edge<T>>& initialEdges) {
    for (const auto& v : initialVertices) {
        addVertex(v);
    }
    for (const auto& e : initialEdges) {
        addEdge(e);
    }
}

template <typename T>
int GraphM<T>::findVertex(const T& vertex) const {
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return static_cast<int>(it - vertices.begin());
    }
    return -1;
}

template <typename T>
void GraphM<T>::addVertex(const T& vertex) {
    if (findVertex(vertex) != -1) {
        throw invalid_argument("El vertice ya existe");
    }

    vertices.push_back(vertex);
    size_t newSize = vertices.size();

    for (auto& row : matrix) {
        row.push_back(0);
    }
    matrix.push_back(vector<int>(newSize, 0));
}

template <typename T>
void GraphM<T>::addEdge(const Edge<T>& edge) {
    addEdge(edge.source, edge.target, edge.weight);
}

template <typename T>
void GraphM<T>::addEdge(const T& source, const T& target, int weight) {
    int sourceIndex = findVertex(source);
    int targetIndex = findVertex(target);

    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }

    matrix[sourceIndex][targetIndex] = weight;
}

template <typename T>
void GraphM<T>::removeEdge(const T& source, const T& target) {
    int srcIdx = findVertex(source);
    int tgtIdx = findVertex(target);
    if (srcIdx == -1 || tgtIdx == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }
    matrix[srcIdx][tgtIdx] = 0;
}

template <typename T>
void GraphM<T>::removeEdge(const Edge<T>& edge) {
    removeEdge(edge.source, edge.target);
}

template <typename T>
void GraphM<T>::removeVertex(const T& vertex) {
    int idx = findVertex(vertex);
    if (idx == -1) {
        throw invalid_argument("El vertice no existe");
    }

    matrix.erase(matrix.begin() + idx);

    for (auto& row : matrix) {
        row.erase(row.begin() + idx);
    }

    vertices.erase(vertices.begin() + idx);
}

template <typename T>
void GraphM<T>::BFS(const T& startVertex) const {
    int startIdx = findVertex(startVertex);
    if (startIdx == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    size_t n = vertices.size();
    vector<bool> visited(n, false);
    queue<int> q;

    visited[startIdx] = true;
    q.push(startIdx);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << vertices[u] << " ";

        for (size_t v = 0; v < n; v++) {
            if (matrix[u][v] != 0 && !visited[v]) {
                visited[v] = true;
                q.push(static_cast<int>(v));
            }
        }
    }
    cout << endl;
}

template <typename T>
void GraphM<T>::dfsRec(int u, vector<bool>& visited) const {
    visited[u] = true;
    cout << vertices[u] << " ";

    for (size_t v = 0; v < vertices.size(); v++) {
        if (matrix[u][v] != 0 && !visited[v]) {
            dfsRec(static_cast<int>(v), visited);
        }
    }
}

template <typename T>
void GraphM<T>::DFS(const T& startVertex) const {
    int startIdx = findVertex(startVertex);
    if (startIdx == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(vertices.size(), false);
    dfsRec(startIdx, visited);
    cout << endl;
}

template <typename T>
void GraphM<T>::dijkstra(const T& startVertex) const {
    int startIdx = findVertex(startVertex);
    if (startIdx == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    const int INF = 1e9;
    size_t n = vertices.size();
    vector<int> dist(n, INF);
    vector<bool> visited(n, false);

    dist[startIdx] = 0;

    for (size_t count = 0; count < n; count++) {
        int u = -1;
        for (size_t i = 0; i < n; i++) {
            if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                u = static_cast<int>(i);
            }
        }

        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;

        for (size_t v = 0; v < n; v++) {
            int weight = matrix[u][v];
            if (weight != 0) {
                if (weight < 0) {
                    throw invalid_argument("Dijkstra no soporta pesos negativos");
                }
                if (!visited[v] && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                }
            }
        }
    }

    cout << "Distancias mas cortas desde " << startVertex << ":" << endl;
    for (size_t i = 0; i < n; i++) {
        cout << "  -> " << vertices[i] << ": ";
        if (dist[i] == INF) cout << "INF";
        else cout << dist[i];
        cout << endl;
    }
}

template <typename T>
void GraphM<T>::print() const {
    cout << "\t";
    for (const auto& v : vertices) {
        cout << v << "\t";
    }
    cout << endl;

    for (size_t i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << "\t";
        for (size_t j = 0; j < vertices.size(); j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}

#endif /* GraphM_h */