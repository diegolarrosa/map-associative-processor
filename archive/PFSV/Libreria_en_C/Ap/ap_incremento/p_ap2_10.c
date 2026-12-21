/*
  PRUEBA FUNCIONES DEL ARCHIVO " mapfap.c"

  Funciones:
  ---------

- Aritmética:


- Funciones matemáticas:


- Funciones para la comparación:


- Complemento:


- Incremento y decremento:


- Conversión:


- Manipulación de bits:


- Operaciones booleanas:



  FECHA: 28-07-2004
  CREADOR: DIEGO GERARDO LARROSA
*/


/* Anula las funciones de incremento definidas en 'mapfap' */
#define DEFINE_FUNCIONES_DE_INCREMENTO_MAP

/* Anula las funciones de manejo de datos definidas en 'maputil' */
//#define DEFINE_FUNCIONES_UTILES_DE_MANEJO_DE_DATOS_Y_CONFIGURACION_MAP


//Cambia la configuraci¢n
//#include "cmap_01.h"
#include "cmap_04.h"

#include<map/map2.c>
#include "map/ap/mapext.c"

#include "map/ap/mapadm.c"
#include "map/ap/mapfap.c"
#include "map/ap/maputil.c"

#include "map/ap/maptabla.c"

#include "f_pfsv.c"

//cuenta instrucciones
int vg_numero_de_instruccion;

int imprime_cadena(const char *cad);

int cambia_instruccion(int a,int b,int c,int d,int e,int f)
{
   vg_instr->codigo_de_operacion=a;
   vg_instr->codigo_de_salto=b;
   vg_instr->d=c;
   vg_instr->m=d;
   vg_instr->dato_patron=e;
   vg_instr->dir_patron=f;
}

int _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f)
{
   F_MAP(map, a,b,c,d,e,f);
   cambia_instruccion(a,b,c,d,e,f);

   vg_numero_de_instruccion++;
   imprime_cadena("                                    ");
   printf("N§ de instr:%5d",vg_numero_de_instruccion);

   muestra_valores_de_la_memoria_MAP();
}

/***************************************************
          Desarrollo previo de "maputil.c"

          Funciones de utilidades de la memoria
          *************************************
*/


/**************************************************/


/***************************************************
          Desarrollo previo de "mapadm.c"

          Funciones de utilidades de la memoria
          *************************************
*/


/**************************************************/


/***************************************************
          Desarrollo previo de "mapfap.c"

          Funciones de utilidades de la memoria
          *************************************
*/



/* Incremento y decremento */

/*
MAP: funci¢n para la memoria asociativa

O;   funci¢n que posee un algoritmo que funciona s¢lo si los datos est n
  ordenados verticalmente

 ORDEN VERTICAL:
 -------------------
 | Û Û Û Û Û Û Û Û | --> dato 1, primera fila
 |                 |
 | Û Û Û Û Û Û Û Û | --> dato 2, segunda fila
 |                 |
 | Û Û Û Û Û Û Û Û | --> dato 3, tercera fila
 -------------------
 
-----------------------------------------------------------------------

L:   Funciona s¢lo si los datos est n alineados, no tienen m s de un
  bit por celda
                                  Ú--> celda 2
                                  ³ Ú--> celda 1
 --------------------------------------
 | Û Û Û °  Û Û Û °  Û Û Û °  Û Û Û ° | ---> primer bit de cada celda
 |                                    |
 | Û Û Û Û  Û Û Û Û  Û Û Û Û  Û Û Û Û |
 |                                    |
 | Û Û Û Û  Û Û Û Û  Û Û Û Û  Û Û Û Û |
 |                                    |
 | Û Û Û Û  Û Û Û Û  Û Û Û Û  Û Û Û Û |
 --------------------------------------

-----------------------------------------------------------------------

U:   Funciona s¢lo si los datos est n separados uniformemente

SEPARACIàN UNIFORME:
                              4 celdas
          <------> <------> <------>
 --------------------------------------
 | Û Û Û °  Û Û Û °  Û Û Û °  Û Û Û ° |
 |                                    |
 --------------------------------------

SEPARACIàN NO UNIFORME:
                              3 celdas
                            <----> Ú--> 1 celda
 --------------------------------------
 | Û Û ° °  Û Û ° °  Û Û ° °  Û Û ° ° |
 |                                    |
 --------------------------------------
 
-----------------------------------------------------------------------

E:   Funciona s¢lo si los datos est n ubicados en correspondencia con
  su tama¤o

UBICACIàN ESPECIAL:
             dato de 4 celdas, posici¢n = 4 x 2 = 8
                               dato de 4 celdas, posici¢n = 4 x 0 = 0
            <----->           <----->
 --------------------------------------
 | Û Û Û Û  ° ° ° °  Û Û Û Û  ° ° ° ° |
 |                                    |
 --------------------------------------
*/

