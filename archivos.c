#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdarg.h>
#include "archivos.h"
#include "funciones.h"

static int agregarFormato(char *buf, size_t tam, size_t *usado, const char *formato, ...) {
    va_list args;
    int n;
    va_start(args, formato);
    n = vsnprintf(buf + *usado, tam - *usado, formato, args);
    va_end(args);
    if (n < 0 || (size_t)n >= tam - *usado) return 0;
    *usado += (size_t)n;
    return 1;
}

static int guardarTextoSeguro(const char *ruta, const char *contenido) {
    char temporal[120], respaldo[120];
    FILE *f;
    int tieneRespaldo = 0;
    if (snprintf(temporal, sizeof(temporal), "%s.tmp", ruta) >= (int)sizeof(temporal) ||
        snprintf(respaldo, sizeof(respaldo), "%s.bak", ruta) >= (int)sizeof(respaldo)) return 0;
    f = fopen(temporal, "w");
    if (!f) return 0;
    {
        int correcto = fputs(contenido, f) != EOF;
        if (fflush(f) != 0) correcto = 0;
        if (fclose(f) != 0) correcto = 0;
        if (!correcto) { remove(temporal); return 0; }
    }
    remove(respaldo);
    if (rename(ruta, respaldo) == 0) tieneRespaldo = 1;
    else if (errno != ENOENT) { remove(temporal); return 0; }
    if (rename(temporal, ruta) != 0) {
        if (tieneRespaldo) rename(respaldo, ruta);
        remove(temporal);
        return 0;
    }
    if (tieneRespaldo) remove(respaldo);
    return 1;
}

/* Funciones para detectar identificadores repetidos dentro de los .txt */
static int repetidoPersona(struct Persona v[], int n, char k[]) {
    int i;
    for (i = 0; i < n; i++) if (iguales(v[i].cedula, k)) return 1;
    return 0;
}

static int repetidoEmpresa(struct Empresa v[], int n, char k[]) {
    int i;
    for (i = 0; i < n; i++) if (iguales(v[i].nit, k)) return 1;
    return 0;
}

static int repetidoEntidad(struct Entidad v[], int n, char k[]) {
    int i;
    for (i = 0; i < n; i++) if (iguales(v[i].nit, k)) return 1;
    return 0;
}

static int repetidoDepartamento(struct Departamento v[], int n, char k[]) {
    int i;
    for (i = 0; i < n; i++) if (iguales(v[i].codigo, k)) return 1;
    return 0;
}

static int repetidoMunicipio(struct Municipio v[], int n, char k[]) {
    int i;
    for (i = 0; i < n; i++) if (iguales(v[i].codigo, k)) return 1;
    return 0;
}

static int repetidoDonacion(struct Donacion v[], int n, char k[]) {
    int i;
    for (i = 0; i < n; i++) if (iguales(v[i].codigo, k)) return 1;
    return 0;
}

int leerCampo(FILE *archivo, char destino[], int tam) {
    char linea[200];
    int i, largo;

    if (fgets(linea, 200, archivo) == NULL) {
        return 0;
    }

    largo = strlen(linea);

    while (largo > 0 && (linea[largo - 1] == '\n' || linea[largo - 1] == '\r')) {
        largo--;
        linea[largo] = '\0';
    }

    if (largo == 0 || largo >= tam) {
        return -1;
    }

    for (i = 0; i <= largo; i++) {
        destino[i] = linea[i];
    }

    return 1;
}

/* Retorna 1 si el codigo existe en departamentos.txt */
int existeDepartamento(char codigo[]) {
    char cod[10], nombre[40];
    int encontrado = 0, a, b;
    FILE *archivo = fopen("departamentos.txt", "r");
    if (archivo == NULL) return -1;
    while ((a = leerCampo(archivo, cod, 10)) == 1) {
        b = leerCampo(archivo, nombre, 40);
        if (b != 1) { fclose(archivo); return -1; }
        if (iguales(cod, codigo)) encontrado = 1;
    }
    fclose(archivo);
    return a == -1 ? -1 : encontrado;
}

