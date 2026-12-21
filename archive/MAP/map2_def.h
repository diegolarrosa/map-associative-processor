/*****************************************************************************

                     SIMULACIàN DE LA MEMORIA ASOCIATIVA
                       CON VARIAS ENTRADA EN CASCADA

Autor: Diego Gerardo Larrosa
Fecha: 01-02-07
*****************************************************************************/
#ifndef   __MAP2_DEF_H__
#define   __MAP2_DEF_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ
//////////////////// MEMORIA ASOCIATIVA PARA PROCESAR ////////////////////

//  codigo_de_operacion&0x1 == 1      |  escritura en paralelo           |
//  codigo_de_operacion&0x2 == 2      |  habilita entradas en cascada    |
//  codigo_de_operacion&0x4 == 4      |  cascada ascendente              |

//  codigo_de_operacion&0x1 == 0      |  busqueda en paralelo            |
//  codigo_de_operacion&0x2 == 0      |  no habilita entradas en cascada |
//  codigo_de_operacion&0x4 == 0      |  cascada descendente             |


//DEFINE EL TIPO DE SISTEMA (5: PRIMER SISTEMA, 6: SEGUNDO SISTEMA)
#ifndef CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP
 #define CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP  6
#endif

//DEFINE LA CANTIDAD DE TIPOS DE SALTOS EN CASCADA
#ifndef CANTIDAD_DE_SALTOS_MAP
 #define CANTIDAD_DE_SALTOS_MAP   1
#endif

//DEFINE LA CANTIDAD DE TIPOS DE SALTOS ADICIONALES
#ifndef CANTIDAD_DE_SALTOS_ADICIONAL_MAP
 #define CANTIDAD_DE_SALTOS_ADICIONAL_MAP   0
#endif

//DEFINE HASTA 16 TIPOS DE SALTOS EN CASCADA
#ifndef SALTO1_MAP
 #define SALTO1_MAP                                                          1
#endif
#ifndef SALTO2_MAP
 #define SALTO2_MAP                                                          1
#endif
#ifndef SALTO3_MAP
 #define SALTO3_MAP                                                          1
#endif
#ifndef SALTO4_MAP
 #define SALTO4_MAP                                                          1
#endif
#ifndef SALTO5_MAP
 #define SALTO5_MAP                                                          1
#endif
#ifndef SALTO6_MAP
 #define SALTO6_MAP                                                          1
#endif
#ifndef SALTO7_MAP
 #define SALTO7_MAP                                                          1
#endif
#ifndef SALTO8_MAP
 #define SALTO8_MAP                                                          1
#endif
#ifndef SALTO9_MAP
 #define SALTO9_MAP                                                          1
#endif
#ifndef SALTO10_MAP
 #define SALTO10_MAP                                                         1
#endif
#ifndef SALTO11_MAP
 #define SALTO11_MAP                                                         1
#endif
#ifndef SALTO12_MAP
 #define SALTO12_MAP                                                         1
#endif
#ifndef SALTO13_MAP
 #define SALTO13_MAP                                                         1
#endif
#ifndef SALTO14_MAP
 #define SALTO14_MAP                                                         1
#endif
#ifndef SALTO15_MAP
 #define SALTO15_MAP                                                         1
#endif
#ifndef SALTO16_MAP
 #define SALTO16_MAP                                                         1
#endif

//DEFINE LA CANTIDAD DE BITS POR CELDA
#ifndef CANTIDAD_DE_BITS_MAP
 #define CANTIDAD_DE_BITS_MAP   4//por defecto cada celda contiene cuatro bits
#endif

//NORMALIZACIàN
// Opciones de definici¢n:
//          NO_NORMALIZA_PATRON_MAP
//          NORMALIZA_PATRON_MAP
//          NORMALIZA_PATRON_MASCARA_MAP
#ifndef NORMALIZA_PATRON_MASCARA_MAP
 #ifndef NORMALIZA_PATRON_MAP
  #define NORMALIZA_PATRON_MAP//valor por defecto
 #endif
#endif



//CARGA LA MµSCARA PARA LA CANTIDAD DE BITS POR CELDA
#if CANTIDAD_DE_BITS_MAP == 1
 #define MASCARA_DATOS_CELDA_MAP  0x1
#else
#if CANTIDAD_DE_BITS_MAP == 2
 #define MASCARA_DATOS_CELDA_MAP  0x3
#else
#if CANTIDAD_DE_BITS_MAP == 4
 #define MASCARA_DATOS_CELDA_MAP  0xf
#else
#if CANTIDAD_DE_BITS_MAP == 8
 #define MASCARA_DATOS_CELDA_MAP  0xff
#else
#if CANTIDAD_DE_BITS_MAP == 16
 #define MASCARA_DATOS_CELDA_MAP  0xffff
#else
#if CANTIDAD_DE_BITS_MAP == 32
 #define MASCARA_DATOS_CELDA_MAP  0xffffffff
#endif
#endif
#endif
#endif
#endif
#endif

#ifndef MASCARA_DATOS_CELDA_MAP
 #error constante: CANTIDAD_DE_BITS_MAP incorrecta
#endif

typedef  unsigned char  BYTE;
#if CANTIDAD_DE_BITS_MAP<=8
   typedef  unsigned char  CELDA;//hasta 8 bits
#endif
#if (CANTIDAD_DE_BITS_MAP>8)&&(CANTIDAD_DE_BITS_MAP<=16)
   typedef  unsigned short  CELDA;//hasta 16 bits
