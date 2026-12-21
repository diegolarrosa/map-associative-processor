/*****************************************************************************

        FUNCIONES PARA LA SIMPLIFICACIàN DE "mapfap"

  Autor: Diego Gerardo Larrosa
  Fecha: 28-06-08
*****************************************************************************/

#include <stdio.h>
/* configuraci¢n hardware */
#include "map/conf/cmap.h"
/* librería básica */
#include "map/map_s.h"

#include "map/laux/f_mvcpp.h"



/**************************************************************
                     SIMULACIàN RµPIDA
***************************************************************/

/* Sirve para utilizar el formato flotante est ndard,
por ejemplo el de double de 64 bits escrito solamente en la mantisa
*/
#ifndef MAP_SR_FLOTANTE_DE_UN_ELEMENTO
 #define MAP_SR_FLOTANTE_DE_UN_ELEMENTO    1//el n£mero flotante utiliza solo la mantisa
#endif

unsigned long long int MAP_SR_lee_64_serie(MAP *map,
                                           unsigned int indice,
                                           unsigned int spc_dir,
                                           MAP_FORMATO_DE_DATO *a)
{
   int i,tam,q;
   unsigned long long int pe=0;

   tam=a->tam;
   for(i=0;(i<tam)&&(i<64);i++){//parte entera
    q=MAP_lee_un_bit_en_serie(map,indice,spc_dir,a,i);
    if(q) pe|=1LL<<i;   //escribe uno
   }

   return pe;
}

unsigned int MAP_SR_lee_32_serie(MAP *map,
                                 unsigned int indice,
                                 unsigned int spc_dir,
                                 MAP_FORMATO_DE_DATO *a)
{
   int i,tam,q;
   unsigned int pe=0;

   tam=a->tam;
   for(i=0;(i<tam)&&(i<32);i++){//parte entera
    q=MAP_lee_un_bit_en_serie(map,indice,spc_dir,a,i);
    if(q) pe|=1<<i;   //escribe uno
   }

   return pe;
}

double MAP_SR_transforma_a_flotante64(unsigned long long int n64,
                                      int tam,
                                      unsigned int n32,
                                      int tam_e)
{
   double numero;
   long long int _n64=(long long int)n64;
   int _n32=(int)n32;
   
   if(tam<64){
    if(n64&(1LL<<(tam-1))){//negativo
     _n64=-1;
     _n64&=~((1LL<<tam)-1);
     _n64|=n64;
    }
   }   
   if(tam_e<32){
    if(n32&(1<<(tam_e-1))){//negativo
     _n32=-1;
     _n32&=~((1<<tam_e)-1);
     _n32|=n32;
    }
   }   
   MAP_convierte_exponente_y_mantisa_en_flotante_d((double)_n32,(double)_n64,&numero);

   return numero;
}

float MAP_SR_transforma_a_flotante32(unsigned int n32,
                                     int tam,
                                     unsigned int e32,
                                     int tam_e)
{
   double numero;
   int _n32=(int)n32;
   int _e32=(int)e32;
   
   if(tam<32){
    if(n32&(1<<(tam-1))){//negativo
     _n32=-1;
     _n32&=~((1<<tam)-1);
     _n32|=n32;
    }
   }   
   if(tam_e<32){
    if(e32&(1<<(tam_e-1))){//negativo
     _e32=-1;
     _e32&=~((1<<tam_e)-1);
     _e32|=e32;
    }
   }
   MAP_convierte_exponente_y_mantisa_en_flotante_d((double)_e32,(double)_n32,&numero);

   return (float)numero;
}


int MAP_SR_escribe_64_serie(MAP *map,
                            unsigned int indice,
                            unsigned int spc_dir,
                            MAP_FORMATO_DE_DATO *a,
                            unsigned long long int n64)
{
   int i,tam,q;

   tam=a->tam;
   for(i=0;(i<tam)&&(i<64);i++){
    if(n64&(1LL<<i)) q=1;
    else             q=0;
    MAP_escribe_un_bit_en_serie(map,indice,spc_dir,a,i,q);
   }

   return 0;
}

int MAP_SR_escribe_32_serie(MAP *map,
                            unsigned int indice,
                            unsigned int spc_dir,
                            MAP_FORMATO_DE_DATO *a,
                            unsigned n32)
{
   int i,tam,q;

   tam=a->tam;
   for(i=0;(i<tam)&&(i<32);i++){
    if(n32&(1<<i)) q=1;
    else           q=0;
    MAP_escribe_un_bit_en_serie(map,indice,spc_dir,a,i,q);
   }

   return 0;
}

int MAP_SR_transforma_de_flotante64(double numero,
                                    unsigned long long int *n64,
                                    int tam,
                                    unsigned int *n32,
                                    int tam_e)
{
   double e,m;
   long double lm;
   long long int _n64;
   int _e32;

   MAP_convierte_flotante_d_en_exponente_y_mantisa_cc(numero,&e,&m,tam);
   lm=m;
   _n64=(long long int)lm;
   _e32=(int)e;
   *n64=(unsigned long long int)_n64;
   *n32=(unsigned int)_e32;

   return 0;
}

int MAP_SR_transforma_de_flotante32(double numero,
                                    unsigned int *n32,
                                    int tam,
                                    unsigned int *e32,
                                    int tam_e)
{
   double e,m;
   int _n32,_e32;

   MAP_convierte_flotante_d_en_exponente_y_mantisa_cc(numero,&e,&m,tam);
   _n32=(int)m;
   _e32=(int)e;
   *n32=(unsigned int)_n32;
   *e32=(unsigned int)_e32;

   return 0;
}


