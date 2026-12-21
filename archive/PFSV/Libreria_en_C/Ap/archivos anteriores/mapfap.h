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

/* Estructura del formato de operación */
typedef struct MAP_FORMATO_DE_OPERACION {
          // tamaño de la oprración, potencia de dos
          int tam_2;
          // datos, auxiliares y resultado
          int n_datos; // número de datos
          MAP_FORMATO_DE_DATO *fd; // arreglo de datos          

} MAP_FORMATO_DE_OPERACION;



/* Aritmética */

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

/* Funciones matemáticas */

// Raíz cuadrada
int MAP_raiz_cuadrada(MAP *map,      // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

/* Funciones para la comparación */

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

/* Complemento */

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

/* Incremento y decremento */

// En complemento a dos
int MAP_incremento_c2(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// En complemento a uno
int MAP_incremento_c1(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// En complemento a dos
int MAP_decremento_c2(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

// En complemento a uno
int MAP_decremento_c1(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

/* Conversión */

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

/* Manipulación de bits */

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

/* Operaciones booleanas */

int MAP_and(MAP *map,                      // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

int MAP_or(MAP *map,                         // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

int MAP_xor(MAP *map,                       // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

int MAP_not(MAP *map,                       // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

int MAP_nand(MAP *map,                    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

int MAP_nor(MAP *map,                       // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

int MAP_xnor(MAP *map,                     // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,      // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ); // estructura de datos auxiliares

#endif
