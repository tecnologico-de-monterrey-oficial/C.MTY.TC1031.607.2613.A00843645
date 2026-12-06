//Daniela Chávez Ibarra
//A00843645
#include "hashTable.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Lee las matriculas de Students.csv 
vector<string> leerMatriculasCSV(const string& rutaArchivo) {
    vector<string> matriculas;
    ifstream archivo(rutaArchivo);
    string linea;

    while (getline(archivo, linea)) {
        // Limpiar posibles espacios
        while (!linea.empty() && (linea.back() == '\r' || linea.back() == ' ' || linea.back() == '\t')) {
            linea.pop_back();
        }
        size_t inicio = linea.find_first_not_of(" \t");
        if (inicio == string::npos) {
            continue;
        }
        linea = linea.substr(inicio);
        if (!linea.empty()) {
            matriculas.push_back(linea);
        }
    }

    return matriculas;
}

// metricas calculadas para una tabla
void imprimirEstadisticas(const string& titulo, const EstadisticasHash& st) {
    cout << "--- Estadisticas (" << titulo << ") ---\n";
    cout << "n: " << st.n << " | m: " << st.m
         << " | factor de carga (alpha): " << fixed << setprecision(4) << st.factorCarga << "\n";
    cout << "Casillas vacias: " << st.casillasVacias
         << " | Colisiones: " << st.colisiones
         << " | Racha maxima (lista/bloque): " << st.rachaMaxima
         << " | Casillas BORRADA: " << st.casillasBorradas << "\n";
    cout << "Promedio busquedas exitosas: " << fixed << setprecision(4) << st.promedioExitosas << "\n";
}

// Duplica cout hacia un archivo de salida usando un buffer auxiliar
class SalidaDual {
private:
    streambuf* bufOriginal;
    ofstream archivo;
    streambuf* bufAux;

public:
    SalidaDual(const string& nombreArchivo)
        : bufOriginal(cout.rdbuf()), archivo(nombreArchivo), bufAux(nullptr) {
        if (archivo.is_open()) {
            // Se usa un tee simple via flujo o se redirige directamente si es unico
            cout.rdbuf(archivo.rdbuf());
        }
    }

    ~SalidaDual() {
        cout.rdbuf(bufOriginal);
    }
};

