/*****************************************************************************

                     PROTOTIPOS DE FUNCIONES PARA LA
                     ADMINISTRACIÓN DE LA
                     MEMORIA ASOCIATIVA

Autor: Diego Gerardo Larrosa
Fecha:  25-07-04
*****************************************************************************/
#ifndef   __MAPADM_H__
#define   __MAPADM_H__

#ifdef __cplusplus
extern "C" {
#endif

#include<map/map2.h>

/*****************************************************************************
                     EJEMPLO:                                                *
                     -------                                                 *
                                                                             *
              -PALABRA-                                                      *
 |------------------------------------------------------------------------|  *
 |   |-------|                                                            |  *
 |   |32 bits| --->  ELEMENTO DE PROCESAMIENTO                            |  *
 |   |-------|                                                            |  *
 |      |                                                                 |  *
 |      |                                                                 |  *
 |      V     -DISTRIBUCIÓN COMPLEJA-                                     |  *
 | |--------------------------------------------------------------------| |  *
 | | |-------|-------|                                                  | |  *
 | | |  32   |  32   | ---> ARREGLO DE DOS ELEMENTOS (32 x 2 BITS)      | |  *
 | | |-------|-------|                                                  | |  *
 | |     |                                                              | |  *
 | |     |                                                              | |  *
 | |     V                 ARREGLO DE CUATRO ELEMENTOS (64 X 4 BITS)    | |  *
 | | |---------------|---------------|---------------|---------------|  | |  *
 | | |      64       |       64      |      64       |      64       |  | |  *
 | | |---------------|---------------|---------------|---------------|  | |  *
 | |                                                                    | |  *
 | |--------------------------------------------------------------------| |  *
 |                                                                        |  *
 |------------------------------------------------------------------------|  *
                                                                             *
                                                                             *
*****************************************************************************/

/* Sistema de anidación para la distribución compleja */
typedef struct MAP_DISTRIBUCION_COMPLEJA {

       // Identificador de estructura
       int i;
       // Cantidad de elementos de esta estructura. Potencia de dos
       int n_2;
       // Máscara de bits. Los bits modificables por esta
       // estructura, contienen uno.
       unsigned int m;
       // Estructura siguiente. En orden ascendente
       struct MAP_DISTRIBUCION_COMPLEJA *p;

} MAP_DISTRIBUCION_COMPLEJA;

/* Estructura principal, que contiene información de la distribución
de la memoria en la palabra */
typedef struct MAP_ELEMENTO_DE_PROCESAMIENTO {

       // Tamaño en celdas del elemento de procesamiento. Potencia de dos
       int t_ep_2;
       // Contador de identificador de estructura
       int cont_i;
       // Selección por patrón
       unsigned int sp_dato;
       unsigned int sp_dir;
       // Comienzo de la distribución compleja
       struct MAP_DISTRIBUCION_COMPLEJA *p;

} MAP_ELEMENTO_DE_PROCESAMIENTO;


/* Prototipo de funciones */


/* Inicializa valores de destribuci¢n compleja */
int inicializa_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep, int t_ep);

/* crea un elemento de distribuci¢n compleja */
int crea_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep, int n);


#define MAP_NO_SEL_DC  0
#define MAP_SEL_DC     1// Selecciona todo el elemento de
                        // distribuci¢n compleja

/* cambia valores de distribuci¢n compleja */
int cambia_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
                  int indice,// indice de la estructura a procesar
                  int sel_dato,// (MAP_NO_SEL_DC, MAP_SEL_DC)
                  int sel_dir);// ¡ndice del arreglo

/* cambia valores de distribuci¢n compleja, con variables externas */
int cambia_dc_ve_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
                  unsigned int *sp_dato,
                  unsigned int *sp_dir,
                  int indice,// indice de la estructura a procesar
                  int sel_dato,// (MAP_NO_SEL_DC, MAP_SEL_DC)
                  int sel_dir);// ¡ndice del arreglo

/* calcula el tama¤o de la palabra, a partir de la distribuci¢n compleja */
int calcula_palabra_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep);

#ifdef __cplusplus
}
#endif

#endif
