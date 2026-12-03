#include <limits.h>
#include <stdio.h>
#include "consola.h"
#include "dulceria.h"

typedef struct {
    const char *nombre;
    int precio;
} Producto;

/* Precios de ejemplo en pesos mexicanos. */
static const Producto catalogo[NUM_PRODUCTOS] = {
    {"Palomitas", 50},
    {"Refresco", 35},
    {"Nachos", 45},
    {"Chocolate", 25},
    {"Palomitas caramelo", 65},
    {"Agua natural", 20},
    {"Hot dog", 45},
    {"Gomitas", 30},
    {"Helado", 35},
    {"Cafe", 30},
    {"Combo palomitas+refresco", 75},
    {"Combo nachos+refresco", 70}
};

void mostrarDulceria(int cantidades[NUM_PRODUCTOS]) {
    for (;;) {
        puts("\n---------------- DULCERIA / MXN ----------------");
        for (int i = 0; i < NUM_PRODUCTOS; i += 2) {
            printf("%2d. %-23s $%2d | %2d. %-23s $%2d\n",
                   i + 1, catalogo[i].nombre, catalogo[i].precio,
                   i + 2, catalogo[i + 1].nombre, catalogo[i + 1].precio);
        }
        puts("0. Volver al menu");
        int opcion = leerEntero("Producto: ", 0, NUM_PRODUCTOS);
        if (opcion == 0) {
            return;
        }

        int indice = opcion - 1;
        printf("%s - $%d MXN\n", catalogo[indice].nombre, catalogo[indice].precio);
        int cantidad = leerEntero("Cantidad (0 cancela): ", 0, INT_MAX - cantidades[indice]);
        if (cantidad > 0) {
            cantidades[indice] += cantidad;
            printf("Agregado: %d x %s. Importe: $%lld MXN\n",
                   cantidad, catalogo[indice].nombre,
                   (long long)cantidad * catalogo[indice].precio);
            pausar();
        }
    }
}

void mostrarCarritoDulceria(const int cantidades[NUM_PRODUCTOS]) {
    puts("\n--- Carrito de dulceria / MXN ---");
    imprimirDetalleDulceria(cantidades);
}

void editarProductos(int cantidades[NUM_PRODUCTOS]) {
    if (calcularTotalDulceria(cantidades) == 0) {
        puts("El carrito de dulceria esta vacio.");
        pausar();
        return;
    }
    puts("\n--- Modificar productos del carrito ---");
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        if (cantidades[i] > 0) {
            printf("%d. %s | Cantidad: %d\n", i + 1, catalogo[i].nombre, cantidades[i]);
        }
    }
    int opcion = leerEntero("Producto (0 para volver): ", 0, NUM_PRODUCTOS);
    if (opcion == 0) {
        return;
    }
    int indice = opcion - 1;
    if (cantidades[indice] == 0) {
        puts("Ese producto no esta en el carrito.");
        pausar();
        return;
    }
    int cantidad = leerEntero("Nueva cantidad (0 elimina, -1 cancela): ", -1, INT_MAX);
    if (cantidad == -1 || feof(stdin)) {
        return;
    }
    cantidades[indice] = cantidad;
    printf("%s | Nueva cantidad: %d | Total dulceria: $%lld MXN\n",
           catalogo[indice].nombre, cantidad, calcularTotalDulceria(cantidades));
    pausar();
}

long long calcularTotalDulceria(const int cantidades[NUM_PRODUCTOS]) {
    long long total = 0;
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        total += (long long)cantidades[i] * catalogo[i].precio;
    }
    return total;
}

void imprimirDetalleDulceria(const int cantidades[NUM_PRODUCTOS]) {
    long long total = 0;
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        if (cantidades[i] > 0) {
            long long importe = (long long)cantidades[i] * catalogo[i].precio;
            printf("%-23s %d x $%d = $%lld\n",
                   catalogo[i].nombre, cantidades[i], catalogo[i].precio, importe);
            total += importe;
        }
    }
    if (total == 0) {
        puts("El carrito de dulceria esta vacio.");
    }
    printf("Total de dulceria: $%lld MXN\n", total);
}
    
