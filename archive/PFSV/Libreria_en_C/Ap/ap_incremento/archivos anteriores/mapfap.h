/*****************************************************************************

                     PROTOTIPOS DE FUNCIONES PARA LA
                     LA CREACIÓN DE APLICACIONES DE LA
                     MEMORIA ASOCIATIVA

CREADOR: DIEGO GERARDO LARROSA
FECHA:  30-06-04
*****************************************************************************/
#ifndef   __MAPFAP_H__
#define   __MAPFAP_H__

#include<map/map2.c>
#include "mapext.c"

/*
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
*/

/* Banderas para la detección de errores en el manejo de datos */
#define MAP_SIN_ERROR                        0
#define MAP_ERROR_DESBORDE                   1
#define MAP_ERROR_COMA                       2
#define MAP_ERROR_DE_CONVERSION              4
//#define MAP_ERROR_                           1

/* Banderas para el acceso a los datos */
#define MAP_DATO_MODIFICABLE                 0
#define MAP_DATO_NO_MODIFICABLE              1
#define MAP_DATO_AUXILIAR                    0
#define MAP_DATO                             2
#define MAP_DATO_RESULTADO                   4

/* Banderas para la representación de números enteros */
#define MAP_MODULO                           1
#define MAP_SIGNO_Y_MODULO                   2
#define MAP_COMPLEMENTO_A_UNO                3
#define MAP_COMPLEMENTO_A_DOS                4

/* Estructura del formato de datos */
typedef struct MAP_FORMATO_DE_DATO {
          // Representación de números enteros
          int tipo;
                  // 1: M¢dulo
                  // 2: Signo y m¢dulo
                  // 3: Complemento a uno
                  // 4: Complemento a dos
          // Indica la utilización por parte de las operaciones:
          int acceso;
                  // Banderas:
                  // 0: modificable (MAP_DATO_MODIFICABLE)
                  // 1: no modificable (MAP_DATO_NO_MODIFICABLE)
                  // 0: dato auxiliar (MAP_DATO_AUXILIAR)
                  // 2: dato (MAP_DATO)
                  // 4: resultado (MAP_DATO_RESULTADO)
          // Ubicación y tamaño
          unsigned int dato_patron;
          unsigned int dir_patron;
          // Información del número
          unsigned long long int dato;  // número
          int coma;                     // posición de la coma
          int tam;                      // cantidad de bits
          // Máscara de errores
          int error;                    // indicador de error

} MAP_FORMATO_DE_DATO;

// Realiza la prueba de formato
#define MAP_CONTROL_DE_FORMATO_DE_DATO          1

/*  Limita la cantidad de bits que se utiliza en
   todas las operaciones, y contiene un arreglo de
   información de datos.

   Las operaciones son las siguientes:

   -suma
   -resta
   -multiplicación
   -división
   -booleanas
   -de manejo de bits
*/
/* Estructura del formato de operación */
typedef struct MAP_FORMATO_DE_OPERACION {
          // tamaño de la oprración, potencia de dos
          int t_2;
          // datos, auxiliares y resultado
          int n; // número de datos
          MAP_FORMATO_DE_DATO *fd; // arreglo de datos          

} MAP_FORMATO_DE_OPERACION;

/* Funciones básicas */
/* Compara dos formatos */
int MAP_compara_formato_de_dato(MAP_FORMATO_DE_DATO *a, MAP_FORMATO_DE_DATO *b);
/* Controla que los datos sean uniformes */
int MAP_controla_uniforme_formato_de_dato(MAP_FORMATO_DE_DATO *a);
/* Controla que el dato est‚ alineado */
int MAP_controla_alineacion_formato_de_dato(MAP_FORMATO_DE_DATO *a);
/* incrementa en un bit la direcci¢n, en relaci¢n al dato de la selecci¢n
 por patr¢n.

 Ejemplo:
 01100101  --> dato
 -00--0-0  --> direcci¢n
 -00--0-1  --> direcci¢n + 1
 -00--1-0  --> direcci¢n + 2
 -00--1-1  --> direcci¢n + 3
 -01--0-0  --> direcci¢n + 4
 -01--0-1  --> direcci¢n + 5
*/
int MAP_incremento_tipo_seleccion_por_patron(int *inc_dir, int dto);

int lee_bit_de_int(int i, int dato);
int escribe_bit_de_int(int i, int *dato, int q);
int incremento_de_dir(int *inc_dir, int dto, int i);

/* funci¢n que calcula la selecci¢n por patr¢n, con los bits de un 'int' */
unsigned int calcula_seleccion_por_patron_int(int sp_dato, int _sp_dir);















