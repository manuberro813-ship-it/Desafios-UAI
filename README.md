
# Sistema de Gestión de Tareas

## Descripción del proyecto

Este proyecto consiste en el desarrollo de un sistema de gestión de tareas realizado en lenguaje C. Su objetivo es permitir registrar, actualizar y visualizar tareas de manera sencilla, aplicando los conocimientos adquiridos sobre programación estructurada y diseño modular.

Cada tarea cuenta con un nombre, una descripción, una cantidad de días para su vencimiento y un estado.

## Funcionalidades principales

El programa permite realizar las siguientes operaciones:

- **Agregar tareas:** permite registrar nuevas tareas con su nombre, descripción y días para el vencimiento. Al crear una tarea, su estado inicial es "Pendiente".
- **Actualizar tareas:** permite modificar la descripción, los días para el vencimiento o el estado de una tarea existente.
- **Mostrar tareas:** permite visualizar todas las tareas registradas y sus respectivos datos.

## Validaciones

Para asegurar el correcto funcionamiento del programa, se implementaron diferentes validaciones:

- El nombre de una tarea no puede estar vacío.
- No se permite registrar dos tareas con el mismo nombre.
- Los días para el vencimiento deben ser mayores que cero.
- Se controla que no se supere la capacidad máxima del vector.
- Se informa al usuario cuando intenta actualizar una tarea que no existe.
- Se muestra un mensaje cuando no hay tareas registradas.

## Organización del código

Para mejorar la organización y facilitar la comprensión del programa, se utilizó un diseño modular mediante funciones independientes.

Las principales funciones son:

- `AgregarTarea()`: registra una nueva tarea y valida los datos ingresados.
- `ActualizarTarea()`: busca una tarea existente y permite modificar sus datos.
- `MostrarTareas()`: muestra la información de las tareas registradas.
- `NombreExiste()`: comprueba si el nombre ingresado ya pertenece a otra tarea.

Esta organización permite dividir el problema en partes más pequeñas, reutilizar código y facilitar futuras modificaciones.

## Tecnologías utilizadas

- Lenguaje de programación C.
- Visual Studio Code para la edición del código.
- Git para el control de versiones.

## Cómo ejecutar el programa

1. Descargar o clonar el repositorio.
2. Abrir la carpeta del proyecto en un entorno de programación compatible con C.
3. Compilar el archivo principal.
4. Ejecutar el programa.
5. Utilizar las opciones del menú para gestionar las tareas.

## Uso de herramientas de inteligencia artificial

Durante el desarrollo del proyecto utilicé herramientas de inteligencia artificial como apoyo para organizar y estructurar el código, comprender algunas funciones y resolver dudas relacionadas con la programación en C.

Estas herramientas me permitieron mejorar la organización del programa y reforzar mis conocimientos. También trabajé en la revisión y comprensión de la lógica utilizada, con el objetivo de poder explicar el funcionamiento de cada parte del sistema.

## Objetivo del proyecto

El objetivo principal fue aplicar los conocimientos de programación en C, especialmente el uso de funciones, parámetros, valores de retorno, vectores, estructuras de datos y validaciones.

Además, el proyecto permitió comprender la importancia de dividir un programa en módulos para conseguir un código más ordenado, claro y fácil de mantener.
