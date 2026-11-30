#ifndef FUNCIONES_H
#define FUNCIONES_H

void leerLinea(char mensaje[], char destino[], int tam);
int leer(char mensaje[], char destino[], int tam);
void avisoCancelar();
int iguales(char a[], char b[]);
int soloNumeros(char texto[]);
int soloLetras(char texto[]);
int leerOpcion();
int leerNumero(char mensaje[], char destino[], int tam);
int leerNombre(char mensaje[], char destino[], int tam);
int fechaValida(char fecha[]);
int leerFecha(char mensaje[], char destino[]);
void menuPrincipal();

#endif
