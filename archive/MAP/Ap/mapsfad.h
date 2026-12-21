/*****************************************************************************

        FUNCIONES ADICIONALES PARA LA SIMPLIFICACI‡N DE "mapfap"

Autor: Diego Gerardo Larrosa
Fecha:  05-10-06
*****************************************************************************/
#ifndef   __MAPSFAD_H__
#define   __MAPSFAD_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "map/ap/mapsfap.h"

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia el °ndice de varios niveles de una variable
*/
int MAP_S_cambia_indice_multidimensional_de_var(int nivel,
                                                MAP_S_DATO *d,
                                                int indice);
/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia el °ndice de varios niveles de una variable
*/
int MAP_S_cambia_indice_multidimensional_de_var64(int nivel,
                                                MAP_S_DATO *d,
                                                long long int indice);
/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Define una variable dentro de otra
*/
int MAP_S_define_sub_var(MAP_S_DATO *var, MAP_S_DATO *sub_var, int tam, int pos);


// ---------------------------------------------------------- //
//              Funciones £tiles                              //
// ---------------------------------------------------------- //

//  FUNCIONE PARA EL MANEJO MULTIDIMENSIONAL POR 'EP'

MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_obtiene_ep(MAP_S_DATO *d);// devuelve el ep de la variable
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_obtiene_ep_sup(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep);// devuelve el EP superior
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_obtiene_ep_pri(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep);// devuelve el EP principal

int MAP_S_cambia_dc_ci(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                       int control);// configuraci¢n de control de °ndice (MAP_S_SCI_E,MAP_S_SCI_V)
int MAP_S_cambia_dc_fs(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
                       int dc_sel);// configuraci¢n de forma de selecci¢n (MAP_SEL_DC,MAP_NO_SEL_DC)

int MAP_S_cambia_dc_fi(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
                       int i_sel);// configuraci¢n de °ndice para el EP
int MAP_S_cambia_dc_iv(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, MAP_S_DATO *d, int i_sel);// cambia el °ndice de la variable por EP
int MAP_S_cambia_dc_imv_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, MAP_S_DATO *d, int i_sel);// cambia °ndice multidimensional de variable por EP
int MAP_S_cambia_dc_imv(MAP_S_DATO *d, int i_sel);// cambia °ndice multidimensional de variable por EP

//   OPERACIONES CON LAS EP
int MAP_S_obtiene_ep_cp(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep);// devuelve la cantidad de palabras  
int MAP_S_obtiene_ep_cse(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep);// devuelve la cantidad de sub-elementos


/* Funci¢n principal para la creaci¢n de EP */
int MAP_S_crea_EP(MAP_S_DEFINE_VARIABLE *dv, 
                  int arreglo,   // cantidad de palabras del bloque 
                  int n_ep,      // cantidad de EP b·sicas
                  int tam,       // tamaÒo de las EP
                  int separacion,// separaciÛn, el mÌnimo es 2
                  unsigned int *cfo,
                  int *cfn);

/* Funci¢n para la creaci¢n de sub EP */
int MAP_S_crea_sub_EP(MAP_S_DEFINE_VARIABLE *dv, MAP_S_DEFINE_VARIABLE *dv2, int n);

/* Declara una variable adicional en coma fija, por defecto en complemento a dos */
int MAP_S_declara_fijo(MAP_S_DEFINE_VARIABLE *dv,MAP_S_DATO *d, int tam, int coma);

/* Declara una variable adicional en coma flotante */
int MAP_S_declara_flotante(MAP_S_DEFINE_VARIABLE *dv,MAP_S_DATO *d, int mant, int exp);


#ifdef __cplusplus
}
#endif

#endif
