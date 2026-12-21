/*
---------------------------------------------------------------------
---------------------------------------------------------------------
         FUNCIONES PARA EL MANEJO DE LA MEMORIA ASOCIATIVA
---------------------------------------------------------------------
---------------------------------------------------------------------

Autor: Diego Gerardo Larrosa
Fecha:  18-01-07
Fecha:  07-02-07
*/

#ifndef DEFINE_FUNCIONES_SIMPLIFICADO_ASOCIATIVAS_MAP

#include "mapsaso.h"

/*
---------------------------------------------------------------------
---------------------------------------------------------------------
         FUNCIONES PARA EL MANEJO DE LA MEMORIA ASOCIATIVA
---------------------------------------------------------------------
---------------------------------------------------------------------
*/

/*
typedef struct MAP_S_INDICES_ASOCIATIVOS{
     int ind_p;// ¡ndice de palabra
     int *ind_m;// indices multidimensional
     int n_ind_m;// numero de ¡ndices multidimensional
     struct MAP_S_INDICES_ASOCIATIVOS *sig;// siguiente elemento de la pila
     
} MAP_S_INDICES_ASOCIATIVOS;
*/

/* Inicio de la pila de los resultados asociativos */
/*
typedef struct MAP_S_ASOCIATIVO{
     struct MAP_S_INDICES_ASOCIATIVOS *primero;//apunta al primer elemento de la pila
     struct MAP_S_INDICES_ASOCIATIVOS *ultimo;//apunta al £ltimo
     int n_e;// n£mero de elementos
     struct MAP_S_INDICES_ASOCIATIVOS *actual;//apunta al elemento que se va extrayendo
     int caso;//indica el caso

} MAP_S_ASOCIATIVO;
*/

//#define MAP_S_DETERMINADO     1
//#define MAP_S_INDETERMINADO   0


/* Calcula el caso de la salida asociativa
 m: m scara
*/
int MAP_S_calcula_el_caso_de_sa(unsigned int sa, unsigned int sb, unsigned int m)
{
   int i,cont;
   unsigned int aux,_sa,_sb;

   _sa=sa&m;
   _sb=sb&m;
   if((_sa==0)&&(_sb==0)) return 1;// caso 1
   aux=(~_sb)&m;
   if(_sa==aux) return 2;// caso 2
   aux=_sa&_sb;
   i=1;
   cont=0;
   do{
    if(aux&i){
     if(cont) return 4;// caso 4
     cont++;
    }
    i<<=1;
   }while(i!=0x80000000);
   if(cont==1) return 3;// caso 3

   return 4;// error
}

/* Calcula el caso de la salida asociativa
 - S¢lo los casos: 1,2,3,4
 - El caso 3 lo toma como 4
 m: m scara
*/
int MAP_S_calcula_el_caso_de_sa_1(unsigned int sa,
                                  unsigned int sb, unsigned int m)
{
   int i,cont;
   unsigned int aux,_sa,_sb;

   _sa=sa&m;
   _sb=sb&m;
   if((_sa==0)&&(_sb==0)) return 1;// caso 1
   aux=(~_sb)&m;
   if(_sa==aux) return 2;// caso 2

   return 4;//3 y 4
}

/**/
int MAP_S_calcula_el_caso_de_sa_indeterminable(
                          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                          unsigned int sa, unsigned int sb, unsigned int m)
{
   unsigned int aux,_sa,_sb,m2;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;

   ep_p=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   m2=~(ep_p->map->t_p_2-1);
   _sa=sa&m;
   _sb=sb&m;
   aux=_sa&_sb;
   if(aux&m2) return 5;// indeterminable

   return 4;// determinable
}

/* Busca '1' o '0' en el primer bit */
struct SALIDA_ASOCIATIVA MAP_S_ba_s(MAP *map, // puntero del bloque
             unsigned int spc_dato,       // dato de la distribuci¢n compleja
             unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *a,      // operando
             int q)                       // 1 o 0
{
   unsigned int dto1,dir1,dto,dir,m1;

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
   dir&=~dto;  //pone cero en los bits que dto posee uno
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   if(q) return _S_MAP(map,0,0,m1,m1,spc_dato,dir);
   else  return _S_MAP(map,0,0, 0,m1,spc_dato,dir);
//   if(q) return _S_MAP(map,0,0,m1,m1,dto,dir);
//   else  return _S_MAP(map,0,0, 0,m1,dto,dir);
}

/* Busca '1' o '0' en el primer bit */
struct SALIDA_ASOCIATIVA MAP_S_ba_s_acotado(MAP *map, // puntero del bloque
             unsigned int spc_dato,       // dato de la distribuci¢n compleja
             unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
             MAP_FORMATO_DE_DATO *a,      // operando
             unsigned int acota_m,        //m scara
             unsigned int acota_d,        //dato
             int q)                       // 1 o 0
{
   unsigned int dto1,dir1,dto,dir,m1;

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
   dir&=~dto;  //pone cero en los bits que dto posee uno
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   dir&=~acota_m;
   if(q) return _S_MAP(map,0,0,m1,m1,spc_dato&(~acota_m),dir|acota_d);
   else  return _S_MAP(map,0,0, 0,m1,spc_dato&(~acota_m),dir|acota_d);
//   if(q) return _S_MAP(map,0,0,m1,m1,dto&(~acota_m),dir|acota_d);
//   else  return _S_MAP(map,0,0, 0,m1,dto&(~acota_m),dir|acota_d);
}

