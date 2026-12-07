#include <cassert>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "../include/Algorithms.h"
#include "../include/Graph.h"
#include "../include/HashTable.h"

using namespace std;

// imprimir un camino
void imprimirCaminoPrueba(const Graph& g, const ResultadoDijkstra& res, const string& etiqueta) {
    cout << "  [" << etiqueta << "] ";
    if (!res.existeRuta) {
        cout << "No existe ruta | pushes=" << res.pushes
             << " pops=" << res.pops
             << " descartados=" << res.popsDescartados
             << " relajaciones=" << res.relajaciones << endl;
        return;
    }

    for (size_t i = 0; i < res.caminoIndices.size(); i++) {
        cout << g.getVertex(res.caminoIndices[i]).original;
        if (i + 1 < res.caminoIndices.size()) cout << " -> ";
    }
    cout << " | " << res.totalKm << " km, " << res.totalMinutos << " min"
         << " (" << res.numTramos << " tramos)"
         << " | pushes=" << res.pushes
         << " pops=" << res.pops
         << " descartados=" << res.popsDescartados
         << " relajaciones=" << res.relajaciones << endl;
}

void probarTablaHashYRehash() {
    cout << "1-  PRUEBA TABLA HASH (ENCADENAMIENTO + HORNER BASE 31 + REHASH)" << endl;
    TablaHashCiudades tabla(11, TipoFuncionHash::POLINOMIAL_HORNER_31);

    assert(tabla.getM() == 11);
    assert(tabla.getN() == 0);
    assert(tabla.getTotalRehashes() == 0);

    vector<string> ciudades = {
        "madrid", "barcelona", "sevilla", "lisboa",
        "paris", "lyon", "marseille", "berlin",
        "munich", "roma", "milan", "viena"
    };

    for (int i = 0; i < static_cast<int>(ciudades.size()); i++) {
        tabla.insertar(ciudades[i], i);
        // Al insertar la 9na ciudad (i == 8): 9/11 = 0.818 > 0.75 -> rehash a primo >= 22 (23)
        if (i == 7) {
            assert(tabla.getM() == 11);
            assert(tabla.getTotalRehashes() == 0);
        }
        if (i == 8) {
            assert(tabla.getM() == 23);
            assert(tabla.getTotalRehashes() == 1);
        }
    }

    // Probar insercion duplicada (no debe incrementar n)
    bool insertadoDuplicado = tabla.insertar("madrid", 99);
    assert(!insertadoDuplicado);
    assert(tabla.getN() == 12);

    // Busqueda exitosa y fallida
    ResultadoBusquedaHash b1 = tabla.buscar("sevilla");
    assert(b1.encontrada && b1.indiceVertice == 2 && b1.comparaciones >= 1);

    ResultadoBusquedaHash b2 = tabla.buscar("ciudad_inexistente");
    assert(!b2.encontrada);

    EstadisticasTablaHash est = tabla.obtenerEstadisticas();
    cout << "  m=" << est.m << ", n=" << est.n
         << ", alpha=" << fixed << setprecision(4) << est.factorCarga
         << ", vacias=" << est.casillasVacias
         << ", listaMasLarga=" << est.listaMasLarga
         << ", rehashes=" << est.totalRehashes
         << ", promCompsExitosas=" << est.promedioComparacionesExitosas << endl;
    cout << "  OK: TablaHash paso todas las aserciones." << endl << endl;
}

