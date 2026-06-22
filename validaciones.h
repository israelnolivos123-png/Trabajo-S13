#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int validarEdad() {
    int edad;
    int valido = 0;
    
    do {
        printf("Ingrese la edad del cliente: ");
        if (scanf("%d", &edad) != 1) {
            printf("Error: Debe ingresar un numero entero.\n");
            limpiarBuffer();
        } else if (edad < 18 || edad > 100) {
            printf("Error: La edad debe estar entre 18 y 100 anos.\n");
        } else {
            valido = 1;
        }
    } while (!valido);
    
    limpiarBuffer();
    return edad;
}

float validarPresupuesto() {
    float presupuesto;
    int valido = 0;
    
    do {
        printf("Ingrese el presupuesto del cliente ($): ");
        if (scanf("%f", &presupuesto) != 1) {
            printf("Error: Debe ingresar un valor numerico valido.\n");
            limpiarBuffer();
        } else if (presupuesto <= 0) {
            printf("Error: El presupuesto debe ser un monto mayor a 0.\n");
        } else {
            valido = 1;
        }
    } while (!valido);
    
    limpiarBuffer();
    return presupuesto;
}

void leerTexto(char *cadena, int longitud) {
    fgets(cadena, longitud, stdin);
    int i = 0;
    while (cadena[i] != '\0') {
        if (cadena[i] == '\n') {
            cadena[i] = '\0';
            break;
        }
        i++;
    }
}

#endif