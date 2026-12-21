/*****************************************************************************

                     SIMULACIàN DE LA MEMORIA ASOCIATIVA
                       CON VARIAS ENTRADA EN CASCADA

                           "SISTEMA VARIABLE"

  Autor: Diego Gerardo Larrosa
  Fecha: 05-03-04
*****************************************************************************/
#ifndef   __MAP2_DEF__
#define   __MAP2_DEF__

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ
//////////////////// MEMORIA ASOCIATIVA PARA PROCESAR ////////////////////

//  codigo_de_operacion&0x1 == 1      |  escritura en paralelo           |
//  codigo_de_operacion&0x2 == 2      |  habilita entradas en cascada    |
//  codigo_de_operacion&0x4 == 4      |  cascada ascendente              |

//  codigo_de_operacion&0x1 == 0      |  busqueda en paralelo            |
//  codigo_de_operacion&0x2 == 0      |  no habilita entradas en cascada |
//  codigo_de_operacion&0x4 == 0      |  cascada descendente             |


//DEFINE EL TIPO DE SISTEMA (5: PRIMER SISTEMA, 6: SEGUNDO SISTEMA)
#ifndef _CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP
 #define _CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP  6
#endif

//DEFINE LA CANTIDAD DE TIPOS DE SALTOS EN CASCADA
#ifndef _CANTIDAD_DE_SALTOS_MAP
 #define _CANTIDAD_DE_SALTOS_MAP   1
#endif

//DEFINE LA CANTIDAD DE TIPOS DE SALTOS ADICIONALES
#ifndef _CANTIDAD_DE_SALTOS_ADICIONAL_MAP
 #define _CANTIDAD_DE_SALTOS_ADICIONAL_MAP   0
#endif

//DEFINE HASTA 16 TIPOS DE SALTOS EN CASCADA
#ifndef _SALTO1_MAP
 #define _SALTO1_MAP                                                          1
#endif
#ifndef _SALTO2_MAP
 #define _SALTO2_MAP                                                          1
#endif
#ifndef _SALTO3_MAP
 #define _SALTO3_MAP                                                          1
#endif
#ifndef _SALTO4_MAP
 #define _SALTO4_MAP                                                          1
#endif
#ifndef _SALTO5_MAP
 #define _SALTO5_MAP                                                          1
#endif
#ifndef _SALTO6_MAP
 #define _SALTO6_MAP                                                          1
#endif
#ifndef _SALTO7_MAP
 #define _SALTO7_MAP                                                          1
#endif
#ifndef _SALTO8_MAP
 #define _SALTO8_MAP                                                          1
#endif
#ifndef _SALTO9_MAP
 #define _SALTO9_MAP                                                          1
#endif
#ifndef _SALTO10_MAP
 #define _SALTO10_MAP                                                         1
#endif
#ifndef _SALTO11_MAP
 #define _SALTO11_MAP                                                         1
#endif
#ifndef _SALTO12_MAP
 #define _SALTO12_MAP                                                         1
#endif
#ifndef _SALTO13_MAP
 #define _SALTO13_MAP                                                         1
#endif
#ifndef _SALTO14_MAP
 #define _SALTO14_MAP                                                         1
#endif
#ifndef _SALTO15_MAP
 #define _SALTO15_MAP                                                         1
#endif
#ifndef _SALTO16_MAP
 #define _SALTO16_MAP                                                         1
#endif

//DEFINE LA CANTIDAD DE BITS POR CELDA
#ifndef _CANTIDAD_DE_BITS_MAP
 #define _CANTIDAD_DE_BITS_MAP   4//por defecto cada celda contiene cuatro bits
#endif

//NORMALIZACIàN
// Opciones de definici¢n:
//          NO_NORMALIZA_PATRON_MAP
//          NORMALIZA_PATRON_MAP
//          NORMALIZA_PATRON_MASCARA_MAP
#ifndef NORMALIZA_PATRON_MASCARA_MAP
 #ifndef NORMALIZA_PATRON_MAP
  #define NORMALIZA_PATRON_MAP//valor por defecto
 #endif
#endif



//CARGA LA MµSCARA PARA LA CANTIDAD DE BITS POR CELDA
#if _CANTIDAD_DE_BITS_MAP == 1
 #define _MASCARA_DATOS_CELDA_MAP  0x1
#else
#if _CANTIDAD_DE_BITS_MAP == 2
 #define _MASCARA_DATOS_CELDA_MAP  0x3
