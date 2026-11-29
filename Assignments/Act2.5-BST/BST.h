#if !defined(BST_H)
#define BST_H
#include <iostream>
#include <string>
#include <queue>
#include <stdexcept>
#include <algorithm>
#include "NodeT.h"

using namespace std;

template <typename T>
class BST {
private:
    NodeT<T>* root;

    void printTree(NodeT<T>* node, string prefix, bool isRight, bool isRoot);
    void preOrder(NodeT<T>* node);
    void inOrder(NodeT<T>* node);
    void postOrder(NodeT<T>* node);
    void levelByLevel(NodeT<T>* node);
    int heightHelper(NodeT<T>* node);
    bool ancestorsHelper(NodeT<T>* node, T data);
    int levelHelper(NodeT<T>* node, T data, int currentLevel);
    void clearHelper(NodeT<T>* node);

public:
    BST() : root(nullptr) {}
    ~BST() { clearHelper(root); }

    void insert(T data);
    void remove(T data);
    void print();
    bool find(T data);
    void visit(string method);
    void visit(int method);
    int height();
    void ancestors(T data);
    int whatLevelAmI(T data);
};

template <typename T>
void BST<T>::clearHelper(NodeT<T>* node) {
    if (node == nullptr) return;
    clearHelper(node->left);
    clearHelper(node->right);
    delete node;
}

template <typename T>
void BST<T>::insert(T data) {
    if (root == nullptr) {
        root = new NodeT<T>(data);
        return;
    }

    NodeT<T>* aux = root;
    NodeT<T>* father = root;

    while (aux != nullptr) {
        if (aux->data == data) {
            return;
        }
        father = aux;
        if (data < aux->data) {
            aux = aux->left;
        } else {
            aux = aux->right;
        }
    }

    if (data < father->data) {
        father->left = new NodeT<T>(data);
    } else {
        father->right = new NodeT<T>(data);
    }
}

template <typename T>
bool BST<T>::find(T data) {
    NodeT<T>* aux = root;
    while (aux != nullptr) {
        if (aux->data == data) {
            return true;
        }
        if (data < aux->data) {
            aux = aux->left;
        } else {
            aux = aux->right;
        }
    }
    return false;
}

template <typename T>
void BST<T>::remove(T data) {
    if (root == nullptr) return;

    // Caso 1: eliminar la raíz
    if (root->data == data) {
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            root = nullptr;
            return;
        }
        if (root->left == nullptr || root->right == nullptr) {
            NodeT<T>* aux = root;
            root = (root->left != nullptr) ? root->left : root->right;
            delete aux;
            return;
        }
        // Raíz con dos hijos: usamos el predecesor inorden (mayor del subárbol izquierdo)
        NodeT<T>* fatherRemove = root;
        NodeT<T>* auxRemove = root->left;
        while (auxRemove->right != nullptr) {
            fatherRemove = auxRemove;
            auxRemove = auxRemove->right;
        }
        root->data = auxRemove->data;
        if (fatherRemove == root) {
            fatherRemove->left = auxRemove->left;
        } else {
            fatherRemove->right = auxRemove->left;
        }
        delete auxRemove;
        return;
    }

    // Caso 2: eliminar un nodo distinto de la raíz
    NodeT<T>* father = root;
    NodeT<T>* aux = (data < root->data) ? root->left : root->right;

    while (aux != nullptr) {
        if (aux->data == data) {
            // Hoja
            if (aux->left == nullptr && aux->right == nullptr) {
                if (data < father->data) {
                    father->left = nullptr;
                } else {
                    father->right = nullptr;
                }
                delete aux;
                return;
            }
            // Un solo hijo
            if (aux->left == nullptr || aux->right == nullptr) {
                NodeT<T>* child = (aux->left != nullptr) ? aux->left : aux->right;
                if (data < father->data) {
                    father->left = child;
                } else {
                    father->right = child;
                }
                delete aux;
                return;
            }
            // Dos hijos: predecesor inorden (mayor del subárbol izquierdo)
            NodeT<T>* fatherRemove = aux;
            NodeT<T>* auxRemove = aux->left;
            while (auxRemove->right != nullptr) {
                fatherRemove = auxRemove;
                auxRemove = auxRemove->right;
            }
            aux->data = auxRemove->data;
            if (fatherRemove == aux) {
                fatherRemove->left = auxRemove->left;
            } else {
                fatherRemove->right = auxRemove->left;
            }
            delete auxRemove;
            return;
        }
        father = aux;
        aux = (data < aux->data) ? aux->left : aux->right;
    }

    throw out_of_range("El nodo a borrar no existe");
}