/**/
double MAP_SR_lee_flot64_serie(MAP *map,
             unsigned int indice,     // ¡ndice de la palabra
             unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *am,
             MAP_FORMATO_DE_DATO *ae)
{
   int tam;
   unsigned long long int n64;// mantisa
   unsigned int n32;// exponente
   union{
         double                 d;// flotante
         unsigned long long int i;// entero
        } r;
   union{
         float        d;// flotante
         unsigned int i;// entero
        } rf;
   double aux;

   tam=am->tam;
   //lee n£mero
#if MAP_SR_FLOTANTE_DE_UN_ELEMENTO == 1
   if(tam>=32) n64=MAP_SR_lee_64_serie(map,indice,spc_dir,am);
   else{
    n64=MAP_SR_lee_64_serie(map,indice,spc_dir,am);
    n32=MAP_SR_lee_32_serie(map,indice,spc_dir,ae);
   }
#else
   n64=MAP_SR_lee_64_serie(map,indice,spc_dir,am);
   n32=MAP_SR_lee_32_serie(map,indice,spc_dir,ae);
#endif

   //transforma a flotante
#if MAP_SR_FLOTANTE_DE_UN_ELEMENTO == 1
   if(tam==64){//algoritmo r pido para double
    r.i=n64;
    return r.d;
   }else if(tam==32){//algoritmo r pido para float
    rf.i=n64;
    aux=rf.d;
    return aux;
   }else{
    r.d=MAP_SR_transforma_a_flotante64(n64,tam,n32,ae->tam);
    return r.d;
   }
#else
    r.d=MAP_SR_transforma_a_flotante64(n64,tam,n32,ae->tam);
    return r.d;
#endif

}

/**/
float MAP_SR_lee_flot32_serie(MAP *map,
             unsigned int indice,     // ¡ndice de la palabra
             unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *am,
             MAP_FORMATO_DE_DATO *ae)
{
   int tam;
   unsigned int n32,e32;// mantisa y exponente
   union{
         float        d;// flotante
         unsigned int i;// entero
        } rf;
   double aux;

   tam=am->tam;
   //lee n£mero
#if MAP_SR_FLOTANTE_DE_UN_ELEMENTO == 1
   if(tam==32) n32=MAP_SR_lee_32_serie(map,indice,spc_dir,am);
   else{
    n32=MAP_SR_lee_32_serie(map,indice,spc_dir,am);
    e32=MAP_SR_lee_32_serie(map,indice,spc_dir,ae);
   }
#else
   n32=MAP_SR_lee_32_serie(map,indice,spc_dir,am);
   e32=MAP_SR_lee_32_serie(map,indice,spc_dir,ae);
#endif

   //transforma a flotante
#if MAP_SR_FLOTANTE_DE_UN_ELEMENTO == 1
   if(tam==32){//algoritmo r pido para float
    rf.i=n32;
    return rf.d;
   }else{
    rf.d=MAP_SR_transforma_a_flotante32(n32,tam,e32,ae->tam);
    return rf.d;
   }
#else
    rf.d=MAP_SR_transforma_a_flotante32(n32,tam,e32,ae->tam);
    return rf.d;
#endif

}

/**/
double MAP_SR_lee_fijo64_serie(MAP *map,
             unsigned int indice,     // ¡ndice de la palabra
             unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *a)
{
   double d;

   d=MAP_lee_flotante128_en_serie(map,indice,spc_dir,a);

   return d;
}

/**/
float MAP_SR_lee_fijo32_serie(MAP *map,
             unsigned int indice,     // ¡ndice de la palabra
             unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *a)
{
   float f;

   f=MAP_lee_flotante128_en_serie(map,indice,spc_dir,a);

   return f;
}

/**/
int MAP_SR_escribe_flot64_serie(MAP *map,
             unsigned int indice,     // ¡ndice de la palabra
             unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *am,
             MAP_FORMATO_DE_DATO *ae,
             double numero)
{
   int tam;
   unsigned long long int n64;// mantisa
   unsigned int n32;// exponente
   union{
         double                 d;// flotante
         unsigned long long int i;// entero
        } r;
   union{
         float        d;// flotante
         unsigned int i;// entero
        } rf;

   tam=am->tam;

#if MAP_SR_FLOTANTE_DE_UN_ELEMENTO == 1
   if(tam==64){
    r.d=numero;
    n64=r.i;
   }else if(tam==32){
    rf.d=numero;
    n64=rf.i;
   }else{
    MAP_SR_transforma_de_flotante64(numero,&n64,tam,&n32,ae->tam);
   }
#else
   MAP_SR_transforma_de_flotante64(numero,&n64,tam,&n32,ae->tam);
#endif
   
   //escribe
#if MAP_SR_FLOTANTE_DE_UN_ELEMENTO == 1
   if(tam>=32) MAP_SR_escribe_64_serie(map,indice,spc_dir,am,n64);
   else{
    MAP_SR_escribe_64_serie(map,indice,spc_dir,am,n64);
    MAP_SR_escribe_32_serie(map,indice,spc_dir,ae,n32);
   }
#else
   MAP_SR_escribe_64_serie(map,indice,spc_dir,am,n64);
   MAP_SR_escribe_32_serie(map,indice,spc_dir,ae,n32);
#endif

   return 0;
}

/**/
int MAP_SR_escribe_flot32_serie(MAP *map,
             unsigned int indice,     // ¡ndice de la palabra
             unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *am,
             MAP_FORMATO_DE_DATO *ae,
             float numero)
{
   int tam;
   unsigned int n32,e32;// mantisa y exponente
   union{
         float        d;// flotante
         unsigned int i;// entero
        } rf;

   tam=am->tam;

#if MAP_SR_FLOTANTE_DE_UN_ELEMENTO == 1
   if(tam==32){
    rf.d=numero;
    n32=rf.i;
   }else{
    MAP_SR_transforma_de_flotante32(numero,&n32,tam,&e32,ae->tam);
   }
#else
   MAP_SR_transforma_de_flotante32(numero,&n32,tam,&e32,ae->tam);
#endif
   
   //escribe
#if MAP_SR_FLOTANTE_DE_UN_ELEMENTO == 1
   if(tam==32) MAP_SR_escribe_32_serie(map,indice,spc_dir,am,n32);
   else{
    MAP_SR_escribe_32_serie(map,indice,spc_dir,am,n32);
    MAP_SR_escribe_32_serie(map,indice,spc_dir,ae,e32);
   }
#else
   MAP_SR_escribe_32_serie(map,indice,spc_dir,am,n32);
   MAP_SR_escribe_32_serie(map,indice,spc_dir,ae,e32);
#endif

   return 0;
}

/**/
int MAP_SR_escribe_fijo64_serie(MAP *map,
             unsigned int indice,     // ¡ndice de la palabra
             unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *a,
             double numero)
{
   MAP_asigna_flotante128_en_serie(map,indice,spc_dir,a,numero);

   return 0;
}

/**/
int MAP_SR_escribe_fijo32_serie(MAP *map,
             unsigned int indice,     // ¡ndice de la palabra
             unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *a,
             double numero)
{
   MAP_asigna_flotante128_en_serie(map,indice,spc_dir,a,numero);

   return 0;
}




