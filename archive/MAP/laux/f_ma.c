/*
  PRUEBA FUNCIONES DEL ARCHIVO "mapsfap.c"

  Autor: Diego Gerardo Larrosa
  Fecha: 09-06-2007
*/

#include "f_ma.h"
/*
int imprime_formato_de_dato(MAP_FORMATO_DE_DATO *fd)
{

   printf  ("\n FORMATO DE DATO:");
   printf("\n dato_patron: %d",fd->dato_patron);
   printf("\n dir_patron:  %d",fd->dir_patron);
   printf("\n tam:         %d",fd->tam);
   printf("\n coma:        %d",fd->coma);
}
*/
int imprime_formato_de_dato(MAP_FORMATO_DE_DATO *fd)
{
   printf("\nFD:");
   printf(" dato_patron: %6d, ",fd->dato_patron);
   printf(" dir_patron: %6d, ",fd->dir_patron);
   printf(" tam: %4d, ",fd->tam);
}


/*Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û */
/*
     SISTEMA PARA MOSTRAR EL CONTENIDO INTERMEDIO DE LOS AUXILIARES
     --------------------------------------------------------------
 Ordena y muestra una lista de auxiliares en la pantalla.

*/

//MA: muestra auxiliares

/* Etapas de las funciones */
/*
#define MAP_S_MA_COMIENZO  1
#define MAP_S_MA_MEDIO     2
#define MAP_S_MA_FIN       4
// Öndices
#define MAP_S_MA_DIR_IP    0// ¡ndice de la palabra a mostrar
#define MAP_S_MA_DIR_DC    0// distribuci¢n compleja

//#define MAP_S_MA_SALTA // salta el sistema
*/
/**/
/*
typedef struct MAP_S_MA_PILA{

          int tipo;                  // punto fijo o punto flotante
          double a;                  // n£mero
          char cad[80];              // comentario

          struct MAP_S_MA_PILA *sig;
} MAP_S_MA_PILA;
*/
/* Definici¢n de la variable global */
/*
struct MAP_S_MA_PILA vg_map_s_ma_pila_ini,*vg_map_s_ma_pila_fin;
*/
int MAP_S_MA_inicializa()
{
   struct MAP_S_MA_PILA *sig;
   
   sig=(struct MAP_S_MA_PILA *)calloc(1,sizeof(struct MAP_S_MA_PILA));
   if(sig==NULL) return 1;
   sig->sig=NULL;
   vg_map_s_ma_pila_ini.sig=sig;
   vg_map_s_ma_pila_fin=sig;

   return 0;
}

/**/
int MAP_S_MA_carga(double a, int rr, char *cad)
{
   struct MAP_S_MA_PILA *sig,*aux;
   
   vg_map_s_ma_pila_fin->tipo=rr;// fijo o flotante
   vg_map_s_ma_pila_fin->a=a;
   strcpy(vg_map_s_ma_pila_fin->cad,cad);

   sig=(struct MAP_S_MA_PILA *)calloc(1,sizeof(struct MAP_S_MA_PILA));
   if(sig==NULL) return 1;
   sig->sig=NULL;
   aux=vg_map_s_ma_pila_fin;
   aux->sig=sig;
   vg_map_s_ma_pila_fin=sig;

   return 0;
}

/**/
int MAP_S_MA_imprime()
{
   struct MAP_S_MA_PILA *sig;

#ifndef COMPATIBLE_DEV_CPP
//   textbackground(0);
//   clrscr();
//   textcolor(15);
#endif

   sig=vg_map_s_ma_pila_ini.sig;
   while(sig->sig!=NULL){
    if(sig->tipo==0) printf("\n  \"PUNTO FIJO\"");
    else             printf("\n  \"PUNTO FLOTANTE\"");
    printf(" %s\n",sig->cad);
    printf("%10.20f\n",sig->a);
    sig=sig->sig;
   }
   
//   getchar();
//   exit(0);
}

/* Carga un auxiliar en la pila,
 - Si etapa es inicio, inicializa la pila
 - Si etapa es fin, muestra toda la pila y finaliza el programa
*/
int MAP_S_MA_carga_auxiliar(
                    MAP *map,
                    unsigned int spc_dato,    // dato de la distribuci¢n compleja
                    unsigned int spc_dir,     // direcci¢n de la distribuci¢n compleja
                    MAP_FORMATO_DE_DATO *aux, // dato
                    int etapa,                // acciones
                    int tipo,                 // complemento a 1 o complemento a 2
                    char *cad)                // comentario
{
#ifdef MAP_S_MA_SALTA
   return 1;
#endif
   double a;
   
//   aux->tipo=MAP_COMPLEMENTO_A_UNO;
//   aux->tipo=MAP_COMPLEMENTO_A_DOS;
   aux->tipo=tipo;
   a=MAP_lee_flotante128_en_serie(map,MAP_S_MA_DIR_IP,MAP_S_MA_DIR_DC,aux);

   if(etapa&MAP_S_MA_COMIENZO) MAP_S_MA_inicializa();// inicializa la pila
   MAP_S_MA_carga(a,0,cad);// carga la pila con auxiliar en punto fijo
   if(etapa&MAP_S_MA_FIN)      MAP_S_MA_imprime();// imprime la pila

   return 0;
}

/* Carga un auxiliar flotante en la pila,
 - Si etapa es inicio, inicializa la pila
 - Si etapa es fin, muestra toda la pila y finaliza el programa
*/
int MAP_S_MA_carga_auxiliar_flot(
                    MAP *map,
                    unsigned int spc_dato,    // dato de la distribuci¢n compleja
                    unsigned int spc_dir,     // direcci¢n de la distribuci¢n compleja
                    MAP_FORMATO_DE_DATO *e,   // exponente
                    MAP_FORMATO_DE_DATO *m,   // mantisa
                    int etapa,                // acciones
                    char *cad)                // comentario
{
#ifdef MAP_S_MA_SALTA
   return 1;
#endif
   double a;

   e->tipo=MAP_COMPLEMENTO_A_DOS;
   m->tipo=MAP_COMPLEMENTO_A_DOS;
   a=MAP_flot_d_lee_en_serie(map,MAP_S_MA_DIR_IP,
                             MAP_S_MA_DIR_DC,MAP_S_MA_DIR_DC,e,m);

   if(etapa&MAP_S_MA_COMIENZO) MAP_S_MA_inicializa();// inicializa la pila
   MAP_S_MA_carga(a,1,cad);// carga la pila con auxiliar en punto flotante
   if(etapa&MAP_S_MA_FIN)      MAP_S_MA_imprime();// imprime la pila

   return 0;
}

/*Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û */


