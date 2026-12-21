/*
  PRUEBA FUNCIONES DEL ARCHIVO " mapfap.c"

  Funciones:
  ---------

- AritmÈtica:


- Funciones matem·ticas:


- Funciones para la comparaciÛn:


- Complemento:


- Incremento y decremento:


- ConversiÛn:


- ManipulaciÛn de bits:


- Operaciones booleanas:



  FECHA: 10-11-2004
  CREADOR: DIEGO GERARDO LARROSA
*/


/*******************************************************************************
                         AritmÇtica
*******************************************************************************/

/* Anula las funciones de suma definidas en 'mapfap' */
#define DEFINE_FUNCIONES_ARITMETICAS_SUMA_MAP




//Cambia la configuraci¢n
//#include "cmap_01.h"
#include "cmap_02.h"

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
   //imprime_cadena("                                    ");
   gotoxy(48,5);
   printf("Nß de instr:%4d",vg_numero_de_instruccion);

   muestra_valores_de_la_memoria_MAP();
}


/**************************************************/


/***************************************************
          Desarrollo previo de "mapfap.c"

          Funciones de manipulaci¢n de bits
          *************************************
*/



/* Incremento y decremento */

/*
MAP: funci¢n para la memoria asociativa

O;   funci¢n que posee un algoritmo que funciona s¢lo si los datos est†n
  ordenados verticalmente

 ORDEN VERTICAL:
 -------------------
 | € € € € € € € € | --> dato 1, primera fila
 |                 |
 | € € € € € € € € | --> dato 2, segunda fila
 |                 |
 | € € € € € € € € | --> dato 3, tercera fila
 -------------------
 
-----------------------------------------------------------------------

L:   Funciona s¢lo si los datos est†n alineados, no tienen m†s de un
  bit por celda
                                  ⁄--> celda 2
                                  ≥ ⁄--> celda 1
 --------------------------------------
 | € € € ∞  € € € ∞  € € € ∞  € € € ∞ | ---> primer bit de cada celda
 |                                    |
 | € € € €  € € € €  € € € €  € € € € |
 |                                    |
 | € € € €  € € € €  € € € €  € € € € |
 |                                    |
 | € € € €  € € € €  € € € €  € € € € |
 --------------------------------------

-----------------------------------------------------------------------

U:   Funciona s¢lo si los datos est†n separados uniformemente

SEPARACI‡N UNIFORME:
                              4 celdas
          <------> <------> <------>
 --------------------------------------
 | € € € ∞  € € € ∞  € € € ∞  € € € ∞ |
 |                                    |
 --------------------------------------

SEPARACI‡N NO UNIFORME:
                              3 celdas
                            <----> ⁄--> 1 celda
 --------------------------------------
 | € € ∞ ∞  € € ∞ ∞  € € ∞ ∞  € € ∞ ∞ |
 |                                    |
 --------------------------------------
 
-----------------------------------------------------------------------

E:   Funciona s¢lo si los datos est†n ubicados en la primer celda

UBICACI‡N ESPECIAL:
                   posici¢n = 4 x 2 = 8
                  ≥                  posici¢n = 4 x 0 = 0
                                   
 --------------------------------------
 | € € € ∞  € € € ∞  € € € ∞  € € € ∞ |
 |                                    |
 --------------------------------------

UBICACI‡N NO ESPECIAL:
                 posici¢n = 4 x 2 + 1 = 9
                ≥                  posici¢n = 4 x 0 + 1 = 1
                                 
 --------------------------------------
 | € € ∞ €  € € ∞ €  € € ∞ €  € € ∞ € |
 |                                    |
 --------------------------------------

-----------------------------------------------------------------------

I:   Funciona s¢lo si los datos est†n ubicados en la £ltima celda

UBICACI‡N ESPECIAL INVERSA:
             posici¢n = 4 x 2 + 3 = 11
            ≥                  posici¢n = 4 x 0 + 3 = 3
                             
 --------------------------------------
 | ∞ € € €  ∞ € € €  ∞ € € €  ∞ € € € |
 |                                    |
 --------------------------------------

UBICACI‡N NO ESPECIAL INVERSA:
                 posici¢n = 4 x 2 + 1 = 9
                ≥                  posici¢n = 4 x 0 + 1 = 1
                                 
 --------------------------------------
 | € € ∞ €  € € ∞ €  € € ∞ €  € € ∞ € |
 |                                    |
 --------------------------------------


-----------------------------------------------------------------------

S:   Funciona s¢lo si los datos est†n separados por m†s de una celda

SEPARACI‡N DE DOS CELDAS:
                               2 celdas
      <-> <-> <-> <-> <-> <-> <->
 -----------------------------------
 | € ∞ € ∞ € ∞ € ∞ € ∞ € ∞ € ∞ € ∞ |
 |                                 |
 -----------------------------------

SEPARACI‡N DE CUATRO CELDAS:
                               4 celdas
          <-----> <-----> <----->
 -----------------------------------
 | € € € ∞ € € € ∞ € € € ∞ € € € ∞ |
 |                                 |
 -----------------------------------
*/


