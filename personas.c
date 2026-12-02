#include <stdio.h>
#include <stdlib.h>
#include "personas.h"
#include "funciones.h"
#include "archivos.h"

int posicionPersona(struct Persona v[], int n, char cedula[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (iguales(v[i].cedula, cedula)) {
            return i;
        }
    }

    return -1;
}

void mostrarPersona(struct Persona p) {
    mensajeInfo("\nCedula: %s\n", p.cedula);
    mensajeInfo("Nombre: %s\n", p.nombre);
    mensajeInfo("Municipio: %s\n", p.municipio);
    mensajeInfo("Telefono: %s\n", p.telefono);
}

void registrarPersona(struct Persona v[], int n) {
    tituloSeccion("REGISTRAR PERSONA");
    struct Persona p;

    avisoCancelar();

    if (n == MAX) {
        mensajeAviso("No hay espacio para mas personas.\n");
        return;
    }

    if (!leerNumero("Ingrese la cedula: ", p.cedula, 20)) {
        return;
    }

    if (posicionPersona(v, n, p.cedula) != -1) {
        mensajeError("La cedula ya esta registrada.\n");
        return;
    }

    if (!leerNombre("Ingrese el nombre completo: ", p.nombre, 60)) {
        return;
    }

    if (leerMunicipio(p.municipio) == 0) {
        return;
    }

    if (!leerNumero("Ingrese el telefono: ", p.telefono, 20)) {
        return;
    }

    agregarPersona(p);
}

void consultarPersona(struct Persona v[], int n) {
    tituloSeccion("CONSULTAR PERSONA");
    char cedula[20];
    int pos;

    avisoCancelar();

    if (!leerNumero("Ingrese la cedula: ", cedula, 20)) {
        return;
    }

    pos = posicionPersona(v, n, cedula);

    if (pos == -1) {
        mensajeError("Persona no encontrada.\n");
    } else {
        mostrarPersona(v[pos]);
    }
}

void modificarPersona(struct Persona v[], int n) {
    tituloSeccion("MODIFICAR PERSONA");
    char cedula[20];
    int pos, op;

    avisoCancelar();

    if (!leerNumero("Ingrese la cedula: ", cedula, 20)) {
        return;
    }

    pos = posicionPersona(v, n, cedula);

    if (pos == -1) {
        mensajeError("Persona no encontrada.\n");
        return;
    }

    mostrarPersona(v[pos]);
    tituloSeccion("MODIFICAR PERSONA");
    opcionMenu("1", "Nombre");
    opcionMenu("2", "Municipio");
    opcionMenu("3", "Telefono");
    opcionMenu("0", "Cancelar");
    op = leerOpcion();

    switch (op) {
        case 1:
            if (leerNombre("Ingrese el nombre completo: ", v[pos].nombre, 60)) {
                guardarPersonas(v, n);
            }
            break;
        case 2:
            if (leerMunicipio(v[pos].municipio)) {
                guardarPersonas(v, n);
            }
            break;
        case 3:
            if (leerNumero("Ingrese el telefono: ", v[pos].telefono, 20)) {
                guardarPersonas(v, n);
            }
            break;
        case 0:
            break;
        default:
            mensajeError("Opcion no valida.\n");
    }
}

void listarPersonas(struct Persona v[], int n) {
    tituloSeccion("LISTADO DE PERSONAS");
    int i;

    if (n == 0) {
        mensajeAviso("No hay personas registradas.\n");
    }

    for (i = 0; i < n; i++) {
        mostrarPersona(v[i]);
    }
}

void menuPersonas() {
    struct Persona v[MAX];
    int op, n;

    do {
        system("cls");
        encabezado("GESTION DE PERSONAS", "ADMINISTRADOR");
        opcionMenu("1", "Registrar persona");
        opcionMenu("2", "Consultar persona");
        opcionMenu("3", "Modificar persona");
        opcionMenu("4", "Listar personas");
        opcionMenu("0", "Regresar");
        pieMenu();
        op = leerOpcion();

        if (op != 0) {
            n = cargarPersonas(v);

            if (n == -1) {
                mensajeError("Error en personas.txt\n");
            } else {
                switch (op) {
                    case 1:
                        registrarPersona(v, n);
                        break;
                    case 2:
                        consultarPersona(v, n);
                        break;
                    case 3:
                        modificarPersona(v, n);
                        break;
                    case 4:
                        listarPersonas(v, n);
                        break;
                    default:
                        mensajeError("Opcion no valida.\n");
                }
            }

            system("pause");
        }
    } while (op != 0);
}
