/*****************************************************************************

                     SIMULACI‡N DE LA MEMORIA ASOCIATIVA
                       CON VARIAS ENTRADA EN CASCADA

                    DEFINE LAS FUNCIONES DE PROCESAMIENTO

Autor: Diego Gerardo Larrosa
Fecha: 03-03-04
*****************************************************************************/
#ifndef   __MAP2__
#define   __MAP2__

#ifdef __cplusplus
extern "C" {
#endif

#include "map2_def.h"
//ejecuta instrucciones
#define   F_MAP(a,b,c,d,e,f,g)    f_MAP(a,b,c,d,e,f,g)
#define   S_MAP(a,b,c,d,e,f,g)    s_MAP(a,b,c,d,e,f,g)

#define   F2_MAP(a,b,c,d,e,f,g)   f2_MAP(a,b,c,d,e,f,g)
#define   S2_MAP(a,b,c,d,e,f,g)   s2_MAP(a,b,c,d,e,f,g)

/* FUNCIONES DE CONTROL */
int _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f);
int __F_MAP(MAP *map,int a,int b,int c,int d,int e,int f);

struct SALIDA_ASOCIATIVA _S_MAP(MAP *map,int a,int b,int c,int d,int e,int f);

#ifdef __cplusplus
}
#endif

#endif
