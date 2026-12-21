/*
  PRUEBA FUNCIONES DEL ARCHIVO " mapsfap.c"

  Funciones:
  ---------

  - Definici¢n de variables
  - Inicializaci¢n
  - Manejo de operaciones
  

  FECHA: 23-12-2004
  CREADOR: DIEGO GERARDO LARROSA
*/


/* Anula las funciones de operaciones definidas en 'mapsfap' */
#define DEFINE_FUNCIONES_SIMPLIFICADO_DE_OPERACIONES_MAP


//Cambia la configuraci¢n
//#include "cmap_01.h"
#include "cmap_02.h"
//#include "cmap_03.h"

#include<map/map2.c>
#include "map/ap/mapext.c"

#include "map/ap/mapadm.c"
#include "map/ap/mapfap.c"
#include "map/ap/mapasig.c"
#include "map/ap/mapsfap.c"
#include "map/ap/maputil.c"

#include "map/ap/maptabla.c"

#include "f_pfsv.c"
#include "f_impov.c"// imprime orden de variables

//#include <stdlib.h>// _strtold();

//cuenta instrucciones
int vg_numero_de_instruccion;

int imprime_cadena(const char *cad);

int cambia_instruccion(int a,int b,int c,int d,int e,int f)
{
   vg_instr->codigo_de_operacion=a;
   vg_instr->codigo_de_salto=b;
   vg_instr->d=c;
   vg_instr->m=d;
   vg_instr->dato_patron=e;
   vg_instr->dir_patron=f;
}

int _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f)
{
   F_MAP(map, a,b,c,d,e,f);
   cambia_instruccion(a,b,c,d,e,f);

   vg_numero_de_instruccion++;
/*
   imprime_cadena("                                    ");
   printf("Nß de instr:%5d",vg_numero_de_instruccion);

   muestra_valores_de_la_memoria_MAP();
*/
}


/**************************************************/


/***************************************************
          Desarrollo previo de "mapfap.c"

          Funciones de manipulaci¢n de bits
          *************************************
*/



/* Incremento y decremento */

/*
MAP: funci¢n para la memoria asociativa

O;   funci¢n que posee un algoritmo que funciona s¢lo si los datos est†n
  ordenados verticalmente

 ORDEN VERTICAL:
 -------------------
 | € € € € € € € € | --> dato 1, primera fila
 |                 |
 | € € € € € € € € | --> dato 2, segunda fila
 |                 |
 | € € € € € € € € | --> dato 3, tercera fila
 -------------------
 
-----------------------------------------------------------------------

L:   Funciona s¢lo si los datos est†n alineados, no tienen m†s de un
  bit por celda
                                  ⁄--> celda 2
                                  ≥ ⁄--> celda 1
 --------------------------------------
 | € € € ∞  € € € ∞  € € € ∞  € € € ∞ | ---> primer bit de cada celda
 |                                    |
 | € € € €  € € € €  € € € €  € € € € |
 |                                    |
 | € € € €  € € € €  € € € €  € € € € |
 |                                    |
 | € € € €  € € € €  € € € €  € € € € |
 --------------------------------------

-----------------------------------------------------------------------

U:   Funciona s¢lo si los datos est†n separados uniformemente

SEPARACI‡N UNIFORME:
                              4 celdas
          <------> <------> <------>
 --------------------------------------
 | € € € ∞  € € € ∞  € € € ∞  € € € ∞ |
 |                                    |
 --------------------------------------

SEPARACI‡N NO UNIFORME:
                              3 celdas
                            <----> ⁄--> 1 celda
 --------------------------------------
 | € € ∞ ∞  € € ∞ ∞  € € ∞ ∞  € € ∞ ∞ |
 |                                    |
 --------------------------------------
 
-----------------------------------------------------------------------

E:   Funciona s¢lo si los datos est†n ubicados en la primer celda

UBICACI‡N ESPECIAL:
                   posici¢n = 4 x 2 = 8
                  ≥                  posici¢n = 4 x 0 = 0
                                   
 --------------------------------------
 | € € € ∞  € € € ∞  € € € ∞  € € € ∞ |
 |                                    |
 --------------------------------------

UBICACI‡N NO ESPECIAL:
                 posici¢n = 4 x 2 + 1 = 9
                ≥                  posici¢n = 4 x 0 + 1 = 1
                                 
 --------------------------------------
 | € € ∞ €  € € ∞ €  € € ∞ €  € € ∞ € |
 |                                    |
 --------------------------------------

-----------------------------------------------------------------------

I:   Funciona s¢lo si los datos est†n ubicados en la £ltima celda

UBICACI‡N ESPECIAL INVERSA:
             posici¢n = 4 x 2 + 3 = 11
            ≥                  posici¢n = 4 x 0 + 3 = 3
                             
 --------------------------------------
 | ∞ € € €  ∞ € € €  ∞ € € €  ∞ € € € |
 |                                    |
 --------------------------------------

UBICACI‡N NO ESPECIAL INVERSA:
                 posici¢n = 4 x 2 + 1 = 9
                ≥                  posici¢n = 4 x 0 + 1 = 1
                                 
 --------------------------------------
 | € € ∞ €  € € ∞ €  € € ∞ €  € € ∞ € |
 |                                    |
 --------------------------------------
*/



/* Copia el dato de 'a' en 'b'
*/
int _MAPOL_copia(MAP *map,        // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b)  // dato a escribir
{
   unsigned int dto,dir,m1,m2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_MBIT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_MBIT|MAP_ERR_FD_DISTINTO;//O
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_MBIT|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);

   _F_MAP(map,0,0,m1,m1,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);

   return 0;
}


/* Sistema para la configuraci¢n del arreglo de formato de operaci¢n.
 Consiste en un arreglo de enteros:
 - primer valor: mÇtodo de repetici¢n
 - hasta el pen£ltimo: indicador del tipo de operaci¢n que se puede realizar
 - £ltimo: valor de terminaci¢n
*/
/*M†xima cantidad de elementos de configuraci¢n */
//#define MAP_SC_MAXIMA_CANTIDAD_DE_ELEMENTOS  1024

//#define MAP_SC_FIN 0// determina el valor de terminaci¢n del arreglo
/* MÇtodos de repetici¢n.
 Se ubica en el primer lugar del arreglo de configuraci¢n
*/
//#define MAP_SC_REPITE_ULTIMO 1// repite el £ltimo valor del arreglo
//#define MAP_SC_REPITE_TODO   2// repite desde el primero al £ltimo
/* Indicador del tipo de operaci¢n
*/
/*
#define MAP_SC_MUEV      16// movimiento, tiene que estar en todas. [2 l°neas]

#define MAP_SC_RAIZ_     32// ra°z cuadrada. [9]
#define MAP_SC_MULT_     64// multiplicaci¢n. [9]
#define MAP_SC_DIVI_    128// divisi¢n. [8]
#define MAP_SC_SUMA_    256// suma doble. [5]
#define MAP_SC_SIZQ_    512// suma a la izquierda. [5]
#define MAP_SC_SDER_   1024// suma a la derecha. [5]
#define MAP_SC_OPBI_   2048// operaci¢n binaria doble (1 auxiliar). [4]
#define MAP_SC_BIZQ_   4096// operaci¢n binaria a la izquierda. [4]
#define MAP_SC_BDER_   8192// operaci¢n binaria a la derecha. [4]
#define MAP_SC_OPUN_  16384// operaci¢n unaria doble (1 auxiliar). [3]
#define MAP_SC_UIZQ_  32768// operaci¢n unaria a la izquierda. [3]
#define MAP_SC_UDER_  65536// operaci¢n unaria a la derecha. [3]

#define MAP_SC_UIZQ  (MAP_SC_UIZQ_|MAP_SC_MUEV)
#define MAP_SC_UDER  (MAP_SC_UDER_|MAP_SC_MUEV)
#define MAP_SC_OPUN  (MAP_SC_OPUN_|MAP_SC_UIZQ|MAP_SC_UDER|MAP_SC_MUEV)
#define MAP_SC_BIZQ  (MAP_SC_BIZQ_|MAP_SC_UIZQ|MAP_SC_MUEV)
#define MAP_SC_BDER  (MAP_SC_BDER_|MAP_SC_UDER|MAP_SC_MUEV)
#define MAP_SC_OPBI  (MAP_SC_OPBI_|MAP_SC_BIZQ|MAP_SC_BDER|MAP_SC_OPUN|MAP_SC_MUEV)
#define MAP_SC_SDER  (MAP_SC_SDER_|MAP_SC_BDER|MAP_SC_MUEV)
#define MAP_SC_SIZQ  (MAP_SC_SIZQ_|MAP_SC_BIZQ|MAP_SC_MUEV)
#define MAP_SC_SUMA  (MAP_SC_SUMA_|MAP_SC_SIZQ|MAP_SC_BIZQ|MAP_SC_OPBI|MAP_SC_MUEV)

#define MAP_SC_RAIZ  (MAP_SC_RAIZ_|MAP_SC_SUMA|MAP_SC_MUEV)
#define MAP_SC_MULT  (MAP_SC_MULT_|MAP_SC_SIZQ|MAP_SC_OPUN|MAP_SC_MUEV)
#define MAP_SC_DIVI  (MAP_SC_DIVI_|MAP_SC_SUMA|MAP_SC_MUEV)
// Indica que se pueden realizar todas las operaciones
#define MAP_SC_TODO  (MAP_SC_RAIZ|MAP_SC_MULT|MAP_SC_DIVI|MAP_SC_MUEV)
*/


/* Define errores */
//#define MAP_S_ERROR_SIN_MEMORIA            1// no hay memoria
//#define MAP_S_ERROR_SIN_MEMORIA_ASOCIATIVA 2// no hay memoria asociativa

/* Define tama§o m†ximo de los arreglos auxiliares */
//#define MAP_S_TAM_AUX  8// Para arreglos

/* Selecciona el control del °ndice de la distribuci¢n compleja */
//#define MAP_S_SCI_E    0//por elemento de procesamiento
//#define MAP_S_SCI_V    1//por varible

/* Configur aci¢n de niveles */
//#define MAP_SC_N_FIN  -1// f°n de configuraci¢n de niveles





/*******************************************************************
 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
 
 Nivel 1                ---------> nivel mayor
        
        Nivel 2
              
              Nivel 3   ---------> nivel menor
 
        SISTEMA MULTIDIMENSIONAL (POR NIVELES):
        --------------------------------------
  Cada nivel se representa por una estructura de elemento de
 procesamiento, y no hay l°mite en la cantidad de niveles.
  En el primer nivel se guardan todas las variables, de los
 diferentes niveles. Cada nivel posee un espacio de memoria, en el
 cual puede acumular variables. El espacio de memoria para cada
 nivel, se puede modificar.
  El primer nivel es el de mayor cantidad de celdas, y en los
 siguientes niveles va disminuyendo.

 DEFINICI‡N DE NIVELES:
 ---------------------
  Se tiene que definir el primer nivel, el cual sirve de base
 para el siguiente, de esa manera se forman todos los niveles.

 DEFINICI‡N DE VARIABLES POR NIVELES:
 -----------------------------------
  Se tiene que indicar el nivel y los datos de la variable.

 CONFIGURACI‡N DE NIVELES:
 ------------------------
  Consiste en seleccionar dos cosas:
 - Selecciona todo el nivel
 - Selecciona un elemento del nivel, y se tiene que indicar el
 °ndice del elemento.

 OPERACIONES CON VARIABLES:
 -------------------------
  No se puede seleccionar todo, en los niveles comprendidos entre el
 nivel en el que se realiza la operaci¢n, y el nivel menor, indicado
 por una variable.

 1- VARIABLES DE UN MISMO NIVEL, QUE SE PROCESAN EN EL MISMO NIVEL:
   No es necesaria la configuraci¢n de niveles.
   
 2- VARIABLES DE UN MISMO NIVEL, QUE SE PROCESAN EN UN NIVEL MAYOR:
   Se tiene que seleccionar un °ndice por cada nivel, hasta llegar al
  nivel de las variables.
   
 3- VARIABLES DE DISTINTOS NIVELES, QUE SE PROCESAN EN EL NIVEL
    MAYOR, INDICADO POR UNA VARIABLE:
   Se tiene que seleccionar un °ndice por cada nivel, desde el mayor
  hasta llegar al menor.
    
 4- VARIABLES DE DISTINTOS NIVELES, QUE SE PROCESAN EN UN NIVEL
    MAYOR, A LAS VARIABLES:
   Se tiene que seleccionar un °ndice por cada nivel, hasta llegar al
  menor nivel de las variables.

 ERRORES:
 -------
 - No se pueden definir dos niveles que descienden de un mismo nivel
 - No se puede definir un vivel que no descienda del £ltimo
 definido anteriormente.
 - Se puede generar un error si la configuraci¢n de clases de
 formatos de operaci¢n, no se repite con relaci¢n al menor nivel.
 - No se puede procesar una variable en un nivel inferior al que
 pertenece.

 VENTAJAS DE LA PROGRAMACI‡N MULTIDIMENSIONAL:
 --------------------------------------------
 - A mayor nivel, mayor es la cantidad de variables que se pueden
 definir
 - A menor nivel, mayor es la capacidad de procesamiento en
 paralelo
  Conbinando estas caracter°sticas se pueden crear programas de un
 buÇn rendimiento.
 

 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
********************************************************************/
















/*******************************************************************
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE

  Est† basado en el sistema de coma fija o punto fijo.

            CARACTER÷STICAS:
            ---------------
 - Mantisa y exponente en complemento a dos
 - El m†ximo tama§o de la mantisa, es el m†ximo tama§o de un
  n£mero en punto fijo
 - El m†ximo tama§o del exponente, es la mitad del m†ximo
  tama§o de un n£mero en punto fijo
 - En la normalizaci¢n se dejan dos bits de signo, a la
  izquierda. De esta manera se evita el desbordamiento en la
  suma y la resta, y se simplifica la ra°z cuadrada.
 - Al invertir la mantisa, no se incrementa.
 
  NORMALIZACI‡N:
  -------------
  Se dejan dos bits de signo, a la izquierda. Permite la
 simplificaci¢n de algunos c†lculos, pero se pierde un bit en la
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

  PASOS EN LA MULTIPLICACI‡N:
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

  PASOS EN LA DIVISI‡N:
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

  PASOS EN LA RA÷Z CUADRADA:
  -------------------------
 - Trasladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra°z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Trasladar el resultado.


        REPRESENTACI‡N DE NÈMEROS CON DESBORDAMIENTO:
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


  CORRECCI‡N DE ERRORES EN EL DESBORDAMIENTO DE LA SUMA DE MANTISAS:
  -----------------------------------------------------------------

  Ejemplo de sumas de dos bits:
 ⁄ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
 ≥-Primer n£mero  ≥ 00≥ 01≥ 10≥ 11≥ 00≥ 01≥ 10≥ 11≥ 00≥ 01≥ 10≥ 11≥ 00≥ 01≥ 10≥ 11≥
 ≥                ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥
 ≥-Segundo n£mero ≥ 00≥ 00≥ 00≥ 00≥ 01≥ 01≥ 01≥ 01≥ 10≥ 10≥ 10≥ 10≥ 11≥ 11≥ 11≥ 11≥
 ≥                ≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥
 ≥-Resultado      ≥ 00≥ 01≥ 10≥ 11≥ 01≥ 10≥ 11≥ 00≥ 10≥ 11≥ 00≥ 01≥ 11≥ 00≥ 01≥ 10≥
 ≥-Bit indicador  ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 1 ≥ 0 ≥ 0 ≥ 1 ≥ 1 ≥ 0 ≥ 1 ≥ 1 ≥ 1 ≥
 ≥de signo de     ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥
 ≥desbordamiento  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥
 √ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ Suma decimal   ≥  0≥  1≥ -2≥ -1≥  0≥  1≥ -2≥ -1≥  0≥  1≥ -2≥ -1≥  0≥  1≥ -2≥ -1≥
 ≥                ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥
 ≥                ≥  0≥  0≥  0≥  0≥  1≥  1≥  1≥  1≥ -2≥ -2≥ -2≥ -2≥ -1≥ -1≥ -1≥ -1≥
 ≥                ≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥
 ≥                ≥  0≥  1≥ -2≥ -1≥  1≥  2≥ -1≥  0≥ -2≥ -1≥ -4≥ -3≥ -1≥  0≥ -3≥ -2≥
 √ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ Desbordamiento ≥   ≥   ≥   ≥   ≥   ≥ X ≥   ≥   ≥   ≥   ≥ X ≥ X ≥   ≥   ≥ X ≥   ≥
 √ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ Signo          ≥ + ≥ + ≥ - ≥ - ≥ + ≥ + ≥ - ≥ + ≥ - ≥ - ≥ - ≥ - ≥ - ≥ + ≥ - ≥ - ≥
 ¿ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ

    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
********************************************************************/



/* * * * * * * * *  DETECTA ERRORES * * * * * * * * * * */

/* Detecta errores en la relaci¢n de las variables. Deben pertenecer
 al mismo elemento de procesamiento, o a un sub elemento */
#define MAP_S_CONTROL_DE_RELACION_DE_VARIABLES  1

/* Error en la relaci¢n de variables */
#define MAP_S_ERROR_DE_RV     1
/* Error, no se encontr¢ espacio para realizar la operaci¢n */
#define MAP_S_ERROR_DE_EO     2
/* Error, sin determinar */
#define MAP_S_ERROR_SIN_D     3
/* Error, sin terminar */
#define MAP_S_ERROR_SIN_T     4

/* Calcula la distribuci¢n compleja, a partir del elemento de procesamiento */
int MAP_S_calcula_distribucion_compleja(
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal,// elemento de procesamiento principal
              unsigned int *spc_dato,             // dato de la distribuci¢n compleja
              unsigned int *spc_dir)              // direcci¢n de la distribuci¢n compleja
{
   unsigned int dir_aux,dato_aux,ind_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   dato_aux=dir_aux=0;
   if(ep_principal->ep_a!=NULL){
    dato_aux=ep_principal->ep_a->sp_dato;
    dir_aux=ep_principal->ep_a->sp_dir;
   }
   ep_aux=ep;
   while(ep_aux!=ep_principal){
    if(ep_aux->dc_sel==MAP_SEL_DC){// selecciona todo
     dato_aux|=ep_aux->m;
    }
    else{// if(p_aux->dc_sel==MAP_NO_SEL_DC){// selecciona uno
     ind_aux=ep_aux->i_sel<<ep_aux->desp_tam_elemento_de_procesamiento;
     dir_aux|=ep_aux->m&ind_aux;
    }
    ep_aux=ep_aux->ep_sup;
   }
   *spc_dato=dato_aux;
   *spc_dir=dir_aux;

   return 0;
}

/* Calcula dir de la distribuci¢n compleja, a partir del elemento de procesamiento */
int MAP_S_calcula_dir_de_distribucion_compleja(
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal,// elemento de procesamiento principal
              unsigned int *spc_dir)              // direcci¢n de la distribuci¢n compleja
{
   unsigned int dir_aux,ind_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   dir_aux=0;
   if(ep_principal->ep_a!=NULL){
    dir_aux=ep_principal->ep_a->sp_dir;
   }
   ep_aux=ep;
   while(ep_aux!=ep_principal){
    ind_aux=ep_aux->i_sel<<ep_aux->desp_tam_elemento_de_procesamiento;
    dir_aux|=ep_aux->m&ind_aux;
    ep_aux=ep_aux->ep_sup;
   }
   *spc_dir=dir_aux;

   return 0;
}

/* Calcula la direcci¢n de la distribuci¢n compleja, de una variable */
int MAP_S_calcula_dir_distribucion_compleja_de_var(
              MAP_S_DATO *var,
              unsigned int *spc_dir)              // direcci¢n de la distribuci¢n compleja
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   ep=var->ep;
   *spc_dir=ep->m2&(var->d->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO);

   return 0;
}

/* Transforma 'a' al tipo de dato indicado por 't_d_d_convertido' */
int MAP_S_transforma_tipo_de_dato(
                    MAP *map,
                    unsigned int spc_dato,  // dato de la distribuci¢n compleja
                    unsigned int spc_dir,   // direcci¢n de la distribuci¢n compleja
                    int t_d_d_inicial,      // tipo de dato inicial
                    int t_d_d_convertido,   // tipo de dato convertido
                    MAP_FORMATO_DE_DATO *a, // dato
                    MAP_FORMATO_DE_DATO *x1,// auxiliar 1
                    MAP_FORMATO_DE_DATO *x2,// auxiliar 2
                    MAP_FORMATO_DE_DATO *desborde)// auxiliar 2
{
   MAP_FORMATO_DE_DATO x_aux;

   if(t_d_d_inicial==t_d_d_convertido) return 0;// no hace falta una conversi¢n
   if(t_d_d_inicial==MAP_COMPLEMENTO_A_UNO){
    if(t_d_d_convertido==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_de_complemento_a_1_a_complemento_a_2_b(
                 map,spc_dato,spc_dir,a,x1,x2,
                 MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN);
     a->tipo=MAP_COMPLEMENTO_A_DOS;
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
   }
   else if(t_d_d_inicial==MAP_COMPLEMENTO_A_DOS){
    if(t_d_d_convertido==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_de_complemento_a_2_a_complemento_a_1_b(
                 map,spc_dato,spc_dir,a,x1,x2,
                 MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN);
     if(desborde!=NULL){
      MAPOLUE_detecta_error_en_complemento_c2(map,spc_dato,spc_dir,a,x1);
      MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,a->tam-1);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,desborde,0);
     }
     a->tipo=MAP_COMPLEMENTO_A_UNO;
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
   }
   else{
    return MAP_S_ERROR_SIN_T;
   }

   return 0;
}

/* Desplaza 'a', hasta que coincida con la coma */
int MAP_S_ordena_la_coma(
                    MAP *map,
                    unsigned int spc_dato,  // dato de la distribuci¢n compleja
                    unsigned int spc_dir,   // direcci¢n de la distribuci¢n compleja
                    MAP_FORMATO_DE_DATO *a, // dato
                    MAP_FORMATO_DE_DATO *x1,// auxiliar 1
                    int coma)               // posici¢n final de la coma
{
   int dif_coma;// diferencia de coma

   dif_coma=coma-a->coma;
   if(dif_coma>=0){// desplazamiento a la izquierda
    MAPLUSE_desplazamiento_a_la_izquierda(map,spc_dato,spc_dir,a,dif_coma);
   }
   else{// desplazamiento a la derecha y mantenimiento del signo
    dif_coma=-dif_coma;// m¢dulo de dif_coma
    MAPLUSE_desplazamiento_a_la_derecha_cmds(map,spc_dato,spc_dir,a,x1,dif_coma);
   }

   return 0;
}

/* Crea un sub formato de dato */
int MAP_S_crea_sub_formato_de_dato(
                  MAP_FORMATO_DE_DATO *fd_i,// inicial
                  MAP_FORMATO_DE_DATO *fd_s,// sub formato de dato
                  unsigned int dto,         // dato del sub formato de dato
                  int tam,                  // tama§o del sub formato de dato
                  int pos)                  // posici¢n del sub formato de dato
{
   unsigned int primer_uno,dir_ad;

   *fd_s=*fd_i;
   fd_s->dato_patron=dto;
   fd_s->tam=tam;
   primer_uno=MAPU_primer_uno_de_dato(fd_i->dato_patron);
   dir_ad=(pos*CANTIDAD_DE_BITS_MAP)*(primer_uno>>MAP_CONSTANTE_DE_DESPLAZAMIENTO);
   fd_s->dir_patron|=dir_ad;

   return 0;
}

/* Controla la relaci¢n de tres variables */
int MAP_S_controla_relacion_de_variables_3(
           MAP_S_DATO *v1, MAP_S_DATO *v2, MAP_S_DATO *v3)
{
   int i;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   if(v1->ep->nivel<=v2->ep->nivel){
    if(v1->ep->nivel<=v3->ep->nivel){// caso 1: v1<=v2 y v1<=v3
     ep=v2->ep;
     for(i=v2->ep->nivel;i>v1->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v1->ep) return 1;
     ep=v3->ep;
     for(i=v3->ep->nivel;i>v1->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v1->ep) return 1;
    }
    else{// caso 2: v3<v1<=v2
     ep=v2->ep;
     for(i=v2->ep->nivel;i>v3->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v3->ep) return 1;
     ep=v1->ep;
     for(i=v1->ep->nivel;i>v3->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v3->ep) return 1;
    }
   }
   else{
    if(v2->ep->nivel<=v3->ep->nivel){// caso 2: v2<v1 y v2<=v3
     ep=v1->ep;
     for(i=v1->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v2->ep) return 1;
     ep=v3->ep;
     for(i=v3->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v2->ep) return 1;
    }
    else{// caso 2: v3<v2<v1
     ep=v2->ep;
     for(i=v2->ep->nivel;i>v3->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v3->ep) return 1;
     ep=v1->ep;
     for(i=v1->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v2->ep) return 1;
    }
   }

   return 0;
}

