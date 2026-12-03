#ifndef COBRO_H
#define COBRO_H

#include "dulceria.h"
#include "corte_caja.h"
#include "funciones.h"


void mostrarBoletosPendientes(const Funcion funciones[NUM_FUNCIONES]);
void cobrarCompra(Funcion funciones[NUM_FUNCIONES],
                  int cantidades[NUM_PRODUCTOS], Caja *caja);

#endif
