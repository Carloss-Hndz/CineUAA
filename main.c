#include <stdio.h>
#include <time.h>
#include "consola.h"
#include "dulceria.h"
#include "cobro.h"

int menu(void) {
    time_t ahora = time(NULL);
    struct tm *hora_local = localtime(&ahora);
    char texto[16];
    strftime(texto, sizeof(texto), "%H:%M", hora_local);

    printf("\n--- CINE UAA | \033[1;33m%s\033[0m ---\n", texto);
    puts("1. Salas     2. Peliculas");
    puts("3. Dulceria  4. Carrito");
    puts("5. Cobrar    0. Salir");
    return leerEntero("Seleccione una opcion: ", 0, 5);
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
    printf("1. Sala 1 - Avengers: Doomsday: $%d MXN\n", PRECIO_BOLETO);
    printf("2. Sala 2 - Venom III: $%d MXN\n", PRECIO_BOLETO);
    printf("3. Sala 3 - Spider-Man: No Way Home: $%d MXN\n", PRECIO_BOLETO);
    printf("-------------------------\n");
    printf("Seleccione una sala (1-3) o 0 para regresar: ");
    int sala;
    if (scanf("%d", &sala) != 1) {
        return;
    }
    if (sala == 1) {
        printf("Sala 1 seleccionada.\n");
        printf("Asientos disponibles:\n");
        imprimirAsientos(sala1);
        printf("Seleccione un asiento (fila columna) o 0 0 para regresar: ");
        int fila, columna;
        if (scanf("%d %d", &fila, &columna) != 2) {
            puts("Asiento invalido.");
            return;
        }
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
        if (scanf("%d %d", &fila, &columna) != 2) {
            puts("Asiento invalido.");
            return;
        }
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
        if (scanf("%d %d", &fila, &columna) != 2) {
            puts("Asiento invalido.");
            return;
        }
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

static void mostrarPeliculas(void) {
    puts("Peliculas disponibles:");
    puts("1. Sala 1: Avengers: Doomsday");
    puts("2. Sala 2: Venom III");
    puts("3. Sala 3: Spider-Man: No Way Home");
}

int main(void) {
    int cantidades[NUM_PRODUCTOS] = {0};
    int sala1[8][10] = {{0}};
    int sala2[8][10] = {{0}};
    int sala3[8][10] = {{0}};
    for (;;) {
        switch (menu()) {
            case 1:
                mostrarSalas(sala1, sala2, sala3);
                descartarRestoLinea();
                pausar();
                break;
            case 2:
                mostrarPeliculas();
                pausar();
                break;
            case 3:
                mostrarDulceria(cantidades);
                break;
            case 4:
                mostrarBoletosPendientes(sala1, sala2, sala3);
                pausar();
                mostrarCarritoDulceria(cantidades);
                pausar();
                break;
            case 5:
                cobrarCompra(sala1, sala2, sala3, cantidades);
                break;
            case 0:
                puts("Saliendo del programa...");
                return 0;
        }
    }
}
