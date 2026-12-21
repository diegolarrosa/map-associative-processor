/*****************************************************************************

                     SIMULACI‡N DE LA MEMORIA ASOCIATIVA
                       CON VARIAS ENTRADA EN CASCADA

Autor: Diego Gerardo Larrosa
Fecha: 03-03-04

MODIFICADO: 16-01-07
MODIFICADO: 17-01-07
MODIFICADO: 01-02-07
MODIFICADO: 15-06-07
*****************************************************************************/
#ifndef   __MAP2_DEF__
#define   __MAP2_DEF__

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "MAP\map2_def.h"





int inicializa_MAP(int tam)
{//FUNCI‡N
   map_g.map=NULL;// inicializa pila ordenada
   map_g.tam=tam; // cantidad m†xima de celdas disponible
   //map_g.min=tam; // para poder ubicar todos los bloques al principio
   inicia_clock();// inicia reloj
   map_g.p=(struct UNIDAD_PALABRA *)calloc( tam, sizeof( struct UNIDAD_PALABRA) );// asigna memoria al arreglo
   if(map_g.p==NULL) return 1;// indica si no hay suficiente memoria

   return 0;
}

CELDA lee_MAP(int dir)// lee en toda la memoria
{
   map_g.clock_5++;
   if( (dir>=0)&&(dir<map_g.tam) )
     return map_g.p[dir].d;

   return 0;
}

int escribe_MAP(int dir, CELDA d)// escribe en toda la memoria
{
   map_g.clock_6++;
   if( (dir>=0)&&(dir<map_g.tam) )
     {
      map_g.p[dir].d=d&MASCARA_DATOS_CELDA_MAP;
      return 0;
     }
   return 1;
}

CELDA lee_bloque_MAP(MAP *map, int dir)
{// Lee en el bloque "map"
   int i;

   map_g.clock_3++;
   i=dir+map->i_b_i;
   if(i<map->i_b_s2)  return lee_MAP( i);

   return 0;
}

int escribe_bloque_MAP(MAP *map, int dir, CELDA d)
{// Escribe en el bloque "map"
   int i;

   map_g.clock_4++;
   i=dir+map->i_b_i;
   if(i<map->i_b_s2)
     {
      if( escribe_MAP( i, d)) return 1;
      return 0;
     }
   return 1;
}

int busca_asignar_MAP_2(MAP *map, MAP *m_m, int tam, int cod_patron)
{  // Funci¢n anidada para asignar y ordenar un bloque de memoria
   int i, j, i_b_s, map_i_b_i, q=0;

   i_b_s=m_m->i_b_s2;
   if(m_m->map!=NULL)
     {
      map_i_b_i=m_m->map->i_b_i;
      for(j=0;j<cod_patron;j++) map_i_b_i&=~(1<<j);
     }
   for(j=0;j<cod_patron;j++)
       if( (i_b_s&(1<<j)) )//indica que no empieza en el patr¢n
          q=1;
   if(q)//corrige el °ndice inferior, con respecto al patr¢n
     { for(j=0;j<cod_patron;j++) i_b_s&=~(1<<j);
       i_b_s+=1<<cod_patron;
     }

   if((m_m->map)==NULL)
     {//ubica en el £ltimo lugar
      if( (i_b_s+tam)<=map_g.tam )
        {
         m_m->map=map;
         return (i_b_s);
        }
      else return 0;
     }
   else
     {//ubica entre medio de dos bloques
      if( (map_i_b_i-i_b_s)>=tam)
        {
         map->map=m_m->map;
         m_m->map=map;
         return (i_b_s);
        }
      if((i=busca_asignar_MAP_2( map, m_m->map, tam, cod_patron))==0)
         return 0;
     }

   return i;
}

MAP *busca_asignar_MAP(int tam, int cod_patron)
{  //  Funci¢n intermedia, para asignar
   MAP *map;
   int i;
   
   map=(MAP *)malloc(sizeof(MAP));
   if(map==NULL) return NULL;
   map->map=NULL;

   if(map_g.map==NULL)
     {//ubica el primer bloque
      if(tam<=map_g.tam)
        {
         map_g.map=map; i=0;
        }
      else return NULL;
     }
   else
     {
      if((map_g.map->i_b_i)>=tam)
        {//ubica al comienzo
         map->map=map_g.map;
         map_g.map=map;
         i=0;
        }
      else//busqueda de una ubicaci¢n
        if((i=busca_asignar_MAP_2(map,map_g.map,tam,cod_patron))==0)
           return NULL;
     }
   map->t_b_2=tam;
   map->i_b_i=i;
   map->i_b_s2=i+tam;
   map->i_b_s=i+tam-1;
     
   return map;
}