/* Controla la relaci¢n de dos variables */
int MAP_S_controla_relacion_de_variables_2(
           MAP_S_DATO *v1, MAP_S_DATO *v2)
{
   int i;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   if(v1->ep->nivel<=v2->ep->nivel){
    ep=v2->ep;
    for(i=v2->ep->nivel;i>v1->ep->nivel;i--) ep=ep->ep_sup;
    if(ep!=v1->ep) return 1;
   }
   else{
    ep=v1->ep;
    for(i=v1->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
    if(ep!=v2->ep) return 1;
   }

   return 0;
}

/* Calcula el formato de dato */
int MAP_S_calcula_formato_de_dato(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_ini,           // formato inicial
           MAP_FORMATO_DE_DATO *fd_des)           // formato destino
{
   unsigned int dir_aux,ind_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   dir_aux=0;
   ep=a->ep;
   while(ep!=ep_p){
    if(ep->sci==MAP_S_SCI_E){// control por elemento de procesamiento
     ind_aux=ep->i_sel<<ep->desp_tam_elemento_de_procesamiento;
    }
    else{// control por variable
     if(ep->dc_sel==MAP_SEL_DC){// selecciona todo
      // s¢lo de puede seleccionar por variable si el elemento de
      //procesamiento se encuentra configurado con: 'MAP_SEL_DC'
      ind_aux=a->a_i_sel[ep->nivel-1]<<ep->desp_tam_elemento_de_procesamiento;
     }
     else{// if(ep->dc_sel==MAP_NO_SEL_DC){// selecciona uno
      ind_aux=ep->i_sel<<ep->desp_tam_elemento_de_procesamiento;
     }
    }
    dir_aux|=ep->m&ind_aux;
    ep=ep->ep_sup;
   }
   *fd_des=*fd_ini;
   dir_aux<<=MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   fd_des->dir_patron|=dir_aux;

   return 0;
}

/* Sector que se utiliza del formato de operaci¢n */
#define MAP_S_FO_DERECHA    0
#define MAP_S_FO_IZQUIERDA  1

/*
  -----------------------------------------------------------------------
   Definici¢n de algoritmos para la busqueda de la ubicaci¢n del
  formato de operaci¢n
  -----------------------------------------------------------------------
*/
/* Algoritmo que calcula la ubicaci¢n, bas†ndose en el primer formato de dato */
#define MAP_S_ALGORITMO_POR_PRIMER_FD 1
int MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *izq_o_der,                        // izquierda o derecha
          int *pos,                              // dato de posici¢n
          unsigned int t_op_izq,                 // tipo de operaci¢n izquierda
          unsigned int t_op_der,                 // tipo de operaci¢n derecha
          MAP_FORMATO_DE_DATO *fd1)              // formato de dato 1
{
   int i_asc,// °ndice ascendente, suma 1
       i_des;// °ndice descendente, resta 1
   int inicial;// posici¢n del dato 1
   int n_msfo;
   unsigned int m_de_busq;// m†scara de b£squeda
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   n_msfo=ep_principal->n_msfo;
   // primer °ndice
   inicial=fd1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   inicial>>=ep_p->desp_tam_operacion;
   if((inicial<0)||(inicial>=n_msfo)) return 1;
   // busca el primero
   if(ep_principal->msfo[inicial].clases_de_op&t_op_izq){
    *izq_o_der=MAP_S_FO_IZQUIERDA;
    *pos=inicial;
    return 0;
   }
   if(ep_principal->msfo[inicial].clases_de_op&t_op_der){
    *izq_o_der=MAP_S_FO_DERECHA;
    *pos=inicial;
    return 0;
   }
   // b£squeda radial
   m_de_busq=t_op_izq|t_op_der;
   for(i_asc=inicial+1,i_des=inicial-1;
       (i_asc<n_msfo)||(i_des>=0);i_asc++,i_des--){
    if(i_asc<n_msfo){
     if(ep_principal->msfo[i_asc].clases_de_op&m_de_busq){
      if(ep_principal->msfo[i_asc].clases_de_op&t_op_der){
       *izq_o_der=MAP_S_FO_DERECHA;
       *pos=i_asc;
       return 0;
      }
      if(ep_principal->msfo[i_asc].clases_de_op&t_op_izq){
       *izq_o_der=MAP_S_FO_IZQUIERDA;
       *pos=i_asc;
       return 0;
      }
     }
    }
    if(i_des>=0){
     if(ep_principal->msfo[i_des].clases_de_op&m_de_busq){
      if(ep_principal->msfo[i_des].clases_de_op&t_op_izq){
       *izq_o_der=MAP_S_FO_IZQUIERDA;
       *pos=i_des;
       return 0;
      }
      if(ep_principal->msfo[i_des].clases_de_op&t_op_der){
       *izq_o_der=MAP_S_FO_DERECHA;
       *pos=i_des;
       return 0;
      }
     }
    }
   }
   
   return 1;
}

/* Para operaciones de tama§o normal */
int MAP_S_busca_ubicacion_de_formato_de_operacion_01(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                 // tipo de operaci¢n izquierda
          MAP_FORMATO_DE_DATO *fd1)              // formato de dato 1
{
   int i_asc,// °ndice ascendente, suma 1
       i_des;// °ndice descendente, resta 1
   int inicial;// posici¢n del dato 1
   int n_msfo;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   n_msfo=ep_principal->n_msfo;
   // primer °ndice
   inicial=fd1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   inicial>>=ep_p->desp_tam_operacion;
   if((inicial<0)||(inicial>=n_msfo)) return 1;
   // busca el primero
   if(ep_principal->msfo[inicial].clases_de_op&t_op){
    *pos=inicial;
    return 0;
   }
   // b£squeda radial
   for(i_asc=inicial+1,i_des=inicial-1;
       (i_asc<n_msfo)||(i_des>=0);i_asc++,i_des--){
    if(i_asc<n_msfo){
     if(ep_principal->msfo[i_asc].clases_de_op&t_op){
      *pos=i_asc;
      return 0;
     }
    }
    if(i_des>=0){
     if(ep_principal->msfo[i_des].clases_de_op&t_op){
      *pos=i_des;
      return 0;
     }
    }
   }
   
   return 1;
}

/* Cambia el algoritmo para buscar la ubicaci¢n del formato de operaci¢n */
#ifndef MAP_S_CONTROL_DE_UFOM
 #define MAP_S_CONTROL_DE_UFOM  MAP_S_ALGORITMO_POR_PRIMER_FD
#endif

/* Funci¢n que sirve para buscar una ubicaci¢n para realizar las distintas
 operaciones con la mitad de tama§o, para tres */
int MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *izq_o_der,                        // izquierda o derecha
          int *pos,                              // dato de posici¢n
          unsigned int t_op_izq,                 // tipo de operaci¢n izquierda
          unsigned int t_op_der,                 // tipo de operaci¢n derecha
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2,              // formato de dato 2
          MAP_FORMATO_DE_DATO *fd3)              // formato de dato 3
{
#if MAP_S_CONTROL_DE_UFOM == MAP_S_ALGORITMO_POR_PRIMER_FD
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
             ep_p,izq_o_der,pos,t_op_izq,t_op_der,fd1)) return 1;
#endif

   return 0;
}

int MAP_S_busca_ubicacion_de_formato_de_operacion_2_mitad(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *izq_o_der,                        // izquierda o derecha
          int *pos,                              // dato de posici¢n
          unsigned int t_op_izq,                 // tipo de operaci¢n izquierda
          unsigned int t_op_der,                 // tipo de operaci¢n derecha
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2)              // formato de dato 2
{
#if MAP_S_CONTROL_DE_UFOM == MAP_S_ALGORITMO_POR_PRIMER_FD
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
             ep_p,izq_o_der,pos,t_op_izq,t_op_der,fd1)) return 1;
#endif

   return 0;
}

/* Cambia el algoritmo para buscar la ubicaci¢n del formato de operaci¢n */
#ifndef MAP_S_CONTROL_DE_UFO
 #define MAP_S_CONTROL_DE_UFO  MAP_S_ALGORITMO_POR_PRIMER_FD
#endif

/* Funci¢n que sirve para buscar una ubicaci¢n para realizar las distintas
 operaciones de tama§o normal, para tres */
int MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                     // tipo de operaci¢n
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2,              // formato de dato 2
          MAP_FORMATO_DE_DATO *fd3)              // formato de dato 3
{
#if MAP_S_CONTROL_DE_UFO == MAP_S_ALGORITMO_POR_PRIMER_FD
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd1)) return 1;
#endif

   return 0;
}

int MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                     // tipo de operaci¢n
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2)              // formato de dato 2
{
#if MAP_S_CONTROL_DE_UFO == MAP_S_ALGORITMO_POR_PRIMER_FD
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd1)) return 1;
#endif

   return 0;
}

/* Algoritmo por primer dato */
#define MAP_S_ALGORITMO_POR_PRIMER_D 1

/* Cambia el algoritmo para buscar el tipo de dato */
#ifndef MAP_S_CONTROL_DE_TD
 #define MAP_S_CONTROL_DE_TD  MAP_S_ALGORITMO_POR_PRIMER_D
#endif

/* Busca el tipo de dato que se utilizar† para realizar la operaci¢n,
 para tres datos */
int MAP_S_busca_tipo_de_dato_3(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
#if MAP_S_CONTROL_DE_TD == MAP_S_ALGORITMO_POR_PRIMER_D
   return a->d->tipo;
#endif

   return MAP_COMPLEMENTO_A_DOS;// valor por defecto
}

/* Determina si se procesa en punto fijo o punto flotante */
int MAP_S_punto_fijo_o_punto_flotante_3(
           MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_PUNTO_FIJO;
}

int MAP_S_punto_fijo_o_punto_flotante_2(
           MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_PUNTO_FIJO;
}

/* Para la comparaci¢n */
int MAP_S_calcula_datos_inversos(unsigned int primer_uno,
                                 MAP_FORMATO_DE_DATO *x1,
                                 MAP_FORMATO_DE_DATO *x2,
                                 MAP_FORMATO_DE_DATO *x3,
                                 MAP_FORMATO_DE_DATO *x4,

                                 MAP_FORMATO_DE_DATO *xi1,
                                 MAP_FORMATO_DE_DATO *xi2,
                                 MAP_FORMATO_DE_DATO *xi3,
                                 MAP_FORMATO_DE_DATO *xi4)
{
   unsigned int dir_ad;// direcci¢n adicional

   dir_ad=CANTIDAD_DE_BITS_MAP*(primer_uno-1);
   *xi1=*x1; xi1->dir_patron|=dir_ad;
   *xi2=*x2; xi2->dir_patron|=dir_ad;
   *xi3=*x3; xi3->dir_patron|=dir_ad;
   *xi4=*x4; xi4->dir_patron|=dir_ad;

   return 0;
}

int MAP_S_carga_datos_inversos(MAP *map,
                               unsigned int spc_dato,
                               unsigned int spc_dir,
                               MAP_FORMATO_DE_DATO *x1,
                               MAP_FORMATO_DE_DATO *x2,
                               MAP_FORMATO_DE_DATO *x3,
                               MAP_FORMATO_DE_DATO *x4,

                               MAP_FORMATO_DE_DATO *xi1,
                               MAP_FORMATO_DE_DATO *xi2,
                               MAP_FORMATO_DE_DATO *xi3,
                               MAP_FORMATO_DE_DATO *xi4)
{
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi3,x3);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi4,x4);

   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,xi3);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x2,xi4);

   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi1,x1);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi2,x2);

   return 0;
}

int MAP_S_descarga_datos_inversos(MAP *map,
                                  unsigned int spc_dato,
                                  unsigned int spc_dir,
                                  MAP_FORMATO_DE_DATO *x1,
                                  MAP_FORMATO_DE_DATO *x2,
                                  MAP_FORMATO_DE_DATO *x3,
                                  MAP_FORMATO_DE_DATO *x4,

                                  MAP_FORMATO_DE_DATO *xi1,
                                  MAP_FORMATO_DE_DATO *xi2,
                                  MAP_FORMATO_DE_DATO *xi3,
                                  MAP_FORMATO_DE_DATO *xi4)
{
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x3,xi3);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x4,xi4);

   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi1,x3);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi2,x4);

   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,xi1);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x2,xi2);

   return 0;
}



/*************************************************************/
/*************** EXTENSI‡N A COMA FLOTANTE *******************/

int MAP_S_max_tam_3(int tam1, int tam2, int tam3)
{
   if((tam1>=tam2)&&(tam1>=tam3)) return tam1;
   if(tam2>=tam3)                 return tam2;
   else                           return tam3;
}

unsigned int MAP_S_max_u_tam_3(unsigned int tam1, unsigned int tam2, unsigned int tam3)
{
   if((tam1>=tam2)&&(tam1>=tam3)) return tam1;
   if(tam2>=tam3)                 return tam2;
   else                           return tam3;
}

/* escala auxiliares */
int MAP_S_escala_auxiliares_5(int tam, unsigned int dto,
           MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
           MAP_FORMATO_DE_DATO *x3,
           MAP_FORMATO_DE_DATO *x4, MAP_FORMATO_DE_DATO *x5)// auxiliares del exponente
{
   x1->tam=tam; x1->dato_patron=dto;
   x2->tam=tam; x2->dato_patron=dto;
   x3->tam=tam; x3->dato_patron=dto;
   x4->tam=tam; x4->dato_patron=dto;
   x5->tam=tam; x5->dato_patron=dto;

   return 0;
}

/* Traslada la mantisa y el exponente */
int MAP_S_traslada_mantisa_y_exponente_de_a_y_b(
                MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                MAP_FORMATO_DE_DATO *fd_am, MAP_FORMATO_DE_DATO *fd_ae,
                MAP_FORMATO_DE_DATO *fd_bm, MAP_FORMATO_DE_DATO *fd_be,
                MAP_FORMATO_DE_DATO *xtd1, MAP_FORMATO_DE_DATO *xtd2,
                MAP_FORMATO_DE_DATO *xtd3, MAP_FORMATO_DE_DATO *xtd4,
                MAP_FORMATO_DE_DATO *xtd5,
                MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
                MAP_FORMATO_DE_DATO *x3, MAP_FORMATO_DE_DATO *x4,
                MAP_FORMATO_DE_DATO *x5,
                MAP_FORMATO_DE_DATO *y1, MAP_FORMATO_DE_DATO *y2,
                MAP_FORMATO_DE_DATO *y3, MAP_FORMATO_DE_DATO *y4,
                MAP_FORMATO_DE_DATO *y5,
                MAP_FORMATO_DE_DATO *x_desborde)
{

   // la mantisa queda en y1, y el exponente queda en x1
   MAP_S_traslada_mantisa_y_exponente(
        map,spc_dato,spc_dir,&fd_am,&fd_ae,y4,y3,x4,x3,xtd4,&(ep_p->fd_mov2));
   // la mantisa queda en y2, y el exponente queda en x2
   MAP_S_traslada_mantisa_y_exponente(
        map,spc_dato,spc_dir,&fd_bm,&fd_be,y5,y3,x5,x3,xtd5,&(ep_p->fd_mov1));

}

/* Traslada y escala la mantisa y el exponente */
int MAP_S_traslada_y_escala_mantisa_y_exponente_de_a_y_b(
                MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                MAP_FORMATO_DE_DATO *fd_am, MAP_FORMATO_DE_DATO *fd_ae,
                MAP_FORMATO_DE_DATO *fd_bm, MAP_FORMATO_DE_DATO *fd_be,
                MAP_FORMATO_DE_DATO *xtd1, MAP_FORMATO_DE_DATO *xtd2,
                MAP_FORMATO_DE_DATO *xtd3, MAP_FORMATO_DE_DATO *xtd4,
                MAP_FORMATO_DE_DATO *xtd5,
                MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
                MAP_FORMATO_DE_DATO *x3, MAP_FORMATO_DE_DATO *x4,
                MAP_FORMATO_DE_DATO *x5,
                MAP_FORMATO_DE_DATO *y1, MAP_FORMATO_DE_DATO *y2,
                MAP_FORMATO_DE_DATO *y3, MAP_FORMATO_DE_DATO *y4,
                MAP_FORMATO_DE_DATO *y5,
                MAP_FORMATO_DE_DATO *x_desborde)
{


}

/* Selecci¢n de suma o resta, para la funci¢n de coma flotante */
#define MAP_S_SELECCIONA_SUMA_FLOTANTE  1
#define MAP_S_SELECCIONA_RESTA_FLOTANTE 2

/*
  PASOS EN LA SUMA Y LA RESTA:
  ---------------------------
 - Trasladar la mantisa y el exponente.
 - Comparar los exponentes.
 - Ordenar las mantisas y los exponentes, como resultado de la
  comparaci¢n. El mayor arriba.
 - Restar exponentes.
 - Ordenar la coma de la mantisa de abajo.
 - Sumar o restar mantisas. 
 - Normalizar resultado a la derecha, para prevenir desbordamiento.
 - Normalizar resultado.
 - Agrupar las normalizaciones, por medio del decremento del
  exponente, resultado de la normalizaci¢n, para las mantisas
  que fueron normalizadas a la derecha. Si hay normalizaci¢n a la
  derecha, el resultado de la otra normalizaci¢n es cero.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Trasladar el resultado.
*/
int MAP_S_suma_o_resta_flotante(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r,
                                int seleccion_de_proceso)
{
   // Psici¢n y tama§o de operaciones
   int pos;// posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd1,*xtd2,*xtd3,*xtd4,*xtd5;// auxiliares de tama§o doble
                       *x1,  *x2,  *x3,  *x4,  *x5,  // tama§o normal
                       *y1,  *y2,  *y3,  *y4,  *y5,
                       *x_desborde;                  // de un bit
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4,*xi1,*xi2,*xi3,*xi4;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,dto_m,dto_e;
   int tam_m,tam_e;// tama§o m†ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
   MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
       ep_p,&pos,MAP_SC_SUMA,&fd_am,&fd_bm,&fd_rm)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(msfo->p_ue.i_aux<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
   // tama§o doble
   xtd1=msfo->p_ue.aux_td[0];
   xtd2=msfo->p_ue.aux_td[1];
   xtd3=msfo->p_ue.aux_td[2];
   xtd4=msfo->p_ue.aux_td[3];
   xtd5=msfo->p_ue.aux_td[4];
   // tama§o normal a la derecha
   x1=msfo->p_ue.aux_der[0];
   x2=msfo->p_ue.aux_der[1];
   x3=msfo->p_ue.aux_der[2];
   x4=msfo->p_ue.aux_der[3];
   x5=msfo->p_ue.aux_der[4];
   // tama§o normal a la izquierda
   y1=msfo->p_ue.aux_izq[0];
   y2=msfo->p_ue.aux_izq[1];
   y3=msfo->p_ue.aux_izq[2];
   y4=msfo->p_ue.aux_izq[3];
   y5=msfo->p_ue.aux_izq[4];

   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   // desbordamiento
   if(msfo->clases_de_op&MAP_SC_EDES_){
    if(r->desborde!=NULL){
     x_desborde=msfo->p_ue.aux_tv[0];
     // inicializa la detecci¢n de desbordamiento
     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
    }
    else x_desborde=NULL;
   }
   else{
    MAP_S_calcula_formato_de_dato(ep_p,r,
                         //////////// desborde, es error en coma flotante
                          r->error_f,
                         ////////////////////////////////////////////////
                          &fd_desborde);
    x_desborde=&fd_desborde;
   }
   // obtiene el m†ximo tama§o de la mantisa y el exponente
   tam_m=MAP_S_max_tam_3(fd_am.tam,fd_bm.tam,fd_rm.tam);
   tam_e=MAP_S_max_tam_3(fd_ae.tam,fd_be.tam,fd_re.tam);
   // obtiene el m†ximo dto de la mantisa y el exponente
   dto_m=MAP_S_max_u_tam_3(fd_am.dato_patron,fd_bm.dato_patron,fd_rm.dato_patron);
   dto_e=MAP_S_max_u_tam_3(fd_ae.dato_patron,fd_be.dato_patron,fd_re.dato_patron);
   // escala auxiliares
   MAP_S_escala_auxiliares_5(tam_m,dto_m,y1,y2,y3,y4,y5);// aux de la mantisa
   MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
   
   if((fd_am.tam==fd_bm.tam)&&(fd_am.tam==fd_rm.tam)&&
      (fd_ae.tam==fd_be.tam)&&(fd_ae.tam==fd_re.tam)){// traslada
    MAP_S_traslada_mantisa_y_exponente_de_a_y_b(
                map,spc_dato,spc_dir,ep_p,
                &fd_am,&fd_ae,&fd_bm,&fd_be,
                xtd1,xtd2,xtd3,xtd4,xtd5,
                x1,  x2,  x3,  x4,  x5,
                y1,  y2,  y3,  y4,  y5,
                x_desborde);
   }
   else{// traslada y escala
    MAP_S_traslada_y_escala_mantisa_y_exponente_de_a_y_b(
                map,spc_dato,spc_dir,ep_p,
                &fd_am,&fd_ae,&fd_bm,&fd_be,
                xtd1,xtd2,xtd3,xtd4,xtd5,
                x1,  x2,  x3,  x4,  x5,
                y1,  y2,  y3,  y4,  y5,
                x_desborde);
   }
   // guarda b en x4
   MAPOL_copia(map,spc_dato,spc_dir,x2,x4);
   // .............. Ubicaci¢n de operandos ...................
   // --------------   a:...... x1     -----------
   // --------------   b:...... x2     -----------
   // comparaci¢n
   // Calcula datos inversos, a partir de datos con orden especial
   MAP_S_calcula_datos_inversos(
                    ep_principal->primer_uno,x1,x2,x3,x5,xi1,xi2,xi3,xi5);
   MAP_S_carga_datos_inversos(
                    map,spc_dato,spc_dir,x1,x2,x3,x5,xi1,xi2,xi3,xi5);
   // .............. Ubicaci¢n de operandos ...................
   // --------------   a:...... xi3     -----------
   // --------------   b:...... xi5     -----------
   // Mayor
   MAPOLUI_mayor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi5,xi1,xi2);
   // guarda a en x3
   MAPOL_copia(map,spc_dato,spc_dir,xi3,xi1);
   // Regresa al orden anterior
   MAP_S_descarga_datos_inversos(
                    map,spc_dato,spc_dir,x1,x2,x3,x5,xi1,xi2,xi3,xi5);
   // .............. Ubicaci¢n de operandos ...................
   // --------------   a:...... x3     -----------
   // --------------   b:...... x4     -----------
   // el primer bit de x5 contiene el resultado:
   // 0 ... mayor o igual, 1: menor

   // ordena la mantisa y el exponente, el mayor arriba
   MAPOLUE_ordena_flotante(map,spc_dato,spc_dir,xtd3,xtd4,xtd1,xtd2,xtd5);
   // .............. Ubicaci¢n de operandos ...................
   // --------------   mayor:...... x1, y1    -----------
   // --------------   menor:...... x2  y2   -----------

   // resta exponentes
   // el resultado queda en x2, y se lo toma como entero positivo, a pesar
   //de tener el sigmo negativo. Al estar ordendados, no generan error.
   MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
   MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
   // traslada x2, para ordenar la coma
   x_aux=*y3;
   x_aux.dato_patron=x2->dato_patron;
   x_aux.tam=x2->tam;
   MAPL_escribe(map,spc_dato,spc_dir,&x_aux,0);
   MAPLUSE_mueve(map,spc_dato,spc_dir,x2,&x_aux,xtd4);
   // ordena la coma de y2
   MAPLUSE_flot_ordena_la_coma(map,spc_dato,spc_dir,y2,&x_aux,y4);

   if(seleccion_de_proceso==MAP_S_SELECCIONA_RESTA_FLOTANTE){
   //---------------- RESTA DE MANTISAS ---------------
   MAPOLUE_complemento_c2(map,spc_dato,spc_dir,y2,y3,y4,7);
   MAPOL_copia(map,spc_dato,spc_dir,y3,y2);
   }
   //---------------- SUMA DE MANTISAS ----------------
   MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,y1,y2,y3,y4,y5);
   
   // normaliza a la derecha
   MAPLUSE_normaliza_a_la_derecha_2bs(map,spc_dato,spc_dir,y3,y5);
   // normaliza
   x_aux=*y4;
   x_aux.dato_patron=x2->dato_patron;
   x_aux.tam=x2->tam;
   MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,y3,&x_aux,y1,y2);
   // agrupa normalizaciones
   MAPOL_flot_agrupa_normalizaciones(y4,y5);// copia los unos de y5 en y4, sin borrar
   // traslada la parte de y4 que contiene al exponente, para restar
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,x2,xtd4);
   // resta exponentes
   // el resultado queda en x3.
   // no se genera error en el complemento.
   MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x4,x5,7);
   MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x4,x3,x2,x5);

   // erroes y redondeo
   // detecci¢n de desbordamiento en la suma
   MAPOLUE_flot_detecta_error_en_la_suma(map,spc_dato,spc_dir,x1,x4,x3,x2);
   // redondeo al cero, al mas infinito y al menos infinito
   MAPLUE_flot_redondeo(map,spc_dato,spc_dir,y3,x3,xtd1,xtd4);
   // detecci¢n y correcci¢n del cero de la mantisa
   MAPLUE_flot_correccion_del_cero(map,spc_dato,spc_dir,y3,x3);
   // traslada resultado
   if((tam_m==fd_rm.tam)&&(tam_e==fd_re.tam)){// traslada
    MAP_S_traslada_mantisa_y_exponente_de_r(
                map,spc_dato,spc_dir,ep_p,
                &fd_am,&fd_ae,&fd_bm,&fd_be,
                xtd1,xtd2,xtd3,xtd4,xtd5,
                x1,  x2,  x3,  x4,  x5,
                y1,  y2,  y3,  y4,  y5,
                x_desborde);
   }
   else{// traslada y escala
    MAP_S_traslada_y_escala_mantisa_y_exponente_de_r(
                map,spc_dato,spc_dir,ep_p,
                &fd_am,&fd_ae,&fd_bm,&fd_be,
                xtd1,xtd2,xtd3,xtd4,xtd5,
                x1,  x2,  x3,  x4,  x5,
                y1,  y2,  y3,  y4,  y5,
                x_desborde);
   }

   return 0;
}


/*************** EXTENSI‡N A COMA FLOTANTE *******************/
/*************************************************************/





/********************* ARITMêTICA ***********************/

