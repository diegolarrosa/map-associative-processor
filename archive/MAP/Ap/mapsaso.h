/*
---------------------------------------------------------------------
---------------------------------------------------------------------
         FUNCIONES PARA EL MANEJO DE LA MEMORIA ASOCIATIVA
---------------------------------------------------------------------
---------------------------------------------------------------------

Autor: Diego Gerardo Larrosa
Fecha:  18-01-07
Fecha:  07-02-07
*/

#ifndef   __MAPSASO_H__
#define   __MAPSASO_H__

#ifdef __cplusplus
extern "C" {
#endif

#include<map/map2.h>


/*
---------------------------------------------------------------------
---------------------------------------------------------------------
         FUNCIONES PARA EL MANEJO DE LA MEMORIA ASOCIATIVA
---------------------------------------------------------------------
---------------------------------------------------------------------
*/


typedef struct MAP_S_INDICES_ASOCIATIVOS{
     int ind_p;// °ndice de palabra
     int *ind_m;// indices multidimensional
     int n_ind_m;// numero de °ndices multidimensional
     struct MAP_S_INDICES_ASOCIATIVOS *sig;// siguiente elemento de la pila
     
} MAP_S_INDICES_ASOCIATIVOS;


/* Inicio de la pila de los resultados asociativos */
typedef struct MAP_S_ASOCIATIVO{
     struct MAP_S_INDICES_ASOCIATIVOS *primero;//apunta al primer elemento de la pila
     struct MAP_S_INDICES_ASOCIATIVOS *ultimo;//apunta al £ltimo
     int n_e;// n£mero de elementos
     struct MAP_S_INDICES_ASOCIATIVOS *actual;//apunta al elemento que se va extrayendo
     int caso;//indica el caso

} MAP_S_ASOCIATIVO;


#define MAP_S_DETERMINADO     1
#define MAP_S_INDETERMINADO   0


/* Calcula el caso de la salida asociativa
 m: m†scara
*/
int MAP_S_calcula_el_caso_de_sa(unsigned int sa, unsigned int sb, unsigned int m);

/* Calcula el caso de la salida asociativa
 - S¢lo los casos: 1,2,3,4
 - El caso 3 lo toma como 4
 m: m†scara
*/
int MAP_S_calcula_el_caso_de_sa_1(unsigned int sa,
                                  unsigned int sb, unsigned int m);

/**/
int MAP_S_calcula_el_caso_de_sa_indeterminable(
                          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                          unsigned int sa, unsigned int sb, unsigned int m);

/* Busca '1' o '0' en el primer bit */
struct SALIDA_ASOCIATIVA MAP_S_ba_s(MAP *map, // puntero del bloque
             unsigned int spc_dato,       // dato de la distribuci¢n compleja
             unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *a,      // operando
             int q);                      // 1 o 0

/* Busca '1' o '0' en el primer bit */
struct SALIDA_ASOCIATIVA MAP_S_ba_s_acotado(MAP *map, // puntero del bloque
             unsigned int spc_dato,       // dato de la distribuci¢n compleja
             unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *a,      // operando
             unsigned int acota_m,        //m†scara
             unsigned int acota_d,        //dato
             int q);                      // 1 o 0

/* Calcula la m†scara que no selecciona solamente la palabra
*/
int MAP_S_calcula_mascara_max(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep);

/*
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *a,
                                      int q);

/* Hace una b£squeda asociativa.
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2(MAP_S_DATO *a, int q);

/*
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_acotado_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *a,
                                      unsigned int acota_m,//m†scara
                                      unsigned int acota_d,//dato
                                      int q);

/* Hace una b£squeda asociativa.
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_acotado(MAP_S_DATO *a,
                                            unsigned int acota_m,//m†scara
                                            unsigned int acota_d,//dato
                                            int q);




/*
------------------------------------------------------------------------
----------------------- SALIDA ASOCIATIVA ------------------------------
------------------------------------------------------------------------
 Con las variables sa y sb se representa a las salidas asociativas

 sa: contiene la suma l¢gica de todas las direcciones encontradas
 sb: contiene la suma l¢gica de todas las direcciones encontradas, pero negadas

   CASOS:
   -----
 1- sa=0 y sb=0 (determinado, ning£n resultado)
 2- sa=~sb      (determinado, un resultado)
 3- un bit de sa y sb en la misma posici¢n poseen uno
                (determinado, dos resultados)
 4- mas de un bit de sa y sb en la misma posici¢n poseen uno
                (indeterminado, dos o mas resultados)

   EJEMPLOS:
   --------
 CASO 1: sa=0000, sb=0000 (£nico)
 CASO 2: sa=0001, sb=1110 (direcci¢n: 0001)
 CASO 3: sa=1001, sb=1110 (direcciones: 0001 y 1001)
 CASO 4: sa=1110, sb=1111 (direcciones: desconocido, entre 2 y 8)
  
------------------------------------------------------------------------
------------------------------------------------------------------------
*/


/**/
int MAP_S_calcula_indice_de_palabra(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                    MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                                    int sa);


#define MAP_S_MAX_NIVELES     32//m†xima cantidad de niveles

/**/
MAP_S_INDICES_ASOCIATIVOS *MAP_S_crea_un_elemento_de_pila_asociativa(
                                     MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                                     unsigned int sa);

/**/
int MAP_S_agrega_un_elemento_a_la_pila_asociativa(MAP_S_ASOCIATIVO *s,
                            MAP_S_INDICES_ASOCIATIVOS *e);

/**/
int MAP_S_inicializa_pila_asociativa(MAP_S_ASOCIATIVO *s);


/**/
int MAP_S_calcula_las_dos_direcciones_asociativas(
                unsigned int sa, unsigned int sb, unsigned int m,
                unsigned int *dir1, unsigned int *dir2);

/* Busca todas las direcciones
*/
int MAP_S_busqueda_asociativa_multiple_n(MAP_S_ASOCIATIVO *s,
                                         MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                         MAP_S_DATO *d,
                                         unsigned int acota_m,//m†scara
                                         unsigned int acota_d,//dato
                                         unsigned int _bit,   //auxiliar
                                         unsigned int m,
                                         int q);

/* Busca todas las direcciones
*/
int MAP_S_busqueda_asociativa_multiple_max_n(
                                       MAP_S_ASOCIATIVO *s,
                                       MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                       MAP_S_DATO *d,
                                       unsigned int acota_m,//m†scara
                                       unsigned int acota_d,//dato
                                       unsigned int _bit,   //auxiliar
                                       unsigned int m,
                                       int q,
                                       int max,
                                       int *cont_max);

/**/
unsigned int calcula_bit_inicial_para_la_busqueda_asociativa(
                            MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                            unsigned int sa, unsigned int sb, unsigned int m);

/* FUNCION UTILIZABLE
  B£squeda asociativa (encuentra todos los casos determinables)
 Salida:
 ------

 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de °ndices
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *d, int q);

/* FUNCION UTILIZABLE
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa(MAP_S_DATO *d, int q);

/* FUNCION UTILIZABLE
  B£squeda asociativa, limitada por un m†ximo de resultados
 Salida:
 ------

 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de °ndices
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_max_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *d, int q, int max);

/* FUNCION UTILIZABLE
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_max(MAP_S_DATO *d, int q, int max);


/* FUNCION UTILIZABLE
  B£squeda asociativa (encuentra todos los casos determinados)
 Salida:
 ------

 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de °ndices
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_det_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *d, int q);

/* FUNCION UTILIZABLE
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_det(MAP_S_DATO *d, int q);


/* FUNCION UTILIZABLE
  B£squeda asociativa por casos (encuentra todos los casos determinados)
 Salida: caso
 ------
 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de °ndices
*/
int MAP_S_busqueda_asociativa_caso_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                     MAP_S_DATO *d, int q);