void probarGrafoBFSDFS() {
    cout << "2. PRUEBA GRAFO DIRIGIDO, BFS Y DFS PREORDEN (GRAFO MANUAL) " << endl;
    Graph g;

    // Vertices: 0:Madrid, 1:Barcelona, 2:Sevilla, 3:Lisboa, 4:Reikiavik (aislada)
    int idxMadrid = g.addVertex("Madrid", "madrid");
    int idxBarna = g.addVertex("Barcelona", "barcelona");
    int idxSevilla = g.addVertex("Sevilla", "sevilla");
    int idxLisboa = g.addVertex("Lisboa", "lisboa");
    int idxReikiavik = g.addVertex("Reikiavik", "reikiavik");

    // Orden alfabetico por nombre normalizado:
    // barcelona(1), lisboa(3), madrid(0), reikiavik(4), sevilla(2)
    vector<int> ordenAlf = {idxBarna, idxLisboa, idxMadrid, idxReikiavik, idxSevilla};

    // Conexiones dirigidas:
    // Madrid -> Barcelona (tren: 150 min / 620 km, carro: 360 min / 620 km)
    g.addEdge(idxMadrid, idxBarna, {true, 150, 620}, {true, 360, 620});
    // Madrid -> Sevilla (tren: 160 min / 530 km, carro: 310 min / 530 km)
    g.addEdge(idxMadrid, idxSevilla, {true, 160, 530}, {true, 310, 530});
    // Barcelona -> Sevilla (solo carro: 580 min / 990 km)
    g.addEdge(idxBarna, idxSevilla, {false, 0, 0}, {true, 580, 990});
    // Sevilla -> Lisboa (solo carro: 270 min / 460 km)
    g.addEdge(idxSevilla, idxLisboa, {false, 0, 0}, {true, 270, 460});

    // BFS desde Madrid (0):
    // Nivel 0: Madrid
    // Nivel 1 (en orden alfabetico): Barcelona, Sevilla
    // Nivel 2: Lisboa
    // No alcanzable: Reikiavik
    ResultadoRecorrido resBFS = g.BFS(idxMadrid, ordenAlf);
    assert(resBFS.ordenIndices.size() == 4);
    assert(resBFS.ordenIndices[0] == idxMadrid);
    assert(resBFS.ordenIndices[1] == idxBarna);
    assert(resBFS.ordenIndices[2] == idxSevilla);
    assert(resBFS.ordenIndices[3] == idxLisboa);
    assert(resBFS.niveles[idxMadrid] == 0);
    assert(resBFS.niveles[idxBarna] == 1);
    assert(resBFS.niveles[idxSevilla] == 1);
    assert(resBFS.niveles[idxLisboa] == 2);
    assert(resBFS.niveles[idxReikiavik] == -1);
    assert(resBFS.noAlcanzables.size() == 1 && resBFS.noAlcanzables[0] == idxReikiavik);

    cout << "  BFS desde Madrid: ";
    for (size_t i = 0; i < resBFS.ordenIndices.size(); i++) {
        int u = resBFS.ordenIndices[i];
        cout << g.getVertex(u).original << "(niv " << resBFS.niveles[u] << ") ";
    }
    cout << "| No alcanzables: " << g.getVertex(resBFS.noAlcanzables[0]).original << endl;

    // DFS preorden desde Madrid (0):
    // Madrid -> Barcelona -> Sevilla -> Lisboa
    ResultadoRecorrido resDFS = g.DFSPreorden(idxMadrid, ordenAlf);
    assert(resDFS.ordenIndices.size() == 4);
    assert(resDFS.ordenIndices[0] == idxMadrid);
    assert(resDFS.ordenIndices[1] == idxBarna);
    assert(resDFS.ordenIndices[2] == idxSevilla);
    assert(resDFS.ordenIndices[3] == idxLisboa);
    assert(resDFS.noAlcanzables.size() == 1 && resDFS.noAlcanzables[0] == idxReikiavik);

    cout << "  DFS preorden desde Madrid: ";
    for (size_t i = 0; i < resDFS.ordenIndices.size(); i++) {
        cout << g.getVertex(resDFS.ordenIndices[i]).original << " ";
    }
    cout << endl;
    cout << "  OK: BFS y DFS coincidieron con el resultado manual." << endl << endl;
}

