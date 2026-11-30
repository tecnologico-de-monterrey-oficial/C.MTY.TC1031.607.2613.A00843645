//Daniela Chavez Ibarra
// A00843645

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>
#include <chrono>
#include <cmath>
#include <limits>
#include <algorithm>
#include "../include/Registro.h"
#include "../include/Heap.h"
#include "../include/HeapSort.h"
#include "../include/BST.h"

//comparador para ordenar los registros de mayor a menor
//vieneAntesQue es para conservar el criterio de orden de la clase Registro
struct MaxRegComp {
    bool operator()(const Registro& a, const Registro& b) const {
        return b.vieneAntesQue(a);
    }
};

// comparador con el mismo criterio. invierte el orden para obtener los registrps de menor a mayor
struct MinRegComp {
    bool operator()(const Registro& a, const Registro& b) const {
        return a.vieneAntesQue(b);
    }
};

//guarda la info que necesito para identificar cada IP
//tambien para conocer cuantas veces aparece dentro de los registros
struct TopIPItem {
    uint32_t ipNum;
    std::string ipStr;
    int count;
};

//para obtener las IP mas frecuentes, doy prioridad a la que tenga mas apariciones
//si hay dos con la misma frecuencia uso el valor numerico para ordenarlas
// Mayor prioridad para el que tenga mayor count, si empatan, menor ipNum va primero
struct TopIPMaxComp {
    bool operator()(const TopIPItem& a, const TopIPItem& b) const {
        if (a.count != b.count) return a.count > b.count;
        return a.ipNum < b.ipNum;
    }
};

// Limpio el estado de entrada cuando se recibe un dato incorrecto,
// para poder solicitar nuevamente la información sin detener el programa.
static void limpiarEntrada() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

//elimino espacios y saltos de linea 
static std::string recortarEspacios(const std::string& s) {
    size_t inicio = 0;
    while (inicio < s.size() && (s[inicio] == ' ' || s[inicio] == '\t' || s[inicio] == '\r' || s[inicio] == '\n')) {
        inicio++;
    }
    size_t fin = s.size();
    while (fin > inicio && (s[fin - 1] == ' ' || s[fin - 1] == '\t' || s[fin - 1] == '\r' || s[fin - 1] == '\n')) {
        fin--;
    }
    return s.substr(inicio, fin - inicio);
}