// Ejecuta los 6 pasos del escenario 
void ejecutarEscenarioEnFlujo(ostream& out, const vector<string>& matriculas) {
    streambuf* anterior = cout.rdbuf(out.rdbuf());

    const vector<string> bajas = {
        "A01287161", "A01287044", "A00844802"
    };

    const vector<string> busquedas = {
        "A01724225", "A00846007", "A00844457",
        "A00845422", "A00843645", "A01287161"
    };

    const vector<string> altas = {
        "A00846007", "A01700026", "A01287161", "A01700009"
    };

    TablaEncadenamiento tabEnc(31);
    TablaSondeoLineal tabSon(31, false);

    //  Students.csv con m = 31 
    cout << "--\n";
    cout << " Cargar Students.csv con m = 31\n";
    cout << "----\n";
    for (const string& mat : matriculas) {
        tabEnc.insertar(mat);
        tabSon.insertar(mat);
    }

    cout << "\n[Encadenamiento]\n";
    tabEnc.imprimir();
    imprimirEstadisticas("Encadenamiento - Paso 1", tabEnc.obtenerEstadisticas());

    cout << "\n[Sondeo Lineal]\n";
    tabSon.imprimir();
    imprimirEstadisticas("Sondeo Lineal - Paso 1", tabSon.obtenerEstadisticas());

    // bajas
    cout << "\n---\n";
    cout << " Bajas\n";
    cout << "----\n";
    for (const string& mat : bajas) {
        bool okEnc = tabEnc.eliminar(mat);
        bool okSon = tabSon.eliminar(mat);
        cout << "Baja " << mat << " -> Encadenamiento: " << (okEnc ? "OK" : "NO ENCONTRADA")
             << " | Sondeo: " << (okSon ? "OK" : "NO ENCONTRADA") << "\n";
    }

    cout << "\n[Encadenamiento tras bajas]\n";
    tabEnc.imprimir();

    cout << "\n[Sondeo Lineal tras bajas]\n";
    tabSon.imprimir();

    // Busquedas 
    cout << "\n ---- \n";
    cout << "Busquedas\n";
    cout << " - - - \n";
    for (const string& mat : busquedas) {
        ResultadoBusqueda rEnc = tabEnc.buscar(mat);
        ResultadoBusqueda rSon = tabSon.buscar(mat);

        cout << "Buscar " << mat << ":\n";
        cout << "  Encadenamiento -> " << (rEnc.encontrada ? "ENCONTRADA" : "NO ENCONTRADA")
             << " (casilla " << rEnc.indice << ", comparaciones: " << rEnc.pasos << ")\n";
        cout << "  Sondeo Lineal  -> " << (rSon.encontrada ? "ENCONTRADA" : "NO ENCONTRADA")
             << " (casilla " << rSon.indice << ", sondeos: " << rSon.pasos << ")\n";
    }

    // Prueba de sondeo lineal en modo sin lapidas usando las mismas matriculas
    TablaSondeoLineal tabSonSinLapidas(31, true);
    for (const string& mat : matriculas) {
        tabSonSinLapidas.insertar(mat);
    }
    for (const string& mat : bajas) {
        tabSonSinLapidas.eliminar(mat); // En modo sin lapidas deja VACIA
    }

    cout << "\n[Sondeo Lineal - Modo SIN LAPIDAS]\n";
    int fallasSinLapidas = 0;
    for (const string& mat : busquedas) {
        ResultadoBusqueda rSin = tabSonSinLapidas.buscar(mat);
        if (!rSin.encontrada) {
            fallasSinLapidas++;
        }
        cout << "  Buscar " << mat << " -> " << (rSin.encontrada ? "ENCONTRADA" : "NO ENCONTRADA")
             << " (sondeos: " << rSin.pasos << ")\n";
    }
    cout << "Total de busquedas fallidas en modo sin lapidas: " << fallasSinLapidas << "\n";

    // las Altas se insertan en ambas tablas y se reporta si fueron aceptadas o rechazadas
    cout << "\n - - - \n";
    cout << "Altas\n";
    cout << " - - - - \n";
    for (const string& mat : altas) {
        int compEnc = 0;
        bool insEnc = tabEnc.insertar(mat, &compEnc);
        ResultadoBusqueda posEnc = tabEnc.buscar(mat);

        int sondSon = 0;
        int idxSon = -1;
        bool insSon = tabSon.insertar(mat, &sondSon, &idxSon);

        cout << "Alta " << mat << ":\n";
        cout << "  Encadenamiento -> " << (insEnc ? "INSERTADA" : "RECHAZADA")
             << " (casilla " << posEnc.indice << ", comparaciones: " << compEnc << ")\n";
        cout << "  Sondeo Lineal  -> " << (insSon ? "INSERTADA" : "RECHAZADA")
             << " (casilla " << idxSon << ", sondeos: " << sondSon << ")\n";
    }

    // estadisticas intermedias 
    cout << "\n----\n";
    cout << "Estadisticas \n";
    cout << "----\n";
    imprimirEstadisticas("Encadenamiento", tabEnc.obtenerEstadisticas());
    cout << "\n";
    imprimirEstadisticas("Sondeo Lineal", tabSon.obtenerEstadisticas());

    // Rehash con  m = 67 
    cout << "\n - - - \n";
    cout << "Rehash a m = 67\n";
    cout << " - - - - \n";
    tabEnc.rehash(67);
    tabSon.rehash(67);

    cout << "\n[Encadenamiento tras rehash m = 67]\n";
    tabEnc.imprimir();
    imprimirEstadisticas("Encadenamiento - Paso 6", tabEnc.obtenerEstadisticas());

    cout << "\n[Sondeo Lineal tras rehash m = 67]\n";
    tabSon.imprimir();
    imprimirEstadisticas("Sondeo Lineal - Paso 6", tabSon.obtenerEstadisticas());

    cout.rdbuf(anterior);
}

int main() {
    vector<string> matriculas = leerMatriculasCSV("Students.csv");

    if (matriculas.empty()) {
        cerr << "Error: no se pudieron leer matriculas desde Students.csv\n";
        return 1;
    }

    ofstream archEnc("encadenamiento.out");
    ofstream archSon("sondeo.out");

    // Imprime en consola y guarda en ambos archivos de salida
    ejecutarEscenarioEnFlujo(cout, matriculas);

    if (archEnc.is_open()) {
        ejecutarEscenarioEnFlujo(archEnc, matriculas);
    }
    if (archSon.is_open()) {
        ejecutarEscenarioEnFlujo(archSon, matriculas);
    }

    return 0;
}