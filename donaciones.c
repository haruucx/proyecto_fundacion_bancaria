#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "donaciones.h"
#include "funciones.h"
#include "archivos.h"

static int buscarDepartamentoDonacion(char codigo[], char departamento[]) {
    char codDonacion[15], nit[20];
    struct Entidad entidades[MAX];
    struct Municipio municipios[MAX];
    int i, n, m;
    FILE *archivo = fopen("donaciones_entidades.txt", "r");

    if (archivo == NULL) return 0;

    while (fscanf(archivo, "%14s", codDonacion) == 1 &&
           fscanf(archivo, "%19s", nit) == 1) {
        if (iguales(codDonacion, codigo)) {
            fclose(archivo);
            n = cargarEntidades(entidades);
            m = cargarMunicipios(municipios);
            if (n <= 0 || m <= 0) return 0;

            for (i = 0; i < n; i++) {
                if (iguales(entidades[i].nit, nit)) {
                    int j;
                    for (j = 0; j < m; j++) {
                        if (iguales(municipios[j].codigo, entidades[i].municipio)) {
                            strcpy(departamento, municipios[j].departamento);
                            return 1;
                        }
                    }
                }
            }
            return 0;
        }
    }

    fclose(archivo);
    return 0;
}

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
    struct Entidad entidades[MAX];
    int i, n, op, existe, mayor, cantidadEntidades;

    avisoCancelar();

    n = cargarDonaciones(v);

    if (n == -1) {
        printf("Error en donaciones.txt
");
        return;
    }

    if (n == MAX) {
        printf("No hay espacio para mas donaciones.
");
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
        printf("Se alcanzo el maximo de codigos de donacion (DON999).
");
        return;
    }

    snprintf(d.codigo, 15, "DON%03d", mayor + 1);

    printf("
Codigo de la donacion: %s
", d.codigo);

    printf("
Tipo de donante
1. Persona
2. Empresa
0. Cancelar
");
    op = leerOpcion();

    if (op == 0) {
        return;
    }

    if (op != 1 && op != 2) {
        printf("Opcion no valida.
");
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
            printf("El archivo de donantes tiene errores.
");
        } else {
            printf("El donante no esta registrado.
");
        }
        return;
    }

    cantidadEntidades = cargarEntidades(entidades);
    if (cantidadEntidades <= 0) {
        printf("No hay entidades beneficiarias registradas.\
");
        return;
    }

    printf("\
Entidades beneficiarias\
");
    for (i = 0; i < cantidadEntidades; i++) {
        printf("%s - %s\
", entidades[i].nit, entidades[i].nombre);
    }

    if (!leerNumero("Ingrese el NIT de la entidad beneficiaria: ", d.nitEntidad, 20)) {
        return;
    }

    existe = 0;
    for (i = 0; i < cantidadEntidades; i++) {
        if (iguales(entidades[i].nit, d.nitEntidad)) existe = 1;
    }
    if (!existe) {
        printf("La entidad beneficiaria no esta registrada.\
");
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
        printf("Error en donaciones.txt
");
        return;
    }

    if (n == 0) {
        printf("No hay donaciones registradas.
");
        return;
    }

    for (i = 0; i < n; i++) {
        printf("
Codigo: %s
", v[i].codigo);
        printf("Fecha: %s
", v[i].fecha);

        if (iguales(v[i].tipo, "P")) {
            printf("Tipo de donante: Persona
");

            if (publico == 0) {
                printf("Cedula: %s
", v[i].documento);
            }
        } else {
            printf("Tipo de donante: Empresa
");
            printf("NIT: %s
", v[i].documento);
        }

        if (publico == 0) {
            if (buscarDonante(v[i].tipo, v[i].documento, nombre) != 1) {
                strcpy(nombre, "No disponible");
            }

            if (iguales(v[i].tipo, "P")) {
                printf("Nombre: %s
", nombre);
            } else {
                printf("Razon social: %s
", nombre);
            }
        }

        printf("Valor: $%lld
", v[i].valor);
        printf("Concepto: %s
", v[i].concepto);
        total = total + v[i].valor;
    }

    printf("
Cantidad de donaciones: %d
", n);
    printf("Total de donaciones: $%lld
", total);
}


void porcentajeApoyosDepartamentos() {
    struct Donacion donaciones[MAX];
    struct Departamento departamentos[MAX];
    long long totales[MAX] = {0};
    char codigoDepartamento[10];
    long long total = 0;
    int n, nd, i, j, barras, asignadas = 0;

    n = cargarDonaciones(donaciones);
    nd = cargarDepartamentos(departamentos);

    if (n <= 0 || nd <= 0) {
        printf("No hay donaciones o departamentos para generar el informe.\\\
");
        return;
    }

    for (i = 0; i < n; i++) {
        if (buscarDepartamentoDonacion(donaciones[i].codigo, codigoDepartamento)) {
            for (j = 0; j < nd; j++) {
                if (iguales(departamentos[j].codigo, codigoDepartamento)) {
                    totales[j] += donaciones[i].valor;
                    total += donaciones[i].valor;
                    asignadas++;
                    break;
                }
            }
        }
    }

    if (total == 0) {
        printf("No hay apoyos asociados a entidades beneficiarias.\\\
");
        return;
    }

    printf("\\\
PORCENTAJE DE APOYOS POR DEPARTAMENTO\\\
");
    printf("Cada barra representa la participacion sobre el total asignado.\\\
\\\
");

    for (i = 0; i < nd; i++) {
        if (totales[i] > 0) {
            double porcentaje = (double)totales[i] * 100.0 / (double)total;
            barras = (int)(porcentaje / 2.0 + 0.5);
            printf("%-20s %6.2f%% ", departamentos[i].nombre, porcentaje);
            for (j = 0; j < barras; j++) printf("#");
            printf("\\\
");
        }
    }

    printf("\\\
Total de apoyos asignados: $%lld\\\
", total);
    printf("Donaciones con entidad beneficiaria: %d de %d\\\
", asignadas, n);
}