//DE COMPLEMENTO A UNO A COMPLEMENTO A DOS
int _MAPOLUE_de_complemento_a_1_a_complemento_a_2(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcciÛn de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // operando en complemento a uno
        MAP_FORMATO_DE_DATO *r,  // resultado en complemento a dos
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2, // auxiliar 2
        int seleccion_de_proceso)
{
   int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6,m7;
   int i,j;
   int salto;
   int ultimo_bit,dto_completo;
   int primer_uno;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return -1;
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
   if(MAP_compara_formato_de_dato(a,x2)) return -1;

   if(MAP_controla_uniforme_formato_de_dato(a)) return -2;

   if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return -3;
   if(r->tipo!=MAP_COMPLEMENTO_A_DOS) return -3;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return -4;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=m2|m4;
   m6=m3|m4;
   m7=m2|m3|m4;

   ultimo_bit=dto1&(~(dto1>>1));
   dto_completo=(ultimo_bit<<1)-1;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m7,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //compara el £ltimo bit de 'a'
   _F_MAP(map,0,0,m1,m1,spc_dato,dir|dto1);
   if(dto_completo>dto1){
    //traslada la comparaci¢n al £ltimo bit de la palabra
    primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto1,dir|dto_completo,spc_dato,primer_uno);
    _F_MAP(map,6,salto, 0,  0,spc_dato,dir|dto_completo);
   }
   //expansi¢n del £ltimo bit
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   //escribe
   _F_MAP(map,1,0,m6,m6,dto,dir);
   //copia 'a' en 'r'
   _F_MAP(map,0,0,m1,m1,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);
   //incremento con saltos potencia de dos
   MAPLOUET3_incremento(map,spc_dato,spc_dir,r,x2,MAP_SEL_P_MEDIO);
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,0,0,m3,m7,dto,dir);
   _F_MAP(map,1,0,m5,m5,dto,dir);

   _F_MAP(map,0,0,m3,m6,dto,dir);
   _F_MAP(map,1,0,m4,m5,dto,dir);
   }

   return 0;
}










#ifndef MAP_CONTROLA_SUMA_CON_DOS_AUXILIARES
 #define MAP_CONTROLA_SUMA_CON_DOS_AUXILIARES  8
#endif

