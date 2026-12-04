#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>
#include <stdarg.h>
#include "funciones.h"
#include "personas.h"
#include "empresas.h"
#include "entidades.h"
#include "departamentos.h"
#include "municipios.h"
#include "donaciones.h"
#include "entregas.h"
#include "informes.h"
#include "usuarios.h"

/* Lee una linea completa. Se puede borrar con Retroceso antes de Enter */
void leerLinea(char mensaje[], char destino[], int tam) {
    char texto[200];
    int valido = 0;
    int i, largo, c;

    do {
        colorTexto(11);
        printf("%s", mensaje);
        colorTexto(7);
        if (scanf(" %199[^\n]", texto) != 1) {
            /* Fin de la entrada: se trata como "0" (cancelar/regresar)
               para que el programa termine ordenadamente */
            printf("\n");
            strcpy(destino, "0");
            return;
        }

        largo = strlen(texto);
        c = getchar();

        if (c != '\n' && c != EOF) {
            largo = 200;
            while (c != '\n' && c != EOF) {
                c = getchar();
            }
        }

        if (largo >= tam) {
            mensajeError("El texto es demasiado largo.\n");
        } else {
            for (i = 0; i <= largo; i++) {
                destino[i] = texto[i];
            }
            valido = 1;
        }
    } while (valido == 0);
}

/* Retorna 0 si el usuario escribe 0 para cancelar. En ese caso no cambia destino */
int leer(char mensaje[], char destino[], int tam) {
    char texto[200];

    leerLinea(mensaje, texto, tam);

    if (strcmp(texto, "0") == 0) {
        mensajeAviso("Operacion cancelada.\n");
        return 0;
    }

    strcpy(destino, texto);
    return 1;
}

void avisoCancelar() {
    mensajeAviso("(Escriba 0 y presione Enter para cancelar)\n");
}

int iguales(char a[], char b[]) {
    int i = 0;

    while (a[i] != '\0' && a[i] == b[i]) {
        i++;
    }

    if (a[i] == b[i]) {
        return 1;
    }

    return 0;
}

int soloNumeros(char texto[]) {
    int i;

    for (i = 0; texto[i] != '\0'; i++) {
        if (texto[i] < '0' || texto[i] > '9') {
            return 0;
        }
    }

    if (i == 0) {
        return 0;
    }

    return 1;
}

/* Si en la posicion i hay una letra con tilde, dieresis o enie, retorna cuantos
   bytes ocupa (1 o 2); si no, retorna 0. Se aceptan solo estas letras:
   aeiou con tilde, u con dieresis y n con tilde, en mayuscula y minuscula.
   Codificaciones: UTF-8, Latin-1/Windows-1252 y la consola de Windows (CP850) */
int letraEspecial(char texto[], int i) {
    unsigned char c = (unsigned char)texto[i];
    unsigned char d = (unsigned char)texto[i] == 0xC3 ? (unsigned char)texto[i + 1] : 0;
    unsigned char utf8[] = {0xA1, 0xA9, 0xAD, 0xB3, 0xBA, 0xBC, 0xB1,
                            0x81, 0x89, 0x8D, 0x93, 0x9A, 0x9C, 0x91};
    unsigned char simple[] = {0xC1, 0xC9, 0xCD, 0xD3, 0xDA, 0xDC, 0xD1,
                              0xE1, 0xE9, 0xED, 0xF3, 0xFA, 0xFC, 0xF1,
                              0xA0, 0x82, 0xA1, 0xA2, 0xA3, 0x81, 0xA4,
                              0xA5, 0xB5, 0x90, 0xD6, 0xE0, 0x9A};
    unsigned int k;

    if (c == 0xC3) {
        for (k = 0; k < sizeof(utf8); k++) {
            if (d == utf8[k]) {
                return 2;
            }
        }
        return 0;
    }

    for (k = 0; k < sizeof(simple); k++) {
        if (c == simple[k]) {
            return 1;
        }
    }

    return 0;
}

/* Retorna 1 si el texto tiene al menos una letra */
int hayLetra(char texto[]) {
    int i;

    for (i = 0; texto[i] != '\0'; i++) {
        if ((texto[i] >= 'a' && texto[i] <= 'z') ||
            (texto[i] >= 'A' && texto[i] <= 'Z') ||
            letraEspecial(texto, i) > 0) {
            return 1;
        }
    }

    return 0;
}

/* Solo letras (con tildes y enie) y espacios; al menos una letra */
int soloLetras(char texto[]) {
    int i = 0;
    int letras = 0;
    int bytes;

    while (texto[i] != '\0') {
        bytes = letraEspecial(texto, i);

        if ((texto[i] >= 'a' && texto[i] <= 'z') ||
            (texto[i] >= 'A' && texto[i] <= 'Z')) {
            letras++;
            i++;
        } else if (bytes > 0) {
            letras++;
            i += bytes;
        } else if (texto[i] == ' ') {
            i++;
        } else {
            return 0;
        }
    }

    return letras > 0;
}