//validar fechas de febrero para ver si es bisiesto el año 
static bool esBisiesto(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int diasEnMes(int monthNum, int year) {
    if (monthNum == 1 || monthNum == 3 || monthNum == 5 || monthNum == 7 ||
        monthNum == 8 || monthNum == 10 || monthNum == 12) {
        return 31;
    }
    if (monthNum == 4 || monthNum == 6 || monthNum == 9 || monthNum == 11) {
        return 30;
    }
    if (monthNum == 2) {
        return esBisiesto(year) ? 29 : 28;
    }
    return 0;
}

//formato de hora y después revisar que esten dentro de los rangos permitidos
static bool validarHora(const std::string& t) {
    if (t.size() != 8 || t[2] != ':' || t[5] != ':') return false;
    for (size_t i = 0; i < t.size(); ++i) {
        if (i == 2 || i == 5) continue;
        if (t[i] < '0' || t[i] > '9') return false;
    }
    int hh = std::stoi(t.substr(0, 2));
    int mm = std::stoi(t.substr(3, 2));
    int ss = std::stoi(t.substr(6, 2));
    return (hh >= 0 && hh <= 23) && (mm >= 0 && mm <= 59) && (ss >= 0 && ss <= 59);
}

//busco el valor de la llave en el string que representa al objeto JSON
// distingo entre valores de texto sin comillas para recuperar datos 
static std::string extraerValorJson(const std::string& objStr, const std::string& key, bool& found) {
    found = false;
    std::string buscar = "\"" + key + "\"";
    size_t posKey = objStr.find(buscar);
    if (posKey == std::string::npos) return "";

    size_t posColon = objStr.find(':', posKey + buscar.size());
    if (posColon == std::string::npos) return "";

    size_t posVal = posColon + 1;
    while (posVal < objStr.size() && (objStr[posVal] == ' ' || objStr[posVal] == '\t' || objStr[posVal] == '\n' || objStr[posVal] == '\r')) {
        posVal++;
    }
    if (posVal >= objStr.size()) return "";

    if (objStr[posVal] == '"') {
        size_t endQuote = posVal + 1;
        while (endQuote < objStr.size()) {
            if (objStr[endQuote] == '\\' && endQuote + 1 < objStr.size()) {
                endQuote += 2;
                continue;
            }
            if (objStr[endQuote] == '"') {
                found = true;
                return objStr.substr(posVal + 1, endQuote - (posVal + 1));
            }
            endQuote++;
        }
        return "";
    } else {
        size_t endPos = posVal;
        while (endPos < objStr.size() && objStr[endPos] != ',' && objStr[endPos] != '}' && objStr[endPos] != '\n' && objStr[endPos] != '\r') {
            endPos++;
        }
        std::string raw = recortarEspacios(objStr.substr(posVal, endPos - posVal));
        if (raw.empty() || raw == "null") return "";
        found = true;
        return raw;
    }
}

// revisar que la cadena contenga solo digistos y un posible signo 
// antes de convertir a entero
static bool esEnteroPuro(const std::string& s, int& outVal) {
    if (s.empty()) return false;
    size_t i = 0;
    if (s[0] == '-' || s[0] == '+') i = 1;
    if (i == s.size()) return false;
    for (; i < s.size(); ++i) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    try {
        outVal = std::stoi(s);
        return true;
    } catch (...) {
        return false;
    }
}

// Reviso que el objeto tenga todos los campos necesarios y que sus valores
// sean válidos antes de construir un Registro
static bool validarYConstruirRegistro(const std::string& objStr, Registro& outReg, std::string& motivoError) {
    bool fMonth = false, fDay = false, fYear = false, fTime = false, fIp = false, fMsg = false;

    std::string mStr = recortarEspacios(extraerValorJson(objStr, "month", fMonth));
    std::string dStr = recortarEspacios(extraerValorJson(objStr, "day", fDay));
    std::string yStr = recortarEspacios(extraerValorJson(objStr, "year", fYear));
    std::string tStr = recortarEspacios(extraerValorJson(objStr, "time", fTime));
    std::string ipStr = recortarEspacios(extraerValorJson(objStr, "ip", fIp));
    std::string msgStr = recortarEspacios(extraerValorJson(objStr, "message", fMsg));

    if (!fMonth || !fDay || !fYear || !fTime || !fIp || !fMsg) {
        motivoError = "Faltan uno o mas campos obligatorios";
        return false;
    }

    int mNum = Registro::monthToInt(mStr);
    if (mNum == 0) {
        motivoError = "Mes invalido ('" + mStr + "')";
        return false;
    }

    int dayVal = 0;
    int yearVal = 0;
    if (!esEnteroPuro(dStr, dayVal) || !esEnteroPuro(yStr, yearVal) || yearVal < 1) {
        motivoError = "Dia o anio invalido";
        return false;
    }

    int maxDias = diasEnMes(mNum, yearVal);
    if (dayVal < 1 || dayVal > maxDias) {
        motivoError = "Dia fuera de rango para el mes/anio";
        return false;
    }

    if (!validarHora(tStr)) {
        motivoError = "Hora invalida ('" + tStr + "')";
        return false;
    }

    // Convierto y valido la dirección IPv4 mediante la función de Registro
    uint32_t ipNumVal = 0;
    if (!Registro::parseIPv4(ipStr, ipNumVal)) {
        motivoError = "IP mal formada ('" + ipStr + "')";
        return false;
    }

    if (msgStr.empty()) {
        motivoError = "Mensaje vacio";
        return false;
    }

    // Una vez que todos los datos pasaron las validaciones,
// asigno sus valores al registro y construyo los campos derivados
    outReg.month = mStr;
    outReg.day = dayVal;
    outReg.year = yearVal;
    outReg.time = tStr;
    outReg.ip = ipStr;
    outReg.message = msgStr;
    outReg.buildDerivedFields();
    return true;
}

// Abro el archivo JSON y recupero su contenido para comenzar
// a identificar y procesar los registros que contiene
static bool cargarArchivoJson(const std::string& ruta, std::vector<Registro>& validos, BST& bst) {
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        return false;
    }

    // Recorro el contenido buscando los límites de cada objeto
    std::string contenido((std::istreambuf_iterator<char>(archivo)), std::istreambuf_iterator<char>());
    archivo.close();

    // Utilizo la profundidad de las llaves y el estado de las comillas
// para evitar separar incorrectamente los objetos
    std::vector<std::string> objetos;
    bool enComillas = false;
    int profundidad = 0;
    size_t inicioObj = std::string::npos;

    for (size_t i = 0; i < contenido.size(); ++i) {
        char c = contenido[i];
        if (c == '"' && (i == 0 || contenido[i - 1] != '\\')) {
            enComillas = !enComillas;
        }
        if (!enComillas) {
            if (c == '{') {
                if (profundidad == 0) inicioObj = i;
                profundidad++;
            } else if (c == '}') {
                profundidad--;
                if (profundidad == 0 && inicioObj != std::string::npos) {
                    objetos.push_back(contenido.substr(inicioObj, i - inicioObj + 1));
                    inicioObj = std::string::npos;
                }
            }
        }
    }

    // separar registros válidos de los inválidos
    // sin perder el detalle de los errores encontrados
    size_t totalLeidos = objetos.size();
    size_t totalValidos = 0;
    std::vector<std::string> reportesInvalidos;

    for (size_t idx = 0; idx < objetos.size(); ++idx) {
        // validar cada objeto antes de agregarlo al vector
        // Si cumple con los requisitos, también inserto su IP en el BST
    // y mantener actualizado el conteo de apariciones
        Registro reg;
        std::string motivo;
        if (validarYConstruirRegistro(objetos[idx], reg, motivo)) {
            validos.push_back(reg);
            bst.insert(reg.ipNum, reg.ip);
            totalValidos++;
        } else {
            reportesInvalidos.push_back("Registro #" + std::to_string(idx + 1) + " -> " + motivo);
        }
    }

    // cuántos registros se procesaron y cuáles no pudieron utilizarse
    std::cout << "\n=== REPORTE DE LECTURA Y VALIDACION ===\n";
    std::cout << "Archivo leido: " << ruta << "\n";
    std::cout << "Total de registros leidos: " << totalLeidos << "\n";
    std::cout << "Total de registros validos: " << totalValidos << "\n";
    std::cout << "Total de registros invalidos: " << reportesInvalidos.size() << "\n";

    if (!reportesInvalidos.empty()) {
        std::cout << "\nDetalle de registros invalidos:\n";
        for (size_t i = 0; i < reportesInvalidos.size(); ++i) {
            std::cout << "  - " << reportesInvalidos[i] << "\n";
        }
    }

    return true;
}