/* Suma en complemento a dos, con dos l°neas auxiliares
cdym: con dato y m†scara
*/
int MAPOLUE_suma_con_dos_auxiliares_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // operando 1
        unsigned int m2,            // operando 2
        unsigned int m3,            // resultado
        unsigned int m4,            // auxiliar 1
        unsigned int m5)            // auxiliar 2
{
   unsigned int dto, m6,m7,m8,m9;
   int salto,tam,cont;
   unsigned int dto_aux,dir_aux,aux,dto_resto;
   unsigned int dto_suma,dir_suma,dto_suma2;
   unsigned int primer_uno,ultimo_uno;
   
   dto=dto1|spc_dato;

   m6=m3|m4|m5;
   m7=m3|m5;
   m8=m1|m2;
   m9=m3|m4;

   primer_uno=dto1&(~(dto1<<1));//primer uno de dto1
   ultimo_uno=dto1&(~(dto1>>1));//£ltimo uno de dto1
   tam=(ultimo_uno/primer_uno)<<1;
   
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m7,m6,dto,dir);
   
   _F_MAP(map,0,0, 0,m8,dto,dir);
   _F_MAP(map,1,0, 0,m7,dto,dir);
   _F_MAP(map,0,0,m8,m8,dto,dir);
   _F_MAP(map,1,0,m4,m6,dto,dir);

   if(tam==1) return 0;//hasta un bit
   
   //primer incremento
   aux=dto1<<1;
   dto_aux=dto1&aux;
   dir_aux=dto1&(~aux);
   primer_uno=MAPU_primer_uno_de_dato(dto_aux);
   dto_suma=spc_dato|dto_aux;
   dir_suma=dir|dir_aux;

   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,7,salto,m3,m3,dto_suma,dir_suma);
   _F_MAP(map,6,salto,m5,m5,dto_suma,dir_suma);
   _F_MAP(map,1,0,m4,m9,dto_suma,dir_suma);

   if(tam<=2) return 0;//hasta 2 bits

   cont=2;
   while(tam>cont){
    if(cont>=MAP_CONTROLA_SUMA_CON_DOS_AUXILIARES) break;
    cont<<=1;//multiplica por dos
    //segundo incremento
    dto_resto=dto1&(~aux);
    aux<<=1;
    dto_aux=dto1&aux;
    dir_aux<<=1;
    primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    dto_suma=spc_dato|dto_aux;
    dir_suma=dir|dir_aux;
    dto_suma2=dto_suma|dto_resto;
    
    //borra auxiliar (pone unos)
    _F_MAP(map,0,0, 0, 0,dto_suma2,dir_suma);
    _F_MAP(map,1,0,m5,m5,dto_suma2,dir_suma);
    //copia en auxiliar
    _F_MAP(map,0,0, 0, m3,dto_suma2,dir_suma);
    _F_MAP(map,1,0, 0, m5,dto_suma2,dir_suma);
   
    _F_MAP(map,0,0,m4,m4,dto_suma,dir|dto_resto);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto_resto,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m3,m3,dto_suma,dir_suma);
    _F_MAP(map,6,salto,m5,m5,dto_suma,dir_suma);
    
    MAPLOT1_incremento_cdym(map,dto_suma,dto_resto,dir_suma,m3,m5,6);
    
    _F_MAP(map,1,0,m4,m4,dto_suma,dir_suma|dto_resto);
   }

   if(tam<=4) return 0;//hasta 4 bits

   // inicializa con unos
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m5,m5,dto,dir);

   while(tam>cont){
    cont<<=1;//multiplica por dos
    //segundo incremento
    dto_resto=dto1&(~aux);
    aux<<=1;
    dto_aux=dto1&aux;
    dir_aux<<=1;
    primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    dto_suma=spc_dato|dto_aux;
    dir_suma=dir|dir_aux;
    dto_suma2=dto_suma|dto_resto;

    MAPLOUET3_incremento_cdym(map,dto_suma,dto_resto,dir_suma,m3,m5,2);
    _F_MAP(map,0,0, 0,m4,dto_suma,dir|dto_resto);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto_resto,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma);
    MAPUE_expansion_con_escritura(map,dto_suma,dto_resto,dir_suma,m5,m5);
    MAPLOUET3_incremento_cdym(map,dto_suma,dto_resto,dir_suma,m3,m5,4);
    _F_MAP(map,1,0,m4,m4,dto_suma,dir_suma|dto_resto);
   }

   return 0;
}

/* Suma en complemento a dos, con dos l°neas auxiliares
*/
int MAPOLUE_suma_con_dos_auxiliares_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2)    // auxiliar 2
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4,m5, m6,m7,m8,m9;
   int salto,tam,cont;
   unsigned int dto_aux,dir_aux,aux,dto_resto;
   unsigned int dto_suma,dir_suma,dto_suma2;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;
   
#if CANTIDAD_DE_BITS_MAP < 8
   return 1;//Error de sistema
