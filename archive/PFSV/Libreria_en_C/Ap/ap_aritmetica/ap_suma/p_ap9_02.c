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
   int dto1,dir1,dto,dir,m1,m2,m3,m4,m5, m6,m7,m8,m9;
   int salto,tam,cont;
   int dto_aux,dir_aux,aux,dto_resto;
   int dto_suma,dir_suma,dto_suma2;
   int primer_uno;
   
#if CANTIDAD_DE_BITS_MAP < 8
   return 1;//Error de sistema
#endif
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;//O
   if(MAP_compara_formato_de_dato(a,r)) return -1;
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
   if(MAP_compara_formato_de_dato(a,x2)) return -1;

   if(MAP_controla_uniforme_formato_de_dato(a)) return -2;//U

   if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return -3;
   if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return -3;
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
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return -4;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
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
    if(cont>=8) break;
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

   if(tam<=8) return 0;//hasta 8 bits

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

/* Suma en complemento a dos, con una l°nea auxiliar
*/
int MAPOLUE_suma_con_un_auxiliar_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6;
   int salto,tam,cont;
   int dto_aux,dir_aux,aux,dto_resto;
   int dto_suma,dir_suma,dto_suma2;
   int primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;//O
   if(MAP_compara_formato_de_dato(a,r)) return -1;
   if(MAP_compara_formato_de_dato(a,x1)) return -1;

   if(MAP_controla_uniforme_formato_de_dato(a)) return -2;//U

   if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return -3;
   if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return -3;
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
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return -4;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);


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
//    if(cont>=8) break;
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

   if(tam<=8) return 0;//hasta 8 bits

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

    MAPLOUET3_incremento_cdym(map,dto_suma,dto_resto,dir_suma,m3,m5,3);
    // El bit de acarreo posee l¢gica inversa
    // "L‡GICA INVERSA"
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
   int dto1,dir1,dto,dir,m1,m2,m3,m4,m5;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;//O
   if(MAP_compara_formato_de_dato(a,r)) return -1;
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
   if(MAP_compara_formato_de_dato(a,x2)) return -1;

   if(MAP_controla_uniforme_formato_de_dato(a)) return -2;//U

   if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return -3;
   if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return -3;
   if(r->tipo!=MAP_COMPLEMENTO_A_UNO) return -3;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return -4;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);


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
   int dto1,dir1,dto,dir,m1,m2,m3,m4;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;//O
   if(MAP_compara_formato_de_dato(a,r)) return -1;
   if(MAP_compara_formato_de_dato(a,x1)) return -1;

   if(MAP_controla_uniforme_formato_de_dato(a)) return -2;//U

   if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return -3;
   if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return -3;
   if(r->tipo!=MAP_COMPLEMENTO_A_UNO) return -3;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return -4;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);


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
    printf("%d",lee_bit_de_int(i,dato));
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

   dto=0x38;
//   dto=0x3c;
   dir=0x0;// E
//   dir=0x4;// I
   MAP_configura_dato_b(fd[0],dto,dir|0x0,0);
   fd[0]->tipo=MAP_COMPLEMENTO_A_DOS;
   MAP_configura_dato_b(fd[1],dto,dir|0x1,0);
   fd[1]->tipo=MAP_COMPLEMENTO_A_DOS;
   MAP_configura_dato_b(fd[2],dto,dir|0x2,0);
   fd[2]->tipo=MAP_COMPLEMENTO_A_DOS;
   MAP_configura_dato_b(fd[3],dto,dir|0x3,0);
   fd[3]->tipo=MAP_COMPLEMENTO_A_DOS;

   MAP_configura_dato_b(fd[4],dto,dir|0x4,0);
   fd[4]->tipo=MAP_COMPLEMENTO_A_DOS;
   MAP_configura_dato_b(fd[5],dto,dir|0x5,0);
   fd[5]->tipo=MAP_COMPLEMENTO_A_DOS;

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
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-1011.222);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],51*256);
   escribe_dato_distribuido(map,0,0,fd[0]);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],-1);
   escribe_dato_distribuido(map,0,0,fd[1]);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[2],-62.615);
   escribe_dato_distribuido(map,0,0,fd[2]);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[3],-15.615);
   escribe_dato_distribuido(map,0,0,fd[3]);

   convierte_punto_flotante_en_punto_fijo_64_bits(fd[4],62.615);
   escribe_dato_distribuido(map,0,0,fd[4]);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[5],-1.615);
   escribe_dato_distribuido(map,0,0,fd[5]);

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
*/

   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUE_suma_con_un_auxiliar_c2");
   // MAPOLUE_suma_con_un_auxiliar_c2(MAP *map,// puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando 1
   //     MAP_FORMATO_DE_DATO *b,     // operando 2
   //     MAP_FORMATO_DE_DATO *r,     // resultado
   //     MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
   //     MAP_FORMATO_DE_DATO *x2)    // auxiliar 2
   i=MAPOLUE_suma_con_un_auxiliar_c2(
              map,0,0,fd[0],fd[1],fd[2],fd[3]);
   imprime_cadena(" Fin de MAPOLUE_suma_con_un_aux_c2");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