/* Suma a y b, el resultado lo escribe en r

 PUNTO FIJO:
 ----------

    CARACTER÷STICAS DE "a, b y r":
    
 - Pueden pertenecer a cualquier parte del arreglo multidimensional
 - Pueden pertenecer a distintas partes del arreglo multidimensional
 - Pueden tener cualquier tama§o
 - Pueden tener tama§os distintos
 - Pueden tener posiciones de coma distintas

    CARACTER÷STICAS DE LA SUMA:

 - Calcula el desbordamiento
 - No calcula el posible desbordamiento producido al unificar las comas
*/
int MAP_S_suma(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x5,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_SIZQ_,MAP_SC_SDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[4];
     x4=msfo->p_ue.aux_der[0];
     x5=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[4];
     x4=msfo->p_ue.aux_izq[0];
     x5=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(r->desborde!=NULL){
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma, con relaci¢n al resultado
    if(fd_a.coma!=fd_r.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_r.coma);
    }
    if(fd_b.coma!=fd_r.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_r.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=MAP_S_busca_tipo_de_dato_3(a,b,r);

    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_a.tipo,tipo_de_dato,x1,x3,x4,x_desborde);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);
                                  
    // Suma
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     //x3->tipo=MAP_COMPLEMENTO_A_UNO;
     MAPOLUE_suma_con_dos_auxiliares_c1(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     //x3->tipo=MAP_COMPLEMENTO_A_DOS;
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Detecci¢n de errores
    if(x_desborde!=NULL){
     MAPOLUE_detecta_error_en_la_suma(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAP_S_crea_sub_formato_de_dato(x4,&x_aux,0,1,tam-1);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
     if(a->desborde!=NULL){
      if(a->desborde!=r->desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,a->desborde,r->desborde,0);
     }
     if(b->desborde!=NULL){
      if(b->desborde!=r->desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,b->desborde,r->desborde,0);
     }
    }
    // Transformaci¢n del resultado
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  tipo_de_dato,fd_r.tipo,x3,x1,x2,x_desborde);
    // Traslaci¢n del resultado
    // borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);
    if(fd_r.tam<tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*x3;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x4,fd_r.tam-1);
      //x1->tipo=MAP_COMPLEMENTO_A_DOS;
      //x3->tipo=MAP_COMPLEMENTO_A_DOS;
      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x3,x4);
      MAP_S_crea_sub_formato_de_dato(x4,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_suma_flotante(a,b,r);
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Resta a y b, el resultado lo escribe en r
*/
int MAP_S_resta(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x5,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_SIZQ_,MAP_SC_SDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[4];
     x4=msfo->p_ue.aux_der[0];
     x5=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[4];
     x4=msfo->p_ue.aux_izq[0];
     x5=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(r->desborde!=NULL){
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma, con relaci¢n al resultado
    if(fd_a.coma!=fd_r.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_r.coma);
    }
    if(fd_b.coma!=fd_r.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_r.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=MAP_S_busca_tipo_de_dato_3(a,b,r);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_a.tipo,tipo_de_dato,x1,x3,x4,x_desborde);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);
    // Resta
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     //x3->tipo=MAP_COMPLEMENTO_A_UNO;
     MAPOL_complemento_c1(map,spc_dato,spc_dir,x2,x3);
     MAPOL_copia(map,spc_dato,spc_dir,x3,x2);
     MAPOLUE_suma_con_dos_auxiliares_c1(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     //x3->tipo=MAP_COMPLEMENTO_A_DOS;
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOL_copia(map,spc_dato,spc_dir,x3,x2);
     if(x_desborde!=NULL){
      MAPOLUE_detecta_error_en_complemento_c2(map,spc_dato,spc_dir,x2,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux,0,1,tam-1);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
     }
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Detecci¢n de errores
    if(x_desborde!=NULL){
     MAPOLUE_detecta_error_en_la_suma(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAP_S_crea_sub_formato_de_dato(x4,&x_aux,0,1,tam-1);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
     if(a->desborde!=NULL){
      if(a->desborde!=r->desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,a->desborde,r->desborde,0);
     }
     if(b->desborde!=NULL){
      if(b->desborde!=r->desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,b->desborde,r->desborde,0);
     }
    }
    // Transformaci¢n del resultado
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  tipo_de_dato,fd_r.tipo,x3,x1,x2,x_desborde);
    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
    if(fd_r.tam<tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*x3;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x4,fd_r.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x3,x4);
      MAP_S_crea_sub_formato_de_dato(x4,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_resta_flotante(a,b,r);
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Multiplica a y b, el resultado lo escribe en r
*/
int MAP_S_multiplicacion(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *_a,*_b,*s,*x1,*x2,*x3,*x4,*x5,*x6,*x_desborde;//,*xad;
   MAP_FORMATO_DE_DATO *x1der,*sder,*x3der,*x1izq,*x3izq,*ab;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          ep_p,&pos,MAP_SC_MULT_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    // carga auxiliares
    // tama§o doble
    if(msfo->p_ue.i_aux_td<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // contiene a 'a' y a 'b'
    if(msfo->p_ui.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    ab=msfo->p_ui.aux_td[0];
    // tama§o normal derecha
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    sder=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    // tama§o normal izquierda
    if(msfo->p_ue.i_aux_izq<6) return MAP_S_ERROR_SIN_D;
    x1izq=msfo->p_ue.aux_izq[0];
    x3izq=msfo->p_ue.aux_izq[2];
    x4=msfo->p_ue.aux_izq[3];
    x5=msfo->p_ue.aux_izq[4];
    x6=msfo->p_ue.aux_izq[5];
    // a y b
    if(msfo->p_ui.i_aux_der<1) return MAP_S_ERROR_SIN_D;
    _a=msfo->p_ui.aux_der[0];
    if(msfo->p_ui.i_aux_izq<1) return MAP_S_ERROR_SIN_D;
    _b=msfo->p_ui.aux_izq[0];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(r->desborde!=NULL){
      if(msfo->p_ue.i_aux_tv<1) return MAP_S_ERROR_SIN_D;
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1, de izquierda y derecha
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener 'a'
     x_aux=*x1der;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1der,x3der,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1der,&(ep_p->fd_mov2));
    }
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener 'b'
     x_aux=*x1izq;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1izq,x3izq,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x1izq,&(ep_p->fd_mov2));
    }
    // Transforma tipo de dato
    tipo_de_dato=MAP_S_busca_tipo_de_dato_3(a,b,r);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_a.tipo,tipo_de_dato,x1der,sder,x3der,x_desborde);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_b.tipo,tipo_de_dato,x1izq,x4,x3izq,x_desborde);
    // copia x1 en ab
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,ab);

    // Multiplica
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     //x3->tipo=MAP_COMPLEMENTO_A_UNO;
     MAPOLUES_multiplicacion_c1(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5,x6);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     //x3->tipo=MAP_COMPLEMENTO_A_DOS;
     MAPOLUES_multiplicacion_c2(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5,x6);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Transforma el resultado
    s->tipo=tipo_de_dato;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_r.tipo,tipo_de_dato,s,x1,x3,x_desborde);
    // Ordena la coma del resultado
    s->coma=fd_a.coma+fd_b.coma;// posici¢n inicial de la coma
    if(s->coma!=fd_r.coma){
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,s,x3,fd_r.coma);
     s->coma=fd_r.coma;
    }
    // Traslaci¢n del resultado
    // borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);
    if(fd_r.tam<s->tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*s;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     //if(msfo->p_ue.i_aux_td>=4){
     // // tama§o doble
     // xad=msfo->p_ue.aux_td[3];// auxiliar adicional
      // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,fd_r.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,s,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     //}
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,s,&fd_r,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Divide a y b, el resultado lo escribe en r
*/
int MAP_S_division(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *_a,*_b,*s,*x1,*x2,*x3,*x4,*x5,*x_desborde;
   MAP_FORMATO_DE_DATO *x1der,*sder,*x3der,*x1izq,*sizq,*x3izq,*ab;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          ep_p,&pos,MAP_SC_DIVI_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    // carga auxiliares
    // tama§o doble
    if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    x4=msfo->p_ue.aux_td[3];
    x5=msfo->p_ue.aux_td[4];
    // x2
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // contiene a 'a' y a 'b'
    if(msfo->p_ui.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    ab=msfo->p_ui.aux_td[0];
    // a y b
    if(msfo->p_ui.i_aux_der<1) return MAP_S_ERROR_SIN_D;
    _a=msfo->p_ui.aux_der[0];
    if(msfo->p_ui.i_aux_izq<1) return MAP_S_ERROR_SIN_D;
    _b=msfo->p_ui.aux_izq[0];
    // tama§o normal derecha
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    sder=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    // tama§o normal izquierda
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1izq=msfo->p_ue.aux_izq[0];
    sizq=msfo->p_ue.aux_izq[1];
    x3izq=msfo->p_ue.aux_izq[2];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(r->desborde!=NULL){
      if(msfo->p_ue.i_aux_tv<1) return MAP_S_ERROR_SIN_D;
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1, de izquierda y derecha
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener 'a'
     x_aux=*x1der;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1der,x3der,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1der,&(ep_p->fd_mov2));
    }
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener 'b'
     x_aux=*x1izq;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1izq,x3izq,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x1izq,&(ep_p->fd_mov2));
    }
    // Transforma tipo de dato
    tipo_de_dato=MAP_S_busca_tipo_de_dato_3(a,b,r);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_a.tipo,tipo_de_dato,x1der,sder,x3der,x_desborde);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_b.tipo,tipo_de_dato,x1izq,sizq,x3izq,x_desborde);
    // copia x1 en ab
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,ab);

    // Divide
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     //x3->tipo=MAP_COMPLEMENTO_A_UNO;
     MAPOLUES_division_c1(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     //x3->tipo=MAP_COMPLEMENTO_A_DOS;
     MAPOLUES_division_c2(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Transforma el resultado
    s->tipo=tipo_de_dato;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_r.tipo,tipo_de_dato,s,x1,x3,x_desborde);
    // Ordena la coma del resultado
    s->coma=fd_a.coma+(tam-fd_b.coma);// posici¢n inicial de la coma
    if(s->coma!=fd_r.coma){
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,s,x3,fd_r.coma);
     s->coma=fd_r.coma;
    }
    // Traslaci¢n del resultado
    // borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);
    if(fd_r.tam<s->tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*s;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,fd_r.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,s,x4);
      MAP_S_crea_sub_formato_de_dato(x4,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,s,&fd_r,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}


/********************* MATEMµTICA ***********************/


/* Obtiene la ra°z cuadrada de a, el resultado lo escribe en r
*/
int MAP_S_raiz_cuadrada(MAP_S_DATO *a, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *_a,*s,*x1,*x2,*x3,*x4,*x5, *x6,*x7,*x_desborde;
   MAP_FORMATO_DE_DATO *x1izq,*x3izq;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;
   int j;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
   else ep_p=r->ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_RAIZ_,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    // carga auxiliares
    // tama§o doble
    if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    x4=msfo->p_ue.aux_td[3];
    x5=msfo->p_ue.aux_td[4];
    // x6 y x7
    if(msfo->p_ui.i_aux_td<2) return MAP_S_ERROR_SIN_D;
    x6=msfo->p_ui.aux_td[0];
    x7=msfo->p_ui.aux_td[1];
    // x2
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // a
    if(msfo->p_ue.i_aux_izq<6) return MAP_S_ERROR_SIN_D;
    _a=msfo->p_ue.aux_izq[5];
    x1izq=msfo->p_ue.aux_izq[0];
    x3izq=msfo->p_ue.aux_izq[2];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(r->desborde!=NULL){
      if(msfo->p_ue.i_aux_tv<1) return MAP_S_ERROR_SIN_D;
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra _a, izquierda
    MAPL_escribe(map,spc_dato,spc_dir,_a,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener 'a'
     x_aux=*_a;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,_a,x3izq,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,_a,&(ep_p->fd_mov2));
    }
    // Transforma el cero negativo
    if(fd_a.tipo==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,_a,x3izq);
    }
    // Detecta error; s¢lo puede ser positivo
    if(x_desborde!=NULL){
     MAP_S_crea_sub_formato_de_dato(x1izq,&x_aux,0,1,tam-1);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
    }
    // Ordena la coma de _a. Tiene que ser par
    _a->coma=fd_a.coma;// posici¢n inicial de la coma
    if(fd_a.coma&1){// coma impar
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,_a,x3izq,fd_a.coma&(~1));
    }

    // Ra°z cuadrada
    MAPOLUES_raiz_cuadrada(map,spc_dato,spc_dir,_a,s,x1,x2,x3,x4,x5,x6,x7);
    
    // Ordena la coma del resultado
    s->coma=(tam>>1)+(tam>>2)+(fd_a.coma>>1);// posici¢n inicial de la coma
    if(s->coma!=fd_r.coma){
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,s,x3,fd_r.coma);
     s->coma=fd_r.coma;
    }
    // Traslaci¢n del resultado
    // borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);

    if(fd_r.tam<s->tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*s;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,fd_r.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,s,x4);
      MAP_S_crea_sub_formato_de_dato(x4,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,s,&fd_r,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}



/********************* BOOLEANAS ***********************/

/* Obtiene una or */
int MAP_S_or(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
       ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   // desbordamiento
   if(msfo->clases_de_op&MAP_SC_EDES_){
    if(r->desborde!=NULL){
     x_desborde=msfo->p_ue.aux_tv[0];
     // inicializa la detecci¢n de desbordamiento
     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
    }
    else x_desborde=NULL;
   }
   else{
    MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
    x_desborde=&fd_desborde;
   }

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // Or
   MAPLO_or(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una and */
int MAP_S_and(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
       ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   // desbordamiento
   if(msfo->clases_de_op&MAP_SC_EDES_){
    if(r->desborde!=NULL){
     x_desborde=msfo->p_ue.aux_tv[0];
     // inicializa la detecci¢n de desbordamiento
     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
    }
    else x_desborde=NULL;
   }
   else{
    MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
    x_desborde=&fd_desborde;
   }

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // And
   MAPLO_and(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una xor */
int MAP_S_xor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
       ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   // desbordamiento
   if(msfo->clases_de_op&MAP_SC_EDES_){
    if(r->desborde!=NULL){
     x_desborde=msfo->p_ue.aux_tv[0];
     // inicializa la detecci¢n de desbordamiento
     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
    }
    else x_desborde=NULL;
   }
   else{
    MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
    x_desborde=&fd_desborde;
   }

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // Xor
   MAPLO_xor(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una nand */
int MAP_S_nand(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
       ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   // desbordamiento
   if(msfo->clases_de_op&MAP_SC_EDES_){
    if(r->desborde!=NULL){
     x_desborde=msfo->p_ue.aux_tv[0];
     // inicializa la detecci¢n de desbordamiento
     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
    }
    else x_desborde=NULL;
   }
   else{
    MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
    x_desborde=&fd_desborde;
   }

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // Nand
   MAPLO_nand(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una nor */
int MAP_S_nor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
       ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   // desbordamiento
   if(msfo->clases_de_op&MAP_SC_EDES_){
    if(r->desborde!=NULL){
     x_desborde=msfo->p_ue.aux_tv[0];
     // inicializa la detecci¢n de desbordamiento
     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
    }
    else x_desborde=NULL;
   }
   else{
    MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
    x_desborde=&fd_desborde;
   }

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // Nor
   MAPLO_nor(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una xnor */
int MAP_S_xnor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
       ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   // desbordamiento
   if(msfo->clases_de_op&MAP_SC_EDES_){
    if(r->desborde!=NULL){
     x_desborde=msfo->p_ue.aux_tv[0];
     // inicializa la detecci¢n de desbordamiento
     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
    }
    else x_desborde=NULL;
   }
   else{
    MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
    x_desborde=&fd_desborde;
   }

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // Xnor
   MAPLO_xnor(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una not */
int MAP_S_not(MAP_S_DATO *a, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
   else ep_p=r->ep;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_2_mitad(
       ep_p,&izq_o_der,&pos,MAP_SC_MUEV,MAP_SC_MUEV,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   // desbordamiento
   if(msfo->clases_de_op&MAP_SC_EDES_){
    if(r->desborde!=NULL){
     x_desborde=msfo->p_ue.aux_tv[0];
     // inicializa la detecci¢n de desbordamiento
     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
    }
    else x_desborde=NULL;
   }
   else{
    MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
    x_desborde=&fd_desborde;
   }

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
   }
   
   // Not
   MAPLO_not(map,spc_dato,spc_dir,x1,x2);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x2;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x2,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}



/**************** MANIPULACI‡N DE BITS ******************/

/* Suma uno.
 Procesa los n£meros como enteros sin signo.
*/
int MAP_S_incremento(MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p=a->ep;
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
       ep_p,&izq_o_der,&pos,MAP_SC_MUEV,MAP_SC_MUEV,&fd_a)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
   }
   // Incremento
   MAPLOUET3_incremento(map,spc_dato,spc_dir,x1,x2,7);
   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
   if(fd_a.tam<tam){
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
   }

   return 0;
}

/* Resta uno.
 Procesa los n£meros como enteros sin signo.
*/
int MAP_S_decremento(MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p=a->ep;
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
       ep_p,&izq_o_der,&pos,MAP_SC_MUEV,MAP_SC_MUEV,&fd_a)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
   }
   // Decremento
   MAPLOUET3_decremento(map,spc_dato,spc_dir,x1,x2,7);
   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
   if(fd_a.tam<tam){
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
   }

   return 0;
}

/* Desplazamiento de n bits a la derecha */
int MAP_S_desplazamiento_d(MAP_S_DATO *a, int n_bits)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p=a->ep;
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
       ep_p,&izq_o_der,&pos,MAP_SC_MUEV,MAP_SC_MUEV,&fd_a)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
   }
   // Desplazamiento a la derecha com mantenimiento del signo
   MAPLUSE_desplazamiento_a_la_derecha_cmds(map,spc_dato,spc_dir,x1,x2,n_bits);
   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
   if(fd_a.tam<tam){
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
   }

   return 0;
}

/* Desplazamiento de n bits a la izquierda */
int MAP_S_desplazamiento_i(MAP_S_DATO *a, int n_bits)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p=a->ep;
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
       ep_p,&izq_o_der,&pos,MAP_SC_MUEV,MAP_SC_MUEV,&fd_a)) return MAP_S_ERROR_DE_EO;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
   }
   // Desplazamiento a la izquierda
   MAPLUSE_desplazamiento_a_la_izquierda(map,spc_dato,spc_dir,x1,n_bits);
   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
   if(fd_a.tam<tam){
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
   }

   return 0;
}



/********************* CONVERSI‡N ***********************/

/* Convierte de complemento a uno a complemento a dos
*/
int MAP_S_convierte_de_c1_a_c2(MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato,rr;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->d->tipo==MAP_COMPLEMENTO_A_DOS) return 0;// operaci¢n realizada
   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p=a->ep;

   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
        ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
     x3=msfo->p_ue.aux_der[2];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
     x3=msfo->p_ue.aux_izq[2];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(a->desborde!=NULL){
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
   
    tipo_de_dato=a->d->tipo;
    // Convierte de complemento a uno, a complemento a dos
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_de_complemento_a_1_a_complemento_a_2_b(
                                     map,spc_dato,spc_dir,x1,x2,x3,7);
     a->d->tipo=MAP_COMPLEMENTO_A_DOS;
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    
    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
    if(fd_a.tam<tam){
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x2,0);// borra auxiliar
      x_aux2=*x2;
      x_aux2.dato_patron=fd_a.dato_patron;
      x_aux2.tam=fd_a.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,fd_a.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x2,x1,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
    }
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,a->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Convierte de complemento a dos a complemento a uno
*/
int MAP_S_convierte_de_c2_a_c1(MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato,rr;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->d->tipo==MAP_COMPLEMENTO_A_UNO) return 0;// operaci¢n realizada
   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p=a->ep;

   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
        ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
     x3=msfo->p_ue.aux_der[2];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
     x3=msfo->p_ue.aux_izq[2];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(a->desborde!=NULL){
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
   
    tipo_de_dato=a->d->tipo;
    // Convierte de complemento a dos, a complemento a uno
    if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_de_complemento_a_2_a_complemento_a_1_b(
                                     map,spc_dato,spc_dir,x1,x2,x3,7);
     if(x_desborde!=NULL){
      MAPOLUE_detecta_error_en_complemento_c2(map,spc_dato,spc_dir,x1,x2);
      MAP_S_crea_sub_formato_de_dato(x2,&x_aux2,0,1,tam-1);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     a->d->tipo=MAP_COMPLEMENTO_A_UNO;
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
    if(fd_a.tam<tam){
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x2,0);// borra auxiliar
      x_aux2=*x2;
      x_aux2.dato_patron=fd_a.dato_patron;
      x_aux2.tam=fd_a.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,fd_a.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x2,x1,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
    }
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,a->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}




/********************* COMPLEMENTO **********************/