#ifdef MAP_S_SR_SUMA_Y_RESTA// suma y resta definida sin SR

int MAP_S_suma_o_resta_flotante(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r,
                                int seleccion_de_proceso)
{
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   
   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

/*****************************************************/

   MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
   if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
   } else{// Punto fijo
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
   }
   if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
   } else{// Punto fijo
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
   }
   
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
      if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
      else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
     } else{// Punto fijo
      if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
      else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
     }
     if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
      if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
      else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
     } else{// Punto fijo
      if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
      else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
     }
     if(seleccion_de_proceso==MAP_S_SELECCIONA_RESTA_FLOTANTE){
      if(tam_m==64) aux_r=aux_a-aux_b;
      else          auxf_r=auxf_a-auxf_b;
     }else{
      if(tam_m==64) aux_r=aux_a+aux_b;
      else          auxf_r=auxf_a+auxf_b;
     }
     if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
     else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
    }
   }   

   return 0;
}

/**/
int MAP_S_suma_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                 MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;

   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
       else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
      } else{// Punto fijo
       if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
       else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
      }

      if(tam_m==64) aux_r=aux_a+aux_b;
      else          auxf_r=auxf_a+auxf_b;

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_suma_o_resta_flotante(n_ep,a,b,r,MAP_S_SELECCIONA_SUMA_FLOTANTE);
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/**/
int MAP_S_suma(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_suma_n(a->ep,a,b,r);
}


/**/
int MAP_S_resta_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;

   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
       else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
      } else{// Punto fijo
       if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
       else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
      }

      if(tam_m==64) aux_r=aux_a-aux_b;
      else          auxf_r=auxf_a-auxf_b;

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------     
    MAP_S_suma_o_resta_flotante(n_ep,a,b,r,MAP_S_SELECCIONA_RESTA_FLOTANTE);
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/**/
int MAP_S_resta(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_resta_n(a->ep,a,b,r);
}
#endif


       

#ifdef MAP_S_SR_MULTIPLICACION// multiplicacion definida sin SR

int MAP_S_multiplicacion_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                           MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
       else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
      } else{// Punto fijo
       if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
       else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
      }

      if(tam_m==64) aux_r=aux_a*aux_b;
      else          auxf_r=auxf_a*auxf_b;

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
       else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
      } else{// Punto fijo
       if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
       else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
      }
      if(tam_m==64) aux_r=aux_a*aux_b;
      else          auxf_r=auxf_a*auxf_b;
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Multiplica a y b, el resultado lo escribe en r
*/
int MAP_S_multiplicacion(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_multiplicacion_n(a->ep,a,b,r);
}
#endif


#ifdef MAP_S_SR_DIVISION// division definida sin SR

int MAP_S_division_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
       else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
      } else{// Punto fijo
       if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
       else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
      }

      if(tam_m==64) aux_r=aux_a/aux_b;
      else          auxf_r=auxf_a/auxf_b;

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
       else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
      } else{// Punto fijo
       if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
       else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
      }
      if(tam_m==64) aux_r=aux_a/aux_b;
      else          auxf_r=auxf_a/auxf_b;
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}


/* Divide a y b, el resultado lo escribe en r
*/
int MAP_S_division(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_division_n(a->ep,a,b,r);
}
#endif

/********************* MATEMµTICA ***********************/


#ifdef MAP_S_SR_RAIZ_CUADRADA// raiz cuadrada definida sin SR

int MAP_S_raiz_cuadrada_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=sqrt(aux_a);
      else          auxf_r=sqrt(auxf_a);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=sqrt(aux_a);
      else          auxf_r=sqrt(auxf_a);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_raiz_cuadrada(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_raiz_cuadrada_n(a->ep,a,r);
} 
#endif


#ifdef MAP_S_SR_ACTIVA_SR
 int MAP_S_activa_sr()
     {
      #if MAP_SR_FLOTANTE_DE_UN_ELEMENTO == 1//sr
      return 1;
      #else//srb
      return 0;
      #endif
     }
 int MAP_S_activa_srb(){return 1;}
#endif

/* OPERACIONES SOLO PARA SR
*/
#ifdef MAP_S_SR_LOG2// logaritmo en base 2

int MAP_S_log2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=log(aux_a)/log(2.0);
      else          auxf_r=log(auxf_a)/log(2.0);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=log(aux_a)/log(2.0);
      else          auxf_r=log(auxf_a)/log(2.0);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_log2(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_log2_n(a->ep,a,r);
} 
#endif


#ifdef MAP_S_SR_LN// logaritmo natural

int MAP_S_ln_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=log(aux_a);
      else          auxf_r=log(auxf_a);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=log(aux_a);
      else          auxf_r=log(auxf_a);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_ln(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_ln_n(a->ep,a,r);
} 
#endif

#ifdef MAP_S_SR_LOGX// logaritmo de base x

int MAP_S_logx_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
       else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
      } else{// Punto fijo
       if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
       else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
      }

      if(tam_m==64) aux_r=log(aux_a)/log(aux_b);
      else          auxf_r=log(auxf_a)/log(auxf_b);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
       else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
      } else{// Punto fijo
       if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
       else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
      }
      if(tam_m==64) aux_r=log(aux_a)/log(aux_b);
      else          auxf_r=log(auxf_a)/log(auxf_b);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}


/* Divide a y b, el resultado lo escribe en r
*/
int MAP_S_logx(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_logx_n(a->ep,a,b,r);
}
#endif

#ifdef MAP_S_SR_POW// potencia a a la b

int MAP_S_pow_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
       else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
      } else{// Punto fijo
       if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
       else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
      }

      if(tam_m==64) aux_r=pow(aux_a,aux_b);
      else          auxf_r=pow(auxf_a,auxf_b);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_bm);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
       else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);
      } else{// Punto fijo
       if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_bm);
       else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_bm);
      }
      if(tam_m==64) aux_r=pow(aux_a,aux_b);
      else          auxf_r=pow(auxf_a,auxf_b);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}


/* Divide a y b, el resultado lo escribe en r
*/
int MAP_S_pow(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_pow_n(a->ep,a,b,r);
}
#endif


#ifdef MAP_S_SR_POW2// logaritmo en base 2

int MAP_S_pow2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=pow(2.0,aux_a);
      else          auxf_r=pow(2.0,auxf_a);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=pow(2.0,aux_a);
      else          auxf_r=pow(2.0,auxf_a);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_pow2(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_pow2_n(a->ep,a,r);
} 
#endif