int existeMunicipio(char codigo[]) {
    char cod[10], nombre[40], departamento[10];
    int encontrado = 0, a, b, c;
    FILE *archivo = fopen("municipios.txt", "r");
    if (archivo == NULL) return -1;
    while ((a = leerCampo(archivo, cod, 10)) == 1) {
        b = leerCampo(archivo, nombre, 40);
        c = leerCampo(archivo, departamento, 10);
        if (b != 1 || c != 1) { fclose(archivo); return -1; }
        if (iguales(cod, codigo)) encontrado = 1;
    }
    fclose(archivo);
    return a == -1 ? -1 : encontrado;
}

void mostrarMunicipios() {
    char cod[10], nombre[40], departamento[10];
    FILE *archivo = fopen("municipios.txt", "r");

    if (archivo == NULL) {
        return;
    }

    while (leerCampo(archivo, cod, 10) == 1 &&
           leerCampo(archivo, nombre, 40) == 1 &&
           leerCampo(archivo, departamento, 10) == 1) {
        printf("%s. %s\n", cod, nombre);
    }

    fclose(archivo);
}

int leerMunicipio(char destino[]) {
    int existe;

    mostrarMunicipios();

    do {
        if (!leerNumero("Ingrese el codigo del municipio: ", destino, 10)) {
            return 0;
        }

        existe = existeMunicipio(destino);
        if (existe == 0) {
            mensajeError("El municipio no existe.\n");
        }
    } while (existe == 0);

    if (existe == -1) {
        mensajeError("No se pudo abrir municipios.txt\n");
        return 0;
    }

    return 1;
}

int cargarPersonas(struct Persona v[]) {
    struct Persona p;
    int n = 0;
    int estado;
    FILE *archivo = fopen("personas.txt", "r");

    if (archivo == NULL) {
        return 0;
    }

    estado = leerCampo(archivo, p.cedula, 20);

    while (estado == 1) {
        if (n == MAX ||
            leerCampo(archivo, p.nombre, 60) != 1 ||
            leerCampo(archivo, p.municipio, 10) != 1 ||
            leerCampo(archivo, p.telefono, 20) != 1 ||
            !soloNumeros(p.cedula) || !soloNumeros(p.telefono) ||
            !soloLetras(p.nombre) || existeMunicipio(p.municipio) != 1 ||
            repetidoPersona(v, n, p.cedula)) {
            estado = -1;
        } else {
            v[n] = p;
            n++;
            estado = leerCampo(archivo, p.cedula, 20);
        }
    }

    fclose(archivo);

    if (estado == -1) {
        return -1;
    }

    return n;
}

void agregarPersona(struct Persona p) {
    FILE *archivo = fopen("personas.txt", "a");

    if (archivo == NULL) {
        mensajeError("No se pudo abrir el archivo.\n");
        return;
    }

    {
        int correcto = fprintf(archivo, "%s\n%s\n%s\n%s\n",
            p.cedula, p.nombre, p.municipio, p.telefono) > 0;
        if (fclose(archivo) != 0) correcto = 0;
        if (!correcto) { mensajeError("No se pudo completar el registro de la persona.\n"); return; }
    }
    mensajeExito("Persona registrada.\n");
}

void guardarPersonas(struct Persona v[], int n) {
    char contenido[24000] = "";
    size_t usado = 0;
    int i;
    for (i = 0; i < n; i++)
        if (!agregarFormato(contenido, sizeof(contenido), &usado, "%s\n%s\n%s\n%s\n", v[i].cedula, v[i].nombre, v[i].municipio, v[i].telefono)) {
            mensajeError("No hay espacio para guardar las personas.\n"); return;
        }
    if (!guardarTextoSeguro("personas.txt", contenido)) { mensajeError("No se pudo guardar personas.txt.\n"); return; }
    mensajeExito("Persona modificada.\n");
}

