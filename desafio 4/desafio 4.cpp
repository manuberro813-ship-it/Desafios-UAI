#include <stdio.h>
#include <string.h>

#define MAX 50
#define LARGO 100

typedef struct {
    char nombre[LARGO];
    char descripcion[LARGO];
    int dias;
    char estado[20];
} Tarea;

int Agregar(Tarea v[], int *n);
int Actualizar(Tarea v[], int n);
int Eliminar(Tarea v[], int *n);
void Mostrar(Tarea v[], int n);
void BurbujaDias(Tarea v[], int n);
int BuscarSec(Tarea v[], int n, char nom[]);
int BuscarBin(Tarea v[], int n, char nom[]);
void MostrarTarea(Tarea t);
void BurbujaNombre(Tarea v[], int n);

int main() {
    Tarea v[MAX], aux[MAX];
    char nom[LARGO];
    int n = 0, op, pos, k;

    do {
        printf("\n===== GESTION DE TAREAS =====\n");
        printf("1. Agregar\n2. Actualizar\n3. Eliminar\n4. Mostrar\n");
        printf("5. Ordenar por vencimiento\n6. Buscar (Secuencial)\n7. Buscar (Binaria)\n8. Salir\n");
        printf("Opcion: ");

        if (scanf("%d", &op) != 1) {
            printf("Error: ingrese un numero.\n");
            while (getchar() != '\n');
            op = 0;
            continue;
        }
        getchar();

        switch (op) {
            case 1: Agregar(v, &n); break;
            case 2: Actualizar(v, n); break;
            case 3: Eliminar(v, &n); break;
            case 4: Mostrar(v, n); break;
            case 5: BurbujaDias(v, n); break;
            case 6:
            case 7:
                if (n == 0) { printf("No hay tareas.\n"); break; }
                printf("Nombre: ");
                fgets(nom, LARGO, stdin);
                nom[strcspn(nom, "\n")] = '\0';

                if (op == 6) {
                    pos = BuscarSec(v, n, nom);
                    if (pos != -1) { printf("Encontrada: "); MostrarTarea(v[pos]); }
                    else printf("No encontrada.\n");
                } else {
                    // Copiamos las tareas y ordenamos la copia por nombre,
                    // asi no se altera el orden original.
                    for (k = 0; k < n; k++) aux[k] = v[k];
                    BurbujaNombre(aux, n);
                    pos = BuscarBin(aux, n, nom);
                    if (pos != -1) { printf("Encontrada: "); MostrarTarea(aux[pos]); }
                    else printf("No encontrada.\n");
                }
                break;
            case 8: printf("Saliendo...\n"); break;
            default: printf("Opcion incorrecta.\n");
        }
    } while (op != 8);

    return 0;
}

int Agregar(Tarea v[], int *n) {
    char nom[LARGO];
    if (*n >= MAX) { printf("Vector lleno.\n"); return 0; }

    printf("Nombre: ");
    fgets(nom, LARGO, stdin);
    nom[strcspn(nom, "\n")] = '\0';

    if (strlen(nom) == 0 || BuscarSec(v, *n, nom) != -1) {
        printf("Error: nombre vacio o repetido.\n");
        return 0;
    }
    strcpy(v[*n].nombre, nom);

    printf("Descripcion: ");
    fgets(v[*n].descripcion, LARGO, stdin);
    v[*n].descripcion[strcspn(v[*n].descripcion, "\n")] = '\0';

    printf("Dias: ");
    if (scanf("%d", &v[*n].dias) != 1 || v[*n].dias <= 0) {
        printf("Error: dias invalidos.\n");
        while (getchar() != '\n');
        return 0;
    }
    getchar();

    strcpy(v[*n].estado, "Pendiente");
    (*n)++;
    printf("Agregada.\n");
    return 1;
}

int Actualizar(Tarea v[], int n) {
    char nom[LARGO];
    int pos, op, val;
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
        if (val == 1) strcpy(v[pos].estado, "Pendiente");
        else if (val == 2) strcpy(v[pos].estado, "Terminada");
        else { printf("Error: estado invalido.\n"); return 0; }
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

    for (i = pos; i < *n - 1; i++) v[i] = v[i + 1];
    (*n)--;
    printf("Eliminada.\n");
    return 1;
}

// Imprime los datos de UNA tarea.
void MostrarTarea(Tarea t) {
    printf("%s | %s | %d dias | %s\n", t.nombre, t.descripcion, t.dias, t.estado);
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

int BuscarSec(Tarea v[], int n, char nom[]) {
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(v[i].nombre, nom) == 0) return i;
    return -1;
}

int BuscarBin(Tarea v[], int n, char nom[]) {
    int ini = 0, fin = n - 1, med, cmp;
    while (ini <= fin) {
        med = (ini + fin) / 2;
        cmp = strcmp(v[med].nombre, nom);
        if (cmp == 0) return med;
        if (cmp < 0) ini = med + 1;
        else fin = med - 1;
    }
    return -1;
}
