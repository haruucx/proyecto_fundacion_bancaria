#include <stdio.h>
#include <stdlib.h>
#include "entidades.h"
#include "funciones.h"
#include "archivos.h"
#include "entregas.h"

int posicionEntidad(struct Entidad v[], int n, char nit[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (iguales(v[i].nit, nit)) {
            return i;
        }
    }

    return -1;
}

void mostrarEntidad(struct Entidad e) {
    mensajeInfo("\nNIT: %s\n", e.nit);
    mensajeInfo("Nombre: %s\n", e.nombre);
    mensajeInfo("Municipio: %s\n", e.municipio);
    mensajeInfo("Tipo de ayuda: %s\n", e.tipoAyuda);
    mensajeInfo("Representante: %s\n", e.representante);
}

void registrarEntidad(struct Entidad v[], int n) {
    tituloSeccion("REGISTRAR ENTIDAD");
    struct Entidad e;

    avisoCancelar();

    if (n == MAX) {
        mensajeAviso("No hay espacio para mas entidades.\n");
        return;
    }

    if (!leerNumero("Ingrese el NIT: ", e.nit, 20)) {
        return;
    }

    if (posicionEntidad(v, n, e.nit) != -1) {
        mensajeError("El NIT ya esta registrado.\n");
        return;
    }

    if (!leerTexto("Ingrese el nombre de la entidad: ", e.nombre, 60)) {
        return;
    }

    if (leerMunicipio(e.municipio) == 0) {
        return;
    }

    if (!leerNombre("Ingrese el tipo de ayuda: ", e.tipoAyuda, 50)) {
        return;
    }

    if (!leerNombre("Ingrese el representante: ", e.representante, 60)) {
        return;
    }

    agregarEntidad(e);
}

void consultarEntidad(struct Entidad v[], int n) {
    tituloSeccion("CONSULTAR ENTIDAD");
    char nit[20];
    int pos;

    avisoCancelar();

    if (!leerNumero("Ingrese el NIT: ", nit, 20)) {
        return;
    }

    pos = posicionEntidad(v, n, nit);

    if (pos == -1) {
        mensajeError("Entidad no encontrada.\n");
    } else {
        mostrarEntidad(v[pos]);
    }
}

void modificarEntidad(struct Entidad v[], int n) {
    tituloSeccion("MODIFICAR ENTIDAD");
    char nit[20];
    int pos, op;

    avisoCancelar();

    if (!leerNumero("Ingrese el NIT: ", nit, 20)) {
        return;
    }

    pos = posicionEntidad(v, n, nit);

    if (pos == -1) {
        mensajeError("Entidad no encontrada.\n");
        return;
    }

    mostrarEntidad(v[pos]);
    tituloSeccion("MODIFICAR ENTIDAD");
    opcionMenu("1", "Nombre");
    opcionMenu("2", "Municipio");
    opcionMenu("3", "Tipo de ayuda");
    opcionMenu("4", "Representante");
    opcionMenu("0", "Cancelar");
    op = leerOpcion();

    switch (op) {
        case 1:
            if (leerTexto("Ingrese el nombre de la entidad: ", v[pos].nombre, 60)) {
                guardarEntidades(v, n);
            }
            break;
        case 2: {
            int tiene = entidadTieneEntregas(v[pos].nit);
            if (tiene == 1) {
                mensajeAviso("No se puede cambiar el municipio: la entidad ya tiene entregas registradas.\n");
            } else if (tiene < 0) {
                mensajeError("No se pudo verificar el historial de entregas.\n");
            } else if (leerMunicipio(v[pos].municipio)) {
                guardarEntidades(v, n);
            }
            break;
        }
        case 3:
            if (leerNombre("Ingrese el tipo de ayuda: ", v[pos].tipoAyuda, 50)) {
                guardarEntidades(v, n);
            }
            break;
        case 4:
            if (leerNombre("Ingrese el representante: ", v[pos].representante, 60)) {
                guardarEntidades(v, n);
            }
            break;
        case 0:
            break;
        default:
            mensajeError("Opcion no valida.\n");
    }
}

void listarEntidades(struct Entidad v[], int n) {
    tituloSeccion("LISTADO DE ENTIDADES");
    int i;

    if (n == 0) {
        mensajeAviso("No hay entidades registradas.\n");
    }

    for (i = 0; i < n; i++) {
        mostrarEntidad(v[i]);
    }
}

void menuEntidades() {
    struct Entidad v[MAX];
    int op, n;

    do {
        system("cls");
        encabezado("GESTION DE ENTIDADES BENEFICIARIAS", "ADMINISTRADOR");
        opcionMenu("1", "Registrar entidad");
        opcionMenu("2", "Consultar entidad");
        opcionMenu("3", "Modificar entidad");
        opcionMenu("4", "Listar entidades");
        opcionMenu("0", "Regresar");
        pieMenu();
        op = leerOpcion();

        if (op != 0) {
            n = cargarEntidades(v);

            if (n == -1) {
                mensajeError("Error en entidades.txt\n");
            } else {
                switch (op) {
                    case 1:
                        registrarEntidad(v, n);
                        break;
                    case 2:
                        consultarEntidad(v, n);
                        break;
                    case 3:
                        modificarEntidad(v, n);
                        break;
                    case 4:
                        listarEntidades(v, n);
                        break;
                    default:
                        mensajeError("Opcion no valida.\n");
                }
            }

            system("pause");
        }
    } while (op != 0);
}