/*********************************************************
 SELECCIàN DE PROCESO:

*********************************************************/
/*
//SELECCIONA EL PROCESO INICIAL
#define MAP_SEL_P_INICIO  1
//SELECCIONA EL PROCESO INTERMEDIO
#define MAP_SEL_P_MEDIO   2
//SELECCIONA EL PROCESO FINAL
#define MAP_SEL_P_FIN     4
*/


/* T6: con cuatro instrucciones por celda. Para la suma
cdym: Con dato y m scara.
*/
int MAPLOT6_incremento_cdym(MAP *map, // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int dto1,            // dato
        unsigned int dir,             // direcci¢n
        unsigned int m1,              // operando
        unsigned int m2,              // auxiliar 1
        int seleccion_de_proceso)
{
   unsigned int m3;
   int i,j;
   unsigned int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int salto;
   unsigned int dto_suma,dir_suma;
   unsigned int primer_uno;

   m3=m1|m2;
   
   dto_suma=spc_dato|dto1;

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //el resto de los bits
   j=inc_dir=0;
   i=1;
   primer_uno=MAP_primer_uno_de_dato(spc_dato);
   MAP_incremento_de_dir(&inc_dir,dto1,i);
   while(dto1>inc_dir){
    dir_suma=dir|inc_dir;
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,6,0,  0, m1,spc_dato,dir_suma);
    _F_MAP(map,1,0, m3, m3,spc_dato,dir_suma);
    _F_MAP(map,6,0, m1, m3,spc_dato,dir_suma);
    _F_MAP(map,1,0, m2, m3,spc_dato,dir_suma);
#else
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,6,salto,  0, m1,spc_dato,dir_suma);
    _F_MAP(map,1,0, m3, m3,spc_dato,dir_suma);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,6,salto, m1, m3,spc_dato,dir_suma);
    _F_MAP(map,1,0, m2, m3,spc_dato,dir_suma);
    j=inc_dir;
#endif
    i++;
    MAP_incremento_de_dir(&inc_dir,dto1,i);
   }
   }
   
   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,1,0, 0, m1,dto_suma,dir);
   }

   return 0;
}

/* T1: con dos instrucciones por celda
cdym: Con dato y m scara.
*/
int MAPLOT1_incremento_cdym(MAP *map, // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int dto1,            // dato
        unsigned int dir,             // direcci¢n
        unsigned int m1,              // operando
        unsigned int m2,              // auxiliar 1
        int seleccion_de_proceso)
{
   int i,j;
   unsigned int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int salto;
   unsigned int dto_suma,dir_suma;
   unsigned int primer_uno;

   dto_suma=spc_dato|dto1;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliar (pone unos)
   _F_MAP(map,0,0, 0,  0,dto_suma,dir);
   _F_MAP(map,1,0, m2, m2,dto_suma,dir);

   //copia en auxiliar
   _F_MAP(map,0,0, 0, m1,dto_suma,dir);
   _F_MAP(map,1,0, 0, m2,dto_suma,dir);
   //proceso en serie
   //primer bit
   _F_MAP(map,1,0, m1, m1,spc_dato,dir);
   _F_MAP(map,0,0, m2, m2,spc_dato,dir);
   }
   
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //el resto de los bits
   j=inc_dir=0;
   i=1;
   primer_uno=MAP_primer_uno_de_dato(spc_dato);
   while(dto1>inc_dir){
    MAP_incremento_de_dir(&inc_dir,dto1,i);
    dir_suma=dir|inc_dir;
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m1, m1,spc_dato,dir_suma);
    _F_MAP(map,6,0, m2, m2,spc_dato,dir_suma);
#else
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,7,salto, m1, m1,spc_dato,dir_suma);
    _F_MAP(map,6,salto, m2, m2,spc_dato,dir_suma);
    j=inc_dir;
#endif
    i++;
   }
   }
   
   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,1,0, 0, m1,dto_suma,dir);
   }

   return 0;
}

/* T1: con dos instrucciones por celda */
int MAPLOT1_incremento(MAP *map,      // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   int i,j;
   unsigned int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int tam,salto;
   unsigned int dir_suma;
   unsigned int primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_INCR|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_INCR|MAP_ERR_SP_SUPERPOSICION;
#endif

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliar (pone unos)
   _F_MAP(map,0,0, 0,  0,dto,dir);
   _F_MAP(map,1,0, m2, m2,dto,dir);

   //copia en auxiliar
   _F_MAP(map,0,0, 0, m1,dto,dir);
   _F_MAP(map,1,0, 0, m2,dto,dir);
   //proceso en serie
   //primer bit
   _F_MAP(map,1,0, m1, m1,spc_dato,dir);
   _F_MAP(map,0,0, m2, m2,spc_dato,dir);
   }
   
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //el resto de los bits
   tam=a->tam;
   j=inc_dir=0;
   i=1;
   primer_uno=MAP_primer_uno_de_dato(spc_dato);
   while(tam>i){
    MAP_incremento_de_dir(&inc_dir,dto1,i);
    dir_suma=dir|inc_dir;
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m1, m1,spc_dato,dir_suma);
    _F_MAP(map,6,0, m2, m2,spc_dato,dir_suma);
