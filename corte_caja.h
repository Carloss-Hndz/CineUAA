#ifndef CORTE_CAJA_H
#define CORTE_CAJA_H

typedef struct {
    long long ventas;
    long long boletos;
    long long productos;
    long long ingresoBoletos;
    long long ingresoDulceria;
} Caja;

int registrarVenta(Caja *caja, int boletos, long long productos,
                   long long ingresoBoletos, long long ingresoDulceria);
void mostrarCorteCaja(Caja *caja);

#endif
