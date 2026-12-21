/*****************************************************************************

        FUNCIONES ADICIONALES PARA LA SIMPLIFICACIàN DE "mapfap"

Autor: Diego Gerardo Larrosa
Fecha:  05-10-06
*****************************************************************************/

#include "map/ap/mapsfad.h"

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Cambia el ¡ndice de varios niveles de una variable
*/
int MAP_S_cambia_indice_multidimensional_de_var(int nivel,
                                                MAP_S_DATO *d,
                                                int indice)
{
   int i,ind;
   unsigned int m;// m scara
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   if(d->ep==NULL) return 1;
   if(nivel>d->ep->nivel) return 1;
   ind=indice;
   ep=d->ep;

   while((nivel<=ep->nivel)&&(ep!=NULL)){
    m=ep->n_2-1;
    i=ep->nivel-1;
    if(i<=0) return 1;
    d->a_i_sel[i]=ind&m;// cambia el ¡ndice
    ind>>=ep->n_2_desp;
    ep=ep->ep_sup;
   }

   return 0;
}

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Cambia el ¡ndice de varios niveles de una variable
*/
int MAP_S_cambia_indice_multidimensional_de_var64(int nivel,
                                                MAP_S_DATO *d,
                                                long long int indice)
{
   int i;
   long long int ind;
   unsigned long long int m;// m scara
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   if(d->ep==NULL) return 1;
   if(nivel>d->ep->nivel) return 1;
   ind=indice;
   ep=d->ep;

   while((nivel<=ep->nivel)&&(ep!=NULL)){
    m=ep->n_2-1LL;
    i=ep->nivel-1;
    if(i<=0) return 1;
    if(i==d->pos_ind_extra[0]) d->ind_extra[0]=ind&m;
    else                       d->a_i_sel[i]=ind&m;// cambia el ¡ndice
    ind>>=ep->n_2_desp;
    ep=ep->ep_sup;
   }

   return 0;
}

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Define una variable dentro de otra
*/
int MAP_S_define_sub_var(MAP_S_DATO *var, MAP_S_DATO *sub_var, int tam, int pos)
{
   unsigned int dto,primer_uno,dato_patron;
   int tam_2;
   
   *sub_var=*var;
   sub_var->d=(MAP_FORMATO_DE_DATO *)calloc(1,sizeof(MAP_FORMATO_DE_DATO));
   if(sub_var->d==NULL) return 1;

   tam_2=MAP_S_calcula_valor_minimo_potencia_de_dos(tam);
   primer_uno=MAPU_primer_uno_de_dato(var->d->dato_patron);
   dato_patron=(tam_2-1)*primer_uno;
   MAP_S_crea_sub_formato_de_dato(var->d,sub_var->d,dato_patron,tam,pos);

   return 0;
}

// ---------------------------------------------------------- //
//              Funciones £tiles                              //
// ---------------------------------------------------------- //

/*  FUNCIONE PARA EL MANEJO MULTIDIMENSIONAL POR 'EP'

MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_obtiene_ep(MAP_S_DATO *d);// devuelve el el de la variable
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_obtiene_ep_sup(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep);// devuelve el EP superior
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_obtiene_ep_pri(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep);// devuelve el EP principal

int MAP_S_cambia_dc_ci(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                       int control);// configuración de control de índice (MAP_S_SCI_E,MAP_S_SCI_V)
int MAP_S_cambia_dc_fs(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
                       int dc_sel);// configuración de forma de selección (MAP_SEL_DC,MAP_NO_SEL_DC)

int MAP_S_cambia_dc_fi(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
                       int i_sel);// configuración de índice para el EP
int MAP_S_cambia_dc_iv(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, MAP_S_DATO *d, int i_sel);// cambia el índice de la variable por EP
int MAP_S_cambia_dc_imv_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, MAP_S_DATO *d, int i_sel);// cambia índice multidimensional de variable por EP
int MAP_S_cambia_dc_imv(MAP_S_DATO *d, int i_sel);// cambia índice multidimensional de variable por EP

   OPERACIONES CON LAS EP
int MAP_S_obtiene_ep_cp(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep);// devuelve la cantidad de palabras  
int MAP_S_obtiene_ep_cse(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep);// devuelve la cantidad de sub-elementos

*/
   