#else
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,7,salto, m1, m1,spc_dato,dir_suma);
    _F_MAP(map,6,salto, m2, m2,spc_dato,dir_suma);
    j=inc_dir;
#endif
    i++;
   }
   }
   
   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,1,0, 0, m1,dto,dir);
   }

   return 0;
}

int MAPLOT1_decremento(MAP *map,      // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   int i,j;
   unsigned int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int tam,salto;
   unsigned int dir_suma;
   unsigned int primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_INCR|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_INCR|MAP_ERR_SP_SUPERPOSICION;
#endif

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliar
   _F_MAP(map,0,0, 0,  0,dto,dir);
   _F_MAP(map,1,0, 0, m2,dto,dir);

   //copia en auxiliar
   _F_MAP(map,0,0, m1, m1,dto,dir);
   _F_MAP(map,1,0, m2, m2,dto,dir);
   //proceso en serie
   //primer bit
   _F_MAP(map,1,0, 0, m1,spc_dato,dir);
   _F_MAP(map,0,0, 0, m2,spc_dato,dir);
   }
   
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //el resto de los bits
   tam=a->tam;
   j=inc_dir=0;
   i=1;
   primer_uno=MAP_primer_uno_de_dato(spc_dato);
   while(tam>i){
    MAP_incremento_de_dir(&inc_dir,dto1,i);
    dir_suma=dir|inc_dir;
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,7,0, 0, m1,spc_dato,dir_suma);
    _F_MAP(map,6,0, 0, m2,spc_dato,dir_suma);
#else
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,7,salto, 0, m1,spc_dato,dir_suma);
    _F_MAP(map,6,salto, 0, m2,spc_dato,dir_suma);
    j=inc_dir;
#endif
    i++;
   }
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,1,0, m1, m1,dto,dir);
   }

   return 0;
}

/* T2: con una instrucci¢n por celda */
int MAPLOUT2_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2,      // auxiliar 2
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4,m5;
   unsigned int dto_izq,dir_izq,dir_izq2;
   int i,j;
   unsigned int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int tam,salto;
   unsigned int dir_suma;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_INCR|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_INCR|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_UNIFORME;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_INCR|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_INCR|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m2|m3;
   m5=m1|m3;
   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq=dto1&(dto1<<1);
   if(dto_izq) primer_uno=MAPU_primer_uno_de_dato(dto_izq);
   else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
   dir_izq=dto1&(~dto_izq);
   dto_izq|=spc_dato;
   
   dir_izq2=dir_izq<<1;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliares
   _F_MAP(map,0,0, 0,  0,dto,dir);
   _F_MAP(map,1,0, 0, m4,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //desplaza un bit a la izquierda en x1
   _F_MAP(map,0,0, m1, m1,dto_izq,dir);
   j=0;
#if UN_SALTO_EN_CASCADA_MAP == 1
   j++;
   while(dir_izq>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0, m2, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,0, m1, m1,dto_izq,dir|dir_izq);

   j++;
   while(dir_izq2>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0, m2, m2,dto_izq,dir|dir_izq2);
#else
   dir_suma=dir|dir_izq;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto, m2, m2,dto_izq,dir_suma);
   _F_MAP(map,0,salto, m1, m1,dto_izq,dir_suma);

   j=dir_izq;
   dir_suma=dir|dir_izq2;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto, m2, m2,dto_izq,dir_suma);
#endif

   //proceso en serie
   //primer bit
   _F_MAP(map,0,0, 0, 0,spc_dato,dir);
   //el resto de los bits
   tam=a->tam;
   j=inc_dir=0;
   i=1;
   primer_uno=MAP_primer_uno_de_dato(spc_dato);
   while(tam>i){
    MAPU_incremento_de_dir(&inc_dir,dto1,i);
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,6,0, m2, m2,spc_dato,dir|inc_dir);
#else
    dir_suma=dir|inc_dir;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,6,salto, m2, m2,spc_dato,dir_suma);
    j=inc_dir;
#endif
    i++;
   }
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,1,0, m3, m3,dto,dir);
   
   _F_MAP(map,0,0, m5, m5,dto,dir);
   _F_MAP(map,1,0,  0, m5,dto,dir);
   _F_MAP(map,0,0, m3, m5,dto,dir);
   _F_MAP(map,1,0, m1, m5,dto,dir);
   }

   return 0;
}

