#include <limits.h>
#include <stdio.h>
#include <time.h>
#include "cobro.h"
#include "consola.h"

static int contarBoletos(const Funcion funciones[NUM_FUNCIONES]) {
    int boletos = 0;
    for (int funcion = 0; funcion < NUM_FUNCIONES; funcion++) {
        for (int fila = 0; fila < FILAS; fila++) {
            for (int columna = 0; columna < COLUMNAS; columna++) {
                if (funciones[funcion].asientos[fila][columna] == RESERVADO) {
                    boletos++;
                }
            }
        }
    }
    return boletos;
}

static void imprimirAsientosPendientes(const Funcion funciones[NUM_FUNCIONES]) {
    int renglones = 0;
    for (int funcion = 0; funcion < NUM_FUNCIONES; funcion++) {
        for (int fila = 0; fila < FILAS; fila++) {
            for (int columna = 0; columna < COLUMNAS; columna++) {
                if (funciones[funcion].asientos[fila][columna] == RESERVADO) {
                    if (renglones == 4) {
                        pausar();
                        renglones = 0;
                    }
                    printf("%s | %s\n", funciones[funcion].pelicula, funciones[funcion].horario);
                    printf("Sala %d | Fila %d | Asiento %d | $%d MXN\n",
                           funciones[funcion].sala, fila + 1, columna + 1, PRECIO_BOLETO);
                    renglones++;
                }
            }
        }
    }
}

void mostrarBoletosPendientes(const Funcion funciones[NUM_FUNCIONES]) {

    int boletos = contarBoletos(funciones);
    puts("\n--- Boletos pendientes de pago ---");
    imprimirAsientosPendientes(funciones);
    printf("Boletos: %d | Subtotal: $%d MXN\n", boletos, boletos * PRECIO_BOLETO);
}

void cobrarCompra(Funcion funciones[NUM_FUNCIONES],
                  int cantidades[NUM_PRODUCTOS], Caja *caja) {

    int boletos = contarBoletos(funciones);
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

    long long productos = 0;
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        productos += cantidades[i];
    }
    if (!registrarVenta(caja, boletos, productos, subtotalBoletos, subtotalDulceria)) {
        puts("La caja alcanzo su limite. Cierre el corte y vuelva a cobrar.");
        puts("Pago sin registrar. Devuelva el efectivo recibido.");
        pausar();
        return;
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
        imprimirAsientosPendientes(funciones);
        printf("Total de boletos: $%lld MXN\n", subtotalBoletos);
        pausar();
    }
    if (subtotalDulceria > 0) {
        puts("\n========== CINE UAA / TICKET DE DULCERIA ==========");
        printf("%s | PAGADO\n", fecha);
        imprimirDetalleDulceria(cantidades);
        pausar();
    }

    for (int funcion = 0; funcion < NUM_FUNCIONES; funcion++) {
        for (int fila = 0; fila < FILAS; fila++) {
            for (int columna = 0; columna < COLUMNAS; columna++) {
                if (funciones[funcion].asientos[fila][columna] == RESERVADO) {
                    funciones[funcion].asientos[fila][columna] = VENDIDO;
                }
            }
        }
    }
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        cantidades[i] = 0;
    }
}