#endif
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
   //if(r->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m5;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   m6=m3|m4|m5;
   m7=m3|m5;
   m8=m1|m2;
   m9=m3|m4;

   tam=a->tam;
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m7,m6,dto,dir);
   
   _F_MAP(map,0,0, 0,m8,dto,dir);
   _F_MAP(map,1,0, 0,m7,dto,dir);
   _F_MAP(map,0,0,m8,m8,dto,dir);
   _F_MAP(map,1,0,m4,m6,dto,dir);

   if(tam==1) return 0;//hasta un bit
   
   //primer incremento
   aux=dto1<<1;
   dto_aux=dto1&aux;
   dir_aux=dto1&(~aux);
   primer_uno=MAPU_primer_uno_de_dato(dto_aux);
   dto_suma=spc_dato|dto_aux;
   dir_suma=dir|dir_aux;

   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,7,salto,m3,m3,dto_suma,dir_suma);
   _F_MAP(map,6,salto,m5,m5,dto_suma,dir_suma);
   _F_MAP(map,1,0,m4,m9,dto_suma,dir_suma);

   if(tam<=2) return 0;//hasta 2 bits

   cont=2;
   while(tam>cont){
    if(cont>=MAP_CONTROLA_SUMA_CON_DOS_AUXILIARES) break;
    cont<<=1;//multiplica por dos
    //segundo incremento
    dto_resto=dto1&(~aux);
    aux<<=1;
    dto_aux=dto1&aux;
    dir_aux<<=1;
    primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    dto_suma=spc_dato|dto_aux;
    dir_suma=dir|dir_aux;
    dto_suma2=dto_suma|dto_resto;
    
    //borra auxiliar (pone unos)
    _F_MAP(map,0,0, 0, 0,dto_suma2,dir_suma);
    _F_MAP(map,1,0,m5,m5,dto_suma2,dir_suma);
    //copia en auxiliar
    _F_MAP(map,0,0, 0, m3,dto_suma2,dir_suma);
    _F_MAP(map,1,0, 0, m5,dto_suma2,dir_suma);
   
    _F_MAP(map,0,0,m4,m4,dto_suma,dir|dto_resto);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto_resto,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m3,m3,dto_suma,dir_suma);
    _F_MAP(map,6,salto,m5,m5,dto_suma,dir_suma);
    
    MAPLOT1_incremento_cdym(map,dto_suma,dto_resto,dir_suma,m3,m5,6);
    
    _F_MAP(map,1,0,m4,m4,dto_suma,dir_suma|dto_resto);
   }

   if(tam<=4) return 0;//hasta 4 bits

   // inicializa con unos
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m5,m5,dto,dir);

   while(tam>cont){
    cont<<=1;//multiplica por dos
    //segundo incremento
    dto_resto=dto1&(~aux);
    aux<<=1;
    dto_aux=dto1&aux;
    dir_aux<<=1;
    primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    dto_suma=spc_dato|dto_aux;
    dir_suma=dir|dir_aux;
    dto_suma2=dto_suma|dto_resto;

    MAPLOUET3_incremento_cdym(map,dto_suma,dto_resto,dir_suma,m3,m5,2);
    _F_MAP(map,0,0, 0,m4,dto_suma,dir|dto_resto);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto_resto,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma);
    MAPUE_expansion_con_escritura(map,dto_suma,dto_resto,dir_suma,m5,m5);
    MAPLOUET3_incremento_cdym(map,dto_suma,dto_resto,dir_suma,m3,m5,4);
    _F_MAP(map,1,0,m4,m4,dto_suma,dir_suma|dto_resto);
   }

   return 0;
}

/* Suma en complemento a dos, con una l°nea auxiliar.
cdym: con dato y m†scara
*/
int MAPOLUE_suma_con_un_auxiliar_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // operando 1
        unsigned int m2,            // operando 2
        unsigned int m3,            // resultado
        unsigned int m4)            // auxiliar 1
{
   unsigned int dto, m5,m6;
   int salto,tam,cont;
   unsigned int dto_aux,dir_aux,aux,dto_resto;
   unsigned int dto_suma,dir_suma,dto_suma2;
   unsigned int primer_uno,ultimo_uno;
   
   dto=dto1|spc_dato;

   primer_uno=dto1&(~(dto1<<1));//primer uno de dto1
   ultimo_uno=dto1&(~(dto1>>1));//£ltimo uno de dto1
   tam=(ultimo_uno/primer_uno)<<1;

   m5=m1|m2;
   m6=m3|m4;

   //borra auxiliares, escribe unos
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m3,m6,dto,dir);
   
   _F_MAP(map,0,0, 0,m5,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   _F_MAP(map,0,0,m5,m5,dto,dir);
   _F_MAP(map,1,0,m4,m6,dto,dir);

   if(tam==1) return 0;//hasta un bit
   
   //primer incremento
   aux=dto1<<1;
   dto_aux=dto1&aux;
   dir_aux=dto1&(~aux);
   primer_uno=MAPU_primer_uno_de_dato(dto_aux);
   dto_suma=spc_dato|dto_aux;
   dir_suma=dir|dir_aux;

   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,6,salto, 0,m3,dto_suma,dir_suma);
   _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
   _F_MAP(map,6,salto,m1,m5,dto_suma,dir_suma);
   _F_MAP(map,1,0,m4,m6,dto_suma,dir_suma);
   _F_MAP(map,6,salto,m2,m5,dto_suma,dir_suma);
   _F_MAP(map,1,0,m4,m6,dto_suma,dir_suma);

   if(tam<=2) return 0;//hasta 2 bits

   cont=2;
   while(tam>cont){
    cont<<=1;//multiplica por dos
    //segundo incremento
    dto_resto=dto1&(~aux);
    aux<<=1;
    dto_aux=dto1&aux;
    dir_aux<<=1;
    primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    dto_suma=spc_dato|dto_aux;
    dir_suma=dir|dir_aux;
    dto_suma2=dto_suma|dto_resto;

    _F_MAP(map,0,0,m4,m4,dto_suma,dir|dto_resto);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto_resto,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,6,salto, 0,m3,dto_suma,dir_suma);
    _F_MAP(map,1,0,m6,m6,dto_suma,dir_suma);
    _F_MAP(map,6,salto,m3,m6,dto_suma,dir_suma);
    _F_MAP(map,1,0,m4,m6,dto_suma,dir_suma);
    
    MAPLOT6_incremento_cdym(map,dto_suma,dto_resto,dir_suma,m3,m4,2);
    
    _F_MAP(map,6,salto, 0,m3,dto_suma,dir_suma|dto_resto);
    _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma|dto_resto);
    _F_MAP(map,6,salto,m1,m5,dto_suma,dir_suma|dto_resto);
    _F_MAP(map,1,0,m4,m6,dto_suma,dir_suma|dto_resto);
    _F_MAP(map,6,salto,m2,m5,dto_suma,dir_suma|dto_resto);
    _F_MAP(map,1,0,m4,m6,dto_suma,dir_suma|dto_resto);
   }

   return 0;
}

