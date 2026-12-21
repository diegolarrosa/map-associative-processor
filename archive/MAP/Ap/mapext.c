/*****************************************************************************
                   EXTENSIÓN DEL SISTEMA DE SIMULACIàN
                   DE LA MEMORIA ASOCIATIVA

Autor: Diego Gerardo Larrosa
Fecha: 18-10-04
*****************************************************************************/
#ifndef   __MAPEXT__
#define   __MAPEXT__

#include "map/ap/mapext.h"


#ifndef DEFINE_FUNCIONES_DE_EXTENSION_DEL_SISTEMA_MAP

/*  Busca salto m£ltiple ascendente
*/
int MAP_busca_salto_multiple_ascendente(int primer_uno, int salto)
{
   //Completar

   return 0;// no posee salto m£ltiple
}

/*  Busca salto m£ltiple descendente
*/
int MAP_busca_salto_multiple_descendente(int primer_uno, int salto)
{
   //Completar

   return 0;// no posee salto m£ltiple
}


/* Busca en el sistema, el ¡ndice del mayor salto en cascada que
se inicia en 'desde', sin pasar a 'hasta' */
int MAP_busca_maximo_salto_en_cascada(
                 int *desde,// direcci¢n por patr¢n de inicio
                 int hasta, // direcci¢n por patr¢n final
                 int dto)   // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n
{//Devuelve el ¡ndice del salto en cascada
   int i,j,salto,dif;
   int aux1,aux2,q;

   dif=hasta-(*desde);
   if(dif>0){//salto ascendente
    aux1=aux2=0;
    //depende del orden ascendente de los saltos
    for(i=CANTIDAD_DE_SALTOS_MAP-1;i>=0;i--){
     aux1=TIPO_DE_SALTO_MAP(i);
     if(dif>=aux1) break;
    }
    q=0;
    //depende del orden ascendente de los saltos adicionales
    for(j=CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP-1;
        j>=CANTIDAD_DE_SALTOS_MAP;j--){
     aux2=TIPO_DE_SALTO_MAP(j);
     if(dif>=aux2){ q=1; break;}
    }
    if(aux2>aux1){
     if(q){
      salto=j;
      (*desde)+=aux2;
     }
     else{
      salto=i;
      (*desde)+=aux1;
     }
    }
    else{
     salto=i;
     (*desde)+=aux1;
    }
   }
   else{//saltos descendentes
    dif=-dif;// cambia a positivo
    // saltos sim‚tricos
    aux1=aux2=0;
    //depende del orden ascendente de los saltos
    for(i=CANTIDAD_DE_SALTOS_MAP-1;i>=0;i--){
     aux1=TIPO_DE_SALTO_MAP(i);
     if(dif>=aux1) break;
    }
    q=0;
    //depende del orden ascendente de los saltos adicionales
    for(j=CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP-1;
        j>=CANTIDAD_DE_SALTOS_MAP;j--){
     aux2=TIPO_DE_SALTO_MAP(j);
     if(dif>=aux2){ q=1; break;}
    }
    if(aux2>aux1){
     if(q){
      salto=j;
      (*desde)-=aux2;
     }
     else{
      salto=i;
      (*desde)-=aux1;
     }
    }
    else{
     salto=i;
     (*desde)-=aux1;
    }
   }
   
   return salto;
}


/* RECORRIDO CON SALTO
   -------------------

 FUNCIÓN QUE SIRVE PARA TRASLADAR INFORMACIàN DESDE UNA CELDA
A OTRA, CON LA MµSCARA SIEMPRE EN CERO
*/
// Ascendente
int MAP_recorrido_con_salto_ascendente(
                 MAP *map,
                 int desde, // direcci¢n por patr¢n de inicio
                 int hasta, // direcci¢n por patr¢n final
                 int dto,   // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n
                 int primer_uno)
{//Devuelve el ¡ndice del salto en cascada
#if UN_SALTO_EN_CASCADA_MAP == 1
   int j,hasta_mas;

   if(desde>hasta) hasta_mas=hasta+primer_uno;
   else hasta_mas=hasta;
   j=desde;
   j++;
   while(hasta_mas>j){
    _F_MAP(map,6,0, 0, 0,dto,j);
    j++;
   }

   return 0;
#else
   int j,salto,hasta_mas;

   if(desde>hasta) hasta_mas=hasta+primer_uno;
   else hasta_mas=hasta;
   j=desde;
   salto=MAP_busca_maximo_salto_en_cascada(&j,hasta_mas,dto);
   while(hasta_mas>j){
    _F_MAP(map,6,salto, 0, 0,dto,j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,hasta_mas,dto);
   }

   return salto;
#endif
}

// Descendente
int MAP_recorrido_con_salto_descendente(
                 MAP *map,
                 int desde, // direcci¢n por patr¢n de inicio
                 int hasta, // direcci¢n por patr¢n final
                 int dto,   // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n
                 int primer_uno)
{//Devuelve el ¡ndice del salto en cascada
#if UN_SALTO_EN_CASCADA_MAP == 1
   int j;

   if(desde<hasta) j=desde+primer_uno;
   else j=desde;
   j--;
   while(hasta<j){
    _F_MAP(map,2,0, 0, 0,dto,j);
    j--;
   }

   return 0;
#else
   int j,salto;

   if(desde<hasta) j=desde+primer_uno;
   else j=desde;
   salto=MAP_busca_maximo_salto_en_cascada(&j,hasta,dto);
   while(hasta<j){
    _F_MAP(map,2,salto, 0, 0,dto,j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,hasta,dto);
   }

   return salto;
#endif
}


#endif

#endif

