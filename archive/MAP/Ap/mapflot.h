/*
  FUNCIONES PARA LA LECTURA Y LA ESCRITURA EN
  COMA FLOTANTE Y EN SERIE.

  Autor: Diego Gerardo Larrosa
  Fecha: 04-02-2007
*/

/**************************************************************************
                            COMA FLOTANTE
**************************************************************************/
#ifndef   __MAPFLOT_H__
#define   __MAPFLOT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include<map/map2.h>
#include "map/ap/mapext.h"
#include "map/ap/mapadm.h"
#include "map/ap/mapfap.h"
#include "map/ap/maputil.h"
#include "map/ap/maptabla.h"
#include "map/ap/mapasig.h"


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
 - Trasladar la mantisa y el exponente.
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
  que fueron normalizadas a la derecha. Si hay normalizaci¢n a la
  derecha, el resultado de la otra normalizaci¢n es cero.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Trasladar el resultado.

  PASOS EN LA MULTIPLICACIàN:
  --------------------------
 - Trasladar mantisas.
 - Multiplicar mantisas.
 - Normalizar resultado.
 - Trasladar exponentes.
 - Sumar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Trasladar el resultado.

  PASOS EN LA DIVISIàN:
  --------------------
 - Trasladar mantisas.
 - Dividir mantisas.
 - Normalizar resultado.
 - Trasladar exponentes.
 - Restar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Trasladar el resultado.

  PASOS EN LA RAÖZ CUADRADA:
  -------------------------
 - Trasladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra¡z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Trasladar el resultado.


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

/*
  CONVERSIàN DE REPRESENTACIàN SESGADA A COMPLEMENTO A DOS
  --------------------------------------------------------

 ÚÄÄÄÄÄÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
 ³  BINARIO   ³ MàDULO  ³ COMPL. A 2  ³ R. SESGADA  ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0000      ³    0    ³       0     ³      -7     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0001      ³    1    ³       1     ³      -6     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0010      ³    2    ³       2     ³      -5     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0011      ³    3    ³       3     ³      -4     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0100      ³    4    ³       4     ³      -3     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0101      ³    5    ³       5     ³      -2     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0110      ³    6    ³       6     ³      -1     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0111      ³    7    ³       7     ³      -0     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1000      ³    8    ³      -8     ³      +0     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1001      ³    9    ³      -7     ³       1     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1010      ³   10    ³      -6     ³       2     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1011      ³   11    ³      -5     ³       3     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1100      ³   12    ³      -4     ³       4     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1101      ³   13    ³      -3     ³       5     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1110      ³   14    ³      -2     ³       6     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1111      ³   15    ³      -1     ³       7     ³
 ÀÄÄÄÄÄÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÄÄÄÄÙ

      PASOS:
  1- Si el bit m s significativo es uno, entonces, cambiarlo a cero,
   si no pasar al 'paso 2'.
  2- El bit m s significativo es cero. Incrementar uno, e invertir el
   bit de signo.
 
*/

/*
   FORMATO FLOTANTE "DOUBLE"
   -------------------------
 ÚÄÄÄÄÄÂÄÄÄÄÄÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
 ³1 BIT³ 11 BITS    ³             52 BITS                          ³
 ÃÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³SIGNO³ EXPONENTE  ³             MANTISA                          ³
 ³     ³ SESGADO    ³                                              ³
 ÀÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ
 - LA MANTISA REPRESENTA 53 BITS. EL PRIMER BIT NO SE GUARDA
*/

/* Convierte flotante double en exponente y mantisa */
int MAP_convierte_flotante_d_en_exponente_y_mantisa(double numero,
                                                    double *e,
                                                    double *m,
                                                    int tmm);// tama¤o m ximo de mantisa

/* Convierte flotante double en exponente y mantisa
cc: con corrcci¢n del cero y de menor que dos
*/
int MAP_convierte_flotante_d_en_exponente_y_mantisa_cc(double numero,
                                                    double *e,
                                                    double *m,
                                                    int tmm);// tama¤o m ximo de mantisa

/* Convierte flotante de exponente y mantisa en double */
int MAP_convierte_exponente_y_mantisa_en_flotante_d(double e,
                                                    double m,
                                                    double *numero);

/* Corrige el cero, escribiendo el mínimo valor en el exponente
 Si la mantisa es cero escribe en el exponente: 100000...
 Ubicación de de los datos:
 
linea 1:   XXXX(mantisa)XXXXXX  | XXXX(exponente)XXXXXX
linea 2:   XXXXX(aux_m)XXXXXXX  | XXXXXX(aux_e)XXXXXXXX
 
linea 2:   XXXXXXXXXXXXXXXXX(aux_td)XXXXXXXXXXXXXXXXXXX // aux_m, aux_e y aux_td están en la misma línea
*/
int MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *mantisa,     // mantisa
        MAP_FORMATO_DE_DATO *aux_m,       // auxiliar de la mantisa
        MAP_FORMATO_DE_DATO *exponente,   // exponente
        MAP_FORMATO_DE_DATO *aux_e,       // auxiliar para el exponente
        MAP_FORMATO_DE_DATO *aux_td);     // auxiliar de tamaño doble

