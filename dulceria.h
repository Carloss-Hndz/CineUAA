#ifndef DULCERIA_H
#define DULCERIA_H

enum { NUM_PRODUCTOS = 12 };

void mostrarDulceria(int cantidades[NUM_PRODUCTOS]);
void editarProductos(int cantidades[NUM_PRODUCTOS]);
void mostrarCarritoDulceria(const int cantidades[NUM_PRODUCTOS]);
long long calcularTotalDulceria(const int cantidades[NUM_PRODUCTOS]);
void imprimirDetalleDulceria(const int cantidades[NUM_PRODUCTOS]);

#endif
