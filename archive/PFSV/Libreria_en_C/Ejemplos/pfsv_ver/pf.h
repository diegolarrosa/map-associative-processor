/*****************************************************************************

                   PROGRAMA PARA CREAR LIBRERÖAS:
                   -----------------------------
                   
                 - DATOS:.......................... 64 bits (Punto fijo)

                 - CANTIDAD DE BITS POR CELDA:..... 4,8
                   
                 - CELDAS VISUALIZADAS:............ 16,32

                 - SISTEMA:........................ 1 cascada

FECHA:  28-02-04
*****************************************************************************/
#ifndef __PF__
#define __PF__

//#include "map.c"

#define MAXIMA_CANTIDAD_DE_INSTRUCCIONES 10000

#define AD_MAP  1000 //Cantidad m xima de palabras adicionales

#define MAXIMA_CANTIDAD_DE_DATOS  32

struct PILA_DE_INSTRUCCION_MAP{
        INSTRUCCION_MAP                *instr;
        struct PILA_DE_INSTRUCCION_MAP *pila;

};
/*
struct PILA_DE_INSTRUCCION_MAP instr;

int carga_instrucciones_2(INSTRUCCION_MAP *_instr,
                          struct PILA_DE_INSTRUCCION_MAP *aux_pila,
                          int i, const int cont);
int carga_instrucciones(INSTRUCCION_MAP *_instr,
                        struct PILA_DE_INSTRUCCION_MAP *aux_pila,
                        const int cont);
int libera_memoria_de_instrucciones(struct PILA_DE_INSTRUCCION_MAP *aux_pila);
*/
// DEFINE VARIABLES GLOBALES
INSTRUCCION_MAP instr[MAXIMA_CANTIDAD_DE_INSTRUCCIONES+AD_MAP];

int ejecuta_instruccion(MAP *map, INSTRUCCION_MAP *_instr);


//Lista de macro-instrucciones
#define MAXIMA_CANTIDAD_DE_MACRO_INSTRUCCION_LISTA_MAP 1000
INSTRUCCION_MAP lista_macro_instr[MAXIMA_CANTIDAD_DE_MACRO_INSTRUCCION_LISTA_MAP];
//int tolera_error_de_macro_instruccion=0;//estado inicial: no tolera error
int tolera_error_lista_macro_instr=0;//estado inicial: no tolera error
//char *lista_de_nombres_de_macro[MAXIMA_CANTIDAD_DE_MACRO_INSTRUCCION_LISTA_MAP];
char *nombres_lista_macro_instr[MAXIMA_CANTIDAD_DE_MACRO_INSTRUCCION_LISTA_MAP];
//int cont_lista_macro_instr=0;

#include "pfdato.h"

#include "pfvisual.c"
#include "pfdato.c"
#include "pfcad.c"
#include "pfbusca.c"
#include "b_e_m.c"
#include "ayuda.c"



//Declaraci¢n de Funciones
int inicializa_arreglo_de_instrucciones_MAP();
int busca_instruccion(const char *linea, INSTRUCCION_MAP *_instr,
                      int exadecimal);
int pos_x(int x);
int pos_y(int y);
int imprime_estructura_MAP_base_32x8(int y);
int imprime_dato(MAP *map,int y);
int imprime_codigo_de_operacion(INSTRUCCION_MAP *_instr);
int imprime_patron(MAP *map, MAP *map_aux, INSTRUCCION_MAP *_instr, int y,
                   int inicio, int inicio_dato, int pos_bit,
                   struct FORMATO_DE_DATOS *fd[MAXIMA_CANTIDAD_DE_DATOS]);
int imprime_insruccion(INSTRUCCION_MAP *_instr, int exadecimal, int n);
/*
int prueba_sistema_de_seleccion_por_patron_MAP(MAP *map,
                          int *cantidad_de_instrucciones,
                          INSTRUCCION_MAP *_instr,
                          int exadecimal,
                          struct FORMATO_DE_DATOS *fd[MAXIMA_CANTIDAD_DE_DATOS],
                          const char *com,
                          const char *principal
//                          FILE *archivo
                         );
*/
#endif
