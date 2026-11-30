#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "donaciones.h"
#include "funciones.h"
#include "archivos.h"

/* Retorna 1 si existe, 0 si no existe y -1 si el archivo tiene errores */
int existeDonante(char tipo[], char documento[]) {
    struct Persona p[MAX];
    struct Empresa e[MAX];
    int i, n;

    if (iguales(tipo, "P")) {
        n = cargarPersonas(p);

        for (i = 0; i < n; i++) {
            if (iguales(p[i].cedula, documento)) {
                return 1;
            }
        }
    } else {
        n = cargarEmpresas(e);

        for (i = 0; i < n; i++) {
            if (iguales(e[i].nit, documento)) {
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
    int n, op, existe;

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
    snprintf(d.codigo, 15, "DON%03d", n + 1);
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

    existe = existeDonante(d.tipo, d.documento);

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

    do {
        if (!leerNumero("Ingrese el valor (sin puntos ni comas): ", valor, 13)) {
            return;
        }

        d.valor = atoll(valor);

        if (d.valor <= 0) {
            printf("El valor debe ser mayor que cero.\n");
        }
    } while (d.valor <= 0);

    if (!leer("Ingrese el concepto: ", d.concepto, 100)) {
        return;
    }

    agregarDonacion(d);
}

/* En la consulta publica no se muestra la cedula de las personas */
void desglosarDonaciones(int publico) {
    struct Donacion v[MAX];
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

        printf("Valor: $%lld\n", v[i].valor);
        printf("Concepto: %s\n", v[i].concepto);
        total = total + v[i].valor;
    }

    printf("\nTotal de donaciones: $%lld\n", total);
}
