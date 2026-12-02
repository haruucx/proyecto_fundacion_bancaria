#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "donaciones.h"
#include "funciones.h"
#include "archivos.h"

/* Retorna 1 si existe, 0 si no existe y -1 si el archivo tiene errores.
   Si existe, copia en nombre el nombre o la razon social */
int buscarDonante(char tipo[], char documento[], char nombre[]) {
    struct Persona p[MAX];
    struct Empresa e[MAX];
    int i, n;

    if (iguales(tipo, "P")) {
        n = cargarPersonas(p);

        for (i = 0; i < n; i++) {
            if (iguales(p[i].cedula, documento)) {
                strcpy(nombre, p[i].nombre);
                return 1;
            }
        }
    } else {
        n = cargarEmpresas(e);

        for (i = 0; i < n; i++) {
            if (iguales(e[i].nit, documento)) {
                strcpy(nombre, e[i].razonSocial);
                return 1;
            }
        }
    }

    if (n == -1) {
        return -1;
    }

    return 0;
}

void registrarDonacion() {
    struct Donacion v[MAX];
    struct Donacion d;
    char valor[13];
    char nombre[60];
    int i, n, op, existe, mayor;

    avisoCancelar();

    n = cargarDonaciones(v);

    if (n == -1) {
        printf("Error en donaciones.txt\n");
        return;
    }

    if (n == MAX) {
        printf("No hay espacio para mas donaciones.\n");
        return;
    }

    /* Como las donaciones no se eliminan, el consecutivo no se repite */
    mayor = 0;

    for (i = 0; i < n; i++) {
        if (atoi(v[i].codigo + 3) > mayor) {
            mayor = atoi(v[i].codigo + 3);
        }
    }

    if (mayor >= 999) {
        printf("Se alcanzo el maximo de codigos de donacion (DON999).\n");
        return;
    }

    snprintf(d.codigo, 15, "DON%03d", mayor + 1);

    printf("\nCodigo de la donacion: %s\n", d.codigo);

    printf("\nTipo de donante\n1. Persona\n2. Empresa\n0. Cancelar\n");
    op = leerOpcion();

    if (op == 0) {
        return;
    }

    if (op != 1 && op != 2) {
        printf("Opcion no valida.\n");
        return;
    }

    if (op == 1) {
        strcpy(d.tipo, "P");
        if (!leerNumero("Ingrese la cedula: ", d.documento, 20)) {
            return;
        }
    } else {
        strcpy(d.tipo, "E");
        if (!leerNumero("Ingrese el NIT: ", d.documento, 20)) {
            return;
        }
    }

    existe = buscarDonante(d.tipo, d.documento, nombre);

    if (existe != 1) {
        if (existe == -1) {
            printf("El archivo de donantes tiene errores.\n");
        } else {
            printf("El donante no esta registrado.\n");
        }
        return;
    }

    if (!leerFecha("Ingrese la fecha (AAAA-MM-DD): ", d.fecha)) {
        return;
    }

    if (!leerValor("Ingrese el valor (sin puntos ni comas): ", valor, 13, &d.valor)) {
        return;
    }

    if (!leerTexto("Ingrese el concepto: ", d.concepto, 100)) {
        return;
    }

    agregarDonacion(d);
}

/* La consulta publica no muestra cedulas ni nombres de donantes */
void desglosarDonaciones(int publico) {
    struct Donacion v[MAX];
    char nombre[60];
    long long total = 0;
    int i, n;

    n = cargarDonaciones(v);

    if (n == -1) {
        printf("Error en donaciones.txt\n");
        return;
    }

    if (n == 0) {
        printf("No hay donaciones registradas.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        printf("\nCodigo: %s\n", v[i].codigo);
        printf("Fecha: %s\n", v[i].fecha);

        if (iguales(v[i].tipo, "P")) {
            printf("Tipo de donante: Persona\n");

            if (publico == 0) {
                printf("Cedula: %s\n", v[i].documento);
            }
        } else {
            printf("Tipo de donante: Empresa\n");
            printf("NIT: %s\n", v[i].documento);
        }

        if (publico == 0) {
            if (buscarDonante(v[i].tipo, v[i].documento, nombre) != 1) {
                strcpy(nombre, "No disponible");
            }

            if (iguales(v[i].tipo, "P")) {
                printf("Nombre: %s\n", nombre);
            } else {
                printf("Razon social: %s\n", nombre);
            }
        }

        printf("Valor: $%lld\n", v[i].valor);
        printf("Concepto: %s\n", v[i].concepto);
        total = total + v[i].valor;
    }

    printf("\nCantidad de donaciones: %d\n", n);
    printf("Total de donaciones: $%lld\n", total);
}
