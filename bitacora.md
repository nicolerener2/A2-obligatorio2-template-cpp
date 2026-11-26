# Bitácora — Obligatorio 2

**Integrantes:** Nicole Rener (289407), Inés García (356150)

> **Instrucciones** (borrar esta sección antes de entregar): agregar una entrada por
> cada día trabajado, indicando la fecha y quién trabajó (un integrante o "En conjunto").
> Registrar el proceso real: ideas exploradas, decisiones y su justificación, partes de
> implementaciones, bugs encontrados y cómo se corrigieron, resultados de pruebas y dudas
> abiertas. Si se usó IA ese día, indicar herramienta, consulta y qué se hizo con la
> respuesta. Una bitácora escrita íntegramente el día de la entrega implica pérdida de puntos.

## AAAA-MM-DD — Nombre
- Ejemplo: Leí la letra del ejercicio 6. Primera idea: ... pero la restricción de
  complejidad pide ..., así que ...

## AAAA-MM-DD — En conjunto
- Ejemplo: Implementamos ... Bug: ... Lo corregimos ...
- Pasan los casos de prueba 1 a 4 del ejercicio 6.

## 2026-11-06 - Nicole Rener

Hice el ejercicio 6 completo. Mi primera idea fue utilizar un max heap para extraer los números de mayor a menor. Si había dos iguales, los colocaría en posiciones simétricas del cartel, y guardaría el mayor número sobrante para el centro. Sin embargo, descarté esta alternativa porque las extracciones daban una complejidad total de O(N log N), superior al O(N) solicitado.

Luego utilicé un arreglo de frecuencias, aprovechando que los números están entre 0 y 1000. Recorrí los valores de mayor a menor para seleccionar todos los pares y guardar el primer valor con cantidad impar como centro. Esta elección permite usar la mayor cantidad de placas y priorizar los números más grandes en los extremos.

Inicialmente intenté guardar los elementos de la primera mitad en una lista enlazada. Al revisar la implementación, observé que get(i) recorre la lista desde el inicio, por lo que consultar todas las posiciones podía llevar un orden temporal mayor. La reemplacé por un arreglo auxiliar, con acceso O(1) por posición.

Faltan implementar algunas pruebas.

## 2026-11-10 (de mañana) - Nicole Rener 
Comencé el ejercicio 7 pensando en guardar los dorsales en un arreglo y comparar cada corredor con los siguientes, pero eso daría O(N²) y la letra exige dividir y conquistar.

Usé como base el ejemplo de encontrar el mínimo de las diapositivas para implementar la división y las llamadas recursivas. Elegí un merge sort modificado porque permite ordenar las mitades y contar las remontadas entre ellas eficientemente.

Creé un array con num + 1 posiciones para representar la llegada desde el índice 1, hay que ajustar los límites para no procesar la posición 0. También usé long long en la función y los contadores porque el resultado puede superar los 32 bits.

Consulté ChatGPT para revisar la estrategia y detectar errores de índices y tipos. Todavía queda implementar la parte clave: contar las remontadas entre mitades, fusionarlas ordenadas y probar la solución.

## 2026-11-10 (de tarde) - Nicole Rener 
Continué con el ejercicio 7 e intenté contar las remontadas entre mitades usando un doble for en cant. Aunque permitía revisar los pares, el tiempo quedaba en O(N²), incumpliendo la restricción.

Me dí cuenta que capaz lo mejor era ordenar las mitades para evitar recorrer innecesariamente los mismos elementos. Con ambas ordenadas, puedo contar usando dos índices y avanzar por la derecha sin volver al principio para cada elemento izquierdo.

Finalmente cambié casi toda la implementación: dejé de usar como base el ejemplo "Encontrar mínimo" y adapté el código de merge sort de clase. Incorporé el conteo antes de intercalar las mitades y utilicé un contador long long por referencia para acumular las remontadas.

Consulté ChatGPT para comprender mejor el merge sort. Queda pendiente ejecutar las pruebas para verificar la solución.

## 2026-11-23 - Inés García 
Empecé leyendo la letra del ejercicio 8 y vi que pedían programación dinámica con tabulación. Fui a mirar las diapositivas del curso para encontrar algún ejemplo que me sirviera y también repasé los códigos de los ejercicios anteriores. Me di cuenta de que el problema era parecido al de la mochila 0-1, pero agregando límites por categoría. Primero armé el struct Producto con el peso, la satisfacción y la categoría. Después hice el main para organizarme mejor y ver qué funciones iba a necesitar. También guardé todos los productos en un array dinámico.

Me costó bastante entender cómo controlar todas las condiciones al mismo tiempo para decidir si convenía comprar un producto o no. Consulté ChatGPT para aclarar mis dudas sobre cómo aplicar la tabulación en este caso. Primero consideré usar una tabla de varias dimensiones, pero me pareció bastante complicada. Después opté por una forma más sencilla, procesando una categoría a la vez y usando dos arrays para guardar las mejores satisfacciones y controlar la cantidad de productos. Finalmente terminé implementando la función.