/* Invierte los n£meros
*/
int MAP_S_invierte(MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato,rr;
   unsigned int spc_dato,spc_dir;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p=a->ep;

   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
        ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
     x3=msfo->p_ue.aux_der[2];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
     x3=msfo->p_ue.aux_izq[2];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(a->desborde!=NULL){
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
    
    // Transforma tipo de dato
    tipo_de_dato=a->d->tipo;
    // Invierte
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOL_complemento_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x1,x2,x3,7);
     if(x_desborde!=NULL){
      MAPOLUE_detecta_error_en_complemento_c2(map,spc_dato,spc_dir,x2,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux,0,1,tam-1);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
     }
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
    if(fd_a.tam<tam){
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_a.dato_patron;
      x_aux2.tam=fd_a.tam;
      x_aux=*x2;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,fd_a.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x2,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x2,&fd_a,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,a->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}




/********************* COMPARACI‡N **********************/

/* a igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
    else ep_p=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p=b->ep;
    else ep_p=q->ep;
   }
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,q);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_BIZQ_,MAP_SC_BDER_,&fd_a,&fd_b,&fd_q)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[0];
     x4=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[0];
     x4=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(q->desborde!=NULL){
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,q,q->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma
    if(fd_a.coma>fd_b.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_b.coma);
    }
    else if(fd_a.coma<fd_b.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_a.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=fd_a.tipo;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);

    // Igual
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_igual_c1(map,spc_dato,spc_dir,x1,x2,x3,3);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x2,x3);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x3,x2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    // Finaliza desbordamiento
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,q->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}


/* a menor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_menor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*xi1,*xi2,*xi3,*xi4,*x_desborde;
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
    else ep_p=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p=b->ep;
    else ep_p=q->ep;
   }
   xi1=&_xi1; xi2=&_xi2; xi3=&_xi3; xi4=&_xi4;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,q);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_BIZQ_,MAP_SC_BDER_,&fd_a,&fd_b,&fd_q)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[0];
     x4=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[0];
     x4=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(q->desborde!=NULL){
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,q,q->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma
    if(fd_a.coma>fd_b.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_b.coma);
    }
    else if(fd_a.coma<fd_b.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_a.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=fd_a.tipo;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);

    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Menor
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUI_menor_o_igual_c1(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2,3);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUI_menor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x1);
    MAPLO_and(map,spc_dato,spc_dir,x3,x1,x2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }

    // Finaliza desbordamiento
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,q->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a mayor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_mayor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*xi1,*xi2,*xi3,*xi4,*x_desborde;
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
    else ep_p=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p=b->ep;
    else ep_p=q->ep;
   }
   xi1=&_xi1; xi2=&_xi2; xi3=&_xi3; xi4=&_xi4;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,q);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_BIZQ_,MAP_SC_BDER_,&fd_a,&fd_b,&fd_q)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[0];
     x4=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[0];
     x4=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(q->desborde!=NULL){
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,q,q->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma
    if(fd_a.coma>fd_b.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_b.coma);
    }
    else if(fd_a.coma<fd_b.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_a.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=fd_a.tipo;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);

    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Mayor
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUI_mayor_o_igual_c1(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2,3);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUI_mayor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x1);
    MAPLO_and(map,spc_dato,spc_dir,x3,x1,x2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }

    // Finaliza desbordamiento
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,q->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a menor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_menor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*xi1,*xi2,*xi3,*xi4,*x_desborde;
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
    else ep_p=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p=b->ep;
    else ep_p=q->ep;
   }
   xi1=&_xi1; xi2=&_xi2; xi3=&_xi3; xi4=&_xi4;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,q);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_BIZQ_,MAP_SC_BDER_,&fd_a,&fd_b,&fd_q)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[0];
     x4=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[0];
     x4=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(q->desborde!=NULL){
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,q,q->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma
    if(fd_a.coma>fd_b.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_b.coma);
    }
    else if(fd_a.coma<fd_b.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_a.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=fd_a.tipo;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);

    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Menor o igual
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUI_menor_o_igual_c1(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2,3);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUI_menor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x1);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }

    // Finaliza desbordamiento
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,q->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a mayor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_mayor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*xi1,*xi2,*xi3,*xi4,*x_desborde;
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
    else ep_p=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p=b->ep;
    else ep_p=q->ep;
   }
   xi1=&_xi1; xi2=&_xi2; xi3=&_xi3; xi4=&_xi4;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,q);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_BIZQ_,MAP_SC_BDER_,&fd_a,&fd_b,&fd_q)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[0];
     x4=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[0];
     x4=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    // desbordamiento
    if(msfo->clases_de_op&MAP_SC_EDES_){
     if(q->desborde!=NULL){
      x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     MAP_S_calcula_formato_de_dato(ep_p,q,q->desborde,&fd_desborde);
     x_desborde=&fd_desborde;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma
    if(fd_a.coma>fd_b.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_b.coma);
    }
    else if(fd_a.coma<fd_b.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_a.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=fd_a.tipo;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);

    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Mayor o igual
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUI_mayor_o_igual_c1(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2,3);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUI_mayor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x1);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }

    // Finaliza desbordamiento
    if(x_desborde!=NULL){
     if((&fd_desborde)!=x_desborde)
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,q->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a es positivo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_mayor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
   else ep_p=q->ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,q);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_MUEV,MAP_SC_MUEV,&fd_a,&fd_q)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
    // Tipo de dato
    tipo_de_dato=fd_a.tipo;

    // Comparaci¢n
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x1,x2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,tam-1);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a es negativo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_menor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
   else ep_p=q->ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,q);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_MUEV,MAP_SC_MUEV,&fd_a,&fd_q)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
    // Tipo de dato
    tipo_de_dato=fd_a.tipo;

    // Comparaci¢n
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     // no genera un n£mero. S¢lo sirve para la comparaci¢n
     MAPOLUE_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,tam-1);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a es positivo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_positivo(MAP_S_DATO *a, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
   else ep_p=q->ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,q);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_MUEV,MAP_SC_MUEV,&fd_a,&fd_q)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
    // Tipo de dato
    tipo_de_dato=fd_a.tipo;

    // Comparaci¢n
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x1,x2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,tam-1);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a es negativo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_negativo(MAP_S_DATO *a, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
   else ep_p=q->ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,q);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_MUEV,MAP_SC_MUEV,&fd_a,&fd_q)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
    // Tipo de dato
    tipo_de_dato=fd_a.tipo;

    // Comparaci¢n
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,tam-1);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}


/************* CONTROL DE FLUJO DE PROGRAMA **************/

/* Si q es uno copia a en b
*/
int MAP_S_si_q_es_uno_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
    else ep_p=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p=b->ep;
    else ep_p=q->ep;
   }
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(q,a,b);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    
    if((fd_a.tam==fd_b.tam)&&(fd_a.tipo==fd_b.tipo)){
     // mueve el dato
     MAPLUSE_mueve_si_q_es_uno(map,spc_dato,spc_dir,&fd_a,&fd_b,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
    }
    else{// if((fd_a.tam!=fd_b.tam)||(fd_a.d->tipo!=fd_b.d->tipo)){
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
         ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a,&fd_b,&fd_q)) return MAP_S_ERROR_DE_EO;
     msfo=&(ep_principal->msfo[pos]);

     if(izq_o_der==MAP_S_FO_DERECHA){
      if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_der[0];
      x2=msfo->p_ue.aux_der[1];
      x3=msfo->p_ue.aux_der[2];
     }
     else{// MAP_S_FO_IZQUIERDA
      if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_izq[0];
      x2=msfo->p_ue.aux_izq[1];
      x3=msfo->p_ue.aux_izq[2];
     }
     // desbordamiento
     if(msfo->clases_de_op&MAP_SC_EDES_){
      if(b->desborde!=NULL){
       x_desborde=msfo->p_ue.aux_tv[0];
       // inicializa la detecci¢n de desbordamiento
       MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
      }
      else x_desborde=NULL;
     }
     else{
      MAP_S_calcula_formato_de_dato(ep_p,b,b->desborde,&fd_desborde);
      x_desborde=&fd_desborde;
     }

     // Traslaci¢n de operandos
     tam=ep_p->tam_dato;
     // borra x1
     MAPL_escribe(map,spc_dato,spc_dir,x3,0);
     if(fd_a.tam<tam){
      // escala tama§o del auxiliar, para contener a 'a'
      x_aux=*x3;
      x_aux.dato_patron=fd_a.dato_patron;
      x_aux.tam=fd_a.tam;
      // mueve el dato
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x3,x2,x_aux.tam-1);
     }
     else{
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x3,&(ep_p->fd_mov2));
     }

     // Transforma tipo de dato
     tipo_de_dato=b->d->tipo;
     MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                   fd_a.tipo,tipo_de_dato,x3,x1,x2,x_desborde);

     // No se realiza ninguma operaci¢n

     // Traslaci¢n del resultado
     if(fd_b.tam<tam){
      // escala tama§o del auxiliar, para contener a 'b'
      x_aux=*x3;
      x_aux.dato_patron=fd_b.dato_patron;
      x_aux.tam=fd_b.tam;
      // detecci¢n de error por falta de bits en la salida
      if(x_desborde!=NULL){
       MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
       x_aux2=*x1;
       x_aux2.dato_patron=fd_b.dato_patron;
       x_aux2.tam=fd_b.tam;
       MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
       MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,fd_b.tam-1);

       MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x3,x2);
       MAP_S_crea_sub_formato_de_dato(x2,&x_aux2,0,1,0);
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
      }
      // mueve el dato
      MAPLUSE_mueve_si_q_es_uno(map,spc_dato,spc_dir,&x_aux,&fd_b,&fd_q,
                   &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     }
     else{
      MAPLUSE_mueve_si_q_es_uno(map,spc_dato,spc_dir,x3,&fd_b,&fd_q,
                   &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     }
     // Finaliza desbordamiento
     if(x_desborde!=NULL){
      if((&fd_desborde)!=x_desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,b->desborde,0);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Si q es cero copia a en b
*/
int MAP_S_si_q_es_cero_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
    else ep_p=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p=b->ep;
    else ep_p=q->ep;
   }
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(q,a,b);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    
    if((fd_a.tam==fd_b.tam)&&(fd_a.tipo==fd_b.tipo)){
     // mueve el dato
     MAPLUSE_mueve_si_q_es_cero(map,spc_dato,spc_dir,&fd_a,&fd_b,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
    }
    else{// if((fd_a.tam!=fd_b.tam)||(fd_a.d->tipo!=fd_b.d->tipo)){
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
         ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a,&fd_b,&fd_q)) return MAP_S_ERROR_DE_EO;
     msfo=&(ep_principal->msfo[pos]);

     if(izq_o_der==MAP_S_FO_DERECHA){
      if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_der[0];
      x2=msfo->p_ue.aux_der[1];
      x3=msfo->p_ue.aux_der[2];
     }
     else{// MAP_S_FO_IZQUIERDA
      if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_izq[0];
      x2=msfo->p_ue.aux_izq[1];
      x3=msfo->p_ue.aux_izq[2];
     }
     // desbordamiento
     if(msfo->clases_de_op&MAP_SC_EDES_){
      if(b->desborde!=NULL){
       x_desborde=msfo->p_ue.aux_tv[0];
       // inicializa la detecci¢n de desbordamiento
       MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
      }
      else x_desborde=NULL;
     }
     else{
      MAP_S_calcula_formato_de_dato(ep_p,b,b->desborde,&fd_desborde);
      x_desborde=&fd_desborde;
     }

     // Traslaci¢n de operandos
     tam=ep_p->tam_dato;
     // borra x1
     MAPL_escribe(map,spc_dato,spc_dir,x3,0);
     if(fd_a.tam<tam){
      // escala tama§o del auxiliar, para contener a 'a'
      x_aux=*x3;
      x_aux.dato_patron=fd_a.dato_patron;
      x_aux.tam=fd_a.tam;
      // mueve el dato
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x3,x2,x_aux.tam-1);
     }
     else{
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x3,&(ep_p->fd_mov2));
     }

     // Transforma tipo de dato
     tipo_de_dato=b->d->tipo;
     MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_a.tipo,tipo_de_dato,x3,x1,x2,x_desborde);

     // No se realiza ninguma operaci¢n

     // Traslaci¢n del resultado
     if(fd_b.tam<tam){
      // escala tama§o del auxiliar, para contener a 'b'
      x_aux=*x3;
      x_aux.dato_patron=fd_b.dato_patron;
      x_aux.tam=fd_b.tam;
      // detecci¢n de error por falta de bits en la salida
      if(x_desborde!=NULL){
       MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
       x_aux2=*x1;
       x_aux2.dato_patron=fd_b.dato_patron;
       x_aux2.tam=fd_b.tam;
       MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
       MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,fd_b.tam-1);

       MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x3,x2);
       MAP_S_crea_sub_formato_de_dato(x2,&x_aux2,0,1,0);
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
      }
      // mueve el dato
      MAPLUSE_mueve_si_q_es_cero(map,spc_dato,spc_dir,&x_aux,&fd_b,&fd_q,
                   &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     }
     else{
      MAPLUSE_mueve_si_q_es_cero(map,spc_dato,spc_dir,x3,&fd_b,&fd_q,
                   &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     }
     // Finaliza desbordamiento
     if(x_desborde!=NULL){
      if((&fd_desborde)!=x_desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,b->desborde,0);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }
   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}





/********************* ASIGNACI‡N ***********************/

/* Copia a en r */
int MAP_S_copia(MAP_S_DATO *a, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
   else ep_p=r->ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

    if((fd_a.tam==fd_r.tam)&&(fd_a.tipo==fd_r.tipo)){
     MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&fd_r,&(ep_p->fd_mov1));
    }
    else{// if((fd_a.tam!=fd_r.tam)||(fd_a.d->tipo!=fd_r.d->tipo)){
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2_mitad(
         ep_p,&izq_o_der,&pos,MAP_SC_UIZQ_,MAP_SC_UDER_,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
     msfo=&(ep_principal->msfo[pos]);

     if(izq_o_der==MAP_S_FO_DERECHA){
      if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_der[0];
      x2=msfo->p_ue.aux_der[1];
      x3=msfo->p_ue.aux_der[2];
     }
     else{// MAP_S_FO_IZQUIERDA
      if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_izq[0];
      x2=msfo->p_ue.aux_izq[1];
      x3=msfo->p_ue.aux_izq[2];
     }
     // desbordamiento
     if(msfo->clases_de_op&MAP_SC_EDES_){
      if(r->desborde!=NULL){
       x_desborde=msfo->p_ue.aux_tv[0];
       // inicializa la detecci¢n de desbordamiento
       MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
      }
      else x_desborde=NULL;
     }
     else{
      MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
      x_desborde=&fd_desborde;
     }

     // Traslaci¢n de operandos
     tam=ep_p->tam_dato;
     // borra x1
     MAPL_escribe(map,spc_dato,spc_dir,x1,0);
     if(fd_a.tam<tam){
      // escala tama§o del auxiliar, para contener a 'a'
      x_aux=*x1;
      x_aux.dato_patron=fd_a.dato_patron;
      x_aux.tam=fd_a.tam;
      // mueve el dato
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
      // expande el bit de signo, para n£meros negativos
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,x_aux.tam-1);
     }
     else{
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
     }

     // Transforma tipo de dato
     tipo_de_dato=r->d->tipo;
     MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                   fd_a.tipo,tipo_de_dato,x1,x2,x3,x_desborde);

     // No se realiza ninguma operaci¢n

     // Traslaci¢n del resultado
     MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
     if(fd_r.tam<tam){
      // escala tama§o del auxiliar, para contener a 'r'
      x_aux=*x1;
      x_aux.dato_patron=fd_r.dato_patron;
      x_aux.tam=fd_r.tam;
      // detecci¢n de error por falta de bits en la salida
      if(x_desborde!=NULL){
       MAPL_escribe(map,spc_dato,spc_dir,x3,0);// borra auxiliar
       x_aux2=*x3;
       x_aux2.dato_patron=fd_r.dato_patron;
       x_aux2.tam=fd_r.tam;
       MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
       MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x3,x2,fd_r.tam-1);

       MAPOLUE_igual_c2(map,spc_dato,spc_dir,x3,x1,x2);
       MAP_S_crea_sub_formato_de_dato(x2,&x_aux2,0,1,0);
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
      }
      // mueve el dato
      MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov2));
     }
     else{
      MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_r,&(ep_p->fd_mov2));
     }
     // Finaliza desbordamiento
     if(x_desborde!=NULL){
      if((&fd_desborde)!=x_desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }
   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Asigna entero de 32 bits */
int MAP_S_asig_ent_32(MAP_S_DATO *a, int numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   MAP_S_calcula_distribucion_compleja(a->ep,ep_principal,&spc_dato,&spc_dir);
   // Proceso
   MAP_asigna_entero32(ep_principal->map,spc_dato,spc_dir,a->d,numero);
   if(a->desborde!=NULL)
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,a->desborde,0);

   return 0;
}

/* Asigna entero de 64 bits */
int MAP_S_asig_ent_64(MAP_S_DATO *a, long long int numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   MAP_S_calcula_distribucion_compleja(a->ep,ep_principal,&spc_dato,&spc_dir);
   // Proceso
   MAP_asigna_entero64(ep_principal->map,spc_dato,spc_dir,a->d,numero);
   if(a->desborde!=NULL)
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,a->desborde,0);

   return 0;
}

/* Asigna entero de 64 bits */
int MAP_S_asig_ent(MAP_S_DATO *a, long long int numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   MAP_S_calcula_distribucion_compleja(a->ep,ep_principal,&spc_dato,&spc_dir);
   // Proceso
   MAP_asigna_entero64(ep_principal->map,spc_dato,spc_dir,a->d,numero);
   if(a->desborde!=NULL)
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,a->desborde,0);

   return 0;
}

/* Asigna flotante de 128 bits */
int MAP_S_asig_flot(MAP_S_DATO *a, long double numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   MAP_S_calcula_distribucion_compleja(a->ep,ep_principal,&spc_dato,&spc_dir);
   // Proceso
   MAP_asigna_flotante128(ep_principal->map,spc_dato,spc_dir,a->d,numero);
   if(a->desborde!=NULL)
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,a->desborde,0);

   return 0;
}



/********************* PROCESO EN SERIE ***********************/

/* Asigna flotante de 128 bits, en serie.
  El °ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
*/
int MAP_S_asig_flot_serie(MAP_S_DATO *a, long double numero, int indice)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   unsigned int spc_dir;
   int i;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   MAP_S_calcula_dir_de_distribucion_compleja(a->ep,ep_principal,&spc_dir);
   // Proceso
   MAP_asigna_flotante128_en_serie(ep_principal->map,indice,spc_dir,a->d,numero);

   return 0;
}

/* Lee flotante de 128 bits, en serie.
  El °ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
*/
long double MAP_S_lee_flot_serie(MAP_S_DATO *a, int indice)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   unsigned int spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   MAP_S_calcula_dir_de_distribucion_compleja(a->ep,ep_principal,&spc_dir);
   // Proceso
   return MAP_lee_flotante128_en_serie(ep_principal->map,indice,spc_dir,a->d);
}





/**************************************************/







/*€ € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € */
/*
     SISTEMA PARA MOSTRAR EL CONTENIDO DE LAS VARIABLES
     --------------------------------------------------

    Puede mostrar hasta 4 niveles, y todo el contenido, de una
  variable multidimensional.
    TambiÇn se pueden ejecutar operaciones, cambiar variables
  y n£meros.
    El valor de las variables se representa con 6 d°gitos,
  inclu°do el signo, y con colores, para representar un mayor
  rango.

  COLORES PARA REPRESENTAR DISTINTOS VALORES:
 - gris:     el n£mero por       1; rango de        -99.000  a         99.000
 - verde:    "    "     "     1000; rango de     -99999      a      99999
 - amarillo: "    "     "  1000000; rango de  -99999000      a  999990000
 - anaranjado: desborde del n£mero, no entra en el rango amarillo
 - rojo: desborde del n£mero, por falta de bits
 - color de fondo gris: el resultado no es igual al que obtuvo el micro
 
    Todo se muestra en una matriz bidimensional. En las filas se
  imprimen las palabras, y en las columnas se imprime el arreglo
  multidimensional.

  FORMA DE REPRESENTAR EL ARREGLO MULTIDIMENSIONAL:
 - para cada nivel, y hasta el cuarto, se muestran dos columnas
 que indican el sector que se visualiza en la pantalla.
 - si los niveles son mas de cuatro, se representan los dos £ltimos
 y el primero. Entre ellos se ponen dos puntos, para indicar
 que hay m†s niveles.

  EJECUCI‡N DE OPERACIONES:
 - la lista de operaciones que se ejecutaron, se muestra debajo de
 todo. Se la puede recorrer con las teclas 'Inicio' y 'Fin'
 - la lista de operaciones que se pueden ejecutar, se muestra
 arriba. Los valores numÇricos se ingresan con el teclado numÇrico,
 las variables se pueden cambiar con 'q', 'w', 'e', 'a',
 's' y 'd'. Se la pude recorrer con la tecla 'Insert'.
 - Para ejecutar la operaci¢n seleccionada, se presiona 'Intro'.
 
  TECLADO:
 - 'Escape': salir.
 - cursor: recorrido de la matriz.
 - 'Retrocede P†gina' y 'Avanza P†gina': selecci¢n de operaci¢n.
 - 'Inicio' y 'Fin': ver lista de operaciones ejecutadas.
 - 'Insert': cambiar variable visualizada
 - 'Entrar': ejecutar una operaci¢n.
 - 'q', 'w', 'e', 'a', 's' y 'd': seleccionar las variables de
 una operaci¢n.
 - teclado numÇrico y el punto: selecci¢nar el valor que se le
 asigna a una operaci¢n.
  
  PANTALLA:
 - matriz bidimensional, que representa una multidimensional.
 - °ndices horizontales y verticales de la matriz.
 - lista de operaciones a ejecutar.
 - lista de operaciones ejecutadas.
 - indicadores multidimensionales verticales, ubicados a la derecha
 de la matriz.
 - se pueden mostrar hasta 8 valores horizontales y verticales,
 de la matriz, al mismo tiempo.
 - Informaci¢n del bloque de memoria asociativa.
 - Porcentaje de presici¢n para realizar las operaciones, en comparaci¢n
 con el micro. Porcentaje auxiliar que compara dos digitos.

  EJEMPLO DE VISUALIZACI‡N: de 4 niveles

€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€
€   PROGRAMA PARA EJECUTAR OPERACIONES Y VISUALIZAR LAS VARIABLES                €
€   BLOQUE DE MEMORIA:  8 palabras de  16 celdas;                                €
€   DISTRIBUCI‡N COMPLEJA:  2, 2, 2                                              €
€   VARIABLES: a: 32.32 bits, b: 32.32, c: 32.32, d: 32.32                       €
€      Operaci¢n:  suma(d,a,a)                                                   €
€  7          MUESTRA VARIABLE:   a                              0             0 €
€ ⁄ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒøÕª Õª Õª Õª   €
€ ≥-19.125 -45.366  45.580 -58.222  57.451  11.236  -1.125 -15.266≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥                                                               ≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥ 14.588  47.211 -66.178 -58.360   6.001 -44.451 -50.200 -85.524≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥                                                               ≥Õπ ∞∫ ∞∫ ∞∫   €
€ ≥  5.022 -53.999 -10.201 -77.387 -15.320  99.362 -58.255 -91.125≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥                                                               ≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥-28.987  24.258 -20.369  28.367 -36.147 -66.364  33.243 -58.760≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥                                                               ≥Õπ Õπ ∞∫  ∫   €
€ ≥ 11.588  47.211 -66.178 -58.360   7.001 -44.451 -50.200 -85.524≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥                                                               ≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥-28.987  24.258 -20.369  28.367 -36.147 -66.364  33.243 -58.760≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥                                                               ≥Õπ ∞∫ ∞∫  ∫   €
€ ≥-84.125 -45.366  45.580 -58.222  57.451  10.236  -2.125 -15.266≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥                                                               ≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥  3.022 -53.999 -10.201 -77.387 -15.320  99.362 -58.255 -91.125≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥                                                               ≥Õπ Õπ Õπ  ∫   €
€                                                                              7 €
€ instrucci¢n:  15> suma(a,b,d);               PRECISI‡N: 88.12%, 100.00%        €
€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€

*/

//MV: muestra variables

/* COLOR */
#define MAP_S_MV_BLANCO           15
#define MAP_S_MV_ROJO              4
#define MAP_S_MV_ROJO_CLARO       12
#define MAP_S_MV_VERDE             2
#define MAP_S_MV_VERDE_CLARO      10
#define MAP_S_MV_AZUL              1
#define MAP_S_MV_AZUL_CLARO        9
#define MAP_S_MV_CELESTE          11
#define MAP_S_MV_GRIS              8
#define MAP_S_MV_GRIS_CLARO        7
#define MAP_S_MV_AMARILLO         14
#define MAP_S_MV_AMARILLO_CLARO   14
#define MAP_S_MV_ANARANJADO        6

#define MAP_S_MV_FONDO_NEGRO       0
#define MAP_S_MV_FONDO_GRIS        7
#define MAP_S_MV_FONDO_AZUL        1

/* Estructura de los n£meros que se visualizan del
 arreglo multidimensional */
struct MAP_S_MV_NUMERO{
        int x_r,y_r;// posici¢n relativa en la pantalla, se carga una vez
        // buffer
        int no_sel;// no se selecciona, imprime vacio
        double n;// n£mero
        int color_letra;// indicador de escala de valor y desbordamiento
        int color_fondo;// indicador de comparaci¢n de c†lculo, con el micro
};

/* Estructura para visualizar un nivel */
struct MAP_S_MV_NIVEL{
        // se carga una vez
        int tam;// cantidad de formatos de operaci¢n
        unsigned int masc;// n†scara para calcular la ubicaci¢n, en relaci¢n
                          //a las celdas del nivel
        int tam_b;// tama§o de la barra de desplazamiento
        int color;// verde: menor o igual a 128 celdas
                  // rojo:  mayor a 128 celdas
        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del nivel
        // Se actualiza
        int x_r;// posici¢n del nivel
        int desb;// si est† activado se imprimen puntos, que indican
                 //que hay m†s de 4 niveles. s¢lo para la pen£ltima posici¢n
        int i_pos;// °ndice de posici¢n de la barra de desplazamiento
        int inicial,final;// indica si se imprimen los caracteres: 'Õª' y 'Õº'
        int m_inicial,m_final;// indica si se imprimen los caracteres medios:
                              //'Õπ' y 'Õπ'
        int y_b;// posici¢n de la barra de desplazamiento
};

/* Estructura para visualizar todos los niveles */
struct MAP_S_MV_NIVELES{
        int x_r,y_r;// posici¢n relativa en la pantalla
        int n_niv;// cantidad de niveles
        struct MAP_S_MV_NIVEL *niv;// arreglo de niveles
        int i_niv_min;// °ndice de nivel m°nimo
        int actualiza;// activa la actualizaci¢n de los valores
};


struct MAP_S_MV_PILA_DE_NUMEROS{
        char car;// caracter del n£mero (0-9,-,+,.)
        struct MAP_S_MV_PILA_DE_NUMEROS *sig;// elemento siguiente
};

struct MAP_S_MV_ARGUMENTO_NUMERO{
        int color;
        int x;// posici¢n en la pantalla
        int tipo;// tipo de dato que se puede ingresar
                 // entero: ............ 1
                 // flotante: .......... 2
                 // entero positivo: ... 3
        long double val;// balor numÇrico de la pila, puede contener cualquier tipo de dato
        int max;// m†xima cantidad de elementos de la pila
        int cont;// contador de elementos de la pila
        struct MAP_S_MV_PILA_DE_NUMEROS *sig;// comienzo de la pila
};

struct MAP_S_MV_VARIABLE{
        char cad[30];// nombre
        MAP_S_DATO *v;// puntero de la variable
};

struct MAP_S_MV_ARGUMENTO_VARIABLE{
        int x_r;// posici¢n relativa en la pantalla, se carga una vez
        int max;// m†xima cantidad de caracteres de la variable
        int ind;// °ndice de la variable
};

/* Selecci¢n de argumento */
#define MAP_S_MV_ORDEN_VARIABLE     1
#define MAP_S_MV_ORDEN_NUMERO       2

// Pase r†pido MAP_S_MV_operacion_
/* Estructura para contener los datos de una operaci¢n */
struct MAP_S_MV_OPERACION{
        int tipo;// tipo de operaci¢n
        char cad[81];
        int n_orden;// cantidad de datos de orden
        int *orden;// arreglo de indicadores del orden de los
                   //argumentos de la operaci¢n
                   // variable: .... 1
                   // n£mero: ...... 2
        int n_var;// cantidad de variables
        struct MAP_S_MV_ARGUMENTO_VARIABLE *var;// arreglo de variables
        int n_num;// cantidad de n£meros
        struct MAP_S_MV_ARGUMENTO_NUMERO *num;// arreglo de n£meros
        int ind_num;// °ndice del n£mero seleccionado
};

/* Estructura para contener los datos de todas las operaciones */
struct MAP_S_MV_OPERACIONES{
        int x,y;// posici¢n en la pantalla
        int n_o;// cantidad de operaciones
        struct MAP_S_MV_OPERACION *o;// arreglo de operaciones
        int ind;// °ndice de la operaci¢n actual
        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_actual;// nivel seleccionado
        int actualiza;// activa la actualizaci¢n de los valores
};

struct MAP_S_MV_INDICES{
        int color;// color de los °ndices
        // °ndices de bloque
        int i_b_inicio,i_b_fin;
        int pos_b_i_x,pos_b_i_y;// posici¢n del °ndice inicio
        int pos_b_f_x,pos_b_f_y;// posici¢n del °ndice fin
        // °ndices de palabra
        int i_p_inicio,i_p_fin;
        int pos_p_i_x,pos_p_i_y;// posici¢n del °ndice inicio
        int pos_p_f_x,pos_p_f_y;// posici¢n del °ndice fin
};

/* Estructura para contener el cuadro de n£meros */
struct MAP_S_MV_CUADRO{
        int x,y;// posici¢n en la pantalla
        // dato del bloque
        int cantidad_de_palabras;// cantidad de palabras
        int cantidad_de_celdas_por_p;// cantidad de celdas por palabra
        