/* FUNCION UTILIZABLE
*/
int MAP_S_busqueda_asociativa_caso(MAP_S_DATO *d, int q);














//-------------------------------------------------------------------
//          RESUELVE LOS CASOS DE BÈSQUEDA INDETERMINABLES
//-------------------------------------------------------------------
//-------------------------------------------------------------------


/*
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_c_n(
                                      MAP *map,
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *a,
                                      int q);

/* Hace una b£squeda asociativa.
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_c_2(MAP *map, MAP_S_DATO *a, int q);

/*
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_acotado_c_n(
                                      MAP *map,
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *a,
                                      unsigned int acota_m,//m†scara
                                      unsigned int acota_d,//dato
                                      int q);

/* Hace una b£squeda asociativa.
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_acotado_c(MAP *map,
                                              MAP_S_DATO *a,
                                              unsigned int acota_m,//m†scara
                                              unsigned int acota_d,//dato
                                              int q);


/* Busca todas las direcciones
*/
int MAP_S_busqueda_asociativa_multiple_c_n(
                                       MAP *map,
                                       MAP_S_ASOCIATIVO *s,
                                       MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                       MAP_S_DATO *d,
                                       unsigned int acota_m,//m†scara
                                       unsigned int acota_d,//dato
                                       unsigned int _bit,   //auxiliar
                                       unsigned int m,
                                       int q);