/*******************************************************************************
                          Aritmética
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_ARITMETICAS_MAP

// Suma en complemento a dos
int MAP_suma_c2(MAP *map,                    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION  *ad ); // estructura de datos auxiliares

// Suma en complemento a uno
int MAP_suma_c1(MAP *map,                    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION  *ad ); // estructura de datos auxiliares

// Resta en complemento a dos
int MAP_resta_c2(MAP *map,                     // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// Resta en complemento a uno
int MAP_resta_c1(MAP *map,                     // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// Multiplicación en complemento a dos
int MAP_multiplicacion_c2(MAP *map,     // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// Multiplicación en complemento a uno
int MAP_multiplicacion_c1(MAP *map,     // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// División en complemento a dos
int MAP_division_c2(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// División en complemento a uno
int MAP_division_c1(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

#endif
















/*******************************************************************************
                      Funciones matemáticas
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_MATEMATICAS_MAP

// Raíz cuadrada
int MAP_raiz_cuadrada(MAP *map,      // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

#endif












/*******************************************************************************
                    Funciones para la comparación
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_PARA_LA_COMPARACION_MAP

// Igual en complemento a dos
int MAP_igual_c2(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// Igual en complemento a uno
int MAP_igual_c1(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// Menor o igual en complemento a dos
int MAP_menor_o_igual_c2(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// Menor o igual en complemento a uno
int MAP_menor_o_igual_c1(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// Menor o igual en complemento a dos
int MAP_mayor_o_igual_c2(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// Menor o igual en complemento a uno
int MAP_mayor_o_igual_c1(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

#endif












/*******************************************************************************
                          Complemento
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_COMPLEMENTO_MAP

// En complemento a dos
int MAP_complemento_c2(MAP *map,   // puntero del bloque
        unsigned int spc_dato,     // dato de la distribución compleja
        unsigned int spc_dir,        // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// En complemento a uno
int MAP_complemento_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,     // dato de la distribución compleja
        unsigned int spc_dir,        // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

#endif











/*******************************************************************************
                       Incremento y decremento
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_INCREMENTO_MAP

/* T1: con dos instrucciones por celda */
int MAPLOT1_incremento(MAP *map,      // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

int MAPLOT1_incremento_y_borrado(MAP *map,// puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

int MAPLOT1_decremento(MAP *map,      // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

int MAPLOT1_decremento_y_borrado(MAP *map,// puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

/* T2: con una instrucci¢n por celda */
int MAPLOUT2_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);     // auxiliar 2

int MAPLOUT2_incremento_y_borrado(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);     // auxiliar 2

int MAPLOUT2_decremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);     // auxiliar 2

int MAPLOUT2_decremento_y_borrado(MAP *map,// puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);     // auxiliar 2

/* T3: con saltos potencia de dos */
int MAPLOUT3_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

int MAPLOUT3_incremento_y_borrado(MAP *map,// puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

int MAPLOUT3_decremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

int MAPLOUT3_decremento_y_borrado(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

/* T4: de dos bits */
int MAPLOT4_incremento(MAP *map,      // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

int MAPLOT4_incremento_y_borrado(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

int MAPLOT4_decremento(MAP *map,      // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

int MAPLOT4_decremento_y_borrado(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1);     // auxiliar 1

#endif













/*******************************************************************************
                           Conversión
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_CONVERSION_MAP

int MAP_de_complemento_a_2_a_complemento_a_1(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

int MAP_de_complemento_a_1_a_complemento_a_2(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

#endif















/*******************************************************************************
                           Manipulación de bits
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_MANIPULACION_DE_BITS_MAP

/* Escribe 'q', por medio del formato de dato, para datos lineales */
int MAPL_escribe(MAP *map,       // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        int q);                  // selecciona si se escribe uno o cero

/* Escribe 'q', por medio del formato de dato */
int MAP_escribe(MAP *map,        // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        int q);                  // selecciona si se escribe uno o cero

/* Escribe 'd' en los bits habilitados por m */
int MAP_escribe_con_dato_y_mascara(MAP *map, // puntero del bloque
        unsigned int dto,    // dato de la selecci¢n por patr¢n
        unsigned int dir,    // direcci¢n de la selecci¢n por patr¢n
        unsigned int d,      // dato a escribir
        unsigned int m);     // m scara


// Desplazamiento
int MAP_desplazamiento_a_la_izquierda(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad, // estructura de datos auxiliares
        int n_bits); // cantidad de bits desplazados

int MAP_desplazamiento_a_la_derecha(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad, // estructura de datos auxiliares
        int n_bits); // cantidad de bits desplazados

// Distribución
int MAP_distribucion(MAP *map,         // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// Expanción
int MAP_expancion(MAP *map,            // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

#endif















/*******************************************************************************
                        Operaciones booleanas
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_BOOLEANAS_MAP

/*
RESTRICCIONES:
  - el tama¤o de los operandos tiene que ser potencia de dos
  - los operandos y el resultado tienen que tener el mismo tama¤o
  - los bits de los opernados y el resultado tienen que estar alineados
*/

/*
MAP: funci¢n para la memoria asociativa
O;   funci¢n que posee un algoritmo que funciona s¢lo si los datos est n
 ordenados verticalmente

 ORDEN VERTICAL:
 -------------------
 | Û Û Û Û Û Û Û Û | --> dato 1, primera fila
 |                 |
 | Û Û Û Û Û Û Û Û | --> dato 2, segunda fila
 |                 |
 | Û Û Û Û Û Û Û Û | --> dato 3, tercera fila
 -------------------
*/

int MAPLO_and(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r);    // resultado

int MAPLO_or(MAP *map,              // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r);     // resultado

int MAPLO_xor(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r);    // resultado

int MAPLO_not(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r);    // resultado

int MAPLO_nand(MAP *map,            // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r);    // resultado

int MAPLO_nor(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r);    // resultado

int MAPLO_xnor(MAP *map,            // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r);    // resultado

#endif

#endif
