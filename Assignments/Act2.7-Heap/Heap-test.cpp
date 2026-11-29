// Daniela Chavez Ibarra
// A00843645

#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;
#include "Heap.h"

void printVec(const vector<int>& v) {
    for (int i = 0; i < static_cast<int>(v.size()); i++) {
        cout << v[i] << " ";
    }
    cout << endl;
}

int main() {
    // lista base parecida a la de prueba en clase
    vector<int> baseList{30, 50, 20, 90, 40, 80, 70};
    Heap<int> maxHeap(baseList);
    MinHeap<int> minHeap(baseList);

    int op = 0;
    do {
        cout << "\n=== MENU FILA PRIORIZADA ===\n";
        cout << "1. Insertar valores al MaxHeap o MinHeap\n";
        cout << "2. Eliminar el tope\n";
        cout << "3. Consultar el tope\n";
        cout << "4. Verificar si esta vacio\n";
        cout << "5. Obtener el tamano\n";
        cout << "6. heapSort (ascendente y descendente)\n";
        cout << "7. Salir\n";
        cout << "Opcion: ";
        cin >> op;

        if (op == 1) {
            int tipo, val;
            cout << "1. MaxHeap | 2. MinHeap: ";
            cin >> tipo;
            cout << "Valor entero: ";
            cin >> val;
            if (tipo == 1) {
                maxHeap.push(val);
                maxHeap.print();
            } else if (tipo == 2) {
                minHeap.push(val);
                minHeap.print();
            } else {
                cout << "Tipo invalido.\n";
            }
        } else if (op == 2) {
            int tipo;
            cout << "1. MaxHeap | 2. MinHeap: ";
            cin >> tipo;
            try {
                if (tipo == 1) {
                    cout << "Eliminado: " << maxHeap.pop() << endl;
                } else if (tipo == 2) {
                    cout << "Eliminado: " << minHeap.pop() << endl;
                } else {
                    cout << "Tipo invalido.\n";
                }
            } catch (const out_of_range& e) {
                cout << "Error: " << e.what() << endl;
            }
        } else if (op == 3) {
            int tipo;
            cout << "1. MaxHeap | 2. MinHeap: ";
            cin >> tipo;
            try {
                if (tipo == 1) {
                    cout << "Tope MaxHeap: " << maxHeap.top() << endl;
                } else if (tipo == 2) {
                    cout << "Tope MinHeap: " << minHeap.top() << endl;
                } else {
                    cout << "Tipo invalido.\n";
                }
            } catch (const out_of_range& e) {
                cout << "Error: " << e.what() << endl;
            }
        } else if (op == 4) {
            int tipo;
            cout << "1. MaxHeap | 2. MinHeap: ";
            cin >> tipo;
            if (tipo == 1) {
                cout << (maxHeap.empty() ? "Esta vacio.\n" : "No esta vacio.\n");
            } else if (tipo == 2) {
                cout << (minHeap.empty() ? "Esta vacio.\n" : "No esta vacio.\n");
            } else {
                cout << "Tipo invalido.\n";
            }
        } else if (op == 5) {
            int tipo;
            cout << "1. MaxHeap | 2. MinHeap: ";
            cin >> tipo;
            if (tipo == 1) {
                cout << "Tamano MaxHeap: " << maxHeap.size() << endl;
            } else if (tipo == 2) {
                cout << "Tamano MinHeap: " << minHeap.size() << endl;
            } else {
                cout << "Tipo invalido.\n";
            }
        } else if (op == 6) {
            int modo;
            vector<int> lista = baseList;
            cout << "1. Usar lista ejemplo | 2. Ingresar lista: ";
            cin >> modo;
            if (modo == 2) {
                int n;
                cout << "Cantidad de elementos: ";
                cin >> n;
                lista.clear();
                for (int i = 0; i < n; i++) {
                    int x;
                    cout << "Dato " << i + 1 << ": ";
                    cin >> x;
                    lista.push_back(x);
                }
            }
            cout << "Original: ";
            printVec(lista);
            cout << "Ascendente: ";
            printVec(heapSortAsc(lista));
            cout << "Descendente: ";
            printVec(heapSortDesc(lista));
        } else if (op == 7) {
            cout << "Saliendo...\n";
        } else {
            cout << "Opcion invalida.\n";
        }
    } while (op != 7);

    return 0;
}