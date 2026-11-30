#ifndef BST_H
#define BST_H
using namespace std;

#include <iostream>
#include <string>
#include <cstdint>
#include <cstddef>
#include <algorithm>
#include <functional>

struct IPNode {
    uint32_t ipNum;
    string ipStr;
    int count;
    IPNode* left;
    IPNode* right;

    IPNode(uint32_t num, const string& str)
        : ipNum(num), ipStr(str), count(1), left(nullptr), right(nullptr) {}
};

class BST {
private:
    IPNode* root;
    size_t nodeCount;

    void clearHelper(IPNode* node) {
        if (!node) return;
        clearHelper(node->left);
        clearHelper(node->right);
        delete node;
    }

    int heightHelper(IPNode* node) const {
        if (!node) return 0;
        return 1 + max(heightHelper(node->left), heightHelper(node->right));
    }

    void inOrderHelper(IPNode* node, const function<void(uint32_t, const string&, int)>& visitFn) const {
        if (!node) return;
        inOrderHelper(node->left, visitFn);
        visitFn(node->ipNum, node->ipStr, node->count);
        inOrderHelper(node->right, visitFn);
    }

public:
    BST() : root(nullptr), nodeCount(0) {}
    ~BST() { clearHelper(root); }

    void insert(uint32_t ipNum, const string& ipStr) {
        if (!root) {
            root = new IPNode(ipNum, ipStr);
            nodeCount = 1;
            return;
        }

        IPNode* curr = root;
        IPNode* parent = nullptr;

        while (curr) {
            parent = curr;
            if (ipNum == curr->ipNum) {
                curr->count++;
                return;
            }
            if (ipNum < curr->ipNum) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }

        if (ipNum < parent->ipNum) {
            parent->left = new IPNode(ipNum, ipStr);
        } else {
            parent->right = new IPNode(ipNum, ipStr);
        }
        nodeCount++;
    }

    // aqui cva a regresar el numero de apariciones de la IP (0 si no existe) y llenar comparisons
    int search(uint32_t ipNum, size_t& comparisons) const {
        comparisons = 0;
        IPNode* curr = root;

        while (curr) {
            comparisons++;
            if (ipNum == curr->ipNum) {
                return curr->count;
            }
            comparisons++;
            if (ipNum < curr->ipNum) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }
        return 0;
    }

    size_t size() const {
        return nodeCount;
    }

    bool empty() const {
        return nodeCount == 0;
    }

    int height() const {
        return heightHelper(root);
    }

    void inOrder(const function<void(uint32_t, const string&, int)>& visitFn) const {
        inOrderHelper(root, visitFn);
    }
};

#endif // BST_H