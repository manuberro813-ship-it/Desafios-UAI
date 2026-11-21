
#include <stdio.h>
#include <string.h>

#define MAX 50
#define LARGO 100

// Estructura para guardar los datos de cada tarea
typedef struct {
    char nombre[LARGO];
    char descripcion[LARGO];
    int dias;
    char estado[20];
} Tarea;


// PROTOTIPOS
int NombreExiste(Tarea tareas[], int cantidad, char nombre[]);
int AgregarTarea(Tarea tareas[], int *cantidad);
int ActualizarTarea(Tarea tareas[], int cantidad);
void MostrarTareas(Tarea tareas[], int cantidad);


// FUNCION PRINCIPAL
int main() {

    Tarea tareas[MAX];
    int cantidad = 0;
    int opcion;

    do {
        printf("\n===== GESTION DE TAREAS =====\n");
        printf("1. Agregar tarea\n");
        printf("2. Actualizar tarea\n");
        printf("3. Mostrar tareas\n");
        printf("4. Salir\n");
        printf("Opcion: ");

        scanf("%d", &opcion);
        getchar();

        switch(opcion) {
            case 1:
                AgregarTarea(tareas, &cantidad);
                break;

            case 2:
                ActualizarTarea(tareas, cantidad);
                break;

            case 3:
                MostrarTareas(tareas, cantidad);
                break;

            case 4:
                printf("Saliendo del sistema...\n");
                break;

            default:
                printf("Opcion incorrecta.\n");
        }

    } while(opcion != 4);

    return 0;
}


// COMPRUEBA SI EL NOMBRE YA EXISTE
int NombreExiste(Tarea tareas[], int cantidad, char nombre[]) {

    int i;

    for(i = 0; i < cantidad; i++) {
        if(strcmp(tareas[i].nombre, nombre) == 0) {
            return 1;
        }
    }

    return 0;
}


// AGREGA UNA TAREA
int AgregarTarea(Tarea tareas[], int *cantidad) {

    char nombre[LARGO];

    if(*cantidad >= MAX) {
        printf("No hay espacio para mas tareas.\n");
        return 0;
    }

    printf("Nombre: ");
    fgets(nombre, LARGO, stdin);
    nombre[strcspn(nombre, "\n")] = '\0';

    if(strlen(nombre) == 0) {
        printf("Error: el nombre no puede estar vacio.\n");
        return 0;
    }

    if(NombreExiste(tareas, *cantidad, nombre)) {
        printf("Error: el nombre ya existe.\n");
        return 0;
    }

    strcpy(tareas[*cantidad].nombre, nombre);

    printf("Descripcion: ");
    fgets(tareas[*cantidad].descripcion, LARGO, stdin);
    tareas[*cantidad].descripcion[strcspn(tareas[*cantidad].descripcion, "\n")] = '\0';

    printf("Dias para el vencimiento: ");
    if(scanf("%d", &tareas[*cantidad].dias) != 1) {
        printf("Error: debe ingresar un numero.\n");
        return 0;
    }
    getchar();

    if(tareas[*cantidad].dias <= 0) {
        printf("Error: los dias deben ser mayores a cero.\n");
        return 0;
    }

    strcpy(tareas[*cantidad].estado, "Pendiente");

    (*cantidad)++;

    printf("Tarea agregada correctamente.\n");

    return 1;
}


// ACTUALIZA UNA TAREA
int ActualizarTarea(Tarea tareas[], int cantidad) {

    char nombre[LARGO];
    int i, opcion, valor;

    if(cantidad == 0) {
        printf("No hay tareas registradas.\n");
        return 0;
    }

    printf("Nombre de la tarea: ");
    fgets(nombre, LARGO, stdin);
    nombre[strcspn(nombre, "\n")] = '\0';

    for(i = 0; i < cantidad; i++) {

        if(strcmp(tareas[i].nombre, nombre) == 0) {

            printf("\n1. Cambiar descripcion\n");
            printf("2. Cambiar dias\n");
            printf("3. Cambiar estado\n");
            printf("Opcion: ");
            scanf("%d", &opcion);
            getchar();

            switch(opcion) {

                case 1:
                    printf("Nueva descripcion: ");
                    fgets(tareas[i].descripcion, LARGO, stdin);
                    tareas[i].descripcion[strcspn(tareas[i].descripcion, "\n")] = '\0';
                    break;

                case 2:
                    printf("Nuevos dias: ");
                    if(scanf("%d", &valor) != 1) {
                        printf("Error: debe ingresar un numero.\n");
                        getchar();
                        return 0;
                    }
                    getchar();

                    if(valor <= 0) {
                        printf("Error: los dias deben ser mayores a cero.\n");
                        return 0;
                    }

                    tareas[i].dias = valor;
                    break;

                case 3:
                    printf("1. Pendiente\n2. Terminada\n");
                    printf("Nuevo estado: ");
                    scanf("%d", &valor);
                    getchar();

                    if(valor == 1)
                        strcpy(tareas[i].estado, "Pendiente");
                    else if(valor == 2)
                        strcpy(tareas[i].estado, "Terminada");
                    else {
                        printf("Estado incorrecto.\n");
                        return 0;
                    }
                    break;

                default:
                    printf("Opcion incorrecta.\n");
                    return 0;
            }

            printf("Tarea actualizada correctamente.\n");
            return 1;
        }
    }

    printf("No se encontro la tarea.\n");
    return 0;
}


// MUESTRA TODAS LAS TAREAS
void MostrarTareas(Tarea tareas[], int cantidad) {

    int i;

    if(cantidad == 0) {
        printf("No hay tareas registradas.\n");
        return;
    }

    for(i = 0; i < cantidad; i++) {
        printf("\nTarea %d\n", i + 1);
        printf("Nombre: %s\n", tareas[i].nombre);
        printf("Descripcion: %s\n", tareas[i].descripcion);
        printf("Dias: %d\n", tareas[i].dias);
        printf("Estado: %s\n", tareas[i].estado);
    }
}