/* Suma en complemento a dos, con una l°nea auxiliar.
*/
int MAPOLUE_suma_con_un_auxiliar_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6;
   int salto,tam,cont;
   unsigned int dto_aux,dir_aux,aux,dto_resto;
   unsigned int dto_suma,dir_suma,dto_suma2;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
   //if(r->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m1|m2;
   m6=m3|m4;

   tam=a->tam;
   //borra auxiliares, escribe unos
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m3,m6,dto,dir);
   
   _F_MAP(map,0,0, 0,m5,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   _F_MAP(map,0,0,m5,m5,dto,dir);
   _F_MAP(map,1,0,m4,m6,dto,dir);

   if(tam==1) return 0;//hasta un bit
   
   //primer incremento
   aux=dto1<<1;
   dto_aux=dto1&aux;
   dir_aux=dto1&(~aux);
   primer_uno=MAPU_primer_uno_de_dato(dto_aux);
   dto_suma=spc_dato|dto_aux;
   dir_suma=dir|dir_aux;

   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,6,salto, 0,m3,dto_suma,dir_suma);
   _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
   _F_MAP(map,6,salto,m1,m5,dto_suma,dir_suma);
   _F_MAP(map,1,0,m4,m6,dto_suma,dir_suma);
   _F_MAP(map,6,salto,m2,m5,dto_suma,dir_suma);
   _F_MAP(map,1,0,m4,m6,dto_suma,dir_suma);

   if(tam<=2) return 0;//hasta 2 bits

   cont=2;
   while(tam>cont){
    cont<<=1;//multiplica por dos
    //segundo incremento
    dto_resto=dto1&(~aux);
    aux<<=1;
    dto_aux=dto1&aux;
    dir_aux<<=1;
    primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    dto_suma=spc_dato|dto_aux;
    dir_suma=dir|dir_aux;
    dto_suma2=dto_suma|dto_resto;

    _F_MAP(map,0,0,m4,m4,dto_suma,dir|dto_resto);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto_resto,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,6,salto, 0,m3,dto_suma,dir_suma);
    _F_MAP(map,1,0,m6,m6,dto_suma,dir_suma);
    _F_MAP(map,6,salto,m3,m6,dto_suma,dir_suma);
    _F_MAP(map,1,0,m4,m6,dto_suma,dir_suma);
    
    MAPLOT6_incremento_cdym(map,dto_suma,dto_resto,dir_suma,m3,m4,2);
    
    _F_MAP(map,6,salto, 0,m3,dto_suma,dir_suma|dto_resto);
    _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma|dto_resto);
    _F_MAP(map,6,salto,m1,m5,dto_suma,dir_suma|dto_resto);
    _F_MAP(map,1,0,m4,m6,dto_suma,dir_suma|dto_resto);
    _F_MAP(map,6,salto,m2,m5,dto_suma,dir_suma|dto_resto);
    _F_MAP(map,1,0,m4,m6,dto_suma,dir_suma|dto_resto);
   }

   return 0;
}