int cargarEntidades(struct Entidad v[]) {
    struct Entidad e;
    int n = 0;
    int estado;
    FILE *archivo = fopen("entidades.txt", "r");

    if (archivo == NULL) {
        return 0;
    }

    estado = leerCampo(archivo, e.nit, 20);

    while (estado == 1) {
        if (n == MAX ||
            leerCampo(archivo, e.nombre, 60) != 1 ||
            leerCampo(archivo, e.municipio, 10) != 1 ||
            leerCampo(archivo, e.tipoAyuda, 50) != 1 ||
            leerCampo(archivo, e.representante, 60) != 1 ||
            !soloNumeros(e.nit) || !hayLetra(e.nombre) ||
            !soloLetras(e.tipoAyuda) || !soloLetras(e.representante) ||
            existeMunicipio(e.municipio) != 1 ||
            repetidoEntidad(v, n, e.nit)) {
            estado = -1;
        } else {
            v[n] = e;
            n++;
            estado = leerCampo(archivo, e.nit, 20);
        }
    }

    fclose(archivo);

    if (estado == -1) {
        return -1;
    }

    return n;
}

void agregarEntidad(struct Entidad e) {
    FILE *archivo = fopen("entidades.txt", "a");

    if (archivo == NULL) {
        mensajeError("No se pudo abrir el archivo.\n");
        return;
    }

    {
        int correcto = fprintf(archivo, "%s\n%s\n%s\n%s\n%s\n",
            e.nit, e.nombre, e.municipio, e.tipoAyuda, e.representante) > 0;
        if (fclose(archivo) != 0) correcto = 0;
        if (!correcto) { mensajeError("No se pudo completar el registro de la entidad.\n"); return; }
    }
    mensajeExito("Entidad registrada.\n");
}

void guardarEntidades(struct Entidad v[], int n) {
    char contenido[30000] = "";
    size_t usado = 0;
    int i;
    for (i = 0; i < n; i++)
        if (!agregarFormato(contenido, sizeof(contenido), &usado, "%s\n%s\n%s\n%s\n%s\n", v[i].nit, v[i].nombre, v[i].municipio, v[i].tipoAyuda, v[i].representante)) {
            mensajeError("No hay espacio para guardar las entidades.\n"); return;
        }
    if (!guardarTextoSeguro("entidades.txt", contenido)) { mensajeError("No se pudo guardar entidades.txt.\n"); return; }
    mensajeExito("Entidad modificada.\n");
}

int cargarDepartamentos(struct Departamento v[]) {
    struct Departamento d;
    int n = 0;
    int estado;
    FILE *archivo = fopen("departamentos.txt", "r");

    if (archivo == NULL) {
        return 0;
    }

    estado = leerCampo(archivo, d.codigo, 10);

    while (estado == 1) {
        if (n == MAX || leerCampo(archivo, d.nombre, 40) != 1 ||
            !soloNumeros(d.codigo) || !soloLetras(d.nombre) ||
            repetidoDepartamento(v, n, d.codigo)) {
            estado = -1;
        } else {
            v[n] = d;
            n++;
            estado = leerCampo(archivo, d.codigo, 10);
        }
    }

    fclose(archivo);

    if (estado == -1) {
        return -1;
    }

    return n;
}

void guardarDepartamentos(struct Departamento v[], int n) {
    char contenido[10000] = "";
    size_t usado = 0;
    int i;
    for (i = 0; i < n; i++)
        if (!agregarFormato(contenido, sizeof(contenido), &usado, "%s\n%s\n", v[i].codigo, v[i].nombre)) {
            mensajeError("No hay espacio para guardar los departamentos.\n"); return;
        }
    if (!guardarTextoSeguro("departamentos.txt", contenido)) { mensajeError("No se pudo guardar departamentos.txt.\n"); return; }
    mensajeExito("Departamento guardado.\n");
}