int MAPLOUT2_decremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2,      // auxiliar 2
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4,m5;
   unsigned int dto_izq,dir_izq,dir_izq2;
   int i,j;
   unsigned int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int tam,salto;
   unsigned int dir_suma;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_INCR|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_INCR|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_UNIFORME;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_INCR|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_INCR|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m2|m3;
   m5=m1|m3;
   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq=dto1&(dto1<<1);
   if(dto_izq) primer_uno=MAPU_primer_uno_de_dato(dto_izq);
   else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
   dir_izq=dto1&(~dto_izq);
   dto_izq|=spc_dato;
   
   dir_izq2=dir_izq<<1;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliares
   _F_MAP(map,0,0, 0,  0,dto,dir);
   _F_MAP(map,1,0, 0, m4,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //desplaza un bit a la izquierda en x1
   _F_MAP(map,0,0, m1, m1,dto_izq,dir);
   j=0;
#if UN_SALTO_EN_CASCADA_MAP == 1
   j++;
   while(dir_izq>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0, m2, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,0, m1, m1,dto_izq,dir|dir_izq);

   j++;
   while(dir_izq2>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0, m2, m2,dto_izq,dir|dir_izq2);
#else
   dir_suma=dir|dir_izq;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto, m2, m2,dto_izq,dir_suma);
   _F_MAP(map,0,salto, m1, m1,dto_izq,dir_suma);

   j=dir_izq;
   dir_suma=dir|dir_izq2;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto, m2, m2,dto_izq,dir_suma);
#endif

   //proceso en serie
   //primer bit
   _F_MAP(map,0,0, 0, 0,spc_dato,dir);
   //el resto de los bits
   tam=a->tam;
   j=inc_dir=0;
   i=1;
   primer_uno=MAP_primer_uno_de_dato(spc_dato);
   while(tam>i){
    MAPU_incremento_de_dir(&inc_dir,dto1,i);
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,6,0, 0, m2,spc_dato,dir|inc_dir);
#else
    dir_suma=dir|inc_dir;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,6,salto, 0, m2,spc_dato,dir_suma);
    j=inc_dir;
#endif
    i++;
   }
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,1,0, m3, m3,dto,dir);
   
   _F_MAP(map,0,0, m5, m5,dto,dir);
   _F_MAP(map,1,0,  0, m5,dto,dir);
   _F_MAP(map,0,0, m3, m5,dto,dir);
   _F_MAP(map,1,0, m1, m5,dto,dir);
   }

   return 0;
}

/* T3: con saltos potencia de dos */
int MAPLOUET3_incremento(MAP *map,    // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3;
   unsigned int dto_izq1,dto_izq,dir_izq,dir_izq2;
   unsigned int dto_aux,dir_aux;
   int i,j;
   unsigned int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int tam,salto;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_INCR|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_UNIFORME;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_INCR|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_INCR|MAP_ERR_SP_SUPERPOSICION;
#endif

   m3=m1|m2;
   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq1=dto1&(dto1<<1);
   dir_izq=dto1&(~dto_izq1);
   dto_izq=dto_izq1|spc_dato;
   if(dto_izq1) primer_uno=MAPU_primer_uno_de_dato(dto_izq1);
   else         primer_uno=MAP_primer_uno_de_dato(spc_dato);
   
   dir_izq2=dir_izq<<1;

   tam=a->tam;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliar (con unos)
   _F_MAP(map,0,0, 0,  0,dto,dir);
   _F_MAP(map,1,0,m2, m2,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //desplaza un bit a la izquierda en x1
   _F_MAP(map,0,0, m1, m1,dto_izq,dir);
   j=0;
#if UN_SALTO_EN_CASCADA_MAP == 1
   j++;
   while(dir_izq>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,0, m1, m3,dto_izq,dir|dir_izq);

   j++;
   while(dir_izq2>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0,  0, m2,dto_izq,dir|dir_izq2);
   //traslado de uno
   i=2;
   dir_aux=dir_izq2;
   while(tam>=(1<<(i+1))){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    j++;
    while(dir_aux>j){
     _F_MAP(map,6,0, 0, 0,spc_dato|dto_aux,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    i++;
   }
   //borra el primer bit
   _F_MAP(map,0,0,  0,  0,spc_dato,dir);
   _F_MAP(map,1,0,  0, m2,spc_dato,dir);
   //traslado de uno, proceso inverso
   i--;
   while(i>=1){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir);
    j=0;
    dir_aux=dir_aux>>1;
    j++;
    while(dir_aux>j){
     _F_MAP(map,6,0, 0, 0,spc_dato|dto_aux,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    i--;
   }
#else
   //primer desplazamiento
   dir_suma=dir|dir_izq;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto,  0, m2,dto_izq,dir_suma);
   _F_MAP(map,0,salto, m1, m3,dto_izq,dir_suma);

   j=dir_izq;
   dir_suma=dir|dir_izq2;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto, 0, m2,dto_izq,dir_suma);
   //traslado de uno
   i=2;
   dir_aux=dir_izq2;
   while(tam>=(1<<(i+1))){
    dto_aux=dto1&(dto1<<i);
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto_aux;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto, m2, m2,dto_suma,dir_suma);
    i++;
   }
   //borra el primer bit
   _F_MAP(map,0,0,  0,  0,spc_dato,dir);
   _F_MAP(map,1,0,  0, m2,spc_dato,dir);
   //traslado de uno, proceso inverso
   i--;
   while(i>=1){
    dto_aux=dto1&(dto1<<i);
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir);
    j=0;
    dir_aux=dir_aux>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto_aux;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto, m2, m2,dto_suma,dir_suma);
    i--;
   }