template <typename T>
void BST<T>::printTree(NodeT<T>* node, string prefix, bool isRight, bool isRoot) {
    if (node == nullptr) return;
    printTree(node->right, prefix + (isRoot ? "" : (isRight ? "      " : "|     ")), true, false);
    cout << prefix << (isRoot ? "" : (isRight ? ".---- " : "`---- ")) << node->data << endl;
    printTree(node->left,  prefix + (isRoot ? "" : (isRight ? "|     " : "      ")), false, false);
}

template <typename T>
void BST<T>::print() {
    if (root == nullptr) {
        cout << "(arbol vacio)" << endl;
        return;
    }
    printTree(root, "", false, true);
}

template <typename T>
void BST<T>::preOrder(NodeT<T>* node) {
    if (node != nullptr) {
        cout << node->data << " ";
        preOrder(node->left);
        preOrder(node->right);
    }
}

template <typename T>
void BST<T>::inOrder(NodeT<T>* node) {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->data << " ";
        inOrder(node->right);
    }
}

template <typename T>
void BST<T>::postOrder(NodeT<T>* node) {
    if (node != nullptr) {
        postOrder(node->left);
        postOrder(node->right);
        cout << node->data << " ";
    }
}

template <typename T>
void BST<T>::levelByLevel(NodeT<T>* node) {
    if (node == nullptr) return;
    queue<NodeT<T>*> q;
    q.push(node);
    while (!q.empty()) {
        NodeT<T>* current = q.front();
        q.pop();
        cout << current->data << " ";
        if (current->left != nullptr) q.push(current->left);
        if (current->right != nullptr) q.push(current->right);
    }
}

template <typename T>
void BST<T>::visit(string method) {
    if (method == "preOrder") {
        preOrder(root);
    } else if (method == "inOrder") {
        inOrder(root);
    } else if (method == "postOrder") {
        postOrder(root);
    } else if (method == "levelByLevel") {
        levelByLevel(root);
    }
    cout << endl;
}

template <typename T>
void BST<T>::visit(int method) {
    switch (method) {
        case 1:
            preOrder(root);
            break;
        case 2:
            inOrder(root);
            break;
        case 3:
            postOrder(root);
            break;
        case 4:
            levelByLevel(root);
            break;
        default:
            break;
    }
    cout << endl;
}

template <typename T>
int BST<T>::heightHelper(NodeT<T>* node) {
    if (node == nullptr) return 0;
    return 1 + max(heightHelper(node->left), heightHelper(node->right));
}

template <typename T>
int BST<T>::height() {
    return heightHelper(root);
}

template <typename T>
bool BST<T>::ancestorsHelper(NodeT<T>* node, T data) {
    if (node == nullptr) return false;
    if (node->data == data) return true;

    if (ancestorsHelper(node->left, data) || ancestorsHelper(node->right, data)) {
        cout << node->data << " ";
        return true;
    }
    return false;
}

template <typename T>
void BST<T>::ancestors(T data) {
    if (root == nullptr || root->data == data) {
        cout << endl;
        return;
    }
    if (!ancestorsHelper(root, data)) {
        cout << "No se encontro el dato en el BST";
    }
    cout << endl;
}

template <typename T>
int BST<T>::levelHelper(NodeT<T>* node, T data, int currentLevel) {
    if (node == nullptr) return -1;
    if (node->data == data) return currentLevel;
    if (data < node->data) {
        return levelHelper(node->left, data, currentLevel + 1);
    }
    return levelHelper(node->right, data, currentLevel + 1);
}

template <typename T>
int BST<T>::whatLevelAmI(T data) {
    return levelHelper(root, data, 0);
}

#endif // BST_H