MAP *asignar_MAP(int bloque, int patron)
{  //  Esta funci¢n devuelve un puntero a una estructura, que contiene los
   //datos de un bloque de memoria
   MAP *map;
   int i,n1,n2,tam;

   map_g.clock_7++;
   if((bloque<=0)||(patron<=0)) return NULL;// las variables patron y bloque tienen que ser positivos

   for(i=0;i<32;i++)
      {
       n1=1<<i;
       if(n1>=patron) break;
      }
   tam=n1*bloque; // tama§o del nuevo bloque a asignar
   map=busca_asignar_MAP( tam, i);
   if(map==NULL) return NULL;
   map->t_p_2=n1;
   n2=0;
   for(;i<32;i++) n2|=(1<<i);
   map->m_p_2=n2;
   map->bloque=bloque;
   map->patron=patron;
   //   if(map->i_b_i<map_g.min) map_g.min=map->i_b_i;
   
   return map;
}

int libera_memoria_MAP_2(MAP *map, MAP *m_m)
{  //  Funci¢n anidada que busca el puntero de la estructura
   //en la pila ordenada, para liberar el espacio de memoria que se§ala
   MAP *temp;

   map_g.clock_8++;
   if(m_m->map==NULL) return 0;
   if(map==m_m->map)
     {
      temp=m_m->map->map;
      m_m->map=temp;
      free(map);
      return 0;
     }
   libera_memoria_MAP_2( map, m_m->map);

   return 0;
}

/*
int busca_posicion_minima_MAP()
{
   MAP *map;

   map=map_g.map;
   while(map!=NULL){
    if(map->i_b_i<map_g.min) map_g.min=map->i_b_i;
    map=map->map;
   }

   return 0;
}
*/

int libera_memoria_MAP(MAP *map)
{  //  Funci¢n que libera la memoria indicada por el puntero
   MAP *temp;
   //int min;

   if(map==NULL) return 0;
   if(map_g.map==NULL) return 0;
   //min=map->i_b_i;
   if(map==map_g.map)
     {
      temp=map_g.map->map;
      map_g.map=temp;
      free(map);
      //if(min==map_g.min) busca_posicion_minima_MAP();
      return 0;
     }
   libera_memoria_MAP_2( map, map_g.map);
   //if(min==map_g.min) busca_posicion_minima_MAP();
   
   return 0;
}

int libera_memoria_global_MAP()
{  // Funci¢n que libera toda la memoria asignada al sistema
   while( map_g.map!=NULL) libera_memoria_MAP( map_g.map);
   free( map_g.p);
   return 0;
}

int tipo_de_salto_MAP(int codigo_de_salto)
{
   if(codigo_de_salto>=(CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)) return 1;

   switch(codigo_de_salto){
    case 0: return SALTO1_MAP;
    case 1: return SALTO2_MAP;
    case 2: return SALTO3_MAP;
    case 3: return SALTO4_MAP;
    case 4: return SALTO5_MAP;
    case 5: return SALTO6_MAP;
    case 6: return SALTO7_MAP;
    case 7: return SALTO8_MAP;
    case 8: return SALTO9_MAP;
    case 9: return SALTO10_MAP;
    case 10: return SALTO11_MAP;
    case 11: return SALTO12_MAP;
    case 12: return SALTO13_MAP;
    case 13: return SALTO14_MAP;
    case 14: return SALTO15_MAP;
    case 15: return SALTO16_MAP;
    default: return 1;
   }
}

int normaliza_patron_mascara_MAP(MAP *map, int *dato_patron, int *dir_patron)
{  //  Funci¢n para la normalizaci¢n de los datos para la selecci¢n por patr¢n

   //A partir del primer bit de la palabra, rellena al dato con unos.
   (*dato_patron)|=map->m_p_2;

   //Los bits del dato que poseen uno,
   //hacen que los bits de la direcci¢n que se encuentren en la misma
   //posici¢n, sean escritos con cero.
   (*dir_patron)&=~(*dato_patron);

   return 0;
}