/* Calcula la m scara que no selecciona solamente la palabra
*/
int MAP_S_calcula_mascara_max(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep)
{
   unsigned int m1,m;

   m1=ep->m;
   m=m1&((~m1)<<1);
   m=~(--m);

   return m;
}

/*
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *a,
                                      int q)
{
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;
   unsigned int spc_dato,spc_dir;

   //   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   //   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   //proceso principal
   return MAP_S_ba_s(map,spc_dato,spc_dir,&fd_a,q);
}

/* Hace una b£squeda asociativa.
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2(MAP_S_DATO *a, int q)
{
   return MAP_S_ba_2_n(a->ep,a,q);
}

/*
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_acotado_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *a,
                                      unsigned int acota_m,//m scara
                                      unsigned int acota_d,//dato
                                      int q)
{
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;
   unsigned int spc_dato,spc_dir;

   //   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   //   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   //proceso principal
   return MAP_S_ba_s_acotado(map,spc_dato,spc_dir,&fd_a,acota_m,acota_d,q);
}

/* Hace una b£squeda asociativa.
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_acotado(MAP_S_DATO *a,
                                            unsigned int acota_m,//m scara
                                            unsigned int acota_d,//dato
                                            int q)
{
   return MAP_S_ba_2_acotado_n(a->ep,a,acota_m,acota_d,q);
}




/*
------------------------------------------------------------------------
----------------------- SALIDA ASOCIATIVA ------------------------------
------------------------------------------------------------------------
 Con las variables sa y sb se representa a las salidas asociativas

 sa: contiene la suma l¢gica de todas las direcciones encontradas
 sb: contiene la suma l¢gica de todas las direcciones encontradas, pero negadas

   CASOS:
   -----
 1- sa=0 y sb=0 (determinado, ning£n resultado)
 2- sa=~sb      (determinado, un resultado)
 3- un bit de sa y sb en la misma posici¢n poseen uno
                (determinado, dos resultados)
 4- mas de un bit de sa y sb en la misma posici¢n poseen uno
                (indeterminado, dos o mas resultados)

   EJEMPLOS:
   --------
 CASO 1: sa=0000, sb=0000 (£nico)
 CASO 2: sa=0001, sb=1110 (direcci¢n: 0001)
 CASO 3: sa=1001, sb=1110 (direcciones: 0001 y 1001)
 CASO 4: sa=1110, sb=1111 (direcciones: desconocido, entre 2 y 8)
  
------------------------------------------------------------------------
------------------------------------------------------------------------
*/


/**/
int MAP_S_calcula_indice_de_palabra(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                    MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                                    int sa)
{
   int i,sa1,i_b_i1,t_p_21;
   MAP *map;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep1,*ep2;

   map=ep_p->map;
   ep1=ep2=ep;
   while((ep1!=ep_p)&&(ep1!=NULL)){
    ep2=ep1;
    ep1=ep2->ep_sup;
   }
   if(ep1==NULL) return 0;

   sa1=sa>>ep2->desp_tam_elemento_de_procesamiento;
   i_b_i1=map->i_b_i>>ep2->desp_tam_elemento_de_procesamiento;
   t_p_21=map->t_p_2>>ep2->desp_tam_elemento_de_procesamiento;

   for(t_p_21>>=1;t_p_21>=1;t_p_21>>=1){
    sa1>>=1;
    i_b_i1>>=1;
   }

   if(sa1>=i_b_i1) return sa1-i_b_i1;// ¡ndice de la palabra, correcto

   return 0;// incorrecto
}


//#define MAP_S_MAX_NIVELES     32//m xima cantidad de niveles

/**/
MAP_S_INDICES_ASOCIATIVOS *MAP_S_crea_un_elemento_de_pila_asociativa(
                                     MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                                     unsigned int sa)
{
   int i,j;//,ind_p;
   MAP_S_INDICES_ASOCIATIVOS *e;
   int ind_m_aux[MAP_S_MAX_NIVELES];
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;

   e=(MAP_S_INDICES_ASOCIATIVOS *)calloc(1,sizeof(MAP_S_INDICES_ASOCIATIVOS));
   if(e==NULL) return NULL;

   ep_p=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   e->ind_p=MAP_S_calcula_indice_de_palabra(ep_p,ep,sa);
   i=0;
   while(ep!=ep_p){
    if(ep->nivel<=1) break;
    ind_m_aux[ep->nivel-2]=(sa&ep->m)>>ep->desp_tam_elemento_de_procesamiento;
    ep=ep->ep_sup;
    i++;
   }
   e->n_ind_m=i;
   if(i==0){
    e->ind_m=NULL;
    return e;
   }
   e->ind_m=(int *)calloc(i,sizeof(int));
   if(e->ind_m==NULL) return e;

   for(j=0;j<i;j++){
    e->ind_m[j]=ind_m_aux[j];
   }

   return e;
}