// checar cómo cambiaría el crecimiento de las comparaciones
// si duplicara la cantidad de registros
static bool evaluarPrediccion(int prediccion, size_t nActual, size_t compsActual) {
    // Estimacion teorica aproximada de comparaciones en heapSort con N elementos (~2*N*log2(N))
    double nDob = static_cast<double>(nActual);
    double logActual = (nActual > 1) ? std::log2(nDob) : 1.0;
    double logDoble = (nActual > 0) ? std::log2(2.0 * nDob) : 1.0;
    double factorEsperado = 2.0 * (logDoble / (logActual > 0.0 ? logActual : 1.0));

    (void)compsActual;
    if (prediccion == 1) return factorEsperado < 1.25;
    if (prediccion == 2) return (factorEsperado >= 1.75 && factorEsperado <= 2.15);
    if (prediccion == 3) return (factorEsperado > 2.15 && factorEsperado <= 2.8);
    if (prediccion == 4) return factorEsperado > 2.8;
    return false;
}

static void ejecutarOrdenamiento(const std::vector<Registro>& baseRegistros, bool descendente, const std::string& archivoSalida) {
    int pred = 0;
    std::cout << "\nPrediccion: si el archivo tuviera el doble de registros, como creceran las comparaciones?\n";
    std::cout << "  1) Casi igual\n";
    std::cout << "  2) Aproximadamente el doble\n";
    std::cout << "  3) Un poco mas del doble\n";
    std::cout << "  4) Aproximadamente cuatro veces\n";
    std::cout << "Elige (1-4): ";
    while (!(std::cin >> pred) || pred < 1 || pred > 4) {
        std::cout << "Entrada invalida. Ingresa un numero del 1 al 4: ";
        limpiarEntrada();
    }

    std::vector<Registro> copia = baseRegistros;
    size_t comps = 0;
    size_t h = 0;

    auto inicio = std::chrono::high_resolution_clock::now();
    if (descendente) {
        heapSort(copia, MaxRegComp(), comps, h);
    } else {
        heapSort(copia, MinRegComp(), comps, h);
    }
    auto fin = std::chrono::high_resolution_clock::now();

    double ms = std::chrono::duration<double, std::milli>(fin - inicio).count();

    std::ofstream outFile(archivoSalida);
    if (!outFile.is_open()) {
        std::cout << "Error al crear el archivo de salida: " << archivoSalida << "\n";
        return;
    }
    for (size_t i = 0; i < copia.size(); ++i) {
        outFile << copia[i].formattedLine() << "\n";
    }
    outFile.close();

    bool cumplio = evaluarPrediccion(pred, copia.size(), comps);

    std::cout << "\n--- Resultado de Ordenamiento (" << (descendente ? "MaxHeap Mayor a Menor" : "MinHeap Menor a Mayor") << ") ---\n";
    std::cout << "Archivo generado: " << archivoSalida << "\n";
    std::cout << "Tiempo de ejecucion: " << ms << " ms\n";
    std::cout << "Numero de comparaciones: " << comps << "\n";
    std::cout << "Altura del heap: " << h << "\n";
    std::cout << "Coincidio con tu prediccion?: " << (cumplio ? "Si" : "No") << "\n";
}

