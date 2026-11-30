//Daniela Chavez Ibarra
// A00843645

#include <iostream>
#include <vector>
#include <string>
#include <cstdint>
#include <cstddef>
#include <stdexcept>
#include "../include/Registro.h"
#include "../include/Heap.h"
#include "../include/HeapSort.h"
#include "../include/BST.h"

struct MaxComp {
    bool operator()(int a, int b) const {
        return a > b;
    }
};

struct MinComp {
    bool operator()(int a, int b) const {
        return a < b;
    }
};

struct RegistroDescComp {
    bool operator()(const Registro& a, const Registro& b) const {
        return b.vieneAntesQue(a);
    }
};

struct RegistroAscComp {
    bool operator()(const Registro& a, const Registro& b) const {
        return a.vieneAntesQue(b);
    }
};

int main() {
    std::cout << "=== PRUEBAS PARTE A  ===\n\n";

    // 1. Caso de borde: Heap vacio y extraccion segura
    Heap<int, MaxComp> heapVacio;
    std::cout << "[Heap Vacio] empty=" << heapVacio.empty()
              << ", size=" << heapVacio.size()
              << ", height=" << heapVacio.height() << "\n";
    try {
        heapVacio.pop();
        std::cout << "[ERROR] Debio lanzar excepcion al hacer pop en heap vacio\n";
    } catch (const std::out_of_range& e) {
        std::cout << "[OK] Excepcion esperada en heap vacio: " << e.what() << "\n";
    }

    // 2. Caso de borde: Heap con un solo elemento y multiples elementos
    Heap<int, MaxComp> maxHeap;
    maxHeap.push(42);
    std::cout << "[Heap 1 elemento] top=" << maxHeap.top()
              << ", size=" << maxHeap.size()
              << ", height=" << maxHeap.height() << "\n";

    maxHeap.push(10);
    maxHeap.push(99);
    maxHeap.push(55);
    std::cout << "[MaxHeap] top=" << maxHeap.top()
              << ", comparaciones=" << maxHeap.getComparisons()
              << ", height=" << maxHeap.height() << "\n";

    // 3. Caso de borde: HeapSort de enteros (mayor a menor y menor a mayor)
    std::vector<int> numsDesc = {30, 50, 20, 90, 40, 80, 70};
    size_t compDesc = 0;
    size_t hDesc = 0;
    heapSort(numsDesc, MaxComp(), compDesc, hDesc);
    std::cout << "[HeapSort Desc] ";
    for (size_t i = 0; i < numsDesc.size(); ++i) {
        std::cout << numsDesc[i] << (i + 1 < numsDesc.size() ? " " : "");
    }
    std::cout << " | comps=" << compDesc << ", height=" << hDesc << "\n";

    std::vector<int> numsAsc = {30, 50, 20, 90, 40, 80, 70};
    size_t compAsc = 0;
    size_t hAsc = 0;
    heapSort(numsAsc, MinComp(), compAsc, hAsc);
    std::cout << "[HeapSort Asc]  ";
    for (size_t i = 0; i < numsAsc.size(); ++i) {
        std::cout << numsAsc[i] << (i + 1 < numsAsc.size() ? " " : "");
    }
    std::cout << " | comps=" << compAsc << ", height=" << hAsc << "\n\n";

    // 4. Caso de borde: BST vacio, IPs repetidas y orden numerico vs string
    BST bst;
    size_t compsSearch = 0;
    std::cout << "[BST Vacio] size=" << bst.size()
              << ", height=" << bst.height()
              << ", search=" << bst.search(0, compsSearch)
              << ", comps=" << compsSearch << "\n";

    uint32_t ip9 = 0;
    uint32_t ip100 = 0;
    Registro::parseIPv4("10.14.9.200", ip9);
    Registro::parseIPv4("10.14.100.3", ip100);

    std::cout << "[IP Numerica] 10.14.9.200 (" << ip9 << ") < 10.14.100.3 (" << ip100 << ") -> "
              << (ip9 < ip100 ? "true (correcto)" : "false") << "\n";

    bst.insert(ip100, "10.14.100.3");
    bst.insert(ip9, "10.14.9.200");
    bst.insert(ip9, "10.14.9.200");
    bst.insert(ip9, "10.14.9.200");

    std::cout << "[BST Repetidos] size (IPs distintas)=" << bst.size()
              << ", height=" << bst.height() << "\n";

    int cnt9 = bst.search(ip9, compsSearch);
    std::cout << "[BST Search 10.14.9.200] apariciones=" << cnt9
              << ", comparaciones=" << compsSearch << "\n";

    // 5. Prueba rapida de orden en Registro (IP -> fecha -> hora -> mensaje)
    Registro r1{"Nov", 13, 2024, "04:46:01", "10.14.9.200", "SQL Injection Attempt"};
    Registro r2{"Nov", 13, 2024, "00:55:47", "10.14.100.3", "Privilege Escalation Attempt"};
    r1.buildDerivedFields();
    r2.buildDerivedFields();

    std::vector<Registro> regs = {r2, r1};
    size_t compReg = 0;
    size_t hReg = 0;
    heapSort(regs, RegistroAscComp(), compReg, hReg);
    std::cout << "[Registro Asc] Primero: " << regs[0].formattedLine()
              << " | Segundo: " << regs[1].formattedLine() << "\n";

    return 0;
}