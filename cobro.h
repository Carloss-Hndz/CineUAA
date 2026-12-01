#ifndef COBRO_H
#define COBRO_H

#include "dulceria.h"

/* Los asientos usan 0 = libre, 1 = reservado y 2 = pagado. */
enum { PRECIO_BOLETO = 80 };

void mostrarBoletosPendientes(int sala1[8][10], int sala2[8][10], int sala3[8][10]);
void cobrarCompra(int sala1[8][10], int sala2[8][10], int sala3[8][10],
                  int cantidades[NUM_PRODUCTOS]);

#endif