#endif
#if (CANTIDAD_DE_BITS_MAP>16)&&(CANTIDAD_DE_BITS_MAP<=32)
   typedef  unsigned int  CELDA;//hasta 32 bits
#endif

//MµSCARAS DE BITS, PARA EL CàDIGO DE OPERACIàN
#define  E_MAP  0x1//Escritura en paralelo
#define  H_MAP  0x2//Habilita cascada
#define  A_MAP  0x4//Cascada ascendente

#define  B_MAP  0x0//B£squeda en paralelo
#define  N_MAP  0x0//No habilita cascada
#define  D_MAP  0x0//Cascada descendente

struct UNIDAD_PALABRA {
          CELDA   d;
          BYTE    q;
};

// MAP : memoria asociativa para procesar

typedef struct MAP {// estructura de datos
                    //"UNA POR CADA BLOQUE"
          int         t_b_2;  // tama¤o del bloque (t_p_2 * bloque)
          int         i_b_i;  // ¡ndice inferior del bloque
          int         i_b_s;  // ¡ndice soperior del bloque, menos 1
          int         i_b_s2; // ¡ndice soperior del bloque
          int         t_p_2;  // tama¤o del patr¢n (potencia de dos)
          int         m_p_2;  // m scara del patr¢n
          int         bloque; // cantidad de palabras
          int         patron; // tama¤o del patr¢n asignado
          struct MAP  *map;   // tipo pila
} MAP;

typedef struct MAP_GENERAL {//ESTRUCTURA DE DATOS
                            //"UNA POR CADA SISTEMA"
          struct UNIDAD_PALABRA *p; // arreglo de palabras
          int                  tam; // cantidad m xima de palabras
          //int                  min; // posici¢n m¡nima de un bloque
          struct MAP          *map; // pila ordenada, de estructuras MAP
          // tiempo de procesamiento
          int                clock_1; // f_MAP
          int                clock_2; // MAP_salida
          int                clock_3; // lee_bloque_MAP
          int                clock_4; // escribe_bloque_MAP
          int                clock_5; // lee_MAP
          int                clock_6; // escribe_MAP
          int                clock_7; // asignar_MAP
          int                clock_8; // libera_memoria_MAP
} MAP_GENERAL;

MAP_GENERAL  map_g; //variable global

typedef struct INSTRUCCION_MAP{//  Estructura de datos,
                                //para una instrucci¢n de la memoria MAP
          BYTE            codigo_de_operacion;//se usan los tres primeros bits
          int             codigo_de_salto;//¡ndice del tipo de salto
          CELDA           d;// dato
          CELDA           m;// dato de m scara
          int             dato_patron;// dato del sistema para la selecci¢n por patr¢n
          int             dir_patron;// direcci¢n del sistema para la selecci¢n por patr¢n

          char                   *nombre;//nombre de macro
          int                     n_i;// cantidad de sub-instrucciones
          struct INSTRUCCION_MAP *i;// si es distinto de NULL, los datos
                                    //de esta instrucci¢n no se tienen en cuenta

} INSTRUCCION_MAP;

struct SALIDA_ASOCIATIVA {
          int  sa; //suma l¢gica de direcciones
          int  sb; //suma l¢gica de direcciones negadas
};


// DECLARACIàN DE FUNCIONES

//inicializa y libera el sistema de memoria
int       inicializa_MAP(int tam);
int       libera_memoria_global_MAP();
int       inicia_clock();
//lee y escribe (en forma aleatoria)
CELDA     lee_MAP(int dir);//lectura simple
int       escribe_MAP(int dir, CELDA d);//escritura simple
CELDA     lee_bloque_MAP(MAP *map, int dir);//lectura por bloque
int       escribe_bloque_MAP(MAP *map, int dir, CELDA d);//escritura por bloque
//crea y libera bloques de memoria
MAP       *asignar_MAP(int bloque, int patron);//funci¢n principal

int       libera_memoria_MAP(MAP *map);//funci¢n principal

//ejecuta instrucciones
struct    SALIDA_ASOCIATIVA MAP_salida(MAP *map,
                    BYTE codigo_de_operacion, int codigo_de_salto,
                    CELDA d, CELDA m, int dato_patron, int dir_patron);
#define   s_MAP(a,b,c,d,e,f,g)    MAP_salida(a,b,c,d,e,f,g)
int       f_MAP(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,
                 CELDA d, CELDA m, int dato_patron, int dir_patron);

struct    SALIDA_ASOCIATIVA s2_MAP(MAP *map,
                    BYTE codigo_de_operacion, int codigo_de_salto,
                    CELDA d, CELDA m, int dato_patron, int dir_patron);
int       f2_MAP(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,
                 CELDA d, CELDA m,
                 int dato_patron, int dir_patron);
//de configuraci¢n del sistema
int       tipo_de_salto_MAP(int codigo_de_salto);
#ifndef USUARIO_TIPO_DE_SALTO_MAP
 #define  TIPO_DE_SALTO_MAP(s) tipo_de_salto_MAP(s)
#endif

//funciones auxiliares
int  normaliza_patron_MAP(MAP *map, int *dato_patron, int *dir_patron);
int  normaliza_patron_mascara_MAP(MAP *map,
                                  int *dato_patron, int *dir_patron);
int  busca_asignar_MAP_2(MAP *map, MAP *m_m, int tam, int cod_patron);
MAP  *busca_asignar_MAP(int tam, int cod_patron);
int  libera_memoria_MAP_2(MAP *map, MAP *m_m);

//þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ

#ifdef __cplusplus
}
#endif

#endif