#else
#if _CANTIDAD_DE_BITS_MAP == 4
 #define _MASCARA_DATOS_CELDA_MAP  0xf
#else
#if _CANTIDAD_DE_BITS_MAP == 8
 #define _MASCARA_DATOS_CELDA_MAP  0xff
#else
#if _CANTIDAD_DE_BITS_MAP == 16
 #define _MASCARA_DATOS_CELDA_MAP  0xffff
#else
#if _CANTIDAD_DE_BITS_MAP == 32
 #define _MASCARA_DATOS_CELDA_MAP  0xffffffff
#endif
#endif
#endif
#endif
#endif
#endif

#ifndef _MASCARA_DATOS_CELDA_MAP
 #error constante: _CANTIDAD_DE_BITS_MAP incorrecta
#endif

typedef  unsigned char  BYTE;
/*
#if CANTIDAD_DE_BITS_MAP<=8
   typedef  unsigned char  CELDA;//hasta 8 bits
#endif
#if (CANTIDAD_DE_BITS_MAP>8)&&(CANTIDAD_DE_BITS_MAP<=16)
   typedef  unsigned short  CELDA;//hasta 16 bits
#endif
#if (CANTIDAD_DE_BITS_MAP>16)&&(CANTIDAD_DE_BITS_MAP<=32)
   typedef  unsigned int  CELDA;//hasta 32 bits
#endif
*/
typedef  unsigned int  CELDA;//hasta 32 bits

//MµSCARAS DE BITS, PARA EL CàDIGO DE OPERACIàN
#define  E_MAP  0x1//Escritura en paralelo
#define  H_MAP  0x2//Habilita cascada
#define  A_MAP  0x4//Cascada ascendente

#define  B_MAP  0x0//B£squeda en paralelo
#define  N_MAP  0x0//No habilita cascada
#define  D_MAP  0x0//Cascada descendente

struct UNIDAD_PALABRA {
          CELDA   d;
          BYTE    q;
};

// MAP : memoria asociativa para procesar

typedef struct MAP {// estructura de datos
                    //"UNA POR CADA BLOQUE"
          int         t_b_2;  // tama¤o del bloque (t_p_2 * bloque)
          int         i_b_i;  // ¡ndice inferior del bloque
          int         i_b_s;  // ¡ndice soperior del bloque
          int         t_p_2;  // tama¤o del patr¢n (potencia de dos)
          int         m_p_2;  // m scara del patr¢n
          int         bloque; // cantidad de palabras
          int         patron; // tama¤o del patr¢n asignado
          struct MAP  *map;   // tipo pila
} MAP;

typedef struct MAP_GENERAL {//ESTRUCTURA DE DATOS
                            //"UNA POR CADA SISTEMA"
          struct UNIDAD_PALABRA *p; // arreglo de palabras
          int                  tam; // cantidad m xima de palabras
          struct MAP          *map; // pila ordenada, de estructuras MAP
          // tiempo de procesamiento
          int                clock_1; // f_MAP
          int                clock_2; // MAP_salida
          int                clock_3; // lee_bloque_MAP
          int                clock_4; // escribe_bloque_MAP
          int                clock_5; // lee_MAP
          int                clock_6; // escribe_MAP
          int                clock_7; // asignar_MAP
          int                clock_8; // libera_memoria_MAP
} MAP_GENERAL;

MAP_GENERAL  map_g; //variable global

typedef struct INSTRUCCION_MAP{//  Estructura de datos,
                                //para una instrucci¢n de la memoria MAP
          BYTE            codigo_de_operacion;//se usan los tres primeros bits
          int             codigo_de_salto;//¡ndice del tipo de salto
          CELDA           d;// dato
          CELDA           m;// dato de m scara
          int             dato_patron;// dato del sistema para la selecci¢n por patr¢n
          int             dir_patron;// direcci¢n del sistema para la selecci¢n por patr¢n

          char                   *nombre;//nombre de macro
          int                     n_i;// cantidad de sub-instrucciones
          struct INSTRUCCION_MAP *i;// si es distinto de NULL, los datos
                                    //de esta instrucci¢n no se tienen en cuenta

} INSTRUCCION_MAP;

struct SALIDA_ASOCIATIVA {
          int  sa; //suma l¢gica de direcciones
          int  sb; //suma l¢gica de direcciones negadas
};


