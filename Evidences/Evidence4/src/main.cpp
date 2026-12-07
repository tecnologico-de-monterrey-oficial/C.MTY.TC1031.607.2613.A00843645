#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "../include/Algorithms.h"
#include "../include/Graph.h"
#include "../include/HashTable.h"

using namespace std;

struct RutaCsv {
    string origenOrig;
    string origenNorm;
    string destinoOrig;
    string destinoNorm;
    MedioTransporte tren;
    MedioTransporte carro;
};

string trimEspacios(const string& s) {
    size_t ini = 0;
    while (ini < s.size() && (s[ini] == ' ' || s[ini] == '\t' || s[ini] == '\r' || s[ini] == '\n')) {
        ini++;
    }
    size_t fin = s.size();
    while (fin > ini && (s[fin - 1] == ' ' || s[fin - 1] == '\t' || s[fin - 1] == '\r' || s[fin - 1] == '\n')) {
        fin--;
    }
    return s.substr(ini, fin - ini);
}

// Normaliza a minusculas y reemplaza acentos UTF-8 comunes para que Malaga -> malaga y Ostersund -> ostersund
string normalizarNombre(const string& texto) {
    string limpio = trimEspacios(texto);
    string res;
    res.reserve(limpio.size());

    for (size_t i = 0; i < limpio.size(); i++) {
        unsigned char c = static_cast<unsigned char>(limpio[i]);

        // Secuencias UTF-8 de 2 bytes (acentos y dieresis comunes en latin)
        if (c == 0xC3 && i + 1 < limpio.size()) {
            unsigned char sig = static_cast<unsigned char>(limpio[i + 1]);
            char repl = 0;
            if (sig == 0xA1 || sig == 0xA0 || sig == 0xA2 || sig == 0xA4 ||
                sig == 0x81 || sig == 0x80 || sig == 0x82 || sig == 0x84) {
                repl = 'a';
            } else if (sig == 0xA9 || sig == 0xA8 || sig == 0xAA || sig == 0xAB ||
                       sig == 0x89 || sig == 0x88 || sig == 0x8A || sig == 0x8B) {
                repl = 'e';
            } else if (sig == 0xAD || sig == 0xAC || sig == 0xAE || sig == 0xAF ||
                       sig == 0x8D || sig == 0x8C || sig == 0x8E || sig == 0x8F) {
                repl = 'i';
            } else if (sig == 0xB3 || sig == 0xB2 || sig == 0xB4 || sig == 0xB6 ||
                       sig == 0x93 || sig == 0x92 || sig == 0x94 || sig == 0x96) {
                repl = 'o';
            } else if (sig == 0xBA || sig == 0xB9 || sig == 0xBB || sig == 0xBC ||
                       sig == 0x9A || sig == 0x99 || sig == 0x9B || sig == 0x9C) {
                repl = 'u';
            } else if (sig == 0xB1 || sig == 0x91) {
                repl = 'n';
            }

            if (repl != 0) {
                res.push_back(repl);
                i++;
                continue;
            }
        }

        res.push_back(static_cast<char>(tolower(c)));
    }

    return res;
}

bool parsearTiempoHmm(const string& raw, int& minutosOut) {
    string s = trimEspacios(raw);
    size_t pos = s.find(':');
    if (pos == string::npos || pos == 0 || pos + 3 != s.size()) {
        return false;
    }

    string horasStr = s.substr(0, pos);
    string minsStr = s.substr(pos + 1);

    if (minsStr.size() != 2 || !isdigit(static_cast<unsigned char>(minsStr[0])) ||
        !isdigit(static_cast<unsigned char>(minsStr[1]))) {
        return false;
    }

    for (size_t i = 0; i < horasStr.size(); i++) {
        if (!isdigit(static_cast<unsigned char>(horasStr[i]))) {
            return false;
        }
    }

    int horas = 0;
    int mins = 0;
    try {
        horas = stoi(horasStr);
        mins = stoi(minsStr);
    } catch (...) {
        return false;
    }

    if (horas < 0 || mins < 0 || mins > 59) {
        return false;
    }

    minutosOut = horas * 60 + mins;
    return true;
}