#endif
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,0,0,  0, m3,dto,dir);
   _F_MAP(map,1,0, m3, m3,dto,dir);

   _F_MAP(map,0,0,  0, m2,dto,dir);
   _F_MAP(map,1,0, m2, m3,dto,dir);
   }

   return 0;
}

/* T3: con saltos potencia de dos
cdym: con dato y m scara
*/
int MAPLOUET3_incremento_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,         // dato de la distribuci¢n compleja
        unsigned int dto1,             // dato
        unsigned int dir,              // direcci¢n
        unsigned int m1,               // operando
        unsigned int m2,               // auxiliar 1
        int seleccion_de_proceso)
{
   unsigned int dto,m3;
   unsigned int dto_izq1,dto_izq,dir_izq,dir_izq2;
   unsigned int dto_aux,dir_aux;
   int j;
   unsigned int aux;
   unsigned int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int salto;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;

   m3=m1|m2;
   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq1=dto1&(dto1<<1);
   dir_izq=dto1&(~dto_izq1);
   dto_izq=dto_izq1|spc_dato;
   if(dto_izq1) primer_uno=MAPU_primer_uno_de_dato(dto_izq1);
   else         primer_uno=MAP_primer_uno_de_dato(spc_dato);
   
   dir_izq2=dir_izq<<1;

   dto=spc_dato|dto1;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliar (con unos)
   _F_MAP(map,0,0, 0,  0,dto,dir);
   _F_MAP(map,1,0,m2, m2,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //desplaza un bit a la izquierda en x1
   _F_MAP(map,0,0, m1, m1,dto_izq,dir);
   j=0;
#if UN_SALTO_EN_CASCADA_MAP == 1
   j++;
   while(dir_izq>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,0, m1, m3,dto_izq,dir|dir_izq);

   j++;
   while(dir_izq2>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0,  0, m2,dto_izq,dir|dir_izq2);
   //traslado de uno
   dir_aux=dir_izq2;
   dto_aux=dto1&(dto1<<2);
   while(dto_aux>0){
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    j++;
    while(dir_aux>j){
     _F_MAP(map,6,0, 0, 0,spc_dato|dto_aux,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    dto_aux=dto1&(dto_aux<<1);
   }
   //borra el primer bit
   _F_MAP(map,0,0,  0,  0,spc_dato,dir);
   _F_MAP(map,1,0,  0, m2,spc_dato,dir);
   //traslado de uno, proceso inverso
   aux=dto1>>1;
   dto_aux=dto1&(~aux);
   while(dto1!=dto_aux){
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir);
    j=0;
    dir_aux=dir_aux>>1;
    j++;
    while(dir_aux>j){
     _F_MAP(map,6,0, 0, 0,spc_dato|dto_aux,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    aux>>=1;
    dto_aux=dto1&(~aux);
   }
#else
   //primer desplazamiento
   dir_suma=dir|dir_izq;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto,  0, m2,dto_izq,dir_suma);
   _F_MAP(map,0,salto, m1, m3,dto_izq,dir_suma);

   j=dir_izq;
   dir_suma=dir|dir_izq2;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto, 0, m2,dto_izq,dir_suma);
   //traslado de uno
   dir_aux=dir_izq2;
   dto_aux=dto1&(dto1<<2);
   while(dto_aux>0){
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto_aux;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto, m2, m2,dto_suma,dir_suma);
    dto_aux=dto1&(dto_aux<<1);
   }
   //borra el primer bit
   _F_MAP(map,0,0,  0,  0,spc_dato,dir);
   _F_MAP(map,1,0,  0, m2,spc_dato,dir);
   //traslado de uno, proceso inverso
   aux=dto1>>1;
   dto_aux=dto1&(~aux);
   while(dto1!=dto_aux){
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir);
    j=0;
    dir_aux=dir_aux>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto_aux;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto, m2, m2,dto_suma,dir_suma);
    aux>>=1;
    dto_aux=dto1&(~aux);
   }
#endif
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,0,0,  0, m3,dto,dir);
   _F_MAP(map,1,0, m3, m3,dto,dir);

   _F_MAP(map,0,0,  0, m2,dto,dir);
   _F_MAP(map,1,0, m2, m3,dto,dir);
   }

   return 0;
}

int MAPLOUET3_decremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3;
   unsigned int dto_izq1,dto_izq,dir_izq,dir_izq2;
   unsigned int dto_aux,dir_aux;
   int i,j;
   unsigned int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int tam,salto;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_INCR|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_UNIFORME;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_INCR|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_INCR|MAP_ERR_SP_SUPERPOSICION;
