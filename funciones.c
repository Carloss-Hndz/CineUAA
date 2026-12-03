#include <stdio.h>
#include "consola.h"
#include "funciones.h"

void inicializarFunciones(Funcion funciones[NUM_FUNCIONES]) {
    const char *peliculas[] = {"Avengers: Doomsday", "Venom III", "Spider-Man: No Way Home"};
    const char *horarios[] = {"16:00", "20:00"};
    for (int i = 0; i < NUM_FUNCIONES; i++) {
        funciones[i] = (Funcion){peliculas[i / 2], horarios[i % 2], i / 2 + 1, {{0}}};
    }
}

void mostrarFunciones(const Funcion funciones[NUM_FUNCIONES]) {
    puts("\n--- Peliculas y funciones ---");
    for (int i = 0; i < NUM_FUNCIONES; i++) {
        int libres = 0;
        for (int fila = 0; fila < FILAS; fila++) {
            for (int columna = 0; columna < COLUMNAS; columna++) {
                if (funciones[i].asientos[fila][columna] == LIBRE) {
                    libres++;
                }
            }
        }
        printf("%d. %-23s | Sala %d | %s | Libres: %d\n",
               i + 1, funciones[i].pelicula, funciones[i].sala, funciones[i].horario, libres);
    }
    printf("Precio por boleto: $%d MXN\n", PRECIO_BOLETO);
}

static int imprimirAsientos(const Funcion *funcion) {
    const char *simbolos[] = {"\033[1;32mL\033[0m", "\033[1;33mR\033[0m", "\033[1;31mV\033[0m"};
    int libres = 0;
    printf("\n%s | Sala %d | %s\n", funcion->pelicula, funcion->sala, funcion->horario);
    puts("L = libre (verde) | R = reservado (amarillo) | V = vendido (rojo)");
    puts("        1 2 3 4 5 6 7 8 9 10");
    for (int fila = 0; fila < FILAS; fila++) {
        printf("Fila %d  ", fila + 1);
        for (int columna = 0; columna < COLUMNAS; columna++) {
            int estado = funcion->asientos[fila][columna];
            printf("%s ", simbolos[estado]);
            if (estado == LIBRE) {
                libres++;
            }
        }
        putchar('\n');
    }
    return libres;
}

void seleccionarFuncion(Funcion funciones[NUM_FUNCIONES]) {
    mostrarFunciones(funciones);
    int opcion = leerEntero("Funcion (0 para volver): ", 0, NUM_FUNCIONES);
    if (opcion == 0) {
        return;
    }
    Funcion *funcion = &funciones[opcion - 1];
    int libres = imprimirAsientos(funcion);
    if (libres == 0) {
        puts("Funcion llena.");
        pausar();
        return;
    }
    int cantidad = leerEntero("Cuantos boletos desea (0 para volver): ", 0, libres);
    if (cantidad == 0) {
        return;
    }
    int agregados = 0;
    while (agregados < cantidad) {
        printf("\nBoleto %d de %d\n", agregados + 1, cantidad);
        int fila = leerEntero("Fila (1-8, 0 para terminar): ", 0, FILAS);
        if (fila == 0) {
            break;
        }
        int columna = leerEntero("Asiento (1-10, 0 para elegir otra fila): ", 0, COLUMNAS);
        if (columna == 0) {
            if (feof(stdin)) {
                break;
            }
            continue;
        }
        int *estado = &funcion->asientos[fila - 1][columna - 1];
        if (*estado != LIBRE) {
            puts("Asiento reservado o vendido. Elija otro para este boleto.");
            continue;
        }
        *estado = RESERVADO;
        agregados++;
        printf("Reservado: sala %d | %s | Fila %d | Asiento %d\n",
               funcion->sala, funcion->horario, fila, columna);
    }
    printf("Agregados al carrito: %d boletos | Importe: $%d MXN\n",
           agregados, agregados * PRECIO_BOLETO);
    pausar();
}

void cancelarReserva(Funcion funciones[NUM_FUNCIONES]) {
    mostrarFunciones(funciones);
    int opcion = leerEntero("Funcion de la reserva (0 para volver): ", 0, NUM_FUNCIONES);
    if (opcion == 0) {
        return;
    }
    Funcion *funcion = &funciones[opcion - 1];
    imprimirAsientos(funcion);
    int fila = leerEntero("Fila de la reserva (0 cancela): ", 0, FILAS);
    if (fila == 0) {
        return;
    }
    int columna = leerEntero("Asiento de la reserva (0 cancela): ", 0, COLUMNAS);
    if (columna == 0) {
        return;
    }
    int *estado = &funcion->asientos[fila - 1][columna - 1];
    if (*estado == RESERVADO) {
        *estado = LIBRE;
        puts("Reserva cancelada. Asiento disponible y boleto retirado del carrito.");
    } else if (*estado == VENDIDO) {
        puts("Este asiento ya fue vendido. La cancelacion aplica a reservas pendientes.");
    } else {
        puts("El asiento esta libre.");
    }
    pausar();
}
