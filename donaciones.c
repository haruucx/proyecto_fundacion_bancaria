#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "donaciones.h"
#include "funciones.h"
#include "archivos.h"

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

    if (n == -1) return -1;
    return 0;
}

void registrarDonacion() {
    tituloSeccion("REGISTRAR DONACION");
    struct Donacion v[MAX], d;
    struct Entidad entidades[MAX];
    char valor[13], nombre[60];
    int i, n, op, existe, mayor, cantidadEntidades;

    avisoCancelar();
    n = cargarDonaciones(v);

    if (n == -1) {
        mensajeError("Error en donaciones.txt\n");
        return;
    }

    if (n == MAX) {
        mensajeAviso("No hay espacio para mas donaciones.\n");
        return;
    }

    mayor = 0;
    for (i = 0; i < n; i++) {
        if (atoi(v[i].codigo + 3) > mayor) mayor = atoi(v[i].codigo + 3);
    }

    if (mayor >= 999) {
        mensajeAviso("Se alcanzo el maximo de codigos de donacion (DON999).\n");
        return;
    }

    snprintf(d.codigo, 15, "DON%03d", mayor + 1);
    mensajeInfo("\nCodigo de la donacion: %s\n", d.codigo);
    tituloSeccion("TIPO DE DONANTE");
    opcionMenu("1", "Persona");
    opcionMenu("2", "Empresa");
    opcionMenu("0", "Cancelar");
    op = leerOpcion();

    if (op == 0) return;
    if (op != 1 && op != 2) {
        mensajeError("Opcion no valida.\n");
        return;
    }

    if (op == 1) {
        strcpy(d.tipo, "P");
        if (!leerNumero("Ingrese la cedula: ", d.documento, 20)) return;
    } else {
        strcpy(d.tipo, "E");
        if (!leerNumero("Ingrese el NIT: ", d.documento, 20)) return;
    }

    existe = buscarDonante(d.tipo, d.documento, nombre);
    if (existe != 1) {
        if (existe == -1) mensajeError("El archivo de donantes tiene errores.\n");
        else mensajeError("El donante no esta registrado.\n");
        return;
    }

    cantidadEntidades = cargarEntidades(entidades);
    if (cantidadEntidades <= 0) {
        mensajeAviso("No hay entidades beneficiarias registradas.\n");
        return;
    }

    mensajeInfo("\nEntidades beneficiarias\n");
    for (i = 0; i < cantidadEntidades; i++) {
        printf("%s - %s\n", entidades[i].nit, entidades[i].nombre);
    }

    if (!leerNumero("Ingrese el NIT de la entidad beneficiaria: ", d.nitEntidad, 20)) return;

    existe = 0;
    for (i = 0; i < cantidadEntidades; i++) {
        if (iguales(entidades[i].nit, d.nitEntidad)) existe = 1;
    }

    if (!existe) {
        mensajeError("La entidad beneficiaria no esta registrada.\n");
        return;
    }

    if (!leerFecha("Ingrese la fecha (AAAA-MM-DD): ", d.fecha)) return;
    if (!leerValor("Ingrese el valor (sin puntos ni comas): ", valor, 13, &d.valor)) return;
    if (!leerTexto("Ingrese el concepto: ", d.concepto, 100)) return;

    agregarDonacion(d);
}

void desglosarDonaciones(int publico) {
    tituloSeccion("DESGLOSE DE DONACIONES");
    struct Donacion v[MAX];
    char nombre[60];
    long long total = 0;
    int i, n;

    n = cargarDonaciones(v);
    if (n == -1) {
        mensajeError("Error en donaciones.txt\n");
        return;
    }
    if (n == 0) {
        mensajeAviso("No hay donaciones registradas.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        mensajeInfo("\nCodigo: %s\n", v[i].codigo);
        mensajeInfo("Fecha: %s\n", v[i].fecha);

        if (iguales(v[i].tipo, "P")) {
            mensajeInfo("Tipo de donante: Persona\n");
            if (publico == 0) mensajeInfo("Cedula: %s\n", v[i].documento);
        } else {
            mensajeInfo("Tipo de donante: Empresa\n");
            mensajeInfo("NIT: %s\n", v[i].documento);
        }

        if (publico == 0) {
            if (buscarDonante(v[i].tipo, v[i].documento, nombre) != 1) {
                strcpy(nombre, "No disponible");
            }
            if (iguales(v[i].tipo, "P")) mensajeInfo("Nombre: %s\n", nombre);
            else mensajeInfo("Razon social: %s\n", nombre);
        }

        mensajeInfo("Valor: $%lld\n", v[i].valor);
        mensajeInfo("Concepto: %s\n", v[i].concepto);
        total += v[i].valor;
    }

    mensajeInfo("\nCantidad de donaciones: %d\n", n);
    colorTexto(10);
    printf("\n  TOTAL DE DONACIONES: $%lld\n", total);
    colorTexto(7);
}

static int buscarDepartamentoDonacion(char codigo[], char departamento[]) {
    char codDonacion[15], nit[20];
    struct Entidad entidades[MAX];
    struct Municipio municipios[MAX];
    int i, j, n, m;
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

void porcentajeApoyosDepartamentos() {
    tituloSeccion("ESTADISTICAS POR DEPARTAMENTO");
    struct Donacion donaciones[MAX];
    struct Departamento departamentos[MAX];
    long long totales[MAX] = {0};
    char codigoDepartamento[10];
    long long total = 0;
    int n, nd, i, j, barras, asignadas = 0;

    n = cargarDonaciones(donaciones);
    nd = cargarDepartamentos(departamentos);

    if (n <= 0 || nd <= 0) {
        mensajeAviso("No hay donaciones o departamentos para generar el informe.\n");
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
        mensajeAviso("No hay apoyos asociados a entidades beneficiarias.\n");
        return;
    }

    mensajeInfo("\nPORCENTAJE DE APOYOS POR DEPARTAMENTO\n");
    printf("Cada barra representa la participacion sobre el total asignado.\n\n");

    for (i = 0; i < nd; i++) {
        if (totales[i] > 0) {
            double porcentaje = (double)totales[i] * 100.0 / (double)total;
            barras = (int)(porcentaje / 2.0 + 0.5);
            mensajeInfo("%-20s %6.2f%% ", departamentos[i].nombre, porcentaje);
            colorTexto(10);
            for (j = 0; j < barras; j++) printf("#");
            colorTexto(7);
            printf("\n");
        }
    }

    colorTexto(10);
    printf("\n  TOTAL DE APOYOS ASIGNADOS: $%lld\n", total);
    colorTexto(7);
    mensajeInfo("Donaciones con entidad beneficiaria: %d de %d\n", asignadas, n);
}
