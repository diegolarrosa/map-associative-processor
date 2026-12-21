/*****************************************************************************

                     PROTOTIPOS DE FUNCIONES PARA LA
                     LA CREACIÓN DE APLICACIONES DE LA
                     MEMORIA ASOCIATIVA

Autor: Diego Gerardo Larrosa
Fecha:  30-06-04
Fecha:  04-02-07
*****************************************************************************/
#ifndef   __MAPFAP_H__
#define   __MAPFAP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include<map/map2.h>

/* Banderas para la detecci¢n de errores en el manejo de datos */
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

/* Banderas para la representaci¢n de n£meros enteros */
#define MAP_MODULO                           1
#define MAP_SIGNO_Y_MODULO                   2
#define MAP_COMPLEMENTO_A_UNO                3
#define MAP_COMPLEMENTO_A_DOS                4
/* Indica la transformaci¢n de una representaci¢n del cero,
 para n£meros en complemento a uno */
#define MAP_CERO_TRANSFORMADO                1
#define MAP_CERO_NO_TRANSFORMADO             0

/* Estructura del formato de datos */
typedef struct MAP_FORMATO_DE_DATO {
          // Representaci¢n de n£meros enteros
          int tipo;
                  // 1: M¢dulo
                  // 2: Signo y m¢dulo
                  // 3: Complemento a uno
                  // 4: Complemento a dos
          // Para complemento a uno, indica si est  corregido una
          //representaci¢n del cero
          int correccion_del_cero;
          // Indica la utilizaci¢n por parte de las operaciones:
          int acceso;
                  // Banderas:
                  // 0: modificable (MAP_DATO_MODIFICABLE)
                  // 1: no modificable (MAP_DATO_NO_MODIFICABLE)
                  // 0: dato auxiliar (MAP_DATO_AUXILIAR)
                  // 2: dato (MAP_DATO)
                  // 4: resultado (MAP_DATO_RESULTADO)
          // Ubicaci¢n y tama¤o
          unsigned int dato_patron;
          unsigned int dir_patron;
          // Informaci¢n del n£mero
          int coma;                     // posici¢n de la coma
          int tam;                      // cantidad de bits
          // M scara de errores
          int error;                    // indicador de error

} MAP_FORMATO_DE_DATO;

// Realiza la prueba de formato
#ifndef MAP_CONTROL_DE_FORMATO_DE_DATO
 #define MAP_CONTROL_DE_FORMATO_DE_DATO          1
#endif 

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
/*
typedef struct MAP_FORMATO_DE_OPERACION {
          // tamaño de la oprración, potencia de dos
          int t_2;
          // datos, auxiliares y resultado
          int n; // número de datos
          MAP_FORMATO_DE_DATO *fd; // arreglo de datos          

} MAP_FORMATO_DE_OPERACION;
*/

/* Funciones básicas */
/* Compara dos formatos */
int MAP_compara_formato_de_dato(MAP_FORMATO_DE_DATO *a, MAP_FORMATO_DE_DATO *b);
/* Controla que los datos sean uniformes */
int MAP_controla_uniforme_formato_de_dato(MAP_FORMATO_DE_DATO *a);
/* Controla que el dato est‚ alineado */
int MAP_controla_alineacion_formato_de_dato(MAP_FORMATO_DE_DATO *a);
/* Controla que los datos tengan una ubicaci¢n especial, tambi‚n
tienen que ser uniformes
*/
int MAP_controla_ubicacion_de_seleccion_por_patron(int dto, int dir);
/* Controla que los datos tengan una ubicaci¢n especial inversa, tambi‚n
tienen que ser uniformes
*/
int MAP_controla_ubicacion_inv_de_seleccion_por_patron(int dto, int dir);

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

#ifndef MAP_CONTROL_DE_SELECCION_POR_PATRON
 #define MAP_CONTROL_DE_SELECCION_POR_PATRON  1//activa control para los
#endif 
//valores de la selecci¢n por patr¢n

/* Encuentra y devuelve el primer uno de 'dto'*/
int MAP_primer_uno_de_dato(int dto);
/* Encuentra y devuelve el primer uno de 'dto',
para datos uniformes*/
int MAPU_primer_uno_de_dato(int dto);
/* Encuentra y devuelve el £ltimo uno de 'dto'*/
int MAP_ultimo_uno_de_dato(int dto);
/* Encuentra y devuelve el £ltimo uno de 'dto',
para datos uniformes*/
int MAPU_ultimo_uno_de_dato(int dto);


/* Detecta errores */
#ifndef MAP_ACTIVA_DETECCION_DE_ERRORES
 #define MAP_ACTIVA_DETECCION_DE_ERRORES 1
#endif 

/* Calcula el ¡ndice de desplazamiento que genera n,
a partir de la f¢rmula: n=1<<i, i: ¡ndice */
int indice_de_desplazamiento(int n);

/* Calcula el ¡ndice de desplazamiento que genera n,
a partir de la f¢rmula: n=1<<i, i: ¡ndice */
int indice_de_desplazamiento64(long long int n);


#ifndef DEFINE_FUNCIONES_DE_MANIPULACION_DE_BITS_MAP

int MAP_lee_bit_de_int(int i, int dato);
/* escribe 'q' en 'dato', en la posici¢n de bit 'i'*/
int MAP_escribe_bit_de_int(int i, int *dato, int q);

int MAP_incremento_de_dir(int *inc_dir, int dto, int i);
/* copia el contenido de 'i' en 'inc_dir', con el patr¢n de unos de 'dto'*/
int MAPU_incremento_de_dir(unsigned int *inc_dir,unsigned int dto, int i);
/* funci¢n que calcula la selecci¢n por patr¢n, con los bits de un 'int'*/
unsigned int MAP_calcula_seleccion_por_patron_int(
                   unsigned int sp_dato,      // dato de la selecci¢n por patr¢n
                   unsigned int _sp_dir,      // direcci¢n de la selecci¢n por patr¢n
                   unsigned int tam,          // tama¤o en bits
                   unsigned int _primer_uno); // primer uno del dato

#endif


/*********************************************************
 SELECCIàN DE PROCESO:
 Selecciona partes de la funci¢n
*********************************************************/
//SELECCIONA EL PROCESO INICIAL
#define MAP_SEL_P_INICIO  1
//SELECCIONA EL PROCESO INTERMEDIO
#define MAP_SEL_P_MEDIO   2
//SELECCIONA EL PROCESO FINAL
#define MAP_SEL_P_FIN     4


