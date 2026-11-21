

# Sistema de Gestión de Tareas

## Descripción del proyecto

Este proyecto consiste en el desarrollo de un sistema de gestión de tareas realizado en lenguaje C. Su objetivo es permitir registrar, actualizar, eliminar, visualizar, ordenar y buscar tareas mediante diferentes algoritmos y estructuras de datos.

Cada tarea cuenta con un nombre, una descripción, una cantidad de días para su vencimiento y un estado.

El programa utiliza un vector para almacenar las tareas y distintas funciones para organizar las operaciones del sistema.

## Funcionalidades principales

El programa permite realizar las siguientes operaciones:

- **Agregar tareas:** permite registrar nuevas tareas con su nombre, descripción y días para el vencimiento. Al crear una tarea, su estado inicial es "Pendiente".
- **Actualizar tareas:** permite modificar la descripción, los días para el vencimiento o el estado de una tarea existente.
- **Eliminar tareas:** permite buscar una tarea por su nombre y eliminarla del vector, desplazando los elementos posteriores para mantener la organización.
- **Mostrar tareas:** permite visualizar todas las tareas registradas y sus respectivos datos.
- **Ordenar tareas:** organiza las tareas según sus días para el vencimiento mediante el método de ordenamiento burbuja.
- **Buscar tareas:** permite localizar tareas por su nombre utilizando búsqueda secuencial o búsqueda binaria.

## Validaciones

Para asegurar el correcto funcionamiento del programa, se implementaron diferentes validaciones:

- El nombre de una tarea no puede estar vacío.
- No se permite registrar dos tareas con el mismo nombre.
- Los días para el vencimiento deben ser mayores que cero.
- Se controla que no se supere la capacidad máxima del vector.
- Se informa al usuario cuando intenta actualizar o eliminar una tarea que no existe.
- Se muestra un mensaje cuando no hay tareas registradas.
- Se validan las opciones ingresadas en el menú y los datos numéricos.

## Organización del código

Para mejorar la organización y facilitar la comprensión del programa, se utilizó un diseño modular mediante funciones independientes.

Las principales funciones son:

- `Agregar()`: registra una nueva tarea y valida los datos ingresados.
- `Actualizar()`: busca una tarea existente y permite modificar sus datos.
- `Eliminar()`: elimina una tarea y reorganiza las posiciones del vector.
- `Mostrar()`: muestra la información de las tareas registradas.
- `BurbujaDias()`: ordena las tareas según sus días para el vencimiento.
- `BuscarSec()`: realiza una búsqueda secuencial por nombre.
- `BuscarBin()`: realiza una búsqueda binaria por nombre.

## Estructuras de datos y punteros

Para almacenar las tareas se utiliza un vector de estructuras (`Tarea`), con una capacidad máxima de 50 elementos.

Cada elemento contiene los siguientes datos:

- Nombre.
- Descripción.
- Días para el vencimiento.
- Estado.

También se utilizan punteros en las funciones `Agregar()` y `Eliminar()` para modificar directamente la cantidad de tareas registradas.

Esto permite actualizar la variable `n` desde las funciones sin necesidad de devolverla como resultado.

## Algoritmos de ordenamiento

Se implementó el método de ordenamiento burbuja mediante la función `BurbujaDias()`.

Este algoritmo compara los días para el vencimiento de dos tareas consecutivas y las intercambia cuando se encuentran en un orden incorrecto.

De esta manera, las tareas quedan organizadas desde la que tiene menos días para vencer hasta la que tiene más días.

**Complejidad computacional:**

- Mejor caso: O(n²) en esta implementación.
- Caso promedio: O(n²).
- Peor caso: O(n²).

Se utiliza este método porque es sencillo de implementar y permite comprender el funcionamiento de los algoritmos de ordenamiento.

## Algoritmos de búsqueda

Se implementaron dos métodos para localizar tareas por su nombre.

### Búsqueda secuencial

Se utiliza la función `BuscarSec()`.

Este método recorre el vector desde la primera posición hasta encontrar el nombre solicitado o llegar al final.

- No necesita que el vector esté ordenado.
- Complejidad en el peor caso: O(n).

### Búsqueda binaria

Se utiliza la función `BuscarBin()`.

Este método compara el nombre buscado con el elemento ubicado en el medio del vector. Según el resultado, continúa buscando en una de las dos mitades.

- Necesita que los nombres estén ordenados alfabéticamente.
- Complejidad en el peor caso: O(log n).

Para utilizar este algoritmo sin modificar el orden original de las tareas, se realiza una copia del vector y se ordena alfabéticamente por nombre antes de ejecutar la búsqueda binaria.

## Cómo ejecutar y probar el programa

1. Descargar o clonar el repositorio.
2. Abrir la carpeta del proyecto en un entorno de programación compatible con C.
3. Compilar el archivo principal.
4. Ejecutar el programa.
5. Utilizar las opciones del menú:

| Opción | Funcionalidad |
|---|---|
| 1 | Agregar una tarea |
| 2 | Actualizar una tarea |
| 3 | Eliminar una tarea |
| 4 | Mostrar todas las tareas |
| 5 | Ordenar por días para el vencimiento |
| 6 | Buscar mediante búsqueda secuencial |
| 7 | Buscar mediante búsqueda binaria |
| 8 | Salir del programa |

**Para probar las búsquedas:**

- Registrar varias tareas con nombres diferentes.
- Seleccionar la opción 6 e ingresar un nombre existente para comprobar la búsqueda secuencial.
- Seleccionar la opción 7 e ingresar un nombre existente para comprobar la búsqueda binaria.
- Comparar los resultados de ambos métodos.

## Uso de Git

Durante el desarrollo se utiliza Git para registrar los cambios realizados en el código y mantener un historial de las modificaciones.

Los commits permiten identificar los avances y las funcionalidades incorporadas durante cada etapa del proyecto.

## Uso de herramientas de inteligencia artificial

Durante el desarrollo del proyecto utilicé herramientas de inteligencia artificial como apoyo para organizar y estructurar el código, comprender el funcionamiento de los algoritmos y resolver dudas relacionadas con la programación en C.

Estas herramientas me permitieron reforzar mis conocimientos y mejorar la organización del programa. También trabajé en la revisión y comprensión de la lógica utilizada para poder explicar las funciones y decisiones tomadas durante el desarrollo.

## Objetivo del proyecto

El objetivo principal fue aplicar los conocimientos de programación en C, especialmente el uso de funciones, vectores, estructuras, punteros, estructuras de control y algoritmos de búsqueda y ordenamiento.

Además, el proyecto permitió comprender cómo organizar un programa de manera modular y cómo utilizar diferentes algoritmos para manipular y localizar información de forma más eficiente.