#endif

   m3=m1|m2;
   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq1=dto1&(dto1<<1);
   dir_izq=dto1&(~dto_izq1);
   dto_izq=dto_izq1|spc_dato;
   if(dto_izq1) primer_uno=MAPU_primer_uno_de_dato(dto_izq1);
   else         primer_uno=MAP_primer_uno_de_dato(spc_dato);
   
   dir_izq2=dir_izq<<1;

   tam=a->tam;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliar (con unos)
   _F_MAP(map,0,0, 0,  0,dto,dir);
   _F_MAP(map,1,0,m2, m2,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //desplaza un bit a la izquierda en x1
   _F_MAP(map,0,0, 0, m1,dto_izq,dir);
   j=0;
#if UN_SALTO_EN_CASCADA_MAP == 1
   j++;
   while(dir_izq>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,0,  0, m3,dto_izq,dir|dir_izq);

   j++;
   while(dir_izq2>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0,  0, m2,dto_izq,dir|dir_izq2);
   //traslado de uno
   i=2;
   dir_aux=dir_izq2;
   while(tam>=(1<<(i+1))){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    j++;
    while(dir_aux>j){
     _F_MAP(map,6,0, 0, 0,spc_dato|dto_aux,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    i++;
   }
   //borra el primer bit
   _F_MAP(map,0,0,  0,  0,spc_dato,dir);
   _F_MAP(map,1,0,  0, m2,spc_dato,dir);
   //traslado de uno, proceso inverso
   i--;
   while(i>=1){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir);
    j=0;
    dir_aux=dir_aux>>1;
    j++;
    while(dir_aux>j){
     _F_MAP(map,6,0, 0, 0,spc_dato|dto_aux,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    i--;
   }
#else
   //primer desplazamiento
   dir_suma=dir|dir_izq;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto,  0, m2,dto_izq,dir_suma);
   _F_MAP(map,0,salto,  0, m3,dto_izq,dir_suma);

   j=dir_izq;
   dir_suma=dir|dir_izq2;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto, 0, m2,dto_izq,dir_suma);
   //traslado de uno
   i=2;
   dir_aux=dir_izq2;
   while(tam>=(1<<(i+1))){
    dto_aux=dto1&(dto1<<i);
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto_aux;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto, m2, m2,dto_suma,dir_suma);
    i++;
   }
   //borra el primer bit
   _F_MAP(map,0,0,  0,  0,spc_dato,dir);
   _F_MAP(map,1,0,  0, m2,spc_dato,dir);
   //traslado de uno, proceso inverso
   i--;
   while(i>=1){
    dto_aux=dto1&(dto1<<i);
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir);
    j=0;
    dir_aux=dir_aux>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto_aux;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto, m2, m2,dto_suma,dir_suma);
    i--;
   }
#endif
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,0,0,  0, m3,dto,dir);
   _F_MAP(map,1,0, m3, m3,dto,dir);

   _F_MAP(map,0,0,  0, m2,dto,dir);
   _F_MAP(map,1,0, m2, m3,dto,dir);
   }

   return 0;
}

/* T4: de dos bits */
int MAPLOT4_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3;
   int salto;
   int i,j;
   unsigned int dir_suma;
   unsigned int primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_INCR|MAP_ERR_FD_DISTINTO;
   //el tama¤o de los datos no puede ser mayor de dos bits
   if(a->tam>2) return MAP_ERR_INCR|MAP_ERR_FD_OTRO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_INCR|MAP_ERR_SP_SUPERPOSICION;
#endif

   m3=m1|m2;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliar
   _F_MAP(map,0,0, 0,  0,dto,dir);
   _F_MAP(map,1,0, 0, m2,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //comienzo de proceso
   _F_MAP(map,0,0, 0, m1,spc_dato,dir);
   j=0;
#if UN_SALTO_EN_CASCADA_MAP == 1
   j++;
   while(dto1>j){
    _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
    j++;
   }
   _F_MAP(map,7,0, m2, m2,spc_dato,dir|dto1);
#else
   primer_uno=MAP_primer_uno_de_dato(spc_dato);
   dir_suma=dir|dto1;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,spc_dato,primer_uno);
   _F_MAP(map,7,salto, m2, m2,spc_dato,dir_suma);
#endif
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,0,0,  0, m3,dto,dir);
   _F_MAP(map,1,0, m3, m3,dto,dir);

   _F_MAP(map,0,0, m1, m3,dto,dir);
   _F_MAP(map,1,0, m2, m3,dto,dir);
   }

   return 0;
}

int MAPLOT4_decremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3;
   int salto;
   int i,j;
   unsigned int dir_suma;
   unsigned int primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_INCR|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_INCR|MAP_ERR_FD_DISTINTO;
   //el tama¤o de los datos no puede ser mayor de dos bits
   if(a->tam>2) return MAP_ERR_INCR|MAP_ERR_FD_OTRO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_INCR|MAP_ERR_SP_SUPERPOSICION;