#ifdef MAP_S_SR_POW10// logaritmo en base 10

int MAP_S_pow10_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=pow(10.0,aux_a);
      else          auxf_r=pow(10.0,auxf_a);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=pow(10.0,aux_a);
      else          auxf_r=pow(10.0,auxf_a);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_pow10(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_pow10_n(a->ep,a,r);
} 
#endif


#ifdef MAP_S_SR_COS// coseno

int MAP_S_cos_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=cos(aux_a);
      else          auxf_r=cos(auxf_a);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=cos(aux_a);
      else          auxf_r=cos(auxf_a);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_cos(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_cos_n(a->ep,a,r);
} 
#endif


#ifdef MAP_S_SR_SIN// seno

int MAP_S_sin_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=sin(aux_a);
      else          auxf_r=sin(auxf_a);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=sin(aux_a);
      else          auxf_r=sin(auxf_a);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_sin(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_sin_n(a->ep,a,r);
} 
#endif


#ifdef MAP_S_SR_TAN// tangente

int MAP_S_tan_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=tan(aux_a);
      else          auxf_r=tan(auxf_a);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=tan(aux_a);
      else          auxf_r=tan(auxf_a);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_tan(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_tan_n(a->ep,a,r);
} 
#endif


#ifdef MAP_S_SR_ACOS// arco coseno

int MAP_S_acos_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=acos(aux_a);
      else          auxf_r=acos(auxf_a);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=acos(aux_a);
      else          auxf_r=acos(auxf_a);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_acos(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_acos_n(a->ep,a,r);
} 
#endif


#ifdef MAP_S_SR_ASIN// arco seno

int MAP_S_asin_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=asin(aux_a);
      else          auxf_r=asin(auxf_a);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=asin(aux_a);
      else          auxf_r=asin(auxf_a);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_asin(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_asin_n(a->ep,a,r);
} 
#endif


#ifdef MAP_S_SR_ATAN// arco tangente

int MAP_S_atan_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=atan(aux_a);
      else          auxf_r=atan(auxf_a);

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_r);
     }
    }    
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_r=atan(aux_a);
      else          auxf_r=atan(auxf_a);
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_atan(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_atan_n(a->ep,a,r);
} 
#endif



/********************* BOOLEANAS ***********************/

#ifdef MAP_S_SR_OR// or definida sin SR

int MAP_S_or_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
               MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   unsigned long long int aux_a,aux_b,aux_r;// 64 bits
   unsigned int auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_b =MAP_SR_lee_64_serie(map,j,i,&fd_b);
     else          auxf_b=MAP_SR_lee_32_serie(map,j,i,&fd_b);

     if(tam_m==64) aux_r=aux_a|aux_b;
     else          auxf_r=auxf_a|auxf_b;

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_r,aux_r);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_r,auxf_r);
    }
   }

   return 0;
}

int MAP_S_or(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_or_n(a->ep,a,b,r);
}

#endif

#ifdef MAP_S_SR_AND// and definida sin SR

int MAP_S_and_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   unsigned long long int aux_a,aux_b,aux_r;// 64 bits
   unsigned int auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_b =MAP_SR_lee_64_serie(map,j,i,&fd_b);
     else          auxf_b=MAP_SR_lee_32_serie(map,j,i,&fd_b);

     if(tam_m==64) aux_r=aux_a&aux_b;
     else          auxf_r=auxf_a&auxf_b;

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_r,aux_r);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_r,auxf_r);
    }
   }

   return 0;
}

int MAP_S_and(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_and_n(a->ep,a,b,r);
}

#endif

#ifdef MAP_S_SR_XOR// xor definida sin SR

int MAP_S_xor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   unsigned long long int aux_a,aux_b,aux_r;// 64 bits
   unsigned int auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_b =MAP_SR_lee_64_serie(map,j,i,&fd_b);
     else          auxf_b=MAP_SR_lee_32_serie(map,j,i,&fd_b);

     if(tam_m==64) aux_r=aux_a^aux_b;
     else          auxf_r=auxf_a^auxf_b;

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_r,aux_r);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_r,auxf_r);
    }
   }

   return 0;
}

int MAP_S_xor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_xor_n(a->ep,a,b,r);
}

#endif

#ifdef MAP_S_SR_NAND// nand definida sin SR

int MAP_S_nand_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                 MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   unsigned long long int aux_a,aux_b,aux_r;// 64 bits
   unsigned int auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_b =MAP_SR_lee_64_serie(map,j,i,&fd_b);
     else          auxf_b=MAP_SR_lee_32_serie(map,j,i,&fd_b);

     if(tam_m==64) aux_r=~(aux_a&aux_b);
     else          auxf_r=~(auxf_a&auxf_b);

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_r,aux_r);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_r,auxf_r);
    }
   }

   return 0;
}

int MAP_S_nand(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_nand_n(a->ep,a,b,r);
}

#endif

#ifdef MAP_S_SR_NOR// nor definida sin SR

int MAP_S_nor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   unsigned long long int aux_a,aux_b,aux_r;// 64 bits
   unsigned int auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_b =MAP_SR_lee_64_serie(map,j,i,&fd_b);
     else          auxf_b=MAP_SR_lee_32_serie(map,j,i,&fd_b);

     if(tam_m==64) aux_r=~(aux_a|aux_b);
     else          auxf_r=~(auxf_a|auxf_b);

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_r,aux_r);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_r,auxf_r);
    }
   }

   return 0;
}

int MAP_S_nor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_nor_n(a->ep,a,b,r);
}

#endif

#ifdef MAP_S_SR_XNOR// xnor definida sin SR

int MAP_S_xnor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                 MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   unsigned long long int aux_a,aux_b,aux_r;// 64 bits
   unsigned int auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_b =MAP_SR_lee_64_serie(map,j,i,&fd_b);
     else          auxf_b=MAP_SR_lee_32_serie(map,j,i,&fd_b);

     if(tam_m==64) aux_r=~(aux_a^aux_b);
     else          auxf_r=~(auxf_a^auxf_b);

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_r,aux_r);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_r,auxf_r);
    }
   }

   return 0;
}

int MAP_S_xnor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_xnor_n(a->ep,a,b,r);
}

#endif

#ifdef MAP_S_SR_NOT// not definida sin SR