int leerOpcion() {
    char texto[200];

    leerLinea("Ingrese una opcion: ", texto, 200);

    if (soloNumeros(texto) && strlen(texto) <= 2) {
        return atoi(texto);
    }

    return -1;
}

int leerNumero(char mensaje[], char destino[], int tam) {
    int valido;

    do {
        if (!leer(mensaje, destino, tam)) {
            return 0;
        }

        valido = soloNumeros(destino);
        if (valido == 0) {
            mensajeError("Ingrese solamente numeros.\n");
        }
    } while (valido == 0);

    return 1;
}

int leerNombre(char mensaje[], char destino[], int tam) {
    int valido;

    do {
        if (!leer(mensaje, destino, tam)) {
            return 0;
        }

        valido = soloLetras(destino);
        if (valido == 0) {
            mensajeError("Ingrese solamente letras y espacios.\n");
        }
    } while (valido == 0);

    return 1;
}

/* Texto descriptivo (razon social, sector, tipo de ayuda, concepto...).
   Permite numeros y signos, pero debe contener al menos una letra */
int leerTexto(char mensaje[], char destino[], int tam) {
    int valido;

    do {
        if (!leer(mensaje, destino, tam)) {
            return 0;
        }

        valido = hayLetra(destino);
        if (valido == 0) {
            mensajeError("Ingrese un texto valido: debe contener letras.\n");
        }
    } while (valido == 0);

    return 1;
}

#define MAX_DIGITOS_VALOR 12

/* Retorna 1 si es un valor monetario correcto: solo digitos, mayor que cero
   y de maximo 12 digitos (asi nunca desborda long long) */
int valorValido(char texto[]) {
    int i = 0;

    if (!soloNumeros(texto) || (int)strlen(texto) > MAX_DIGITOS_VALOR) {
        return 0;
    }

    while (texto[i] == '0') {
        i++;
    }

    return texto[i] != '\0';
}

/* Valor monetario: solo digitos, mayor que cero, sin letras ni negativos */
int leerValor(char mensaje[], char destino[], int tam, long long *valor) {
    int valido;

    do {
        valido = 0;

        if (!leer(mensaje, destino, tam)) {
            return 0;
        }

        if (destino[0] == '-') {
            mensajeError("El valor no puede ser negativo.\n");
        } else if (!soloNumeros(destino)) {
            mensajeError("Ingrese solamente numeros, sin letras, puntos ni comas.\n");
        } else if ((int)strlen(destino) > MAX_DIGITOS_VALOR) {
            mensajeError("El valor es demasiado grande (maximo %d digitos).\n", MAX_DIGITOS_VALOR);
        } else if (!valorValido(destino)) {
            printf("El valor debe ser mayor que cero.\n");
        } else {
            valido = 1;
        }
    } while (valido == 0);

    *valor = atoll(destino);
    return 1;
}

/* Valida un codigo con el formato PREFIJO + digitos, por ejemplo DON023 */
int codigoValido(char codigo[], char prefijo[], int digitos) {
    int i;
    int largoPrefijo = strlen(prefijo);

    if ((int)strlen(codigo) != largoPrefijo + digitos) {
        return 0;
    }

    if (strncmp(codigo, prefijo, largoPrefijo) != 0) {
        return 0;
    }

    for (i = largoPrefijo; codigo[i] != '\0'; i++) {
        if (codigo[i] < '0' || codigo[i] > '9') {
            return 0;
        }
    }

    return 1;
}

