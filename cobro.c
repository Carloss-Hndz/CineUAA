#include <limits.h>
#include <stdio.h>
#include <time.h>
#include "cobro.h"
#include "consola.h"

static int contarBoletos(int (*salas[3])[10]) {
    int boletos = 0;
    for (int sala = 0; sala < 3; sala++) {
        for (int fila = 0; fila < 8; fila++) {
            for (int columna = 0; columna < 10; columna++) {
                if (salas[sala][fila][columna] == 1) {
                    boletos++;
                }
            }
        }
    }
    return boletos;
}

static void imprimirAsientosPendientes(int (*salas[3])[10]) {
    int renglones = 0;
    for (int sala = 0; sala < 3; sala++) {
        for (int fila = 0; fila < 8; fila++) {
            for (int columna = 0; columna < 10; columna++) {
                if (salas[sala][fila][columna] == 1) {
                    if (renglones == 8) {
                        pausar();
                        renglones = 0;
                    }
                    printf("Sala %d | Fila %d | Asiento %d | $%d MXN\n",
                           sala + 1, fila + 1, columna + 1, PRECIO_BOLETO);
                    renglones++;
                }
            }
        }
    }
}

void mostrarBoletosPendientes(int sala1[8][10], int sala2[8][10], int sala3[8][10]) {
    int (*salas[3])[10] = {sala1, sala2, sala3};
    int boletos = contarBoletos(salas);
    puts("\n--- Boletos pendientes de pago ---");
    imprimirAsientosPendientes(salas);
    printf("Boletos: %d | Subtotal: $%d MXN\n", boletos, boletos * PRECIO_BOLETO);
}

void cobrarCompra(int sala1[8][10], int sala2[8][10], int sala3[8][10],
                  int cantidades[NUM_PRODUCTOS]) {
    int (*salas[3])[10] = {sala1, sala2, sala3};
    int boletos = contarBoletos(salas);
    long long subtotalBoletos = (long long)boletos * PRECIO_BOLETO;
    long long subtotalDulceria = calcularTotalDulceria(cantidades);
    long long total = subtotalBoletos + subtotalDulceria;
    if (total == 0) {
        puts("No hay compras pendientes de pago.");
        pausar();
        return;
    }

    puts("\n--- Cobro en efectivo / MXN ---");
    printf("Boletos: %d | Subtotal: $%lld\n", boletos, subtotalBoletos);
    printf("Dulceria: $%lld\nTOTAL A PAGAR: $%lld MXN\n", subtotalDulceria, total);
    long long recibido;
    for (;;) {
        recibido = leerEnteroLargo("Efectivo recibido en pesos enteros (0 cancela): ",
                                  0, LLONG_MAX);
        if (recibido == 0) {
            puts("Cobro cancelado. La compra sigue pendiente.");
            pausar();
            return;
        }
        if (recibido >= total) {
            break;
        }
        printf("Efectivo insuficiente. Faltan $%lld MXN. Ingrese el monto completo.\n",
               total - recibido);
    }

    time_t ahora = time(NULL);
    struct tm *fechaLocal = localtime(&ahora);
    char fecha[32] = "Fecha no disponible";
    if (fechaLocal != NULL) {
        strftime(fecha, sizeof(fecha), "%d/%m/%Y %H:%M", fechaLocal);
    }
    printf("Pago registrado: $%lld | Recibido: $%lld | Cambio: $%lld MXN\n",
           total, recibido, recibido - total);
    pausar();

    if (boletos > 0) {
        puts("\n========== CINE UAA / TICKET DE BOLETOS ==========");
        printf("%s | PAGADO\n", fecha);
        imprimirAsientosPendientes(salas);
        printf("Total de boletos: $%lld MXN\n", subtotalBoletos);
        pausar();
    }
    if (subtotalDulceria > 0) {
        puts("\n========== CINE UAA / TICKET DE DULCERIA ==========");
        printf("%s | PAGADO\n", fecha);
        imprimirDetalleDulceria(cantidades);
        pausar();
    }

    for (int sala = 0; sala < 3; sala++) {
        for (int fila = 0; fila < 8; fila++) {
            for (int columna = 0; columna < 10; columna++) {
                if (salas[sala][fila][columna] == 1) {
                    salas[sala][fila][columna] = 2;
                }
            }
        }
    }
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        cantidades[i] = 0;
    }
}