#endif

   m3=m1|m2;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliar
   _F_MAP(map,0,0, 0,  0,dto,dir);
   _F_MAP(map,1,0, 0, m2,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //comienzo de proceso
   _F_MAP(map,0,0,m1,m1,spc_dato,dir);
   j=0;
#if UN_SALTO_EN_CASCADA_MAP == 1
   j++;
   while(dto1>j){
    _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
    j++;
   }
   _F_MAP(map,7,0, m2, m2,spc_dato,dir|dto1);
#else
   primer_uno=MAP_primer_uno_de_dato(spc_dato);
   dir_suma=dir|dto1;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,spc_dato,primer_uno);
   _F_MAP(map,7,salto, m2, m2,spc_dato,dir_suma);
#endif
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,0,0,  0, m3,dto,dir);
   _F_MAP(map,1,0, m3, m3,dto,dir);

   _F_MAP(map,0,0, m1, m3,dto,dir);
   _F_MAP(map,1,0, m2, m3,dto,dir);
   }

   return 0;
}






/**************************************************/


/* Configura datos con par metros sencillos. Para datos que poseen solo un
bit por cada celda */
/*
int MAP_configura_dato(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                       int tam,                //tama¤o en celdas del dato
                       int coma,               //posici¢n en bits de la coma
                       int ub_h,               //¡ndice de la ubicaci¢n horizontal
                       int ub_v                //¡ndice de la ubicaci¢n vertical
                      )
{
   int aux;

   aux=calcula_valor_minimo_potencia_de_dos(tam);
   if((coma>=0)&&(coma<aux)) fd->coma=coma;
   else {
    fd->coma=0;
    fd->error|=MAP_ERROR_COMA;
   }
   fd->dato_patron=(aux-1)<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   fd->dir_patron=(aux<<MAP_CONSTANTE_DE_DESPLAZAMIENTO)*ub_h+ub_v;
   calcula_cantidad_de_bits_del_formato(fd);

   return 0;
}
*/
/* Configura datos con par metros binarios. Para todo tipo de datos */
/*
int MAP_configura_dato_b(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                         int dto,             //dato de la selecci¢n por patr¢n
                         int dir,             //direcci¢n de la selecci¢n por patr¢n
                         int coma             //posici¢n en bits de la coma
                        )
{
   fd->dato_patron=dto;
   fd->dir_patron=dir;
   calcula_cantidad_de_bits_del_formato(fd);

   if((coma>=0)&&(coma<fd->tam)) fd->coma=coma;
   else {
    fd->coma=0;
    fd->error|=MAP_ERROR_COMA;
   }

   return 0;
}
*/

int imprime_cadena(const char *cad)
{
   gotoxy(1,5);
   printf("%s",cad);
}

/*
int inicializa_datos(MAP_FORMATO_DE_DATO **fd)
{
   int i;

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]=calloc(1,sizeof(struct MAP_FORMATO_DE_DATO));
   }

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
    fd[i]->acceso=0;
    fd[i]->dato_patron=0;
    fd[i]->dir_patron=0;
    fd[i]->tam=8;
    fd[i]->coma=0;
    fd[i]->error=0;
    fd[i]->dato=0;
   }

   return 0;
}
*/