/**/
int MAP_S_agrega_un_elemento_a_la_pila_asociativa(MAP_S_ASOCIATIVO *s,
                            MAP_S_INDICES_ASOCIATIVOS *e)
{
   if(s->primero==NULL){
    s->primero=e;
    s->ultimo=e;
    s->actual=e;
   }
   else{
    s->ultimo->sig=e;
    s->ultimo=e;
   }
   e->sig=NULL;
   (s->n_e)++;

   return 0;
}

/**/
int MAP_S_inicializa_pila_asociativa(MAP_S_ASOCIATIVO *s)
{
   s->caso=-1;// caso erroneo
   s->primero=NULL;
   s->ultimo=NULL;
   s->actual=NULL;
   s->n_e=0;

   return 0;
}


/**/
int MAP_S_calcula_las_dos_direcciones_asociativas(
                unsigned int sa, unsigned int sb, unsigned int m,
                unsigned int *dir1, unsigned int *dir2)
{
   unsigned int aux,_sa,_sb;

   _sa=sa&m;
   _sb=sb&m;
   aux=_sa&_sb;

   *dir1=_sa&(~aux);
   *dir2=_sa;

   return 0;
}

/* Busca todas las direcciones
*/
int MAP_S_busqueda_asociativa_multiple_n(MAP_S_ASOCIATIVO *s,
                                         MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                         MAP_S_DATO *d,
                                         unsigned int acota_m,//m scara
                                         unsigned int acota_d,//dato
                                         unsigned int _bit,   //auxiliar
                                         unsigned int m,
                                         int q)
{
   int caso,i;
   unsigned int _bit_aux,aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1;

   ep_p1=d->ep;
   if(ep_p1->nivel<=ep_p->nivel) ep=ep_p1;
   else ep=ep_p;

   //principal
   sa=MAP_S_ba_2_acotado_n(ep,d,acota_m,acota_d,q);
   caso=MAP_S_calcula_el_caso_de_sa_1(sa.sa,sa.sb,m);//calcula casos (2,3,4)
   
   if(caso==2){//una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
   }
   else if(caso==4){//dos o mas
    aux=sa.sa&sa.sb&m;
    for(_bit_aux=_bit,i=0;(i<32)&&(!(_bit_aux&aux));i++,_bit_aux>>=1);

    MAP_S_busqueda_asociativa_multiple_n(s,ep,d,acota_m|_bit_aux,
                                                acota_d         ,_bit_aux,m,q);
    MAP_S_busqueda_asociativa_multiple_n(s,ep,d,acota_m|_bit_aux,
                                                acota_d|_bit_aux,_bit_aux,m,q);
   }

   return 0;
}

/* Busca todas las direcciones
*/
int MAP_S_busqueda_asociativa_multiple_max_n(
                                       MAP_S_ASOCIATIVO *s,
                                       MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                       MAP_S_DATO *d,
                                       unsigned int acota_m,//m scara
                                       unsigned int acota_d,//dato
                                       unsigned int _bit,   //auxiliar
                                       unsigned int m,
                                       int q,
                                       int max,
                                       int *cont_max)
{
   int caso,i;
   unsigned int _bit_aux,aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1;

   if((*cont_max)>=max) return 0;
   ep_p1=d->ep;
   if(ep_p1->nivel<=ep_p->nivel) ep=ep_p1;
   else ep=ep_p;

   //principal
   sa=MAP_S_ba_2_acotado_n(ep,d,acota_m,acota_d,q);
   caso=MAP_S_calcula_el_caso_de_sa_1(sa.sa,sa.sb,m);//calcula casos (2,3,4)
   if(caso==2){//una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    (*cont_max)++;
   }
   else if(caso==4){//dos o mas
    aux=sa.sa&sa.sb&m;
    for(_bit_aux=_bit,i=0;(i<32)&&(!(_bit_aux&aux));i++,_bit_aux>>=1);

    MAP_S_busqueda_asociativa_multiple_max_n(s,ep,d,acota_m|_bit_aux,
                                                    acota_d         ,
                                                    _bit_aux,m,q,max,cont_max);
    MAP_S_busqueda_asociativa_multiple_max_n(s,ep,d,acota_m|_bit_aux,
                                                    acota_d|_bit_aux,
                                                    _bit_aux,m,q,max,cont_max);
   }

   return 0;
}

/**/
unsigned int calcula_bit_inicial_para_la_busqueda_asociativa(
                            MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                            unsigned int sa, unsigned int sb, unsigned int m)
{
   int i;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;
   unsigned int tp2,aux;

   ep_p=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   tp2=ep_p->map->t_p_2;
   aux=sa&sb&m;

   for(i=0;(i<32)&&(!(aux&tp2));i++,tp2>>=1);
   
   return tp2;
}

