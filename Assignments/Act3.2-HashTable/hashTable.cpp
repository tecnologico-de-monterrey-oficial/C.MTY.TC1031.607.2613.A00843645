#include "hashTable.h"
#include <iostream>
#include <string>

using namespace std;

// ENCADENAMIENTO
// construccion y funcion hash 

// creación de la tabla con m cubetas vacias y contador de elementos en cero
TablaEncadenamiento::TablaEncadenamiento(int capacidad)
    : m(capacidad), n(0), tabla(capacidad) {
}

// Se toma el numero de la matricula sin la A inicial y se aplica modulo m
int TablaEncadenamiento::hashBase(const string& matricula) const {
    long long numero = stoll(matricula.substr(1));
    return static_cast<int>(numero % m);
}

// ENCADENAMIENTO 
//busqueda, insercion y baja

// aqui revisa que solo la lista de la casilla hash contando cada comparacion hecha
ResultadoBusqueda TablaEncadenamiento::buscar(const string& matricula) const {
    ResultadoBusqueda res;
    int indice = hashBase(matricula);
    res.indice = indice;

    // Si la lista esta vacia no se compara nada y pasos permanece en 0
    for (const string& actual : tabla[indice]) {
        res.pasos++;
        if (actual == matricula) {
            res.encontrada = true;
            return res;
        }
    }

    return res;
}

// Primero se verifica si la matricula ya existe para rechazar duplicados
bool TablaEncadenamiento::insertar(const string& matricula, int* comparaciones) {
    ResultadoBusqueda previa = buscar(matricula);
    if (comparaciones != nullptr) {
        *comparaciones = previa.pasos;
    }

    if (previa.encontrada) {
        return false;
    }

    // Si no estaba repetida, se agrega al final de la lista de su casilla
    tabla[previa.indice].push_back(matricula);
    n++;
    return true;
}

// Se localiza la matricula en su lista y se quita el nodo si existe
bool TablaEncadenamiento::eliminar(const string& matricula) {
    int indice = hashBase(matricula);
    list<string>& lista = tabla[indice];

    for (auto it = lista.begin(); it != lista.end(); ++it) {
        if (*it == matricula) {
            lista.erase(it);
            n--;
            return true;
        }
    }

    return false;
}

//rehash, estadisticas e impresion

// tabla nueva para reinsertar todas las matriculas en orden
void TablaEncadenamiento::rehash(int nuevoM) {
    vector<list<string>> tablaAnterior = tabla;

    m = nuevoM;
    n = 0;
    tabla.assign(m, list<string>());

    // Se recorren las casillas de 0 a anteriorM - 1 y cada lista de principio a fin
    for (const list<string>& lista : tablaAnterior) {
        for (const string& mat : lista) {
            insertar(mat);
        }
    }
}

//calculo de metricas de ocupacion, colisiones, longitud maxima y promedio exitoso
EstadisticasHash TablaEncadenamiento::obtenerEstadisticas() const {
    EstadisticasHash stats;
    stats.n = n;
    stats.m = m;
    stats.factorCarga = (m > 0) ? static_cast<double>(n) / m : 0.0;
    stats.casillasBorradas = 0;

    long long totalComparacionesExitosas = 0;

    for (int i = 0; i < m; i++) {
        int tamLista = static_cast<int>(tabla[i].size());
        if (tamLista == 0) {
            stats.casillasVacias++;
        } else {
            // El primer elemento ocupa la cubeta; los adicionales en la misma lista son colisiones
            if (tamLista > 1) {
                stats.colisiones += (tamLista - 1);
            }
            if (tamLista > stats.rachaMaxima) {
                stats.rachaMaxima = tamLista;
            }
            // En una lista de tamano k, encontrar elementos en posiciones 1..k cuesta 1+2+...+k
            totalComparacionesExitosas += static_cast<long long>(tamLista) * (tamLista + 1) / 2;
        }
    }

    stats.promedioExitosas = (n > 0)
        ? static_cast<double>(totalComparacionesExitosas) / n
        : 0.0;

    return stats;
}