/* Suma en complemento a uno, con dos l°neas auxiliares
*/
int MAPOLUE_suma_con_dos_auxiliares_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2)    // auxiliar 2
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4,m5;
   int salto;
   unsigned int dto_completo;
   unsigned int dir_suma;
   unsigned int primer_uno,ultimo_uno;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
   //if(r->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m5;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   MAPOLUE_suma_con_dos_auxiliares_cdym(map,spc_dato,dto1,dir,m1,m2,m3,m4,m5);

   MAPLOUET3_incremento_cdym(map,spc_dato,dto1,dir,m3,m5,3);

   ultimo_uno=dto1&(~(dto1>>1));
   dto_completo=(ultimo_uno<<1)-1;
   dir_suma=dir|dto_completo;

   //compara el bit de acarreo
   //- si es cero escribe unos y no incrementa
   _F_MAP(map,0,0, 0,m4,spc_dato,dir|dto1);
   if(dto_completo>dto1){
    //traslada la comparaci¢n al £ltimo bit de la palabra
    primer_uno=MAP_primer_uno_de_dato(spc_dato);
    dir_suma=dir|dto_completo;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto1,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,6,salto, 0,  0,spc_dato,dir_suma);
   }
   //expansi¢n del £ltimo bit
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m5,m5,dto,dir);

   MAPLOUET3_incremento_cdym(map,spc_dato,dto1,dir,m3,m5,4);

   return 0;
}


/* T3: con saltos potencia de dos
cdym: con dato y m†scara
 Para la suma en complemento a 1
*/
int MAPLOUET3_incremento_para_c1_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,         // dato de la distribuci¢n compleja
        unsigned int dto1,             // dato
        unsigned int dir,              // direcci¢n
        unsigned int m1,               // operando
        unsigned int m2,               // auxiliar 1
        int seleccion_de_proceso)
{
   int j;
   unsigned int dto,m3;
   unsigned int dto_izq1,dto_izq,dir_izq,dir_izq2;
   unsigned int dto_aux,dir_aux;
   unsigned int aux;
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
   //borra auxiliar (con unos), menos el pen£ltimo bit
   _F_MAP(map,0,0, 0,  0,dto,dir);
   //no selecciona el £ltimo bit, para la escritura de uno
   _F_MAP(map,0,0,m2, m2,spc_dato,dir|dto1);
   _F_MAP(map,1,0,m2, m2,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //desplaza un bit a la izquierda en x1
   _F_MAP(map,0,0, m1, m1,dto_izq,dir);
   //no selecciona el pen£ltimo bit, m2 posee uno
   _F_MAP(map,0,0,  0, m2,spc_dato,dir|dto_izq1);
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
    //no selecciona el £ltimo bit, para la escritura de uno,
    //para el £ltimo paso
    if(dto_aux==dto_izq1){
     //no selecciona el £ltimo bit, para la escritura de uno
     _F_MAP(map,0,0,m2, m2,spc_dato,dir|dto1);
     j=dto1;
     j--;
     while(dto_izq1<j){
      _F_MAP(map,2,0, 0, 0,spc_dato,dir|j);
      j--;
     }
     _F_MAP(map,2,0, 0, 0,spc_dato,dir|dto_izq1);
    }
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
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir);
     //no selecciona el £ltimo bit, para la escritura de uno,
    //para el £ltimo paso
    if(dto_aux==dto_izq1){
     //no selecciona el £ltimo bit, para la escritura de uno
     _F_MAP(map,0,0,m2, m2,spc_dato,dir|dto1);
     j=dto1;
     primer_uno=MAP_primer_uno_de_dato(spc_dato);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|j,dir|dto_izq1,spc_dato,primer_uno);
     _F_MAP(map,2,salto, 0, 0,spc_dato,dir|dto_izq1);
    }
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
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