## 2026-11-23 - Nicole Rener
Ejecuté los casos de prueba para los ejercicios 6, 7 y 8. Los tres pasaron todos los casos disponibles (15/15, 18/18 y 15/15, respectivamente). 

## 2026-11-23 - Inés García
Leí la letra del ejercicio 9 y comencé a armar su main. Utilicé un array para guardar si nuestro equipo convertía o no en cada ronda y otro para guardar la cantidad de likes de cada penal. Después volví a mirar las diapositivas de programación dinámica y encontré el código de Fibonacci con memoización, que me pareció que podía servir como base para resolver este ejercicio, ya que también necesitaba usar recursión y guardar resultados para no repetir cálculos.

Empecé a pensar qué información necesitaba para decidir si al arquero le convenía bailar o no. Me di cuenta de que tenía que conocer la ronda actual, la ventaja de goles de nuestro equipo y si el arquero había bailado en la ronda anterior. Para guardar esa información decidí utilizar un array de tres dimensiones, donde cada posición representa la máxima cantidad de likes que se pueden conseguir desde esa situación. ChatGPT me fue de mucha utilidad para entender mejor la implementaciòn y uso de arrays de varias dimensiones. Después hice una función para inicializar la memoria en -1 y comenzar la recursión.

Luego implemente la función recursiva. Primero agregué el caso base para cuando terminan las rondas y la consulta a la memoria para evitar repetir cálculos. Me costó un poco entender cómo manejar la ventaja, hasta que entendí que tenía que actualizarla según si nuestro equipo convertía y después considerar si el rival metía gol o no. A partir de eso planteé las dos posibilidades: no bailar, manteniendo la ventaja, o bailar, sumando likes y restando un gol de ventaja. También tuve en cuenta que los bailes consecutivos dan la mitad de likes. Finalmente comparé ambas opciones para guardar la mejor.

## 2026-11-24 - Inés García
Empecé leyendo la letra del ejercicio 10 y me costó bastante entender cómo resolver el problema, especialmente cómo asignarle un número a cada letra. Fui a mirar las diapositivas de backtracking y me hizo acordar al ejercicio del Sudoku, porque también tenemos que ir probando distintos números y descartar los que no cumplen las condiciones. Me di cuenta de que era un backtracking de optimización, ya que no alcanza con encontrar una solución válida, sino que tenemos que encontrar la mejor.

Se me ocurrió utilizar dos arrays, uno para guardar el dígito asignado a cada letra y otro para controlar qué dígitos ya fueron utilizados. Después identifiqué tres posibles podas: no asignar un dígito que ya estuviera siendo utilizado por otra letra, evitar que las palabras de varias letras empiecen con 0 y descartar las asignaciones que no permitan resolver correctamente una columna. A partir de esto decidí utilizar un tercer array para guardar qué letras no podían valer 0.

Me surgió la duda de cómo convertir las palabras a números, lo que me hizo acordar al ejercicio 2 del obligatorio anterior, donde también utilizábamos un array de 26 posiciones para representar las letras del abecedario. Para resolver la suma se me ocurrió hacerlo como una suma normal, recorriendo las columnas de derecha a izquierda. De esta manera podía verificar las asignaciones sin tener que esperar a asignarles un dígito a todas las letras. Me quedó pendiente pensar cómo manejar los acarreos y cómo guardar y comparar las soluciones encontradas.

## 2026-11-26 - Inés García
Continué con el ejercicio 10 basándome en el código de backtracking de las diapositivas. Primero implementé las funciones para convertir las palabras a números y guardar la mejor solución. Para esta última decidí utilizar un array de 6 posiciones, ya que podemos tener hasta 5 sumandos y un resultado. Guardé el resultado en la primera posición y después los sumandos en orden, para facilitar la comparación. También identifiqué otra posible poda: si un sumando es más largo que el resultado, el acertijo es imposible, ya que al sumar números no negativos el resultado no puede ser menor que ninguno de los sumandos.

Después comencé a implementar el backtracking. Primero pensé en el caso base y me di cuenta de que, si terminé de recorrer todas las columnas y el acarreo es 0, encontré una solución válida. Para procesar cada columna decidí recorrer primero los sumandos e ir acumulando sus valores en una variable. Si una letra ya tiene un dígito asignado, utilizo ese mismo valor. En caso contrario, pruebo los distintos dígitos disponibles y, luego de la llamada recursiva, deshago la asignación para explorar otras posibilidades.

Me costó un poco entender cómo manejar los acarreos, hasta que entendí que podía usar el módulo 10 para obtener el dígito del resultado y la división entera entre 10 para obtener el nuevo acarreo. Esto me permitió evitar probar todos los dígitos para la letra del resultado, ya que solo tengo que comprobar que su valor coincida con el calculado o asignárselo si todavía no tiene uno y cumple las restricciones. Finalmente tuve en cuenta que debía reiniciar los arrays y la variable que indica si encontré una solución para cada acertijo. Consulté ChatGPT para revisar la implementación, verificar que cumpliera con las restricciones de la letra y entender mejor algunas partes del código.