// VARIABLES GLOBALES
int CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP;
int CANTIDAD_DE_SALTOS_MAP;
int CANTIDAD_DE_SALTOS_ADICIONAL_MAP;
int SALTO1_MAP;
int SALTO2_MAP;
int SALTO3_MAP;
int SALTO4_MAP;
int SALTO5_MAP;
int SALTO6_MAP;
int SALTO7_MAP;
int SALTO8_MAP;
int SALTO9_MAP;
int SALTO10_MAP;
int SALTO11_MAP;
int SALTO12_MAP;
int SALTO13_MAP;
int SALTO14_MAP;
int SALTO15_MAP;
int SALTO16_MAP;
int CANTIDAD_DE_BITS_MAP;

unsigned int MASCARA_DATOS_CELDA_MAP;

// DECLARACIàN DE FUNCIONES

//sistema variable
int       actualiza_sistema_variable_MAP();
int       inicializa_sistema_variable_MAP();

//inicializa y libera el sistema de memoria
int       inicializa_MAP(int tam);
int       libera_memoria_global_MAP();
int       inicia_clock();
//lee y escribe (en forma aleatoria)
CELDA     lee_MAP(int dir);//lectura simple
int       escribe_MAP(int dir, CELDA d);//escritura simple
CELDA     lee_bloque_MAP(MAP *map, int dir);//lectura por bloque
int       escribe_bloque_MAP(MAP *map, int dir, CELDA d);//escritura por bloque
//crea y libera bloques de memoria
MAP       *asignar_MAP(int bloque, int patron);//funci¢n principal

int       libera_memoria_MAP(MAP *map);//funci¢n principal

//ejecuta instrucciones
struct    SALIDA_ASOCIATIVA MAP_salida(MAP *map,
                    BYTE codigo_de_operacion, int codigo_de_salto,
                    CELDA d, CELDA m, int dato_patron, int dir_patron);
#define   s_MAP(a,b,c,d,e,f,g)    MAP_salida(a,b,c,d,e,f,g)
int       f_MAP(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,
                 CELDA d, CELDA m, int dato_patron, int dir_patron);

struct    SALIDA_ASOCIATIVA s2_MAP(MAP *map,
                    BYTE codigo_de_operacion, int codigo_de_salto,
                    CELDA d, CELDA m, int dato_patron, int dir_patron);
int       f2_MAP(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,
                 CELDA d, CELDA m,
                 int dato_patron, int dir_patron);
//de configuraci¢n del sistema
int       tipo_de_salto_MAP(int codigo_de_salto);
#ifndef USUARIO_TIPO_DE_SALTO_MAP
 #define  TIPO_DE_SALTO_MAP(s) tipo_de_salto_MAP(s)
#endif

//funciones auxiliares
int  normaliza_patron_MAP(MAP *map, int *dato_patron, int *dir_patron);
int  normaliza_patron_mascara_MAP(MAP *map,
                                  int *dato_patron, int *dir_patron);
int  busca_asignar_MAP_2(MAP *map, MAP *m_m, int tam, int cod_patron);
MAP  *busca_asignar_MAP(int tam, int cod_patron);
int  libera_memoria_MAP_2(MAP *map, MAP *m_m);


//þþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþþ

int inicializa_sistema_variable_MAP()
{
   // VARIABLES GLOBALES
   CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP=_CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP;
   CANTIDAD_DE_SALTOS_MAP=_CANTIDAD_DE_SALTOS_MAP;
   CANTIDAD_DE_SALTOS_ADICIONAL_MAP=_CANTIDAD_DE_SALTOS_ADICIONAL_MAP;
   SALTO1_MAP=_SALTO1_MAP;
   SALTO2_MAP=_SALTO2_MAP;
   SALTO3_MAP=_SALTO3_MAP;
   SALTO4_MAP=_SALTO4_MAP;
   SALTO5_MAP=_SALTO5_MAP;
   SALTO6_MAP=_SALTO6_MAP;
   SALTO7_MAP=_SALTO7_MAP;
   SALTO8_MAP=_SALTO8_MAP;
   SALTO9_MAP=_SALTO9_MAP;
   SALTO10_MAP=_SALTO10_MAP;
   SALTO11_MAP=_SALTO11_MAP;
   SALTO12_MAP=_SALTO12_MAP;
   SALTO13_MAP=_SALTO13_MAP;
   SALTO14_MAP=_SALTO14_MAP;
   SALTO15_MAP=_SALTO15_MAP;
   SALTO16_MAP=_SALTO16_MAP;
   CANTIDAD_DE_BITS_MAP=_CANTIDAD_DE_BITS_MAP;

   MASCARA_DATOS_CELDA_MAP=_MASCARA_DATOS_CELDA_MAP;

   return 0;
}

