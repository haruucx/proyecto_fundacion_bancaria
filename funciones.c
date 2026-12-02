#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "funciones.h"
#include "personas.h"
#include "empresas.h"
#include "entidades.h"
#include "departamentos.h"
#include "municipios.h"
#include "donaciones.h"

/* Lee una linea completa. Se puede borrar con Retroceso antes de Enter */
void leerLinea(char mensaje[], char destino[], int tam) {
    char texto[200];
    int valido = 0;
    int i, largo, c;

    do {
        printf("%s", mensaje);
        if (scanf(" %199[^\n]", texto) != 1) {
            exit(0);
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
            printf("El texto es demasiado largo.\n");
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
        printf("Operacion cancelada.\n");
        return 0;
    }

    strcpy(destino, texto);
    return 1;
}

void avisoCancelar() {
    printf("\n(Escriba 0 y presione Enter para cancelar)\n");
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

/* Solo letras y espacios. Los caracteres con tilde o enie (bytes no ASCII)
   se aceptan como letras, asi "Jose Munoz" y "Jose Munoz" con tildes son validos */
int soloLetras(char texto[]) {
    int i;
    int letras = 0;

    for (i = 0; texto[i] != '\0'; i++) {
        if ((texto[i] >= 'a' && texto[i] <= 'z') ||
            (texto[i] >= 'A' && texto[i] <= 'Z') ||
            (unsigned char)texto[i] >= 128) {
            letras++;
        } else if (texto[i] != ' ') {
            return 0;
        }
    }

    if (letras == 0) {
        return 0;
    }

    return 1;
}

int leerOpcion() {
    char texto[200];

    leerLinea("Ingrese una opcion: ", texto, 200);

    if (soloNumeros(texto) && strlen(texto) == 1) {
        return texto[0] - '0';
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
            printf("Ingrese solamente numeros.\n");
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
            printf("Ingrese solamente letras y espacios.\n");
        }
    } while (valido == 0);

    return 1;
}

/* Retorna 1 si el texto tiene al menos una letra */
int hayLetra(char texto[]) {
    int i;

    for (i = 0; texto[i] != '\0'; i++) {
        if ((texto[i] >= 'a' && texto[i] <= 'z') ||
            (texto[i] >= 'A' && texto[i] <= 'Z') ||
            (unsigned char)texto[i] >= 128) {
            return 1;
        }
    }

    return 0;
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
            printf("Ingrese un texto valido: debe contener letras.\n");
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
            printf("El valor no puede ser negativo.\n");
        } else if (!soloNumeros(destino)) {
            printf("Ingrese solamente numeros, sin letras, puntos ni comas.\n");
        } else if ((int)strlen(destino) > MAX_DIGITOS_VALOR) {
            printf("El valor es demasiado grande (maximo %d digitos).\n", MAX_DIGITOS_VALOR);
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
            printf("Fecha no valida. Use AAAA-MM-DD.\n");
        } else if (!fechaNoFutura(destino)) {
            printf("La fecha no puede ser posterior a hoy.\n");
            valida = 0;
        }
    } while (valida == 0);

    return 1;
}

void menuAdministrador() {
    int op;

    do {
        system("cls");
        printf("\n============================================\n");
        printf("              ADMINISTRADOR\n");
        printf("============================================\n");
        printf("  1. Gestion de personas\n");
        printf("  2. Gestion de empresas donantes\n");
        printf("  3. Gestion de entidades beneficiarias\n");
        printf("  4. Gestion de departamentos\n");
        printf("  5. Gestion de municipios\n");
        printf("  6. Registrar donacion\n");
        printf("  7. Desglosar donaciones\n");
        printf("  0. Regresar\n");
        printf("--------------------------------------------\n");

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
            case 0:
                break;
            default:
                printf("\nOpcion no valida.\n");
                system("pause");
        }
    } while (op != 0);
}

void menuContador() {
    int op;

    do {
        system("cls");
        printf("\n============================================\n");
        printf("                CONTADOR\n");
        printf("============================================\n");
        printf("  1. Registrar donacion\n");
        printf("  2. Desglosar donaciones\n");
        printf("  0. Regresar\n");
        printf("--------------------------------------------\n");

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
            case 0:
                break;
            default:
                printf("\nOpcion no valida.\n");
                system("pause");
        }
    } while (op != 0);
}

void menuPublico() {
    int op;

    do {
        system("cls");
        printf("\n============================================\n");
        printf("             CONSULTA PUBLICA\n");
        printf("============================================\n");
        printf("  1. Desglosar donaciones\n");
        printf("  2. Mostrar departamentos\n");
        printf("  3. Mostrar municipios\n");
        printf("  0. Regresar\n");
        printf("--------------------------------------------\n");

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
            case 0:
                break;
            default:
                printf("\nOpcion no valida.\n");
                system("pause");
        }
    } while (op != 0);
}

void menuPrincipal() {
    int op;

    system("color 0B"); /* letras de color en la consola de Windows */

    do {
        system("cls");
        printf("\n============================================\n");
        printf("       FUNDACION COLOMBIA SOLIDARIA\n");
        printf("============================================\n");
        printf("  1. Administrador\n");
        printf("  2. Contador\n");
        printf("  3. Consulta publica\n");
        printf("  0. Salir\n");
        printf("--------------------------------------------\n");

        op = leerOpcion();

        switch (op) {
            case 1:
                menuAdministrador();
                break;
            case 2:
                menuContador();
                break;
            case 3:
                menuPublico();
                break;
            case 0:
                break;
            default:
                printf("\nOpcion no valida.\n");
                system("pause");
        }
    } while (op != 0);
}