// para imprimir cada casilla con su lista encadenada 
void TablaEncadenamiento::imprimir() const {
    for (int i = 0; i < m; i++) {
        cout << "[" << i << "] ";
        if (tabla[i].empty()) {
            cout << "-\n";
        } else {
            bool primero = true;
            for (const string& mat : tabla[i]) {
                // '-' si esta vacia
                if (!primero) {
                    cout << " -> ";
                }
                cout << mat;
                primero = false;
            }
            cout << "\n";
        }
    }
}

//SONDEO LINEAL:
//construccion, modo y funcion hash

// Se inicializa el arreglo de casillas en VACIA y se configura el modo de borrado
TablaSondeoLineal::TablaSondeoLineal(int capacidad, bool modoSinLapidas)
    : m(capacidad), n(0), sinLapidas(modoSinLapidas), tabla(capacidad) {
}

// Activa o desactiva el modo de prueba donde eliminar deja la casilla VACIA
void TablaSondeoLineal::setModoSinLapidas(bool activar) {
    sinLapidas = activar;
}

// Regresa si actualmente esta activo el modo sin lapidas
bool TablaSondeoLineal::getModoSinLapidas() const {
    return sinLapidas;
}

// Calcula el indice inicial usando la parte numerica de la matricula y el tamano m
int TablaSondeoLineal::hashBase(const string& matricula) const {
    long long numero = stoll(matricula.substr(1));
    return static_cast<int>(numero % m);
}

// busquedam insercion y baja

// Avanza linealmente (h + i) % m contando cada casilla sondeada
ResultadoBusqueda TablaSondeoLineal::buscar(const string& matricula) const {
    ResultadoBusqueda res;
    int h = hashBase(matricula);

    for (int i = 0; i < m; i++) {
        int pos = (h + i) % m;
        res.pasos++;

        const CasillaSondeo& casilla = tabla[pos];

        // Una casilla vacia detiene la busqueda sin exito
        if (casilla.estado == EstadoCasilla::VACIA) {
            return res;
        }

        // En modo sin lapidas, una casilla borrada tambien corta la secuencia
        if (casilla.estado == EstadoCasilla::BORRADA && sinLapidas) {
            return res;
        }

        if (casilla.estado == EstadoCasilla::OCUPADA && casilla.matricula == matricula) {
            res.encontrada = true;
            res.indice = pos;
            return res;
        }
    }

    return res;
}

// Recorre hasta encontrar VACIA para descartar duplicados y guarda la primera BORRADA vista
bool TablaSondeoLineal::insertar(const string& matricula, int* sondeos, int* indiceFinal) {
    int h = hashBase(matricula);
    int primeraLapida = -1;
    int conteoSondeos = 0;

    for (int i = 0; i < m; i++) {
        int pos = (h + i) % m;
        conteoSondeos++;

        const CasillaSondeo& casilla = tabla[pos];

        // Si ya esta activa en la tabla, se rechaza la insercion duplicada
        if (casilla.estado == EstadoCasilla::OCUPADA && casilla.matricula == matricula) {
            if (sondeos != nullptr) *sondeos = conteoSondeos;
            if (indiceFinal != nullptr) *indiceFinal = pos;
            return false;
        }

        // Se recuerda la primera lapida, pero se sigue buscando hasta una VACIA
        if (casilla.estado == EstadoCasilla::BORRADA && !sinLapidas && primeraLapida == -1) {
            primeraLapida = pos;
        }

        // Al llegar a VACIA sabemos que la matricula no existe mas adelante
        if (casilla.estado == EstadoCasilla::VACIA || (casilla.estado == EstadoCasilla::BORRADA && sinLapidas)) {
            int destino = (primeraLapida != -1) ? primeraLapida : pos;

            tabla[destino].matricula = matricula;
            tabla[destino].hashInicial = h;
            tabla[destino].estado = EstadoCasilla::OCUPADA;
            n++;

            if (sondeos != nullptr) *sondeos = conteoSondeos;
            if (indiceFinal != nullptr) *indiceFinal = destino;
            return true;
        }
    }

    // Si se dio toda la vuelta sin encontrar VACIA, se usa la lapida si existia
    if (primeraLapida != -1) {
        tabla[primeraLapida].matricula = matricula;
        tabla[primeraLapida].hashInicial = h;
        tabla[primeraLapida].estado = EstadoCasilla::OCUPADA;
        n++;

        if (sondeos != nullptr) *sondeos = conteoSondeos;
        if (indiceFinal != nullptr) *indiceFinal = primeraLapida;
        return true;
    }

    if (sondeos != nullptr) *sondeos = conteoSondeos;
    if (indiceFinal != nullptr) *indiceFinal = -1;
    return false;
}

