#ifndef FUNCIONES_H
#define FUNCIONES_H

enum { NUM_FUNCIONES = 6, FILAS = 8, COLUMNAS = 10, PRECIO_BOLETO = 80 };
enum { LIBRE, RESERVADO, VENDIDO };

typedef struct {
    const char *pelicula;
    const char *horario;
    int sala;
    int asientos[FILAS][COLUMNAS];
} Funcion;

void inicializarFunciones(Funcion funciones[NUM_FUNCIONES]);
void mostrarFunciones(const Funcion funciones[NUM_FUNCIONES]);
void seleccionarFuncion(Funcion funciones[NUM_FUNCIONES]);
void cancelarReserva(Funcion funciones[NUM_FUNCIONES]);

#endif
