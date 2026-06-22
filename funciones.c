#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funciones.h"

void buscarVehiculosDisponibles(Cliente c) {
    FILE *archivo = fopen("datos/vehiculos.txt", "r");
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo de inventario en 'datos/vehiculos.txt'.\n");
        return;
    }

    Vehiculo v;
    char linea[150];
    int encontrados = 0;

    printf("\n=== VEHICULOS ENCONTRADOS PARA %s (Presupuesto: $%.2f) ===\n", c.nombre, c.presupuesto);
    printf("%-15s %-15s %-12s %-10s\n", "Marca", "Tipo", "Condicion", "Precio");
    printf("---------------------------------------------------------\n");

    while (fgets(linea, sizeof(linea), archivo)) {
        sscanf(linea, "%[^|]|%[^|]|%[^|]|%f|%d\n", v.marca, v.tipo, v.condicion, &v.precio, &v.disponible);
        
        if (strcasecmp(v.marca, c.marca_pref) == 0 &&
            strcasecmp(v.tipo, c.tipo_pref) == 0 &&
            strcasecmp(v.condicion, c.cond_pref) == 0 &&
            v.disponible == 1 &&
            v.precio <= c.presupuesto) {
            
            printf("%-15s %-15s %-12s $%-10.2f\n", v.marca, v.tipo, v.condicion, v.precio);
            encontrados++;
        }
    }
    
    if (encontrados == 0) {
        printf("No se encontraron vehiculos que se ajusten a las preferencias y presupuesto.\n");
    }
    
    fclose(archivo);
}

void registrarVenta(Cliente c, Vehiculo v) {
    FILE *archivoVentas = fopen("datos/ventas.txt", "a");
    if (archivoVentas == NULL) {
        printf("Error: No se pudo abrir el archivo de ventas en 'datos/ventas.txt'.\n");
        return;
    }

    fprintf(archivoVentas, "%s|%d|%s|%s|%.2f\n", c.nombre, c.edad, v.marca, v.tipo, v.precio);
    fclose(archivoVentas);
    
    printf("\n>> ¡Venta registrada con exito!\n");
}