/* CONSTANTES PARA LA DETECCIàN DE ERRORES EN LAS FUNCIONES
*/
/* FORMATO DE DATO */
#define MAP_ERR_FD_NO_LINEAL         1 // ocupa mas de una l¡nea
#define MAP_ERR_FD_DISTINTO          2 // formato distinto
#define MAP_ERR_FD_NO_UNIFORME       3 // dato no uniforme
#define MAP_ERR_FD_EN_REPRESENTACION 4 // incorrecta representaci¢n de enteros
#define MAP_ERR_FD_OTRO              5 // otro error en el formato

/* SELECCIàN POR PATRàN */
#define MAP_ERR_SP_UBICACION_E       8 // ubicaci¢n no especial
#define MAP_ERR_SP_UBICACION_I       9 // ubicaci¢n no especial inversa
#define MAP_ERR_SP_SIN_SEPARACION   10 // no posee separaci¢n
#define MAP_ERR_SP_S_DISTINTO       11 // separaci¢n distinta
#define MAP_ERR_SP_SUPERPOSICION    12 // los datos se superponen
#define MAP_ERR_SP_L_DISTINTO       13 // no est n en la misma l¡nea
#define MAP_ERR_SP_OTRO             14 // otro error en la selecci¢n
#define MAP_ERR_SP_DISTINTO         15 // selecci¢n por patr¢n distinta

/* PARA LA FUNCIàN
*/
#define MAP_ERR_BOOL                16 // error en funci¢n booleana
#define MAP_ERR_COMP                32 // error en funci¢n de comparaci¢n
#define MAP_ERR_CMPL                48 // error en funci¢n de complemento
#define MAP_ERR_CONV                64 // error en funci¢n de conversi¢n
#define MAP_ERR_DESP                80 // error en funci¢n de desplazamiento
#define MAP_ERR_INCR                96 // error en funci¢n de incremento y decremento
#define MAP_ERR_MBIT               112 // error en funci¢n de manipulaci¢n de bits
#define MAP_ERR_MULT               128 // error en la multiplicaci¢n
#define MAP_ERR_SUMA               144 // error en la suma
#define MAP_ERR_REST               160 // error en la resta
#define MAP_ERR_DIVI               176 // error en la divisi¢n
#define MAP_ERR_RAIZ               192 // error en la ra¡z cuadrada
#define MAP_ERR_PROC               208 // error en funci¢n de procesamiento
#define MAP_ERR_FLOT               224 // error en funci¢n de coma flotante

















/*******************************************************************************
                         Aritm‚tica
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_ARITMETICAS_SUMA_MAP

#ifndef MAP_CONTROLA_SUMA_CON_DOS_AUXILIARES
 #define MAP_CONTROLA_SUMA_CON_DOS_AUXILIARES  8
#endif

/* Suma en complemento a dos, con dos l¡neas auxiliares
cdym: con dato y m scara
*/
int MAPOLUE_suma_con_dos_auxiliares_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // operando 1
        unsigned int m2,            // operando 2
        unsigned int m3,            // resultado
        unsigned int m4,            // auxiliar 1
        unsigned int m5);           // auxiliar 2
/* Suma en complemento a dos, con dos l¡neas auxiliares
*/
int MAPOLUE_suma_con_dos_auxiliares_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);   // auxiliar 2
/* Suma en complemento a dos, con una l¡nea auxiliar.
cdym: con dato y m scara
*/
int MAPOLUE_suma_con_un_auxiliar_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // operando 1
        unsigned int m2,            // operando 2
        unsigned int m3,            // resultado
        unsigned int m4);           // auxiliar 1
/* Suma en complemento a dos, con una l¡nea auxiliar.
*/
int MAPOLUE_suma_con_un_auxiliar_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1
/* Suma en complemento a uno, con dos l¡neas auxiliares
*/
int MAPOLUE_suma_con_dos_auxiliares_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);   // auxiliar 2
/* T3: con saltos potencia de dos
cdym: con dato y m scara
 Para la suma en complemento a 1
*/
int MAPLOUET3_incremento_para_c1_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,         // dato de la distribuci¢n compleja
        unsigned int dto1,             // dato
        unsigned int dir,              // direcci¢n
        unsigned int m1,               // operando
        unsigned int m2,               // auxiliar 1
        int seleccion_de_proceso);
/* Suma en complemento a uno, con una l¡nea auxiliar
*/
int MAPOLUE_suma_con_un_auxiliar_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1


int MAPOLUE_detecta_error_en_la_suma(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        // datos de la suma
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        // salida
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1

#endif





#ifndef DEFINE_FUNCIONES_ARITMETICAS_RESTA_MAP

/* Resta en complemento a dos, con dos l¡neas auxiliares
*/
int MAPOLUE_resta_con_dos_auxiliares_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);   // auxiliar 2
/* Resta en complemento a dos, con una l¡nea auxiliar.
*/
int MAPOLUE_resta_con_un_auxiliar_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1
/* Resta en complemento a uno, con dos l¡neas auxiliares
*/
int MAPOLUE_resta_con_dos_auxiliares_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);   // auxiliar 2
/* Resta en complemento a uno, con una l¡nea auxiliar
*/
int MAPOLUE_resta_con_un_auxiliar_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1

#endif



#ifndef DEFINE_FUNCIONES_ARITMETICAS_MULTIPLICACION_MAP

/*   ORDEN DE DATOS PARA LA MULTIPLICACIàN
     -------------------------------------
EJEMPLO:
                                celda
    8   7   6   5   4   3   2   1
  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
  ³  b³ x1³  b³ x1³  a³ x1³  a³ x1³ 1 bit
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x3³   ³ x3³   ³ x3³   ³ x3³ 3
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x4³   ³ x4³   ³   ³   ³   ³ 4
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x5³   ³ x5³   ³   ³   ³   ³ 5
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x6³   ³ x6³   ³   ³   ³   ³ 6
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
  b: multiplicando
  a: multiplicador
  s: producto
  x1,x2,x3,x4,x5,x6: auxiliares

  RESTRICCIONES DE UBICACIàN:
  
  x1,s,x3,x4,x5,x6: con ubicaci¢n especial
  a y b: en cualquier posici¢n
  x2: en cualquier posici¢n, menos en el orden especial (a la izquierda)

  Ning£n dato se tiene que superponer
*/

