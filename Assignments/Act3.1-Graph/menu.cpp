//Daniela Chávez Ibarra 
//A00843645

#include <iostream>
#include <string>
#include <vector>
#include "Edge.h"
#include "Graph.h"
#include "GraphM.h"

using namespace std;

template <typename GraphType>
void menuOperaciones(GraphType& g, const string& nombreEstructura) {
    int opcion = -1;

    do {
        cout << "\n=== MENU DE OPERACIONES (" << nombreEstructura << ") ===" << endl;
        cout << "1. Agregar vertice (addVertex)" << endl;
        cout << "2. Agregar arco (addEdge)" << endl;
        cout << "3. Eliminar vertice (removeVertex)" << endl;
        cout << "4. Eliminar arco (removeEdge)" << endl;
        cout << "5. Imprimir grafo (print)" << endl;
        cout << "6. Recorrido BFS" << endl;
        cout << "7. Recorrido DFS" << endl;
        cout << "8. Camino mas corto (Dijkstra)" << endl;
        cout << "0. Volver al menu principal" << endl;
        cout << "Elige una opcion: ";
        cin >> opcion;

        try {
            if (opcion == 1) {
                string v;
                cout << "Ingresa el vertice a agregar: ";
                cin >> v;
                g.addVertex(v);
                cout << "Vertice agregado." << endl;

            } else if (opcion == 2) {
                string src, tgt;
                int weight;
                cout << "Vertice origen: ";
                cin >> src;
                cout << "Vertice destino: ";
                cin >> tgt;
                cout << "Peso del arco: ";
                cin >> weight;
                g.addEdge(Edge<string>(src, tgt, weight));
                cout << "Arco agregado." << endl;

            } else if (opcion == 3) {
                string v;
                cout << "Ingresa el vertice a eliminar: ";
                cin >> v;
                g.removeVertex(v);
                cout << "Vertice y sus arcos eliminados." << endl;

            } else if (opcion == 4) {
                string src, tgt;
                cout << "Vertice origen del arco a borrar: ";
                cin >> src;
                cout << "Vertice destino del arco a borrar: ";
                cin >> tgt;
                g.removeEdge(src, tgt);
                cout << "Arco eliminado." << endl;

            } else if (opcion == 5) {
                cout << "\n--- Estructura del grafo ---" << endl;
                g.print();

            } else if (opcion == 6) {
                string inicio;
                cout << "Vertice inicial para BFS: ";
                cin >> inicio;
                cout << "BFS: ";
                g.BFS(inicio);

            } else if (opcion == 7) {
                string inicio;
                cout << "Vertice inicial para DFS: ";
                cin >> inicio;
                cout << "DFS: ";
                g.DFS(inicio);

            } else if (opcion == 8) {
                string inicio;
                cout << "Vertice inicial para Dijkstra: ";
                cin >> inicio;
                g.dijkstra(inicio);

            } else if (opcion == 0) {
                cout << "Regresando..." << endl;

            } else {
                cout << "Opcion no valida." << endl;
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (opcion != 0);
}

int main() {
    vector<string> verticesBase = {"A", "B", "C", "D"};
    vector<Edge<string>> arcosBase = {
        Edge<string>("A", "B", 2),
        Edge<string>("A", "C", 5),
        Edge<string>("B", "C", 1),
        Edge<string>("B", "D", 4),
        Edge<string>("C", "D", 1)
    };

    int seleccion = -1;

    do {
        cout << "\n---" << endl;
        cout << "   PRUEBA DE GRAFOS " << endl;
        cout << "---" << endl;
        cout << "1. Probar lista de adyacencia (Graph<string>)" << endl;
        cout << "2. Probar matriz de adyacencia (GraphM<string>)" << endl;
        cout << "0. Salir" << endl;
        cout << "Selecciona una opcion: ";
        cin >> seleccion;

        if (seleccion == 1) {
            int modo;
            cout << "1. Crear grafo vacio\n2. Crear grafo inicial con lista de vertices y arcos\nElige: ";
            cin >> modo;
            try {
                if (modo == 2) {
                    Graph<string> listaGrafo(verticesBase, arcosBase);
                    menuOperaciones(listaGrafo, "Graph - Lista de Adyacencia");
                } else {
                    Graph<string> listaGrafo;
                    menuOperaciones(listaGrafo, "Graph - Lista de Adyacencia");
                }
            } catch (const exception& e) {
                cout << "Error al crear Graph: " << e.what() << endl;
            }

        } else if (seleccion == 2) {
            int modo;
            cout << "1. Crear grafo vacio\n2. Crear grafo inicial con lista de vertices y arcos\nElige: ";
            cin >> modo;
            try {
                if (modo == 2) {
                    GraphM<string> matrizGrafo(verticesBase, arcosBase);
                    menuOperaciones(matrizGrafo, "GraphM - Matriz de Adyacencia");
                } else {
                    GraphM<string> matrizGrafo;
                    menuOperaciones(matrizGrafo, "GraphM - Matriz de Adyacencia");
                }
            } catch (const exception& e) {
                cout << "Error al crear GraphM: " << e.what() << endl;
            }

        } else if (seleccion == 0) {
            cout << "Saliendo del programa..." << endl;
        } else {
            cout << "Opcion invalida." << endl;
        }

    } while (seleccion != 0);

    return 0;
}