/* Asigna un n£mero flotante en 'exp' y 'mant', el cual puede tener
cualquier tama¤o */
int MAP_flot_d_asigna_en_serie(MAP *map,// puntero del bloque
        unsigned int indice,      // ¡ndice de la palabra
        unsigned int spc_dir_e,   // direcci¢n de la distribuci¢n compleja
        unsigned int spc_dir_m,   // direcci¢n de la distribuci¢n compleja
        // destino del n£mero
        MAP_FORMATO_DE_DATO *exp, // exponente
        MAP_FORMATO_DE_DATO *mant,// mantisa
        double numero);           // entrada

/* Lee un n£mero flotante en 'exp' y 'mant', en serie, el cual puede tener
cualquier tama¤o */
double MAP_flot_d_lee_en_serie(MAP *map,// puntero del bloque
        unsigned int indice,      // ¡ndice de la palabra
        unsigned int spc_dir_e,   // direcci¢n de la distribuci¢n compleja
        unsigned int spc_dir_m,   // direcci¢n de la distribuci¢n compleja
        // destino del n£mero
        MAP_FORMATO_DE_DATO *exp, // exponente
        MAP_FORMATO_DE_DATO *mant);// mantisa

/* Asigna un n£mero flotante en 'exp' y 'mant', el cual puede tener
cualquier tama¤o */
int MAP_flot_d_asigna(MAP *map,// puntero del bloque
        // dato de la distribuci¢n compleja
        unsigned int spc_dato_e,
        unsigned int spc_dato_m,
        // direcci¢n de la distribuci¢n compleja
        unsigned int spc_dir_e,
        unsigned int spc_dir_m,
        // destino del n£mero
        MAP_FORMATO_DE_DATO *exp, // exponente
        MAP_FORMATO_DE_DATO *mant,// mantisa
        double numero);           // entrada

/* Convierte punto fijo en punto flotante
*/
int MAPOLUSE_convierte_punto_fijo_en_punto_flotante(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja

        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2
        unsigned int dato_mantisa,  // dato de la mantisa
        unsigned int dato_exponente,// dato del exponente
        int tam_mant,               // tama¤o de la mantisa
        int coma);                  // coma del punto fijo

/* Convierte punto flotante en punto fijo
- Previamente se tine que realizar una resta entre la coma del punto fijo y
el exponente.
*/
int MAPOLUSE_convierte_punto_flotante_en_punto_fijo(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja

        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3
        unsigned int dato_exponente,// dato del exponente
        int tam_exp);               // tama¤o del exponente

/* Transforma entre dos numeros flotantes
*/
int MAPOLUSE_transforma_punto_flotante(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja

        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2
        unsigned int dato_mantisa,  // dato de la mantisa
        unsigned int dato_exponente,// dato del exponente
        int tam_mant);              // tama¤o de la mantisa

/* Ordena los datos
*/
int MAPOLUE_ordena_flotante(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato 1
        MAP_FORMATO_DE_DATO *b,     // dato 2
        MAP_FORMATO_DE_DATO *s1,    // mayor
        MAP_FORMATO_DE_DATO *s2,    // menor
        MAP_FORMATO_DE_DATO *x1);   // auxiliar que contiene la informaci{on en el primer bit

/* Copia 'a' o 'b' en s
- si x1 es '1' copia a, si es '0' copia b
*/
int MAPOLUE_ordena_flotante2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato 1
        MAP_FORMATO_DE_DATO *b,     // dato 2
        MAP_FORMATO_DE_DATO *s,     // salida
        MAP_FORMATO_DE_DATO *x1);   // auxiliar que contiene la informaci{on en el primer bit

/* Detecta error en la suma
- En el £ltimo bit de x1, queda el signo del desbordamiento (si hay)
- En el pen£ltimo bit de x1, queda el indicador de desbordamiento
   1: desbordamiento
   0: no hay desbordamiento
*/
int MAPOLUE_flot_detecta_error_en_la_suma(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        // datos de la suma
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        // salida
        MAP_FORMATO_DE_DATO *x1);   // auxiliar 1

/* Define constantes de selecci¢n del redondeo */
#define MAP_FLOTANTE_REDONDEO_AL_CERO                 1
#define MAP_FLOTANTE_REDONDEO_AL_INFINITO             2

/* Redondeo al cero, al menos infinito y al mas infinito
*/
int MAPLUE_flot_redondeo(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *m,     // mantisa
        MAP_FORMATO_DE_DATO *e,     // exponente
        MAP_FORMATO_DE_DATO *d,     // dato para el redondeo (los dos £ltimos bits)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, de tama¤o doble
        int seleccion_de_proceso);

#ifdef __cplusplus
}
#endif

#endif