/* Multiplicaci¢n en complemento a dos
*/
int MAPOLUES_multiplicacion_c2(MAP *map, // puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 1l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 1l
        MAP_FORMATO_DE_DATO *x5,    // auxiliar 5, 1l
        MAP_FORMATO_DE_DATO *x6);   // auxiliar 6, 1l
/* Multiplicaci¢n en complemento a uno
*/
int MAPOLUES_multiplicacion_c1(MAP *map, // puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 1l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 1l
        MAP_FORMATO_DE_DATO *x5,    // auxiliar 5, 1l
        MAP_FORMATO_DE_DATO *x6);   // auxiliar 6, 1l

#endif



#ifndef DEFINE_FUNCIONES_ARITMETICAS_DIVISION_MAP

/*   ORDEN DE DATOS PARA LA DIVISIàN
     -------------------------------------
EJEMPLO:
                                celda
    8   7   6   5   4   3   2   1
  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
  ³  b³ x1³  b³ x1³  a³ x1³  a³ x1³ 1 bit
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x3³   ³ x3³   ³ x3³   ³ x3³ 3
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x4³   ³ x4³   ³ x4³   ³ x4³ 4
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x5³   ³ x5³   ³ x5³   ³ x5³ 5
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 6
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
  b: divisor
  a: dividendo
  s: cociente
  x1,x2,x3,x4,x5: auxiliares

  RESTRICCIONES DE UBICACIàN:
  x1,s,x3,x4,x5: con ubicaci¢n especial
  a y b: en cualquier posici¢n
  x2: en cualquier posici¢n, menos en el orden especial (a la izquierda)

  Ning£n dato se tiene que superponer
*/

/* Divisi¢n en complemento a dos
*/
int MAPOLUES_division_c2(MAP *map, // puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 2l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 2l
        MAP_FORMATO_DE_DATO *x5);   // auxiliar 5, 2l
/* Divisi¢n en complemento a uno
*/
int MAPOLUES_division_c1(MAP *map, // puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 2l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 2l
        MAP_FORMATO_DE_DATO *x5);   // auxiliar 5, 2l

#endif



/*******************************************************************************
                       Funciones matem ticas
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_MATEMATICAS_RAIZ_CUADRADA_MAP

/*   ORDEN DE DATOS PARA LA RAÖZ CUADRADA
     -------------------------------------
EJEMPLO:
                                celda
    8   7   6   5   4   3   2   1
  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
  ³  a³ x1³  a³ x1³   ³ x1³   ³ x1³ 1 bit
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x6³ x3³ x6³ x3³ x6³ x3³ x6³ x3³ 3
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x7³ x4³ x7³ x4³ x7³ x4³ x7³ x4³ 4
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ * ³ x5³ * ³ x5³ * ³ x5³ * ³ x5³ 5
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ * ³   ³ * ³   ³ * ³   ³ * ³   ³ 6
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
  b: radicando
  s: cociente
  x1,x2,x3,x4,x5,x6,x7: auxiliares
  *: bits utilizados pero no modificados

  RESTRICCIONES DE UBICACIàN:
  x1,s,x3,x4,x5: con ubicaci¢n especial
  x6,x7: con ubicaci¢n especial inversa
  a: en cualquier posici¢n
  x2: en cualquier posici¢n, menos en el orden especial (a la izquierda)

  Ning£n dato se tiene que superponer
*/

/* Ra¡z Cuadrada
*/
int MAPOLUES_raiz_cuadrada(MAP *map,// puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 2l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 2l
        MAP_FORMATO_DE_DATO *x5,    // auxiliar 5, 2l
        MAP_FORMATO_DE_DATO *x6,    // auxiliar 6, 2l
        MAP_FORMATO_DE_DATO *x7);   // auxiliar 7, 2l

#endif



/*******************************************************************************
                         Funciones para la comparaci¢n
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_PARA_LA_COMPARACION_MAP

/* Cambia la transformaci¢n del cero, para n£meros en complemento a uno
*/
#ifndef MAP_ACTIVA_TRANSFORMACION_DEL_CERO_POSITIVO
 #define MAP_ACTIVA_TRANSFORMACION_DEL_CERO_POSITIVO   1
#endif


