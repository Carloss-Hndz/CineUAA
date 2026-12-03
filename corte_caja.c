#include <limits.h>
#include <stdio.h>
#include <time.h>
#include "consola.h"
#include "corte_caja.h"

int registrarVenta(Caja *caja, int boletos, long long productos,
                   long long ingresoBoletos, long long ingresoDulceria) {
    long long acumulado = caja->ingresoBoletos + caja->ingresoDulceria;
    if (ingresoBoletos > LLONG_MAX - acumulado ||
        ingresoDulceria > LLONG_MAX - acumulado - ingresoBoletos ||
        caja->ventas == LLONG_MAX ||
        boletos > LLONG_MAX - caja->boletos ||
        productos > LLONG_MAX - caja->productos) {
        return 0;
    }
    caja->ventas++;
    caja->boletos += boletos;
    caja->productos += productos;
    caja->ingresoBoletos += ingresoBoletos;
    caja->ingresoDulceria += ingresoDulceria;
    return 1;
}

static void imprimirResumen(const Caja *caja) {
    time_t ahora = time(NULL);
    struct tm *fechaLocal = localtime(&ahora);
    char fecha[32] = "Fecha no disponible";
    if (fechaLocal != NULL) {
        strftime(fecha, sizeof(fecha), "%d/%m/%Y %H:%M", fechaLocal);
    }
    puts("\n========== CINE UAA / CORTE DE CAJA ==========");
    printf("%s | Importes en MXN\n", fecha);
    printf("Ventas cobradas: %lld\n", caja->ventas);
    printf("Boletos: %lld | Ingresos: $%lld\n", caja->boletos, caja->ingresoBoletos);
    printf("Productos: %lld | Ingresos: $%lld\n", caja->productos, caja->ingresoDulceria);
    puts("Fondo inicial: $0");
    printf("Efectivo esperado (despues del cambio): $%lld\n",
           caja->ingresoBoletos + caja->ingresoDulceria);
}

void mostrarCorteCaja(Caja *caja) {
    imprimirResumen(caja);
    puts("1. Cerrar corte    0. Volver");
    if (leerEntero("Opcion: ", 0, 1) == 0) {
        return;
    }

    long long contado = leerEnteroLargo("Efectivo contado en pesos enteros: ", 0, LLONG_MAX);
    long long esperado = caja->ingresoBoletos + caja->ingresoDulceria;
    long long diferencia = contado - esperado;
    if (diferencia < 0) {
        printf("Faltante: $%lld MXN\n", -diferencia);
    } else if (diferencia > 0) {
        printf("Sobrante: $%lld MXN\n", diferencia);
    } else {
        puts("Caja cuadrada. Diferencia: $0 MXN");
    }
    puts("El cierre inicia un nuevo corte con fondo de $0.");
    if (leerEntero("Confirmar cierre (1 si, 0 cancelar): ", 0, 1) == 0) {
        puts("Cierre cancelado.");
        pausar();
        return;
    }
    imprimirResumen(caja);
    printf("Efectivo contado: $%lld | Diferencia: $%lld MXN\n", contado, diferencia);
    puts("CORTE CERRADO. Retire el efectivo para iniciar el siguiente corte.");
    *caja = (Caja){0};
    pausar();
}