int actualiza_sistema_variable_MAP()
{
   unsigned int m=0xffffffff;

   if(CANTIDAD_DE_BITS_MAP>=32) MASCARA_DATOS_CELDA_MAP=m;
   else MASCARA_DATOS_CELDA_MAP=~(m<<CANTIDAD_DE_BITS_MAP);

   return 0;
}

int inicializa_MAP(int tam)
{//FUNCIàN
   map_g.map=NULL;// inicializa pila ordenada
   map_g.tam=tam;// cantidad m xima de celdas disponible
   inicia_clock();// inicia reloj
   map_g.p=calloc( tam, sizeof( struct UNIDAD_PALABRA) );// asigna memoria al arreglo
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
   if(i<map->i_b_s)  return lee_MAP( i);

   return 0;
}

int escribe_bloque_MAP(MAP *map, int dir, CELDA d)
{// Escribe en el bloque "map"
   int i;

   map_g.clock_4++;
   i=dir+map->i_b_i;
   if(i<map->i_b_s)
     {
      if( escribe_MAP( i, d)) return 1;
      return 0;
     }
   return 1;
}

int busca_asignar_MAP_2(MAP *map, MAP *m_m, int tam, int cod_patron)
{  // Funci¢n anidada para asignar y ordenar un bloque de memoria
   int i, j, i_b_s, map_i_b_i, q=0;

   i_b_s=m_m->i_b_s;
   if(m_m->map!=NULL)
     {
      map_i_b_i=m_m->map->i_b_i;
      for(j=0;j<cod_patron;j++) map_i_b_i&=~(1<<j);
     }
   for(j=0;j<cod_patron;j++)
       if( (i_b_s&(1<<j)) )//indica que no empieza en el patr¢n
          q=1;
   if(q)//corrige el ¡ndice inferior, con respecto al patr¢n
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
   
   map=malloc(sizeof(MAP));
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
        if((i=busca_asignar_MAP_2( map, map_g.map, tam, cod_patron))==0)
           return NULL;
     }
   map->t_b_2=tam;
   map->i_b_i=i;
   map->i_b_s=i+tam;
     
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
   tam=n1*bloque; // tama¤o del nuevo bloque a asignar
   map=busca_asignar_MAP( tam, i);
   if(map==NULL) return NULL;
   map->t_p_2=n1;
   n2=0;
   for(;i<32;i++) n2|=(1<<i);
   map->m_p_2=n2;
   map->bloque=bloque;
   map->patron=patron;
   
   return map;
}

