#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <vector>
#include "Edge.h"

using namespace std;

template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector<vector<Edge<T>>> adjList;
    int findVertex(const T& vertex) const;
    void dfsRec(int u, vector<bool>& visited) const;

public:
    Graph() {}
    Graph(const vector<T>& initialVertices, const vector<Edge<T>>& initialEdges);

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
Graph<T>::Graph(const vector<T>& initialVertices, const vector<Edge<T>>& initialEdges) {
    for (const auto& v : initialVertices) {
        addVertex(v);
    }
    for (const auto& e : initialEdges) {
        addEdge(e);
    }
}

template <typename T>
int Graph<T>::findVertex(const T& vertex) const {
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return static_cast<int>(it - vertices.begin());
    }
    return -1;
}

template <typename T>
void Graph<T>::addVertex(const T& vertex) {
    if (findVertex(vertex) == -1) {
        vertices.push_back(vertex);
        adjList.push_back(vector<Edge<T>>());
    } else {
        throw invalid_argument("El vertice ya existe");
    }
}

template <typename T>
void Graph<T>::addEdge(const Edge<T>& edge) {
    int sourceIndex = findVertex(edge.source);
    int targetIndex = findVertex(edge.target);

    if (sourceIndex == -1 || targetIndex == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }

    adjList[sourceIndex].push_back(edge);
}

template <typename T>
void Graph<T>::addEdge(const T& source, const T& target, int weight) {
    addEdge(Edge<T>(source, target, weight));
}

template <typename T>
void Graph<T>::removeEdge(const T& source, const T& target) {
    int srcIdx = findVertex(source);
    int tgtIdx = findVertex(target);
    if (srcIdx == -1 || tgtIdx == -1) {
        throw invalid_argument("La fuente o el destino no existen");
    }

    auto& edges = adjList[srcIdx];
    edges.erase(
        remove_if(edges.begin(), edges.end(),
                  [&](const Edge<T>& e) { return e.target == target; }),
        edges.end()
    );
}

template <typename T>
void Graph<T>::removeEdge(const Edge<T>& edge) {
    removeEdge(edge.source, edge.target);
}

template <typename T>
void Graph<T>::removeVertex(const T& vertex) {
    int idx = findVertex(vertex);
    if (idx == -1) {
        throw invalid_argument("El vertice no existe");
    }

    vertices.erase(vertices.begin() + idx);
    adjList.erase(adjList.begin() + idx);

    for (auto& edges : adjList) {
        edges.erase(
            remove_if(edges.begin(), edges.end(),
                      [&](const Edge<T>& e) { return e.target == vertex; }),
            edges.end()
        );
    }
}

template <typename T>
void Graph<T>::BFS(const T& startVertex) const {
    int startIndex = findVertex(startVertex);
    if (startIndex == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(vertices.size(), false);
    queue<int> q;

    q.push(startIndex);
    visited[startIndex] = true;

    while (!q.empty()) {
        int current = q.front();
        cout << vertices[current] << " ";
        q.pop();

        for (const auto& neighbor : adjList[current]) {
            int neighborIndex = findVertex(neighbor.target);
            if (neighborIndex != -1 && !visited[neighborIndex]) {
                q.push(neighborIndex);
                visited[neighborIndex] = true;
            }
        }
    }
    cout << endl;
}

template <typename T>
void Graph<T>::dfsRec(int u, vector<bool>& visited) const {
    visited[u] = true;
    cout << vertices[u] << " ";

    for (const auto& edge : adjList[u]) {
        int vIdx = findVertex(edge.target);
        if (vIdx != -1 && !visited[vIdx]) {
            dfsRec(vIdx, visited);
        }
    }
}

template <typename T>
void Graph<T>::DFS(const T& startVertex) const {
    int startIdx = findVertex(startVertex);
    if (startIdx == -1) {
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(vertices.size(), false);
    dfsRec(startIdx, visited);
    cout << endl;
}

template <typename T>
void Graph<T>::dijkstra(const T& startVertex) const {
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

        for (const auto& edge : adjList[u]) {
            if (edge.weight < 0) {
                throw invalid_argument("Dijkstra no soporta pesos negativos");
            }
            int v = findVertex(edge.target);
            if (v != -1 && !visited[v] && dist[u] + edge.weight < dist[v]) {
                dist[v] = dist[u] + edge.weight;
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
void Graph<T>::print() const {
    for (size_t i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (size_t j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-" << adjList[i][j].weight;
            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

#endif /* Graph_h */