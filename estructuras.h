#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#define MAX 100

struct Persona {
    char cedula[20];
    char nombre[60];
    char municipio[10];
    char telefono[20];
};

struct Departamento {
    char codigo[10];
    char nombre[40];
};

struct Municipio {
    char codigo[10];
    char nombre[40];
    char departamento[10];
};

struct Empresa {
    char nit[20];
    char razonSocial[60];
    char sector[40];
    char municipio[10];
};

struct Donacion {
    char codigo[15];
    char fecha[11];
    char tipo[2];
    char documento[20];
    long long valor;
    char concepto[100];
    char nitEntidad[20];
};

struct Entidad {
    char nit[20];
    char nombre[60];
    char municipio[10];
    char tipoAyuda[50];
    char representante[60];
};

struct Entrega { char codigo[15]; char fecha[11]; char nitEntidad[20]; long long valor; char concepto[100]; };
struct Usuario { char usuario[30]; char clave[30]; int perfil; };

#endif