int MAP_S_not_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *r)
{
   MAP_FORMATO_DE_DATO fd_a,fd_r;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   unsigned long long int aux_a,aux_r;// 64 bits
   unsigned int auxf_a,auxf_r;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;

   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_r=~aux_a;
     else          auxf_r=~auxf_a;

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_r,aux_r);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_r,auxf_r);
    }
   }

   return 0;
}

int MAP_S_not(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_not_n(a->ep,a,r);
}

#endif


/**************** MANIPULACIàN DE BITS ******************/

#ifdef MAP_S_SR_INCREMENTO// incremento definida sin SR

int MAP_S_incremento_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a)
{
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   long long int aux_a;// 64 bits
   int auxf_a;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=n_ep->nivel) ep_p=a->ep;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_a++;
     else          auxf_a++;

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_a,aux_a);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_a,auxf_a);
    }
   }

   return 0;
}

int MAP_S_incremento(MAP_S_DATO *a)
{
   return MAP_S_incremento_n(a->ep,a);
}

#endif

#ifdef MAP_S_SR_DECREMENTO// decremento definida sin SR

int MAP_S_decremento_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a)
{
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   long long int aux_a;// 64 bits
   int auxf_a;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=n_ep->nivel) ep_p=a->ep;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_a--;
     else          auxf_a--;

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_a,aux_a);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_a,auxf_a);
    }
   }

   return 0;
}

int MAP_S_decremento(MAP_S_DATO *a)
{
   return MAP_S_decremento_n(a->ep,a);
}

#endif

#ifdef MAP_S_SR_DESPLAZAMIENTO_D// desplazamiento a la derecha definida sin SR

int MAP_S_desplazamiento_d_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                             MAP_S_DATO *a, int n_bits)
{
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   long long int aux_a;// 64 bits
   int auxf_a;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=n_ep->nivel) ep_p=a->ep;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_a>>=n_bits;
     else          auxf_a>>=n_bits;

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_a,aux_a);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_a,auxf_a);
    }
   }

   return 0;
}

int MAP_S_desplazamiento_d(MAP_S_DATO *a, int n_bits)
{
   return MAP_S_desplazamiento_d_n(a->ep,a,n_bits);
}

#endif

#ifdef MAP_S_SR_DESPLAZAMIENTO_I// desplazamiento a la izquierda definida sin SR

int MAP_S_desplazamiento_i_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                             MAP_S_DATO *a, int n_bits)
{
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   long long int aux_a;// 64 bits
   int auxf_a;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=n_ep->nivel) ep_p=a->ep;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64) aux_a<<=n_bits;
     else          auxf_a<<=n_bits;

     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_a,aux_a);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_a,auxf_a);
    }
   }

   return 0;
}

int MAP_S_desplazamiento_i(MAP_S_DATO *a, int n_bits)
{
   return MAP_S_desplazamiento_i_n(a->ep,a,n_bits);
}

#endif


/********************* CONVERSIàN ***********************/

#ifdef MAP_S_SR_CONVIERTE_DE_C1_A_C2// convierte de c1 a c2 definida sin SR
/*
int MAP_S_convierte_de_c1_a_c2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                 MAP_S_DATO *a)
{
   // Psici¢n y tama¤o de operaciones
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
      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
      else x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     if(a->desborde!=NULL){
      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
      x_desborde=&fd_desborde;
     }
     else x_desborde=NULL;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama¤o del auxiliar, para contener a 'a'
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

   return 0;
}

int MAP_S_convierte_de_c1_a_c2(MAP_S_DATO *a)
{
   return MAP_S_convierte_de_c1_a_c2_n(a->ep,a);
}
*/
#endif

#ifdef MAP_S_SR_CONVIERTE_DE_C2_A_C1// convierte de c2 a c1 definida sin SR
/*
int MAP_S_convierte_de_c2_a_c1_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                 MAP_S_DATO *a)
{
   // Psici¢n y tama¤o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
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
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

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
      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
      else x_desborde=msfo->p_ue.aux_tv[0];
      // inicializa la detecci¢n de desbordamiento
      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
     }
     else x_desborde=NULL;
    }
    else{
     if(a->desborde!=NULL){
      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
      x_desborde=&fd_desborde;
     }
     else x_desborde=NULL;
    }

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama¤o del auxiliar, para contener a 'a'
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

   return 0;
}

int MAP_S_convierte_de_c2_a_c1(MAP_S_DATO *a)
{
   return MAP_S_convierte_de_c2_a_c1_n(a->ep,a);
}
*/
#endif



/********************* COMPLEMENTO **********************/


#ifdef MAP_S_SR_INVIERTE// invierte definida sin SR

int MAP_S_invierte_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a)
{
   // Psici¢n y tama¤o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_a);
      else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_a);

      if(tam_m==64) aux_r=-aux_a;
      else          auxf_r=-auxf_a;

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_a,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_a,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
      else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);

      if(tam_m==64) aux_r=-aux_a;
      else          auxf_r=-auxf_a;
     
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_am,&fd_ae,aux_r);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_am,&fd_ae,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_invierte(MAP_S_DATO *a)
{
   return MAP_S_invierte_n(a->ep,a);
}
#endif


/********************* COMPARACIàN **********************/


#ifdef MAP_S_SR_IGUAL// igual definida sin SR

int MAP_S_igual_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_ae,fd_be;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=b->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_b);
      else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_b);

      if(tam_m==64){
       if(aux_a==aux_b) aux_r=1; else aux_r=0;
      }
      else{  
       if(auxf_a==auxf_b) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
      else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);

      if(tam_m==64){
       if(aux_a==aux_b) aux_r=1; else aux_r=0;
      } 
      else{          
       if(auxf_a==auxf_b) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return MAP_S_igual_n(a->ep,a,b,q);
}
#endif


#ifdef MAP_S_SR_MENOR// menor definida sin SR

int MAP_S_menor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_am,fd_bm,fd_ae,fd_be,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=b->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_b);
      else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_b);

      if(tam_m==64){
       if(aux_a<aux_b) aux_r=1; else aux_r=0;
      }
      else{  
       if(auxf_a<auxf_b) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
      else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);

      if(tam_m==64){
       if(aux_a<aux_b) aux_r=1; else aux_r=0;
      } 
      else{          
       if(auxf_a<auxf_b) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_menor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return MAP_S_menor_n(a->ep,a,b,q);
}
#endif

