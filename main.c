#include "validaciones.h"
#include "funciones.h"
#include <stdio.h>
#include <string.h>

int main() {
    int opcion;
    Cliente clienteActual;
    int clienteRegistrado = 0;

    do {
        printf("\n=============================================\n");
        printf("  SISTEMA DE GESTION DE INVENTARIO Y CLIENTES\n");
        printf("         CONCESIONARIA RUEDAS DE ORO\n");
        printf("=============================================\n");
        printf("1. Registrar Requerimientos del Cliente\n");
        printf("2. Buscar Vehiculos Disponibles (Filtros)\n");
        printf("3. Registrar Venta de Vehiculo\n");
        printf("4. Salir del Sistema\n");
        printf("=============================================\n");
        printf("Seleccione una opcion: ");
        
        if (scanf("%d", &opcion) != 1) {
            printf("Error: Opcion no valida.\n");
            limpiarBuffer();
            opcion = 0;
            continue;
        }
        limpiarBuffer();

        switch (opcion) {
            case 1:
                printf("\n--- REGISTRO DE CLIENTE ---\n");
                printf("Ingrese el nombre del cliente: ");
                leerTexto(clienteActual.nombre, 50);
                clienteActual.edad = validarEdad();
                clienteActual.presupuesto = validarPresupuesto();
                printf("Ingrese marca de preferencia: ");
                leerTexto(clienteActual.marca_pref, 30);
                printf("Ingrese tipo de vehiculo (camioneta/sedan): ");
                leerTexto(clienteActual.tipo_pref, 20);
                printf("Ingrese condicion (nuevo/usado): ");
                leerTexto(clienteActual.cond_pref, 15);
                
                clienteRegistrado = 1;
                printf("\n>> Requerimientos guardados temporalmente en el sistema.\n");
                break;

            case 2:
                if (!clienteRegistrado) {
                    printf("\n[!] Primero debe registrar un cliente (Opcion 1).\n");
                } else {
                    buscarVehiculosDisponibles(clienteActual);
                }
                break;

            case 3:
                if (!clienteRegistrado) {
                    printf("\n[!] Primero debe registrar las preferencias de un cliente (Opcion 1).\n");
                } else {
                    Vehiculo vehiculoSeleccionado;
                    printf("\n--- REGISTRAR COMPRA FINAL ---\n");
                    printf("Confirmar marca del vehiculo a comprar: ");
                    leerTexto(vehiculoSeleccionado.marca, 30);
                    printf("Confirmar tipo de vehiculo: ");
                    leerTexto(vehiculoSeleccionado.tipo, 20);
                    strcpy(vehiculoSeleccionado.condicion, clienteActual.cond_pref);
                    
                    printf("Ingrese el precio pactado de la venta ($): ");
                    while (scanf("%f", &vehiculoSeleccionado.precio) != 1 || vehiculoSeleccionado.precio > clienteActual.presupuesto) {
                        printf("Error: Precio invalido o supera el presupuesto del cliente ($%.2f): ", clienteActual.presupuesto);
                        limpiarBuffer();
                    }
                    limpiarBuffer();
                    vehiculoSeleccionado.disponible = 1;

                    registrarVenta(clienteActual, vehiculoSeleccionado);
                }
                break;

            case 4:
                printf("\nCerrando sesion en el SGIC. ¡Hasta luego!\n");
                break;

            default:
                printf("\n[!] Opcion invalida. Intente de nuevo.\n");
                break;
        }
    } while (opcion != 4);

    return 0;
}