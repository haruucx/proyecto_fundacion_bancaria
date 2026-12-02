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
int letraEspecial(char texto[], int i);
int hayLetra(char texto[]);
int leerTexto(char mensaje[], char destino[], int tam);
int valorValido(char texto[]);
int leerValor(char mensaje[], char destino[], int tam, long long *valor);
int codigoValido(char codigo[], char prefijo[], int digitos);
int fechaNoFutura(char fecha[]);
int fechaValida(char fecha[]);
int leerFecha(char mensaje[], char destino[]);
int leerClave(char clave[], int tam);
int iniciarSesion();
void colorTexto(int color);
void mensajeError(const char formato[], ...);
void mensajeExito(const char formato[], ...);
void mensajeAviso(const char formato[], ...);
void mensajeInfo(const char formato[], ...);
void tituloSeccion(const char titulo[]);
void encabezado(char titulo[], char perfil[]);
void opcionMenu(char numero[], char descripcion[]);
void pieMenu();
void menuPrincipal();

#endif
