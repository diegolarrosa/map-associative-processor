/*
  PRUEBA FUNCIONES DEL ARCHIVO "mapsfap.c"

  Autor: Diego Gerardo Larrosa
  Fecha: 09-06-2007
*/

#ifndef   __F_MA_H__
#define   __F_MA_H__

#include "map/map2.h"
#include "string.h"

/*
MAP_S_MA_carga_auxiliar_flot(oc.map,oc.spc_dato,oc.spc_dir,
                             &(x.e),&(x.m),1," x ");
MAP_S_MA_carga_auxiliar(oc.map,oc.spc_dato,oc.spc_dir,
                        &(y.d),4,4," y ");
*/

/*Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û */
/*
     SISTEMA PARA MOSTRAR EL CONTENIDO INTERMEDIO DE LOS AUXILIARES
     --------------------------------------------------------------
 Ordena y muestra una lista de auxiliares en la pantalla.

*/

//MA: muestra auxiliares

/* Etapas de las funciones */
#define MAP_S_MA_COMIENZO  1
#define MAP_S_MA_MEDIO     2
#define MAP_S_MA_FIN       4
// Öndices
#define MAP_S_MA_DIR_IP    0// ¡ndice de la palabra a mostrar
#define MAP_S_MA_DIR_DC    0// distribuci¢n compleja

//#define MAP_S_MA_SALTA // salta el sistema

/**/
typedef struct MAP_S_MA_PILA{

          int tipo;                  // punto fijo o punto flotante
          double a;                  // n£mero
          char cad[80];              // comentario

          struct MAP_S_MA_PILA *sig;
} MAP_S_MA_PILA;

/* Definici¢n de la variable global */
struct MAP_S_MA_PILA vg_map_s_ma_pila_ini,*vg_map_s_ma_pila_fin;

int MAP_S_MA_inicializa();

/**/
int MAP_S_MA_carga(double a, int rr, char *cad);

/**/
int MAP_S_MA_imprime();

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
                    char *cad);               // comentario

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
                    char *cad);               // comentario


/*Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û */

#endif
