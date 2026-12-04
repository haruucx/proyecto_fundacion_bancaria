#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entregas.h"
#include "archivos.h"
#include "funciones.h"

static int existeEntidadEntrega(char nit[]);

int cargarEntregas(struct Entrega v[]) {
    FILE *f=fopen("entregas.txt","r");
    struct Entrega e;
    char valor[20];
    int n=0, estado;
    if(!f) return 0;
    estado=leerCampo(f,e.codigo,15);
    while(estado==1) {
        if(n==MAX || leerCampo(f,e.fecha,11)!=1 ||
           leerCampo(f,e.nitEntidad,20)!=1 || leerCampo(f,valor,20)!=1 ||
           leerCampo(f,e.concepto,100)!=1 || !codigoValido(e.codigo,"ENT",3) ||
           !fechaValida(e.fecha) || !fechaNoFutura(e.fecha) ||
           !soloNumeros(e.nitEntidad) || !valorValido(valor) ||
           !hayLetra(e.concepto) || existeEntidadEntrega(e.nitEntidad)!=1) { estado=-1; break; }
        { int j; for(j=0;j<n;j++) if(iguales(v[j].codigo,e.codigo)) { estado=-1; break; } }
        if(estado==-1) break;
        e.valor=atoll(valor);
        v[n++]=e;
        estado=leerCampo(f,e.codigo,15);
    }
    fclose(f);
    return estado==-1?-1:n;
}

static int existeEntidadEntrega(char nit[]) {
    struct Entidad e[MAX]; int i,n=cargarEntidades(e);
    if(n<0) return -1;
    for(i=0;i<n;i++) if(iguales(e[i].nit,nit)) return 1;
    return 0;
}

long long totalDonaciones(void) {
    struct Donacion d[MAX]; int i,n=cargarDonaciones(d); long long t=0;
    if(n<0) return -1;
    for(i=0;i<n;i++) t+=d[i].valor;
    return t;
}

long long totalEntregas(void) {
    struct Entrega e[MAX]; int i,n=cargarEntregas(e); long long t=0;
    if(n<0) return -1;
    for(i=0;i<n;i++) t+=e[i].valor;
    return t;
}

long long saldoDisponible(void) {
    long long i=totalDonaciones(), e=totalEntregas();
    if(i<0 || e<0 || e>i) return -1;
    return i-e;
}

int entidadTieneEntregas(char nit[]) {
    struct Entrega v[MAX];
    int n = cargarEntregas(v), i;
    if (n < 0) return -1;
    for (i = 0; i < n; i++) if (iguales(v[i].nitEntidad, nit)) return 1;
    return 0;
}

int municipioTieneEntregas(char codigo[]) {
    struct Entrega v[MAX];
    struct Entidad entidades[MAX];
    int n = cargarEntregas(v), ne = cargarEntidades(entidades), i, j;
    if (n < 0 || ne < 0) return -1;
    for (i = 0; i < n; i++)
        for (j = 0; j < ne; j++)
            if (iguales(v[i].nitEntidad, entidades[j].nit) &&
                iguales(entidades[j].municipio, codigo)) return 1;
    return 0;
}

void registrarEntrega(void) {
    struct Entrega v[MAX],e;
    struct Entidad entidades[MAX];
    char valor[20]; int n,ne,i,mayor=0,existe;
    tituloSeccion("REGISTRAR ENTREGA DE RECURSOS");
    avisoCancelar();
    n=cargarEntregas(v);
    if(n<0) { mensajeError("El archivo entregas.txt presenta errores.\n"); return; }
    if(n>=MAX) { mensajeAviso("No hay espacio para mas entregas.\n"); return; }
    for(i=0;i<n;i++) if(atoi(v[i].codigo+3)>mayor) mayor=atoi(v[i].codigo+3);
    if(mayor>=999) { mensajeAviso("Se alcanzo ENT999.\n"); return; }
    snprintf(e.codigo,sizeof(e.codigo),"ENT%03d",mayor+1);
    mensajeInfo("Codigo: %s\n",e.codigo);
    ne=cargarEntidades(entidades);
    if(ne<=0) { mensajeAviso("No hay entidades registradas.\n"); return; }
    for(i=0;i<ne;i++) printf("%s - %s\n",entidades[i].nit,entidades[i].nombre);
    if(!leerNumero("Ingrese NIT de la entidad: ",e.nitEntidad,20)) return;
    existe=existeEntidadEntrega(e.nitEntidad);
    if(existe!=1) { mensajeError("La entidad no existe o sus datos presentan errores.\n"); return; }
    if(!leerFecha("Ingrese fecha (AAAA-MM-DD): ",e.fecha)) return;
    if(!leerValor("Ingrese valor de la entrega: ",valor,20,&e.valor)) return;
    if(!leerTexto("Ingrese concepto o recurso entregado: ",e.concepto,100)) return;
    {
        long long saldo=saldoDisponible();
        FILE *f;
        if(saldo<0) { mensajeError("No se pudo calcular el saldo. Revise los movimientos.\n"); return; }
        if(e.valor>saldo) { mensajeError("Saldo insuficiente. Disponible: $%lld\n",saldo); return; }
        f=fopen("entregas.txt","a");
        if(!f) { mensajeError("No se pudo abrir entregas.txt.\n"); return; }
        existe = fprintf(f,"%s\n%s\n%s\n%lld\n%s\n",e.codigo,e.fecha,e.nitEntidad,e.valor,e.concepto)>0;
        if(fclose(f)!=0) existe=0;
        if(!existe) { mensajeError("No se pudo guardar la entrega.\n"); return; }
    }
    mensajeExito("Entrega registrada correctamente.\n");
}

void consultarEntregas(int publico) {
    struct Entrega v[MAX]; struct Entidad es[MAX]; int n,i,j,ne;
    tituloSeccion("CONSULTA DE ENTREGAS");
    n=cargarEntregas(v); ne=cargarEntidades(es);
    if(n<0) { mensajeError("Error leyendo entregas.txt.\n"); return; }
    if(n==0) { mensajeAviso("No hay entregas registradas.\n"); return; }
    for(i=0;i<n;i++) {
        printf("\nCodigo: %s\nFecha: %s\n",v[i].codigo,v[i].fecha);
        for(j=0;j<ne;j++) if(iguales(es[j].nit,v[i].nitEntidad)) printf("Entidad: %s\n",es[j].nombre);
        if(!publico) printf("NIT: %s\n",v[i].nitEntidad);
        printf("Valor: $%lld\nConcepto: %s\n",v[i].valor,v[i].concepto);
    }
}

void consultarSaldo(void) {
    long long i=totalDonaciones(),e=totalEntregas(),s;
    tituloSeccion("INGRESOS, EGRESOS Y SALDO");
    if(i<0 || e<0 || e>i) { mensajeError("No se puede calcular el saldo: revise los archivos financieros.\n"); return; }
    s=i-e;
    printf("Ingresos: $%lld\nEgresos: $%lld\n",i,e);
    colorTexto(10); printf("Saldo disponible: $%lld\n",s); colorTexto(7);
}
