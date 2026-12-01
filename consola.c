#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "consola.h"

void pausar(void) {
    if (!feof(stdin)) {
        printf("\nPresione Enter para continuar...");
        fflush(stdout);
        descartarRestoLinea();
    }
}

void descartarRestoLinea(void) {
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

/* Devuelve 0 al cerrar la entrada, igual que la opcion de regresar. */
int leerEntero(const char *mensaje, int minimo, int maximo) {
    char linea[80];

    for (;;) {
        printf("%s", mensaje);
        fflush(stdout);
        if (fgets(linea, sizeof(linea), stdin) == NULL) {
            return 0;
        }
        if (strchr(linea, '\n') == NULL && !feof(stdin)) {
            descartarRestoLinea();
        } else {
            char *fin;
            errno = 0;
            long numero = strtol(linea, &fin, 10);
            if (fin != linea && errno != ERANGE) {
                while (isspace((unsigned char)*fin)) {
                    fin++;
                }
                if (*fin == '\0' && numero >= minimo && numero <= maximo) {
                    return (int)numero;
                }
            }
        }
        printf("Ingrese un entero entre %d y %d.\n", minimo, maximo);
    }
}