/* FUNCION UTILIZABLE
  B£squeda asociativa (encuentra todos los casos determinables)
 Salida:
 ------

 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de ¡ndices
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *d, int q)
{
   unsigned int m,dir1,dir2;
   unsigned int _bit;
   int caso,caso_aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_ASOCIATIVO *s;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1;

   ep_p1=d->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep=ep_p1;
   else ep=n_ep;

   s=(MAP_S_ASOCIATIVO *)calloc(1,sizeof(MAP_S_ASOCIATIVO));
   if(s==NULL) return NULL;
   MAP_S_inicializa_pila_asociativa(s);

   //principal
   sa=MAP_S_ba_2_n(ep,d,q);

   m=MAP_S_calcula_mascara_max(ep);
   caso=MAP_S_calcula_el_caso_de_sa(sa.sa,sa.sb,m);
   
   s->caso=caso;
   if(caso==1){//ninguna direcci¢n
    return s;
   }
   else if(caso==2){// una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
   }
   else if(caso==3){// dos
    MAP_S_calcula_las_dos_direcciones_asociativas(sa.sa,sa.sb,m,&dir1,&dir2);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir1);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir2);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
   }
   else if(caso==4){// dos o mas
    caso_aux=MAP_S_calcula_el_caso_de_sa_indeterminable(ep,sa.sa,sa.sb,m);
    if(caso_aux==5){
     s->caso=caso_aux;
     return s;
    }
    _bit=calcula_bit_inicial_para_la_busqueda_asociativa(ep,sa.sa,sa.sb,m);
    MAP_S_busqueda_asociativa_multiple_n(s,ep,d,_bit,   0,_bit,m,q);
    MAP_S_busqueda_asociativa_multiple_n(s,ep,d,_bit,_bit,_bit,m,q);
   }

   return s;
}

/* FUNCION UTILIZABLE
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa(MAP_S_DATO *d, int q)
{
   return MAP_S_busqueda_asociativa_n(d->ep,d,q);
}

/* FUNCION UTILIZABLE
  B£squeda asociativa, limitada por un m ximo de resultados
 Salida:
 ------

 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de ¡ndices
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_max_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *d, int q, int max)
{
   unsigned int m,dir1,dir2;
   unsigned int _bit;
   int caso,caso_aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_ASOCIATIVO *s;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1;
   int cont_max;

   cont_max=0;
   ep_p1=d->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep=ep_p1;
   else ep=n_ep;

   s=(MAP_S_ASOCIATIVO *)calloc(1,sizeof(MAP_S_ASOCIATIVO));
   if(s==NULL) return NULL;
   MAP_S_inicializa_pila_asociativa(s);

   //principal
   sa=MAP_S_ba_2_n(ep,d,q);

   m=MAP_S_calcula_mascara_max(ep);
   caso=MAP_S_calcula_el_caso_de_sa(sa.sa,sa.sb,m);
   s->caso=caso;
   if(caso==1){//ninguna direcci¢n
    return s;
   }
   else if(caso==2){// una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    cont_max++;
   }
   else if(caso==3){// dos
    MAP_S_calcula_las_dos_direcciones_asociativas(sa.sa,sa.sb,m,&dir1,&dir2);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir1);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    cont_max++;
    if(cont_max>=max) return s;
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir2);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    cont_max++;
   }
   else if(caso==4){// dos o mas
    caso_aux=MAP_S_calcula_el_caso_de_sa_indeterminable(ep,sa.sa,sa.sb,m);
    if(caso_aux==5){
     s->caso=caso_aux;
     return s;
    }
    _bit=calcula_bit_inicial_para_la_busqueda_asociativa(ep,sa.sa,sa.sb,m);
    MAP_S_busqueda_asociativa_multiple_max_n(s,ep,d,_bit,   0,_bit,m,q,max,&cont_max);
    MAP_S_busqueda_asociativa_multiple_max_n(s,ep,d,_bit,_bit,_bit,m,q,max,&cont_max);
   }

   return s;
}

/* FUNCION UTILIZABLE
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_max(MAP_S_DATO *d, int q, int max)
{
   return MAP_S_busqueda_asociativa_max_n(d->ep,d,q,max);
}


/* FUNCION UTILIZABLE
  B£squeda asociativa (encuentra todos los casos determinados)
 Salida:
 ------

 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de ¡ndices
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_det_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *d, int q)
{
   unsigned int m,dir1,dir2;
   unsigned int _bit;
   int caso,caso_aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_ASOCIATIVO *s;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1;

   ep_p1=d->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep=ep_p1;
   else ep=n_ep;

   s=(MAP_S_ASOCIATIVO *)calloc(1,sizeof(MAP_S_ASOCIATIVO));
   if(s==NULL) return NULL;
   MAP_S_inicializa_pila_asociativa(s);

   //principal
   sa=MAP_S_ba_2_n(ep,d,q);

   m=MAP_S_calcula_mascara_max(ep);
   caso=MAP_S_calcula_el_caso_de_sa(sa.sa,sa.sb,m);
   s->caso=caso;
   if(caso==1){//ninguna direcci¢n
    return s;
   }
   else if(caso==2){// una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
   }
   else if(caso==3){// dos
    MAP_S_calcula_las_dos_direcciones_asociativas(sa.sa,sa.sb,m,&dir1,&dir2);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir1);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir2);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
   }
   else if(caso==4){// dos o mas
    caso_aux=MAP_S_calcula_el_caso_de_sa_indeterminable(ep,sa.sa,sa.sb,m);
    if(caso_aux==5){
     s->caso=caso_aux;
     return s;
    }
    //_bit=calcula_bit_inicial_para_la_busqueda_asociativa(ep,sa.sa,sa.sb,m);
    //MAP_S_busqueda_asociativa_multiple_n(s,ep,d,_bit,   0,_bit,m,q);
    //MAP_S_busqueda_asociativa_multiple_n(s,ep,d,_bit,_bit,_bit,m,q);
   }

   return s;
}

/* FUNCION UTILIZABLE
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_det(MAP_S_DATO *d, int q)
{
   return MAP_S_busqueda_asociativa_det_n(d->ep,d,q);
}


/* FUNCION UTILIZABLE
  B£squeda asociativa por casos (encuentra todos los casos determinados)
 Salida: caso
 ------
 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de ¡ndices
*/
int MAP_S_busqueda_asociativa_caso_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                     MAP_S_DATO *d, int q)
{
   unsigned int m;
   int caso,caso_aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1;

   ep_p1=d->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep=ep_p1;
   else ep=n_ep;

   //principal
   sa=MAP_S_ba_2_n(ep,d,q);

   m=MAP_S_calcula_mascara_max(ep);
   caso=MAP_S_calcula_el_caso_de_sa(sa.sa,sa.sb,m);
   if(caso==4){// dos o mas
    caso_aux=MAP_S_calcula_el_caso_de_sa_indeterminable(ep,sa.sa,sa.sb,m);
    if(caso_aux==5) caso=caso_aux;
   }
   
   return caso;
}

