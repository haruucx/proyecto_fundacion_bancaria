#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usuarios.h"
#include "funciones.h"
#include "estructuras.h"

static void inicializarUsuarios(void) {
    FILE *f=fopen("usuarios.txt","r");
    if(f) { fclose(f); return; }
    f=fopen("usuarios.txt","w");
    if(!f) return;
    fprintf(f,"admin\nadmin123\n1\ncontador\ncont123\n2\n");
    fclose(f);
}
static int cargarUsuarios(struct Usuario v[]) {
    FILE *f; int n=0,estado;
    inicializarUsuarios(); f=fopen("usuarios.txt","r"); if(!f)return -1;
    while(n<MAX && (estado=fscanf(f,"%29s%29s%d",v[n].usuario,v[n].clave,&v[n].perfil))==3) {
        if(v[n].perfil!=1 && v[n].perfil!=2) { fclose(f); return -1; }
        n++;
    }
    if(!feof(f)) { fclose(f); return -1; }
    fclose(f); return n;
}
int validarCredenciales(char usuario[],char clave[]) {
    struct Usuario v[MAX]; int n=cargarUsuarios(v),i;
    if(n<0)return 0;
    for(i=0;i<n;i++) if(iguales(v[i].usuario,usuario)&&iguales(v[i].clave,clave))return v[i].perfil;
    return 0;
}
static int guardarUsuarios(struct Usuario v[],int n) {
    FILE *f=fopen("usuarios.tmp","w"); int i;
    if(!f)return 0;
    for(i=0;i<n;i++) if(fprintf(f,"%s\n%s\n%d\n",v[i].usuario,v[i].clave,v[i].perfil)<0){fclose(f);remove("usuarios.tmp");return 0;}
    if(fclose(f)!=0){remove("usuarios.tmp");return 0;}
    remove("usuarios.bak");
    rename("usuarios.txt","usuarios.bak");
    if(rename("usuarios.tmp","usuarios.txt")!=0){rename("usuarios.bak","usuarios.txt");return 0;}
    remove("usuarios.bak"); return 1;
}
void menuUsuarios(void) {
    struct Usuario v[MAX],u; int n,op,i,existe;
    do {
        n=cargarUsuarios(v);
        system("cls");encabezado("ADMINISTRAR CREDENCIALES","ADMINISTRADOR");
        opcionMenu("1","Listar usuarios");opcionMenu("2","Crear usuario");opcionMenu("3","Eliminar usuario");opcionMenu("0","Regresar");pieMenu();
        op=leerOpcion();
        if(n<0){mensajeError("No se pudieron leer usuarios.txt.\n");system("pause");return;}
        switch(op) {
            case 1:
                for(i=0;i<n;i++) printf("%s - %s\n",v[i].usuario,v[i].perfil==1?"Administrador":"Contador");
                system("pause");break;
            case 2:
                if(n>=MAX){mensajeAviso("No hay espacio para mas usuarios.\n");break;}
                if(!leer("Ingrese nombre de usuario: ",u.usuario,30))break;
                existe=0;for(i=0;i<n;i++)if(iguales(v[i].usuario,u.usuario))existe=1;
                if(existe){mensajeError("El usuario ya existe.\n");break;}
                if(!leer("Ingrese clave: ",u.clave,30))break;
                printf("1. Administrador\n2. Contador\n");
                u.perfil=leerOpcion();if(u.perfil!=1&&u.perfil!=2){mensajeError("Perfil no valido.\n");break;}
                v[n++]=u;if(guardarUsuarios(v,n))mensajeExito("Usuario creado.\n");else mensajeError("No se pudo guardar.\n");
                system("pause");break;
            case 3:
                if(!leer("Usuario que desea eliminar: ",u.usuario,30))break;
                existe=-1;for(i=0;i<n;i++)if(iguales(v[i].usuario,u.usuario))existe=i;
                if(existe<0){mensajeAviso("Usuario no encontrado.\n");break;}
                if(v[existe].perfil==1&&iguales(v[existe].usuario,"admin")){mensajeError("No se puede eliminar el administrador principal.\n");break;}
                for(i=existe;i<n-1;i++)v[i]=v[i+1];
                if(guardarUsuarios(v,n-1))mensajeExito("Usuario eliminado.\n");else mensajeError("No se pudo guardar.\n");
                system("pause");break;
            case 0:break;
            default:mensajeError("Opcion no valida.\n");system("pause");
        }
    }while(op!=0);
}
