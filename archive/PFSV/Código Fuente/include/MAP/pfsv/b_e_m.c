#ifndef __B_E_M__
#define __B_E_M__

#include "stdio.h"
#include "stdlib.h"

//001‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ
//        SISTEMA PARA ASIGNAR, LIBERAR y BUSCAR ERRORES EN MEMORIA
struct ARREGLO_DE_PUNTEROS{//contiene todos los punteros asignados con calloc y malloc
                long int  numero_de_elementos;//m†xima n£mero de °ndices de la memoria
                void     *p;
                struct ARREGLO_DE_PUNTEROS *a;
                
} ARREGLO_DE_PUNTEROS;

struct ARREGLO_DE_PUNTEROS arreglo_de_punteros, *arreglo_de_punteros_ultimo;

// Declaraci¢n de funciones
int busca_error_de_memoria(void *p, int i, const char *cad);
int inicializa_arreglo_de_punteros_2();
int inicializa_arreglo_de_punteros();
//    _calloc(       n1, sizeof(..), "");
void *_calloc(size_t n1, size_t n2, const char *cad);
void *_malloc(size_t n, const char *cad);

//1: habilita la busqueda de errores, 0:no habilita
#define BUSCAERRORES_EN_MEMORIA  1

#if BUSCAERRORES_EN_MEMORIA
 #define B_E_M(a,b,c) busca_error_de_memoria(a,b,c) 
#else
 #define B_E_M(a,b,c)
#endif

int busca_error_de_memoria(void *p, int i, const char *cad)
{
   struct ARREGLO_DE_PUNTEROS *a,*aux;
   
   if(i<0){
    fprintf(stderr,"\nERROR: °ndice negativo: %d",i);
    exit(1);
   }
   //inicio
   a=&arreglo_de_punteros;
   //busca el puntero
   while(a->a!=NULL)
        {
         if(a->p==p){
          if(i>=a->numero_de_elementos){
           fprintf(stderr,"\nERROR: desborde de °ndice:");
           fprintf(stderr,"\n °ndice:%d, numero_de_elementos:%d",
                          i,a->numero_de_elementos);
           fprintf(stderr,"\n \"%s\"\n\n",cad);
           exit(1);
          }
          return 0;//no hay error
         }
         //busca el siguiente
         aux=a->a;
         a=aux->a;
        }
   //no se encontr¢ el puntero
   return 1;
}

int inicializa_arreglo_de_punteros_2()
{
   arreglo_de_punteros_ultimo->numero_de_elementos=0;
   arreglo_de_punteros_ultimo->p=NULL;
   arreglo_de_punteros_ultimo->a=NULL;
   
   return 0;
}

int inicializa_arreglo_de_punteros()
{
   arreglo_de_punteros_ultimo=&arreglo_de_punteros;
   inicializa_arreglo_de_punteros_2();
   
   return 0;
}

void *_calloc(size_t n1, size_t n2, const char *cad)
{
   void *p;
   struct ARREGLO_DE_PUNTEROS *a;
   
   p=calloc(n1,n2);
   if(p==NULL){
    fprintf(stderr,"\nERROR:sin memoria: %s",cad);
    exit(1);
   }
   a=arreglo_de_punteros_ultimo;
   a->numero_de_elementos=n1;
   a->p=p;
   a->a=calloc(1,sizeof(struct ARREGLO_DE_PUNTEROS));
   if(a->a==NULL){
    fprintf(stderr,"\nERROR:sin memoria arreglo: %s",cad);
    exit(1);
   }
   arreglo_de_punteros_ultimo=a->a;
   inicializa_arreglo_de_punteros_2();

   return p;
}

void *_malloc(size_t n, const char *cad)
{
   void *p;
   struct ARREGLO_DE_PUNTEROS *a;
   
   p=malloc(n);
   if(p==NULL){
    fprintf(stderr,"\nERROR:sin memoria: %s",cad);
    exit(1);
   }
   a=arreglo_de_punteros_ultimo;
   a->numero_de_elementos=n;
   a->p=p;
   a->a=calloc(1,sizeof(struct ARREGLO_DE_PUNTEROS));
   if(a->a==NULL){
    fprintf(stderr,"\nERROR:sin memoria arreglo: %s",cad);
    exit(1);
   }
   arreglo_de_punteros_ultimo=a->a;
   inicializa_arreglo_de_punteros_2();

   return p;
}

//001‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ‹ﬂ
#endif
