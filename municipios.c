#include <stdio.h>
#include <stdlib.h>
#include "municipios.h"
#include "departamentos.h"
#include "funciones.h"
#include "archivos.h"
#include "entregas.h"

int posicionMunicipio(struct Municipio v[], int n, char codigo[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (iguales(v[i].codigo, codigo)) {
            return i;
        }
    }

    return -1;
}

void mostrarMunicipio(struct Municipio m) {
    struct Departamento d[MAX];
    int i, n;

    mensajeInfo("\nCodigo: %s\n", m.codigo);
    mensajeInfo("Nombre: %s\n", m.nombre);
    mensajeInfo("Codigo del departamento: %s\n", m.departamento);

    n = cargarDepartamentos(d);

    if (n == -1) {
        mensajeError("Departamento: no disponible. Error en departamentos.txt\n");
    }

    for (i = 0; i < n; i++) {
        if (iguales(d[i].codigo, m.departamento)) {
            mensajeInfo("Departamento: %s\n", d[i].nombre);
        }
    }
}

/* Pide un departamento que exista. Retorna 0 si no hay ninguno */
int leerDepartamento(char destino[]) {
    struct Departamento d[MAX];
    int i, n, existe;

    n = cargarDepartamentos(d);

    if (n <= 0) {
        mensajeAviso("No hay departamentos disponibles. Revise departamentos.txt\n");
        return 0;
    }

    mostrarDepartamentos();

    do {
        if (!leerNumero("Ingrese el codigo del departamento: ", destino, 10)) {
            return 0;
        }

        existe = 0;

        for (i = 0; i < n; i++) {
            if (iguales(d[i].codigo, destino)) {
                existe = 1;
            }
        }

        if (existe == 0) {
            mensajeError("El departamento no existe.\n");
        }
    } while (existe == 0);

    return 1;
}

void registrarMunicipio(struct Municipio v[], int n) {
    tituloSeccion("REGISTRAR MUNICIPIO");
    struct Municipio m;

    avisoCancelar();

    if (n == MAX) {
        mensajeAviso("No hay espacio para mas municipios.\n");
        return;
    }

    if (!leerNumero("Ingrese el codigo: ", m.codigo, 10)) {
        return;
    }

    if (posicionMunicipio(v, n, m.codigo) != -1) {
        mensajeError("El codigo ya esta registrado.\n");
        return;
    }

    if (!leerNombre("Ingrese el nombre: ", m.nombre, 40)) {
        return;
    }

    if (leerDepartamento(m.departamento) == 0) {
        return;
    }

    v[n] = m;
    guardarMunicipios(v, n + 1);
}

void consultarMunicipio(struct Municipio v[], int n) {
    tituloSeccion("CONSULTAR MUNICIPIO");
    char codigo[10];
    int pos;

    avisoCancelar();

    if (!leerNumero("Ingrese el codigo: ", codigo, 10)) {
        return;
    }

    pos = posicionMunicipio(v, n, codigo);

    if (pos == -1) {
        mensajeError("Municipio no encontrado.\n");
    } else {
        mostrarMunicipio(v[pos]);
    }
}

/* El codigo no se modifica porque otros registros lo utilizan */
void modificarMunicipio(struct Municipio v[], int n) {
    tituloSeccion("MODIFICAR MUNICIPIO");
    char codigo[10];
    int pos, op;

    avisoCancelar();

    if (!leerNumero("Ingrese el codigo: ", codigo, 10)) {
        return;
    }

    pos = posicionMunicipio(v, n, codigo);

    if (pos == -1) {
        mensajeError("Municipio no encontrado.\n");
        return;
    }

    mostrarMunicipio(v[pos]);
    tituloSeccion("MODIFICAR MUNICIPIO");
    opcionMenu("1", "Nombre");
    opcionMenu("2", "Departamento");
    opcionMenu("0", "Cancelar");
    op = leerOpcion();

    switch (op) {
        case 1:
            if (leerNombre("Ingrese el nuevo nombre: ", v[pos].nombre, 40)) {
                guardarMunicipios(v, n);
            }
            break;
        case 2: {
            int tiene = municipioTieneEntregas(v[pos].codigo);
            if (tiene == 1) {
                mensajeAviso("No se puede cambiar el departamento: el municipio tiene entidades con entregas registradas.\n");
            } else if (tiene < 0) {
                mensajeError("No se pudo verificar el historial de entregas.\n");
            } else if (leerDepartamento(v[pos].departamento)) {
                guardarMunicipios(v, n);
            }
            break;
        }
        case 0:
            break;
        default:
            mensajeError("Opcion no valida.\n");
    }
}

void listarMunicipios() {
    tituloSeccion("LISTADO DE MUNICIPIOS");
    struct Municipio v[MAX];
    int i, n;

    n = cargarMunicipios(v);

    if (n < 0) {
        mensajeError("Error en municipios.txt\n");
        return;
    }
    if (n == 0) {
        mensajeAviso("No hay municipios registrados.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        mostrarMunicipio(v[i]);
    }
}

void menuMunicipios() {
    struct Municipio v[MAX];
    int op, n;

    do {
        system("cls");
        encabezado("GESTION DE MUNICIPIOS", "ADMINISTRADOR");
        opcionMenu("1", "Registrar municipio");
        opcionMenu("2", "Consultar municipio");
        opcionMenu("3", "Modificar municipio");
        opcionMenu("4", "Mostrar municipios");
        opcionMenu("0", "Regresar");
        pieMenu();
        op = leerOpcion();

        if (op != 0) {
            n = cargarMunicipios(v);

            if (n == -1) {
                mensajeError("Error en municipios.txt\n");
            } else {
                switch (op) {
                    case 1:
                        registrarMunicipio(v, n);
                        break;
                    case 2:
                        consultarMunicipio(v, n);
                        break;
                    case 3:
                        modificarMunicipio(v, n);
                        break;
                    case 4:
                        listarMunicipios();
                        break;
                    default:
                        mensajeError("Opcion no valida.\n");
                }
            }

            system("pause");
        }
    } while (op != 0);
}
