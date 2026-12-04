#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "informes.h"
#include "entregas.h"
#include "archivos.h"
#include "funciones.h"

struct Resumen { char id[20]; char nombre[60]; long long total; };
static int ordenAscendente = 0;
static int cmpResumen(const void *a,const void *b) {
    const struct Resumen *x=a,*y=b;
    if(x->total<y->total) return ordenAscendente ? -1 : 1;
    if(x->total>y->total) return ordenAscendente ? 1 : -1;
    return strcmp(x->nombre,y->nombre);
}

void informeDonantes(int publico) {
    struct Donacion d[MAX]; struct Persona p[MAX]; struct Empresa e[MAX];
    int nd=cargarDonaciones(d),np=cargarPersonas(p),ne=cargarEmpresas(e),i,j;
    long long total,personas=0;
    tituloSeccion("TOTAL DONADO POR PERSONA Y EMPRESA");
    if(nd<0||np<0||ne<0){mensajeError("Error leyendo archivos de donantes o donaciones.\n");return;}
    for(i=0;i<np;i++){
        total=0;
        for(j=0;j<nd;j++)if(d[j].tipo[0]=='P'&&iguales(d[j].documento,p[i].cedula))total+=d[j].valor;
        if(publico) personas+=total;
        else printf("PERSONA %-22s $%lld\n",p[i].nombre,total);
    }
    if(publico) printf("Total de donaciones de personas (datos personales reservados): $%lld\n",personas);
    for(i=0;i<ne;i++){
        total=0;
        for(j=0;j<nd;j++)if(d[j].tipo[0]=='E'&&iguales(d[j].documento,e[i].nit))total+=d[j].valor;
        printf("EMPRESA %-25s $%lld%s\n",e[i].razonSocial,total,total==0?" (SIN DONACIONES)":"");
    }
}
void informeEntidades(void) {
    struct Entidad e[MAX];struct Entrega t[MAX];int ne=cargarEntidades(e),nt=cargarEntregas(t),i,j;long long total;
    tituloSeccion("RECURSOS RECIBIDOS POR ENTIDAD");
    if(ne<0||nt<0){mensajeError("Error leyendo archivos.\n");return;}
    for(i=0;i<ne;i++){total=0;for(j=0;j<nt;j++)if(iguales(e[i].nit,t[j].nitEntidad))total+=t[j].valor;printf("%-25s $%lld\n",e[i].nombre,total);}
}
void rankingEmpresas(void) {
    struct Empresa e[MAX];struct Donacion d[MAX];struct Resumen *r;int ne=cargarEmpresas(e),nd=cargarDonaciones(d),i,j;
    tituloSeccion("RANKING DE EMPRESAS DONANTES");
    if(ne<0||nd<0){mensajeError("Error leyendo archivos.\n");return;}
    r=calloc(ne?ne:1,sizeof(*r));if(!r){mensajeError("Memoria insuficiente.\n");return;}
    for(i=0;i<ne;i++){strcpy(r[i].id,e[i].nit);strcpy(r[i].nombre,e[i].razonSocial);for(j=0;j<nd;j++)if(d[j].tipo[0]=='E'&&iguales(d[j].documento,e[i].nit))r[i].total+=d[j].valor;}
    qsort(r,ne,sizeof(*r),cmpResumen);for(i=0;i<ne;i++)printf("%d. %-25s $%lld\n",i+1,r[i].nombre,r[i].total);free(r);
}
void rankingEntidades(void) {
    struct Entidad e[MAX]; struct Entrega t[MAX]; struct Resumen *r;
    int ne=cargarEntidades(e), nt=cargarEntregas(t), i, j, op;
    tituloSeccion("RANKING DE ENTIDADES BENEFICIARIAS");
    if(ne<0||nt<0){mensajeError("Error leyendo archivos.\n");return;}
    opcionMenu("1","Ascendente (menor a mayor)");
    opcionMenu("2","Descendente (mayor a menor)");
    opcionMenu("0","Cancelar");
    op=leerOpcion();
    if(op==0)return;
    if(op!=1&&op!=2){mensajeError("Opcion no valida.\n");return;}
    ordenAscendente=(op==1);
    r=calloc(ne?ne:1,sizeof(*r));
    if(!r){mensajeError("Memoria insuficiente.\n");return;}
    for(i=0;i<ne;i++){
        strcpy(r[i].id,e[i].nit); strcpy(r[i].nombre,e[i].nombre);
        for(j=0;j<nt;j++)if(iguales(t[j].nitEntidad,e[i].nit))r[i].total+=t[j].valor;
    }
    qsort(r,ne,sizeof(*r),cmpResumen);
    for(i=0;i<ne;i++)printf("%d. %-25s $%lld\n",i+1,r[i].nombre,r[i].total);
    free(r);
}
void informeUbicacion(void) {
    struct Entrega t[MAX];struct Entidad e[MAX];struct Municipio m[MAX];struct Departamento d[MAX];
    int nt=cargarEntregas(t),ne=cargarEntidades(e),nm=cargarMunicipios(m),nd=cargarDepartamentos(d),i,j,k;long long total;
    tituloSeccion("RECURSOS ENTREGADOS POR MUNICIPIO Y DEPARTAMENTO");
    if(nt<0||ne<0||nm<0||nd<0){mensajeError("Error leyendo archivos.\n");return;}
    for(i=0;i<nm;i++){total=0;for(j=0;j<nt;j++)for(k=0;k<ne;k++)if(iguales(t[j].nitEntidad,e[k].nit)&&iguales(e[k].municipio,m[i].codigo))total+=t[j].valor;if(total)printf("Municipio %-20s $%lld\n",m[i].nombre,total);}
    for(i=0;i<nd;i++){total=0;for(j=0;j<nt;j++)for(k=0;k<ne;k++)if(iguales(t[j].nitEntidad,e[k].nit))for(int z=0;z<nm;z++)if(iguales(e[k].municipio,m[z].codigo)&&iguales(m[z].departamento,d[i].codigo))total+=t[j].valor;if(total)printf("Departamento %-20s $%lld\n",d[i].nombre,total);}
}
void histogramaDepartamentos(void) {
    struct Entrega t[MAX];struct Entidad e[MAX];struct Municipio m[MAX];struct Departamento d[MAX];
    int nt=cargarEntregas(t),ne=cargarEntidades(e),nm=cargarMunicipios(m),nd=cargarDepartamentos(d),i,j,k,z;long long total[MAX]={0},max=0;
    tituloSeccion("HISTOGRAMA DE RECURSOS ENTREGADOS");
    if(nt<0||ne<0||nm<0||nd<0){mensajeError("Error leyendo archivos.\n");return;}
    for(i=0;i<nt;i++)for(j=0;j<ne;j++)if(iguales(t[i].nitEntidad,e[j].nit))for(k=0;k<nm;k++)if(iguales(e[j].municipio,m[k].codigo))for(z=0;z<nd;z++)if(iguales(m[k].departamento,d[z].codigo)){total[z]+=t[i].valor;if(total[z]>max)max=total[z];}
    if(max==0){mensajeAviso("No hay entregas para graficar.\n");return;}
    for(i=0;i<nd;i++)if(total[i]){int barras=(int)(total[i]*40/max);printf("%-18s ",d[i].nombre);for(j=0;j<barras;j++)printf("#");printf(" $%lld\n",total[i]);}
}
void menuInformes(int publico) {
    int op;
    do {
        system("cls");encabezado("INFORMES Y ESTADISTICAS",publico?"CONSULTA PUBLICA":"USUARIO AUTORIZADO");
        opcionMenu("1","Ingresos, egresos y saldo");opcionMenu("2","Total donado por persona y empresa");
        opcionMenu("3","Total recibido por entidad");opcionMenu("4","Ranking de empresas donantes");
        opcionMenu("5","Ranking de entidades beneficiarias");opcionMenu("6","Recursos por municipio y departamento");
        opcionMenu("7","Histograma por departamento");opcionMenu("0","Regresar");pieMenu();op=leerOpcion();
        switch(op){case 1:consultarSaldo();break;case 2:informeDonantes(publico);break;case 3:informeEntidades();break;case 4:rankingEmpresas();break;case 5:rankingEntidades();break;case 6:informeUbicacion();break;case 7:histogramaDepartamentos();break;case 0:break;default:mensajeError("Opcion no valida.\n");}
        if(op!=0)system("pause");
    }while(op!=0);
}
