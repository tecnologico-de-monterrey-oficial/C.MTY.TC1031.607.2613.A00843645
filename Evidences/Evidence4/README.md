# Evidencia 4 — Rutas de Europa (Tren y Carro)

**Nombre:** Daniela Chávez Ibarra   
**Matrícula:** A00843645 
**Materia:** Estructuras de Datos y Algoritmos Fundamentales  

## Descripción del proyecto
Aplicación en C++ que lee y valida `EuropeCities2026.csv`, construye un grafo dirigido ponderado con conexiones de tren y carro (en `km` y `minutos` / `h:mm`), indexa ciudades mediante una tabla hash con encadenamiento y función polinomial base 31 (Horner) con rehash automático, ordena con Merge Sort propio, ejecuta recorridos BFS y DFS preorden, y calcula rutas óptimas con Dijkstra usando un Min-Heap propio y eliminación perezosa (*lazy deletion*).

## Compilación y ejecución

### Programa principal (`main.cpp`)

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o evidencia4
./evidencia4
``` 

## PRUEBAS
Pruebas unitarias y experimento (tests.cpp)
``` Bash
g++ -std=c++17 -Wall -Wextra tests.cpp -o tests_app
./tests_app
```

### Carga y validación de EuropeCities2026.csv
```
Renglones de datos leídos: 237
Renglones válidos: 230
Renglones descartados: 7 (líneas 44, 55, 68, 103, 118, 191 y 236)
Ciudades en el grafo: 85
Normalización: los nombres se normalizan a minúsculas y sin acentos para claves, ordenamiento y búsquedas (por ejemplo, Málaga -> malaga y Östersund -> ostersund), conservando el nombre original para mostrar y guardar.
Hash m=197, n=85, alpha=0.4315, vacias=127, listaMasLarga=3, rehashes=4
```

## Salidas por opción del menú
### Opción 1 — Ciudades en orden alfabético (output602-1.out)
Algoritmo usado: Merge Sort propio (comparando por nombre normalizado y desempatando por nombre original).
Ciudades ordenadas: 85
Comparaciones realizadas: 432
Archivo generado: output602-1.out

Prediccion antes de ordenar: al normalizar (minusculas y sin acentos), 'Malaga' -> 'malaga' y 'Ostersund' -> 'ostersund' se ordenan por alfabeto base; comparando string directo con bytes UTF-8, las mayusculas y caracteres acentuados quedan desplazados respecto al orden alfabetico esperado.
Algoritmo usado: Merge Sort propio
Numero de ciudades: 85
Comparaciones realizadas: 432
Archivo generado: output602-1.out


### Opción 2 — Lista de adyacencia (output602-2.out)
Genera output602-2.out con cada ciudad y sus vecinos ordenados alfabéticamente, mostrando información de tren y carro (o - cuando no existe el medio) y las estadísticas de la tabla hash.

Archivo generado: output602-2.out
Estadisticas tabla hash -> m=197, n=85, alpha=0.4315, vacias=127, listaMasLarga=3, rehashes=4


### Opción 3 — Recorridos BFS y DFS (output602-3.out y output602-4.out)
Ciudad de inicio: Madrid
Última ciudad recorrida:
BFS (output602-3.out): Bari (nivel 12)
DFS preorden (output602-4.out): Santiago de Compostela (orden 82)
No alcanzables: Akureyri, Höfn, Reykjavik
Elige una opcion: 3
Ingresa la ciudad de inicio: Madrid
...
No alcanzables: Akureyri, Höfn, Reykjavik
...
No alcanzables: Akureyri, Höfn, Reykjavik
Archivos generados: output602-3.out y output602-4.out


### Opción 4 — Pruebas de rutas
1. Lisboa → Helsinki
``` bash
Elige una opcion: 4
Ciudad origen: Lisboa
Ciudad destino: Helsinki
Prediccion previa: ¿crees que la ruta mas corta y la mas rapida seran iguales? ¿Que medio sera mas rapido? (escribe tu prediccion): sí serán iguales

