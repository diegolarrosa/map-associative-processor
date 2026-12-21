/*****************************************************************************

        FUNCIONES PARA LA VISUALIZACI‡N DEL PROCESO

Autor: Diego Gerardo Larrosa
Fecha:  08-02-07
*****************************************************************************/

#ifndef   __F_PFSV_H__
#define   __F_PFSV_H__


#define CC 32//cantidad de celdas visualizadas

#include<stdio.h>

#define _LEE_DATO_DISTRIBUIDO_        0
#define _LEE_DATO_DISTRIBUIDO_SP_DIR_  0


//#define MAXIMA_CANTIDAD_DE_DATOS 32

#include "map/map2.h"

//////////////////// VARIABLES GLOBALES /////////////////

MAP *vg_map_aux;
int vg_inicio,vg_inicio_dato;
int vg_altura;
int vg_pos_bit;
INSTRUCCION_MAP *vg_instr;
int vg_color_instruccion,
    vg_color_fondo,
    vg_color_fondo_instruccion,
    vg_color_fondo_datos;
int vg_y_instruccion;
int vg_exadecimal;
MAP *vg_map;
MAP_FORMATO_DE_DATO **vg_fd;//[MAXIMA_CANTIDAD_DE_DATOS];

///////////////////////////////////////////////////////////////////////////////
//Declaraci¢n de funciones
int rellena_con_caracter(char c,int hasta);
int imprime_comentario(int x, int y, int alto, int ancho,
                       const char car, const char *s);

int rellena_con_caracter(char c,int hasta);

int imprime_comentario(int x, int y, int alto, int ancho,
                           const char car, const char *s);
///////////////////////////////////////////////////////////////////////////////

int pos_x(int x);//arreglo

int pos_y(int y);//arreglo

int imprime_estructura_MAP_base_32x8(int y);

int imprime_dato(MAP *map,int y);

int imprime_codigo_de_operacion(INSTRUCCION_MAP *_instr);

int imprime_salto(INSTRUCCION_MAP *_instr);

int imprime_patron(MAP *map,MAP_FORMATO_DE_DATO *fd[MAXIMA_CANTIDAD_DE_DATOS]);

int imprime_insruccion(INSTRUCCION_MAP *_instr, int exadecimal, int n);

int imprime_menu1_map(MAP *map);

int inicializa_valores_de_la_memoria_MAP(MAP *map,
                       INSTRUCCION_MAP *_instr,
                       MAP_FORMATO_DE_DATO *fd[MAXIMA_CANTIDAD_DE_DATOS]
                                      );

int muestra_valores_de_la_memoria_MAP();

int finaliza_valores_de_la_memoria_MAP();

#endif
