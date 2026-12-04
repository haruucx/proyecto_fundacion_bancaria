#include <stdio.h>
#include <stdlib.h>
#include "departamentos.h"
#include "funciones.h"
#include "archivos.h"

int posicionDepartamento(struct Departamento v[], int n, char codigo[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (iguales(v[i].codigo, codigo)) {
            return i;
        }
    }

    return -1;
}

void mostrarDepartamento(struct Departamento d) {
    mensajeInfo("\nCodigo: %s\n", d.codigo);
    mensajeInfo("Nombre: %s\n", d.nombre);
}

void registrarDepartamento(struct Departamento v[], int n) {
    tituloSeccion("REGISTRAR DEPARTAMENTO");
    struct Departamento d;

    avisoCancelar();

    if (n == MAX) {
        mensajeAviso("No hay espacio para mas departamentos.\n");
        return;
    }

    if (!leerNumero("Ingrese el codigo: ", d.codigo, 10)) {
        return;
    }

    if (posicionDepartamento(v, n, d.codigo) != -1) {
        mensajeError("El codigo ya esta registrado.\n");
        return;
    }

    if (!leerNombre("Ingrese el nombre: ", d.nombre, 40)) {
        return;
    }

    v[n] = d;
    guardarDepartamentos(v, n + 1);
}

void consultarDepartamento(struct Departamento v[], int n) {
    tituloSeccion("CONSULTAR DEPARTAMENTO");
    char codigo[10];
    int pos;

    avisoCancelar();

    if (!leerNumero("Ingrese el codigo: ", codigo, 10)) {
        return;
    }

    pos = posicionDepartamento(v, n, codigo);

    if (pos == -1) {
        mensajeError("Departamento no encontrado.\n");
    } else {
        mostrarDepartamento(v[pos]);
    }
}

/* El codigo no se modifica porque los municipios lo utilizan */
void modificarDepartamento(struct Departamento v[], int n) {
    tituloSeccion("MODIFICAR DEPARTAMENTO");
    char codigo[10];
    int pos;

    avisoCancelar();

    if (!leerNumero("Ingrese el codigo: ", codigo, 10)) {
        return;
    }

    pos = posicionDepartamento(v, n, codigo);

    if (pos == -1) {
        mensajeError("Departamento no encontrado.\n");
        return;
    }

    mostrarDepartamento(v[pos]);
    if (!leerNombre("Ingrese el nuevo nombre: ", v[pos].nombre, 40)) {
        return;
    }

    guardarDepartamentos(v, n);
}

void mostrarDepartamentos() {
    tituloSeccion("LISTADO DE DEPARTAMENTOS");
    struct Departamento v[MAX];
    int i, n;

    n = cargarDepartamentos(v);

    if (n < 0) {
        mensajeError("Error en departamentos.txt\n");
        return;
    }
    if (n == 0) {
        mensajeAviso("No hay departamentos registrados.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        printf("%s. %s\n", v[i].codigo, v[i].nombre);
    }
}

void menuDepartamentos() {
    struct Departamento v[MAX];
    int op, n;

    do {
        system("cls");
        encabezado("GESTION DE DEPARTAMENTOS", "ADMINISTRADOR");
        opcionMenu("1", "Registrar departamento");
        opcionMenu("2", "Consultar departamento");
        opcionMenu("3", "Modificar departamento");
        opcionMenu("4", "Mostrar departamentos");
        opcionMenu("0", "Regresar");
        pieMenu();
        op = leerOpcion();

        if (op != 0) {
            n = cargarDepartamentos(v);

            if (n == -1) {
                mensajeError("Error en departamentos.txt\n");
            } else {
                switch (op) {
                    case 1:
                        registrarDepartamento(v, n);
                        break;
                    case 2:
                        consultarDepartamento(v, n);
                        break;
                    case 3:
                        modificarDepartamento(v, n);
                        break;
                    case 4:
                        mostrarDepartamentos();
                        break;
                    default:
                        mensajeError("Opcion no valida.\n");
                }
            }

            system("pause");
        }
    } while (op != 0);
}
