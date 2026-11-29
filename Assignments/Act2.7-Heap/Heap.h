// Daniela Chavez Ibarra
// A00843645

#ifndef Heap_h
#define Heap_h

#include <vector>
#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T>
class Heap {
private:
    vector<T> heap;
    void swap(int a, int b);
    void shiftDown(int aux);

public:
    //constructor por default
    Heap() {}
    // constructor desde lista que hicimos en clase
    Heap(vector<T> list);
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
    void printTree(int index, int space);
};

// shiftDown que hicimos en clase para MaxHeap
template <typename T>
void Heap<T>::shiftDown(int aux) {
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    while (aux <= lastParent) {
        int first = aux * 2 + 1;
        int elder;
        if (first == static_cast<int>(heap.size()) - 1) {
            elder = first;
        } else {
            int second = aux * 2 + 2;
            elder = (heap[first] > heap[second]) ? first : second;
        }
        if (heap[elder] > heap[aux]) {
            swap(aux, elder);
            aux = elder;
        } else {
            aux = lastParent + 1;
        }
    }
}

template <typename T>
Heap<T>::Heap(vector<T> list) {
    heap = list;
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    int parent = lastParent;
    while (parent >= 0) {
        shiftDown(parent);
        parent--;
    }
}

// swap que hicimos en clase
template <typename T>
void Heap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T>
void Heap<T>::push(T data) {
    // agrego el elemento al final de lista
    heap.push_back(data);
    // determino el indice del elemento agregado
    int index = static_cast<int>(heap.size()) - 1;
    // pregunto si tiene padre
    int father = (index - 1) / 2;
    // si no tiene padre ya ahi termina, si si tiene padre: compara hasta que sea el mas grande
    while (index > 0 && father >= 0) {
        // el hijo es mayor al padre: cambiar las posiciones y asignar un nuevo padre
        if (heap[index] > heap[father]) {
            swap(index, father);
            index = father;
            // volver a preguntar con su nuevo padre (repetir el ciclo)
            father = (index - 1) / 2;
        } else {
            // el hijo es menor al padre: ahi se queda
            return;
        }
    }
}

template <typename T>
T Heap<T>::pop() {
    if (heap.size() > 0) {
        T data = heap[0];
        heap[0] = heap[heap.size() - 1];
        heap.pop_back();
        if (heap.size() > 0) {
            shiftDown(0);
        }
        return data;
    }
    throw out_of_range("Heap is empty");
}

template <typename T>
T Heap<T>::top() {
    if (empty()) {
        throw out_of_range("Heap is empty");
    }
    return heap[0];
}

template <typename T>
bool Heap<T>::empty() {
    return heap.empty();
}

template <typename T>
int Heap<T>::size() {
    return static_cast<int>(heap.size());
}

// print que hicimos en clase
template <typename T>
void Heap<T>::print() {
    for (int i = 0; i < static_cast<int>(heap.size()); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

// printTree que hicimos en clase
template <typename T>
void Heap<T>::printTree(int index, int space) {
    if (index >= static_cast<int>(heap.size())) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    cout << endl;
    for (int i = 5; i < space; i++) {
        cout << " ";
    }
    cout << heap[index] << "\n";
    printTree(2 * index + 1, space);
}

// Clase MinHeap con la misma logica que MaxHeap pero invirtiendo prioridad
template <typename T>
class MinHeap {
private:
    vector<T> heap;
    void swap(int a, int b);
    void shiftDown(int aux);

public:
    MinHeap() {}
    MinHeap(vector<T> list);
    void push(T data);
    T pop();
    T top();
    bool empty();
    int size();
    void print();
    void printTree(int index, int space);
};

template <typename T>
void MinHeap<T>::shiftDown(int aux) {
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    while (aux <= lastParent) {
        int first = aux * 2 + 1;
        int smallest;
        if (first == static_cast<int>(heap.size()) - 1) {
            smallest = first;
        } else {
            int second = aux * 2 + 2;
            smallest = (heap[first] < heap[second]) ? first : second;
        }
        if (heap[smallest] < heap[aux]) {
            swap(aux, smallest);
            aux = smallest;
        } else {
            aux = lastParent + 1;
        }
    }
}

template <typename T>
MinHeap<T>::MinHeap(vector<T> list) {
    heap = list;
    int lastParent = static_cast<int>(heap.size()) / 2 - 1;
    int parent = lastParent;
    while (parent >= 0) {
        shiftDown(parent);
        parent--;
    }
}

template <typename T>
void MinHeap<T>::swap(int a, int b) {
    T temp = heap[a];
    heap[a] = heap[b];
    heap[b] = temp;
}

template <typename T>
void MinHeap<T>::push(T data) {
    // agrego el elemento al final de lista
    heap.push_back(data);
    // determino el indice del elemento agregado
    int index = static_cast<int>(heap.size()) - 1;
    // pregunto si tiene padre
    int father = (index - 1) / 2;
    // si no tiene padre ya ahi termina, si si tiene padre: compara hasta que sea el mas chico
    while (index > 0 && father >= 0) {
        // el hijo es menor al padre: cambiar las posiciones y asignar un nuevo padre
        if (heap[index] < heap[father]) {
            swap(index, father);
            index = father;
            // volver a preguntar con su nuevo padre (repetir el ciclo)
            father = (index - 1) / 2;
        } else {
            // el hijo es mayor al padre: ahi se queda
            return;
        }
    }
}

template <typename T>
T MinHeap<T>::pop() {
    if (heap.size() > 0) {
        T data = heap[0];
        heap[0] = heap[heap.size() - 1];
        heap.pop_back();
        if (heap.size() > 0) {
            shiftDown(0);
        }
        return data;
    }
    throw out_of_range("MinHeap is empty");
}

template <typename T>
T MinHeap<T>::top() {
    if (empty()) {
        throw out_of_range("MinHeap is empty");
    }
    return heap[0];
}

template <typename T>
bool MinHeap<T>::empty() {
    return heap.empty();
}

template <typename T>
int MinHeap<T>::size() {
    return static_cast<int>(heap.size());
}

template <typename T>
void MinHeap<T>::print() {
    for (int i = 0; i < static_cast<int>(heap.size()); i++) {
        cout << heap[i] << " ";
    }
    cout << endl;
}

template <typename T>
void MinHeap<T>::printTree(int index, int space) {
    if (index >= static_cast<int>(heap.size())) {
        return;
    }
    space += 5;
    printTree(2 * index + 2, space);
    cout << endl;
    for (int i = 5; i < space; i++) {
        cout << " ";
    }
    cout << heap[index] << "\n";
    printTree(2 * index + 1, space);
}

// heapSort ascendente usando MinHeap
template <typename T>
vector<T> heapSortAsc(vector<T> list) {
    MinHeap<T> mh(list);
    vector<T> sorted;
    while (!mh.empty()) {
        sorted.push_back(mh.pop());
    }
    return sorted;
}

// heapSort descendente usando Heap (MaxHeap)
template <typename T>
vector<T> heapSortDesc(vector<T> list) {
    Heap<T> maxH(list);
    vector<T> sorted;
    while (!maxH.empty()) {
        sorted.push_back(maxH.pop());
    }
    return sorted;
}

#endif /* Heap_h */