#ifdef MAP_S_SR_MAYOR// mayor definida sin SR

int MAP_S_mayor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_am,fd_bm,fd_ae,fd_be,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;  

   rr=b->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_b);
      else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_b);

      if(tam_m==64){
       if(aux_a>aux_b) aux_r=1; else aux_r=0;
      }
      else{  
       if(auxf_a>auxf_b) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
      else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);

      if(tam_m==64){
       if(aux_a>aux_b) aux_r=1; else aux_r=0;
      } 
      else{          
       if(auxf_a>auxf_b) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_mayor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return MAP_S_mayor_n(a->ep,a,b,q);
}
#endif

#ifdef MAP_S_SR_MENOR_O_IGUAL// menor o igual definida sin SR

int MAP_S_menor_o_igual_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_am,fd_bm,fd_ae,fd_be,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=b->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_b);
      else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_b);

      if(tam_m==64){
       if(aux_a<=aux_b) aux_r=1; else aux_r=0;
      }
      else{  
       if(auxf_a<=auxf_b) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
      else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);

      if(tam_m==64){
       if(aux_a<=aux_b) aux_r=1; else aux_r=0;
      } 
      else{          
       if(auxf_a<=auxf_b) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_menor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return MAP_S_menor_o_igual_n(a->ep,a,b,q);
}
#endif

#ifdef MAP_S_SR_MAYOR_O_IGUAL// mayor o igual definida sin SR

int MAP_S_mayor_o_igual_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_am,fd_bm,fd_ae,fd_be,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=b->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_b =MAP_SR_lee_fijo64_serie(map,j,i,&fd_b);
      else          auxf_b=MAP_SR_lee_fijo32_serie(map,j,i,&fd_b);

      if(tam_m==64){
       if(aux_a>=aux_b) aux_r=1; else aux_r=0;
      }
      else{  
       if(auxf_a>=auxf_b) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) aux_b =MAP_SR_lee_flot64_serie(map,j,i,&fd_bm,&fd_be);
      else          auxf_b=MAP_SR_lee_flot32_serie(map,j,i,&fd_bm,&fd_be);

      if(tam_m==64){
       if(aux_a>=aux_b) aux_r=1; else aux_r=0;
      } 
      else{          
       if(auxf_a>=auxf_b) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_mayor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return MAP_S_mayor_o_igual_n(a->ep,a,b,q);
}
#endif

#ifdef MAP_S_SR_MAYOR_O_IGUAL_QUE_CERO// mayor o igual que cero definida sin SR

int MAP_S_mayor_o_igual_que_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *a, MAP_S_DATO *q)
{
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
   else ep_p1=q->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_a);
      else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_a);

      if(tam_m==64){
       if(aux_a>=0.0) aux_r=1; else aux_r=0;
      }
      else{  
       if(auxf_a>=0.0) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
      else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);

      if(tam_m==64){
       if(aux_a>=0.0) aux_r=1; else aux_r=0;
      } 
      else{          
       if(auxf_a>=0.0) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_mayor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q)
{
   return MAP_S_mayor_o_igual_que_cero_n(a->ep,a,q);
}
#endif


#ifdef MAP_S_SR_MENOR_O_IGUAL_QUE_CERO// menor o igual que cero definida sin SR

int MAP_S_menor_o_igual_que_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *a, MAP_S_DATO *q)
{
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
   else ep_p1=q->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_a);
      else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_a);

      if(tam_m==64){
       if(aux_a<=0.0) aux_r=1; else aux_r=0;
      }
      else{  
       if(auxf_a<=0.0) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
      else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);

      if(tam_m==64){
       if(aux_a<=0.0) aux_r=1; else aux_r=0;
      } 
      else{          
       if(auxf_a<=0.0) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_menor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q)
{
   return MAP_S_menor_o_igual_que_cero_n(a->ep,a,q);
}
#endif


#ifdef MAP_S_SR_POSITIVO// positivo definida sin SR

int MAP_S_positivo_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *q)
{
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
   else ep_p1=q->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_a);
      else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_a);

      if(tam_m==64){
       if(aux_a>0.0) aux_r=1; else aux_r=0;
      }
      else{  
       if(auxf_a>0.0) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
      else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);

      if(tam_m==64){
       if(aux_a>0.0) aux_r=1; else aux_r=0;
      } 
      else{          
       if(auxf_a>0.0) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_positivo(MAP_S_DATO *a, MAP_S_DATO *q)
{
   return MAP_S_positivo_n(a->ep,a,q);
}
#endif


#ifdef MAP_S_SR_NEGATIVO// negativo definida sin SR

int MAP_S_negativo_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *q)
{
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_r;// 64 bits
   float auxf_a,auxf_r;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
   else ep_p1=q->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_a);
      else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_a);

      if(tam_m==64){
       if(aux_a<0.0) aux_r=1; else aux_r=0;
      }
      else{  
       if(auxf_a<0.0) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
      else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);

      if(tam_m==64){
       if(aux_a<0.0) aux_r=1; else aux_r=0;
      } 
      else{          
       if(auxf_a<0.0) auxf_r=1; else auxf_r=0;
      }
      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_q,aux_r);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_q,auxf_r);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_negativo(MAP_S_DATO *a, MAP_S_DATO *q)
{
   return MAP_S_negativo_n(a->ep,a,q);
}
#endif

#ifdef MAP_S_SR_SI_ES_CERO// indicador de cero definida con SR
/* Si a es cero, escribe uno en el primer bit de r
*/
int MAP_S_si_es_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                       MAP_S_DATO *a, MAP_S_DATO *r)
{
   MAP_FORMATO_DE_DATO fd_a,fd_r;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   unsigned long long int aux_a,aux_r;// 64 bits
   unsigned int auxf_a,auxf_r;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;   

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   if(!(r->rr&MAP_S_PUNTO_FIJO)) return 1;//error
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   if(a->rr&MAP_S_PUNTO_FIJO){
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   }else{
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_a);   
   }

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64){
      if(aux_a) aux_r=0; else aux_r=1;
     }
     else{  
      if(auxf_a) auxf_r=0; else auxf_r=1;
     }
     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_r,aux_r);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_r,auxf_r);
    }
   }

   return 0;
}
#endif

