#ifndef hashTable_h
#define hashTable_h

using namespace std;

class node {
    private:
        int size;
        int capacity;
        char key;
        char* table;

    public: 
        node(int capacity);
        int hashFunction(char key);
        void insert(char key); //para insertar elemento
        bool search(char key); //buscar elemento
        void remove(char key); //borrar elemento
        //void print();
}

//INSERTAR
 void node::insert(char key){
    // pide la clave
    // le quita la letra "A" 
    // h = numero mod 11 == donde se acomodará 
    // si está vacío se acomoda ahí, si no, se recorre hasta encontrar un espacio vacío
    
}

//BUSCAR
bool node::search(char key){
    // 
}

//BORRAR
void node::remove(char key){

}

#endif /* hashTable_h */