int libera_memoria_MAP_2(MAP *map, MAP *m_m)
{  //  Funci¢n anidada que busca el puntero de la estructura
   //en la pila ordenada, para liberar el espacio de memoria que se¤ala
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

int libera_memoria_MAP(MAP *map)
{  //  Funci¢n que libera la memoria indicada por el puntero
   MAP *temp;

   if(map==NULL) return 0;
   if(map_g.map==NULL) return 0;
   if(map==map_g.map)
     {
      temp=map_g.map->map;
      map_g.map=temp;
      free(map);
      return 0;
     }
   libera_memoria_MAP_2( map, map_g.map);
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
   if(codigo_de_salto>=
      (CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)) return 1;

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
   //la memoria asociativa para procesar, espec¡ficamente
   //en la obtenci¢n de direcciones.
   //   No normaliza
   struct SALIDA_ASOCIATIVA s_a;
   int base,i,ac;
   int incremento_minimo=1;
   int DATO_PATRON, DIR_PATRON;
   CELDA M,D;

   //normaliza m scara y dato
   M=m&MASCARA_DATOS_CELDA_MAP;
   D=d&MASCARA_DATOS_CELDA_MAP;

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
      for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
         {
          if(i>=map_g.tam) break;

          if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
          if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s) )
            {
             map_g.p[i].q=0;
             continue;
            }
          if(map_g.p[i+ac].q)
            if( ((D^(map_g.p[i].d))&M)==0 ) // hay coincidencia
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
      for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
         {
          if(i>=map_g.tam) break;
          
          if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
          if( ((D^(map_g.p[i].d))&M)==0 ) // hay coincidencia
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
   CELDA M,D;

   //normaliza m scara y dato
   M=m&MASCARA_DATOS_CELDA_MAP;
   D=d&MASCARA_DATOS_CELDA_MAP;

   if(dir_patron<0)
     {//no corresponde el patr¢n
      return 1;
     }
     
   //Normalizaci¢n del dato y la direcci¢n
   DATO_PATRON=dato_patron;
   DIR_PATRON=dir_patron;

   //obtiene el incremento m¡nimo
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
        for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s) )
              {//se¤ales en cascada no provenientes del bloque
               map_g.p[i].q=0;
               continue;
              }
            if(map_g.p[i+ac].q)
              {//escribe el dato (procesa)
               map_g.p[i].q=1;// para el acarreo
               map_g.p[i].d&=(~M);
               map_g.p[i].d|=(D&M);
              }
            else map_g.p[i].q=0;
           }
       }
     else
       {// no analiza acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if(map_g.p[i].q)
              {//escribe el dato (procesa)
               map_g.p[i].d&=(~M);
               map_g.p[i].d|=(D&M);
              }
           }
       }
   else  // asociativa
     if(codigo_de_operacion&0x2)
       {// analiza el acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s) )
              {//se¤ales en cascada no provenientes del bloque
               map_g.p[i].q=0;
               continue;
              }
            if(map_g.p[i+ac].q)//compara el dato (procesa)
              if( ((D^(map_g.p[i].d))&M)==0 )
                {//hay coincidencia
                 map_g.p[i].q=1;// para el acarreo
                }
              else map_g.p[i].q=0;
            else map_g.p[i].q=0;
           }
       }
     else
       {// no analiza acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((D^(map_g.p[i].d))&M)==0 )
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
   //la memoria asociativa para procesar, espec¡ficamente
   //en la obtenci¢n de direcciones
   struct SALIDA_ASOCIATIVA s_a;
   int base,i,ac;
   int incremento_minimo=1;
   int DATO_PATRON, DIR_PATRON;
   CELDA M,D;

   //normaliza m scara y dato
   M=m&MASCARA_DATOS_CELDA_MAP;
   D=d&MASCARA_DATOS_CELDA_MAP;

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
      for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
         {
          if(i>=map_g.tam) break;

          if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
          if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s) )
            {
             map_g.p[i].q=0;
             continue;
            }
          if(map_g.p[i+ac].q)
            if( ((D^(map_g.p[i].d))&M)==0 ) // hay coincidencia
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
      for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
         {
          if(i>=map_g.tam) break;
          
          if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
          if( ((D^(map_g.p[i].d))&M)==0 ) // hay coincidencia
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
   CELDA M,D;

   //normaliza m scara y dato
   M=m&MASCARA_DATOS_CELDA_MAP;
   D=d&MASCARA_DATOS_CELDA_MAP;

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
   //obtiene el incremento m¡nimo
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
        for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s) )
              {//se¤ales en cascada no provenientes del bloque
               map_g.p[i].q=0;
               continue;
              }
            if(map_g.p[i+ac].q)
              {//escribe el dato (procesa)
               map_g.p[i].q=1;// para el acarreo
               map_g.p[i].d&=(~M);
               map_g.p[i].d|=(D&M);
              }
            else map_g.p[i].q=0;
           }
       }
     else
       {// no analiza acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if(map_g.p[i].q)
              {//escribe el dato (procesa)
               map_g.p[i].d&=(~M);
               map_g.p[i].d|=(D&M);
              }
           }
       }
   else  // asociativa
     if(codigo_de_operacion&0x2)
       {// analiza el acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((i+ac)<map->i_b_i)||((i+ac)>=map->i_b_s) )
              {//se¤ales en cascada no provenientes del bloque
               map_g.p[i].q=0;
               continue;
              }
            if(map_g.p[i+ac].q)//compara el dato (procesa)
              if( ((D^(map_g.p[i].d))&M)==0 )
                {//hay coincidencia
                 map_g.p[i].q=1;// para el acarreo
                }
              else map_g.p[i].q=0;
            else map_g.p[i].q=0;
           }
       }
     else
       {// no analiza acarreo
        for(i=base+DIR_PATRON;i<map->i_b_s;i+=incremento_minimo)
           {
            if(i>=map_g.tam) break;

            if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
            if( ((D^(map_g.p[i].d))&M)==0 )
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