        char cad_var[81];// cadena
        int pos_cad_var_x,pos_cad_var_y;// posici¢n de la cadena
        int n_num;// cantidad total de n£meros
        struct MAP_S_MV_NUMERO *num;// arreglo bidimensional
        int pos_var_x,pos_var_y;// posici¢n de la variable
        struct MAP_S_MV_INDICES ind;// informaci¢n de los °ndices
        // Cambia por cada variable
        struct MAP_S_MV_ARGUMENTO_VARIABLE var;// variable seleccionada
        int n_x,n_y;// ancho y alto del arreglo bidimensional
        int l_inf,l_sup,l_izq,l_der;// indica si se imprime la l°nea o marco
        int l_izq2,l_der2;
        struct MAP_S_MV_NIVELES niv;// informaci¢n de los niveles
        int actualiza;// activa la actualizaci¢n de los valores
        int imprime_todo;// actualizaci¢n completa, cuando cambia de variable
};

struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS{
        char cad[81];// cadena de texto
        struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS *sig;
};

struct MAP_S_MV_LISTA_DE_OPERACIONES_EJECUTADAS{
        int color,color_fondo;
        int x,y;// posici¢n en la pantalla
        int cont;// contador de operaciones ejecutadas
        struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS *sig;
        int ind;// °ndice de la pila seleccionada
        int actualiza;// activa la actualizaci¢n de los valores
};

struct MAP_S_MV_LISTA_DE_VARIABLES{
        int n_var;// cantidad de punteros del arreglo
        struct MAP_S_MV_VARIABLE *var;// arreglo de variables
};


// Pase r†pido MAP_S_MV_imprime
// Pase r†pido MAP_S_MV_muestra_el_contenido_de_4_variables
// Pase r†pido MAP_S_MV_cambia_variable_arriba

/* Contiene los datos necesarios para dibujar la pantalla */
struct MAP_S_MV_PANTALLA{
        int pos_tex_x,pos_tex_y;// posici¢n del texto
        char cad_titulo[81],cad_bloque[81],cad_dc[81],cad_variables[81];
        int color_fondo;
        int color_letra1,// t°tulos y palabras que no cambian
            color_letra2,// °ndices
            color_letra3,// valores seleccionables
            color_letra4,// marcos
            color_letra5,// texto com£n
            color_letra6;// texto resaltado
        struct MAP_S_MV_OPERACIONES op;
        struct MAP_S_MV_CUADRO c;
        struct MAP_S_MV_LISTA_DE_OPERACIONES_EJECUTADAS l;
        struct MAP_S_MV_LISTA_DE_VARIABLES lv;
        int actualiza;// activa la actualizaci¢n de los valores
};







/////////////////////////// FUNCIONES /////////////////////////////////////

/* Posici¢n de los elementos en la pantalla */
#define MAP_S_MV_POS_TEXTO_X          4
#define MAP_S_MV_POS_TEXTO_Y          1
#define MAP_S_MV_POS_CUADRO_X         2
#define MAP_S_MV_POS_CUADRO_Y         7
#define MAP_S_MV_POS_NIVEL_X         65
#define MAP_S_MV_POS_NIVEL_Y          0
#define MAP_S_MV_POS_LISTA_X          2
#define MAP_S_MV_POS_LISTA_Y         25
#define MAP_S_MV_POS_OPERACIONES_X    2
#define MAP_S_MV_POS_OPERACIONES_Y    5

/* Cantidad de operaciones */
#define MAP_S_MV_CANTIDAD_DE_OPERACIONES  40
/* Selecci¢n de operaciones */
#define MAP_S_MV_SUMA                          1
#define MAP_S_MV_RESTA                         2
#define MAP_S_MV_MULTIPLICACION                3
#define MAP_S_MV_DIVISION                      4
#define MAP_S_MV_RAIZ_CUADRADA                 5

#define MAP_S_MV_ALEATORIO                     8

#define MAP_S_MV_ASIG_ENT                     10
#define MAP_S_MV_ASIG_FLOT                    11

#define MAP_S_MV_ASIG_FLOT_SERIE              20
#define MAP_S_MV_LEE_FLOT_SERIE               21

#define MAP_S_MV_COPIA                        22

#define MAP_S_MV_BUSCA_NIVEL                  30
#define MAP_S_MV_CAMBIA_DC_CI                 31
#define MAP_S_MV_CAMBIA_DC_FS                 32
#define MAP_S_MV_CAMBIA_DC_FI                 33
#define MAP_S_MV_CAMBIA_INDICE_DE_VARIABLE    34

#define MAP_S_MV_OR                          100
#define MAP_S_MV_AND                         101
#define MAP_S_MV_XOR                         102
#define MAP_S_MV_NAND                        103
#define MAP_S_MV_NOR                         104
#define MAP_S_MV_XNOR                        105
#define MAP_S_MV_NOT                         106

#define MAP_S_MV_INCREMENTO                  150
#define MAP_S_MV_DECREMENTO                  151
#define MAP_S_MV_DESPLAZAMIENTO_D            152
#define MAP_S_MV_DESPLAZAMIENTO_I            153
#define MAP_S_MV_CONVIERTE_DE_C1_A_C2        154
#define MAP_S_MV_CONVIERTE_DE_C2_A_C1        155
#define MAP_S_MV_INVIERTE                    156
#define MAP_S_MV_IGUAL                       157
#define MAP_S_MV_MENOR                       158
#define MAP_S_MV_MAYOR                       159
#define MAP_S_MV_MENOR_O_IGUAL               160
#define MAP_S_MV_MAYOR_O_IGUAL               161
#define MAP_S_MV_MAYOR_O_IGUAL_QUE_CERO      162
#define MAP_S_MV_MENOR_O_IGUAL_QUE_CERO      163
#define MAP_S_MV_POSITIVO                    164
#define MAP_S_MV_NEGATIVO                    165
#define MAP_S_MV_SI_Q_ES_UNO_COPIA           166
#define MAP_S_MV_SI_Q_ES_CERO_COPIA          167


/*
int MAP_S_suma(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
int MAP_S_resta(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_multiplicacion(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_division(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_raiz_cuadrada(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
int MAP_S_asig_ent(MAP_S_DATO *a, long long int numero);
int MAP_S_asig_flot(MAP_S_DATO *a, long double numero);

// serie
int MAP_S_asig_flot_serie(MAP_S_DATO *a, long double numero, int indice);
//long double MAP_S_lee_flot_serie(MAP_S_DATO *a, int indice);

// selecci¢n del arreglo
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_busca_nivel(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_inf,// nivel inferior
           int nivel)// nivel

int MAP_S_cambia_dc_ci(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           int control)// configuraci¢n de control de °ndice
                       // MAP_S_SCI_E: 0//por elemento de procesamiento
                       // MAP_S_SCI_V: 1//por variable

int MAP_S_cambia_dc_fs(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int dc_sel)                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC:    1// selecciona todo
                                      //MAP_NO_SEL_DC: 0// selecciona uno

int MAP_S_cambia_dc_fi(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int i_sel)                 // configuraci¢n de °ndice

int MAP_S_cambia_indice_de_variable(
                          int nivel,
                          MAP_S_DATO *d,// variable a configurar
                          int i_sel)    // configuraci¢n de °ndice

int MAP_S_incremento(MAP_S_DATO *a)
int MAP_S_decremento(MAP_S_DATO *a)
int MAP_S_desplazamiento_d(MAP_S_DATO *a, int n_bits)
int MAP_S_desplazamiento_i(MAP_S_DATO *a, int n_bits)
int MAP_S_convierte_de_c1_a_c2(MAP_S_DATO *a)
int MAP_S_convierte_de_c2_a_c1(MAP_S_DATO *a)

int MAP_S_invierte(MAP_S_DATO *a)

int MAP_S_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
int MAP_S_menor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
int MAP_S_mayor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
int MAP_S_menor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
int MAP_S_mayor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
int MAP_S_mayor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q)
int MAP_S_menor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q)
int MAP_S_positivo(MAP_S_DATO *a, MAP_S_DATO *q)
int MAP_S_negativo(MAP_S_DATO *a, MAP_S_DATO *q)

int MAP_S_si_q_es_uno_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
int MAP_S_si_q_es_cero_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
int MAP_S_copia(MAP_S_DATO *a, MAP_S_DATO *r)
*/

/* Carga una operaci¢n binaria */
int MAP_S_MV_carga_operacion_binaria(int tipo,
                                     char *cad,
                                     struct MAP_S_MV_OPERACION *o)
{
   int i;

   o->tipo=tipo;
   strcpy(o->cad,cad);
   o->n_orden=3;// cantidad de argumentos de la funci¢n
   o->orden=calloc(o->n_orden,sizeof(int));
   if(o->orden==NULL) return 1;
   o->orden[0]=MAP_S_MV_ORDEN_VARIABLE;
   o->orden[1]=MAP_S_MV_ORDEN_VARIABLE;
   o->orden[2]=MAP_S_MV_ORDEN_VARIABLE;
   o->n_var=3;// cantidad de variables de la funci¢n
   o->var=calloc(o->n_var,sizeof(struct MAP_S_MV_ARGUMENTO_VARIABLE));
   if(o->var==NULL) return 1;
   for(i=0;i<o->n_var;i++) o->var[i].max=1;
   o->var[0].ind=0;
   o->var[1].ind=1;
   o->var[2].ind=2;

   o->n_num=0;
   o->num=NULL;

   return 0;
}

int MAP_S_MV_carga_operacion_unaria(int tipo,
                                     char *cad,
                                     struct MAP_S_MV_OPERACION *o)
{
   int i;

   o->tipo=tipo;
   strcpy(o->cad,cad);
   o->n_orden=2;// cantidad de argumentos de la funci¢n
   o->orden=calloc(o->n_orden,sizeof(int));
   if(o->orden==NULL) return 1;
   o->orden[0]=MAP_S_MV_ORDEN_VARIABLE;
   o->orden[1]=MAP_S_MV_ORDEN_VARIABLE;
   o->n_var=2;// cantidad de variables de la funci¢n
   o->var=calloc(o->n_var,sizeof(struct MAP_S_MV_ARGUMENTO_VARIABLE));
   if(o->var==NULL) return 1;
   for(i=0;i<o->n_var;i++) o->var[i].max=1;
   o->var[0].ind=0;
   o->var[1].ind=1;

   o->n_num=0;
   o->num=NULL;

   return 0;
}

/* Carga una operaci¢n */
int MAP_S_MV_carga_operacion(int tipo,
                             char *cad,
                             struct MAP_S_MV_OPERACION *o,
                             int c1,// configuraci¢n, para seleccionar variable o n£mero
                             int c2,
                             int c3)
{
   int i;

   o->tipo=tipo;
   strcpy(o->cad,cad);
   i=0;
   if(c1) i++;
   if(c2) i++;
   if(c3) i++;
   o->n_orden=i;// cantidad de argumentos de la funci¢n
   o->orden=calloc(o->n_orden,sizeof(int));
   if(o->orden==NULL) return 1;
   if(i>=1) o->orden[0]=c1;
   if(i>=2) o->orden[1]=c2;
   if(i>=3) o->orden[2]=c3;
   i=0;
   if(c1&MAP_S_MV_ORDEN_VARIABLE) i++;
   if(c2&MAP_S_MV_ORDEN_VARIABLE) i++;
   if(c3&MAP_S_MV_ORDEN_VARIABLE) i++;
   o->n_var=i;// cantidad de variables de la funci¢n
   o->var=calloc(o->n_var,sizeof(struct MAP_S_MV_ARGUMENTO_VARIABLE));
   if(o->var==NULL) return 1;
   for(i=0;i<o->n_var;i++) o->var[i].max=1;
   i=0;
   if(c1&MAP_S_MV_ORDEN_VARIABLE){
    o->var[i].ind=0;
    i++;
   }
   if(c2&MAP_S_MV_ORDEN_VARIABLE){
    o->var[i].ind=1;
    i++;
   }
   if(c3&MAP_S_MV_ORDEN_VARIABLE){
    o->var[i].ind=2;
   }
   i=0;
   if(c1&MAP_S_MV_ORDEN_NUMERO) i++;
   if(c2&MAP_S_MV_ORDEN_NUMERO) i++;
   if(c3&MAP_S_MV_ORDEN_NUMERO) i++;
   o->n_num=i;// cantidad de variables de la funci¢n
   o->num=calloc(o->n_num,sizeof(struct MAP_S_MV_ARGUMENTO_NUMERO));
   if(o->num==NULL) return 1;
   for(i=0;i<o->n_num;i++){
    o->num[i].val=0.0;
    o->num[i].cont=0;
    o->num[i].max=7;
   }
   i=0;
   if(c1&MAP_S_MV_ORDEN_NUMERO){
    if(c1&8) o->num[i].tipo=2;// flotante
    else     o->num[i].tipo=3;// entero positivo
    i++;
   }
   if(c2&MAP_S_MV_ORDEN_NUMERO){
    if(c2&8) o->num[i].tipo=2;
    else     o->num[i].tipo=3;
    i++;
   }
   if(c3&MAP_S_MV_ORDEN_NUMERO){
    if(c3&8) o->num[i].tipo=2;
    else     o->num[i].tipo=3;
   }

   return 0;
}

/* Carga todas las operaciones */
int MAP_S_MV_carga_operaciones(struct MAP_S_MV_OPERACIONES *op)
{
   int i;

   // carga n£meros aleatorios
   i=0; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_ALEATORIO,"aleatorio",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);
   // escritura
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_ASIG_ENT,"asig_ent",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_ASIG_FLOT,"asig_flot",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO|8,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_ASIG_FLOT_SERIE,"asig_flot_serie",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO|8,MAP_S_MV_ORDEN_NUMERO);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_COPIA,"copia",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_VARIABLE,0);
   // aritmÇtica
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_SUMA,"suma",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_RESTA,"resta",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_MULTIPLICACION,
                                     "multiplicacion",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_DIVISION,"division",&(op->o[i]));
   // matem†tica
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_RAIZ_CUADRADA,
                                     "raiz_cuadrada",&(op->o[i]));
   // booleanas
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_OR,"or",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_AND,"and",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_XOR,"xor",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_NAND,"nand",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_NOR,"nor",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_XNOR,"xnor",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_NOT,"not",&(op->o[i]));
   // incremento y decremento
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_INCREMENTO,"incremento",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_DECREMENTO,"decremento",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);
   // desplazamiento
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_DESPLAZAMIENTO_D,"desplazamiento_d",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_DESPLAZAMIENTO_I,"desplazamiento_i",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO,0);
   // conversi¢n
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CONVIERTE_DE_C1_A_C2,"convierte_de_c1_a_c2",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CONVIERTE_DE_C2_A_C1,"convierte_de_c2_a_c1",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);

   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_INVIERTE,"invierte",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);
   // comparaci¢n
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_IGUAL,"igual",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_MENOR,"menor",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_MAYOR,"mayor",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_MENOR_O_IGUAL,"menor_o_igual",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_MAYOR_O_IGUAL,"mayor_o_igual",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_MAYOR_O_IGUAL_QUE_CERO,"mayor_o_igual_que_cero",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_MENOR_O_IGUAL_QUE_CERO,"menor_o_igual_que_cero",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_POSITIVO,"positivo",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_NEGATIVO,"negativo",&(op->o[i]));
   // control de proceso
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_SI_Q_ES_UNO_COPIA,"si_q_es_uno_copia",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_SI_Q_ES_CERO_COPIA,"si_q_es_cero_copia",&(op->o[i]));
       
   // configuraci¢n, selecci¢n de nivel e °ndices
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_BUSCA_NIVEL,"busca_nivel",&(op->o[i]),
       MAP_S_MV_ORDEN_NUMERO,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CAMBIA_DC_CI,"cambia_dc_ci",&(op->o[i]),
       MAP_S_MV_ORDEN_NUMERO,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CAMBIA_DC_FS,"cambia_dc_fs",&(op->o[i]),
       MAP_S_MV_ORDEN_NUMERO,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CAMBIA_DC_FI,"cambia_dc_fi",&(op->o[i]),
       MAP_S_MV_ORDEN_NUMERO,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CAMBIA_INDICE_DE_VARIABLE,"cambia_indice_de_variable",&(op->o[i]),
       MAP_S_MV_ORDEN_NUMERO,MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO);

   return 0;
}

int MAP_S_MV_calcula_tam_y_color_de_barra_de_desplazamiento(
              int tam, int *color)
{
   if(tam>128) *color=MAP_S_MV_ROJO_CLARO;
   else        *color=MAP_S_MV_VERDE_CLARO;
   if(tam>=128) return 1;
   if(tam==64) return 2;
   if(tam==32) return 4;
   if(tam==16) return 8;
   if(tam<=8) return 16;
}

/* Inicializa todo */
int MAP_S_MV_inicializa(
              struct MAP_S_MV_PANTALLA *pant,
              MAP_S_DATO *a,
              MAP_S_DATO *b,
              MAP_S_DATO *c,
              MAP_S_DATO *d)
{
   int i,j,i_aux;
   int color;
   int pos_x_nivel;
   char cad_aux[256],cad_aux2[256];
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux1,*ep_aux2,
                                   *ep_inf;// puntero del nivel inferior
   struct MAP_DISTRIBUCION_COMPLEJA *p_aux;

   pant->actualiza=1;
   // Inicializa color
   pant->color_fondo=MAP_S_MV_FONDO_NEGRO;
   pant->color_letra1=MAP_S_MV_BLANCO;// t°tulos y palabras que no cambian
   pant->color_letra2=MAP_S_MV_AMARILLO_CLARO;// °ndices
   pant->color_letra3=MAP_S_MV_VERDE_CLARO;// valores seleccionables
   pant->color_letra4=MAP_S_MV_BLANCO;// marcos
   pant->color_letra5=MAP_S_MV_GRIS_CLARO;// texto simple
   pant->color_letra6=MAP_S_MV_CELESTE;// texto resaltado

   // Inicializa lista de variables
   pant->lv.n_var=4;
   pant->lv.var=calloc(pant->lv.n_var,sizeof(struct MAP_S_MV_VARIABLE));
   if(pant->lv.var==NULL) return 1;
   pant->lv.var[0].v=a;
   pant->lv.var[1].v=b;
   pant->lv.var[2].v=c;
   pant->lv.var[3].v=d;
   strcpy(pant->lv.var[0].cad,"a");
   strcpy(pant->lv.var[1].cad,"b");
   strcpy(pant->lv.var[2].cad,"c");
   strcpy(pant->lv.var[3].cad,"d");

   // Inicializa operaciones
   pant->op.x=MAP_S_MV_POS_OPERACIONES_X;
   pant->op.y=MAP_S_MV_POS_OPERACIONES_Y;
   pant->op.n_o=MAP_S_MV_CANTIDAD_DE_OPERACIONES;
   pant->op.o=calloc(pant->op.n_o,sizeof(struct MAP_S_MV_OPERACION));
   if(pant->op.o==NULL) return 1;
   for(i=0;i<pant->op.n_o;i++){
    pant->op.o[i].orden=NULL;
    pant->op.o[i].var=NULL;
    pant->op.o[i].num=NULL;
   }
   pant->op.ind=0;
   pant->op.actualiza=1;
   MAP_S_MV_carga_operaciones(&(pant->op));

   // Inicializa niveles
   if(a->ep->nivel>=b->ep->nivel) ep_aux1=a->ep;
   else                           ep_aux1=b->ep;
   if(c->ep->nivel>=d->ep->nivel) ep_aux2=c->ep;
   else                           ep_aux2=d->ep;
   if(ep_aux1->nivel>=ep_aux2->nivel) ep_inf=ep_aux1;
   else                               ep_inf=ep_aux2;

   // Inicializa cuadro
   if(ep_inf->nivel<=4) pant->c.n_x=8;
   else                 pant->c.n_x=4;
   if(pant->c.n_x==8) pos_x_nivel=0;
   else               pos_x_nivel=32;
   pant->c.n_num=8*8;
   pant->c.num=calloc(pant->c.n_num,sizeof(struct MAP_S_MV_NUMERO));
   if(pant->c.num==NULL) return 1;
   strcpy(pant->c.cad_var,"MUESTRA VARIABLE:");
   pant->c.x=MAP_S_MV_POS_CUADRO_X;
   pant->c.y=MAP_S_MV_POS_CUADRO_Y;
   pant->c.pos_cad_var_x=pant->c.x+6;
   pant->c.pos_cad_var_y=pant->c.y-1;
   pant->c.pos_var_x=pant->c.x+26;
   pant->c.pos_var_y=pant->c.y-1;
   pant->c.ind.color=pant->color_letra2;// color de los °ndices
   pant->c.ind.pos_b_f_x=pant->c.x;
   pant->c.ind.pos_b_f_y=pant->c.y-1;// posici¢n del °ndice inicio
   pant->c.ind.pos_b_i_x=pant->c.x+60-pos_x_nivel;
   pant->c.ind.pos_b_i_y=pant->c.y-1;// posici¢n del °ndice fin
   pant->c.ind.pos_p_i_x=75;
   pant->c.ind.pos_p_i_y=pant->c.y-1;// posici¢n del °ndice inicio
   pant->c.ind.pos_p_f_x=75;
   pant->c.ind.pos_p_f_y=pant->c.y+18;// posici¢n del °ndice fin
   pant->c.var.x_r=pant->c.pos_var_x;
   pant->c.var.max=1;
   pant->c.var.ind=0;
   pant->c.l_der2=0;
   pant->c.l_izq2=0;
   pant->c.actualiza=1;
   pant->c.imprime_todo=1;
   // arreglo de n£meros
   for(i=0;i<pant->c.n_x;i++){
    for(j=0;j<8;j++){
     i_aux=i*8+j;
     if(i_aux<pant->c.n_num){
      pant->c.num[i_aux].x_r=pant->c.x+63-(i*8)-pos_x_nivel;
      pant->c.num[i_aux].y_r=pant->c.y+1+(j*2);
     }
    }
   }

   // Inicializa niveles, termina
   pant->c.niv.x_r=pant->c.x+MAP_S_MV_POS_NIVEL_X-pos_x_nivel;
   pant->c.niv.y_r=pant->c.y+MAP_S_MV_POS_NIVEL_Y;
   pant->c.niv.n_niv=ep_inf->nivel;
   pant->c.niv.niv=calloc(pant->c.niv.n_niv,sizeof(struct MAP_S_MV_NIVEL));
   if(pant->c.niv.niv==NULL) return 1;
   ep_aux1=ep_inf;
   for(i=0;(i<pant->c.niv.n_niv)&&(ep_aux1!=NULL);i++){
    pant->c.niv.niv[i].ep=ep_aux1;
    pant->c.niv.niv[i].tam=ep_aux1->tam_elemento_de_procesamiento/
                           ep_aux1->tam_operacion;
    pant->c.niv.niv[i].masc=pant->c.niv.niv[i].tam-1;
    pant->c.niv.niv[i].tam_b=
                   MAP_S_MV_calcula_tam_y_color_de_barra_de_desplazamiento(
                             pant->c.niv.niv[i].tam,&color);
    pant->c.niv.niv[i].color=color;
    pant->c.niv.niv[i].desb=0;
    ep_aux1=ep_aux1->ep_sup;
   }
   pant->c.niv.actualiza=1;

   // Inicializa texto
   pant->pos_tex_x=MAP_S_MV_POS_TEXTO_X;
   pant->pos_tex_y=MAP_S_MV_POS_TEXTO_Y;
   i=pant->c.niv.n_niv-1;
   strcpy(pant->cad_titulo,"PROGRAMA PARA EJECUTAR OPERACIONES Y VISUALIZAR LAS VARIABLES");
   if(pant->c.niv.niv[i].ep->map!=NULL){
    sprintf(cad_aux,"BLOQUE DE MEMORIA: %4d palabras de %4d celdas; FO: %4d celdas",
            pant->c.niv.niv[i].ep->map->bloque,
            pant->c.niv.niv[i].ep->map->t_p_2,
            pant->c.niv.niv[i].ep->tam_operacion);
   }
   else{
    sprintf(cad_aux,"BLOQUE DE MEMORIA: NULL");
   }
   strcpy(pant->cad_bloque,cad_aux);
   sprintf(cad_aux,"DISTRIBUCI‡N COMPLEJA: ");
   if(pant->c.niv.niv[i].ep->ep_a!=NULL){
    p_aux=pant->c.niv.niv[i].ep->ep_a->p;
    while(p_aux!=NULL){
     sprintf(cad_aux2,"%d, ",p_aux->n_2);
     strcat(cad_aux,cad_aux2);
     p_aux=p_aux->p;
    }
   }
   sprintf(cad_aux2," ");
   strcat(cad_aux,cad_aux2);
   for(i=pant->c.niv.n_niv-2;i>=0;i--){
    sprintf(cad_aux2,"%d, ",pant->c.niv.niv[i].ep->n_2);
    strcat(cad_aux,cad_aux2);
   }
   strcpy(pant->cad_dc,cad_aux);
   sprintf(pant->cad_variables,"VARIABLES: a: %d.%d bits, b: %d.%d, c: %d.%d, d: %d.%d",
          a->d->tam-a->d->coma,a->d->coma,
          b->d->tam-b->d->coma,b->d->coma,
          c->d->tam-c->d->coma,c->d->coma,
          d->d->tam-d->d->coma,d->d->coma);
   // termina de inicializar cuadro
   i=pant->c.niv.n_niv-1;
   pant->c.cantidad_de_palabras=pant->c.niv.niv[i].ep->map->bloque;
   pant->c.cantidad_de_celdas_por_p=pant->c.niv.niv[i].ep->map->t_p_2;
   if(pant->c.cantidad_de_celdas_por_p>=8){
    pant->c.n_y=8;
   }
   else{
    pant->c.n_y=pant->c.cantidad_de_celdas_por_p;
   }
   // termina de inicializar operaciones
   i=pant->c.niv.n_niv-1;
   pant->op.ep_actual=pant->c.niv.niv[i].ep;

   // Inicializa lista de operaciones ejecutadas
   pant->l.color=MAP_S_MV_VERDE_CLARO;
   pant->l.color_fondo=MAP_S_MV_FONDO_AZUL;
   pant->l.x=MAP_S_MV_POS_LISTA_X;
   pant->l.y=MAP_S_MV_POS_LISTA_Y;
   pant->l.sig=NULL;
   pant->l.cont=0;
   pant->l.ind=0;
   pant->l.actualiza=1;

   return 0;
}

