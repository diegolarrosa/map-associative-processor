/*****************************************************************************
                   EXTENSI‡N DEL SISTEMA DE SIMULACI‡N
                   DE LA MEMORIA ASOCIATIVA

Autor: Diego Gerardo Larrosa
Fecha: 01-02-07
*****************************************************************************/
#ifndef   __MAPEXT_H__
#define   __MAPEXT_H__

#ifdef __cplusplus
extern "C" {
#endif

#if CANTIDAD_DE_BITS_MAP == 1
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   0
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO   0x0
#else
#if CANTIDAD_DE_BITS_MAP == 2
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   1
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO   0x1
#else
#if CANTIDAD_DE_BITS_MAP == 4
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   2
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO   0x3
#else
#if CANTIDAD_DE_BITS_MAP == 8
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   3
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO   0x7
#else
#if CANTIDAD_DE_BITS_MAP == 16
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   4
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO   0xf
#else
#if CANTIDAD_DE_BITS_MAP == 32
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   5
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO  0x1f
#endif 
#endif
#endif
#endif
#endif
#endif


/*****************************************************************************
                         SALTOS EN CASCADA
*****************************************************************************/

/*
- LOS SALTOS NO ADICIONALES SE UTILIZAN PARA ENUMERAR LA SERIE, CON UN PATR‡N
L‡GICO, Y TIENEN QUE ESTAR ORDENADOS EN FORMA CRECIENTE.
EJEMPLO:
    1,2,4,8,16
    1,4,16,64
    1,8,64
- LOS SALTOS ADICIONALES ROMPEN EL PATR‡N ANTERIOR, Y TAMBIêN TIENEN QUE ESTAR
ORDENADOS EN FORMA CRECIENTE. NO ES NECESARIO QUE SEAN MAYORES QUE LOS SALTOS
ANTERIORES

*/

/* LOS SALTOS EN CASCADA SON "ASIMêTRICOS" CUANDO LOS ASCENDENTES SON DISTINTOS
A LOS DESCENDENTES
*/

/*                          ASCENDENTES                                     */
/* INDICA LA CANTIDAD DE SALTOS EN CASCADA ASIMêTRICOS Y ASCENDENTES */
#ifndef CANTIDAD_DE_SALTOS_ASIMETRICOS_A_MAP
 #define CANTIDAD_DE_SALTOS_ASIMETRICOS_A_MAP                                0
#endif

/* INDICA LA CANTIDAD DE SALTOS ADICIONALES EN CASCADA ASIMêTRICOS Y
ASCENDENTES */
#ifndef CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_A_MAP
 #define CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_A_MAP                      0
#endif

/* DEFINE EL PRIMER SALTO EN CASCADA ASIMêTRICO ASCENDENTE */
#ifndef SALTO1_AA_MAP
 #define SALTO1_AA_MAP                                                       1
#endif

/*                          DESCENDENTES                                    */
/* INDICA LA CANTIDAD DE SALTOS EN CASCADA ASIMêTRICOS Y DESCENDENTES */
#ifndef CANTIDAD_DE_SALTOS_ASIMETRICOS_D_MAP
 #define CANTIDAD_DE_SALTOS_ASIMETRICOS_D_MAP                                0
#endif

/* INDICA LA CANTIDAD DE SALTOS ADICIONALES EN CASCADA ASIMêTRICOS Y
DESCENDENTES */
#ifndef CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_D_MAP
 #define CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_D_MAP                      0
#endif

/* DEFINE EL PRIMER SALTO EN CASCADA ASIMêTRICO DESCENDENTE */
#ifndef SALTO1_AD_MAP
 #define SALTO1_AD_MAP                                                       1
#endif


/********************* SALTOS POR UBICACI‡N *********************************/

/* EN ESTE CASO LA CANTIDAD DE SALTOS EN CASCADA DEPENDE LE LA UBICACI‡N DE LA
CELDA. ES DECIR QUE TODAS LAS CELDAS NO TIENEN LOS MISMOS SALTOS EN CASCADA
*/

/*
- SALTOS POR UBICACI‡N UNO
*/

/* CANTIDAD DE SALTOS POR UBICACI‡N UNO */
#ifndef CANTIDAD_DE_SALTOS_POR_UBICACION_1_MAP
 #define CANTIDAD_DE_SALTOS_POR_UBICACION_1_MAP                              0
#endif

/* VALOR DE LA POTENCIA DEL SALTO POR UBICACI‡N UNO */
#ifndef SALTOS_POR_UBICACION_1_VALOR_DE_LA_POTENCIA_MAP
 #define SALTOS_POR_UBICACION_1_VALOR_DE_LA_POTENCIA_MAP                     0
#endif

/* CON 1 HABILITA LOS SALTOS POR UBICACI‡N ASCENDENTES */
#ifndef HABILITA_SALTOS_POR_UBICACION_1_A_MAP
 #define HABILITA_SALTOS_POR_UBICACION_1_A_MAP                               0
#endif

/* CON 1 HABILITA LOS SALTOS POR UBICACI‡N DESCENDENTES */
#ifndef HABILITA_SALTOS_POR_UBICACION_1_D_MAP
 #define HABILITA_SALTOS_POR_UBICACION_1_D_MAP                               0
#endif

/*
- SALTOS POR UBICACI‡N DOS
*/

/* CANTIDAD DE SALTOS POR UBICACI‡N DOS */
#ifndef CANTIDAD_DE_SALTOS_POR_UBICACION_2_MAP
 #define CANTIDAD_DE_SALTOS_POR_UBICACION_2_MAP                              0
#endif

/* VALOR DE LA POTENCIA DEL SALTO POR UBICACI‡N DOS */
#ifndef SALTOS_POR_UBICACION_2_VALOR_DE_LA_POTENCIA_MAP
 #define SALTOS_POR_UBICACION_2_VALOR_DE_LA_POTENCIA_MAP                     0
#endif

/* CON 1 HABILITA LOS SALTOS POR UBICACI‡N ASCENDENTES */
#ifndef HABILITA_SALTOS_POR_UBICACION_2_A_MAP
 #define HABILITA_SALTOS_POR_UBICACION_2_A_MAP                               0
#endif

/* CON 1 HABILITA LOS SALTOS POR UBICACI‡N DESCENDENTES */
#ifndef HABILITA_SALTOS_POR_UBICACION_2_D_MAP
 #define HABILITA_SALTOS_POR_UBICACION_2_D_MAP                               0
#endif


/********** CONSTANTE QUE INDICA QUE HAY UN S”LO SALTO EN CASCADA ***********/
//SALTOS SIM…TRICOS

#if CANTIDAD_DE_SALTOS_MAP > 1
 //mas de un salto en cascada
 #define UN_SALTO_EN_CASCADA_MAP                                             0
#endif

#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_ADICIONAL_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif

//SALTOS ASIM…TRICOS
//ASCENDENTE
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_ASIMETRICOS_A_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_A_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif
//DESCENDENTE
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_ASIMETRICOS_D_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_D_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif

//SALTOS POR UBICACI”N
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_POR_UBICACION_1_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_POR_UBICACION_2_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif

//FIN DE DEFINICI”N
#ifndef UN_SALTO_EN_CASCADA_MAP
  //un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            1
#endif


#ifndef DEFINE_FUNCIONES_DE_EXTENSION_DEL_SISTEMA_MAP

/*  Busca salto m£ltiple ascendente */
int MAP_busca_salto_multiple_ascendente(int primer_uno, int salto);
/*  Busca salto m£ltiple descendente */
int MAP_busca_salto_multiple_descendente(int primer_uno, int salto);
/* Busca en el sistema, el °ndice del mayor salto en cascada que
se inicia en 'desde', sin pasar a 'hasta' */
int MAP_busca_maximo_salto_en_cascada(
                 int *desde,// direcci¢n por patr¢n de inicio
                 int hasta, // direcci¢n por patr¢n final
                 int dto);  // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n


/* RECORRIDO CON SALTO
   -------------------
 FUNCI”N QUE SIRVE PARA TRASLADAR INFORMACI‡N DESDE UNA CELDA
A OTRA, CON LA MµSCARA SIEMPRE EN CERO
*/
// Ascendente
int MAP_recorrido_con_salto_ascendente(
                 MAP *map,
                 int desde, // direcci¢n por patr¢n de inicio
                 int hasta, // direcci¢n por patr¢n final
                 int dto,   // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n
                 int primer_uno);
// Descendente
int MAP_recorrido_con_salto_descendente(
                 MAP *map,
                 int desde, // direcci¢n por patr¢n de inicio
                 int hasta, // direcci¢n por patr¢n final
                 int dto,   // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n
                 int primer_uno);
#endif

#ifdef __cplusplus
}
#endif

#endif
