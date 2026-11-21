# Desafío 03: Sistema de gestión de tareas

## 1. Programa principal

```text
INICIO

    Crear vector de tareas y vector auxiliar
    cantidad = 0

    REPETIR

        Mostrar menú de opciones
        Leer opción

        SEGÚN opción HACER

            CASO 1:
                Agregar(vector, cantidad)

            CASO 2:
                Actualizar(vector, cantidad)

            CASO 3:
                Eliminar(vector, cantidad)

            CASO 4:
                Mostrar(vector, cantidad)

            CASO 5:
                BurbujaDias(vector, cantidad)

            CASO 6:
                Solicitar nombre
                posicion = BuscarSec(vector, cantidad, nombre)

                SI posicion != -1
                    Mostrar tarea encontrada
                SINO
                    Mostrar "No encontrada"
                FIN SI

            CASO 7:
                Solicitar nombre
                Copiar vector en vector auxiliar
                Ordenar vector auxiliar alfabéticamente
                posicion = BuscarBin(auxiliar, cantidad, nombre)

                SI posicion != -1
                    Mostrar tarea encontrada
                SINO
                    Mostrar "No encontrada"
                FIN SI

            CASO 8:
                Mostrar "Saliendo"

            OTRO CASO:
                Mostrar "Opción incorrecta"

        FIN SEGÚN

    HASTA QUE opción = 8

FIN
```

## 2. Función Agregar()

```text
FUNCIÓN Agregar(vector, puntero cantidad)

    SI cantidad >= MAX
        Mostrar "Vector lleno"
        RETORNAR 0
    FIN SI

    Solicitar nombre

    SI nombre está vacío O BuscarSec(vector, cantidad, nombre) != -1
        Mostrar error
        RETORNAR 0
    FIN SI

    Guardar nombre

    Solicitar descripción
    Guardar descripción

    Solicitar días

    SI los días no son un número válido O días <= 0
        Mostrar error
        RETORNAR 0
    FIN SI

    Guardar días
    Asignar estado "Pendiente"

    Incrementar cantidad

    Mostrar "Tarea agregada"
    RETORNAR 1

FIN FUNCIÓN
```

## 3. Función Actualizar()

```text
FUNCIÓN Actualizar(vector, cantidad)

    SI cantidad = 0
        Mostrar "No hay tareas"
        RETORNAR 0
    FIN SI

    Solicitar nombre de la tarea
    posicion = BuscarSec(vector, cantidad, nombre)

    SI posicion = -1
        Mostrar "Tarea no encontrada"
        RETORNAR 0
    FIN SI

    Mostrar opciones de modificación
    Leer opción

    SEGÚN opción HACER

        CASO 1:
            Solicitar nueva descripción
            Actualizar descripción

        CASO 2:
            Solicitar nuevos días

            SI los días no son válidos O días <= 0
                Mostrar error
                RETORNAR 0
            FIN SI

            Actualizar días

        CASO 3:
            Mostrar opciones de estado
            Leer estado

            SI estado = 1
                Guardar "Pendiente"
            SINO SI estado = 2
                Guardar "Terminada"
            SINO
                Mostrar error
                RETORNAR 0
            FIN SI

        OTRO CASO:
            Mostrar "Opción incorrecta"
            RETORNAR 0

    FIN SEGÚN

    Mostrar "Tarea actualizada"
    RETORNAR 1

FIN FUNCIÓN
```

## 4. Función Eliminar()

```text
FUNCIÓN Eliminar(vector, puntero cantidad)

    SI cantidad = 0
        Mostrar "No hay tareas"
        RETORNAR 0
    FIN SI

    Solicitar nombre de la tarea
    posicion = BuscarSec(vector, cantidad, nombre)

    SI posicion = -1
        Mostrar "Tarea no encontrada"
        RETORNAR 0
    FIN SI

    PARA i = posicion HASTA cantidad - 2
        vector[i] = vector[i + 1]
    FIN PARA

    Decrementar cantidad

    Mostrar "Tarea eliminada"
    RETORNAR 1

FIN FUNCIÓN
```

## 5. Función Mostrar()

```text
FUNCIÓN Mostrar(vector, cantidad)

    SI cantidad = 0
        Mostrar "No hay tareas"
        RETORNAR
    FIN SI

    PARA i = 0 HASTA cantidad - 1
        Mostrar nombre
        Mostrar descripción
        Mostrar días
        Mostrar estado
    FIN PARA

FIN FUNCIÓN
```

## 6. Función BurbujaDias()

```text
FUNCIÓN BurbujaDias(vector, cantidad)

    SI cantidad < 2
        Mostrar "No hay suficientes tareas para ordenar"
        RETORNAR
    FIN SI

    PARA i = 0 HASTA cantidad - 2

        PARA j = 0 HASTA cantidad - 2 - i

            SI vector[j].dias > vector[j + 1].dias
                Intercambiar vector[j] con vector[j + 1]
            FIN SI

        FIN PARA

    FIN PARA

    Mostrar "Tareas ordenadas"
    Mostrar(vector, cantidad)

FIN FUNCIÓN
```

## 7. Función BuscarSec()

```text
FUNCIÓN BuscarSec(vector, cantidad, nombre)

    PARA i = 0 HASTA cantidad - 1

        SI vector[i].nombre = nombre
            RETORNAR i
        FIN SI

    FIN PARA

    RETORNAR -1

FIN FUNCIÓN
```

## 8. Función BuscarBin()

```text
FUNCIÓN BuscarBin(vector, cantidad, nombre)

    inicio = 0
    fin = cantidad - 1

    MIENTRAS inicio <= fin

        medio = (inicio + fin) / 2

        comparacion = comparar(vector[medio].nombre, nombre)

        SI comparacion = 0
            RETORNAR medio
        FIN SI

        SI comparacion < 0
            inicio = medio + 1
        SINO
            fin = medio - 1
        FIN SI

    FIN MIENTRAS

    RETORNAR -1

FIN FUNCIÓN
```

## 9. Ordenamiento alfabético para la búsqueda binaria

Antes de llamar a `BuscarBin()`, el programa copia las tareas en un vector auxiliar y las ordena alfabéticamente por nombre mediante el método burbuja.

```text
PARA i = 0 HASTA cantidad - 1
    auxiliar[i] = vector[i]
FIN PARA

PARA i = 0 HASTA cantidad - 2

    PARA j = 0 HASTA cantidad - 2 - i

        SI auxiliar[j].nombre > auxiliar[j + 1].nombre
            Intercambiar auxiliar[j] con auxiliar[j + 1]
        FIN SI

    FIN PARA

FIN PARA
```

La copia permite realizar la búsqueda binaria sin alterar el orden original de las tareas.