/* Suma en complemento a uno, con una l°nea auxiliar
*/
int MAPOLUE_suma_con_un_auxiliar_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5;
   unsigned int dir_penultimo,dir_antepenultimo;
   int salto;
   unsigned int dto_completo,dir_suma;
   unsigned int primer_uno,ultimo_uno;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
   //if(r->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m3|m4;

   MAPOLUE_suma_con_un_auxiliar_cdym(map,spc_dato,dto1,dir,m1,m2,m3,m4);

   //Incremento, para la suma en complemento a 1 con un auxiliar.
   //No modifica el bit de desbordamiento contenido en la
   //£ltima posici¢n del auxiliar
   MAPLOUET3_incremento_para_c1_cdym(map,spc_dato,dto1,dir,m3,m4,3);

   ultimo_uno=dto1&(~(dto1>>1));
   dto_completo=(ultimo_uno<<1)-1;
   dir_suma=dir|dto_completo;

   //compara el bit de acarreo
   //- si es cero escribe unos y no incrementa
   _F_MAP(map,0,0, 0,m4,spc_dato,dir|dto1);
   if(dto_completo>dto1){
    //traslada la comparaci¢n al £ltimo bit de la palabra
    primer_uno=MAP_primer_uno_de_dato(spc_dato);
    dir_suma=dir|dto_completo;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto1,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,6,salto, 0,  0,spc_dato,dir_suma);
   }
   //Expansi¢n del £ltimo bit
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);

   dir_penultimo=dto1&(dto1<<1);
   //mantiene el pen£ltimo bit
   _F_MAP(map,0,0,m4,m4,spc_dato,dir|dir_penultimo);
   //escribe todos menos el pen£ltimo
   _F_MAP(map,1,0,m4,m4,dto,dir);
   
   //-el £ltimo bit posee si o si uno
   //si posee 'uno cero', escribe cero en el £ltim bit
   _F_MAP(map,0,0,m3,m5,spc_dato,dir|dir_penultimo);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dir_penultimo,dir|dto1,spc_dato,primer_uno);
   _F_MAP(map,7,salto, 0,m4,spc_dato,dir|dto1);

   primer_uno=MAPU_primer_uno_de_dato(dto1);
   dir_antepenultimo=(dto1&(dto1<<2))|primer_uno;
   //completa la expansi¢n del £ltimo bit, por medio del antepen£ltimo bit
   dir_suma=dir|dir_penultimo;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dir_antepenultimo,dir_suma,spc_dato,primer_uno);
   _F_MAP(map,7,salto,m4,m4,spc_dato,dir_suma);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dir_suma,dir|dto1,spc_dato,primer_uno);
   _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dto1);
   
   MAPLOUET3_incremento_para_c1_cdym(map,spc_dato,dto1,dir,m3,m4,4);

   return 0;
}

/* Detecta error en la suma
*/
int MAPOLUE_detecta_error_en_la_suma(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        // datos de la suma
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        // salida
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5;
   unsigned int dir_penultimo,dir_antepenultimo;
   int salto;
   unsigned int dto_completo,dir_suma;
   unsigned int primer_uno,ultimo_uno;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
   //if(r->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_SUMA|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m1|m2|m3;

   //borra el £ltimo bit de x1
   _F_MAP(map,0,0, 0, 0,spc_dato,dir|dto1);
   _F_MAP(map,1,0, 0,m4,spc_dato,dir|dto1);
   // Si los operandos son positivos y el resultado es negativo
   _F_MAP(map,0,0,m3,m5,spc_dato,dir|dto1);
   _F_MAP(map,1,0,m4,m4,spc_dato,dir|dto1);// Escribe uno en x1
   // Si los operandos son negativos y el resultado es positivo
   _F_MAP(map,0,0,m1|m2,m5,spc_dato,dir|dto1);
   _F_MAP(map,1,0,m4,m4,spc_dato,dir|dto1);// Escribe uno en x1

   return 0;
}




/**************************************************/




int imprime_cadena(const char *cad)
{
   gotoxy(1,5);
   printf("%s",cad);
}

int imprime_int(int dato, int x, int y)
{
   int i;

   for(i=0;i<32;i++){
    gotoxy(32+x-i,y);
    printf("%d",MAP_lee_bit_de_int(i,dato));
   }
   
   return 0;
}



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
   int dto,dir;
   int activa_proceso;

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   MAP_inicializa_tabla();
   
   // tama§o del elemento de procesamiento
   tam_de_ep=128;
   tam_bit=32;

   inicializa_datos(fd);
/*
   MAP_configura_dato_b(fd[0],0x7c,0x0,0);
   MAP_configura_dato_b(fd[1],0x7c,0x1,0);
   MAP_configura_dato_b(fd[2],0x7c,0x2,0);
   MAP_configura_dato_b(fd[3],0x7c,0x3,0);
*/

//   dto=0xf0;
   dto=0x38;
   
//   dto=0x3c;
   dir=0x0;// E