int normaliza_patron_MAP(MAP *map, int *dato_patron, int *dir_patron)
{  //  Funci¢n para la normalizaci¢n de los datos para la selecci¢n por patr¢n
   int i;
   int q;

   //A partir del primer bit de la palabra, rellena al dato con unos y
   //a la direcci¢n con ceros.
   q=0;
   for(i=0;i<32;i++)
      {
       if(map->t_p_2&(1<<i)) q=1;
       if(q){ (*dato_patron)|=1<<i; (*dir_patron)&=~(1<<i);}
      }
   //Los bits del dato que poseen uno y se encuentren dentro de la palabra,
   //hacen que los bits de la direcci¢n que se encuentren en la misma
   //posici¢n, sean escritos con cero.
   for(i=0;i<32;i++)
      {
       if((1<<i)<map->t_p_2){
        if((*dato_patron)&(1<<i)) (*dir_patron)&=~(1<<i);
       }
       else break;
      }

   return 0;
}

struct SALIDA_ASOCIATIVA s2_MAP(MAP *map, BYTE codigo_de_operacion,
             int codigo_de_salto, CELDA d, CELDA m,
             int dato_patron, int dir_patron)
{  //   Funci¢n que sirve para simular el funcionamiento de
   //la memoria asociativa para procesar, espec°ficamente
   //en la obtenci¢n de direcciones.
   //   No normaliza
   struct SALIDA_ASOCIATIVA s_a;
   int base,i,ac;
   int incremento_minimo=1;
   int DATO_PATRON, DIR_PATRON;
   CELDA M;

   //normaliza m†scara
   M=m&MASCARA_DATOS_CELDA_MAP;

   s_a.sa=0; s_a.sb=0;
   if((dir_patron<0)||(codigo_de_operacion&0x1))
     {//no corresponde el patr¢n o la instrucci¢n
      return s_a;
     }

   DATO_PATRON=dato_patron;
   DIR_PATRON=dir_patron;

   for(i=0;i<32;i++)
      {
       if((DATO_PATRON&(1<<i))==0) incremento_minimo=2<<i;
       else break;
      }

   map_g.clock_2++;
   // instruccion&0x1 == 0  (funci¢n asociativa)
   base=map->i_b_i;

   //Busca el tipo de salto
   ac=TIPO_DE_SALTO_MAP(codigo_de_salto);

   //Sentido de las entradas en cascada
   if(codigo_de_operacion&0x4) ac=-ac;

   if(codigo_de_operacion&0x2)
     {// analiza el acarreo
      for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
         {
          if(i>=map_g.tam) break;

          if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
          if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s2) )
            {
             map_g.p[i].q=0;
             continue;
            }
          if(map_g.p[i+ac].q)
            if( ((d^(map_g.p[i].d))&M)==0 ) // hay coincidencia
              {
               map_g.p[i].q=1;// para el acarreo
               s_a.sa|=i;
               s_a.sb|=(~i);
              }
            else map_g.p[i].q=0;
          else map_g.p[i].q=0;
         }
     }
   else
     {// no analiza acarreo
      for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
         {
          if(i>=map_g.tam) break;
          
          if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
          if( ((d^(map_g.p[i].d))&M)==0 ) // hay coincidencia
            {
             map_g.p[i].q=1;// para el acarreo
             s_a.sa|=i;
             s_a.sb|=(~i);
            }
          else map_g.p[i].q=0;
         }
     }
   
   return s_a;
}


