#include <stdio.h>
#include <stdlib.h>
#include "empresas.h"
#include "funciones.h"
#include "archivos.h"

int posicionEmpresa(struct Empresa v[], int n, char nit[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (iguales(v[i].nit, nit)) {
            return i;
        }
    }

    return -1;
}

void mostrarEmpresa(struct Empresa e) {
    mensajeInfo("\nNIT: %s\n", e.nit);
    mensajeInfo("Razon social: %s\n", e.razonSocial);
    mensajeInfo("Sector economico: %s\n", e.sector);
    mensajeInfo("Municipio: %s\n", e.municipio);
}

void registrarEmpresa(struct Empresa v[], int n) {
    tituloSeccion("REGISTRAR EMPRESA");
    struct Empresa e;

    avisoCancelar();

    if (n == MAX) {
        mensajeAviso("No hay espacio para mas empresas.\n");
        return;
    }

    if (!leerNumero("Ingrese el NIT: ", e.nit, 20)) {
        return;
    }

    if (posicionEmpresa(v, n, e.nit) != -1) {
        mensajeError("El NIT ya esta registrado.\n");
        return;
    }

    if (!leerTexto("Ingrese la razon social: ", e.razonSocial, 60)) {
        return;
    }

    if (!leerNombre("Ingrese el sector economico: ", e.sector, 40)) {
        return;
    }

    if (leerMunicipio(e.municipio) == 0) {
        return;
    }

    agregarEmpresa(e);
}

void consultarEmpresa(struct Empresa v[], int n) {
    tituloSeccion("CONSULTAR EMPRESA");
    char nit[20];
    int pos;

    avisoCancelar();

    if (!leerNumero("Ingrese el NIT: ", nit, 20)) {
        return;
    }

    pos = posicionEmpresa(v, n, nit);

    if (pos == -1) {
        mensajeError("Empresa no encontrada.\n");
    } else {
        mostrarEmpresa(v[pos]);
    }
}

/* El NIT no se modifica porque las donaciones lo utilizan */
void modificarEmpresa(struct Empresa v[], int n) {
    tituloSeccion("MODIFICAR EMPRESA");
    char nit[20];
    int pos, op;

    avisoCancelar();

    if (!leerNumero("Ingrese el NIT: ", nit, 20)) {
        return;
    }

    pos = posicionEmpresa(v, n, nit);

    if (pos == -1) {
        mensajeError("Empresa no encontrada.\n");
        return;
    }

    mostrarEmpresa(v[pos]);
    tituloSeccion("MODIFICAR EMPRESA");
    opcionMenu("1", "Razon social");
    opcionMenu("2", "Sector economico");
    opcionMenu("3", "Municipio");
    opcionMenu("0", "Cancelar");
    op = leerOpcion();

    switch (op) {
        case 1:
            if (leerTexto("Ingrese la razon social: ", v[pos].razonSocial, 60)) {
                guardarEmpresas(v, n);
            }
            break;
        case 2:
            if (leerNombre("Ingrese el sector economico: ", v[pos].sector, 40)) {
                guardarEmpresas(v, n);
            }
            break;
        case 3:
            if (leerMunicipio(v[pos].municipio)) {
                guardarEmpresas(v, n);
            }
            break;
        case 0:
            break;
        default:
            mensajeError("Opcion no valida.\n");
    }
}

void listarEmpresas(struct Empresa v[], int n) {
    tituloSeccion("LISTADO DE EMPRESAS");
    int i;

    if (n == 0) {
        mensajeAviso("No hay empresas registradas.\n");
    }

    for (i = 0; i < n; i++) {
        mostrarEmpresa(v[i]);
    }
}

void menuEmpresas() {
    struct Empresa v[MAX];
    int op, n;

    do {
        system("cls");
        encabezado("GESTION DE EMPRESAS DONANTES", "ADMINISTRADOR");
        opcionMenu("1", "Registrar empresa");
        opcionMenu("2", "Consultar empresa");
        opcionMenu("3", "Modificar empresa");
        opcionMenu("4", "Listar empresas");
        opcionMenu("0", "Regresar");
        pieMenu();
        op = leerOpcion();

        if (op != 0) {
            n = cargarEmpresas(v);

            if (n == -1) {
                mensajeError("Error en empresas.txt\n");
            } else {
                switch (op) {
                    case 1:
                        registrarEmpresa(v, n);
                        break;
                    case 2:
                        consultarEmpresa(v, n);
                        break;
                    case 3:
                        modificarEmpresa(v, n);
                        break;
                    case 4:
                        listarEmpresas(v, n);
                        break;
                    default:
                        mensajeError("Opcion no valida.\n");
                }
            }

            system("pause");
        }
    } while (op != 0);
}