/* Valida el formato AAAA-MM-DD y que la fecha exista */
int fechaValida(char fecha[]) {
    int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int i, anio, mes, dia;

    if (strlen(fecha) != 10 || fecha[4] != '-' || fecha[7] != '-') {
        return 0;
    }

    for (i = 0; i < 10; i++) {
        if (i != 4 && i != 7 && (fecha[i] < '0' || fecha[i] > '9')) {
            return 0;
        }
    }

    anio = atoi(fecha);
    mes = atoi(fecha + 5);
    dia = atoi(fecha + 8);

    if (anio < 1900 || mes < 1 || mes > 12) {
        return 0;
    }

    if ((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0) {
        dias[1] = 29;
    }

    return dia >= 1 && dia <= dias[mes - 1];
}

/* Retorna 1 si la fecha (ya valida) no es posterior a hoy.
   Como AAAA-MM-DD, comparar el texto equivale a comparar las fechas */
int fechaNoFutura(char fecha[]) {
    char hoy[11];
    time_t t = time(NULL);
    struct tm *ahora = localtime(&t);

    if (ahora == NULL) {
        return 1;
    }

    strftime(hoy, sizeof(hoy), "%Y-%m-%d", ahora);
    return strcmp(fecha, hoy) <= 0;
}

int leerFecha(char mensaje[], char destino[]) {
    int valida;

    do {
        if (!leer(mensaje, destino, 11)) {
            return 0;
        }

        valida = fechaValida(destino);

        if (valida == 0) {
            mensajeError("Fecha no valida. Use AAAA-MM-DD.\n");
        } else if (!fechaNoFutura(destino)) {
            mensajeError("La fecha no puede ser posterior a hoy.\n");
            valida = 0;
        }
    } while (valida == 0);

    return 1;
}

void colorTexto(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void mensajeError(const char formato[], ...) {
    va_list args;
    colorTexto(12);
    printf("\n  [ERROR] ");
    va_start(args, formato);
    vprintf(formato, args);
    va_end(args);
    colorTexto(7);
}

void mensajeExito(const char formato[], ...) {
    va_list args;
    colorTexto(10);
    printf("\n  [OK] ");
    va_start(args, formato);
    vprintf(formato, args);
    va_end(args);
    colorTexto(7);
}

void mensajeAviso(const char formato[], ...) {
    va_list args;
    colorTexto(14);
    printf("\n  [AVISO] ");
    va_start(args, formato);
    vprintf(formato, args);
    va_end(args);
    colorTexto(7);
}

void mensajeInfo(const char formato[], ...) {
    va_list args;
    colorTexto(11);
    va_start(args, formato);
    vprintf(formato, args);
    va_end(args);
    colorTexto(7);
}

void tituloSeccion(const char titulo[]) {
    colorTexto(11);
    printf("\n  +--------------------------------------------------+\n");
    printf("  | %-48.48s |\n", titulo);
    printf("  +--------------------------------------------------+\n");
    colorTexto(7);
}

void encabezado(char titulo[], char perfil[]) {
    colorTexto(11);
    printf("\n  +--------------------------------------------------+\n");
    printf("  |          FUNDACION COLOMBIA SOLIDARIA            |\n");
    printf("  |         Gestion de donaciones y ayudas           |\n");
    printf("  +--------------------------------------------------+\n");
    colorTexto(15);
    printf("\n  %s\n", titulo);
    colorTexto(10);
    printf("  Bienvenido: %s\n", perfil);
    colorTexto(8);
    printf("  VERSION 11\n");
    printf("  ----------------------------------------------------\n");
    colorTexto(7);
}

void opcionMenu(char numero[], char descripcion[]) {
    colorTexto(11);
    printf("  [%s]", numero);
    colorTexto(7);
    printf("  %s\n", descripcion);
}

void pieMenu() {
    colorTexto(8);
    printf("  ----------------------------------------------------\n");
    colorTexto(14);
    printf("  Seleccione una opcion\n");
    colorTexto(7);
}

void menuAdministrador() {
    int op;

    do {
        system("cls");
        encabezado("MENU DE ADMINISTRADOR", "ADMINISTRADOR");
        opcionMenu("01", "Gestion de personas");
        opcionMenu("02", "Gestion de empresas donantes");
        opcionMenu("03", "Gestion de entidades beneficiarias");
        opcionMenu("04", "Gestion de departamentos");
        opcionMenu("05", "Gestion de municipios");
        opcionMenu("06", "Registrar donacion");
        opcionMenu("07", "Desglosar donaciones");
        opcionMenu("08", "Porcentaje de apoyos por departamento");
        opcionMenu("09", "Registrar entrega de recursos");
        opcionMenu("10", "Consultar entregas");
        opcionMenu("11", "Informes y estadisticas");
        opcionMenu("12", "Administrar credenciales");
        opcionMenu("00", "Cerrar sesion");
        pieMenu();

        op = leerOpcion();

        switch (op) {
            case 1:
                menuPersonas();
                break;
            case 2:
                menuEmpresas();
                break;
            case 3:
                menuEntidades();
                break;
            case 4:
                menuDepartamentos();
                break;
            case 5:
                menuMunicipios();
                break;
            case 6:
                registrarDonacion();
                system("pause");
                break;
            case 7:
                desglosarDonaciones(0);
                system("pause");
                break;
            case 8:
                porcentajeApoyosDepartamentos();
                system("pause");
                break;
            case 9:
                registrarEntrega(); system("pause"); break;
            case 10:
                consultarEntregas(0); system("pause"); break;
            case 11:
                menuInformes(0); break;
            case 12:
                menuUsuarios(); break;
            case 0:
                break;
            default:
                mensajeError("\\nOpcion no valida.\\n");
                system("pause");
        }
    } while (op != 0);
}

void menuContador() {
    int op;

    do {
        system("cls");
        encabezado("MENU DE CONTADOR", "CONTADOR");
        opcionMenu("01", "Registrar donacion");
        opcionMenu("02", "Consultar donaciones");
        opcionMenu("03", "Registrar entrega de recursos");
        opcionMenu("04", "Consultar entregas");
        opcionMenu("05", "Consultar ingresos, egresos y saldo");
        opcionMenu("06", "Generar informes");
        opcionMenu("00", "Cerrar sesion");
        pieMenu();

        op = leerOpcion();

        switch (op) {
            case 1:
                registrarDonacion();
                system("pause");
                break;
            case 2:
                desglosarDonaciones(0);
                system("pause");
                break;
            case 3: registrarEntrega(); system("pause"); break;
            case 4: consultarEntregas(0); system("pause"); break;
            case 5: consultarSaldo(); system("pause"); break;
            case 6: menuInformes(0); break;
            case 0:
                break;
            default:
                mensajeError("\\nOpcion no valida.\\n");
                system("pause");
        }
    } while (op != 0);
}

void menuPublico() {
    int op;

    do {
        system("cls");
        encabezado("MENU DE CONSULTA PUBLICA", "CONSULTA PUBLICA");
        opcionMenu("01", "Desglosar donaciones");
        opcionMenu("02", "Mostrar departamentos");
        opcionMenu("03", "Mostrar municipios");
        opcionMenu("04", "Porcentaje de apoyos por departamento");
        opcionMenu("05", "Consultar entregas de recursos");
        opcionMenu("06", "Consultar saldo disponible");
        opcionMenu("07", "Informes y estadisticas");
        opcionMenu("08", "Consultar empresas donantes");
        opcionMenu("09", "Consultar recursos por entidad");
        opcionMenu("00", "Salir de consulta");
        pieMenu();

        op = leerOpcion();

        switch (op) {
            case 1:
                desglosarDonaciones(1);
                system("pause");
                break;
            case 2:
                mostrarDepartamentos();
                system("pause");
                break;
            case 3:
                listarMunicipios();
                system("pause");
                break;
            case 4:
                porcentajeApoyosDepartamentos();
                system("pause");
                break;
            case 5:
                consultarEntregas(1);
                system("pause");
                break;
            case 6:
                consultarSaldo();
                system("pause");
                break;
            case 7:
                menuInformes(1);
                break;
            case 8:
                informeDonantes(1);
                system("pause");
                break;
            case 9:
                informeEntidades();
                system("pause");
                break;
            case 0:
                break;
            default:
                mensajeError("\nOpcion no valida.\n");
                system("pause");
        }
    } while (op != 0);
}

int leerClave(char clave[], int tam) {
    int c, i = 0;

    colorTexto(11);
    printf("Ingrese la clave: ");
    colorTexto(7);

    while (1) {
        c = getch();

        if (c == 13) {
            break;
        }

        if (c == 8) {
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (c >= 32 && c <= 126 && i < tam - 1) {
            clave[i] = (char)c;
            i++;
            printf("*");
        }
    }

    clave[i] = '\0';
    printf("\n");
    return i > 0;
}

int iniciarSesion() {
    char usuario[30], clave[30];
    int intento,perfil;
    for(intento=1;intento<=3;intento++) {
        system("cls");
        encabezado("INICIO DE SESION","USUARIO AUTORIZADO");
        if(!leer("Ingrese usuario: ",usuario,30)) return 0;
        if(!leerClave(clave,30)) { mensajeError("La clave no puede estar vacia.\n"); }
        else if((perfil=validarCredenciales(usuario,clave))!=0) return perfil;
        else mensajeError("Usuario o clave incorrectos. Intento %d de 3.\n",intento);
        system("pause");
    }
    return 0;
}

void menuPrincipal() {
    int op,perfil;
    system("color 07");
    do {
        system("cls");
        encabezado("FUNDACION COLOMBIA SOLIDARIA","SISTEMA DE GESTION");
        opcionMenu("1","Administrador");
        opcionMenu("2","Contador");
        opcionMenu("3","Consulta publica");
        opcionMenu("0","Salir");
        pieMenu();
        op=leerOpcion();
        switch(op) {
            case 1: perfil=iniciarSesion(); if(perfil==1) menuAdministrador(); else if(perfil) mensajeError("Perfil no autorizado.\n"); break;
            case 2: perfil=iniciarSesion(); if(perfil==2) menuContador(); else if(perfil) mensajeError("Perfil no autorizado.\\n"); break;
            case 3: menuPublico(); break;
            case 0: break;
            default: mensajeError("Opcion no valida.\n"); system("pause");
        }
    } while(op!=0);
}
