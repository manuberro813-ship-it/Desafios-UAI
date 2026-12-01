#include <stdio.h>
#include <string.h>

#define MAX 50      // Cantidad maxima de tareas que se pueden guardar
#define LARGO 100   // Largo maximo de los textos (nombre y descripcion)

// Una "Tarea" agrupa todos los datos de una tarea en un solo paquete.
typedef struct {
    char nombre[LARGO];
    char descripcion[LARGO];
    int dias;           // Dias que faltan para el vencimiento
    char estado[20];    // "Pendiente" o "Terminada"
    int horas;          // Horas que llevo completarla (0 si esta pendiente)
} Tarea;

// Prototipos: le avisan al compilador que estas funciones existen,
// asi las podemos usar en el main aunque esten escritas mas abajo.
int Agregar(Tarea v[], int *n);
int Actualizar(Tarea v[], int n);
int Eliminar(Tarea v[], int *n);
void Mostrar(Tarea v[], int n);
void BurbujaDias(Tarea v[], int n);
int BuscarSec(Tarea v[], int n, char nom[]);
int BuscarBin(Tarea v[], int n, char nom[]);
void MostrarTarea(Tarea t);
void BurbujaNombre(Tarea v[], int n);
int TotalHoras(Tarea v[], int n);
int CopiarTerminadas(Tarea v[], int n, Tarea destino[]);
void BurbujaHoras(Tarea v[], int n);
void MostrarExtremos(Tarea v[], int n);

int main() {
    Tarea v[MAX];       // Lista principal con todas las tareas
    Tarea aux[MAX];     // Copia auxiliar, usada en la busqueda binaria
    char nom[LARGO];    // Nombre que escribe el usuario para buscar
    int n = 0;          // Cuantas tareas hay cargadas ahora mismo
    int op;             // Opcion elegida en el menu
    int pos;            // Posicion donde se encontro una tarea (-1 si no esta)
    int k;              // Contador para copiar la lista
    int total;          // Resultado de TotalHoras

    do {
        printf("\n===== GESTION DE TAREAS =====\n");
        printf("1. Agregar\n2. Actualizar\n3. Eliminar\n4. Mostrar\n");
        printf("5. Ordenar por vencimiento\n6. Buscar (Secuencial)\n7. Buscar (Binaria)\n");
        printf("8. Total de horas\n9. Maximos y minimos de tiempo\n10. Salir\n");
        printf("Opcion: ");

        // scanf devuelve 1 si pudo leer un numero. Si devuelve otra cosa,
        // el usuario escribio letras: mostramos error y volvemos al menu.
        if (scanf("%d", &op) != 1) {
            printf("Error: ingrese un numero.\n");
            while (getchar() != '\n');  // Limpia lo que quedo escrito
            op = 0;
            continue;
        }
        getchar();  // Limpia el Enter que quedo despues del numero

        switch (op) {
            case 1: Agregar(v, &n); break;      // &n para poder modificar n
            case 2: Actualizar(v, n); break;
            case 3: Eliminar(v, &n); break;
            case 4: Mostrar(v, n); break;
            case 5: BurbujaDias(v, n); break;
            case 6:
            case 7:
                if (n == 0) { printf("No hay tareas.\n"); break; }
                printf("Nombre: ");
                fgets(nom, LARGO, stdin);
                nom[strcspn(nom, "\n")] = '\0';  // Saca el Enter del final

                if (op == 6) {
                    pos = BuscarSec(v, n, nom);
                    if (pos != -1) { printf("Encontrada: "); MostrarTarea(v[pos]); }
                    else printf("No encontrada.\n");
                } else {
                    // La busqueda binaria necesita la lista ordenada por nombre.
                    // Ordenamos una COPIA para no alterar el orden original.
                    for (k = 0; k < n; k++) aux[k] = v[k];
                    BurbujaNombre(aux, n);
                    pos = BuscarBin(aux, n, nom);
                    if (pos != -1) { printf("Encontrada: "); MostrarTarea(aux[pos]); }
                    else printf("No encontrada.\n");
                }
                break;
            case 8:
                total = TotalHoras(v, n);
                // Una tarea terminada siempre tiene mas de 0 horas,
                // asi que un total de 0 significa que no hay terminadas.
                if (total == 0) printf("No hay tareas terminadas.\n");
                else printf("Total de horas utilizadas: %d\n", total);
                break;
            case 9: MostrarExtremos(v, n); break;
            case 10: printf("Saliendo...\n"); break;
            default: printf("Opcion incorrecta.\n");
        }
    } while (op != 10);     // El menu se repite hasta elegir Salir

    return 0;
}