int main(int *argc, char **argv)
{
   int i,j;
   char let,cad[256];
   long double a,b;
   unsigned int sp_dato,sp_dir;
   MAP *map;
   MAP_FORMATO_DE_DATO *fd[MAXIMA_CANTIDAD_DE_DATOS];
   INSTRUCCION_MAP _instr={
                           0,0,0,0,0,0,//instrucci¢n
                           NULL,
                           0,
                           NULL
                          };
   MAP_ELEMENTO_DE_PROCESAMIENTO ep;
   int elemento_1,elemento_2,elemento_3;
   int tam_de_ep,tam_bit;
   int activa_proceso;

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   
   // tama¤o del elemento de procesamiento
   tam_de_ep=128;
   tam_bit=32;

   inicializa_datos(fd);
/*
   MAP_configura_dato_b(fd[0],0x7c,0x0,0);
   MAP_configura_dato_b(fd[1],0x7c,0x1,0);
   MAP_configura_dato_b(fd[2],0x7c,0x2,0);
*/

   MAP_configura_dato_b(fd[0],0x3c,0x0,0);
   MAP_configura_dato_b(fd[1],0x3c,0x1,0);
   MAP_configura_dato_b(fd[2],0x3c,0x2,0);


/*
  // incremento de dos bits
   MAP_configura_dato_b(fd[0],0x4,0x0,0);
   MAP_configura_dato_b(fd[1],0x4,0x1,0);
   MAP_configura_dato_b(fd[2],0x4,0x2,0);
*/
   //--------- SIN - DISTRIBUCIàN COMPLEJA --------------
   inicializa_dc_MAP(&ep,tam_de_ep);

   i=calcula_palabra_dc_MAP(&ep);

   clrscr();
   printf  (" DATOS DE MEMORIA:");
   printf("\n ----------------\n");
   printf("\n Cantidad de bits por celda: %d",CANTIDAD_DE_BITS_MAP);
   printf("\n Memoria disponible: %d",map_g.tam);
   getch();
   // Crea un bloque de 3 palabras
   map=asignar_MAP(3,i);
   if(map==NULL) {
    fprintf(stderr,"\nNo hay suficiente memoria asociativa");
    exit(1);
   }
//    sprintf(cad,"bits de celdas (i=2,q=%d)",j);
//    imprime_cadena(cad);


   //--------------- PRUEBA FUNCIONES ------------------
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
////   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-1011.222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],3);
//   escribe_dato_distribuido(map,0,0,fd[0]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-1011.222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],-201.51222);
//   escribe_dato_distribuido(map,0,0,fd[1]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-201.51222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[2],-6201.615);
//   escribe_dato_distribuido(map,0,0,fd[2]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-6201.615);
   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

   /*********************************************/
   activa_proceso=MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN;
   /*********************************************/

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO LOT1 (+)          ");
   i=MAPLOT1_incremento(map,0,0,fd[0],fd[1],activa_proceso);
   imprime_cadena(" Fin de INCREMENTO  LOT1      ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/
/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO   LOT1 cdym (+)  ");
   //MAPLOT1_incremento_cdym(MAP *map, // puntero del bloque
   //     unsigned int spc_dato,        // dato de la distribuci¢n compleja
   //     unsigned int dto1,            // dato
   //     unsigned int dir,             // direcci¢n
   //     unsigned int m1,              // operando
   //     unsigned int m2,              // auxiliar 1
   //     int seleccion_de_proceso)
   i=MAPLOT1_incremento_cdym(map,0,0xf,0, 1,2,activa_proceso);
   imprime_cadena(" Fin de INCREMENTO  LOT1 cdym");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO LOT6 cdym (+)  ");
   //MAPLOT1_incremento_cdym(MAP *map, // puntero del bloque
   //     unsigned int spc_dato,        // dato de la distribuci¢n compleja
   //     unsigned int dto1,            // dato
   //     unsigned int dir,             // direcci¢n
   //     unsigned int m1,              // operando
   //     unsigned int m2,              // auxiliar 1
   //     int seleccion_de_proceso)
   i=MAPLOT6_incremento_cdym(map,0,0xf,0, 1,2,activa_proceso);
   imprime_cadena(" Fin de INCREMENTO  LOT6 cdym");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/
/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO   LOT1 (-)        ");
   i=MAPLOT1_decremento(map,0,0,fd[0],fd[1],activa_proceso);
   imprime_cadena(" Fin de DECREMENTO  LOT1      ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO   LOUT2 (+)       ");
   i=MAPLOUT2_incremento(map,0,0,fd[0],fd[1],fd[2],activa_proceso);
   imprime_cadena(" Fin de INCREMENTO  LOUT2     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO   LOUT2 (-)       ");
   i=MAPLOUT2_decremento(map,0,0,fd[0],fd[1],fd[2],activa_proceso);
   imprime_cadena(" Fin de DECREMENTO  LOUT2     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/


   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO   LOUT3 (+)       ");
   i=MAPLOUET3_incremento(map,0,0,fd[0],fd[1],activa_proceso);
   imprime_cadena(" Fin de INCREMENTO  LOUT3     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO   LOUT3 cdym(+)   ");
   //MAPLOUET3_incremento_cdym(MAP *map,// puntero del bloque
   //     unsigned int spc_dato,         // dato de la distribuci¢n compleja
   //     unsigned int dto1,             // dato
   //     unsigned int dir,              // direcci¢n
   //     unsigned int m1,               // operando
   //     unsigned int m2,               // auxiliar 1
   //     int seleccion_de_proceso)
   i=MAPLOUET3_incremento_cdym(map,0,0xf,0, 1,2,activa_proceso);
   imprime_cadena(" Fin de INCREMENTO  LOUT3 cdym");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO   LOUT3 (-)       ");
   i=MAPLOUET3_decremento(map,0,0,fd[0],fd[1],activa_proceso);
   imprime_cadena(" Fin de DECREMENTO  LOUT3     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO   LOT4 (+)       ");
   i=MAPLOT4_incremento(map,0,0,fd[0],fd[1],activa_proceso);
   imprime_cadena(" Fin de INCREMENTO  LOT4     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO   LOT4 (-)       ");
   i=MAPLOT4_decremento(map,0,0,fd[0],fd[1],activa_proceso);
   imprime_cadena(" Fin de DECREMENTO  LOT4     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
///////////////////////////////
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO LOUT3 (+)       ");
   i=MAPLOUT3_incremento(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de INCREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
///////////////////////////////
   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO LOUT3 (-)       ");
   i=MAPLOUT3_decremento(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de DECREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO LOUT2 (+)       ");
   i=MAPLOUT2_incremento(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de INCREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO LOUT2 (-)       ");
   i=MAPLOUT2_decremento(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de DECREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