int cargarMunicipios(struct Municipio v[]) {
    struct Municipio m;
    int n = 0;
    int estado;
    FILE *archivo = fopen("municipios.txt", "r");

    if (archivo == NULL) {
        return 0;
    }

    estado = leerCampo(archivo, m.codigo, 10);

    while (estado == 1) {
        if (n == MAX ||
            leerCampo(archivo, m.nombre, 40) != 1 ||
            leerCampo(archivo, m.departamento, 10) != 1 ||
            !soloNumeros(m.codigo) || !soloLetras(m.nombre) ||
            existeDepartamento(m.departamento) != 1 ||
            repetidoMunicipio(v, n, m.codigo)) {
            estado = -1;
        } else {
            v[n] = m;
            n++;
            estado = leerCampo(archivo, m.codigo, 10);
        }
    }

    fclose(archivo);

    if (estado == -1) {
        return -1;
    }

    return n;
}

void guardarMunicipios(struct Municipio v[], int n) {
    char contenido[12000] = "";
    size_t usado = 0;
    int i;
    for (i = 0; i < n; i++)
        if (!agregarFormato(contenido, sizeof(contenido), &usado, "%s\n%s\n%s\n", v[i].codigo, v[i].nombre, v[i].departamento)) {
            mensajeError("No hay espacio para guardar los municipios.\n"); return;
        }
    if (!guardarTextoSeguro("municipios.txt", contenido)) { mensajeError("No se pudo guardar municipios.txt.\n"); return; }
    mensajeExito("Municipio guardado.\n");
}

int cargarEmpresas(struct Empresa v[]) {
    struct Empresa e;
    int n = 0;
    int estado;
    FILE *archivo = fopen("empresas.txt", "r");

    if (archivo == NULL) {
        return 0;
    }

    estado = leerCampo(archivo, e.nit, 20);

    while (estado == 1) {
        if (n == MAX ||
            leerCampo(archivo, e.razonSocial, 60) != 1 ||
            leerCampo(archivo, e.sector, 40) != 1 ||
            leerCampo(archivo, e.municipio, 10) != 1 ||
            !soloNumeros(e.nit) || !hayLetra(e.razonSocial) ||
            !soloLetras(e.sector) || existeMunicipio(e.municipio) != 1 ||
            repetidoEmpresa(v, n, e.nit)) {
            estado = -1;
        } else {
            v[n] = e;
            n++;
            estado = leerCampo(archivo, e.nit, 20);
        }
    }

    fclose(archivo);

    if (estado == -1) {
        return -1;
    }

    return n;
}

void agregarEmpresa(struct Empresa e) {
    FILE *archivo = fopen("empresas.txt", "a");

    if (archivo == NULL) {
        mensajeError("No se pudo abrir el archivo.\n");
        return;
    }

    {
        int correcto = fprintf(archivo, "%s\n%s\n%s\n%s\n",
            e.nit, e.razonSocial, e.sector, e.municipio) > 0;
        if (fclose(archivo) != 0) correcto = 0;
        if (!correcto) { mensajeError("No se pudo completar el registro de la empresa.\n"); return; }
    }
    mensajeExito("Empresa registrada.\n");
}

void guardarEmpresas(struct Empresa v[], int n) {
    char contenido[24000] = "";
    size_t usado = 0;
    int i;
    for (i = 0; i < n; i++)
        if (!agregarFormato(contenido, sizeof(contenido), &usado, "%s\n%s\n%s\n%s\n", v[i].nit, v[i].razonSocial, v[i].sector, v[i].municipio)) {
            mensajeError("No hay espacio para guardar las empresas.\n"); return;
        }
    if (!guardarTextoSeguro("empresas.txt", contenido)) { mensajeError("No se pudo guardar empresas.txt.\n"); return; }
    mensajeExito("Empresa modificada.\n");
}

