#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include <stdio.h>
#include "estructuras.h"

int leerCampo(FILE *archivo, char destino[], int tam);
int existeDepartamento(char codigo[]);
int existeMunicipio(char codigo[]);
void mostrarMunicipios();
int leerMunicipio(char destino[]);

int cargarDepartamentos(struct Departamento v[]);
void guardarDepartamentos(struct Departamento v[], int n);

int cargarMunicipios(struct Municipio v[]);
void guardarMunicipios(struct Municipio v[], int n);

int cargarEmpresas(struct Empresa v[]);
void agregarEmpresa(struct Empresa e);
void guardarEmpresas(struct Empresa v[], int n);

int cargarDonaciones(struct Donacion v[]);
void agregarDonacion(struct Donacion d);

int cargarPersonas(struct Persona v[]);
void agregarPersona(struct Persona p);
void guardarPersonas(struct Persona v[], int n);

int cargarEntidades(struct Entidad v[]);
void agregarEntidad(struct Entidad e);
void guardarEntidades(struct Entidad v[], int n);

#endif