//   dir=0x4;// I
   for(i=0;i<8;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   MAP_configura_dato_b(fd[0],dto,dir|0x0,0);
//   fd[0]->tipo=MAP_COMPLEMENTO_A_DOS;
   MAP_configura_dato_b(fd[1],dto,dir|0x1,0);
//   fd[1]->tipo=MAP_COMPLEMENTO_A_DOS;
   MAP_configura_dato_b(fd[2],dto,dir|0x2,0);
//   fd[2]->tipo=MAP_COMPLEMENTO_A_DOS;
   MAP_configura_dato_b(fd[3],dto,dir|0x3,0);
//   fd[3]->tipo=MAP_COMPLEMENTO_A_DOS;

   MAP_configura_dato_b(fd[4],dto,dir|0x4,0);
//   fd[4]->tipo=MAP_COMPLEMENTO_A_DOS;
   MAP_configura_dato_b(fd[5],dto,dir|0x5,0);
//   fd[5]->tipo=MAP_COMPLEMENTO_A_DOS;

/*
  // incremento de dos bits
   MAP_configura_dato_b(fd[0],0x4,0x0,0);
   MAP_configura_dato_b(fd[1],0x4,0x1,0);
   MAP_configura_dato_b(fd[2],0x4,0x2,0);
   MAP_configura_dato_b(fd[3],0x4,0x3,0);
*/
   //--------- SIN - DISTRIBUCI‡N COMPLEJA --------------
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

   //--------------- PRUEBA FUNCIONES ------------------
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
////   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-1011.222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],64);
//   escribe_dato_distribuido(map,0,0,fd[0]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],64);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],-1);
//   escribe_dato_distribuido(map,0,0,fd[1]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[1],-1);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[2],-62.615);
//   escribe_dato_distribuido(map,0,0,fd[2]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[2],-62.615);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[3],-15.615);
//   escribe_dato_distribuido(map,0,0,fd[3]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[3],-15.615);

//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[4],62.615);
//   escribe_dato_distribuido(map,0,0,fd[4]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[4],62.615);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[5],-1.615);
//   escribe_dato_distribuido(map,0,0,fd[5]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[5],-1.615);

   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

/*****************************/

   /*********************************************/
   activa_proceso=MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN;
   /*********************************************/

/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUE_suma_con_dos_auxiliares_c2");
   // MAPOLUE_suma_con_dos_auxiliares_c2(MAP *map,// puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando 1
   //     MAP_FORMATO_DE_DATO *b,     // operando 2
   //     MAP_FORMATO_DE_DATO *r,     // resultado
   //     MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
   //     MAP_FORMATO_DE_DATO *x2)    // auxiliar 2
   i=MAPOLUE_suma_con_dos_auxiliares_c2(
              map,0,0,fd[0],fd[1],fd[2],fd[3],fd[4]);
   imprime_cadena(" Fin de MAPOLUE_suma_con_dos_aux_c2");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUE_suma_con_un_auxiliar_c2");
   i=MAPOLUE_suma_con_un_auxiliar_c2(
              map,0,0,fd[0],fd[1],fd[2],fd[3]);
   imprime_cadena(" Fin de MAPOLUE_suma_con_un_aux_c2");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUE_suma_con_dos_auxiliares_c1");
   // MAPOLUE_suma_con_dos_auxiliares_c1(MAP *map,// puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando 1
   //     MAP_FORMATO_DE_DATO *b,     // operando 2
   //     MAP_FORMATO_DE_DATO *r,     // resultado
   //     MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
   //     MAP_FORMATO_DE_DATO *x2)    // auxiliar 2
   i=MAPOLUE_suma_con_dos_auxiliares_c1(
              map,0,0,fd[0],fd[1],fd[2],fd[3],fd[4]);
   imprime_cadena(" Fin de MAPOLUE_suma_con_dos_aux_c1");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUE_suma_con_un_auxiliar_c1");
   // MAPOLUE_suma_con_un_auxiliar_c1(MAP *map,// puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando 1
   //     MAP_FORMATO_DE_DATO *b,     // operando 2
   //     MAP_FORMATO_DE_DATO *r,     // resultado
   //     MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
   i=MAPOLUE_suma_con_un_auxiliar_c1(map,0,0,fd[0],fd[1],fd[2],fd[3]);
   imprime_cadena(" Fin de MAPOLUE_suma_con_un_aux_c1");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLOUET3_incremento              ");
   i=MAPLOUET3_incremento(map,0,0,fd[0],fd[1],7);
   imprime_cadena(" FIN de MAPLOUET3_incremento     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/
   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