/* FUNCION UTILIZABLE
*/
int MAP_S_busqueda_asociativa_caso(MAP_S_DATO *d, int q)
{
   return MAP_S_busqueda_asociativa_caso_n(d->ep,d,q);
}














//-------------------------------------------------------------------
//          RESUELVE LOS CASOS DE BéSQUEDA INDETERMINABLES
//-------------------------------------------------------------------
//-------------------------------------------------------------------


/*
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_c_n(
                                      MAP *map,
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *a,
                                      int q)
{
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   unsigned int spc_dato,spc_dir;

   //   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   //   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   //proceso principal
   return MAP_S_ba_s(map,spc_dato,spc_dir,&fd_a,q);
}

/* Hace una b£squeda asociativa.
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_c_2(MAP *map, MAP_S_DATO *a, int q)
{
   return MAP_S_ba_2_c_n(map,a->ep,a,q);
}

/*
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_acotado_c_n(
                                      MAP *map,
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *a,
                                      unsigned int acota_m,//m scara
                                      unsigned int acota_d,//dato
                                      int q)
{
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   unsigned int spc_dato,spc_dir;

   //   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACIàN SàLO PARA PUNTO FIJO
   //   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   //proceso principal
   return MAP_S_ba_s_acotado(map,spc_dato,spc_dir,&fd_a,acota_m,acota_d,q);
}

/* Hace una b£squeda asociativa.
*/
struct SALIDA_ASOCIATIVA MAP_S_ba_2_acotado_c(MAP *map,
                                              MAP_S_DATO *a,
                                              unsigned int acota_m,//m scara
                                              unsigned int acota_d,//dato
                                              int q)
{
   return MAP_S_ba_2_acotado_c_n(map,a->ep,a,acota_m,acota_d,q);
}


/* Busca todas las direcciones
*/
int MAP_S_busqueda_asociativa_multiple_c_n(
                                       MAP *map,
                                       MAP_S_ASOCIATIVO *s,
                                       MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                       MAP_S_DATO *d,
                                       unsigned int acota_m,//m scara
                                       unsigned int acota_d,//dato
                                       unsigned int _bit,   //auxiliar
                                       unsigned int m,
                                       int q)
{
   int caso,i;
   unsigned int _bit_aux,aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1;
   char c;

   ep_p1=d->ep;
   if(ep_p1->nivel<=ep_p->nivel) ep=ep_p1;
   else ep=ep_p;

   //principal
   sa=MAP_S_ba_2_acotado_c_n(map,ep,d,acota_m,acota_d,q);
   caso=MAP_S_calcula_el_caso_de_sa_1(sa.sa,sa.sb,m);//calcula casos (2,3,4)
   
   if(caso==2){//una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
   }
   else if(caso==4){//dos o mas
    aux=sa.sa&sa.sb&m;
    for(_bit_aux=_bit,i=0;(i<32)&&(!(_bit_aux&aux));i++,_bit_aux>>=1);

    MAP_S_busqueda_asociativa_multiple_c_n(map,s,ep,d,
                                           acota_m|_bit_aux,
                                           acota_d         ,_bit_aux,m,q);
    MAP_S_busqueda_asociativa_multiple_c_n(map,s,ep,d,
                                           acota_m|_bit_aux,
                                           acota_d|_bit_aux,_bit_aux,m,q);
   }

   return 0;
}