int f2_MAP(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,
           CELDA d, CELDA m, int dato_patron, int dir_patron)
{  //  Funci¢n para la simulaci¢n de la memoria asociativa para procesar.
   //  No normaliza
   int base,i,ac;
   int incremento_minimo=1;
   int DATO_PATRON, DIR_PATRON;
   CELDA M;

   //normaliza m†scara
   M=m&MASCARA_DATOS_CELDA_MAP;

   if(dir_patron<0)
     {//no corresponde el patr¢n
      return 1;
     }
     
   //Normalizaci¢n del dato y la direcci¢n
   DATO_PATRON=dato_patron;
   DIR_PATRON=dir_patron;

   //obtiene el incremento m°nimo
   for(i=0;i<32;i++)
      {
       if((DATO_PATRON&(1<<i))==0) incremento_minimo=2<<i;
       else break;
      }

   //Mide el tiempo de proceso
   map_g.clock_1++;
   //Posici¢n inicial
   base=map->i_b_i;

   //Proceso de simulaci¢n

   //Busca el tipo de salto
   ac=TIPO_DE_SALTO_MAP(codigo_de_salto);

   //Sentido de las entradas en cascada
   if(codigo_de_operacion&0x4) ac=-ac;

   //Procesa
   if(codigo_de_operacion&0x1) // escritura asociativa
     if(codigo_de_operacion&0x2)
       {// analiza el acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s2) )
              {//se§ales en cascada no provenientes del bloque
               map_g.p[i].q=0;
               continue;
              }
            if(map_g.p[i+ac].q)
              {//escribe el dato (procesa)
               map_g.p[i].q=1;// para el acarreo
               map_g.p[i].d&=(~M);
               map_g.p[i].d|=(d&M);
              }
            else map_g.p[i].q=0;
           }
       }
     else
       {// no analiza acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if(map_g.p[i].q)
              {//escribe el dato (procesa)
               map_g.p[i].d&=(~M);
               map_g.p[i].d|=(d&M);
              }
           }
       }
   else  // asociativa
     if(codigo_de_operacion&0x2)
       {// analiza el acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s2) )
              {//se§ales en cascada no provenientes del bloque
               map_g.p[i].q=0;
               continue;
              }
            if(map_g.p[i+ac].q)//compara el dato (procesa)
              if( ((d^(map_g.p[i].d))&M)==0 )
                {//hay coincidencia
                 map_g.p[i].q=1;// para el acarreo
                }
              else map_g.p[i].q=0;
            else map_g.p[i].q=0;
           }
       }
     else
       {// no analiza acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((d^(map_g.p[i].d))&M)==0 )
              {//hay coincidencia
               map_g.p[i].q=1;// para el acarreo
              }
            else map_g.p[i].q=0;
           }
       }

   return 0;
}

struct SALIDA_ASOCIATIVA MAP_salida(MAP *map, BYTE codigo_de_operacion,
               int codigo_de_salto, CELDA d, CELDA m,
               int dato_patron, int dir_patron)
{  //   Funci¢n que sirve para simular el funcionamiento de
   //la memoria asociativa para procesar, espec°ficamente
   //en la obtenci¢n de direcciones
   struct SALIDA_ASOCIATIVA s_a;
   int base,i,ac;
   int incremento_minimo=1;
   int DATO_PATRON, DIR_PATRON;
   CELDA M;

   //normaliza m†scara
   M=m&MASCARA_DATOS_CELDA_MAP;

   s_a.sa=0; s_a.sb=0;
   if((dir_patron<0)||(codigo_de_operacion&0x1))
     {//no corresponde el patr¢n o la instrucci¢n
      return s_a;
     }

   DATO_PATRON=dato_patron;
   DIR_PATRON=dir_patron;
#ifndef NO_NORMALIZA_PATRON_MAP
 #ifdef NORMALIZA_PATRON_MAP
   normaliza_patron_MAP(map,&DATO_PATRON,&DIR_PATRON);
 #else
  #ifdef NORMALIZA_PATRON_MASCARA_MAP
   normaliza_patron_mascara_MAP(map,&DATO_PATRON,&DIR_PATRON);
  #endif
 #endif
#endif

   for(i=0;i<32;i++)
      {
       if((DATO_PATRON&(1<<i))==0) incremento_minimo=2<<i;
       else break;
      }

   map_g.clock_2++;
   // instruccion&0x1 == 0  (funci¢n asociativa)
   base=map->i_b_i;

   //Busca el tipo de salto
   ac=TIPO_DE_SALTO_MAP(codigo_de_salto);

   //Sentido de las entradas en cascada
   if(codigo_de_operacion&0x4) ac=-ac;

   if(codigo_de_operacion&0x2)
     {// analiza el acarreo
      for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
         {
          if(i>=map_g.tam) break;

          if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
          if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s2) )
            {
             map_g.p[i].q=0;
             continue;
            }
          if(map_g.p[i+ac].q)
            if( ((d^(map_g.p[i].d))&M)==0 ) // hay coincidencia
              {
               map_g.p[i].q=1;// para el acarreo
               s_a.sa|=i;
               s_a.sb|=(~i);
              }
            else map_g.p[i].q=0;
          else map_g.p[i].q=0;
         }
     }
   else
     {// no analiza acarreo
      for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
         {
          if(i>=map_g.tam) break;
          
          if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
          if( ((d^(map_g.p[i].d))&M)==0 ) // hay coincidencia
            {
             map_g.p[i].q=1;// para el acarreo
             s_a.sa|=i;
             s_a.sb|=(~i);
            }
          else map_g.p[i].q=0;
         }
     }
   
   return s_a;
}


