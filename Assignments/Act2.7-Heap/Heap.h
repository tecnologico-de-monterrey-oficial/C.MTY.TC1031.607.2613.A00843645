#ifndef Heap_h
#define Heap_h

template <typename T>
class Heap {
    private:
    Heap<T> heap;
    public:
    //constructor por default 
    Heap() {};
    void push(T data);
    void print();
    void 
};

template <typename T>
void Heap<T>::push(T data) {
    // agrego el elemento al final de lista
    heap.pushback(data);
    // determino el indice del elemento agregado
    int index = heap.size()-1;
    // pregunto si tiene padre
    int father = (index-1)/2;
    // si no tiene padre ya ahí termina, si sí tiene padre: compara hasta que sea el mas grande
    while (father >= 0) {
    // el hijo es mayor al padre: cambiar las posiciones y asignar un nuevo padre 
    
    // volver a preguntar con su nuevo padre (repetir el ciclo)
    }
    // el hijo es menor al padre: ahi se queda 


}

#endif /*Heap_h*/
