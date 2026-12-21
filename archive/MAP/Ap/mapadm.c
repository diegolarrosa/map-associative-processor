/*****************************************************************************

                     PROTOTIPOS DE FUNCIONES PARA LA
                     ADMINISTRACIÓN DE LA
                     MEMORIA ASOCIATIVA

Autor: Diego Gerardo Larrosa
Fecha:  02-07-04
*****************************************************************************/

#include<map/map2.c>
#include "map/ap/mapadm.h"

int calcula_valor_minimo_potencia_de_dos(int n)
{
   int i,aux;

   for(i=0;i<32;i++) if((1<<i)>=n) break;
   aux=1<<i;

   return aux;
}

/* Inicializa valores de destribuci¢n compleja */
int inicializa_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep, int t_ep)
{
   //tama¤o del elemento de procesamiento (potencia de dos)
   ep->t_ep_2=calcula_valor_minimo_potencia_de_dos(t_ep);
   ep->cont_i=0;
   ep->sp_dato=0;
   ep->sp_dir=0;
   ep->p=NULL;

   return 0;
}

int calcula_mascara_dc(int mascara, int n_2)
{
   int i,j,aux;

   for(i=0;i<32;i++) if((1<<i)>mascara) break;
   aux=0;
   for(j=0;j<32;j++){
    if((1<<j)>=n_2) break;
    aux|=1<<i;
    i++;
   }

   return aux;
}

int crea_dc_2_MAP(MAP_DISTRIBUCION_COMPLEJA *p, int cont_i, int n_2)
{
   int indice;
   
   if(p->p==NULL){
    p->p=(MAP_DISTRIBUCION_COMPLEJA *)malloc(sizeof(MAP_DISTRIBUCION_COMPLEJA));
    if(p->p==NULL) return -1;

    p->p->p=NULL;
    indice=p->p->i=cont_i;
    p->p->n_2=n_2;
    p->p->m=calcula_mascara_dc(p->m,n_2);
   }
   else indice=crea_dc_2_MAP(p->p,cont_i,n_2);

   return indice;
}

/* crea un elemento de distribuci¢n compleja */
int crea_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep, int n)
{
   int n_2;//numero en potencia de dos
   int indice;

   //no se pueden crear elementos de distribuci¢n compleja
   //menores a dos
   if(n<2) return -2;
   n_2=calcula_valor_minimo_potencia_de_dos(n);
   if(ep->p==NULL){
    ep->p=(MAP_DISTRIBUCION_COMPLEJA *)malloc(sizeof(MAP_DISTRIBUCION_COMPLEJA));
    if(ep->p==NULL) return -1;

    ep->p->p=NULL;
    indice=ep->p->i=ep->cont_i;
    ep->p->n_2=n_2;
    ep->p->m=calcula_mascara_dc(ep->t_ep_2,n_2);
   }
   else indice=crea_dc_2_MAP(ep->p,ep->cont_i,n_2);

   if(indice<0) return indice;
   
   (ep->cont_i)++;

   return indice;
}


MAP_DISTRIBUCION_COMPLEJA *busca_elemento_de_distribucion_compleja(
                                  MAP_DISTRIBUCION_COMPLEJA *p,
                                  int indice)
{
   MAP_DISTRIBUCION_COMPLEJA *aux;

   if(p==NULL) return NULL;
   if(p->i==indice) return p;
   else aux=busca_elemento_de_distribucion_compleja(p->p,indice);
   
   return aux;
}

/* cambia valores de distribuci¢n compleja */
int cambia_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
                  int indice,// indice de la estructura a procesar
                  int sel_dato,// (MAP_NO_SEL_DC, MAP_SEL_DC)
                  int sel_dir)// ¡ndice del arreglo
{
   int i,sp_dir;
   MAP_DISTRIBUCION_COMPLEJA *p;

   p=busca_elemento_de_distribucion_compleja(ep->p,indice);
   if(p==NULL) return -1;
   //reset
   ep->sp_dato&=~p->m;// deselecciona todos
   ep->sp_dir&=~p->m;// ¡ndice al principio
   
   if(sel_dato==MAP_SEL_DC) ep->sp_dato|=p->m;//selecciona todos
   sp_dir=sel_dir;
   for(i=0;i<32;i++) {
    if((p->m)&(1<<i)) break;
    sp_dir=sp_dir<<1;
   }
   sp_dir&=p->m;
   ep->sp_dir|=sp_dir;

   return 0;
}

/* cambia valores de distribuci¢n compleja, con variables externas */
int cambia_dc_ve_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
                  unsigned int *sp_dato,
                  unsigned int *sp_dir,
                  int indice,// indice de la estructura a procesar
                  int sel_dato,// (MAP_NO_SEL_DC, MAP_SEL_DC)
                  int sel_dir)// ¡ndice del arreglo
{
   int i,_sp_dir;
   MAP_DISTRIBUCION_COMPLEJA *p;

   p=busca_elemento_de_distribucion_compleja(ep->p,indice);
   if(p==NULL) return -1;
   //reset
   (*sp_dato)&=~p->m;// deselecciona todos
   (*sp_dir)&=~p->m;// ¡ndice al principio
   
   if(sel_dato==MAP_SEL_DC) (*sp_dato)|=p->m;//selecciona todos
   _sp_dir=sel_dir;
   for(i=0;i<32;i++) {
    if((p->m)&(1<<i)) break;
    _sp_dir=_sp_dir<<1;
   }
   _sp_dir&=p->m;
   (*sp_dir)|=_sp_dir;

   return 0;
}

MAP_DISTRIBUCION_COMPLEJA *busca_ultimo_elemento_de_distribucion_compleja(
                                               MAP_DISTRIBUCION_COMPLEJA *p)
{
   MAP_DISTRIBUCION_COMPLEJA *u_p;

   if(p->p==NULL) return p;
   u_p=busca_ultimo_elemento_de_distribucion_compleja(p->p);

   return u_p;
}

/* calcula el tama¤o de la palabra, a partir de la distribuci¢n compleja */
int calcula_palabra_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep)
{
   int t_2;
   int i,q;
   MAP_DISTRIBUCION_COMPLEJA *u_p;

   if(ep->p==NULL) return ep->t_ep_2;
   u_p=busca_ultimo_elemento_de_distribucion_compleja(ep->p);
   q=0;
   for(i=0;i<32;i++) {
    if(u_p->m&(1<<i)) q=1;
    else if(q) break;
   }
   i--;
   t_2=1<<i;
   
   return t_2;
}