int Agregar(Tarea v[], int *n) {
    char nom[LARGO];
    // *n es la cantidad de tareas. Si ya llego al maximo, no hay lugar.
    if (*n >= MAX) { printf("Vector lleno.\n"); return 0; }

    printf("Nombre: ");
    fgets(nom, LARGO, stdin);
    nom[strcspn(nom, "\n")] = '\0';

    // Validacion: el nombre no puede estar vacio ni repetido.
    if (strlen(nom) == 0 || BuscarSec(v, *n, nom) != -1) {
        printf("Error: nombre vacio o repetido.\n");
        return 0;
    }
    strcpy(v[*n].nombre, nom);  // Guardamos el nombre en el primer lugar libre

    printf("Descripcion: ");
    fgets(v[*n].descripcion, LARGO, stdin);
    v[*n].descripcion[strcspn(v[*n].descripcion, "\n")] = '\0';

    printf("Dias: ");
    // Validacion: tiene que ser un numero mayor que cero.
    if (scanf("%d", &v[*n].dias) != 1 || v[*n].dias <= 0) {
        printf("Error: dias invalidos.\n");
        while (getchar() != '\n');
        return 0;
    }
    getchar();

    strcpy(v[*n].estado, "Pendiente");
    v[*n].horas = 0;    // Una tarea nueva todavia no tiene horas
    (*n)++;             // Ahora hay una tarea mas
    printf("Agregada.\n");
    return 1;
}

int Actualizar(Tarea v[], int n) {
    char nom[LARGO];
    int pos, op, val, horas;
    if (n == 0) { printf("No hay tareas.\n"); return 0; }

    printf("Nombre: ");
    fgets(nom, LARGO, stdin);
    nom[strcspn(nom, "\n")] = '\0';

    pos = BuscarSec(v, n, nom);
    if (pos == -1) { printf("No encontrada.\n"); return 0; }

    printf("1. Descripcion\n2. Dias\n3. Estado\nOpcion: ");
    if (scanf("%d", &op) != 1) {
        printf("Error: opcion invalida.\n");
        while (getchar() != '\n');
        return 0;
    }
    getchar();

    if (op == 1) {
        printf("Nueva descripcion: ");
        fgets(v[pos].descripcion, LARGO, stdin);
        v[pos].descripcion[strcspn(v[pos].descripcion, "\n")] = '\0';
    } else if (op == 2) {
        printf("Nuevos dias: ");
        if (scanf("%d", &val) != 1 || val <= 0) {
            printf("Error: dias invalidos.\n");
            while (getchar() != '\n');
            return 0;
        }
        getchar();
        v[pos].dias = val;
    } else if (op == 3) {
        printf("1. Pendiente  2. Terminada: ");
        if (scanf("%d", &val) != 1) {
            printf("Error: opcion invalida.\n");
            while (getchar() != '\n');
            return 0;
        }
        getchar();

        if (val == 1) {
            strcpy(v[pos].estado, "Pendiente");
            v[pos].horas = 0;   // Si vuelve a pendiente, se borran las horas
        } else if (val == 2) {
            printf("Horas que llevo completarla: ");
            if (scanf("%d", &horas) != 1 || horas <= 0) {
                printf("Error: horas invalidas. El estado no cambia.\n");
                while (getchar() != '\n');
                return 0;       // Salimos ANTES de cambiar el estado
            }
            getchar();
            strcpy(v[pos].estado, "Terminada");
            v[pos].horas = horas;
        } else {
            printf("Error: estado invalido.\n");
            return 0;
        }
    } else {
        printf("Opcion incorrecta.\n");
        return 0;
    }
    printf("Actualizada.\n");
    return 1;
}

int Eliminar(Tarea v[], int *n) {
    char nom[LARGO];
    int pos, i;
    if (*n == 0) { printf("No hay tareas.\n"); return 0; }

    printf("Nombre a eliminar: ");
    fgets(nom, LARGO, stdin);
    nom[strcspn(nom, "\n")] = '\0';

    pos = BuscarSec(v, *n, nom);
    if (pos == -1) { printf("No encontrada.\n"); return 0; }

    // Para borrar, corremos un lugar hacia atras todas las tareas siguientes.
    for (i = pos; i < *n - 1; i++) v[i] = v[i + 1];
    (*n)--;
    printf("Eliminada.\n");
    return 1;
}

// Imprime los datos de UNA tarea. Las horas solo se ven si esta terminada.
void MostrarTarea(Tarea t) {
    printf("%s | %s | %d dias | %s", t.nombre, t.descripcion, t.dias, t.estado);
    if (strcmp(t.estado, "Terminada") == 0) {
        printf(" | %d horas", t.horas);
    }
    printf("\n");
}

// Imprime todas las tareas, numeradas.
void Mostrar(Tarea v[], int n) {
    int i;
    if (n == 0) { printf("No hay tareas.\n"); return; }
    for (i = 0; i < n; i++) {
        printf("%d) ", i + 1);
        MostrarTarea(v[i]);
    }
}