/**/
int MAP_S_MV_calcula_numero_de_cuadro(long double *n, int *color_letra)
{
   short aux;
   long double n_aux;

   if(((*n)>=100)||((*n)<=-100)){
    *n/=1000.0f;
    *color_letra=MAP_S_MV_VERDE;
    if(((*n)>=100)||((*n)<=-100)){// n< 100000
     *n/=1000.0;
     *color_letra=MAP_S_MV_AMARILLO;
     if(((*n)>=100)||((*n)<=-100)){// n< 100000000
      aux=*n;
      *n=aux;
      if(((*n)>=100)||((*n)<=-100)){// n< 100000000
       *n/=1000.0;
      }
      *color_letra=MAP_S_MV_AZUL_CLARO;
     }
    }
   }
   else{// n<100
    *color_letra=MAP_S_MV_GRIS_CLARO;
   }

   return 0;
}

/* Actualiza los valores de los niveles */
int MAP_S_MV_actualiza_valores_niveles(struct MAP_S_MV_PANTALLA *pant)
{
   int i,j,i_pos,k,inicio,escala,iu;
   MAP_S_DATO *d;
   struct MAP_S_MV_CUADRO *cuad;
   struct MAP_S_MV_NIVELES *niv;

   cuad=&(pant->c);
   niv=&(cuad->niv);
   if(niv->actualiza==0) return 0;// no actualiza
   i=cuad->var.ind;
   if(i<pant->lv.n_var) d=pant->lv.var[i].v;
   else                 d=pant->lv.var[0].v;
   // niveles
   niv->i_niv_min=niv->n_niv-d->ep->nivel;
   if(d->ep->nivel>=15) k=1;// desborde de niveles
   else                 k=0;
   inicio=cuad->ind.i_p_inicio;
   for(i=niv->i_niv_min,j=0;i<niv->n_niv;i++,j++){
    niv->niv[i].x_r=niv->x_r+(j*3);
    i_pos=inicio>>3;
    if(niv->niv[i].tam>128){
     escala=niv->niv[i].tam>>7;// escala=niv->niv[i].tam/128
     i_pos/=escala;
    }
    if(niv->niv[i].tam_b==1) i_pos&=0xf;
    else if(niv->niv[i].tam_b==2) i_pos&=0x7;
    else if(niv->niv[i].tam_b==4) i_pos&=0x3;
    else if(niv->niv[i].tam_b==8) i_pos&=0x1;
    niv->niv[i].y_b=niv->y_r+1+(i_pos*niv->niv[i].tam_b);
    niv->niv[i].i_pos=i_pos;
    iu=niv->n_niv-1;
    if(inicio==0) niv->niv[i].inicial=1;
    else          niv->niv[i].inicial=0;
    if((inicio+8)>=niv->niv[iu].tam) niv->niv[i].final=1;
    else                             niv->niv[i].final=0;

    if(inicio!=0){
     if((inicio&niv->niv[i].masc)==0) niv->niv[i].m_inicial=1;
     else                             niv->niv[i].m_inicial=0;
    }
    else                              niv->niv[i].m_inicial=0;
    if((inicio+8)<niv->niv[iu].tam){
     if(((inicio+8)&niv->niv[i].masc)==0) niv->niv[i].m_final=1;
     else                                 niv->niv[i].m_final=0;
    }
    else                                  niv->niv[i].m_final=0;

    niv->niv[i].desb=0;
    if(k&&(j==12)) niv->niv[i].desb=1;
   }

   return 0;
}














/* Lee un n£mero flotante de 128 bits de 'a' */
/*
long double _MAP_lee_flotante128_en_serie(MAP *map,   // puntero del bloque
        unsigned int indice,     // °ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a)  // destino del n£mero
{
   int tam,coma;
   long long int n,signo,i,j;
   unsigned long long int pe,pf,masc,aux;
   int q;
   long double numero;

   tam=a->tam; coma=a->coma;

   //lee el bit de signo (£ltimo bit)
   signo=MAP_lee_un_bit_en_serie(map,indice,spc_dir,a,tam-1);
   if(signo){
    pe=pf=0xffffffffffffffffLL;
   }
   else{
    pe=pf=0;
   }

   for(i=coma-1,j=63;i>=0;i--,j--){//parte fraccionaria
    if(j>=0){
     q=MAP_lee_un_bit_en_serie(map,indice,spc_dir,a,i);
     if(q) pf|=1LL<<j;   //escribe uno
     else  pf&=~(1LL<<j);//escribe cero
    }
    else break;
   }
   for(i=0;i<(tam-coma);i++){//parte entera
    if(i<64){
     q=MAP_lee_un_bit_en_serie(map,indice,spc_dir,a,i+coma);
     if(q) pe|=1LL<<i;   //escribe uno
     else  pe&=~(1LL<<i);//escribe cero
    }
    else break;
   }

   if(a->tipo==MAP_COMPLEMENTO_A_DOS){
    if(signo){//negativo
     pf=~pf; pe=~pe;
     if(coma==0){
      pe++;
     }
     else{
      if((64-coma)>=0){
       aux=1LL<<(64-coma);// incremento
       masc=aux-1;
       if((pf|masc)==0xffffffffffffffffLL) pe++;
       pf+=aux;
      }
     }
    }
   }
   else if(a->tipo==MAP_COMPLEMENTO_A_UNO){
    if(signo){//negativo
     pf=~pf; pe=~pe;
    }
   }
   MAP_convierte_punto_fijo_en_punto_flotante_de_128_bits(
      signo,pe,pf,&numero);

   return numero;
}
*/


/* Actualiza todos los valores del cuadro */
int MAP_S_MV_actualiza_valores_cuadro(struct MAP_S_MV_PANTALLA *pant)
{
   int i,j,i_aux,k,aux;
   int inicio,inicio_bloque;
   //unsigned int masc;
   int escala;
   unsigned int spc_dato,spc_dir,dir,dir2;
   int color_letra,color_fondo;
   long double n;
   MAP_S_DATO *d;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;
   struct MAP_S_MV_CUADRO *cuad;
   struct MAP_S_MV_NIVELES *niv;

   cuad=&(pant->c);
   niv=&(cuad->niv);
   if(cuad->actualiza==0) return 0;// no actualiza
   if(cuad->imprime_todo==1){// inicia °ndices
    cuad->ind.i_b_inicio=0;
    cuad->ind.i_b_fin=cuad->n_x-1;
    cuad->ind.i_p_inicio=0;
    cuad->ind.i_p_fin=7;
   }
   i=cuad->var.ind;
   if(i<pant->lv.n_var) d=pant->lv.var[i].v;
   else                 d=pant->lv.var[0].v;
   i=cuad->niv.n_niv-1;
   if(i>=0) ep_principal=cuad->niv.niv[i].ep;
   else     ep_principal=cuad->niv.niv[0].ep;
   // calcula cuadro
   inicio=cuad->ind.i_p_inicio;
   inicio_bloque=cuad->ind.i_b_inicio;
   MAP_S_calcula_distribucion_compleja(d->ep,ep_principal,&spc_dato,&spc_dir);
   MAP_S_calcula_dir_distribucion_compleja_de_var(d,&dir2);
   spc_dir|=dir2;
   for(i=0;i<cuad->n_x;i++){
    k=i+inicio_bloque;
    for(j=0;j<8;j++){
     dir=(j+inicio)*d->ep->tam_operacion;
     i_aux=i*8+j;
     if(i_aux>=cuad->n_num) continue;
     if(k>=ep_principal->map->bloque){
      cuad->num[i_aux].no_sel=1;// no selecciona
      continue;
     }
     if((spc_dato|spc_dir)!=(spc_dato|dir)){
      cuad->num[i_aux].no_sel=1;// no selecciona
      continue;
     }
     cuad->num[i_aux].no_sel=0;// selecciona
     n=MAP_lee_flotante128_en_serie(ep_principal->map,k,dir,d->d);
     MAP_S_MV_calcula_numero_de_cuadro(&n,&color_letra);
     if(d->desborde!=NULL){
      aux=MAP_lee_flotante128_en_serie(ep_principal->map,k,dir,d->desborde);
      if(aux) color_letra=MAP_S_MV_ROJO;
     }
     color_fondo=pant->color_fondo;
     // FALTA ACTIVAR EL COLOR DE FONDO, PARA LA COMPARACI‡N CON EL MICRO

     cuad->num[i_aux].n=n;
     cuad->num[i_aux].color_letra=color_letra;
     cuad->num[i_aux].color_fondo=color_fondo;
    }
   }
   // marcos
   i=cuad->niv.n_niv-1;
   if(cuad->ind.i_b_inicio==0) cuad->l_der=1;
   else                        cuad->l_der=0;
   if(cuad->ind.i_p_inicio==0) cuad->l_sup=1;
   else                        cuad->l_sup=0;
   if(cuad->ind.i_b_fin>=(cuad->cantidad_de_palabras-1)) cuad->l_izq=1;
   else                                                  cuad->l_izq=0;
   if(cuad->ind.i_p_fin>=(cuad->niv.niv[i].tam-1)) cuad->l_inf=1;
   else                                            cuad->l_inf=0;
   // niveles
   MAP_S_MV_actualiza_valores_niveles(pant);

   return 0;
}

/**/
int MAP_S_MV_imprime_cadena(const char *cad, int max)
{
   int i,tam;

   tam=strlen(cad);
   for(i=tam;i<max;i++) cprintf(" ");
   cprintf("%s",cad);

   return 0;
}

/*********************************************************
                     IMPRIME
**********************************************************/
int MAP_S_MV_imprime(struct MAP_S_MV_PANTALLA *pant)
{
   int i,j,aux,i_aux,ind,iu;
   int k,q,cont;
   int pos_x_nivel,valor_de_desborde_nivel;
   char cad[81];
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;
   struct MAP_S_MV_CUADRO *cuad;
   struct MAP_S_MV_NIVELES *niv;
   struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS *lsig;

   if(pant->actualiza){
    textbackground(pant->color_fondo);
    clrscr();
    textcolor(pant->color_letra1);
    gotoxy(pant->pos_tex_x,pant->pos_tex_y);
    cprintf("%s",pant->cad_titulo);
    textcolor(pant->color_letra5);
    gotoxy(pant->pos_tex_x,pant->pos_tex_y+1);
    cprintf("%s",pant->cad_bloque);
    gotoxy(pant->pos_tex_x,pant->pos_tex_y+2);
    cprintf("%s",pant->cad_dc);
    gotoxy(pant->pos_tex_x,pant->pos_tex_y+3);
    cprintf("%s",pant->cad_variables);
    //operaci¢n
    textcolor(pant->color_letra1);
    gotoxy(pant->op.x,pant->op.y);
    cprintf("Operaci¢n:");
    // cuadro
    textcolor(pant->color_letra1);
    gotoxy(pant->c.pos_cad_var_x,pant->c.pos_cad_var_y);
    cprintf("%s",pant->c.cad_var);
   }
   // operaci¢n
   op=&(pant->op);
   if(op->actualiza){
    int cont_var,cont_num;// contadores
    
    textbackground(1);
    if(op->ind<op->n_o) ind=op->ind;
    else                ind=0;
    textcolor(pant->color_letra6);
    gotoxy(pant->op.x+11,pant->op.y);
    cprintf(" %s",op->o[ind].cad);
    //(
    textcolor(pant->color_letra1);
    cprintf("(");
    textcolor(pant->color_letra3);
    for(i=cont_var=cont_num=0;i<op->o[ind].n_orden;i++){
     if(op->o[ind].orden[i]==MAP_S_MV_ORDEN_VARIABLE){
      if(cont_var<op->o[ind].n_var){
       aux=op->o[ind].var[cont_var].ind;
       if(aux<pant->lv.n_var){
        MAP_S_MV_imprime_cadena(pant->lv.var[aux].cad,
                                  op->o[ind].var[cont_var].max);
       }
       else MAP_S_MV_imprime_cadena("Y",op->o[ind].var[cont_var].max);
      }
      else MAP_S_MV_imprime_cadena("X",op->o[ind].var[cont_var].max);
      cont_var++;
     }
     else{// MAP_S_MV_ORDEN_NUMERO
      if(cont_num<op->o[ind].n_num){
       if(op->o[ind].ind_num==cont_num) textcolor(MAP_S_MV_ROJO_CLARO);
       else                             textcolor(MAP_S_MV_VERDE_CLARO);
       sig=op->o[ind].num[cont_num].sig;
       if(sig!=NULL){
        j=op->o[ind].num[cont_num].cont;
        cad[j]='\0';
        j--;
        while((sig!=NULL)&&(j>=0)){
         cad[j]=sig->car;
         j--;
         sig=sig->sig;
        }
        MAP_S_MV_imprime_cadena(cad,op->o[ind].num[cont_num].max);
       }
       else MAP_S_MV_imprime_cadena("",op->o[ind].num[cont_num].max);
      }
      else MAP_S_MV_imprime_cadena("X",op->o[ind].num[cont_num].max);
      op->o[ind].num[cont_num].x=wherex();
      cont_num++;
     }
     if((i+1)<op->o[ind].n_orden){
      textcolor(pant->color_letra1);
      cprintf(",");
      textcolor(pant->color_letra3);
     }
    }
    //)
    textcolor(pant->color_letra1);
    cprintf(");");
    textcolor(pant->color_letra6);
    cprintf(" niv:%d",op->ep_actual->nivel);
    j=wherex(); for(i=j;i<80;i++) cprintf(" ");
    textbackground(pant->color_fondo);
   }
   // cuadro
   cuad=&(pant->c);
   if(cuad->n_x==8) pos_x_nivel=0;
   else             pos_x_nivel=32;
   if(cuad->n_x==8) valor_de_desborde_nivel=4;
   else             valor_de_desborde_nivel=14;
   if(cuad->imprime_todo){
    gotoxy(cuad->pos_cad_var_x+18,cuad->pos_cad_var_y);
    textcolor(pant->color_letra3);
    aux=cuad->var.ind;
    cprintf(" %s",pant->lv.var[aux].cad);
   }
   if(cuad->actualiza){
    for(i=0;i<cuad->n_x;i++){
     for(j=0;j<cuad->n_y;j++){
      i_aux=i*8+j;
      cad[0]='\0';
      if(cuad->num[i_aux].no_sel==0){
       sprintf(cad,"%2.3f",cuad->num[i_aux].n);
      }
      textbackground(cuad->num[i_aux].color_fondo);
      textcolor(cuad->num[i_aux].color_letra);
      gotoxy(cuad->num[i_aux].x_r-6,cuad->num[i_aux].y_r);
      MAP_S_MV_imprime_cadena(cad,7);
     }
    }
    textbackground(pant->color_fondo);
    // marcos
    textcolor(pant->color_letra4);
    gotoxy(cuad->x+1,cuad->y);
    for(i=0;i<(63-pos_x_nivel);i++){
     if(cuad->l_sup) cprintf("ƒ");
     else            cprintf(" ");
    }
    gotoxy(cuad->x+1,cuad->y+17);
    for(i=0;i<(63-pos_x_nivel);i++){
     if(cuad->l_inf) cprintf("ƒ");
     else            cprintf(" ");
    }
    if(cuad->l_izq!=cuad->l_izq2)
     for(i=0;i<16;i++){
      gotoxy(cuad->x,cuad->y+1+i);
      if(cuad->l_izq) cprintf("≥");
      else            cprintf(" ");
     }
    cuad->l_izq2=cuad->l_izq;
    if(cuad->l_der!=cuad->l_der2)
     for(i=0;i<16;i++){
      gotoxy(cuad->x+64-pos_x_nivel,cuad->y+1+i);
      if(cuad->l_der) cprintf("≥");
      else            cprintf(" ");
     }
    cuad->l_der2=cuad->l_der;
    //ø ⁄ ¿ Ÿ
    if(cuad->l_izq){
     gotoxy(cuad->x,cuad->y);
     if(cuad->l_sup) cprintf("⁄");
     else            cprintf("≥");
     gotoxy(cuad->x,cuad->y+17);
     if(cuad->l_inf) cprintf("¿");
     else            cprintf("≥");
    }
    else{
     gotoxy(cuad->x,cuad->y);
     if(cuad->l_sup) cprintf("ƒ");
     else            cprintf(" ");
     gotoxy(cuad->x,cuad->y+17);
     if(cuad->l_inf) cprintf("ƒ");
     else            cprintf(" ");
    }

    if(cuad->l_der){
     gotoxy(cuad->x+64-pos_x_nivel,cuad->y);
     if(cuad->l_sup) cprintf("ø");
     else            cprintf("≥");
     gotoxy(cuad->x+64-pos_x_nivel,cuad->y+17);
     if(cuad->l_inf) cprintf("Ÿ");
     else            cprintf("≥");
    }
    else{
     gotoxy(cuad->x+64-pos_x_nivel,cuad->y);
     if(cuad->l_sup) cprintf("ƒ");
     else            cprintf(" ");
     gotoxy(cuad->x+64-pos_x_nivel,cuad->y+17);
     if(cuad->l_inf) cprintf("ƒ");
     else            cprintf(" ");
    }
    // °ndices
    textcolor(pant->color_letra2);
    gotoxy(cuad->ind.pos_b_i_x,cuad->ind.pos_b_i_y);
    cprintf("%4d",cuad->ind.i_b_inicio);
    gotoxy(cuad->ind.pos_b_f_x,cuad->ind.pos_b_f_y);
    cprintf("%4d",cuad->ind.i_b_fin);
    gotoxy(cuad->ind.pos_p_i_x,cuad->ind.pos_p_i_y);
    cprintf("%5d",cuad->ind.i_p_inicio);
    gotoxy(cuad->ind.pos_p_f_x,cuad->ind.pos_p_f_y);
    cprintf("%5d",cuad->ind.i_p_fin);
   }
   // niveles
   niv=&(cuad->niv);
   if(niv->actualiza){
    for(i=niv->i_niv_min,j=0;j<valor_de_desborde_nivel;i++,j++){
     if(i<niv->n_niv){// se imprime nivel
      iu=i;
      if(niv->n_niv>valor_de_desborde_nivel){
       if(j==(valor_de_desborde_nivel-1)) iu=niv->n_niv-1;
      }
      if(cuad->imprime_todo){
       if(niv->niv[i].desb){
        for(k=0;k<18;k++){
         gotoxy(niv->niv[niv->i_niv_min].x_r+j*3,niv->y_r+k);
         cprintf("..");
        }
        continue;
       }
       if(niv->niv[iu].tam_b==16){
        for(k=0;k<17;k++){
         gotoxy(niv->niv[i].x_r,niv->y_r+k);
         if(k&((niv->niv[iu].tam<<1)-1)){
          textcolor(niv->niv[iu].color);
          cprintf("∞");
          textcolor(pant->color_letra4);
          cprintf("∫");
         }
         else{
          if(k!=16){
           textcolor(pant->color_letra4);
           cprintf("Õπ");
          }
          else{
           textcolor(pant->color_letra4);
           cprintf(" ∫");
          }
         }
        }
       }
       else{
        for(k=0;k<17;k++){
         gotoxy(niv->niv[i].x_r+1,niv->y_r+k);
         textcolor(pant->color_letra4);
         cprintf("∫");
        }
       }
      }
      if(niv->niv[i].desb){
       for(k=0;k<18;k++){
        gotoxy(niv->niv[niv->i_niv_min].x_r+j*3,niv->y_r+k);
        cprintf("..");
       }
       continue;
      }
      if(niv->niv[iu].tam_b<16){// barra de desplazamiento
       for(k=cont=q=0;k<16;k++){
        gotoxy(niv->niv[i].x_r,niv->y_r+1+k);
        if((niv->y_r+1+k)==niv->niv[iu].y_b) q=1;
        if(q){
         textcolor(niv->niv[iu].color);
         cprintf("∞");
         cont++;
         if(cont>=niv->niv[iu].tam_b) q=0;
        }
        else{
         cprintf(" ");
        }
       }
      }
      textcolor(pant->color_letra4);
      gotoxy(niv->niv[i].x_r,niv->y_r);
    
      if(niv->niv[iu].inicial)        cprintf("Õª");
      else if(niv->niv[iu].m_inicial) cprintf("Õπ");
      else                            cprintf(" ∫");
      gotoxy(niv->niv[i].x_r,niv->y_r+17);
      if(niv->niv[iu].final)        cprintf("Õº");
      else if(niv->niv[iu].m_final) cprintf("Õπ");
      else                          cprintf(" ∫");
     }
     else{// completa con espacios
      if(cuad->imprime_todo){
       for(k=0;k<18;k++){
        gotoxy(niv->niv[niv->i_niv_min].x_r+j*3,niv->y_r+k);
        cprintf("  ");
       }
      }
     }
    }
   }
   //lista de operaciones ejecutadas
   if(pant->l.actualiza){
    if(pant->l.sig!=NULL){
     textbackground(pant->l.color_fondo);
     textcolor(pant->l.color);
     cad[0]='\0';
     lsig=pant->l.sig;
     i=pant->l.cont-1;
     while(lsig!=NULL){
      if((pant->l.ind)==i){
       strcpy(cad,lsig->cad);
       break;
      }
      lsig=lsig->sig;
      i--;
     }
     gotoxy(pant->l.x,pant->l.y);
     cprintf("%s",cad);
     j=wherex(); for(i=j;i<70;i++) cprintf(" ");
     textbackground(pant->color_fondo);
    }
   }
   // ubica el cursor
   if(op->ind<op->n_o) ind=op->ind;
   else                ind=0;
   if(op->o[ind].n_num>=0){
    i=op->o[ind].ind_num;
    gotoxy(op->o[ind].num[i].x-1,op->y);
   }
   // desactiva todo
   pant->actualiza=0;
   op->actualiza=0;
   cuad->imprime_todo=0;
   cuad->actualiza=0;
   niv->actualiza=0;
   pant->l.actualiza=0;

   return 0;
}

/* Teclado */
#define MAP_S_MV_TEC_IZQUIERDA             0x100
#define MAP_S_MV_TEC_DERECHA               0x200
#define MAP_S_MV_TEC_ARRIBA                0x300
#define MAP_S_MV_TEC_ABAJO                 0x400

#define MAP_S_MV_TEC_RETROCEDE_PAGINA      0x500
#define MAP_S_MV_TEC_AVANZA_PAGINA         0x600
#define MAP_S_MV_TEC_INICIO                0x700
#define MAP_S_MV_TEC_FIN                   0x800
#define MAP_S_MV_TEC_INSERT                0x900
#define MAP_S_MV_TEC_SUPR                  0xa00

#define MAP_S_MV_TEC_F1                    0xb00
#define MAP_S_MV_TEC_F2                    0xc00
#define MAP_S_MV_TEC_F3                    0xd00
#define MAP_S_MV_TEC_F4                    0xe00
#define MAP_S_MV_TEC_F5                    0xf00
#define MAP_S_MV_TEC_F6                   0x1000
#define MAP_S_MV_TEC_F7                   0x1100
#define MAP_S_MV_TEC_F8                   0x1200
#define MAP_S_MV_TEC_F9                   0x1300

/**/
int MAP_S_MV_lee_caracter()
{
   char c;

   c=getch();
   if(c==27) return 27;
   while(kbhit()){
    c=getch();
    if(c==27) return 27;
   }
   if(c==0){
    c=getch();
    if(c==77) return MAP_S_MV_TEC_DERECHA;
    else if(c==75) return MAP_S_MV_TEC_IZQUIERDA;
    else if(c==80) return MAP_S_MV_TEC_ABAJO;
    else if(c==72) return MAP_S_MV_TEC_ARRIBA;
    else if(c==73) return MAP_S_MV_TEC_RETROCEDE_PAGINA;
    else if(c==81) return MAP_S_MV_TEC_AVANZA_PAGINA;
    else if(c==71) return MAP_S_MV_TEC_INICIO;
    else if(c==79) return MAP_S_MV_TEC_FIN;
    else if(c==82) return MAP_S_MV_TEC_INSERT;
    else if(c==83) return MAP_S_MV_TEC_SUPR;
    
    else if(c==59) return MAP_S_MV_TEC_F1;
    else if(c==60) return MAP_S_MV_TEC_F2;
    else if(c==61) return MAP_S_MV_TEC_F3;
    else if(c==62) return MAP_S_MV_TEC_F4;
    else if(c==63) return MAP_S_MV_TEC_F5;
    else if(c==64) return MAP_S_MV_TEC_F6;
    else if(c==65) return MAP_S_MV_TEC_F7;
    else if(c==66) return MAP_S_MV_TEC_F8;
    else if(c==67) return MAP_S_MV_TEC_F9;
   }

   return c;
}

int MAP_S_MV_caracter_cursor(int car)
{
   if(car==MAP_S_MV_TEC_IZQUIERDA) return 1;
   if(car==MAP_S_MV_TEC_DERECHA) return 1;
   if(car==MAP_S_MV_TEC_ARRIBA) return 1;
   if(car==MAP_S_MV_TEC_ABAJO) return 1;

   return 0;
}

int MAP_S_MV_caracter_pagina(int car)
{
   if(car==MAP_S_MV_TEC_RETROCEDE_PAGINA) return 1;
   if(car==MAP_S_MV_TEC_AVANZA_PAGINA) return 1;

   return 0;
}