// Top 10 IP más frecuentes 
static void opcionTop10(const BST& bst) {
    Heap<TopIPItem, TopIPMaxComp> maxHeapTop;

    bst.inOrder([&maxHeapTop](uint32_t ipNum, const std::string& ipStr, int count) {
        TopIPItem item{ipNum, ipStr, count};
        maxHeapTop.push(item);
    });

    if (maxHeapTop.empty()) {
        std::cout << "\nNo hay IPs registradas en el BST.\n";
        return;
    }

    std::vector<TopIPItem> topExtraidos;
    size_t limite = (maxHeapTop.size() < 10) ? maxHeapTop.size() : 10;

    for (size_t i = 0; i < limite; ++i) {
        topExtraidos.push_back(maxHeapTop.top());
        maxHeapTop.pop();
    }

    std::cout << "\n=== TOP 10 IPS CON MAS REGISTROS ===\n";
    for (size_t i = 0; i < topExtraidos.size(); ++i) {
        std::cout << (i + 1) << ". " << topExtraidos[i].ipStr
                  << " -> " << topExtraidos[i].count << " registros\n";
    }

    if (topExtraidos.size() == 10 && !maxHeapTop.empty()) {
        int countLugar10 = topExtraidos[9].count;
        int empatadosFuera = 0;
        std::vector<TopIPItem> restantes;

        while (!maxHeapTop.empty()) {
            TopIPItem sig = maxHeapTop.top();
            maxHeapTop.pop();
            if (sig.count == countLugar10) {
                empatadosFuera++;
            }
            restantes.push_back(sig);
        }

        if (empatadosFuera > 0) {
            std::cout << "Aviso: Hay " << empatadosFuera << " IP(s) mas con "
                      << countLugar10 << " registros fuera del top 10.\n";
        }
    }
}

