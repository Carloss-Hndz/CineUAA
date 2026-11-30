//copia
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int menu(){
    time_t ahora = time(NULL);
    struct tm *hora_local = localtime(&ahora);
    char texto[16];
    strftime(texto, sizeof(texto), "%I:%M %p", hora_local);

    int op;
    char titulo[] = "CINE UAA";
    printf("\n");
    printf("  +--------------------------------------+\n");
    printf("  |       \033[1;36m%s\033[0m                       |\n", titulo);
    printf("  |       Hora local: \033[1;33m%s\033[0m           |\n", texto);
    printf("  +--------------------------------------+\n");
    printf("1. Salas  \n");
    printf("2. Peliculas  \n");
    printf("3. Dulceria  \n");
    printf("4. Carrito  \n");
    printf("0. Salir\n");
    printf("Seleccione una opcion: ");
    scanf("%d", &op);
    return op;
}

void imprimirAsientos(int sala[8][10]) {
    printf("\n");
    printf("      1 2 3 4 5 6 7 8 9 10\n");
    for (int i = 0; i < 8; i++) {
        printf("Fila %d ", i + 1);
        for (int j = 0; j < 10; j++) {
            if (sala[i][j] == 0) {
                printf("\033[1;32m0\033[0m ");
            } else {
                printf("\033[1;31m1\033[0m ");
            }
        }
        printf("\n");
    }
}

void mostrarSalas(int sala1[8][10], int sala2[8][10], int sala3[8][10]) {
    printf("\n--- Salas Disponibles ---\n");
    printf("1. Sala 1 - Peli 1: 80\n");
    printf("2. Sala 2 - Peli 2: 80\n");
    printf("3. Sala 3 - Peli 3: 80\n");
    printf("-------------------------\n");
    printf("Seleccione una sala (1-3) o 0 para regresar: ");
    int sala;
    scanf("%d", &sala);
    if (sala == 1) {
        printf("Sala 1 seleccionada.\n");
        printf("Asientos disponibles:\n");
        imprimirAsientos(sala1);
        printf("Seleccione un asiento (fila columna) o 0 0 para regresar: ");
        int fila, columna;
        scanf("%d %d", &fila, &columna);
        if (fila == 0 && columna == 0) {
            printf("Regresando al menú de salas.\n");
            return;
        }
        if (fila < 1 || fila > 8 || columna < 1 || columna > 10) {
            printf("Asiento inválido. Regresando al menú de salas.\n");
            return;
        }
        if (sala1[fila - 1][columna - 1] == 0) {
            sala1[fila - 1][columna - 1] = 1;
            printf("Asiento (%d, %d) reservado exitosamente.\n", fila, columna);
        } else {
            printf("Asiento (%d, %d) ya está ocupado. Regresando al menú de salas.\n", fila, columna);
        }
        //Sala 2: ------------------------
    } else if (sala == 2) {
        printf("Sala 2 seleccionada.\n");
        printf("Asientos disponibles:\n");
        imprimirAsientos(sala2);
        printf("Seleccione un asiento (fila columna) o 0 0 para regresar: ");
        int fila, columna;
        scanf("%d %d", &fila, &columna);
        if (fila == 0 && columna == 0) {
            printf("Regresando al menú de salas.\n");
            return;
        }
        if (fila < 1 || fila > 8 || columna < 1 || columna > 10) {
            printf("Asiento inválido. Regresando al menú de salas.\n");
            return;
        }
        if (sala2[fila - 1][columna - 1] == 0) {
            sala2[fila - 1][columna - 1] = 1;
            printf("Asiento (%d, %d) reservado exitosamente.\n", fila, columna);
        } else {
            printf("Asiento (%d, %d) ya está ocupado. Regresando al menú de salas.\n", fila, columna);
        }
    }/*Sala 3: ------------------------*/ 
    else if (sala == 3) {
        printf("Sala 3 seleccionada.\n");
        printf("Asientos disponibles:\n");
        imprimirAsientos(sala3);
        printf("Seleccione un asiento (fila columna) o 0 0 para regresar: ");
        int fila, columna;
        scanf("%d %d", &fila, &columna);
        if (fila == 0 && columna == 0) {
            printf("Regresando al menú de salas.\n");
            return;
        }
        if (fila < 1 || fila > 8 || columna < 1 || columna > 10) {
            printf("Asiento inválido. Regresando al menú de salas.\n");
            return;
        }
        if (sala3[fila - 1][columna - 1] == 0) {
            sala3[fila - 1][columna - 1] = 1;
            printf("Asiento (%d, %d) reservado exitosamente.\n", fila, columna);
        } else {
            printf("Asiento (%d, %d) ya está ocupado. Regresando al menú de salas.\n", fila, columna);
        }
    } else if (sala == 0) {
        printf("Regresando al menú principal.\n");
    } else {
        printf("Opción inválida. Regresando al menú principal.\n");
    }

}

int main(){
int op;
int sala1[8][10] = {{0}};
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 10; j++) {
            sala1[i][j] = 0;
        }
    }
    int sala2[8][10] = {{0}};
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 10; j++) {
            sala2[i][j] = 0;
        }
    }
    int sala3[8][10] = {{0}};
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 10; j++) {
            sala3[i][j] = 0;
        }
    } 

    do{

    op = menu();
    switch(op){
        case 1:
            mostrarSalas(sala1, sala2, sala3);
            break;
        case 2:
            printf("Peliculas disponibles:\n");
            printf("1. Sala 1: El Padrino\n");
            printf("2. Sala 2: El tio\n");
            printf("3. Sala 3: El Abuelo\n");
            break;
        case 3:
            printf("Dulcería:\n");
            printf("1. Popcorn\n");
            printf("2. Refresco\n");
            printf("3. Palomitas\n");

            break;
        case 4:
            printf("Ticket\n");
            printf("1. Boletos\n");
            printf("2. Dulceria\n");

            break;
        case 0:
            printf("Saliendo del programa...\n");
            break;
        default:
            printf("Opción inválida. Intente nuevamente.\n");
    }

}while(op != 0);

}