int MAP_S_MV_caracter_inicio_fin(int car)
{
   if(car==MAP_S_MV_TEC_INICIO) return 1;
   if(car==MAP_S_MV_TEC_FIN) return 1;

   return 0;
}

int MAP_S_MV_caracter_supr(int car)
{
   if(car==MAP_S_MV_TEC_SUPR) return 1;

   return 0;
}

int MAP_S_MV_caracter_numero(int car)
{
   if((car>=48)&&(car<=57)) return 1;
   if(car=='-') return 1;
   if(car=='+') return 1;
   if(car=='.') return 1;

   return 0;
}

int MAP_S_MV_caracter_signo(int car)
{
   if(car=='-') return 1;
   if(car=='+') return 1;

   return 0;
}

int MAP_S_MV_caracter_punto(int car)
{
   if(car=='.') return 1;

   return 0;
}

int MAP_S_MV_caracter_entrar(int car)
{
   if(car==13) return 1;

   return 0;
}

int MAP_S_MV_caracter_insertar(int car)
{
   if(car==MAP_S_MV_TEC_INSERT) return 1;

   return 0;
}

int MAP_S_MV_caracter_espacio(int car)
{
   if(car==' ') return 1;

   return 0;
}

int MAP_S_MV_caracter_para_operacion(int car)
{
   if(car=='a') return 1;
   if(car=='s') return 1;
   if(car=='d') return 1;
   if(car=='f') return 1;
   if(car=='A') return 1;
   if(car=='S') return 1;
   if(car=='D') return 1;
   if(car=='F') return 1;

   if(car=='q') return 1;
   if(car=='w') return 1;
   if(car=='e') return 1;
   if(car=='r') return 1;
   if(car=='Q') return 1;
   if(car=='W') return 1;
   if(car=='E') return 1;
   if(car=='R') return 1;

   return 0;
}

int MAP_S_MV_cambia_variable_arriba(struct MAP_S_MV_PANTALLA *pant, int pos)
{
   int i,n_var;
   struct MAP_S_MV_OPERACIONES *op;

   op=&(pant->op);
   i=op->ind;
   if(pos<op->o[i].n_var){
    n_var=pant->lv.n_var;
    (op->o[i].var[pos].ind)++;
    if(op->o[i].var[pos].ind>=n_var){
     (op->o[i].var[pos].ind)--;
     return 1;// no se modifica
    }
   }
   else return 1;// no se modifica

   return 0;
}

int MAP_S_MV_cambia_variable_abajo(struct MAP_S_MV_PANTALLA *pant, int pos)
{
   int i;
   struct MAP_S_MV_OPERACIONES *op;

   op=&(pant->op);
   i=op->ind;
   if(pos<op->o[i].n_var){
    (op->o[i].var[pos].ind)--;
    if(op->o[i].var[pos].ind<0){
     op->o[i].var[pos].ind=0;
     return 1;// no se modifica
    }
   }
   else return 1;// no se modifica

   return 0;
}

int MAP_S_MV_agrega_signo(struct MAP_S_MV_PANTALLA *pant, char car)
{
   int ind,ind_num;
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;

   op=&(pant->op);
   ind=op->ind;
   if(op->o[ind].n_num==0) return 1;
   
   ind_num=op->o[ind].ind_num;
   if((op->o[ind].num[ind_num].tipo==3)&&(car=='-')) return 1;// positivo
   if(op->o[ind].num[ind_num].sig!=NULL) return 1;// tiene que ser el primero
   if((op->o[ind].num[ind_num].cont+1)>=(op->o[ind].num[ind_num].max)) return 1;
   sig=calloc(1,sizeof(struct MAP_S_MV_PILA_DE_NUMEROS));
   if(sig==NULL) return 2;
   sig->car=car;
   sig->sig=op->o[ind].num[ind_num].sig;
   op->o[ind].num[ind_num].sig=sig;
   (op->o[ind].num[ind_num].cont)++;

   return 0;
}

int MAP_S_MV_agrega_punto(struct MAP_S_MV_PANTALLA *pant, char car)
{
   int ind,ind_num,tipo;
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;

   op=&(pant->op);
   ind=op->ind;
   if(op->o[ind].n_num==0) return 1;
   
   ind_num=op->o[ind].ind_num;
   tipo=op->o[ind].num[ind_num].tipo;
   if((tipo==3)||(tipo==1)) return 1;// tiene que ser entero
   if((op->o[ind].num[ind_num].cont+1)>=(op->o[ind].num[ind_num].max)) return 1;
   sig=calloc(1,sizeof(struct MAP_S_MV_PILA_DE_NUMEROS));
   if(sig==NULL) return 2;
   sig->car=car;
   sig->sig=op->o[ind].num[ind_num].sig;
   op->o[ind].num[ind_num].sig=sig;
   (op->o[ind].num[ind_num].cont)++;

   return 0;
}

long double MAP_S_MV_calcula_valor_de_numero(
                                    struct MAP_S_MV_PILA_DE_NUMEROS *sig,
                                    int cont)// n£mero de caracteres
{
   int j;
   char cad[80];
   char *bp;
   long double val;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig_aux;

   cad[0]='\0';
   sig_aux=sig;
   j=cont;
   cad[j]='\0';
   j--;
   while((sig_aux!=NULL)&&(j>=0)){
    cad[j]=sig_aux->car;
    j--;
    sig_aux=sig_aux->sig;
   }
   val=_strtold(cad,&bp);

   return val;
}

int MAP_S_MV_agrega_numero(struct MAP_S_MV_PANTALLA *pant, char car)
{
   int ind,ind_num;
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;

   op=&(pant->op);
   ind=op->ind;
   if(op->o[ind].n_num==0) return 1;
   
   ind_num=op->o[ind].ind_num;
   if((op->o[ind].num[ind_num].cont+1)>=(op->o[ind].num[ind_num].max)) return 1;
   sig=calloc(1,sizeof(struct MAP_S_MV_PILA_DE_NUMEROS));
   if(sig==NULL) return 2;
   sig->car=car;
   sig->sig=op->o[ind].num[ind_num].sig;
   op->o[ind].num[ind_num].sig=sig;
   (op->o[ind].num[ind_num].cont)++;
   op->o[ind].num[ind_num].val=MAP_S_MV_calcula_valor_de_numero(sig,
                                          op->o[ind].num[ind_num].cont);

   return 0;
}

int MAP_S_MV_quita_numero(struct MAP_S_MV_PANTALLA *pant)
{
   int ind,ind_num;
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;

   op=&(pant->op);
   ind=op->ind;
   if(op->o[ind].n_num==0) return 1;
   
   ind_num=op->o[ind].ind_num;
   if(op->o[ind].num[ind_num].cont==0) return 1;
   if(op->o[ind].num[ind_num].sig==NULL) return 1;
   sig=op->o[ind].num[ind_num].sig->sig;
   free(op->o[ind].num[ind_num].sig);
   op->o[ind].num[ind_num].sig=sig;
   (op->o[ind].num[ind_num].cont)--;
   op->o[ind].num[ind_num].val=MAP_S_MV_calcula_valor_de_numero(sig,
                                          op->o[ind].num[ind_num].cont);

   return 0;
}

int MAP_S_MV_cambia_indice_de_numero(struct MAP_S_MV_PANTALLA *pant)
{
   int ind;
   struct MAP_S_MV_OPERACIONES *op;

   op=&(pant->op);
   ind=op->ind;
   if(op->o[ind].n_num<=1) return 1;
   
   (op->o[ind].ind_num)++;
   if(op->o[ind].ind_num>=op->o[ind].n_num){
    op->o[ind].ind_num=0;
   }

   return 0;
}

struct MAP_S_MV_VAR_Y_NUM{
        MAP_S_DATO *v1;
        MAP_S_DATO *v2;
        MAP_S_DATO *v3;
        long double *n1;
        long double *n2;
        long double *n3;
};

int MAP_S_MV_ejecuta_operacion_calcula_var_y_num(
         struct MAP_S_MV_PANTALLA *pant,
         struct MAP_S_MV_OPERACION *o,
         struct MAP_S_MV_VAR_Y_NUM *vyn)
{
   int i,ind_var;

   i=0;
   if(i<o->n_var){
    ind_var=o->var[i].ind;
    if(ind_var<pant->lv.n_var) vyn->v1=pant->lv.var[ind_var].v;
    else                       vyn->v1=NULL;
   }
   else vyn->v1=NULL;
   i++;
   if(i<o->n_var){
    ind_var=o->var[i].ind;
    if(ind_var<pant->lv.n_var) vyn->v2=pant->lv.var[ind_var].v;
    else                       vyn->v2=NULL;
   }
   else vyn->v2=NULL;
   i++;
   if(i<o->n_var){
    ind_var=o->var[i].ind;
    if(ind_var<pant->lv.n_var) vyn->v3=pant->lv.var[ind_var].v;
    else                       vyn->v3=NULL;
   }
   else vyn->v3=NULL;
   
   i=0;
   if(i<o->n_num){
    vyn->n1=&(o->num[i].val);
   }
   else vyn->n1=NULL;
   i++;
   if(i<o->n_num){
    vyn->n2=&(o->num[i].val);
   }
   else vyn->n2=NULL;
   i++;
   if(i<o->n_num){
    vyn->n3=&(o->num[i].val);
   }
   else vyn->n3=NULL;

   return 0;
}

/*
int MAP_S_suma(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
int MAP_S_resta(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_multiplicacion(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_division(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_raiz_cuadrada(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
int MAP_S_asig_ent(MAP_S_DATO *a, long long int numero);
int MAP_S_asig_flot(MAP_S_DATO *a, long double numero);

// serie
int MAP_S_asig_flot_serie(MAP_S_DATO *a, long double numero, int indice);
//long double MAP_S_lee_flot_serie(MAP_S_DATO *a, int indice);

// selecci¢n del arreglo
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_busca_nivel(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_inf,// nivel inferior
           int nivel)// nivel

int MAP_S_cambia_dc_ci(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           int control)// configuraci¢n de control de °ndice
                       // MAP_S_SCI_E: 0//por elemento de procesamiento
                       // MAP_S_SCI_V: 1//por variable

int MAP_S_cambia_dc_fs(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int dc_sel)                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC:    1// selecciona todo
                                      //MAP_NO_SEL_DC: 0// selecciona uno

int MAP_S_cambia_dc_fi(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int i_sel)                 // configuraci¢n de °ndice

int MAP_S_cambia_indice_de_variable(
                          int nivel,
                          MAP_S_DATO *d,// variable a configurar
                          int i_sel)    // configuraci¢n de °ndice

*/

/* Imprime en otra cadena */
int MAP_S_MV_imprime_cadena_en_cad(char *cad_s,const char *cad, int max)
{
   int i,tam;

   cad_s[0]='\0';
   tam=strlen(cad);
   for(i=tam;i<max;i++) strcat(cad_s," ");
   strcat(cad_s,cad);

   return 0;
}

int MAP_S_MV_imprime_operacion(struct MAP_S_MV_PANTALLA *pant, char *cad)
{
   int i,j;
   int cont_var,cont_num;// contadores
   int aux;
   int ind;
   char cad_aux[81],cad_aux2[81];
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;

   // operaci¢n
   op=&(pant->op);
    
   if(op->ind<op->n_o) ind=op->ind;
   else                ind=0;
   cad[0]='\0';
   
   sprintf(cad_aux,"op%4d> %s",pant->l.cont,op->o[ind].cad);
   strcat(cad,cad_aux);
   //(
   sprintf(cad_aux,"(");
   strcat(cad,cad_aux);
   for(i=cont_var=cont_num=0;i<op->o[ind].n_orden;i++){
    if(op->o[ind].orden[i]==MAP_S_MV_ORDEN_VARIABLE){
     if(cont_var<op->o[ind].n_var){
      aux=op->o[ind].var[cont_var].ind;
      if(aux<pant->lv.n_var){
       MAP_S_MV_imprime_cadena_en_cad(cad_aux,pant->lv.var[aux].cad,
                                       op->o[ind].var[cont_var].max);
       strcat(cad,cad_aux);                                
      }
      else{
       MAP_S_MV_imprime_cadena_en_cad(cad_aux,"Y",op->o[ind].var[cont_var].max);
       strcat(cad,cad_aux);
      }
     }
     else{
      MAP_S_MV_imprime_cadena_en_cad(cad_aux,"X",op->o[ind].var[cont_var].max);
      strcat(cad,cad_aux);
     }
     cont_var++;
    }
    else{// MAP_S_MV_ORDEN_NUMERO
     if(cont_num<op->o[ind].n_num){
      sig=op->o[ind].num[cont_num].sig;
      if(sig!=NULL){
       j=op->o[ind].num[cont_num].cont;
       cad_aux[j]='\0';
       j--;
       while((sig!=NULL)&&(j>=0)){
        cad_aux[j]=sig->car;
        j--;
        sig=sig->sig;
       }
       MAP_S_MV_imprime_cadena_en_cad(cad_aux2,cad_aux,op->o[ind].num[cont_num].max);
       strcat(cad,cad_aux2);
      }
      else{
       MAP_S_MV_imprime_cadena_en_cad(cad_aux,"",op->o[ind].num[cont_num].max);
       strcat(cad,cad_aux);
      }
     }
     else{
      MAP_S_MV_imprime_cadena_en_cad(cad_aux,"X",op->o[ind].num[cont_num].max);
      strcat(cad,cad_aux);
     }
     cont_num++;
    }
    if((i+1)<op->o[ind].n_orden){
     sprintf(cad_aux,",");
     strcat(cad,cad_aux);
    }
   }
   //)
   sprintf(cad_aux,")");
   strcat(cad,cad_aux);

   return 0;
}

/* Operaci¢n realizada por el micro, en serie */
long double MAP_S_MV_ejecuta_operacion_binaria_micro(
                                   int tipo,
                                   long double a,
                                   long double b)
{
   long double aux;
   long long int _aux,_a,_b;

   if(tipo==MAP_S_MV_SUMA){
    aux=a+b;
   }
   else if(tipo==MAP_S_MV_RESTA){
    aux=a-b;
   }
   else if(tipo==MAP_S_MV_MULTIPLICACION){
    aux=a*b;
   }
   else if(tipo==MAP_S_MV_DIVISION){
    if(b!=0.0) aux=a/b;
    else aux=0.0;// error
   }
   else if(tipo==MAP_S_MV_RAIZ_CUADRADA){
    if(a>=0.0) aux=sqrt(a);
    else aux=0.0;// error
   }
   else if(tipo==MAP_S_MV_OR){
    _a=a;
    _b=b;
    _aux=_a|_b;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_AND){
    _a=a;
    _b=b;
    _aux=_a&_b;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_XOR){
    _a=a;
    _b=b;
    _aux=_a^_b;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_NAND){
    _a=a;
    _b=b;
    _aux=~(_a&_b);
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_NOR){
    _a=a;
    _b=b;
    _aux=~(_a|_b);
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_XNOR){
    _a=a;
    _b=b;
    _aux=~(_a^_b);
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_NOT){
    _a=a;
    _aux=~_a;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_INCREMENTO){
    _a=a;
    _aux=_a++;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_DECREMENTO){
    _a=a;
    _aux=_a--;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_IGUAL){
    aux=a==b;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MENOR){
    aux=a<b;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MAYOR){
    aux=a>b;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MENOR_O_IGUAL){
    aux=a<=b;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MAYOR_O_IGUAL){
    aux=a>=b;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MAYOR_O_IGUAL_QUE_CERO){
    aux=a>=0.0;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MENOR_O_IGUAL_QUE_CERO){
    aux=a<=0.0;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_POSITIVO){
    aux=a>0.0;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_NEGATIVO){
    aux=a>=0.0;
    if(aux) aux=-1;
   }
   //else if(tipo==){
   //}

   return aux;
}

/* Define la cantidad de cifras para las dos precisiones */
#define MAP_S_MV_CIFRAS_P1   2
#define MAP_S_MV_CIFRAS_P2  20

/* Calcula la precisi¢n de la operaci¢n ejecutada, en comparaci¢n con el micro */
long double MAP_S_MV_calcula_precision(long double a, long double b, int cifra)
{
   long double aux;

   aux=(a+b)/(long double)((long double)(2.0)*(long double)(cifra*10.0));
   
   return aux;
}

long double MAP_S_MV_calcula_precision_2(long double a, int cifra)
{
   long double aux;

   aux=a/(long double)((long double)(2.0)*(long double)(cifra*10.0));
   
   return aux;
}

/* Ejecuta la operaci¢n, por medio de el micro, y compara el resultado */
int MAP_S_MV_compara_proceso_binario(MAP_S_DATO *a,
                                     MAP_S_DATO *b,
                                     MAP_S_DATO *r,
                                     int tipo,// tipo de operaci¢n
                                     double *p1,// porcentajes
                                     double *p2,
                                     int *n1,// cuenta operaciones
                                     int *n2,
                                     int *n3)
{
   int i,j;
   int cont,cont1,cont2;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r/*,fd_desborde*/;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;
   unsigned int spc_dato,spc_dir,dir;
   long double ma,mb,mr,mr_micro;
   long double precision1,precision2,aux;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // contadores de operaciones correctas
   cont1=cont2=0;
   // contador de todas las operaciones
   cont=0;
   // ejecuta y compara
   for(i=0;i<ep_principal->map->bloque;i++){
    for(j=0;j<ep_principal->map->t_p_2;j++){
     dir=j*ep_p->tam_elemento_de_procesamiento;
     if((spc_dato|spc_dir)!=(spc_dato|dir)){
      continue;
     }
     ma=MAP_lee_flotante128_en_serie(ep_principal->map,i,dir,&fd_a);
     mb=MAP_lee_flotante128_en_serie(ep_principal->map,i,dir,&fd_b);
     mr=MAP_lee_flotante128_en_serie(ep_principal->map,i,dir,&fd_r);
     mr_micro=MAP_S_MV_ejecuta_operacion_binaria_micro(tipo,ma,mb);
     precision1=MAP_S_MV_calcula_precision(ma,mb,MAP_S_MV_CIFRAS_P1);
     if(precision1<0) precision1=-precision1;// positivo
     precision2=MAP_S_MV_calcula_precision(ma,mb,MAP_S_MV_CIFRAS_P2);
     if(precision2<0) precision2=-precision2;// positivo
     aux=mr-mr_micro;
     if(aux<0) aux=-aux;// positivo
     if(aux<=precision1) cont1++;
     if(aux<=precision2) cont2++;
     cont++;
    }
   }
   *n1=cont;
   *n2=cont1;
   *n3=cont2;
   *p1=((double)cont1*(double)100.0)/((double)cont);// porcentaje 1
   *p2=((double)cont2*(double)100.0)/((double)cont);// porcentaje 2

   return 0;
}

int MAP_S_MV_compara_proceso_unario(MAP_S_DATO *a,
                                    MAP_S_DATO *r,
                                    int tipo,// tipo de operaci¢n
                                    double *p1,// porcentajes
                                    double *p2,
                                    int *n1,// cuenta operaciones
                                    int *n2,
                                    int *n3)
{
   int i,j;
   int cont,cont1,cont2;
   MAP_FORMATO_DE_DATO fd_a,fd_r;//,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;
   unsigned int spc_dato,spc_dir,dir;
   long double ma,mr,mr_micro;
   long double precision1,precision2,aux;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
   else ep_p=r->ep;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // contadores de operaciones correctas
   cont1=cont2=0;
   // contador de todas las operaciones
   cont=0;
   // ejecuta y compara
   for(i=0;i<ep_principal->map->bloque;i++){
    for(j=0;j<ep_principal->map->t_p_2;j++){
     dir=j*ep_p->tam_elemento_de_procesamiento;
     if((spc_dato|spc_dir)!=(spc_dato|dir)){
      continue;
     }
     ma=MAP_lee_flotante128_en_serie(ep_principal->map,i,dir,&fd_a);
     mr=MAP_lee_flotante128_en_serie(ep_principal->map,i,dir,&fd_r);
     mr_micro=MAP_S_MV_ejecuta_operacion_binaria_micro(tipo,ma,0.0);
     precision1=MAP_S_MV_calcula_precision_2(ma,MAP_S_MV_CIFRAS_P1);
     if(precision1<0) precision1=-precision1;// positivo
     precision2=MAP_S_MV_calcula_precision_2(ma,MAP_S_MV_CIFRAS_P2);
     if(precision2<0) precision2=-precision2;// positivo
     aux=mr-mr_micro;
     if(aux<0) aux=-aux;// positivo
     if(aux<=precision1) cont1++;
     if(aux<=precision2) cont2++;
     cont++;
    }
   }
   *n1=cont;
   *n2=cont1;
   *n3=cont2;
   *p1=((double)cont1*(double)100.0)/((double)cont);// porcentaje 1
   *p2=((double)cont2*(double)100.0)/((double)cont);// porcentaje 2

   return 0;
}


int MAP_S_MV_imprime_mensaje_de_espera(char *cad)
{
   gotoxy(MAP_S_MV_POS_CUADRO_X+22,MAP_S_MV_POS_CUADRO_Y+6);
   textcolor(MAP_S_MV_ROJO_CLARO);
   cprintf("%s",cad);

   return 0;
}

/* Carga n£meros aleatorios */
int MAP_S_MV_aleatorio(MAP_S_DATO *v)
{
   int i,j;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;
   unsigned int spc_dato,spc_dir,dir;
   long double num;

   if(v->ep==NULL) return MAP_S_ERROR_SIN_D;
   ep_p=v->ep;

   //MAP_S_calcula_formato_de_dato(ep_p,v,v->d,&fd_v);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // escribe
   for(i=0;i<map->bloque;i++){
    for(j=0;j<map->t_p_2;j++){
     dir=j*ep_p->tam_elemento_de_procesamiento;
     if((spc_dato|spc_dir)!=(spc_dato|dir)){
      continue;
     }
     num=random()%100000;
     num/=1000.0f;
     MAP_asigna_flotante128_en_serie(map,i,dir,v->d,num);
    }
   }

   return 0;
}