//busqueda de una IP
static void opcionBuscarIP(const BST& bst) {
    std::string ipConsulta;
    uint32_t ipNumConsulta = 0;

    std::cout << "\nIngresa la IPv4 a buscar (ej. 10.14.14.131): ";
    std::cin >> ipConsulta;

    while (!Registro::parseIPv4(ipConsulta, ipNumConsulta)) {
        std::cout << "IP mal escrita o fuera de rango (0-255 por octeto). Intenta de nuevo: ";
        std::cin >> ipConsulta;
    }

    size_t comps = 0;
    int apariciones = bst.search(ipNumConsulta, comps);

    size_t nDistintas = bst.size();
    int alturaBst = bst.height();
    int logTeorico = (nDistintas > 0) ? static_cast<int>(std::floor(std::log2(static_cast<double>(nDistintas)))) : 0;

    std::cout << "\n=== BUSQUEDA POR IP EN BST ===\n";
    if (apariciones > 0) {
        std::cout << "La IP " << ipConsulta << " aparece " << apariciones << " vez/veces en el archivo.\n";
    } else {
        std::cout << "No hay registros para la IP " << ipConsulta << ".\n";
    }
    std::cout << "Comparaciones realizadas en la busqueda: " << comps << "\n";
    std::cout << "Altura actual del BST: " << alturaBst << " | floor(log2(n)) con n=" << nDistintas << ": " << logTeorico << "\n";
}


int main() {
    std::vector<Registro> registrosValidos;
    BST bstIPs;

    std::vector<std::string> rutasCandidatas = {
        "data/log607-3.json",
        "../data/log607-3.json",
        "data/log608-3.json",
        "../data/log608-3.json"
    };

    bool cargado = false;
    for (size_t i = 0; i < rutasCandidatas.size(); ++i) {
        if (cargarArchivoJson(rutasCandidatas[i], registrosValidos, bstIPs)) {
            cargado = true;
            break;
        }
    }

    if (!cargado) {
        std::cout << "No se pudo abrir el archivo JSON en las rutas esperadas (data/log607-3.json o data/log608-3.json).\n";
        return 1;
    }

    int opcion = 0;
    do {
        std::cout << "\n=============================================\n";
        std::cout << "        MENU PRINCIPAL \n";
        std::cout << "=============================================\n";
        std::cout << "1. Ordenar de mayor a menor (MaxHeap -> output608-1.out)\n";
        std::cout << "2. Ordenar de menor a mayor (MinHeap -> output608-2.out)\n";
        std::cout << "3. Top 10 IPs con mas registros\n";
        std::cout << "4. Buscar IP con BST\n";
        std::cout << "5. Salir\n";
        std::cout << "Selecciona una opcion: ";

        if (!(std::cin >> opcion)) {
            std::cout << "Entrada invalida. Por favor ingresa un numero del 1 al 5.\n";
            limpiarEntrada();
            continue;
        }

        switch (opcion) {
            case 1:
                ejecutarOrdenamiento(registrosValidos, true, "output608-1.out");
                break;
            case 2:
                ejecutarOrdenamiento(registrosValidos, false, "output608-2.out");
                break;
            case 3:
                opcionTop10(bstIPs);
                break;
            case 4:
                opcionBuscarIP(bstIPs);
                break;
            case 5:
                std::cout << "Saliendo del programa...\n";
                break;
            default:
                std::cout << "Opcion fuera de rango. Intenta de nuevo (1-5).\n";
                break;
        }
    } while (opcion != 5);

    return 0;
}