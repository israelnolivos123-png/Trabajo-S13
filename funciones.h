#ifndef FUNCIONES_H
#define FUNCIONES_H

typedef struct {
    char marca[30];
    char tipo[20];
    char condicion[15];
    float precio;
    int disponible;
} Vehiculo;

typedef struct {
    char nombre[50];
    int edad;
    char marca_pref[30];
    char tipo_pref[20];
    char cond_pref[15];
    float presupuesto;
} Cliente;

void buscarVehiculosDisponibles(Cliente c);
void registrarVenta(Cliente c, Vehiculo v);

#endif