/**/
int MAP_S_MV_ejecuta_operacion(struct MAP_S_MV_PANTALLA *pant)
{
   int j,i,k;
   int ind,tipo;
   char cad_aux[81];
   struct MAP_S_MV_OPERACIONES *op;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_inf;
   struct MAP_S_MV_VAR_Y_NUM vyn;
   struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS *sig;
   // para la comparaci¢n
   int n1,n2,n3;
   double p1,p2;
   int activa_comparacion;

   op=&(pant->op);
   ind=op->ind;
   vg_numero_de_instruccion=0;// contador de instrucciones
   MAP_S_MV_imprime_mensaje_de_espera("PROCESANDO ...");
   ep_inf=pant->c.niv.niv[0].ep;
   MAP_S_MV_ejecuta_operacion_calcula_var_y_num(pant,&(op->o[ind]),&vyn);
   tipo=op->o[ind].tipo;
   activa_comparacion=0;

   if(tipo==MAP_S_MV_ALEATORIO){
    j=MAP_S_MV_aleatorio(vyn.v1);
   }
   else if(tipo==MAP_S_MV_SUMA){
    j=MAP_S_suma(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_RESTA){
    j=MAP_S_resta(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MULTIPLICACION){
    j=MAP_S_multiplicacion(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_DIVISION){
    j=MAP_S_division(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_RAIZ_CUADRADA){
    j=MAP_S_raiz_cuadrada(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_OR){
    j=MAP_S_or(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_AND){
    j=MAP_S_and(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_XOR){
    j=MAP_S_xor(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_NAND){
    j=MAP_S_nand(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_NOR){
    j=MAP_S_nor(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_XNOR){
    j=MAP_S_xnor(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_NOT){
    j=MAP_S_not(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_INCREMENTO){
    j=MAP_S_incremento(vyn.v1);
   }
   else if(tipo==MAP_S_MV_DECREMENTO){
    j=MAP_S_decremento(vyn.v1);
   }
   else if(tipo==MAP_S_MV_DESPLAZAMIENTO_D){
    j=MAP_S_desplazamiento_d(vyn.v1,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_DESPLAZAMIENTO_I){
    j=MAP_S_desplazamiento_i(vyn.v1,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_CONVIERTE_DE_C1_A_C2){
    j=MAP_S_convierte_de_c1_a_c2(vyn.v1);
   }
   else if(tipo==MAP_S_MV_CONVIERTE_DE_C2_A_C1){
    j=MAP_S_convierte_de_c2_a_c1(vyn.v1);
   }
   else if(tipo==MAP_S_MV_INVIERTE){
    j=MAP_S_invierte(vyn.v1);
   }
   else if(tipo==MAP_S_MV_IGUAL){
    j=MAP_S_igual(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MENOR){
    j=MAP_S_menor(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MAYOR){
    j=MAP_S_mayor(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MENOR_O_IGUAL){
    j=MAP_S_menor_o_igual(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MAYOR_O_IGUAL){
    j=MAP_S_mayor_o_igual(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MAYOR_O_IGUAL_QUE_CERO){
    j=MAP_S_mayor_o_igual_que_cero(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MENOR_O_IGUAL_QUE_CERO){
    j=MAP_S_menor_o_igual_que_cero(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_POSITIVO){
    j=MAP_S_positivo(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_NEGATIVO){
    j=MAP_S_negativo(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_SI_Q_ES_UNO_COPIA){
    j=MAP_S_si_q_es_uno_copia(vyn.v1,vyn.v2,vyn.v3);
   }
   else if(tipo==MAP_S_MV_SI_Q_ES_CERO_COPIA){
    j=MAP_S_si_q_es_cero_copia(vyn.v1,vyn.v2,vyn.v3);
   }
   else if(tipo==MAP_S_MV_ASIG_ENT){
    j=MAP_S_asig_ent(vyn.v1,(long long int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_ASIG_FLOT){
    j=MAP_S_asig_flot(vyn.v1,*(vyn.n1));
   }
   else if(tipo==MAP_S_MV_ASIG_FLOT_SERIE){
    j=MAP_S_asig_flot_serie(vyn.v1,*(vyn.n1),(int)(*(vyn.n2)));
   }
   else if(tipo==MAP_S_MV_COPIA){
    j=MAP_S_copia(vyn.v1,vyn.v2);
   }
   else if(tipo==MAP_S_MV_BUSCA_NIVEL){
    op->ep_actual=MAP_S_busca_nivel(ep_inf,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_CAMBIA_DC_CI){
    j=MAP_S_cambia_dc_ci(op->ep_actual,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_CAMBIA_DC_FS){
    j=MAP_S_cambia_dc_fs(op->ep_actual,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_CAMBIA_DC_FI){
    j=MAP_S_cambia_dc_fi(op->ep_actual,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_CAMBIA_INDICE_DE_VARIABLE){
    j=MAP_S_cambia_indice_de_variable((int)(*(vyn.n1)),vyn.v1,(int)(*(vyn.n2)));
   }
   //MAP_S_MV_imprime_mensaje_de_espera("PROCESANDO ...");
   MAP_S_MV_imprime_mensaje_de_espera("              ");
   // agrega a la lista
   sig=calloc(1,sizeof(struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS));
   if(sig==NULL) return 1;

   (pant->l.cont)++;
   pant->l.ind=pant->l.cont-1;// £ltimo
   MAP_S_MV_imprime_operacion(pant,sig->cad);
   if(activa_comparacion){
    sprintf(cad_aux,"%d,%d,%d,j:%d",n1,n2,n3,j);
    strcat(sig->cad,cad_aux);
   }
   sprintf(cad_aux,",itr:%4d,j:%d",vg_numero_de_instruccion,j);
   strcat(sig->cad,cad_aux);
   sig->sig=pant->l.sig;
   pant->l.sig=sig;

   return 0;
}

// Pase r†pido MAP_S_MV_operacion_
/* Funci¢n principal */
int MAP_S_MV_muestra_el_contenido_de_4_variables(
              MAP_S_DATO *a,
              MAP_S_DATO *b,
              MAP_S_DATO *c,
              MAP_S_DATO *d)
{
   int i;
   int car;
   int cambia;
   struct MAP_S_MV_PANTALLA pant;

   if(a==NULL) return 1;
   if(b==NULL) return 1;
   if(c==NULL) return 1;
   if(d==NULL) return 1;
   if(a->ep==NULL) return 1;
   if(b->ep==NULL) return 1;
   if(c->ep==NULL) return 1;
   if(d->ep==NULL) return 1;
   
   MAP_S_MV_inicializa(&pant,a,b,c,d);
   MAP_S_MV_actualiza_valores_cuadro(&pant);

   MAP_S_MV_imprime(&pant);
   car=MAP_S_MV_lee_caracter();
   while(car!=27){
    cambia=1;
    if(MAP_S_MV_caracter_cursor(car)){// cursor
     // recorre contenido de variables
     if(car==MAP_S_MV_TEC_IZQUIERDA){//i_b_inicio,i_b_fin;
      pant.c.ind.i_b_inicio+=pant.c.n_x;
      if(pant.c.ind.i_b_inicio>=pant.c.cantidad_de_palabras){
       pant.c.ind.i_b_inicio-=pant.c.n_x;
       cambia=0;
      }
      else pant.c.ind.i_b_fin+=pant.c.n_x;
     }
     else if(car==MAP_S_MV_TEC_DERECHA){
      pant.c.ind.i_b_inicio-=pant.c.n_x;
      if(pant.c.ind.i_b_inicio<0){
       pant.c.ind.i_b_inicio+=pant.c.n_x;
       cambia=0;
      }
      else pant.c.ind.i_b_fin-=pant.c.n_x;
     }
     else if(car==MAP_S_MV_TEC_ARRIBA){//i_p_inicio,i_p_fin;
      pant.c.ind.i_p_inicio-=8;
      if(pant.c.ind.i_p_inicio<0){
       pant.c.ind.i_p_inicio+=8;
       cambia=0;
      }
      else pant.c.ind.i_p_fin-=8;
     }
     else if(car==MAP_S_MV_TEC_ABAJO){
      pant.c.ind.i_p_inicio+=8;
      i=pant.c.niv.n_niv-1;
      if(pant.c.ind.i_p_inicio>=pant.c.niv.niv[i].tam){
       pant.c.ind.i_p_inicio-=8;
       cambia=0;
      }
      else pant.c.ind.i_p_fin+=8;
     }
     if(cambia){
      pant.c.actualiza=1;
      pant.c.niv.actualiza=1;
      MAP_S_MV_actualiza_valores_cuadro(&pant);
     }
    }
    else if(MAP_S_MV_caracter_pagina(car)){// retrocede p†gina, avanza p†gina
     // cambia operaci¢n
     if(car==MAP_S_MV_TEC_AVANZA_PAGINA){
      (pant.op.ind)++;
      if(pant.op.ind>=pant.op.n_o){
       (pant.op.ind)--;
       cambia=0;
      }
     }
     else if(car==MAP_S_MV_TEC_RETROCEDE_PAGINA){
      (pant.op.ind)--;
      if(pant.op.ind<0){
       (pant.op.ind)++;
       cambia=0;
      }
     }
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    else if(MAP_S_MV_caracter_inicio_fin(car)){// inicio y fin
     // lista de operaciones ejecutadas
     if(car==MAP_S_MV_TEC_FIN){
      (pant.l.ind)++;
      if(pant.l.ind>=pant.l.cont){
       (pant.l.ind)--;
       cambia=0;
      }
     }
     else if(car==MAP_S_MV_TEC_INICIO){
      (pant.l.ind)--;
      if(pant.l.ind<0){
       (pant.l.ind)++;
       cambia=0;
      }
     }
     if(cambia){
      pant.l.actualiza=1;
     }
    }
    else if(MAP_S_MV_caracter_supr(car)){// supr
     if(MAP_S_MV_quita_numero(&pant)) cambia=0;
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    else if(MAP_S_MV_caracter_insertar(car)){// insert
     // cambia variable
     if(car==MAP_S_MV_TEC_INSERT){
      (pant.c.var.ind)++;
      if(pant.c.var.ind>=pant.lv.n_var){
       pant.c.var.ind=0;
      }
     }
     pant.c.imprime_todo=1;
     pant.c.actualiza=1;
     pant.c.niv.actualiza=1;
     MAP_S_MV_actualiza_valores_cuadro(&pant);
    }
    else if(MAP_S_MV_caracter_numero(car)){// 0-9, -, +, .
     if(MAP_S_MV_caracter_signo(car)){// -, +
      if(MAP_S_MV_agrega_signo(&pant,car)) cambia=0;
     }
     else if(MAP_S_MV_caracter_punto(car)){// .
      if(MAP_S_MV_agrega_punto(&pant,car)) cambia=0;
     }
     else{
      if(MAP_S_MV_agrega_numero(&pant,car)) cambia=0;
     }
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    else if(MAP_S_MV_caracter_entrar(car)){// intro
     // ejecuta operaci¢n
     if(MAP_S_MV_ejecuta_operacion(&pant)){
      cambia=0;
     }
     if(cambia){
      pant.op.actualiza=1;
      pant.l.actualiza=1;
      pant.c.imprime_todo=1;
      pant.c.actualiza=1;
      pant.c.niv.actualiza=1;
      MAP_S_MV_actualiza_valores_cuadro(&pant);
     }
    }
    else if(MAP_S_MV_caracter_espacio(car)){// espacio
     // cambia el n£mero seleccionado del argumento
     if(MAP_S_MV_cambia_indice_de_numero(&pant)) cambia=0;
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    else if(MAP_S_MV_caracter_para_operacion(car)){// q,w,e,r, a,s,d,f
     // selecciona argumentos
     if((car=='q')||(car=='Q')){// primera variable
      if(MAP_S_MV_cambia_variable_arriba(&pant,0)) cambia=0;
     }
     else if((car=='w')||(car=='W')){
      if(MAP_S_MV_cambia_variable_arriba(&pant,1)) cambia=0;
     }
     else if((car=='e')||(car=='E')){
      if(MAP_S_MV_cambia_variable_arriba(&pant,2)) cambia=0;
     }
     else if((car=='r')||(car=='R')){
      if(MAP_S_MV_cambia_variable_arriba(&pant,3)) cambia=0;
     }
     else if((car=='a')||(car=='A')){
      if(MAP_S_MV_cambia_variable_abajo(&pant,0)) cambia=0;
     }
     else if((car=='s')||(car=='S')){
      if(MAP_S_MV_cambia_variable_abajo(&pant,1)) cambia=0;
     }
     else if((car=='d')||(car=='D')){
      if(MAP_S_MV_cambia_variable_abajo(&pant,2)) cambia=0;
     }
     else if((car=='f')||(car=='F')){
      if(MAP_S_MV_cambia_variable_abajo(&pant,3)) cambia=0;
     }
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    MAP_S_MV_imprime(&pant);
    car=MAP_S_MV_lee_caracter();
   }

   return 0;
}


/*€ € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € */






/* Cantidad de bits de las variables */
//#define MAP_S_TDV        64
#define MAP_S_TDV        32
/* Posici¢n de la coma de las variables */
//#define MAP_S_PCV        32
#define MAP_S_PCV         8
/* Separaci¢n, en celdas, de variables */
#define MAP_S_SEP         2

/* Tipo de representaci¢n de datos */
//#define MAP_S_T  MAP_COMPLEMENTO_A_UNO
#define MAP_S_T  MAP_COMPLEMENTO_A_DOS

#define NUMERO_DE_VARIABLES  100


/* FUNCI‡N QUE PRUEBA TODO EL SISTEMA

  Caracter°sticas:
 - El tama§o del formato de operaci¢n es fijo
 - El tama§o del elemento de procesamiento es fijo

  //////////////////////////////////////////////////////////////////////////
  //                 ORDEN GENERAL                                        //
  //////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////
  // Definici¢n en 'C'                                                    //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_DEFINE_VARIABLE dv;
  MAP_S_DATO a,b,v1;
  
  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Sirve para evitar errores en la utilizaci¢n  //
  //de variables.                                                         //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_inicializa(&dv);
  
  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Inicializa la definici¢n de variables        //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_comienzo_define_var(&dv);

  //////////////////////////////////////////////////////////////////////////
  // Definici¢n de variables                                              //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
  MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Finaliza, o comienza la definici¢n de        //
  //variables                                                             //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_crea_elemento_de_procesamiento(
         &dv,2,MAP_S_TDV*MAP_S_SEP*2,MAP_S_SEP,NULL,NULL);

  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Crea un a arreglo de 10 elementos, en la     //
  //memoria asociativa                                                    //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_crea_arreglo_de_ep(&dv,10);

  //////////////////////////////////////////////////////////////////////////
  // Definici¢n adicional de variables                                    //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_define_var_ad_fijo(&dv,&v1,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

  //////////////////////////////////////////////////////////////////////////
  // Devuelve la memoria retenida                                         //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_libera_define_var(&dv);
  
*/
int prueba_sistema_simplificado_03()
{
   int i,j;
   MAP_S_DEFINE_VARIABLE dv,dv2,dv3,dv4,dv5,dv6,dv7,dv8,dv9,
                         dv10,dv11,dv12,dv13,dv14,dv15;
   MAP_S_DATO a, b, c, d,
             a2,b2,c2,d2,
             a3,b3,c3,d3,
             a4,
             a5,
             a6,
             a7,
             a8,
             a9,
             a10,
             a11,
             a12,
             a13,
             a14,
             a15;
   MAP_S_DATO v1,q,*var,*v_aux;
   // Sucesi¢n generada: TODO, MUEV, TODO, MUEV, TODO, ...
   unsigned int cfo_ej[]={
                          MAP_SC_REPITE_TODO,// mÇtodo de repetici¢n
                          MAP_SC_TODO,
                          MAP_SC_MUEV,
                          MAP_SC_FIN// Fin del arreglo
                         };
   int cfn_def[]={
                  4,// cantidad de datos por linea
                  0,0,1,1,
                  0,0,0,0,
                  13,14,15,16,
                  9,10,11,12,
                  5,6,7,8,
                  1,2,3,4,
                  1,1,1,1,
                  1,14,15,16,
                  MAP_SC_N_FIN// Fin del arreglo bidimensional
                 };

   var=calloc(NUMERO_DE_VARIABLES,sizeof(MAP_S_DATO));

   /* Tiene que ir al principio */
   MAP_S_inicializa(&dv);
   MAP_S_inicializa(&dv2);
   MAP_S_inicializa(&dv3);
   MAP_S_inicializa(&dv4);
   MAP_S_inicializa(&dv5);
   MAP_S_inicializa(&dv6);
   MAP_S_inicializa(&dv7);
   MAP_S_inicializa(&dv8);
   MAP_S_inicializa(&dv9);
   MAP_S_inicializa(&dv10);
   MAP_S_inicializa(&dv11);
   MAP_S_inicializa(&dv12);
   MAP_S_inicializa(&dv13);
   MAP_S_inicializa(&dv14);
   MAP_S_inicializa(&dv15);
   /* Comienzo */
   MAP_S_comienzo_define_var(&dv);
   MAP_S_comienzo_define_var(&dv5);
   /* Definici¢n de variables */
   MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   if(var!=NULL)
    for(i=j=0;(i<NUMERO_DE_VARIABLES)&&(j<10);i++,j++)
     MAP_S_define_var_fijo(&dv,&(var[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   if(var!=NULL)
    for(j=0;(i<NUMERO_DE_VARIABLES)&&(j<10);i++,j++)
     MAP_S_define_var_fijo(&dv,&(var[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&c,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   if(var!=NULL)
    for(j=0;(i<NUMERO_DE_VARIABLES)&&(j<10);i++,j++)
     MAP_S_define_var_fijo(&dv,&(var[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&d,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&q,1,MAP_S_PCV,MAP_S_T);
   /* Termina la definici¢n de las variables */
   MAP_S_crea_elemento_de_procesamiento(
          &dv,1024*16,MAP_S_TDV*MAP_S_SEP*2,MAP_S_SEP,cfo_ej,cfn_def);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   MAP_S_crea_arreglo_de_ep(&dv,1);
   /* Crea sub elementos de procesamiento, para variables multidimensionales */
   MAP_S_crea_sub_elemento_de_procesamiento(&dv,&dv2,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv2,&dv3,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv3,&dv4,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv4,&dv5,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv5,&dv6,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv6,&dv7,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv7,&dv8,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv8,&dv9,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv9,&dv10,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv10,&dv11,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv11,&dv12,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv12,&dv13,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv13,&dv14,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv14,&dv15,2);

   MAP_S_define_var_ad_fijo(&dv2,&b2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv3,&c3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   
   MAP_S_define_var_ad_fijo(&dv5,&a5,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv8,&a8,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv10,&a10,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv11,&a11,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv12,&a12,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv13,&a13,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv14,&a14,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv15,&a15,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_MV_muestra_el_contenido_de_4_variables(&a,&a5,&a12,&a15);

   /* Libera la memoria */
   MAP_S_libera_define_var(&dv);
   
   return 0;
}

/**/
int prueba_sistema_simplificado_04()
{
   int i,j;
   MAP_S_DEFINE_VARIABLE dv,dv2,dv3,dv4;
   MAP_S_DATO a, b, c, d,
             a2,b2,c2,d2,
             a3,b3,c3,d3,
             a4,b4,c4,d4;
   MAP_S_DATO v1,q,*var,*v_aux;
   // Sucesi¢n generada: TODO, MUEV, TODO, MUEV, TODO, ...
   unsigned int cfo_ej[]={
                          MAP_SC_REPITE_TODO,// mÇtodo de repetici¢n
                          MAP_SC_TODO,
                          MAP_SC_MUEV,
                          MAP_SC_FIN// Fin del arreglo
                         };
   int cfn_def[]={
                  4,// cantidad de datos por linea
                  1,1,2,1,
                  0,0,0,0,
                  0,0,0,0,
                  5,6,7,8,
                  1,2,3,4,
                  1,2,3,4,
                  1,3,3,4,
                  3,2,4,4,
                  MAP_SC_N_FIN// Fin del arreglo bidimensional
                 };

   var=calloc(NUMERO_DE_VARIABLES,sizeof(MAP_S_DATO));

   /* Tiene que ir al principio */
   MAP_S_inicializa(&dv);
   MAP_S_inicializa(&dv2);
   MAP_S_inicializa(&dv3);
   MAP_S_inicializa(&dv4);
   /* Comienzo */
   MAP_S_comienzo_define_var(&dv);
//   MAP_S_comienzo_define_var(&dv5);
   /* Definici¢n de variables */
   //MAP_S_define_var_fijo(&dv,&a,256,128,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,5,MAP_S_T);
   //MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   if(var!=NULL)
    for(i=j=0;(i<NUMERO_DE_VARIABLES)&&(j<10);i++,j++)
     MAP_S_define_var_fijo(&dv,&(var[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   if(var!=NULL)
    for(j=0;(i<NUMERO_DE_VARIABLES)&&(j<10);i++,j++)
     MAP_S_define_var_fijo(&dv,&(var[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&c,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   if(var!=NULL)
    for(j=0;(i<NUMERO_DE_VARIABLES)&&(j<10);i++,j++)
     MAP_S_define_var_fijo(&dv,&(var[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&d,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&q,1,MAP_S_PCV,MAP_S_T);
   /* Termina la definici¢n de las variables */
   MAP_S_crea_elemento_de_procesamiento(
          &dv,16,MAP_S_TDV*MAP_S_SEP*2,MAP_S_SEP,cfo_ej,cfn_def);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   MAP_S_crea_arreglo_de_ep(&dv,8);
   /* Crea sub elementos de procesamiento, para variables multidimensionales */
   MAP_S_crea_sub_elemento_de_procesamiento(&dv,&dv2,4);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv2,&dv3,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv3,&dv4,2);

   MAP_S_define_var_ad_fijo(&dv2,&a2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv2,&b2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv2,&c2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv2,&d2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

   MAP_S_define_var_ad_fijo(&dv3,&a3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv3,&b3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv3,&c3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv3,&d3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

   MAP_S_define_var_ad_fijo(&dv4,&a4,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv4,&b4,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv4,&c4,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv4,&d4,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
/*
   cprintf("_tipo:%d,%d,%d_",a.d->tipo,d4.d->tipo,MAP_COMPLEMENTO_A_DOS);
   getch();
   exit(31);
*/
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_MV_muestra_el_contenido_de_4_variables(&a,&b,&c,&a2);

   /* Libera la memoria */
   MAP_S_libera_define_var(&dv);
   
   return 0;
}

/**/
int prueba_sistema_simplificado_05()
{
   int i,j;
   MAP_S_DEFINE_VARIABLE dv,dv2,dv3,dv4;
   MAP_S_DATO a, b, c, d,
             a2,b2,c2,d2,
             a3,b3,c3,d3,
             a4,b4,c4,d4;
   MAP_S_DATO v1,q,*var,*v_aux;
   // Sucesi¢n generada: TODO, MUEV, TODO, MUEV, TODO, ...
   unsigned int cfo_ej[]={
                          MAP_SC_REPITE_TODO,// mÇtodo de repetici¢n
                          MAP_SC_TODO,
                          MAP_SC_MUEV,
                          MAP_SC_FIN// Fin del arreglo
                         };
   int cfn_def[]={
                  4,// cantidad de datos por linea
                  1,1,2,1,
                  0,0,0,0,
                  0,0,0,0,
                  5,6,7,8,
                  1,2,3,4,
                  1,2,3,4,
                  1,3,3,4,
                  3,2,4,4,
                  MAP_SC_N_FIN// Fin del arreglo bidimensional
                 };

   var=calloc(NUMERO_DE_VARIABLES,sizeof(MAP_S_DATO));

   /* Tiene que ir al principio */
   MAP_S_inicializa(&dv);
   MAP_S_inicializa(&dv2);
   MAP_S_inicializa(&dv3);
   MAP_S_inicializa(&dv4);
   /* Comienzo */
   MAP_S_comienzo_define_var(&dv);
   /* Definici¢n de variables */
   //MAP_S_define_var_fijo(&dv,&a,256,128,MAP_S_T);
   //MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,5,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   if(var!=NULL)
    for(i=j=0;(i<NUMERO_DE_VARIABLES)&&(j<10);i++,j++)
     MAP_S_define_var_fijo(&dv,&(var[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   if(var!=NULL)
    for(j=0;(i<NUMERO_DE_VARIABLES)&&(j<10);i++,j++)
     MAP_S_define_var_fijo(&dv,&(var[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&c,1,0,MAP_S_T);
   if(var!=NULL)
    for(j=0;(i<NUMERO_DE_VARIABLES)&&(j<10);i++,j++)
     MAP_S_define_var_fijo(&dv,&(var[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&d,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&q,1,MAP_S_PCV,MAP_S_T);
   /* Termina la definici¢n de las variables */
   MAP_S_crea_elemento_de_procesamiento(
          &dv,16,MAP_S_TDV*MAP_S_SEP*2,MAP_S_SEP,cfo_ej,cfn_def);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   MAP_S_crea_arreglo_de_ep(&dv,8);
   /* Crea sub elementos de procesamiento, para variables multidimensionales */
   MAP_S_crea_sub_elemento_de_procesamiento(&dv,&dv2,4);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv2,&dv3,2);
   MAP_S_crea_sub_elemento_de_procesamiento(&dv3,&dv4,2);

   MAP_S_define_var_ad_fijo(&dv2,&a2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv2,&b2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv2,&c2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv2,&d2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

   MAP_S_define_var_ad_fijo(&dv3,&a3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv3,&b3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv3,&c3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv3,&d3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

   MAP_S_define_var_ad_fijo(&dv4,&a4,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv4,&b4,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv4,&c4,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_ad_fijo(&dv4,&d4,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_MV_muestra_el_contenido_de_4_variables(&a,&b,&c,&a2);

   /* Libera la memoria */
   MAP_S_libera_define_var(&dv);
   
   return 0;
}

int main(int *argc, char **argv)
{
   int i,j;
   char let,cad[256];
   long double a,b;
   unsigned int sp_dato,sp_dir;
   MAP *map;
   MAP_FORMATO_DE_DATO *fd[MAXIMA_CANTIDAD_DE_DATOS];
   INSTRUCCION_MAP _instr={
                           0,0,0,0,0,0,//instrucci¢n
                           NULL,
                           0,
                           NULL
                          };
   MAP_ELEMENTO_DE_PROCESAMIENTO ep;
   int elemento_1,elemento_2,elemento_3;
   int tam_de_ep,tam_bit;
   int dto,dir;
   int primer_uno,m,aux1,aux2;
   int pos;

   //ASIGNA
   // Crea una memoria de 1000k celdas
   if( inicializa_MAP( 1<<20)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   MAP_inicializa_tabla();
   
   // tama§o del elemento de procesamiento
   tam_de_ep=128;
   tam_bit=32;

   inicializa_datos(fd);

   MAP_configura_dato_b(fd[0],0x10,(CANTIDAD_DE_BITS_MAP*4)|0x4,0);
   MAP_configura_dato_b(fd[1],0x10,(CANTIDAD_DE_BITS_MAP*/*5*/9)|0x6,0);
   MAP_configura_dato_b(fd[2],0x0, (CANTIDAD_DE_BITS_MAP*1)|0x5,0);
   MAP_configura_dato_b(fd[3],0xf0,0x2,0);
   MAP_configura_dato_b(fd[4],0xf0,0x3,0);

   //--------- SIN - DISTRIBUCI‡N COMPLEJA --------------
   inicializa_dc_MAP(&ep,tam_de_ep);

   i=calcula_palabra_dc_MAP(&ep);

   clrscr();
   printf  (" DATOS DE MEMORIA:");
   printf("\n ----------------\n");
   printf("\n Cantidad de bits por celda: %d",CANTIDAD_DE_BITS_MAP);
   printf("\n Memoria disponible: %d",map_g.tam);
   getch();
   // Crea un bloque de 3 palabras
   map=asignar_MAP(3,i);
   if(map==NULL) {
    fprintf(stderr,"\nNo hay suficiente memoria asociativa");
    exit(1);
   }
//    sprintf(cad,"bits de celdas (i=2,q=%d)",j);
//    imprime_cadena(cad);


   //--------------- PRUEBA FUNCIONES ------------------
   //prueba_sistema_simplificado_04();
   prueba_sistema_simplificado_05();

   exit(0);
   
   aux1=0xe;
   aux2=0x1;
   primer_uno=MAP_primer_uno_de_dato(aux1);
   m=MAP_calcula_seleccion_por_patron_int(
          aux1,aux2,MASCARA_DATOS_CELDA_MAP+1,primer_uno);
   clrscr();
   printf("dto:%d, dir:%d,....... m:%d",aux1,aux2,m);
   imprime_int(m,1,3);
   getch();
//   exit(0);

///////////
////////////
//////////////
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-1011.222);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-201.51222);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-6201.615);

   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

/*****************************/

   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_mueve_si_q_es_uno ");
   // MAPLUSE_mueve_si_q_es_uno(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // dato a mover
   //     MAP_FORMATO_DE_DATO *b,  // dato a escribir
   //     MAP_FORMATO_DE_DATO *q,  // dato que condiciona el proceso
   //     MAP_FORMATO_DE_DATO *x1, // auxiliar 1
   //     MAP_FORMATO_DE_DATO *x2)
   i=MAPLUSE_mueve_si_q_es_uno(map,0,0,fd[0],fd[1],fd[2],fd[3],fd[4]);
   imprime_cadena(" Fin de MAPLUSE_mueve_si_q_es_uno");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