/* Busca todas las direcciones
*/
int MAP_S_busqueda_asociativa_multiple_max_c_n(
                                       MAP *map,
                                       MAP_S_ASOCIATIVO *s,
                                       MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                       MAP_S_DATO *d,
                                       unsigned int acota_m,//m scara
                                       unsigned int acota_d,//dato
                                       unsigned int _bit,   //auxiliar
                                       unsigned int m,
                                       int q,
                                       int max,
                                       int *cont_max)
{
   int caso,i;
   unsigned int _bit_aux,aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1;

   if((*cont_max)>=max) return 0;
   ep_p1=d->ep;
   if(ep_p1->nivel<=ep_p->nivel) ep=ep_p1;
   else ep=ep_p;

   //principal
   sa=MAP_S_ba_2_acotado_c_n(map,ep,d,acota_m,acota_d,q);
   caso=MAP_S_calcula_el_caso_de_sa_1(sa.sa,sa.sb,m);//calcula casos (2,3,4)
   if(caso==2){//una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    (*cont_max)++;
   }
   else if(caso==4){//dos o mas
    aux=sa.sa&sa.sb&m;
    for(_bit_aux=_bit,i=0;(i<32)&&(!(_bit_aux&aux));i++,_bit_aux>>=1);

    MAP_S_busqueda_asociativa_multiple_max_c_n(map,s,ep,d,
                                               acota_m|_bit_aux,
                                               acota_d         ,
                                               _bit_aux,m,q,max,cont_max);
    MAP_S_busqueda_asociativa_multiple_max_c_n(map,s,ep,d,
                                               acota_m|_bit_aux,
                                               acota_d|_bit_aux,
                                               _bit_aux,m,q,max,cont_max);
   }

   return 0;
}


/**/
int MAP_S_calcula_map_medio(MAP *map, MAP *sub_map1, MAP *sub_map2)
{
   unsigned int i_b_i,i_b_s,bloque_medio1,bloque_medio2;
   int tam;
   
   *sub_map1=*sub_map2=*map;
   if(map->bloque<=1) return 1;
   
   bloque_medio1=map->bloque/2;
   sub_map1->bloque=bloque_medio1;
   tam=map->t_p_2*bloque_medio1;
   sub_map1->t_b_2=tam;
   sub_map1->i_b_s2=sub_map1->i_b_i+tam;
   sub_map1->i_b_s=sub_map1->i_b_i+tam-1;
   
   bloque_medio2=map->bloque-bloque_medio1;
   sub_map2->bloque=bloque_medio2;
   tam=map->t_p_2*bloque_medio2;
   sub_map2->t_b_2=tam;
   sub_map2->i_b_i=sub_map1->i_b_s2;

   return 0;
}

/**/
int MAP_S_busqueda_asociativa_c2_n(MAP *map,
                                   MAP_S_ASOCIATIVO *s,
                                   MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *d, int q)
{
   unsigned int m,dir1,dir2;
   unsigned int _bit;
   int caso,caso_aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1;
   MAP sub_map1,sub_map2;

   ep_p1=d->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep=ep_p1;
   else ep=n_ep;

   //principal
   sa=MAP_S_ba_2_c_n(map,ep,d,q);

   m=MAP_S_calcula_mascara_max(ep);
   caso=MAP_S_calcula_el_caso_de_sa(sa.sa,sa.sb,m);
   if(caso==1){//ninguna direcci¢n
    return 0;
   }
   else if(caso==2){// una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
   }
   else if(caso==3){// dos
    MAP_S_calcula_las_dos_direcciones_asociativas(sa.sa,sa.sb,m,&dir1,&dir2);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir1);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir2);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
   }
   else if(caso==4){// dos o mas
    caso_aux=MAP_S_calcula_el_caso_de_sa_indeterminable(ep,sa.sa,sa.sb,m);
    if(caso_aux==5){
     if(MAP_S_calcula_map_medio(map,&sub_map1,&sub_map2)) return 1;
     MAP_S_busqueda_asociativa_c2_n(&sub_map1,s,n_ep,d,q);
     MAP_S_busqueda_asociativa_c2_n(&sub_map2,s,n_ep,d,q);
     return 0;
    }
    _bit=calcula_bit_inicial_para_la_busqueda_asociativa(ep,sa.sa,sa.sb,m);
    MAP_S_busqueda_asociativa_multiple_c_n(map,s,ep,d,_bit,   0,_bit,m,q);
    MAP_S_busqueda_asociativa_multiple_c_n(map,s,ep,d,_bit,_bit,_bit,m,q);
   }

   return 0;
}