/* Comparaci¢n de todos los bits del dato, con saltos en cascada
potencia de dos.

Utilidad:
- Transformaci¢n del cero
- B£squeda
*/
/*
- Si todos los bits poseen uno, el primer bit queda en uno
- Si al menos un bit posee cero, el primer bit cambia a cero
*/
int MAPLUE_compara_todos_unos_descendente(MAP *map,// puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso);
/*
- Si todos los bits poseen cero, el primer bit queda en cero
- Si al menos un bit posee uno, el primer bit cambia a uno
*/
int MAPLUE_compara_todos_ceros_descendente(MAP *map,// puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso);
/*
- Si todos los bits poseen uno, el £ltimo bit queda en uno
- Si al menos un bit posee cero, el £ltimo bit cambia a cero
*/
int MAPLUI_compara_todos_unos_ascendente(MAP *map,// puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso);
/*
- Si todos los bits poseen cero, el £ltimo bit queda en cero
- Si al menos un bit posee uno, el £ltimo bit cambia a uno
*/
int MAPLUI_compara_todos_ceros_ascendente(MAP *map,// puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso);
/* Rellena con unos a partir del £ltimo uno

Utilidad:
- Comparaci¢n
*/
int MAPLUI_rellena_con_unos_ultimo_uno(MAP *map,  // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso);

/* Rellena con unos a partir del £ltimo uno, para la normalizaci¢n

Utilidad:
- Normalizaci¢n
*/
int MAPLUI_rellena_con_unos_ultimo_uno_2(MAP *map,  // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir);     // direcci¢n

/* Transforma el cero positivo en cero negativo, para datos en
COMPLEMENTO A UNO
*/
int MAPOLUE_transforma_el_cero_positivo_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1
/* Transforma el cero negativo en cero positivo, para datos en
COMPLEMENTO A UNO
*/
int MAPOLUE_transforma_el_cero_negativo_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1

/* FUNCIàN PARA COMA FLOTANTE
 Compara e indica si el exponente le da al n£mero, un valor de cero
 - si indica cero, el primer bit de r queda en cero
 - si indica no cero, el primer bit de r cambia a uno
*/
int MAPOLUE_si_el_exponente_indica_cero(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r);    // resultado

/* Si la mantisa contiene todos los bits en cero, el primer bit queda en cero,
de lo contrario cambia a uno
 
linea 1:   XXXX(mantisa)XXXXXX 
*/
int MAPLUE_indica_si_el_dato_no_es_cero(MAP *map,// puntero del bloque
        unsigned int spc_dato,                   // dato de la distribuci¢n compleja
        unsigned int spc_dir,                    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *mantisa);           // mantisa

/* Transforma el cero positivo en cero negativo, para datos en
COMPLEMENTO A UNO, y ubicaci¢n especial inversa
*/
int MAPOLUI_transforma_el_cero_positivo_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1
/* Transforma el cero negativo en cero positivo, para datos en
COMPLEMENTO A UNO, y ubicaci¢n especial inversa
*/
int MAPOLUI_transforma_el_cero_negativo_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1
/* Igual en complemento a dos, para datos
con orden especial
- Si el primer bit de 'r' es uno ----> datos iguales
- Si el primer bit de 'r' es cero ---> datos distintos
*/
int MAPOLUE_igual_c2(MAP *map,      // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r);    // auxiliar
/* Igual en complemento a uno
- Si el primer bit de 'r' es uno ----> datos iguales
- Si el primer bit de 'r' es cero ---> datos distintos
*/
int MAPOLUE_igual_c1(MAP *map,      // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // auxiliar
        int seleccion_de_proceso);
/* Igual en complemento a dos, para datos
con orden especial inverso
- Si el £ltimo bit de 'r' es uno ----> datos iguales
- Si el £ltimo bit de 'r' es cero ---> datos distintos
*/
int MAPOLUI_igual_c2(MAP *map,      // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r);    // auxiliar
/* Igual en complemento a uno
- Si el £ltimo bit de 'r' es uno ----> datos iguales
- Si el £ltimo bit de 'r' es cero ---> datos distintos
*/
int MAPOLUI_igual_c1(MAP *map,          // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // auxiliar
        int seleccion_de_proceso);
/* Menor o igual en m¢dulo

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' menor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' menor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'

cdym: con dato y m scara
*/
int MAPOLUI_menor_o_igual_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // operando 1
        unsigned int m2,            // operando 2
        unsigned int m3,            // auxiliar 1
        unsigned int m4);           // auxiliar 2
/* Menor o igual en complemento a dos

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' menor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' menor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'

cdym: con dato y m scara
*/
int MAPOLUI_menor_o_igual_c2_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // operando 1
        unsigned int m2,            // operando 2
        unsigned int m3,            // auxiliar 1
        unsigned int m4);           // auxiliar 2
/* Menor o igual en complemento a dos

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' menor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' menor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'
*/
int MAPOLUI_menor_o_igual_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,     // dato de la distribuci¢n compleja
        unsigned int spc_dir,      // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,    // operando 1
        MAP_FORMATO_DE_DATO *b,    // operando 2
        MAP_FORMATO_DE_DATO *r1,   // resultado 1
        MAP_FORMATO_DE_DATO *r2);  // resultado 2
/* Menor o igual en complemento a uno

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' menor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' menor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'
*/
int MAPOLUI_menor_o_igual_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,     // dato de la distribuci¢n compleja
        unsigned int spc_dir,      // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,    // operando 1
        MAP_FORMATO_DE_DATO *b,    // operando 2
        MAP_FORMATO_DE_DATO *r1,   // resultado 1
        MAP_FORMATO_DE_DATO *r2,   // resultado 2
        int seleccion_de_proceso);
/* Mayor o igual en complemento a dos

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' mayor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' mayor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'
*/
int MAPOLUI_mayor_o_igual_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,     // dato de la distribuci¢n compleja
        unsigned int spc_dir,      // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,    // operando 1
        MAP_FORMATO_DE_DATO *b,    // operando 2
        MAP_FORMATO_DE_DATO *r1,   // resultado 1
        MAP_FORMATO_DE_DATO *r2);  // resultado 2
/* Mayor o igual en complemento a uno

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' mayor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' mayor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'
*/
int MAPOLUI_mayor_o_igual_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,     // dato de la distribuci¢n compleja
        unsigned int spc_dir,      // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,    // operando 1
        MAP_FORMATO_DE_DATO *b,    // operando 2
        MAP_FORMATO_DE_DATO *r1,   // resultado 1
        MAP_FORMATO_DE_DATO *r2,   // resultado 2
        int seleccion_de_proceso);

#endif



/*******************************************************************************
                         Complemento
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_COMPLEMENTO_MAP

/* En complemento a dos */
int MAPOLUE_complemento_c2(MAP *map, // puntero del bloque
        unsigned int spc_dato,       // dato de la distribuci¢n compleja
        unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,      // operando
        MAP_FORMATO_DE_DATO *r,      // resultado
        MAP_FORMATO_DE_DATO *x1,     // auxiliar 1
        int seleccion_de_proceso);
/* En complemento a uno */
int MAPOL_complemento_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,       // dato de la distribución compleja
        unsigned int spc_dir,        // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,      // operando
        MAP_FORMATO_DE_DATO *r);     // resultado

/* Detecta error de complemento en complemento a dos */
int MAPOLUE_detecta_error_en_complemento_c2(MAP *map, // puntero del bloque
        unsigned int spc_dato,       // dato de la distribuci¢n compleja
        unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,      // operando
        MAP_FORMATO_DE_DATO *x1);    // auxiliar 1

#endif



/*******************************************************************************
                         Incremento y decremento
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_INCREMENTO_MAP

/* T6: con cuatro instrucciones por celda. Para la suma
cdym: Con dato y m scara.
*/
int MAPLOT6_incremento_cdym(MAP *map, // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int dto1,            // dato
        unsigned int dir,             // direcci¢n
        unsigned int m1,              // operando
        unsigned int m2,              // auxiliar 1
        int seleccion_de_proceso);
/* T1: con dos instrucciones por celda
cdym: Con dato y m scara.
*/
int MAPLOT1_incremento_cdym(MAP *map, // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int dto1,            // dato
        unsigned int dir,             // direcci¢n
        unsigned int m1,              // operando
        unsigned int m2,              // auxiliar 1
        int seleccion_de_proceso);
/* T1: con dos instrucciones por celda */
int MAPLOT1_incremento(MAP *map,      // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso);

int MAPLOT1_decremento(MAP *map,      // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso);
/* T2: con una instrucci¢n por celda */
int MAPLOUT2_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2,      // auxiliar 2
        int seleccion_de_proceso);

int MAPLOUT2_decremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2,      // auxiliar 2
        int seleccion_de_proceso);
/* T3: con saltos potencia de dos */
int MAPLOUET3_incremento(MAP *map,    // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso);
/* T3: con saltos potencia de dos
cdym: con dato y m scara
*/
int MAPLOUET3_incremento_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,         // dato de la distribuci¢n compleja
        unsigned int dto1,             // dato
        unsigned int dir,              // direcci¢n
        unsigned int m1,               // operando
        unsigned int m2,               // auxiliar 1
        int seleccion_de_proceso);

int MAPLOUET3_decremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso);
/* T4: de dos bits */
int MAPLOT4_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso);