// Ordena por dias restantes, de menor a mayor (Bubble Sort).
// Compara cada tarea con la siguiente y las intercambia si estan al reves.
void BurbujaDias(Tarea v[], int n) {
    int i, j;
    Tarea temp;
    if (n < 2) { printf("No hay suficientes tareas para ordenar.\n"); return; }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (v[j].dias > v[j + 1].dias) {
                temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }
    printf("Ordenadas por vencimiento:\n");
    Mostrar(v, n);
}

// Ordena el vector alfabeticamente por nombre (Bubble Sort).
// strcmp compara dos textos: devuelve mayor que 0 si el primero va despues.
void BurbujaNombre(Tarea v[], int n) {
    int i, j;
    Tarea temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (strcmp(v[j].nombre, v[j + 1].nombre) > 0) {
                temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }
}

// Suma las horas de todas las tareas terminadas y devuelve el total.
int TotalHoras(Tarea v[], int n) {
    int i, total = 0;
    for (i = 0; i < n; i++) {
        if (strcmp(v[i].estado, "Terminada") == 0) {
            total = total + v[i].horas;
        }
    }
    return total;
}

// Copia a la lista "destino" SOLO las tareas terminadas.
// Devuelve cuantas copio (puede ser 0 si no hay ninguna).
int CopiarTerminadas(Tarea v[], int n, Tarea destino[]) {
    int i;
    int copiadas = 0;   // Cuenta las tareas copiadas y marca el proximo lugar libre

    for (i = 0; i < n; i++) {
        if (strcmp(v[i].estado, "Terminada") == 0) {
            destino[copiadas] = v[i];   // Copiamos la tarea completa
            copiadas++;
        }
    }
    return copiadas;
}

// Ordena por horas, de MENOR a MAYOR (Bubble Sort).
// Es igual a BurbujaDias, pero compara horas y no imprime nada.
void BurbujaHoras(Tarea v[], int n) {
    int i, j;
    Tarea temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            // Si la tarea de la izquierda llevo MAS horas, las intercambiamos
            if (v[j].horas > v[j + 1].horas) {
                temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }
}

// Muestra las 2 tareas que MENOS horas llevaron y las 2 que MAS llevaron.
void MostrarExtremos(Tarea v[], int n) {
    Tarea terminadas[MAX];  // Lista aparte, solo con las terminadas
    int m;                  // Cuantas tareas terminadas hay
    int cant;               // Cuantas mostramos de cada lado (2, o menos si hay pocas)
    int i;

    // Paso 1: copiamos solo las terminadas. Trabajamos con la copia
    // para no desordenar la lista original del usuario.
    m = CopiarTerminadas(v, n, terminadas);

    // Si no hay ninguna terminada, no hay nada que calcular.
    if (m == 0) {
        printf("No hay tareas terminadas.\n");
        return;
    }

    // Paso 2: ordenamos de menor a mayor. Queda: menos horas -> mas horas.
    BurbujaHoras(terminadas, m);

    // Queremos mostrar 2, pero si hay menos de 2 terminadas mostramos las que haya.
    cant = 2;
    if (m < 2) cant = m;

    // Paso 3: las primeras posiciones son las de MENOS tiempo.
    printf("\n--- Las %d tareas que MENOS tiempo llevaron ---\n", cant);
    for (i = 0; i < cant; i++) {
        MostrarTarea(terminadas[i]);
    }

    // Paso 4: las ultimas posiciones son las de MAS tiempo.
    // Recorremos hacia atras para mostrar primero la mas larga.
    printf("\n--- Las %d tareas que MAS tiempo llevaron ---\n", cant);
    for (i = m - 1; i >= m - cant; i--) {
        MostrarTarea(terminadas[i]);
    }

    // Con menos de 4 terminadas, una misma tarea cae en las dos listas.
    // Avisamos para que no parezca un error.
    if (m < 4) {
        printf("\n(Con menos de 4 tareas terminadas, una tarea puede aparecer en ambas listas.)\n");
    }
}

// Busca una tarea por nombre, de principio a fin.
// Devuelve su posicion, o -1 si no esta.
int BuscarSec(Tarea v[], int n, char nom[]) {
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(v[i].nombre, nom) == 0) return i;
    return -1;
}

// Busca por nombre en una lista YA ORDENADA alfabeticamente.
// Mira el elemento del medio y descarta la mitad donde no puede estar.
int BuscarBin(Tarea v[], int n, char nom[]) {
    int ini = 0, fin = n - 1, med, cmp;
    while (ini <= fin) {
        med = (ini + fin) / 2;
        cmp = strcmp(v[med].nombre, nom);
        if (cmp == 0) return med;           // Lo encontramos
        if (cmp < 0) ini = med + 1;         // Esta en la mitad de la derecha
        else fin = med - 1;                 // Esta en la mitad de la izquierda
    }
    return -1;
}