#ifdef MAP_S_SR_SI_NO_ES_CERO// negativo definida con SR
/* Si a no es cero, escribe uno en el primer bit de r
*/
int MAP_S_si_no_es_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   MAP_FORMATO_DE_DATO fd_a,fd_r;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   unsigned long long int aux_a,aux_r;// 64 bits
   unsigned int auxf_a,auxf_r;// 32 bits
   int i,j,rr,tam_m;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   if(!(r->rr&MAP_S_PUNTO_FIJO)) return 1;//error
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   if(a->rr&MAP_S_PUNTO_FIJO){
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   }else{
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_a);   
   }

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   incremento_minimo=ep_p->tam_elemento_de_procesamiento;
   tam_m=ep_principal->tam_dato;
   mascara=ep_principal->tam_elemento_de_procesamiento-1;
   spc_dato&=mascara;
   spc_dir&=mascara;

   for(j=0;j<map->bloque;j++){
    for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
     if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
     // Proceso
     if(tam_m==64) aux_a =MAP_SR_lee_64_serie(map,j,i,&fd_a);
     else          auxf_a=MAP_SR_lee_32_serie(map,j,i,&fd_a);

     if(tam_m==64){
      if(aux_a) aux_r=1; else aux_r=0;
     }
     else{  
      if(auxf_a) auxf_r=1; else auxf_r=0;
     }
     if(tam_m==64) MAP_SR_escribe_64_serie(map,j,i,&fd_r,aux_r);
     else          MAP_SR_escribe_32_serie(map,j,i,&fd_r,auxf_r);
    }
   }

   return 0;
}
#endif

/************* CONTROL DE FLUJO DE PROGRAMA **************/

#ifdef MAP_S_SR_SI_Q_ES_UNO_COPIA// si q es uno copia definida sin SR
int MAP_S_si_q_es_uno_copia_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                              MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_ae,fd_be;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr,k;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(q,a,b);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      k=(int)MAP_SR_lee_fijo32_serie(map,j,i,&fd_q);
      if(k){
       if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_b,aux_a);
       else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_b,auxf_a);
      }
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      k=(int)MAP_SR_lee_fijo32_serie(map,j,i,&fd_q);
      if(k){
       if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_bm,&fd_be,aux_a);
       else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_bm,&fd_be,auxf_a);
      }
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_si_q_es_uno_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
{
   return MAP_S_si_q_es_uno_copia_n(q->ep,q,a,b);
}
#endif


#ifdef MAP_S_SR_SI_Q_ES_CERO_COPIA// si q es cero copia definida sin SR
int MAP_S_si_q_es_cero_copia_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                              MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_ae,fd_be;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits
   int i,j,rr,k;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(q,a,b);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      k=(int)MAP_SR_lee_fijo32_serie(map,j,i,&fd_q);
      if(k==0){
       if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_b,aux_a);
       else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_b,auxf_a);
      }
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }
      k=(int)MAP_SR_lee_fijo32_serie(map,j,i,&fd_q);
      if(k==0){
       if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_bm,&fd_be,aux_a);
       else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_bm,&fd_be,auxf_a);
      }
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_si_q_es_cero_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
{
   return MAP_S_si_q_es_cero_copia_n(q->ep,q,a,b);
}
#endif




/********************* ASIGNACIàN ***********************/

#ifdef MAP_S_SR_COPIA// copia definida sin SR

int MAP_S_copia_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *r)
{
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_rm,fd_ae,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   MAP *map;  
   int incremento_minimo;
   unsigned int mascara;
   double aux_a;// 64 bits
   float auxf_a;// 32 bits
   int i,j,rr;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }

    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_r,aux_a);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_r,auxf_a);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }
   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_am);
    }
    
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;
    tam_m=ep_principal->tam_dato;
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
       if(tam_m==64) aux_a =MAP_SR_lee_flot64_serie(map,j,i,&fd_am,&fd_ae);
       else          auxf_a=MAP_SR_lee_flot32_serie(map,j,i,&fd_am,&fd_ae);
      } else{// Punto fijo
       if(tam_m==64) aux_a =MAP_SR_lee_fijo64_serie(map,j,i,&fd_am);
       else          auxf_a=MAP_SR_lee_fijo32_serie(map,j,i,&fd_am);
      }          
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_rm,&fd_re,aux_a);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_rm,&fd_re,auxf_a);
     }
    }   
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

int MAP_S_copia(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_copia_n(a->ep,a,r);
}
#endif

#ifdef MAP_S_SR_ASIG_ENT_32// asigna entero de 32 bits definida sin SR
/*
int MAP_S_asig_ent_32_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                        MAP_S_DATO *a, int numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_desborde;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    if(a->desborde!=NULL)
      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
    // Proceso
    MAP_asigna_entero32(ep_principal->map,spc_dato,spc_dir,&fd_a,numero);
    if(a->desborde!=NULL)
      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    if(a->f_error!=NULL)
      MAP_S_calcula_formato_de_dato(ep_p,a,a->f_error,&fd_desborde);
    // Proceso
    MAP_flot_d_asigna(ep_principal->map,spc_dato,spc_dato,spc_dir,spc_dir,
                      &fd_ae,&fd_am,(double)numero);
    if(a->f_error!=NULL)
      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }
   
   return 0;
}

int MAP_S_asig_ent_32(MAP_S_DATO *a, int numero)
{
   return MAP_S_asig_ent_32_n(a->ep,a,numero);
}
*/
#endif


#ifdef MAP_S_SR_ASIG_ENT_64// asigna entero de 64 bits definida sin SR
/*
int MAP_S_asig_ent_64_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                        MAP_S_DATO *a, long long int numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_desborde;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    if(a->desborde!=NULL)
      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
    // Proceso
    MAP_asigna_entero64(ep_principal->map,spc_dato,spc_dir,&fd_a,numero);
    if(a->desborde!=NULL)
      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    if(a->f_error!=NULL)
      MAP_S_calcula_formato_de_dato(ep_p,a,a->f_error,&fd_desborde);
    // Proceso
    MAP_flot_d_asigna(ep_principal->map,spc_dato,spc_dato,spc_dir,spc_dir,
                      &fd_ae,&fd_am,(double)numero);
    if(a->f_error!=NULL)
      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }

   return 0;
}

int MAP_S_asig_ent_64(MAP_S_DATO *a, long long int numero)
{
   return MAP_S_asig_ent_64_n(a->ep,a,numero);
}
*/
#endif


