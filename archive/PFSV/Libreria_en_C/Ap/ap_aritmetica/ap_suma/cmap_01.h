/*****************************************************************************
         CONFIGURA EL SISTEMA DE SIMULACI‡N DE LA MEMORIA ASOCIATIVA

                        "CONFIGURACI‡N BµSICA"
                        
                    ES LA CONFIGURACI‡N POR DEFECTO

CREADOR: DIEGO GERARDO LARROSA
FECHA: 10-11-04
*****************************************************************************/
#ifndef   __CMAP__
#define   __CMAP__

//NO PERMITE OTRO TIPO DE CONFIGURACI‡N
#include "map/ncmap.h"

//DEFINE EL TIPO DE SISTEMA (5: PRIMER SISTEMA, 6: SEGUNDO SISTEMA)
#define CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP                            6

//DEFINE LA CANTIDAD DE TIPOS DE SALTOS EN CASCADA
#define CANTIDAD_DE_SALTOS_MAP                                               1

//DEFINE LA CANTIDAD DE TIPOS DE SALTOS ADICIONALES
#define CANTIDAD_DE_SALTOS_ADICIONAL_MAP                                     0

//DEFINE EL PRIMER SALTO EN CASCADA
#define SALTO1_MAP                                                           1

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

#endif

