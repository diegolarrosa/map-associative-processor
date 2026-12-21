/*
  VISUALIZA EL ORDEN DE LAS VARIABLES


  Autor: Diego Gerardo Larrosa
  Fecha: 31-12-2004
  Fecha: 08-02-2007
*/

#ifndef   __F_IMPOV_H__
#define   __F_IMPOV_H__

#include "map/map2.h"


#define POSICION_INICIAL_DE_X  4
#define POSICION_INICIAL_DE_Y 10

/* Imprime en modo texto */
int imprime_caracter_de_formato_de_operacion(unsigned int i,
                                             char car,
                                             int x_ad1,
                                             int x_ad2);

/* Funci¢n copiada para imprimir */
int _MAP_S_compara_formato_de_dato_con_la_pila(
           MAP_S_FORMATO_DE_OPERACION *msfo,// contiene la pila de datos
           unsigned int dto,// dato
           unsigned int dir,
           int tam);        // tama¤o del dato

/* Visualiza formato de operaci¢n */
int MAP_S_visualiza_formato_de_operacion_escala(
           MAP_S_FORMATO_DE_OPERACION *msfo,// formato de operaci¢n
           int primer_uno,                  // primer uno de los datos
           int tam_op,                      // tama¤o de la operaci¢n
           unsigned int dir,                // direcci¢n del formato
           unsigned int dir_comp,           // direcci¢n del formato escalado
           int x_ad1,                       // posici¢n x adicional 1
           int x_ad2,                       // posici¢n x adicional 2
           int tam_dato,                    // tama¤o de dato de comparaci¢n
           unsigned int dto,                // dato de comparaci¢n
           int i_desp);

/**/
int imprime_orden_de_variables_escala2(
                         MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,int inicio);

/**/
int imprime_orden_de_variables_escala(MAP_S_DEFINE_VARIABLE *dv);





/*                      IMPRIME PILAS                      */







#define IMPRIME_POS_X 2
#define IMPRIME_POS_Y 4

#define IMPRIME_CANTIDAD_DE_CARACTERES 16

/**/
int imprime_pila_de_s_dato(struct MAP_PILA_DE_S_DATO *p);

/**/
int imprime_pila_de_formato_de_dato(MAP_S_FORMATO_DE_OPERACION *p);

/**/
int imprime_pila_de_formato_de_operacion(struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p);

int imprime_cadena(const char *cad);

int imprime_int(int dato, int x, int y);

/**/
int prueba_pilas();

#endif
