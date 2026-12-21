/*
  FUNCIONES PARA VISUALIZAR EL CONTENIDO DE LAS VARIABLES
  COMPATIFLE CON C++

  Autor: Diego Gerardo Larrosa
  Fecha: 03-01-2008
*/

#ifndef   __F_MVCPP_H__
#define   __F_MVCPP_H__

#include "map/laux/f_mvcpp.h"
/* librer¡a b sica */
#include "map/map_s.h"



#ifdef __cplusplus
extern "C" {
#endif


struct MATRIZ_DE_VALORES_DE_VARIABLE_VALOR{
   char cad[8];   
};

struct MATRIZ_DE_VALORES_DE_VARIABLE_LINEA{
   struct MATRIZ_DE_VALORES_DE_VARIABLE_VALOR *v;// cantidad de valores=max_elementos
};

struct MATRIZ_DE_VALORES_DE_VARIABLE{
   int ini_palabras,ini_elementos,
       max_palabras,max_elementos;
   struct MATRIZ_DE_VALORES_DE_VARIABLE_LINEA *l;// cantidad de líneas=max_palabras 
};


/* */
struct MATRIZ_DE_VALORES_DE_VARIABLE *crea_matriz_de_valores_de_variable(
                                       int max_palabras, int max_elementos);

/* Guarda en cad un número de 5 cifras, cad[8] */
int guarda_numero_de_5_cifras(double num, char *cad);



/* Imprime una variable multidimensional

Muestra hasta 16 elementos 

 Variable multidimensional, 4 palabras de 2 x 4 elementos
0p        1     2     3     4     5     6     7
125.3 052.5 111.9 001.5 440.7 000.2 020.0 200.0
725.3 052.7 021.5 901.5 580.0 110.0 770.6 550.0
135.3 982.0 001.0 081.0 60108 560.0 9260~ 220.0
025.3 152.0 371.0 101.1 780.6 941.1 -10.1 3060~
                           
- M xima cantidad de palabras: 4, y 16 elementos
 
 Impresi¢n de n£meros
- de 999.9 a -99.9  (ddd.d) o (-dd.d)
- de 1000.0 a 99999  (ddddd)
- mayor a 100000  (dddd~)
- de -100 a -9999  (-dddd)
- menor de -10000  (-ddd~)

*/
int MAP_S_imprime_s_dato(MAP_S_DATO *d);

#ifdef __cplusplus
}
#endif

#endif