static int validarRelacionesDonacion(struct Donacion v[], int n) {
    struct Entidad entidades[MAX];
    char codigo[15], nit[20];
    int ne = cargarEntidades(entidades), i, j, encontrados, pares = 0;
    FILE *f;
    if (ne < 0) return -1;
    f = fopen("donaciones_entidades.txt", "r");
    if (!f) return -1;
    while (1) {
        int lectura = fscanf(f, "%14s%19s", codigo, nit);
        int codigoExiste = 0, entidadExiste = 0;
        if (lectura == EOF) break;
        if (lectura != 2) { fclose(f); return -1; }
        for (i = 0; i < n; i++) if (iguales(v[i].codigo, codigo)) codigoExiste++;
        for (i = 0; i < ne; i++) if (iguales(entidades[i].nit, nit)) entidadExiste = 1;
        if (codigoExiste != 1 || !entidadExiste || ++pares > MAX) {
            fclose(f);
            return -1;
        }
    }
    fclose(f);
    if (pares != n) return -1;
    for (i = 0; i < n; i++) {
        encontrados = 0;
        f = fopen("donaciones_entidades.txt", "r");
        if (!f) return -1;
        while (fscanf(f, "%14s%19s", codigo, nit) == 2)
            if (iguales(codigo, v[i].codigo)) encontrados++;
        fclose(f);
        if (encontrados != 1) return -1;
    }
    return 1;
}

int cargarDonaciones(struct Donacion v[]) {
    struct Donacion d;
    struct Persona personas[MAX];
    struct Empresa empresas[MAX];
    char valor[20];
    int n = 0, estado, np, ne, i, existe;
    FILE *archivo = fopen("donaciones.txt", "r");
    if (archivo == NULL) return 0;
    estado = leerCampo(archivo, d.codigo, 15);
    while (estado == 1) {
        if (n == MAX ||
            leerCampo(archivo, d.fecha, 11) != 1 ||
            leerCampo(archivo, d.tipo, 2) != 1 ||
            leerCampo(archivo, d.documento, 20) != 1 ||
            leerCampo(archivo, valor, 20) != 1 ||
            leerCampo(archivo, d.concepto, 100) != 1 ||
            !valorValido(valor) || !codigoValido(d.codigo, "DON", 3) ||
            repetidoDonacion(v, n, d.codigo) ||
            !fechaValida(d.fecha) || !fechaNoFutura(d.fecha) ||
            !hayLetra(d.concepto) ||
            (!iguales(d.tipo, "P") && !iguales(d.tipo, "E")) ||
            !soloNumeros(d.documento)) {
            estado = -1;
        } else {
            d.valor = atoll(valor);
            v[n++] = d;
            estado = leerCampo(archivo, d.codigo, 15);
        }
    }
    fclose(archivo);
    if (estado == -1) return -1;
    np = cargarPersonas(personas);
    ne = cargarEmpresas(empresas);
    if (np < 0 || ne < 0) return -1;
    for (i = 0; i < n; i++) {
        existe = 0;
        if (iguales(v[i].tipo, "P")) {
            int j;
            for (j = 0; j < np; j++)
                if (iguales(personas[j].cedula, v[i].documento)) existe = 1;
        } else {
            int j;
            for (j = 0; j < ne; j++)
                if (iguales(empresas[j].nit, v[i].documento)) existe = 1;
        }
        if (!existe) return -1;
    }
    if (validarRelacionesDonacion(v, n) != 1) return -1;
    return n;
}

int agregarDonacion(struct Donacion d) {
    FILE *donaciones = fopen("donaciones.txt", "a");
    FILE *relaciones;
    int correcto;
    if (donaciones == NULL) {
        mensajeError("No se pudo abrir donaciones.txt.\n");
        return 0;
    }
    relaciones = fopen("donaciones_entidades.txt", "a");
    if (relaciones == NULL) {
        fclose(donaciones);
        mensajeError("No se pudo abrir donaciones_entidades.txt.\n");
        return 0;
    }
    correcto = fprintf(donaciones, "%s\n%s\n%s\n%s\n%lld\n%s\n",
                      d.codigo, d.fecha, d.tipo, d.documento, d.valor, d.concepto) > 0;
    if (fprintf(relaciones, "%s\n%s\n", d.codigo, d.nitEntidad) < 0) correcto = 0;
    if (fclose(donaciones) != 0) correcto = 0;
    if (fclose(relaciones) != 0) correcto = 0;
    if (!correcto) {
        mensajeError("No se pudo completar el registro de la donacion y su entidad.\n");
        return 0;
    }
    mensajeExito("Donacion registrada.\n");
    return 1;
}
