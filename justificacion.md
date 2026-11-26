# Justificación de órdenes — Obligatorio 2

> **Instrucciones** (borrar esta sección antes de entregar): para cada ejercicio cuya
> letra plantea restricciones de órdenes (tiempo o espacio), justificar brevemente por
> qué la solución cumple, indicando qué estructuras de datos o algoritmos se utilizaron.
> Ejemplo: "La letra exige inserción en O(log n); usamos un min-heap sobre arreglo,
> donde flotar/hundir recorren a lo sumo la altura del árbol". Si un ejercicio no tiene
> restricciones de órdenes, indicarlo.

## Ejercicio 6
- Tiempo O(N): utilizamos un arreglo de frecuencias para contar las N placas y recorremos sus 1001 posiciones en orden descendente. Aunque hay un while dentro del recorrido, en total procesa como máximo N/2 pares. Construir e imprimir el cartel también requiere O(N), por lo que el tiempo total es O(N).
- Espacio O(N): usamos un arreglo auxiliar para la primera mitad y otro para la respuesta, ambos de tamaño proporcional a N. El arreglo de frecuencias ocupa espacio constante.
- Estrategia greedy: usamos todos los pares para maximizar la cantidad de placas, colocando los valores más granddes en los extremos y el mayor sobrante en el centro para obtener el cartel lexicográficamente mayor.

## Ejercicio 7
- Tiempo O(N log N): utilizamos dividir y conquistar mediante un merge sort modificado. En cada llamada dividimos el arreglo en dos mitades, contamos las remontadas entre ellas usando dos índices que solo avanzan y las intercalamos ordenadas. El trabajo por nivel es O(N) y hay O(log N) niveles, por lo que el tiempo total es O(N log N) en el peor caso.
- Espacio O(N): los arreglos auxiliares se liberan después de intercalar. Los tamaños de los arreglos que existen simultáneamente suman O(N). La pila de recursión ocupa O(log N), por lo que el espacio total es O(N).

## Ejercicio 8
- Tiempo O(N · W): utilizamos programación dinámica con tabulación, procesando las cuatro categorías por separado. Para cada categoría recorremos los N productos y, para los que corresponden, recorremos hasta W pesos y un máximo de 3 cantidades posibles. Como las categorías y sus límites son constantes, el tiempo total es O(N · W), cumpliendo la cota exigida.
- Espacio O(W): utilizamos un arreglo para guardar la mejor satisfacción por peso y una tabla auxiliar de 4 filas para controlar las cantidades de productos de la categoría actual. Como reutilizamos estas estructuras para todas las categorías, el espacio utilizado es O(W), cumpliendo la cota exigida.

## Ejercicio 9
- Tiempo O(K²): utilizamos programación dinámica con memoización. Para cada ronda consideramos las posibles ventajas de goles y si el arquero bailó anteriormente. Como hay K rondas, hasta K+1 ventajas y 2 posibilidades de baile anterior, tenemos O(K²) estados. Cada estado se calcula una sola vez, ya que guardamos los resultados en la memoria y los reutilizamos.
- Espacio O(K²): utilizamos un array de tres dimensiones para guardar los resultados de la memoización, con una posición para cada combinación de ronda, ventaja y baile anterior. Además, la recursión ocupa O(K) de espacio en la pila, por lo que el espacio total es O(K²).

## Ejercicio 10
- Sin restricciones de órdenes. 
- Tiempo O(10! · K · L): utilizamos backtracking de optimización. Como hay a lo sumo 10 letras distintas y no se pueden repetir dígitos, existen como máximo 10! asignaciones completas. Para cada asignación, procesar las palabras requiere O(K · L), siendo K la cantidad de sumandos y L la longitud máxima de las palabras. Además, utilizamos podas para descartar anticipadamente las asignaciones inválidas y reducir la cantidad de posibilidades exploradas.
- Espacio O(K · L): almacenamos los sumandos y utilizamos arrays de tamaño constante para controlar las asignaciones, los dígitos utilizados, las restricciones y la mejor solución. La profundidad de la recursión es O(K · L).