int f_MAP(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,
          CELDA d, CELDA m, int dato_patron, int dir_patron)
{  //  Funci¢n para la simulaci¢n de la memoria asociativa para procesar
   int base,i,ac;
   int incremento_minimo=1;
   int DATO_PATRON, DIR_PATRON;
   CELDA M;

   //normaliza m†scara
   M=m&MASCARA_DATOS_CELDA_MAP;

   if(dir_patron<0)
     {//no corresponde el patr¢n
      return 1;
     }
     
   //Normalizaci¢n del dato y la direcci¢n
   DATO_PATRON=dato_patron;
   DIR_PATRON=dir_patron;
#ifndef NO_NORMALIZA_PATRON_MAP
 #ifdef NORMALIZA_PATRON_MAP
   normaliza_patron_MAP(map,&DATO_PATRON,&DIR_PATRON);
 #else
  #ifdef NORMALIZA_PATRON_MASCARA_MAP
   normaliza_patron_mascara_MAP(map,&DATO_PATRON,&DIR_PATRON);
  #endif
 #endif
#endif
   //obtiene el incremento m°nimo
   for(i=0;i<32;i++)
      {
       if((DATO_PATRON&(1<<i))==0) incremento_minimo=2<<i;
       else break;
      }

   //Mide el tiempo de proceso
   map_g.clock_1++;
   //Posici¢n inicial
   base=map->i_b_i;

   //Proceso de simulaci¢n

   //Busca el tipo de salto
   ac=TIPO_DE_SALTO_MAP(codigo_de_salto);

   //Sentido de las entradas en cascada
   if(codigo_de_operacion&0x4) ac=-ac;

   //Procesa
   if(codigo_de_operacion&0x1) // escritura asociativa
     if(codigo_de_operacion&0x2)
       {// analiza el acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s2) )
              {//se§ales en cascada no provenientes del bloque
               map_g.p[i].q=0;
               continue;
              }
            if(map_g.p[i+ac].q)
              {//escribe el dato (procesa)
               map_g.p[i].q=1;// para el acarreo
               map_g.p[i].d&=(~M);
               map_g.p[i].d|=(d&M);
              }
            else map_g.p[i].q=0;
           }
       }
     else
       {// no analiza acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if(map_g.p[i].q)
              {//escribe el dato (procesa)
               map_g.p[i].d&=(~M);
               map_g.p[i].d|=(d&M);
              }
           }
       }
   else  // asociativa
     if(codigo_de_operacion&0x2)
       {// analiza el acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s2) )
              {//se§ales en cascada no provenientes del bloque
               map_g.p[i].q=0;
               continue;
              }
            if(map_g.p[i+ac].q)//compara el dato (procesa)
              if( ((d^(map_g.p[i].d))&M)==0 )
                {//hay coincidencia
                 map_g.p[i].q=1;// para el acarreo
                }
              else map_g.p[i].q=0;
            else map_g.p[i].q=0;
           }
       }
     else
       {// no analiza acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((d^(map_g.p[i].d))&M)==0 )
              {//hay coincidencia
               map_g.p[i].q=1;// para el acarreo
              }
            else map_g.p[i].q=0;
           }
       }

   return 0;
}

int inicia_clock()
{
   map_g.clock_1=map_g.clock_2=map_g.clock_3=map_g.clock_4=
   map_g.clock_5=map_g.clock_6=map_g.clock_7=map_g.clock_8=0;
}

#endif

