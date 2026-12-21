#ifndef __FDCAD__
#define __FDCAD__

#include<stdlib.h>
#include<string.h>

#include "b_e_m.c"

char directorio_de_trabajo[256];

//Declaraci¢n de funciones
char *asigna_y_copia_nombre(const char *nombre);
int lee_directorio_de_trabajo(char *_directorio_de_trabajo, const char *cad);
int carga_directorio_de_trabajo(const char *cad);
int divide_cadena_en_directorio_y_nombre(char *dir, char *nom,
                                         const char *cad);
int cambia_el_directorio(char *directorio);




char *asigna_y_copia_nombre(const char *nombre)
{
   char *p;

   p=_calloc(strlen(nombre)+1,sizeof(char),"10");
   strcpy(p,nombre);

   return p;
}

//////////////////////////////////////////////////////////////////////////////
/////////////////////////////// DIRECTORIO ///////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
int lee_directorio_de_trabajo(char *_directorio_de_trabajo, const char *cad)
{
   int i,barra;

   for(i=0;(i<255)&&(cad[i]!='\0');i++){
    _directorio_de_trabajo[i]=cad[i];
    if((cad[i]=='\\')||(cad[i]=='/')) barra=i;
   }
   _directorio_de_trabajo[barra+1]='\0';

   return 0;
}

int carga_directorio_de_trabajo(const char *cad)
{
   lee_directorio_de_trabajo(directorio_de_trabajo,cad);

   return 0;
}

int divide_cadena_en_directorio_y_nombre(char *dir, char *nom,
                                         const char *cad)
{
   int i,j;
   int encuentra_barra=0,ultima_barra=0;

   for(i=0;(i<80)&&(cad[i]!='\0');i++){
    if((cad[i]=='\\')||(cad[i]=='/')){
     encuentra_barra=1;
     ultima_barra=i;
    }
   }
   if(encuentra_barra){
    for(i=0;(i<=ultima_barra)&&(cad[i]!='\0');i++){
     dir[i]=cad[i];
     dir[i+1]='\0';
    }
    for(j=0;(i<80)&&(cad[i]!='\0');i++,j++){
     nom[j]=cad[i];
     nom[j+1]='\0';
    }
   }
   else{
    strcpy(nom,cad);
   }
   return 0;
}

int cambia_el_directorio(char *directorio)
{
   char cad[256]="";

   strcpy(cad,directorio_de_trabajo);
   strcat(cad,directorio);
   chdir(cad);

   return 0;
}
#endif