#ifdef MAP_S_SR_ASIG_ENT// asigna entero definida sin SR
/*
int MAP_S_asig_ent_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, long long int numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_desborde,fd_q;
   unsigned int spc_dato,spc_dir;
   MAP_S_DATO sub_e,sub_m,sub_q;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    if(a->desborde!=NULL)
      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
    // Proceso
    MAP_asigna_entero64(ep_principal->map,spc_dato,spc_dir,&fd_a,numero);
    if(a->desborde!=NULL)
      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    if(a->f_error!=NULL)
      MAP_S_calcula_formato_de_dato(ep_p,a,a->f_error,&fd_desborde);
    if(numero==1){
     MAP_S_define_sub_var_q(a,&sub_q,fd_am.tam-3);
     MAP_S_calcula_formato_de_dato(ep_p,&sub_q,sub_q.d,&fd_q);
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_am,0);
     MAP_asigna_entero64(ep_principal->map,spc_dato,spc_dir,&fd_ae,-(fd_am.tam-3));
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_q,1);
    }
    else if(numero==2){
     MAP_S_define_sub_var_q(a,&sub_q,fd_am.tam-3);
     MAP_S_calcula_formato_de_dato(ep_p,&sub_q,sub_q.d,&fd_q);
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_am,0);
     MAP_asigna_entero64(ep_principal->map,spc_dato,spc_dir,&fd_ae,-(fd_am.tam-4));
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_q,1);
    }
    else{
     // Proceso
     //MAP_flot_d_asigna(ep_principal->map,spc_dato,spc_dato,spc_dir,spc_dir,
     //                 &(a->e),&(a->m),(double)numero);
     // Proceso
     MAP_flot_d_asigna(ep_principal->map,spc_dato,spc_dato,spc_dir,spc_dir,
                      &fd_ae,&fd_am,(double)numero);
    }
    if(a->f_error!=NULL)
      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }

   return 0;
}
*/
int MAP_S_asig_ent(MAP_S_DATO *a, long long int numero)
{
   return MAP_S_asig_flot_n(a->ep,a,(long double)numero);
}

#endif


#ifdef MAP_S_SR_ASIG_FLOT// asigna flotante definida sin SR

int MAP_S_asig_flot_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                      MAP_S_DATO *a, long double numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_desborde;
   unsigned int spc_dato,spc_dir;
               
   MAP *map;
   int incremento_minimo;
   unsigned int mascara;
   double aux_a,aux_b,aux_r;// 64 bits
   float auxf_a,auxf_b,auxf_r;// 32 bits

   int i,j;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){   
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;  
    tam_m=ep_principal->tam_dato;        
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;

      if(tam_m==64) MAP_SR_escribe_fijo64_serie(map,j,i,&fd_a,(double) numero);
      else          MAP_SR_escribe_fijo32_serie(map,j,i,&fd_a,(double) numero);
     }
    }

   }   
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;             
    tam_m=ep_principal->tam_dato;                  
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    for(j=0;j<map->bloque;j++){
     for(i=spc_dir;i<map->t_p_2;i+=incremento_minimo){
      if((spc_dato|spc_dir)!=(spc_dato|i)) continue;
      // Proceso
      if(tam_m==64) MAP_SR_escribe_flot64_serie(map,j,i,&fd_am,&fd_ae,(double) numero);
      else          MAP_SR_escribe_flot32_serie(map,j,i,&fd_am,&fd_ae,(double) numero);
      //
     }
    }   
   
   }

   return 0;
}

int MAP_S_asig_flot(MAP_S_DATO *a, long double numero)
{
   return MAP_S_asig_flot_n(a->ep,a,numero);
}

#endif


/********************* PROCESO EN SERIE ***********************/

#ifdef MAP_S_SR_ASIG_FLOT_SERIE// asigna flotante en serie definida sin SR

int MAP_S_asig_flot_serie_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                            MAP_S_DATO *a, long double numero, int indice)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae;

   MAP *map;
   int incremento_minimo;
   unsigned int mascara;
   int i,j;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_dir_de_distribucion_compleja(ep_p,ep_principal,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

    incremento_minimo=ep_p->tam_elemento_de_procesamiento;                    
    tam_m=ep_principal->tam_dato;                                             
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    if(tam_m==64) return MAP_SR_escribe_fijo64_serie(map,indice,spc_dir,&fd_a,(double)numero);
    else          return MAP_SR_escribe_fijo32_serie(map,indice,spc_dir,&fd_a,(double)numero);

   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    // Proceso
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;                      
    tam_m=ep_principal->tam_dato;                                              
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    if(tam_m==64) return MAP_SR_escribe_flot64_serie(map,indice,spc_dir,&fd_am,&fd_ae,(double)numero);
    else          return MAP_SR_escribe_flot32_serie(map,indice,spc_dir,&fd_am,&fd_ae,(double)numero);
   }

   return 0;
}

int MAP_S_asig_flot_serie(MAP_S_DATO *a, long double numero, int indice)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   return MAP_S_asig_flot_serie_n(ep_principal,a,numero,indice);
}
#endif


#ifdef MAP_S_SR_LEE_FLOT_SERIE// lee flotante en serie definida sin SR

long double MAP_S_lee_flot_serie_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *a, int indice)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae;
                   
   MAP *map;
   int incremento_minimo;
   unsigned int mascara;
   int i,j;
   unsigned int spc_dato,spc_dir;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_dir_de_distribucion_compleja(ep_p,ep_principal,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

    map=ep_principal->map;
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;                    
    tam_m=ep_principal->tam_dato;                                             
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    if(tam_m==64) return MAP_SR_lee_fijo64_serie(map,indice,spc_dir,&fd_a);
    else          return MAP_SR_lee_fijo32_serie(map,indice,spc_dir,&fd_a);

   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);

    map=ep_principal->map;
    incremento_minimo=ep_p->tam_elemento_de_procesamiento;                      
    tam_m=ep_principal->tam_dato;                                              
    mascara=ep_principal->tam_elemento_de_procesamiento-1;
    spc_dato&=mascara;
    spc_dir&=mascara;

    if(tam_m==64) return MAP_SR_lee_flot64_serie(map,indice,spc_dir,&fd_am,&fd_ae);
    else          return MAP_SR_lee_flot32_serie(map,indice,spc_dir,&fd_am,&fd_ae);
                                 
   }
}

long double MAP_S_lee_flot_serie(MAP_S_DATO *a, int indice)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   return MAP_S_lee_flot_serie_n(ep_principal,a,indice);
}
#endif