int MAPLOT4_decremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso);

#endif





/*******************************************************************************
                         Conversi¢n
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_CONVERSION_MAP

/*
CAMBIA LA FORMA DE REPRESENTACIàN DE NéMEROS ENTEROS
*/
/* DE COMPLEMENTO A DOS A COMPLEMENTO A UNO */
int MAPOLUE_de_complemento_a_2_a_complemento_a_1(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // operando en complemento a dos
        MAP_FORMATO_DE_DATO *r,  // resultado en complemento a uno
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2, // auxiliar 2
        int seleccion_de_proceso);
/* DE COMPLEMENTO A UNO A COMPLEMENTO A DOS */
int MAPOLUE_de_complemento_a_1_a_complemento_a_2(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // operando en complemento a uno
        MAP_FORMATO_DE_DATO *r,  // resultado en complemento a dos
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2, // auxiliar 2
        int seleccion_de_proceso);

#endif





/*******************************************************************************
                         Manipulaci¢n de bits
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_MANIPULACION_DE_BITS_MAP

/* Copia el dato de 'a' en 'b'
*/
int MAPOL_copia(MAP *map,        // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b); // dato a escribir
/* Copia condicional a q
 - si q==0, b queda igual
 - si q==1, copia a en b
*/
int MAPOL_copia_cond_uno(MAP *map,// puntero del bloque
        unsigned int spc_dato,    // dato de la distribuci¢n compleja
        unsigned int spc_dir,     // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *q,   // dato a comparar
        MAP_FORMATO_DE_DATO *a,   // dato a copiar
        MAP_FORMATO_DE_DATO *b);  // dato a escribir
/* Copia condicional a q
 - si q==1, b queda igual
 - si q==0, copia a en b
*/
int MAPOL_copia_cond_cero(MAP *map,// puntero del bloque
        unsigned int spc_dato,    // dato de la distribuci¢n compleja
        unsigned int spc_dir,     // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *q,   // dato a comparar
        MAP_FORMATO_DE_DATO *a,   // dato a copiar
        MAP_FORMATO_DE_DATO *b);  // dato a escribir
/* Copia a en b */
int MAPLUS_copia_en_diagonal(MAP *map,        // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b); // dato a escribir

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
/* Copia a en b, los dos poseen un bit */
int MAP_copia_dato_de_un_bit(MAP *map,   // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b,  // dato destino
        int seleccion_de_proceso);
/* Selecciona todas las celdas que contienen el dato */
int MAP_selecciona_celdas(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a);    // dato

/* Escribe 'q', por medio del formato de dato */
int MAP_escribe_un_bit(MAP *map, // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        unsigned int pos,        // selecciona la posici¢n del bit a escribir
        int q);                  // selecciona si se escribe uno o cero
/* Escribe 'q', por medio del formato de dato
ss: sin selecci¢n
*/
int MAP_escribe_un_bit_ss(MAP *map, // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        unsigned int pos,        // selecciona la posici¢n del bit a escribir
        int q);                  // selecciona si se escribe uno o cero

/* Escribe 'd' en los bits habilitados por m */
int MAP_escribe_con_dato_y_mascara(MAP *map, // puntero del bloque
        unsigned int dto,    // dato de la selecci¢n por patr¢n
        unsigned int dir,    // direcci¢n de la selecci¢n por patr¢n
        unsigned int d,      // dato a escribir
        unsigned int m);     // m scara
/*
// Distribuci¢n
int MAP_distribucion(MAP *map,         // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares
*/
/* Expanci¢n con escritura de la informaci¢n de la primer celda */
int MAPUE_expansion_con_escritura(MAP *map,  // puntero del bloque
        unsigned int spc_dato,  // dato de la distribuci¢n compleja
        unsigned int dto1,      // dato
        unsigned int dir,       // direcci¢n
        unsigned int d,         // dato
        unsigned int m);        // m scara
/* Expanci¢n con escritura de la informaci¢n de la primer celda
 Para uso final
*/
int MAPUE_expansion_con_escritura2(MAP *map,  // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a); // dato a escribir

/* Expanci¢n de la informaci¢n de la primer celda */
int MAPUE_expansion(MAP *map,  // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int dir);     // direcci¢n

int MAPU_expansion(MAP *map,   // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int dir);     // direcci¢n
/* Expanci¢n de la informaci¢n de la £ltima celda */
int MAPUI_expansion_de_la_ultima_celda(MAP *map,  // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int dir);     // direcci¢n

int MAPU_expansion_de_la_ultima_celda(MAP *map,   // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int dir);      // direcci¢n

#endif



/*******************************************************************************
                         Control de proceso
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_CONTROL_DE_PROCESO_MAP

/* Desplazamiento de un bit a la derecha, sin auxiliar
cmds: con mantenimiento de signo
*/
int MAPLUSE_desplazamiento_a_la_derecha_cmds(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1,    // auxiliar
        int n_bits);                // cantidad de bits desplazados


/* Prueba si puede desplazar n_bits en forma m£ltiple
- si retorna 1: salto m£ltiple
- si retorna 0: no puede realizar el salto m£ltiple
*/
int MAP_prueba_desplazamiento_multiple(
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        int n_bits);
/* Desplazamiento de bits a la izquierda en forma m£ltiple*/
int MAPLUE_desplazamiento_a_la_izquierda_mul_copia(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        unsigned int desp_minimo,   // desplazamiento m¡nomo
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de bits a la izquierda, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_izquierda_copia_cdym(MAP *map,  // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m scara
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de un bit a la izquierda, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_izquierda_copia(MAP *map,  // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        int n_bits);                // cantidad de bits desplazados

/// DESPLAZAMIENTO A LA DERECHA

/* Desplazamiento de bits a la derecha en forma m£ltiple*/
int MAPLUE_desplazamiento_a_la_derecha_mul_copia(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        unsigned int desp_minimo,   // desplazamiento m¡nomo
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de un bit a la derecha, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_derecha_copia_cdym(MAP *map,  // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m scara
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de un bit a la derecha, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_derecha_copia(MAP *map,  // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        int n_bits);                // cantidad de bits desplazados

/*   ORDEN DE DATOS PARA EL MOVIMIENTO
     ---------------------------------
EJEMPLO:
                                                                  celda
    16  15  14  13  12  11  10   9   8   7   6   5   4   3   2   1
  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
  ³   ³   ³   ³   ³   ³   ³   ³   º   ³   ³   ³   ³   ³   ³   ³   ³ 1 bit
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÎÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   º   ³   ³   ³   ³   ³   ³   ³   ³ 2
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÎÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x1³   ³ x1³   ³ x1³   ³ x1º   ³ x1³   ³ x1³   ³ x1³   ³ x1³ 3
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÎÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x2³   ³ x2³   ³ x2³   ³ x2º   ³ x2³   ³ x2³   ³ x2³   ³ x2³ 4
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÎÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³  a³   ³  a³   º   ³   ³   ³   ³   ³   ³   ³   ³ 5
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÎÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   º   ³   ³   ³   ³   ³   ³  q³   ³ 6
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÎÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   º   ³  b³   ³  b³   ³   ³   ³   ³ 7
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÎÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   º   ³   ³   ³   ³   ³   ³   ³   ³ 8
  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
  b: dato a desplazar
  a: dato desplazado
  q: dato de un bit que condiciona el proceso
  x1 y x2: auxiliar

  RESTRICCIONES DE UBICACIàN:
  
  x1 y x2: con ubicaci¢n especial
  a, b y q: en cualquier posici¢n

  Ning£n dato se tiene que superponer
*/

/* Mueve el contenido de 'a' a 'b'
*/
int MAPLUSE_mueve(MAP *map,      // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int _spc_dir,   // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b,  // dato a escribir
        MAP_FORMATO_DE_DATO *x1);// auxiliar
/* Mueve el contenido de 'a' a 'b', si 'q' contiene uno
*/
int MAPLUSE_mueve_si_q_es_uno(MAP *map,  // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int _spc_dir,   // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a mover
        MAP_FORMATO_DE_DATO *b,  // dato a escribir
        MAP_FORMATO_DE_DATO *q,  // dato que condiciona el proceso
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);// auxiliar 2
/* Mueve el contenido de 'a' a 'b', si 'q' contiene cero
*/
int MAPLUSE_mueve_si_q_es_cero(MAP *map,  // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int _spc_dir,   // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a mover
        MAP_FORMATO_DE_DATO *b,  // dato a escribir
        MAP_FORMATO_DE_DATO *q,  // dato que condiciona el proceso
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);// auxiliar 2

#endif



/*******************************************************************************
                         Desplazamiento
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_DESPLAZAMIENTO_MAP

/* Desplazamiento de bits a la izquierda, sin auxiliar.
Con 'n_bits' potencia de dos
ca1:con arrastre de uno
*/
int MAPLUSE_desplazamiento_a_la_izquierda_ca1_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados

int MAPLU_desplazamiento_a_la_izquierda_ca1_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de bits a la izquierda, sin auxiliar.
Con 'n_bits' potencia de dos
*/
int MAPLUSE_desplazamiento_a_la_izquierda_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de bits a la izquierda, sin auxiliar.
Con 'n_bits' potencia de dos
*/
int MAPLUS_desplazamiento_a_la_izquierda_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados

int MAPLU_desplazamiento_a_la_izquierda_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de un bit a la izquierda, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_izquierda(MAP *map,    // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de bits a la izquierda, con auxiliar
*/
int MAPOLU_desplazamiento_a_la_izquierda(MAP *map,    // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1,    // auxiliar
        int n_bits);                // cantidad de bits desplazados

// DESPLAZAMIENTO A LA DERECHA

/* Desplazamiento de bits a la derecha, sin auxiliar.
Con 'n_bits' potencia de dos

ca1:  con arrastre de uno
*/
int MAPLUSE_desplazamiento_a_la_derecha_ca1_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de bits a la derecha, sin auxiliar.
Con 'n_bits' potencia de dos

ca1:  con arrastre de uno
*/
int MAPLUS_desplazamiento_a_la_derecha_ca1_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento a la derecha con arrastre de uno */
int MAPLU_desplazamiento_a_la_derecha_ca1_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de bits a la derecha, sin auxiliar.
Con 'n_bits' potencia de dos
*/
int MAPLUSE_desplazamiento_a_la_derecha_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de bits a la derecha, sin auxiliar.
Con 'n_bits' potencia de dos
*/
int MAPLUS_desplazamiento_a_la_derecha_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados

int MAPLU_desplazamiento_a_la_derecha_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m scara
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de un bit a la derecha, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_derecha(MAP *map,    // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        int n_bits);                 // cantidad de bits desplazados
/* Desplazamiento de bits a la derecha, con auxiliar
*/
int MAPOLU_desplazamiento_a_la_derecha(MAP *map,    // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1,    // auxiliar
        int n_bits);                // cantidad de bits desplazados
/* Desplazamiento de un bit a la derecha, sin auxiliar
cmds: con mantenimiento de signo
*/
int MAPLUS_desplazamiento_a_la_derecha_cmds(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        int n_bits);                // cantidad de bits desplazados

/* Expande el bit de signo
*/
int MAPOLUE_expande_el_bit_de_signo(MAP *map,    // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1,    // auxiliar
        int pos);                   // posici¢n del bit de signo

/* Expande el bit de signo
cdym: con dato y m scara
*/
int MAPOLUE_expande_el_bit_de_signo_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m scara de operando
        unsigned int m2,            // m scara de auxiliar
        int pos);                    // posici¢n del bit de signo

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
        MAP_FORMATO_DE_DATO *r);    // resultado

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

/*******************************************************************************
                        Coma flotante
*******************************************************************************/

/*******************************************************************
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE

  Est  basado en el sistema de coma fija o punto fijo.

            CARACTERÖSTICAS:
            ---------------
 - Mantisa y exponente en complemento a dos
 - El m ximo tama¤o de la mantisa, es el m ximo tama¤o de un
  n£mero en punto fijo
 - El m ximo tama¤o del exponente, es la mitad del m ximo
  tama¤o de un n£mero en punto fijo
 - En la normalizaci¢n se dejan dos bits de signo, a la
  izquierda. De esta manera se evita el desbordamiento en la
  suma y la resta, y se simplifica la ra¡z cuadrada.
 - Al invertir la mantisa, no se incrementa.
 
  NORMALIZACIàN:
  -------------
  Se dejan dos bits de signo, a la izquierda. Permite la
 simplificaci¢n de algunos c lculos, pero se pierde un bit en la
 mantisa. De esta manera, una mantisa de 32 bits en realidad
 posee 31 bits £tiles.

  PASOS EN LA SUMA Y LA RESTA:
  ---------------------------
 - Transladar la mantisa y el exponente.
 - Comparar los exponentes.
 - Ordenar las mantisas y los exponentes, como resultado de la
  comparaci¢n. El mayor arriba.
 - Restar exponentes.
 - Ordenar la coma de la mantisa de abajo.
 - Sumar o restar mantisas.
 - Normalizar resultado a la derecha, para prevenir desbordamiento.
 - Normalizar resultado.
 - Agrupar las normalizaciones, por medio del decremento del
  exponente, resultado de la normalizaci¢n, para las mantisas
  que fueron normalizadas a la derecha.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Transladar el resultado.

  PASOS EN LA MULTIPLICACIàN:
  --------------------------
 - Transladar mantisas.
 - Multiplicar mantisas.
 - Normalizar resultado.
 - Transladar exponentes.
 - Sumar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Transladar el resultado.

  PASOS EN LA DIVISIàN:
  --------------------
 - Transladar mantisas.
 - Dividir mantisas.
 - Normalizar resultado.
 - Transladar exponentes.
 - Restar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Transladar el resultado.

  PASOS EN LA RAÖZ CUADRADA:
  -------------------------
 - Transladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra¡z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Transladar el resultado.


        REPRESENTACIàN DE NéMEROS CON DESBORDAMIENTO:
        --------------------------------------------
  Ejemplos:
  
 - Mantisa:............. 8 bits
 - Exponente:........... 4 bits
 
  CERO:
  ----
  1000 00000000
  
  + infinito:
  ----------
  0111 00111111

  - infinito:
  ----------
  0111 11000000


  CORRECCIàN DE ERRORES EN EL DESBORDAMIENTO DE LA SUMA DE MANTISAS:
  -----------------------------------------------------------------

  Ejemplo de sumas de dos bits:
 ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
 ³-Primer n£mero  ³ 00³ 01³ 10³ 11³ 00³ 01³ 10³ 11³ 00³ 01³ 10³ 11³ 00³ 01³ 10³ 11³
 ³                ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³
 ³-Segundo n£mero ³ 00³ 00³ 00³ 00³ 01³ 01³ 01³ 01³ 10³ 10³ 10³ 10³ 11³ 11³ 11³ 11³
 ³                ³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³
 ³-Resultado      ³ 00³ 01³ 10³ 11³ 01³ 10³ 11³ 00³ 10³ 11³ 00³ 01³ 11³ 00³ 01³ 10³
 ³-Bit indicador  ³ 0 ³ 0 ³ 0 ³ 0 ³ 0 ³ 0 ³ 0 ³ 1 ³ 0 ³ 0 ³ 1 ³ 1 ³ 0 ³ 1 ³ 1 ³ 1 ³
 ³de signo de     ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³
 ³desbordamiento  ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ Suma decimal   ³  0³  1³ -2³ -1³  0³  1³ -2³ -1³  0³  1³ -2³ -1³  0³  1³ -2³ -1³
 ³                ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³
 ³                ³  0³  0³  0³  0³  1³  1³  1³  1³ -2³ -2³ -2³ -2³ -1³ -1³ -1³ -1³
 ³                ³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³
 ³                ³  0³  1³ -2³ -1³  1³  2³ -1³  0³ -2³ -1³ -4³ -3³ -1³  0³ -3³ -2³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ Desbordamiento ³   ³   ³   ³   ³   ³ X ³   ³   ³   ³   ³ X ³ X ³   ³   ³ X ³   ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ Signo          ³ + ³ + ³ - ³ - ³ + ³ + ³ - ³ + ³ - ³ - ³ - ³ - ³ - ³ + ³ - ³ - ³
 ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ

    
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
********************************************************************/



/*   NORMALIZACIàN:
     -------------
 EJEMPLO: (exponente 4 bits, mantisa 8 bits)

 No normalizado:
  0011 00010000 =  16 x 2^3 = 16 x 8 = 128

 Normalizado:
  0010 00100000 =  32 x 2^2 = 32 x 4 = 128

*/

/* Desplazamiento de bits a la izquierda condicionado.
 Con 'n_bits' potencia de dos.
 cond: condicionado
*/
int MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m scara del dato desplazado
        unsigned int m2,            // m scara del condicionador
        int n_bits);                // cantidad de bits desplazados

/* Desplazamiento de bits a la derecha condicionado.
 Con 'n_bits' potencia de dos
 cond: condicionado
*/
int MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m scara del dato desplazado
        unsigned int m2,            // m scara del condicionador
        int n_bits);                // cantidad de bits desplazados

/* Normaliza 'a' con dos bits de signo. El resultado queda en 'a' y 'r'.
 2bs: dos bits de signo
*/
int MAPLUSE_normaliza_2bs(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato a normalizar
        MAP_FORMATO_DE_DATO *r,     // dato de la normalizaci¢n
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2);   // auxiliar 2

/* Normaliza 'a' un bit a la derecha con dos bits de signo.
 El resultado queda en 'a' y 'r'.
 Si todos los bits de r contienen '1' --> dato normalozado a la derecha
 2bs: dos bits de signo
*/
int MAPLUSE_normaliza_a_la_derecha_2bs(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato a normalizar
        MAP_FORMATO_DE_DATO *r);    // auxiliar 1

/* Normaliza 'a' (sin desplazamiento) un bit a la derecha con dos bits de signo.
 El resultado queda en 'a' y 'r'.
 Si todos los bits de r contienen '1' --> dato normalozado a la derecha
 2bs: dos bits de signo
 sd: sin desplazamiento
*/
int MAPLUSE_normaliza_a_la_derecha_2bs_sd(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato a normalizar
        MAP_FORMATO_DE_DATO *r);    // auxiliar 1

/* Ordena la coma de 'a'.
 "el tama¤o de 'b' es menor o igual a 'a'"
*/
int MAPLUSE_flot_ordena_la_coma(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato a normalizar
        MAP_FORMATO_DE_DATO *b,     // dato de la normalizaci¢n
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1

/*-----------------------------------------------------------
     Entrada y salida por celdas 

             c3                c2           c1
     XXXXXXXXXXXXXXXXXXX | XXXXXXXXXXX XXXXXXXXXXX  0
     XXXXXXXXXXXXXXXXXXX | XXXXXXXXXXX XXXXXXXXXXX  1
     XXXXXXXXXXXXXXXXXXX | AAAAAAAAAAA XXXXXXXXXXX  2
     XXXXXXXXXXXXXXXXXXX | AAAAAAAAAAA XXXXXXXXXXX  3
     XXXXXXXXXXXXXXXXXXX | AAAAAAAAAAA XXXXXXXXXXX  4
     YYYYYYYYYYYYYYYYYYY | YYYYYYYYYYY SSSSSSSSSSS  5
     YYYYYYYYYYYYYYYYYYY | YYYYYYYYYYY SSSSSSSSSSS  6
     YYYYYYYYYYYYYYYYYYY | YYYYYYYYYYY SSSSSSSSSSS  7
 
     X: ubicación de los auxiliares disponibles
     S: auxiliares adicionales
     A: resguardo de los datos que estaban en S
     Y: su contenido no se modifica

PROCESO DE ENTRADA:
 El proceso se divide en varias etapas:
  1- Comienzo, guarda la información que se en cuentra 
    en S en la posición A.
  2- Escribir celdas, empezando de la posición n-1 en caso de
    escribir n celdas, hasta la posición cero.
  3- Borrar el auxiliar (0, c3).
  4- Trasladar el contenido de la primer celda a la 
    posición (0, c3).
  5- Desplazar los ocho auxiliares de c1 un bit a la derecha.
  6- Desplazar el auxiliar (0, c3) ocho bits a la izquierda.
  7- Repetir los pasos 5 y 6, tantas veces como celdas tenga 
    el dato a escribir.
  8- Escalar y trasladar el contenido de (0, c3) a la variable
    correspondiente.
  9- Restaurar el contenido de A en la posición S  
 División del proceso por funciones:
  comienzo 
  escribe_celdas
  ordena_para_la_entrada
  restaura
   
PROCESO DE SALIDA:
 El proceso también se divide en varias etapas:
  1- Comienzo, guarda la información que se en cuentra 
    en S en la posición A.
  2- Trasladar y escala el contenido de una variable al 
    auxiliar (0, c3).
  3- Trasladar los primeros ocho bits del aux (0, c3) a la 
    primer celda.
  4- Desplazar los ocho auxiliares de c1 un bit a la izquierda.
  5- Desplazar el auxiliar (0, c3) ocho bits a la derecha.
  6- Repetir los pasos 4 y 5, tantas veces como celdas tenga 
    el dato a leer.   
  7- Leer celdas, empezando de la posición n-1 en caso de
    escribir n celdas, hasta la posición cero.
  8- Restaurar el contenido de A en la posición S  
 División del proceso por funciones:
  comienzo, es el mismo de la entrada 
  ordena_para_la_salida
  lee_celdas
  restaura, es el mismo de la entrada
 
TENER EN CUENTA:
 - Siempre que halla una función Comienzo tiene que haber una 
   función Restaura.
 - La función Comienzo se inicia solamente con un indicador 
   de nivel, y tiene que ser el mismo que en la función Restaura.
 - Las únicas operaciones admitidas entre Comienzo y Restaura
   son las de Escribe_celdas, Lee_celdas, Ordena_para_la_entrada y
   Ordena_para_la_salida.
 
-------------------------------------------------------------*/

/* Ordena para la entrada, para la entrada y salida
*/
int MAPUE_entrada_y_salida_por_celda_ordena_para_la_entrada(MAP *map,// puntero del bloque
        unsigned int spc_dato,       // dato de la distribuci¢n compleja
        unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *y1,     // auxiliar a la izquierda
        MAP_FORMATO_DE_DATO *x1,     // auxiliar a la derecha
        int n_celdas);               // cantidad de celdas a escribir

/* Ordena para la salida, para la entrada y salida
*/
int MAPUE_entrada_y_salida_por_celda_ordena_para_la_salida(MAP *map,// puntero del bloque
        unsigned int spc_dato,       // dato de la distribuci¢n compleja
        unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *y1,     // auxiliar a la izquierda
        MAP_FORMATO_DE_DATO *x1,     // auxiliar a la derecha
        int n_celdas);               // cantidad de celdas a leer

/* Comienzo, para la entrada y salida
*/
int MAPUE_entrada_y_salida_por_celda_comienzo(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 1, en la línea 2
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 2,  "  "   "   3
        MAP_FORMATO_DE_DATO *x5);   // auxiliar 3,  "  "   "   4

/* Restaura, para la entrada y salida
*/
int MAPUE_entrada_y_salida_por_celda_restaura(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 1, en la línea 2
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 2,  "  "   "   3
        MAP_FORMATO_DE_DATO *x5);   // auxiliar 3,  "  "   "   4

#ifdef __cplusplus
}
#endif

#endif