void probarDijkstraManual() {
    cout << "3. PRUEBA DIJKSTRA CON MIN-HEAP Y ELIMINACION PEREZOSA " << endl;
    Graph g;
    int idxA = g.addVertex("CiudadA", "ciudada");
    int idxB = g.addVertex("CiudadB", "ciudadb");
    int idxC = g.addVertex("CiudadC", "ciudadc");
    int idxD = g.addVertex("CiudadD", "ciudadd");

    // Grafo de prueba para forzar relajacion, un pop descartado y diferencia entre km y min
    g.addEdge(idxA, idxB, {true, 100, 200}, {true, 120, 200});
    g.addEdge(idxA, idxC, {true, 20, 90},   {true, 30, 90});
    g.addEdge(idxC, idxB, {true, 30, 150},  {true, 40, 150});
    g.addEdge(idxB, idxD, {true, 50, 100},  {true, 60, 100});

    ResultadoDijkstra trenMin = dijkstraConHeap(g, idxA, idxD, TipoMedio::TREN, TipoMetrica::MINUTOS);
    ResultadoDijkstra trenKm  = dijkstraConHeap(g, idxA, idxD, TipoMedio::TREN, TipoMetrica::KM);
    ResultadoDijkstra sinRuta = dijkstraConHeap(g, idxD, idxA, TipoMedio::TREN, TipoMetrica::KM);

    assert(trenMin.existeRuta);
    assert(trenMin.totalMinutos == 100);
    assert(trenMin.numTramos == 3);
    assert(trenMin.popsDescartados == 1);

    assert(trenKm.existeRuta);
    assert(trenKm.totalKm == 300);
    assert(trenKm.numTramos == 2);

    assert(!sinRuta.existeRuta);

    imprimirCaminoPrueba(g, trenMin, "Tren mas rapida A->B");
    imprimirCaminoPrueba(g, trenKm,  "Tren mas corta  A->B");
    imprimirCaminoPrueba(g, sinRuta, "Tren inexistente D->A");
    cout << "  OK: Dijkstra, eliminacion perezosa y rutas distintas verificadas." << endl << endl;
}

void ejecutarExperimentoB3() {
    cout << "4. EXPERIMENTO B.3: POLINOMIAL HORNER BASE 31 VS PRIMER CARACTER MOD M " << endl;

    vector<string> muestraCiudades = {
        "madrid", "malaga", "milan", "munich", "marseille", "manchester",
        "barcelona", "berlin", "brussels", "budapest", "bucharest", "bologna",
        "paris", "prague", "porto", "palermo",
        "lisboa", "lyon", "london", "luxembourg",
        "sevilla", "stockholm", "stuttgart", "strasbourg",
        "roma", "rotterdam", "reikiavik", "riga",
        "viena", "valencia", "venice", "varsovia",
        "amsterdam", "athens", "antwerp", "angers",
        "zurich", "zagreb", "zaragoza", "ostersund"
    };

    TablaHashCiudades hashPolinomial(11, TipoFuncionHash::POLINOMIAL_HORNER_31);
    TablaHashCiudades hashPrimerChar(11, TipoFuncionHash::PRIMER_CARACTER_MOD_M);

    for (int i = 0; i < static_cast<int>(muestraCiudades.size()); i++) {
        hashPolinomial.insertar(muestraCiudades[i], i);
        hashPrimerChar.insertar(muestraCiudades[i], i);
    }

    EstadisticasTablaHash e1 = hashPolinomial.obtenerEstadisticas();
    EstadisticasTablaHash e2 = hashPrimerChar.obtenerEstadisticas();

    cout << left << setw(28) << "Metrica"
         << setw(22) << "Polinomial (Horner)"
         << setw(22) << "Primer Caracter % m" << endl;
    cout << string(72, '-') << endl;
    cout << left << setw(28) << "m final"
         << setw(22) << e1.m << setw(22) << e2.m << endl;
    cout << left << setw(28) << "n elementos"
         << setw(22) << e1.n << setw(22) << e2.n << endl;
    cout << left << setw(28) << "Factor de carga (alpha)"
         << setw(22) << fixed << setprecision(4) << e1.factorCarga
         << setw(22) << fixed << setprecision(4) << e2.factorCarga << endl;
    cout << left << setw(28) << "Casillas vacias"
         << setw(22) << e1.casillasVacias << setw(22) << e2.casillasVacias << endl;
    cout << left << setw(28) << "Lista mas larga"
         << setw(22) << e1.listaMasLarga << setw(22) << e2.listaMasLarga << endl;
    cout << left << setw(28) << "Total rehashes"
         << setw(22) << e1.totalRehashes << setw(22) << e2.totalRehashes << endl;
    cout << left << setw(28) << "Prom. comps busqueda exitosa"
         << setw(22) << fixed << setprecision(4) << e1.promedioComparacionesExitosas
         << setw(22) << fixed << setprecision(4) << e2.promedioComparacionesExitosas << endl;
    cout << endl;
}

int main() {
    probarTablaHashYRehash();
    probarGrafoBFSDFS();
    probarDijkstraManual();
    ejecutarExperimentoB3();

    cout << "Todas las pruebas de tests.cpp finalizaron correctamente." << endl;
    return 0;
}