/* Busca todas las direcciones
*/
int MAP_S_busqueda_asociativa_multiple_max_c_n(
                                       MAP *map,
                                       MAP_S_ASOCIATIVO *s,
                                       MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                       MAP_S_DATO *d,
                                       unsigned int acota_m,//m†scara
                                       unsigned int acota_d,//dato
                                       unsigned int _bit,   //auxiliar
                                       unsigned int m,
                                       int q,
                                       int max,
                                       int *cont_max);


/**/
int MAP_S_calcula_map_medio(MAP *map, MAP *sub_map1, MAP *sub_map2);

/**/
int MAP_S_busqueda_asociativa_c2_n(MAP *map,
                                   MAP_S_ASOCIATIVO *s,
                                   MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *d, int q);

/**/
int MAP_S_busqueda_asociativa_max_c2_n(MAP *map,
                                   MAP_S_ASOCIATIVO *s,
                                   MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *d, int q,
                                   int max,
                                   int *cont_max);


/* FUNCION UTILIZABLE
  B£squeda asociativa completa (encuentra todos los casos)
 Salida:
 ------
 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de °ndices
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_c_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *d, int q);

/* FUNCION UTILIZABLE
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_c(MAP_S_DATO *d, int q);


/* FUNCION UTILIZABLE
  B£squeda asociativa, limitada por un m†ximo de resultados
 Salida:
 ------

 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de °ndices
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_max_c_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *d, int q, int max);

/* FUNCION UTILIZABLE
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_max_c(MAP_S_DATO *d, int q, int max);


/* FUNCION UTILIZABLE
 Cambia los °ndices de los niveles de la variable, por medio
 de un resultado asociativo
*/
int MAP_S_cambia_indice_asociativo(MAP_S_DATO *d,
                                   MAP_S_INDICES_ASOCIATIVOS *ind);

/* FUNCION UTILIZABLE
 Elimina todos los °ndices asociativos
*/
int MAP_S_libera_indices_asociativos(MAP_S_ASOCIATIVO *s);


/***********************************************************
               FUNCIONES COMPLEMENTARIAS
************************************************************/

/* FUNCION UTILIZABLE
 Devuelve la cantidad total de resultados
 c_r_a: cantidad de resultados asociativos
*/
int MAP_S_c_r_a(MAP_S_ASOCIATIVO *s);

/* FUNCION UTILIZABLE
 Resetea la extracci¢n de resultados
 r_e_r: Resetea la extracci¢n de resultados
*/
int MAP_S_r_e_r(MAP_S_ASOCIATIVO *s);

/* FUNCION UTILIZABLE
 Extrae un resultado y carga el siguiente
 e_r: extrae un resultado
*/
MAP_S_INDICES_ASOCIATIVOS *MAP_S_e_r(MAP_S_ASOCIATIVO *s);

/* FUNCION UTILIZABLE
 Lee un resultado asociativo, en coma flotante
 l_r_a: lee resultado asociativo
*/
long double MAP_S_l_r_a(MAP_S_DATO *a, MAP_S_INDICES_ASOCIATIVOS *r);


#ifdef __cplusplus
}
#endif

/*
---------------------------------------------------------------------
---------------------------------------------------------------------
---------------------------------------------------------------------
---------------------------------------------------------------------
*/

#endif

