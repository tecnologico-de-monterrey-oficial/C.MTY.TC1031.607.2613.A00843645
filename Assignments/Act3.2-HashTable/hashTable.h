#ifndef hashTable_h
#define hashTable_h

#include <list>
#include <string>
#include <vector>

using namespace std;

//  tres estados posibles de una casilla con sondeo lineal
enum class EstadoCasilla {
    VACIA,
    OCUPADA,
    BORRADA
};

// Agrupa los datos de cada casilla dentro de la tabla de sondeo lineal
struct CasillaSondeo {
    string matricula;
    int hashInicial = -1;
    EstadoCasilla estado = EstadoCasilla::VACIA;
};

// cuando busca una matrícula muestra el resultado y el costo de esa búsqueda
struct ResultadoBusqueda {
    bool encontrada = false;
    int indice = -1;
    int pasos = 0;
};

// métricas
struct EstadisticasHash {
    int n = 0;
    int m = 0;
    double factorCarga = 0.0;
    int casillasVacias = 0;
    int colisiones = 0;
    int rachaMaxima = 0;
    int casillasBorradas = 0;
    double promedioExitosas = 0.0;
};

// Tabla hash para resolver las colisiones 
class TablaEncadenamiento {
private:
    int m;
    int n;
    vector<list<string>> tabla;
    //guarda listas de matrículas en cada casilla
    // Calcula la casilla inicial a partir del número de la matrícula y el tamaño m
    int hashBase(const string& matricula) const;

public:
    explicit TablaEncadenamiento(int capacidad); //explicit es para que no se hagan conversiones implicitas de tipos

    // Inserta la matrícula si no existe ya y registra cuántas comparaciones tomó
    bool insertar(const string& matricula, int* comparaciones = nullptr);

    // Busca la matrícula en su cubeta y reporta si apareció y cuántas comparaciones hubo
    ResultadoBusqueda buscar(const string& matricula) const;

    // Elimina la matrícula de la lista correspondiente si está presente
    bool eliminar(const string& matricula);

    // Reconstruye la tabla con nuevo tamaño reinsertando todas las matrículas
    void rehash(int nuevoM);

    // Calcula las estadísticas actuales de la tabla
    EstadisticasHash obtenerEstadisticas() const;

    // Imprime el contenido de todas las casillas con el formato esperado
    void imprimir() const;
};

// Tabla hash para resolver las colisiones 
// avanza linealmente sobre el arreglo de casillas
class TablaSondeoLineal {
private:
    int m;
    int n;
    bool sinLapidas;
    vector<CasillaSondeo> tabla;

    // Calcula la casilla inicial a partir del número de la matrícula y el tamaño m
    int hashBase(const string& matricula) const;

public:
    explicit TablaSondeoLineal(int capacidad, bool modoSinLapidas = false);

    // Alterna entre dejar lápida al borrar o dejar la casilla vacía para pruebas
    void setModoSinLapidas(bool activar);
    bool getModoSinLapidas() const;

    // Inserta validando duplicados y reutilizando lápidas cuando corresponda
    bool insertar(const string& matricula, int* sondeos = nullptr, int* indiceFinal = nullptr);

    // Recorre casillas en secuencia lineal contando sondeos y respetando lápidas
    ResultadoBusqueda buscar(const string& matricula) const;

    // Da de baja una matrícula marcando lápida o vaciando según el modo activo
    bool eliminar(const string& matricula);

    // Crea una tabla de tamaño nuevoM y reinserta elementos sin copiar lápidas
    void rehash(int nuevoM);

    // Calcula las estadísticas actuales de la tabla
    EstadisticasHash obtenerEstadisticas() const;

    // Imprime el estado y contenido de cada casilla de la tabla
    void imprimir() const;
};

#endif /* hashTable_h */