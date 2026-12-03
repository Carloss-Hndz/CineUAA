#include <stdio.h>
#include <time.h>
#include "consola.h"
#include "dulceria.h"
#include "cobro.h"
#include "corte_caja.h"
#include "funciones.h"

int menu(void) {
    time_t ahora = time(NULL);
    struct tm *hora_local = localtime(&ahora);
    char texto[16];
    strftime(texto, sizeof(texto), "%H:%M", hora_local);

    printf("\n--- CINE UAA | \033[1;33m%s\033[0m ---\n", texto);
    puts("1. Salas     2. Peliculas");
    puts("3. Dulceria  4. Carrito");
    puts("5. Cobrar    6. Corte de caja    0. Salir");
    return leerEntero("Seleccione una opcion: ", 0, 6);
}

static void mostrarCarrito(Funcion funciones[NUM_FUNCIONES], int cantidades[NUM_PRODUCTOS]) {
    for (;;) {
        puts("\n--- Carrito ---");
        puts("1. Ver boletos      2. Ver productos");
        puts("3. Cancelar reserva 4. Modificar productos    0. Volver");
        switch (leerEntero("Opcion: ", 0, 4)) {
            case 1:
                mostrarBoletosPendientes(funciones);
                pausar();
                break;
            case 2:
                mostrarCarritoDulceria(cantidades);
                pausar();
                break;
            case 3:
                cancelarReserva(funciones);
                break;
            case 4:
                editarProductos(cantidades);
                break;
            case 0:
                return;
        }
    }
}

int main(void) {
    Caja caja = {0};
    int cantidades[NUM_PRODUCTOS] = {0};
    Funcion funciones[NUM_FUNCIONES];
    inicializarFunciones(funciones);
    for (;;) {
        switch (menu()) {
            case 1:
            case 2:
                seleccionarFuncion(funciones);
                break;
            case 3:
                mostrarDulceria(cantidades);
                break;
            case 4:
                mostrarCarrito(funciones, cantidades);
                break;
            case 5:
                cobrarCompra(funciones, cantidades, &caja);
                break;
            case 6:
                mostrarCorteCaja(&caja);
                break;
            case 0:
                puts("Saliendo del programa...");
                return 0;
        }
    }
}