bool parsearDistanciaPositiva(const string& raw, int& kmOut) {
    string s = trimEspacios(raw);
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); i++) {
        if (!isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    try {
        kmOut = stoi(s);
    } catch (...) {
        return false;
    }
    return kmOut > 0;
}

bool parsearMedio(const string& tiempoRaw, const string& distRaw, MedioTransporte& medioOut, string& errorMotivo) {
    string t = trimEspacios(tiempoRaw);
    string d = trimEspacios(distRaw);

    if (t.empty() && d.empty()) {
        medioOut.existe = false;
        medioOut.minutos = 0;
        medioOut.km = 0;
        return true;
    }

    if (t.empty() || d.empty()) {
        errorMotivo = "datos incompletos en medio de transporte";
        return false;
    }

    int mins = 0;
    int km = 0;
    if (!parsearTiempoHmm(t, mins)) {
        errorMotivo = "tiempo invalido (esperado h:mm con minutos 00-59)";
        return false;
    }
    if (!parsearDistanciaPositiva(d, km)) {
        errorMotivo = "distancia invalida (esperado entero positivo)";
        return false;
    }

    medioOut.existe = true;
    medioOut.minutos = mins;
    medioOut.km = km;
    return true;
}

string formatearHmm(int totalMinutos) {
    int h = totalMinutos / 60;
    int m = totalMinutos % 60;
    ostringstream oss;
    oss << h << ":" << setw(2) << setfill('0') << m;
    return oss.str();
}

vector<string> dividirCsvLinea(const string& linea) {
    vector<string> campos;
    string actual;
    for (size_t i = 0; i < linea.size(); i++) {
        if (linea[i] == ',') {
            campos.push_back(actual);
            actual.clear();
        } else {
            actual.push_back(linea[i]);
        }
    }
    campos.push_back(actual);
    return campos;
}

bool cargarDatos(const string& rutaCsv, Graph& grafo, TablaHashCiudades& tablaHash, vector<RutaCsv>& rutasValidas) {
    ifstream archivo(rutaCsv);
    if (!archivo.is_open()) {
        cout << "Error: no se pudo abrir el archivo " << rutaCsv << endl;
        return false;
    }

    string linea;
    int numLinea = 0;
    int totalLeidos = 0;
    int totalDescartados = 0;

    // Renglon 1: encabezado
    if (getline(archivo, linea)) {
        numLinea++;
    }

    while (getline(archivo, linea)) {
        numLinea++;
        if (trimEspacios(linea).empty()) {
            totalLeidos++;
            totalDescartados++;
            cout << "Linea " << numLinea << " descartada: renglon vacio." << endl;
            continue;
        }

        totalLeidos++;
        vector<string> campos = dividirCsvLinea(linea);
        if (campos.size() != 6) {
            totalDescartados++;
            cout << "Linea " << numLinea << " descartada: no tiene exactamente 6 campos (" << campos.size() << ")." << endl;
            continue;
        }

        string origRaw = trimEspacios(campos[0]);
        string destRaw = trimEspacios(campos[1]);
        string origNorm = normalizarNombre(origRaw);
        string destNorm = normalizarNombre(destRaw);

        if (origNorm.empty() || destNorm.empty()) {
            totalDescartados++;
            cout << "Linea " << numLinea << " descartada: ciudad de origen o destino vacia." << endl;
            continue;
        }

        if (origNorm == destNorm) {
            totalDescartados++;
            cout << "Linea " << numLinea << " descartada: origen y destino son la misma ciudad." << endl;
            continue;
        }

        MedioTransporte tren;
        MedioTransporte carro;
        string motivoMedio;
        if (!parsearMedio(campos[2], campos[3], tren, motivoMedio)) {
            totalDescartados++;
            cout << "Linea " << numLinea << " descartada: tren -> " << motivoMedio << "." << endl;
            continue;
        }
        if (!parsearMedio(campos[4], campos[5], carro, motivoMedio)) {
            totalDescartados++;
            cout << "Linea " << numLinea << " descartada: carro -> " << motivoMedio << "." << endl;
            continue;
        }

        if (!tren.existe && !carro.existe) {
            totalDescartados++;
            cout << "Linea " << numLinea << " descartada: sin datos de tren ni de carro." << endl;
            continue;
        }

        // Verificar si ya existe la arista dirigida origen -> destino (se conserva la primera)
        ResultadoBusquedaHash busOrig = tablaHash.buscar(origNorm);
        ResultadoBusquedaHash busDest = tablaHash.buscar(destNorm);
        if (busOrig.encontrada && busDest.encontrada && grafo.hasEdge(busOrig.indiceVertice, busDest.indiceVertice)) {
            totalDescartados++;
            cout << "Linea " << numLinea << " descartada: conexion repetida " << origRaw << " -> " << destRaw << "." << endl;
            continue;
        }

        // Agregar ciudades a grafo y tabla hash solo desde renglones validos
        int idxOrig = -1;
        if (!busOrig.encontrada) {
            idxOrig = grafo.addVertex(origRaw, origNorm);
            tablaHash.insertar(origNorm, idxOrig);
        } else {
            idxOrig = busOrig.indiceVertice;
        }

        int idxDest = -1;
        if (!busDest.encontrada) {
            idxDest = grafo.addVertex(destRaw, destNorm);
            tablaHash.insertar(destNorm, idxDest);
        } else {
            idxDest = busDest.indiceVertice;
        }

        grafo.addEdge(idxOrig, idxDest, tren, carro, true);

        RutaCsv r;
        r.origenOrig = origRaw;
        r.origenNorm = origNorm;
        r.destinoOrig = destRaw;
        r.destinoNorm = destNorm;
        r.tren = tren;
        r.carro = carro;
        rutasValidas.push_back(r);
    }

    EstadisticasTablaHash est = tablaHash.obtenerEstadisticas();
    cout << "\n=== RESUMEN DE CARGA ===" << endl;
    cout << "Renglones de datos leidos: " << totalLeidos << endl;
    cout << "Renglones validos:         " << rutasValidas.size() << endl;
    cout << "Renglones descartados:     " << totalDescartados << endl;
    cout << "Numero de ciudades:        " << grafo.size() << endl;
    cout << "Hash m=" << est.m << ", n=" << est.n
         << ", alpha=" << fixed << setprecision(4) << est.factorCarga
         << ", vacias=" << est.casillasVacias
         << ", listaMasLarga=" << est.listaMasLarga
         << ", rehashes=" << est.totalRehashes << endl;

    return true;
}

vector<int> obtenerIndicesOrdenados(const Graph& grafo, long long& comparacionesOut) {
    vector<int> indices;
    indices.reserve(grafo.size());
    for (int i = 0; i < grafo.size(); i++) {
        indices.push_back(i);
    }
    comparacionesOut = 0;
    if (!indices.empty()) {
        mergeSortVertices(grafo, indices, 0, static_cast<int>(indices.size()) - 1, comparacionesOut);
    }
    return indices;
}

void imprimirDetalleRuta(const Graph& grafo, const ResultadoDijkstra& res, const string& titulo) {
    cout << "  * " << titulo << ": ";
    if (!res.existeRuta) {
        cout << "No hay ruta disponible por este medio."
             << " (pushes=" << res.pushes << ", pops=" << res.pops
             << ", popDescartados=" << res.popsDescartados
             << ", relajaciones=" << res.relajaciones << ")" << endl;
        return;
    }

    for (size_t i = 0; i < res.caminoIndices.size(); i++) {
        cout << grafo.getVertex(res.caminoIndices[i]).original;
        if (i + 1 < res.caminoIndices.size()) cout << " -> ";
    }
    cout << " | Distancia: " << res.totalKm << " km"
         << " | Tiempo: " << formatearHmm(res.totalMinutos)
         << " | Tramos: " << res.numTramos
         << " | pushes=" << res.pushes
         << ", pops=" << res.pops
         << ", popDescartados=" << res.popsDescartados
         << ", relajaciones=" << res.relajaciones << endl;
}

string caminoComoTexto(const Graph& grafo, const vector<int>& camino) {
    string s;
    for (size_t i = 0; i < camino.size(); i++) {
        s += grafo.getVertex(camino[i]).original;
        if (i + 1 < camino.size()) s += " -> ";
    }
    return s;
}

int main() {
    Graph grafo;
    TablaHashCiudades tablaHash(11, TipoFuncionHash::POLINOMIAL_HORNER_31);
    vector<RutaCsv> rutasValidas;

    //rutas habituales del proyecto
    vector<string> posiblesRutas = {
        "EuropeCities2026.csv",
        "data/EuropeCities2026.csv",
        "../data/EuropeCities2026.csv",
        "../EuropeCities2026.csv"
    };

    bool cargado = false;
    for (size_t i = 0; i < posiblesRutas.size(); i++) {
        ifstream prueba(posiblesRutas[i]);
        if (prueba.good()) {
            prueba.close();
            cargado = cargarDatos(posiblesRutas[i], grafo, tablaHash, rutasValidas);
            break;
        }
    }

    if (!cargado) {
        cargado = cargarDatos("EuropeCities2026.csv", grafo, tablaHash, rutasValidas);
    }

    if (!cargado) {
        return 1;
    }

    string opcionStr;
    while (true) {
        cout << "\n--- MENU PRINCIPAL ---" << endl;
        cout << "1. Ciudades en orden alfabetico" << endl;
        cout << "2. Lista de adyacencia" << endl;
        cout << "3. Recorridos del grafo (BFS y DFS)" << endl;
        cout << "4. Rutas entre dos ciudades" << endl;
        cout << "5. Salir" << endl;
        cout << "Elige una opcion: ";

        if (!getline(cin, opcionStr)) {
            break;
        }
        string opTrim = trimEspacios(opcionStr);
        if (opTrim.empty()) {
            cout << "Entrada vacia. Ingresa un numero del 1 al 5." << endl;
            continue;
        }

        int opcion = 0;
        try {
            size_t idxFin = 0;
            opcion = stoi(opTrim, &idxFin);
            if (idxFin != opTrim.size()) {
                cout << "Entrada invalida. Ingresa un numero del 1 al 5." << endl;
                continue;
            }
        } catch (...) {
            cout << "Entrada invalida. Ingresa un numero del 1 al 5." << endl;
            continue;
        }

        if (opcion == 1) {
            cout << "\nPrediccion antes de ordenar: al normalizar (minusculas y sin acentos), "
                 << "'Malaga' -> 'malaga' y 'Ostersund' -> 'ostersund' se ordenan por alfabeto base; "
                 << "comparando string directo con bytes UTF-8, las mayusculas y caracteres acentuados "
                 << "quedan desplazados respecto al orden alfabetico esperado." << endl;

            long long comps = 0;
            vector<int> orden = obtenerIndicesOrdenados(grafo, comps);

            ofstream out1("output602-1.out");
            for (size_t i = 0; i < orden.size(); i++) {
                out1 << grafo.getVertex(orden[i]).original << "\n";
            }
            out1.close();

            cout << "Algoritmo usado: Merge Sort propio" << endl;
            cout << "Numero de ciudades: " << orden.size() << endl;
            cout << "Comparaciones realizadas: " << comps << endl;
            cout << "Archivo generado: output602-1.out" << endl;

        } else if (opcion == 2) {
            long long compsDummy = 0;
            vector<int> orden = obtenerIndicesOrdenados(grafo, compsDummy);

            ofstream out2("output602-2.out");
            for (size_t i = 0; i < orden.size(); i++) {
                int u = orden[i];
                const vector<AristaRuta>& ady = grafo.getAdj(u);

                // Recolectar vecinos ordenados alfabeticamente por nombre normalizado
                vector<int> vecinosOrdenados;
                for (size_t k = 0; k < orden.size(); k++) {
                    int cand = orden[k];
                    if (grafo.hasEdge(u, cand)) {
                        vecinosOrdenados.push_back(cand);
                    }
                }

                out2 << grafo.getVertex(u).original << " -> ";
                if (vecinosOrdenados.empty()) {
                    out2 << "-\n";
                } else {
                    for (size_t vPos = 0; vPos < vecinosOrdenados.size(); vPos++) {
                        int v = vecinosOrdenados[vPos];
                        const AristaRuta* ar = grafo.getEdge(u, v);
                        string strTren = (ar && ar->tren.existe)
                            ? ("tren " + formatearHmm(ar->tren.minutos) + " " + to_string(ar->tren.km) + " km")
                            : "tren -";
                        string strCarro = (ar && ar->carro.existe)
                            ? ("carro " + formatearHmm(ar->carro.minutos) + " " + to_string(ar->carro.km) + " km")
                            : "carro -";

                        out2 << grafo.getVertex(v).original << " (" << strTren << " | " << strCarro << ")";
                        if (vPos + 1 < vecinosOrdenados.size()) {
                            out2 << ", ";
                        }
                    }
                    out2 << "\n";
                }
                (void)ady;
            }
            out2.close();

            EstadisticasTablaHash est = tablaHash.obtenerEstadisticas();
            cout << "Archivo generado: output602-2.out" << endl;
            cout << "Estadisticas tabla hash -> m=" << est.m
                 << ", n=" << est.n
                 << ", alpha=" << fixed << setprecision(4) << est.factorCarga
                 << ", vacias=" << est.casillasVacias
                 << ", listaMasLarga=" << est.listaMasLarga
                 << ", rehashes=" << est.totalRehashes << endl;

        } else if (opcion == 3) {
            int inicioIdx = -1;
            while (inicioIdx == -1) {
                cout << "Ingresa la ciudad de inicio: ";
                string ciudadStr;
                if (!getline(cin, ciudadStr)) return 0;
                string norm = normalizarNombre(ciudadStr);
                if (norm.empty()) {
                    cout << "Ciudad vacia. Intenta de nuevo." << endl;
                    continue;
                }
                ResultadoBusquedaHash bus = tablaHash.buscar(norm);
                if (!bus.encontrada) {
                    cout << "La ciudad '" << trimEspacios(ciudadStr) << "' no existe en el grafo. Intenta de nuevo." << endl;
                } else {
                    inicioIdx = bus.indiceVertice;
                }
            }

            long long compsDummy = 0;
            vector<int> orden = obtenerIndicesOrdenados(grafo, compsDummy);

            ResultadoRecorrido bfsRes = grafo.BFS(inicioIdx, orden);
            ResultadoRecorrido dfsRes = grafo.DFSPreorden(inicioIdx, orden);

            ofstream out3("output602-3.out");
            cout << "\nBFS desde " << grafo.getVertex(inicioIdx).original << ":" << endl;
            for (size_t i = 0; i < bfsRes.ordenIndices.size(); i++) {
                int u = bfsRes.ordenIndices[i];
                string lineaOut = grafo.getVertex(u).original + " (nivel " + to_string(bfsRes.niveles[u]) + ")";
                cout << "  " << lineaOut << endl;
                out3 << lineaOut << "\n";
            }
            string noAlcBfs = "No alcanzables: ";
            if (bfsRes.noAlcanzables.empty()) {
                noAlcBfs += "-";
            } else {
                for (size_t i = 0; i < bfsRes.noAlcanzables.size(); i++) {
                    noAlcBfs += grafo.getVertex(bfsRes.noAlcanzables[i]).original;
                    if (i + 1 < bfsRes.noAlcanzables.size()) noAlcBfs += ", ";
                }
            }
            cout << "  " << noAlcBfs << endl;
            out3 << noAlcBfs << "\n";
            out3.close();

            ofstream out4("output602-4.out");
            cout << "\nDFS (preorden) desde " << grafo.getVertex(inicioIdx).original << ":" << endl;
            for (size_t i = 0; i < dfsRes.ordenIndices.size(); i++) {
                int u = dfsRes.ordenIndices[i];
                string lineaOut = grafo.getVertex(u).original + " (orden " + to_string(i + 1) + ")";
                cout << "  " << lineaOut << endl;
                out4 << lineaOut << "\n";
            }
            string noAlcDfs = "No alcanzables: ";
            if (dfsRes.noAlcanzables.empty()) {
                noAlcDfs += "-";
            } else {
                for (size_t i = 0; i < dfsRes.noAlcanzables.size(); i++) {
                    noAlcDfs += grafo.getVertex(dfsRes.noAlcanzables[i]).original;
                    if (i + 1 < dfsRes.noAlcanzables.size()) noAlcDfs += ", ";
                }
            }
            cout << "  " << noAlcDfs << endl;
            out4 << noAlcDfs << "\n";
            out4.close();

            cout << "Archivos generados: output602-3.out y output602-4.out" << endl;

        } else if (opcion == 4) {
            int origIdx = -1;
            int destIdx = -1;

            while (origIdx == -1 || destIdx == -1) {
                origIdx = -1;
                destIdx = -1;

                cout << "Ciudad origen: ";
                string origStr;
                if (!getline(cin, origStr)) return 0;

                cout << "Ciudad destino: ";
                string destStr;
                if (!getline(cin, destStr)) return 0;

                string origNorm = normalizarNombre(origStr);
                string destNorm = normalizarNombre(destStr);

                ResultadoBusquedaHash bOrig = tablaHash.buscar(origNorm);
                ResultadoBusquedaHash bDest = tablaHash.buscar(destNorm);

                if (!bOrig.encontrada && !bDest.encontrada) {
                    cout << "Ni la ciudad de origen ni la de destino existen. Intenta de nuevo." << endl;
                    continue;
                }
                if (!bOrig.encontrada) {
                    cout << "La ciudad de origen '" << trimEspacios(origStr) << "' no existe. Intenta de nuevo." << endl;
                    continue;
                }
                if (!bDest.encontrada) {
                    cout << "La ciudad de destino '" << trimEspacios(destStr) << "' no existe. Intenta de nuevo." << endl;
                    continue;
                }
                if (bOrig.indiceVertice == bDest.indiceVertice) {
                    cout << "Origen y destino son la misma ciudad (" << grafo.getVertex(bOrig.indiceVertice).original
                         << "). Elige dos ciudades distintas." << endl;
                    continue;
                }

                origIdx = bOrig.indiceVertice;
                destIdx = bDest.indiceVertice;
            }

            cout << "Prediccion previa: ¿crees que la ruta mas corta y la mas rapida seran iguales? ¿Que medio sera mas rapido? (escribe tu prediccion): ";
            string pred;
            getline(cin, pred);

            ResultadoDijkstra trenCorto  = dijkstraConHeap(grafo, origIdx, destIdx, TipoMedio::TREN, TipoMetrica::KM);
            ResultadoDijkstra trenRapido = dijkstraConHeap(grafo, origIdx, destIdx, TipoMedio::TREN, TipoMetrica::MINUTOS);
            ResultadoDijkstra carroCorto = dijkstraConHeap(grafo, origIdx, destIdx, TipoMedio::CARRO, TipoMetrica::KM);
            ResultadoDijkstra carroRapido= dijkstraConHeap(grafo, origIdx, destIdx, TipoMedio::CARRO, TipoMetrica::MINUTOS);

            cout << "\nRutas de " << grafo.getVertex(origIdx).original << " -> " << grafo.getVertex(destIdx).original << ":" << endl;
            imprimirDetalleRuta(grafo, trenCorto,  "Tren - Mas corta (km)");
            imprimirDetalleRuta(grafo, trenRapido, "Tren - Mas rapida (tiempo)");
            imprimirDetalleRuta(grafo, carroCorto, "Carro - Mas corta (km)");
            imprimirDetalleRuta(grafo, carroRapido,"Carro - Mas rapida (tiempo)");

            if (trenCorto.existeRuta && trenRapido.existeRuta &&
                caminoComoTexto(grafo, trenCorto.caminoIndices) != caminoComoTexto(grafo, trenRapido.caminoIndices)) {
                cout << "  -> Nota: En TREN, la ruta mas corta en km y la mas rapida en tiempo son diferentes." << endl;
            }
            if (carroCorto.existeRuta && carroRapido.existeRuta &&
                caminoComoTexto(grafo, carroCorto.caminoIndices) != caminoComoTexto(grafo, carroRapido.caminoIndices)) {
                cout << "  -> Nota: En CARRO, la ruta mas corta en km y la mas rapida en tiempo son diferentes." << endl;
            }

        } else if (opcion == 5) {
            cout << "Saliendo del programa..." << endl;
            break;
        } else {
            cout << "Opcion fuera de rango. Elige un numero del 1 al 5." << endl;
        }
    }

    return 0;
}