/**/
int MAP_S_busqueda_asociativa_max_c2_n(MAP *map,
                                   MAP_S_ASOCIATIVO *s,
                                   MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *d, int q,
                                   int max,
                                   int *cont_max)
{
   unsigned int m,dir1,dir2;
   unsigned int _bit;
   int caso,caso_aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1;
   MAP sub_map1,sub_map2;

   if((*cont_max)>=max) return 0;
   ep_p1=d->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep=ep_p1;
   else ep=n_ep;

   //principal
   sa=MAP_S_ba_2_c_n(map,ep,d,q);

   m=MAP_S_calcula_mascara_max(ep);
   caso=MAP_S_calcula_el_caso_de_sa(sa.sa,sa.sb,m);
   if(caso==1){//ninguna direcci¢n
    return 0;
   }
   else if(caso==2){// una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    (*cont_max)++;
   }
   else if(caso==3){// dos
    MAP_S_calcula_las_dos_direcciones_asociativas(sa.sa,sa.sb,m,&dir1,&dir2);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir1);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    (*cont_max)++;
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir2);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    (*cont_max)++;
   }
   else if(caso==4){// dos o mas
    caso_aux=MAP_S_calcula_el_caso_de_sa_indeterminable(ep,sa.sa,sa.sb,m);
    if(caso_aux==5){
     if(MAP_S_calcula_map_medio(map,&sub_map1,&sub_map2)) return 1;
     MAP_S_busqueda_asociativa_max_c2_n(&sub_map1,s,n_ep,d,q,max,cont_max);
     MAP_S_busqueda_asociativa_max_c2_n(&sub_map2,s,n_ep,d,q,max,cont_max);
     return 0;
    }
    _bit=calcula_bit_inicial_para_la_busqueda_asociativa(ep,sa.sa,sa.sb,m);
    MAP_S_busqueda_asociativa_multiple_max_c_n(map,s,ep,d,_bit,   0,_bit,m,q,max,cont_max);
    MAP_S_busqueda_asociativa_multiple_max_c_n(map,s,ep,d,_bit,_bit,_bit,m,q,max,cont_max);
   }

   return 0;
}


/* FUNCION UTILIZABLE
  B£squeda asociativa completa (encuentra todos los casos)
 Salida:
 ------
 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de ¡ndices
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_c_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *d, int q)
{
   unsigned int m,dir1,dir2;
   unsigned int _bit;
   int caso,caso_aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_ASOCIATIVO *s;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1,*ep_p;
   MAP *map,sub_map1,sub_map2;

   ep_p1=d->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep=ep_p1;
   else ep=n_ep;

   s=(MAP_S_ASOCIATIVO *)calloc(1,sizeof(MAP_S_ASOCIATIVO));
   if(s==NULL) return NULL;
   MAP_S_inicializa_pila_asociativa(s);

   ep_p=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   map=ep_p->map;
   //principal
   sa=MAP_S_ba_2_c_n(map,ep,d,q);

   m=MAP_S_calcula_mascara_max(ep);
   caso=MAP_S_calcula_el_caso_de_sa(sa.sa,sa.sb,m);
   s->caso=caso;
   if(caso==1){//ninguna direcci¢n
    return s;
   }
   else if(caso==2){// una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
   }
   else if(caso==3){// dos
    MAP_S_calcula_las_dos_direcciones_asociativas(sa.sa,sa.sb,m,&dir1,&dir2);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir1);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir2);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
   }
   else if(caso==4){// dos o mas
    caso_aux=MAP_S_calcula_el_caso_de_sa_indeterminable(ep,sa.sa,sa.sb,m);
    if(caso_aux==5){
     s->caso=caso_aux;
     if(MAP_S_calcula_map_medio(map,&sub_map1,&sub_map2)) return s;
     MAP_S_busqueda_asociativa_c2_n(&sub_map1,s,n_ep,d,q);
     MAP_S_busqueda_asociativa_c2_n(&sub_map2,s,n_ep,d,q);
     return s;
    }
    _bit=calcula_bit_inicial_para_la_busqueda_asociativa(ep,sa.sa,sa.sb,m);
    MAP_S_busqueda_asociativa_multiple_c_n(map,s,ep,d,_bit,   0,_bit,m,q);
    MAP_S_busqueda_asociativa_multiple_c_n(map,s,ep,d,_bit,_bit,_bit,m,q);
   }

   return s;
}

/* FUNCION UTILIZABLE
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_c(MAP_S_DATO *d, int q)
{
   return MAP_S_busqueda_asociativa_c_n(d->ep,d,q);
}


/* FUNCION UTILIZABLE
  B£squeda asociativa, limitada por un m ximo de resultados
 Salida:
 ------

 d: variable
 q: numero entero a comparar (1 o 0)
 s: salida, en forma de pila de ¡ndices
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_max_c_n(
                                      MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                      MAP_S_DATO *d, int q, int max)
{
   unsigned int m,dir1,dir2;
   unsigned int _bit;
   int caso,caso_aux;
   struct SALIDA_ASOCIATIVA sa;
   MAP_S_ASOCIATIVO *s;
   MAP_S_INDICES_ASOCIATIVOS *pi_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_p1,*ep_p;
   int cont_max;
   MAP *map,sub_map1,sub_map2;

   cont_max=0;
   ep_p1=d->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep=ep_p1;
   else ep=n_ep;

   s=(MAP_S_ASOCIATIVO *)calloc(1,sizeof(MAP_S_ASOCIATIVO));
   if(s==NULL) return NULL;
   MAP_S_inicializa_pila_asociativa(s);

   ep_p=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   map=ep_p->map;
   //principal
   sa=MAP_S_ba_2_c_n(map,ep,d,q);

   m=MAP_S_calcula_mascara_max(ep);
   caso=MAP_S_calcula_el_caso_de_sa(sa.sa,sa.sb,m);
   s->caso=caso;
   if(caso==1){//ninguna direcci¢n
    return s;
   }
   else if(caso==2){// una
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,sa.sa);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    cont_max++;
   }
   else if(caso==3){// dos
    MAP_S_calcula_las_dos_direcciones_asociativas(sa.sa,sa.sb,m,&dir1,&dir2);
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir1);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    cont_max++;
    if(cont_max>=max) return s;
    pi_aux=MAP_S_crea_un_elemento_de_pila_asociativa(ep,dir2);
    MAP_S_agrega_un_elemento_a_la_pila_asociativa(s,pi_aux);
    cont_max++;
   }
   else if(caso==4){// dos o mas
    caso_aux=MAP_S_calcula_el_caso_de_sa_indeterminable(ep,sa.sa,sa.sb,m);
    if(caso_aux==5){
     s->caso=caso_aux;
     if(MAP_S_calcula_map_medio(map,&sub_map1,&sub_map2)) return s;
     MAP_S_busqueda_asociativa_max_c2_n(&sub_map1,s,n_ep,d,q,max,&cont_max);
     MAP_S_busqueda_asociativa_max_c2_n(&sub_map2,s,n_ep,d,q,max,&cont_max);
     return s;
    }
    _bit=calcula_bit_inicial_para_la_busqueda_asociativa(ep,sa.sa,sa.sb,m);
    MAP_S_busqueda_asociativa_multiple_max_c_n(map,s,ep,d,_bit,   0,_bit,m,q,max,&cont_max);
    MAP_S_busqueda_asociativa_multiple_max_c_n(map,s,ep,d,_bit,_bit,_bit,m,q,max,&cont_max);
   }

   return s;
}

/* FUNCION UTILIZABLE
*/
MAP_S_ASOCIATIVO *MAP_S_busqueda_asociativa_max_c(MAP_S_DATO *d, int q, int max)
{
   return MAP_S_busqueda_asociativa_max_c_n(d->ep,d,q,max);
}