Rutas de Lisboa -> Helsinki:
  * Tren - Mas corta (km): Lisboa -> Faro -> Sevilla -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Vienna -> Warsaw -> Bialystok -> Vilnius -> Riga -> Tallinn -> Helsinki | Distancia: 4691 km | Tiempo: 63:50 | Tramos: 15 | pushes=81, pops=78, popDescartados=2, relajaciones=80
  * Tren - Mas rapida (tiempo): Lisboa -> Faro -> Sevilla -> Madrid -> Barcelona -> Montpellier -> Marseille -> Lyon -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki | Distancia: 5642 km | Tiempo: 46:51 | Tramos: 14 | pushes=82, pops=76, popDescartados=6, relajaciones=81
  * Carro - Mas corta (km): Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki | Distancia: 5207 km | Tiempo: 55:57 | Tramos: 11 | pushes=83, pops=80, popDescartados=3, relajaciones=82
  * Carro - Mas rapida (tiempo): Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki | Distancia: 5207 km | Tiempo: 55:57 | Tramos: 11 | pushes=82, pops=80, popDescartados=2, relajaciones=81
  -> Nota: En TREN, la ruta mas corta en km y la mas rapida en tiempo son diferentes.
  ```

  2. Barcelona → Sevilla y Sevilla → Barcelona
  ``` text
    * Tren - Mas corta (km): Barcelona -> Sevilla | Distancia: 550 km | Tiempo: 5:40 | Tramos: 1 | pushes=10, pops=6, popDescartados=0, relajaciones=9
  * Tren - Mas rapida (tiempo): Barcelona -> Madrid -> Sevilla | Distancia: 1099 km | Tiempo: 5:20 | Tramos: 2 | pushes=17, pops=7, popDescartados=0, relajaciones=16
  * Carro - Mas corta (km): Barcelona -> Sevilla | Distancia: 994 km | Tiempo: 9:49 | Tramos: 1 | pushes=22, pops=11, popDescartados=0, relajaciones=21
  * Carro - Mas rapida (tiempo): Barcelona -> Sevilla | Distancia: 994 km | Tiempo: 9:49 | Tramos: 1 | pushes=18, pops=9, popDescartados=1, relajaciones=17
  -> Nota: En TREN, la ruta mas corta en km y la mas rapida en tiempo son diferentes.
  ```

  3. Madrid → Dubrovnik
  ```text
  Rutas de Madrid -> Dubrovnik:
  * Tren - Mas corta (km): No hay ruta disponible por este medio. (pushes=83, pops=83, popDescartados=2, relajaciones=82)
  * Tren - Mas rapida (tiempo): No hay ruta disponible por este medio. (pushes=87, pops=87, popDescartados=6, relajaciones=86)
  * Carro - Mas corta (km): Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Ljubljana -> Zagreb -> Split -> Dubrovnik | Distancia: 2719 km | Tiempo: 32:22 | Tramos: 10 | pushes=63, pops=57, popDescartados=2, relajaciones=62
  * Carro - Mas rapida (tiempo): Madrid -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Ljubljana -> Zagreb -> Split -> Dubrovnik | Distancia: 2719 km | Tiempo: 32:22 | Tramos: 10 | pushes=66, pops=58, popDescartados=1, relajaciones=65
  ```

4. Madrid → Reykjavik
```
Rutas de Madrid -> Reykjavik:
  * Tren - Mas corta (km): No hay ruta disponible por este medio. (pushes=83, pops=83, popDescartados=2, relajaciones=82)
  * Tren - Mas rapida (tiempo): No hay ruta disponible por este medio. (pushes=87, pops=87, popDescartados=6, relajaciones=86)
  * Carro - Mas corta (km): No hay ruta disponible por este medio. (pushes=85, pops=85, popDescartados=3, relajaciones=84)
  * Carro - Mas rapida (tiempo): No hay ruta disponible por este medio. (pushes=83, pops=83, popDescartados=1, relajaciones=82)
  ```

5. Ciudad presente solo en un renglón inválido
- **Ciudad probada:** `Graz` (línea 68 descartada en la carga de `EuropeCities2026.csv`).

```text
Elige una opcion: 4
Ciudad origen: Graz
Ciudad destino: Bern
La ciudad de origen 'Graz' no existe. Intenta de nuevo.
```

6. Pareja con ruta más corta y más rápida distintas
Rutas de Lisboa -> Helsinki:
  * Tren - Mas corta (km): Lisboa -> Faro -> Sevilla -> Barcelona -> Montpellier -> Marseille -> Nice -> Milan -> Venice -> Vienna -> Warsaw -> Bialystok -> Vilnius -> Riga -> Tallinn -> Helsinki | Distancia: 4691 km | Tiempo: 63:50 | Tramos: 15 | pushes=81, pops=78, popDescartados=2, relajaciones=80
  * Tren - Mas rapida (tiempo): Lisboa -> Faro -> Sevilla -> Madrid -> Barcelona -> Montpellier -> Marseille -> Lyon -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki | Distancia: 5642 km | Tiempo: 46:51 | Tramos: 14 | pushes=82, pops=76, popDescartados=6, relajaciones=81
  * Carro - Mas corta (km): Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki | Distancia: 5207 km | Tiempo: 55:57 | Tramos: 11 | pushes=83, pops=80, popDescartados=3, relajaciones=82
  * Carro - Mas rapida (tiempo): Lisboa -> Faro -> Sevilla -> Madrid -> Bordeaux -> Paris -> Frankfurt -> Hamburg -> Copenhagen -> Stockholm -> Tallinn -> Helsinki | Distancia: 5207 km | Tiempo: 55:57 | Tramos: 11 | pushes=82, pops=80, popDescartados=2, relajaciones=81
  -> Nota: En TREN, la ruta mas corta en km y la mas rapida en tiempo son diferentes.


## Archivos del proyecto
- Graph.h, hashTable.h, Algorithms.h

- tests.cpp, main.cpp

- EuropeCities2026.csv

- output602-1.out, output602-2.out, output602-3.out, output602-4.out

- ReflexEvidencia4.pdf


## Video explicativo 
Enlace: https://drive.google.com/drive/folders/1ngEbzUGLXF3rUnM6WiTxoaOXai94LIPU?usp=sharing 