// Marca la casilla como BORRADA en modo normal o como VACIA en modo sin lapidas
bool TablaSondeoLineal::eliminar(const string& matricula) {
    ResultadoBusqueda encontrada = buscar(matricula);
    if (!encontrada.encontrada) {
        return false;
    }

    CasillaSondeo& casilla = tabla[encontrada.indice];
    casilla.matricula.clear();
    casilla.hashInicial = -1;
    casilla.estado = sinLapidas ? EstadoCasilla::VACIA : EstadoCasilla::BORRADA;
    n--;
    return true;
}

// rehash, estadisticas e impresion

// Crea una nueva tabla de tamano nuevoM y reinserta solo las matriculas ocupadas
void TablaSondeoLineal::rehash(int nuevoM) {
    vector<CasillaSondeo> tablaAnterior = tabla;

    m = nuevoM;
    n = 0;
    tabla.assign(m, CasillaSondeo());

    // Al recorrer de 0 a m-1 y solo insertar OCUPADA, las lapidas no se copian
    for (const CasillaSondeo& casilla : tablaAnterior) {
        if (casilla.estado == EstadoCasilla::OCUPADA) {
            insertar(casilla.matricula);
        }
    }
}

// Calcula estadisticas de ocupacion, colisiones, bloque maximo, lapidas y costo promedio
EstadisticasHash TablaSondeoLineal::obtenerEstadisticas() const {
    EstadisticasHash stats;
    stats.n = n;
    stats.m = m;
    stats.factorCarga = (m > 0) ? static_cast<double>(n) / m : 0.0;

    int bloqueActual = 0;
    long long sumaSondeosExitosos = 0;

    for (int i = 0; i < m; i++) {
        const CasillaSondeo& casilla = tabla[i];

        if (casilla.estado == EstadoCasilla::VACIA) {
            stats.casillasVacias++;
            bloqueActual = 0;
        } else {
            // Tanto OCUPADA como BORRADA forman parte de bloques contiguos no vacios
            bloqueActual++;
            if (bloqueActual > stats.rachaMaxima) {
                stats.rachaMaxima = bloqueActual;
            }

            if (casilla.estado == EstadoCasilla::BORRADA) {
                stats.casillasBorradas++;
            } else if (casilla.estado == EstadoCasilla::OCUPADA) {
                if (casilla.hashInicial != i) {
                    stats.colisiones++;
                }
                ResultadoBusqueda r = buscar(casilla.matricula);
                sumaSondeosExitosos += r.pasos;
            }
        }
    }

    stats.promedioExitosas = (n > 0)
        ? static_cast<double>(sumaSondeosExitosos) / n
        : 0.0;

    return stats;
}

// Imprime cada casilla mostrando matricula y hash inicial, BORRADA o VACIA
void TablaSondeoLineal::imprimir() const {
    for (int i = 0; i < m; i++) {
        cout << "[" << i << "] ";
        if (tabla[i].estado == EstadoCasilla::OCUPADA) {
            cout << tabla[i].matricula << " (h=" << tabla[i].hashInicial << ")\n";
        } else if (tabla[i].estado == EstadoCasilla::BORRADA) {
            cout << "BORRADA\n";
        } else {
            cout << "VACIA\n";
        }
    }
}