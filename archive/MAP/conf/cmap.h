/*****************************************************************************
         CONFIGURA EL SISTEMA DE SIMULACI‡N DE LA MEMORIA ASOCIATIVA

                        "CONFIGURACI‡N BµSICA"
                        
                    ES LA CONFIGURACI‡N POR DEFECTO

Autor: Diego Gerardo Larrosa
Fecha: 20-01-05
Fecha: 08-02-07
*****************************************************************************/
#ifndef   __CMAP__
#define   __CMAP__

#ifdef __cplusplus
extern "C" {
#endif

//NO PERMITE OTRO TIPO DE CONFIGURACI‡N
#include "map/ncmap.h"

//DEFINE EL TIPO DE SISTEMA (5: PRIMER SISTEMA, 6: SEGUNDO SISTEMA)
#define CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP                            6

//DEFINE LA CANTIDAD DE TIPOS DE SALTOS EN CASCADA
#define CANTIDAD_DE_SALTOS_MAP                                              10

//DEFINE LA CANTIDAD DE TIPOS DE SALTOS ADICIONALES
#define CANTIDAD_DE_SALTOS_ADICIONAL_MAP                                     0

//DEFINE EL PRIMER SALTO EN CASCADA
#define SALTO1_MAP                                                           1
#define SALTO2_MAP                                                           2
#define SALTO3_MAP                                                           4
#define SALTO4_MAP                                                           8
#define SALTO5_MAP                                                          16
#define SALTO6_MAP                                                          32
#define SALTO7_MAP                                                          64
#define SALTO8_MAP                                                         128
#define SALTO9_MAP                                                         256
#define SALTO10_MAP                                                        512
#define SALTO11_MAP                                                       1024
#define SALTO12_MAP                                                       2048
#define SALTO13_MAP                                                       4096
#define SALTO14_MAP                                                       8192
#define SALTO15_MAP                                                      16384
#define SALTO16_MAP                                                      32768

//DEFINE LA CANTIDAD DE BITS POR CELDA
#define CANTIDAD_DE_BITS_MAP                                                 8

//NORMALIZACI‡N
#define NORMALIZA_PATRON_MAP
//#define NO_NORMALIZA_PATRON_MAP
//#define NORMALIZA_PATRON_MASCARA_MAP

//NO SE DEFINE ESTA FUNCI‡N
//int TIPO_DE_SALTO_MAP(int salto)
//{
//#define USUARIO_TIPO_DE_SALTO_MAP
//   switch(salto){
//    case 0: return SALTO1_MAP;
//    default: return 1;
//   }
//}

#ifdef __cplusplus
}
#endif

#endif