/* Obtiene el EP de una variable */
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_obtiene_ep(MAP_S_DATO *d)
{
   return d->ep;
}

/* Obtiene el EP superior */
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_obtiene_ep_sup(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep)
{
   return ep->ep_sup;
}
/* Obtiene el EP principal */
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_obtiene_ep_pri(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *aux,*aux2;
   
   aux=ep;
   while(aux->ep_sup!=NULL){
    aux2=aux->ep_sup;
    aux=aux2;   
   };
   
   return aux;
}

/* Obtiene la cantidad de palabras de la estructura MAP */
int MAP_S_obtiene_ep_cp(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_pri;
   
   ep_pri=MAP_S_obtiene_ep_pri(ep);
   
   return ep_pri->map->bloque;
}   

/* Obtiene la cantidad de sub-elementos de un EP */
int MAP_S_obtiene_ep_cse(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep)
{
   if(ep->n_2) return ep->n_2;
   else        return 1;
}


/* Busca el nivel del EP */
int MAP_S_busca_dc_nivel(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep)
{
   return ep->nivel;
}

/* Cambia ¡ndice de variable, por EP */
int MAP_S_cambia_dc_iv(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, MAP_S_DATO *d, int i_sel)
{
   MAP_S_cambia_indice_de_variable(ep->nivel,d,i_sel);
}

/* Cambia ¡ndice multidimensional de variable, por EP */
int MAP_S_cambia_dc_imv_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, MAP_S_DATO *d, int i_sel)
{   
   MAP_S_cambia_indice_multidimensional_de_var(ep->nivel,d,i_sel);
}

/* Cambia ¡ndice multidimensional de variable, por EP */
int MAP_S_cambia_dc_imv(MAP_S_DATO *d, int i_sel)
{   
   MAP_S_cambia_indice_multidimensional_de_var(1,d,i_sel);
}

// ---------------------------------------------------------- //
// ---------------------------------------------------------- //


/* Funci¢n principal para la creaci¢n de EP */
int MAP_S_crea_EP(MAP_S_DEFINE_VARIABLE *dv, 
                  int arreglo,   // cantidad de palabras del bloque 
                  int n_ep,      // cantidad de EP b sicas
                  int tam,       // tama¤o de las EP
                  int separacion,// separaci¢n, el m¡nimo es 2
                  unsigned int *cfo,
                  int *cfn)
{          
   int i;
        
   /* Termina la definici¢n de las variables */
   i=MAP_S_crea_elemento_de_procesamiento(dv,n_ep,tam*separacion*2,separacion,cfo,cfn);
   /* Crea un a arreglo de n elementos, en la memoria asociativa */
   i|=MAP_S_crea_arreglo_de_ep(dv,arreglo);  

   return i;
}

/* Funci¢n para la creaci¢n de sub EP */
int MAP_S_crea_sub_EP(MAP_S_DEFINE_VARIABLE *dv, MAP_S_DEFINE_VARIABLE *dv2, int n)
{
   return MAP_S_crea_sub_elemento_de_procesamiento(dv,dv2,n);      
}

/* Declara una variable adicional en coma fija, por defecto en complemento a dos */
int MAP_S_declara_fijo(MAP_S_DEFINE_VARIABLE *dv,MAP_S_DATO *d, int tam, int coma)
{
   return MAP_S_define_var_ad_fijo(dv,d,tam,coma,MAP_COMPLEMENTO_A_DOS);
}


/* Declara una variable adicional en coma flotante*/
int MAP_S_declara_flotante(MAP_S_DEFINE_VARIABLE *dv,MAP_S_DATO *d, int mant, int exp)
{
   return MAP_S_define_var_ad_flot(dv,d,mant,exp);
}


