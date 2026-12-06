## 1. ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?
En sondeo lineal, si dejas una casilla vacía al borrar, se rompe la cadena y el programa deja de buscar antes de tiempo. En encadenamiento no pasa porque cada casilla tiene su propia lista y borrar solo quita un nodo sin cortar nada más.
## 2. En el paso 3, buscar A01287161 (que se dio de baja) cuesta muchos sondeos. ¿Por qué? ¿Qué pasaría si hubiera cientos de bajas?
Cuesta muchos sondeos porque no se detiene en las casillas borradas. Tiene que seguir revisando hasta topar con una vacía para confirmar que no está. Si hubiera cientos de bajas, habría que revisar un montón de casillas de más y todo se volvería lento.
## 3. ¿Qué habría pasado en el paso 4 con A00846007 si insertar usara la primera lápida sin seguir buscando?
Si se mete ahí sin revisar hasta una vacía, se podría meter una matrícula repetida que ya estaba más adelante. En este caso esa matrícula ya existía, así que se rompería la regla de no duplicar.

## 4. Con α = 0.90, ¿cuál método se degrada más y por qué? ¿Qué cambia con m = 67?
Con 0.90 se nota más el golpe en sondeo lineal porque la tabla está casi llena y se forman bloques largos. Con m = 67 hay mucho más espacio, bajan las colisiones y ambos métodos hacen búsquedas mucho más rápidas.
## 5. ¿Qué hace buena o mala a una función hash para matrículas? Usa los datos de tu tabla.
Una buena función reparte bien las matrículas y deja pocas listas o bloques largos. Una mala las amontona en los mismos lugares, y eso se ve directo en la tabla comparativa cuando hay menos espacios libres y rachas más grandes.

### reflexión :
Usé la IA como apoyo puntual para resolver dudas de C++, como entender qué hace explicit en el constructor de la tabla y acomodar ideas de redacción, sin pedir que resolviera todo sola. Probé el código en la terminal, revisé los resultados en encadenamiento.out y sondeo.out y ajusté lo que hacía falta a mi manera.