/* FUNCION UTILIZABLE
 Cambia los ¡ndices de los niveles de la variable, por medio
 de un resultado asociativo
*/
int MAP_S_cambia_indice_asociativo(MAP_S_DATO *d,
                                   MAP_S_INDICES_ASOCIATIVOS *ind)
{
   int i;

   for(i=0;(i<ind->n_ind_m)&&(i<(d->ep->nivel-1));i++){
    MAP_S_cambia_indice_de_variable(2+i,d,ind->ind_m[i]);
   }

   return 0;
}

/* FUNCION UTILIZABLE
 Elimina todos los ¡ndices asociativos
*/
int MAP_S_libera_indices_asociativos(MAP_S_ASOCIATIVO *s)
{
   MAP_S_INDICES_ASOCIATIVOS *aux1,*aux2;

   if(s->primero==NULL) return 0;
   aux1=s->primero->sig;
   aux2=s->primero;
   free(aux2);
   while(aux1!=NULL){
    aux2=aux1->sig;
    free(aux1);
    aux1=aux2;
   }
   free(s);

   return 0;
}


/***********************************************************
               FUNCIONES COMPLEMENTARIAS
************************************************************/

/* FUNCION UTILIZABLE
 Devuelve la cantidad total de resultados
 c_r_a: cantidad de resultados asociativos
*/
int MAP_S_c_r_a(MAP_S_ASOCIATIVO *s)
{
   if(s==NULL) return 0;
   return s->n_e;
}

/* FUNCION UTILIZABLE
 Resetea la extracci¢n de resultados
 r_e_r: Resetea la extracci¢n de resultados
*/
int MAP_S_r_e_r(MAP_S_ASOCIATIVO *s)
{
   if(s==NULL) return 1;
   s->actual=s->primero;

   return 0;
}

/* FUNCION UTILIZABLE
 Extrae un resultado y carga el siguiente
 e_r: extrae un resultado
*/
MAP_S_INDICES_ASOCIATIVOS *MAP_S_e_r(MAP_S_ASOCIATIVO *s)
{
   MAP_S_INDICES_ASOCIATIVOS *aux;
   
   if(s==NULL) return NULL;
   aux=s->actual;
   if(aux==NULL) return NULL;
   s->actual=aux->sig;

   return aux;
}

/* FUNCION UTILIZABLE
 Lee un resultado asociativo, en coma flotante
 l_r_a: lee resultado asociativo
*/
long double MAP_S_l_r_a(MAP_S_DATO *a, MAP_S_INDICES_ASOCIATIVOS *r)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// principal

   ep=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   MAP_S_cambia_indice_asociativo(a,r);

   return MAP_S_lee_flot_serie_n(ep,a,r->ind_p);
}


/*
---------------------------------------------------------------------
---------------------------------------------------------------------
---------------------------------------------------------------------
---------------------------------------------------------------------
*/

#endif

