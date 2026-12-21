/*****************************************************************************
         CREA TABLAS PRECALCULADAS,
         PARA ACELERAR LAS FUNCIONES
         DE SIMULACI‡N DE LA
         MEMORIA ASOCIATIVA


Autor: Diego Gerardo Larrosa
Fecha: 05-02-07
*****************************************************************************/
#ifndef   __MAPTABLA_H__
#define   __MAPTABLA_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "map/map2.h"

#include "mapfap.h"

#define UTILIZA_TABLA_DE_FORMATO_DE_DATO  1


int calcula_tam_de_dato(unsigned int dto, unsigned int dir);

int MAP_inicializa_tabla();


#ifdef __cplusplus
}
#endif

#endif
