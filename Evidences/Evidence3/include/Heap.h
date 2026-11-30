#ifndef HEAP_H
#define HEAP_H

using namespace std;
#include <vector>
#include <stdexcept>
#include <cstddef>
#include <algorithm>

// Si comp(a, b) es true, 'a' tiene mayor prioridad que 'b', o sea va a ir mas arriba en el heap
template <typename T, typename Compare>
class Heap {
private:
    vector<T> data;
    Compare comp;
    size_t comparisons;

    //aqui recorro el heap hacia arriba para acomodar el elemento recien insertado
    //si lo agrego al final puede que no cumpla con la propiedad de prioridad respecto a su padre 
    void siftUp(size_t idx) {
        while (idx > 0) {

            //obtengo la posicion del padre
            size_t parent = (idx - 1) / 2;
            //registro comparacion
            comparisons++;
            if (comp(data[idx], data[parent])) {
                //si el elemento actual tiene mayor prioridad que el padre -> los intercambio
                swap(data[idx], data[parent]);
                //continuo desde la posicion a la que subio el elemento (que seria la del padre)
                //actualizo idx para seguir subiendo
                idx = parent;
            } else { 
                // si el elemento actual ya tiene menor prioridad no necesita subir y ahí termina
                break;
            }
        }
    }

    //aqui recorro el heap hacia abajo cuando necesito reorganizarlo
    //después de eliminar la raíz
    void siftDown(size_t idx) {
        size_t n = data.size();
        while (true) {
            //calculo posiciones de los hijos 
            size_t left = 2 * idx + 1;
            size_t right = 2 * idx + 2;
            //nodo actual el de mayor prioridad, es el que voy a comparar
            size_t best = idx;

            if (left < n) {
                comparisons++;
                if (comp(data[left], data[best])) {
                    //si el hijo izquierdo tiene mayor prioridad que el best candidato actual, actualizo su posicion
                    best = left;
                }
            }

            if (right < n) {
                comparisons++;
                if (comp(data[right], data[best])) {
                    //lo mismo con el hijo derecho
                    best = right;
                }
            }

            if (best != idx) {
                //si el best candidato no es el nodo actual, significa que alguno de los hijos tiene mayor prioridad
                // intercambio sus posiciones
                swap(data[idx], data[best]);
                //ahora continuo desde la nueva posición del elemento, falta bajar mas niveles
                idx = best;
            } else {
                //si el nodo actual ya cumple puedo detener el recorrido
                break;
            }
        }
    }

public:
    //comienzo contador de comparaciones desde cero
    explicit Heap(Compare c = Compare()) : comp(c), comparisons(0) {}

    void resetComparisons() { //reinicio contador para nueva medicion
        comparisons = 0;
    }

    //para ver cuantas comparaciones se han hecho 
    size_t getComparisons() const { //es const porque no modifica el heap, solo devuelve la info
        return comparisons;
    }
    //para ver si esta vacio y saber si hay elementos por consultar o eliminar
    bool empty() const {
        return data.empty();
    }
    //regresa la cantidad de elementos que hay en el heap
    size_t size() const {
        return data.size();
    }

    //la altura del heap a partir de la cantidad de elementos 
    //divisiones sucesivas entre 2
    size_t height() const {
        if (data.empty()) return 0; //si no hay elementos, altura es 0
        size_t h = 0;
        size_t count = data.size();
        //divido entre dos hasta llegar a 0
        while ((count >>= 1) > 0) {
            h++; //cada división es un nivel más de profundidad
        }
        return h;
    }

    const T& top() const {
        if (data.empty()) {
            throw out_of_range("Heap vacio");
        }
        return data.front();
    }

    //agregar nuevo elemento al heap 
    void push(const T& value) {
        //lo inserto al final 
        data.push_back(value);
        siftUp(data.size() - 1);
    }

    void pop() {
        if (data.empty()) {
            throw out_of_range("Heap vacio");
        }
        data[0] = data.back();
        data.pop_back();
        //si todavia quedan elementos, necesito reorganizar el heap
        //va desde la raíz hacia abajo, comparando con sus hijos y bajando el que tenga mayor prioridad
        if (!data.empty()) {
            siftDown(0);
        }
    }
};

#endif // HEAP_H