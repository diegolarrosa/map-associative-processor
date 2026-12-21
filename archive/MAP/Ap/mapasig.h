/*
  FUNCIONES DE COMPLEMENTO DE LA LIBRERÖA "mapfap.h"
  SIRVE PARA ASIGNAR VALORES DIRECTOS
  

  Funciones:
  ---------
-  de asignaci¢n

  Autor: Diego Gerardo Larrosa
  Fecha: 02-02-2007
*/
#ifndef   __MAPASIG_H__
#define   __MAPASIG_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "map/ap/mapfap.h"


/* Asigna un n£mero entero de 32 bits en 'a' que puede tener
cualquier tama¤o */
int MAP_asigna_entero32(MAP *map,   // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // destino del n£mero
        int numero);             // entrada

/* Asigna un n£mero entero de 64 bits en 'a' que puede tener
cualquier tama¤o */
int MAP_asigna_entero64(MAP *map,   // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // destino del n£mero
        long long int numero);   // entrada

/* Funci¢n de conversi¢n de n£meros de punto flotante a punto fijo */
int MAP_convierte_punto_flotante_en_punto_fijo_de_128_bits(
      long long int *signo,        // signo
      unsigned long long int *pe,  // parte entera
      unsigned long long int *pf,  // parte fraccionaria
      long double numero);         // n£mero en punto flotante

/* Asigna un n£mero flotante de 64 bits en 'a' que puede tener
cualquier tama¤o */
int MAP_asigna_flotante128(MAP *map,   // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // destino del n£mero
        long double numero);     // entrada

#ifdef __cplusplus
}
#endif

#endif
