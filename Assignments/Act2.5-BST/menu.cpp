//Daniela Chavez Ibarra
// A00843645

//menu interactivo BST

/* Notas individuales:
operaciones:
1- insertar valores en el árbol (insert)
2- mostrar recorridos inorder, preorder y postorder (visit)
3- buscar un valor (find)
4- mostrar la altura del arbol (height)
5- mostrar los ancestros de un nodo (ancestors)
6- consultar el nivel de un nodo (whatLevelAmI)
7- salir del programa 
*/

#include <iostream>
#include <limits>
#include <stdexcept>
#include "BST.h"

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showMenu() {
    cout << "\n---\n";
    cout << "          MENU INTERACTIVO - BST (Act 2.5)   \n";
    cout << "--- \n";
    cout << "1. Insertar valor en el arbol\n";
    cout << "2. Eliminar valor del arbol\n";
    cout << "3. Mostrar recorridos (preorder, inorder, postorder y level by level)\n";
    cout << "4. Buscar un valor\n";
    cout << "5. Mostrar estructura grafica del arbol (print)\n";
    cout << "6. Mostrar la altura del arbol\n";
    cout << "7. Mostrar los ancestros de un nodo\n";
    cout << "8. Consultar el nivel de un nodo\n";
    cout << "9. Salir\n";
    cout << "Elige una opcion: ";
}

int main() {
    BST<int> bst;
    int option;

    do {
        showMenu();
        if (!(cin >> option)) {
            cout << "Entrada no valida. Por favor ingresa un numero.\n";
            clearInput();
            continue;
        }

        switch (option) {
            case 1: {
                int value;
                cout << "Ingresa el valor entero a insertar: ";
                if (!(cin >> value)) {
                    cout << "Valor no valido.\n";
                    clearInput();
                    break;
                }
                bst.insert(value);
                cout << "Valor procesado correctamente.\n";
                break;
            }
            case 2: {
                int value;
                cout << "Ingresa el valor entero a eliminar: ";
                if (!(cin >> value)) {
                    cout << "Valor no valido.\n";
                    clearInput();
                    break;
                }
                try {
                    bst.remove(value);
                    cout << "Si existia en el arbol, el nodo fue eliminado.\n";
                } catch (const out_of_range& e) {
                    cout << "Aviso: " << e.what() << endl;
                }
                break;
            }
            case 3: {
                cout << "\n--- Recorridos del BST ---\n";
                cout << "Preorder:       ";
                bst.visit(1);
                cout << "Inorder:        ";
                bst.visit(2);
                cout << "Postorder:      ";
                bst.visit(3);
                cout << "Level by level: ";
                bst.visit(4);
                break;
            }
            case 4: {
                int value;
                cout << "Ingresa el valor a buscar: ";
                if (!(cin >> value)) {
                    cout << "Valor no valido.\n";
                    clearInput();
                    break;
                }
                if (bst.find(value)) {
                    cout << "El valor " << value << " SI se encuentra en el BST.\n";
                } else {
                    cout << "El valor " << value << " NO se encuentra en el BST.\n";
                }
                break;
            }
            case 5: {
                cout << "\n--- Estructura del BST ---\n";
                bst.print();
                break;
            }
            case 6: {
                cout << "Altura del BST: " << bst.height() << endl;
                break;
            }
            case 7: {
                int value;
                cout << "Ingresa el dato para consultar sus ancestros: ";
                if (!(cin >> value)) {
                    cout << "Valor no valido.\n";
                    clearInput();
                    break;
                }
                cout << "Ancestros de " << value << ": ";
                bst.ancestors(value);
                break;
            }
            case 8: {
                int value;
                cout << "Ingresa el dato para consultar su nivel: ";
                if (!(cin >> value)) {
                    cout << "Valor no valido.\n";
                    clearInput();
                    break;
                }
                int level = bst.whatLevelAmI(value);
                if (level == -1) {
                    cout << "El dato " << value << " no se encuentra en el BST (nivel: -1).\n";
                } else {
                    cout << "El dato " << value << " se encuentra en el nivel: " << level << endl;
                }
                break;
            }
            case 9: {
                cout << "Saliendo del programa.\n";
                break;
            }
            default: {
                cout << "Opcion fuera de rango. Intenta de nuevo.\n";
                break;
            }
        }
    } while (option != 9);

    return 0;
}