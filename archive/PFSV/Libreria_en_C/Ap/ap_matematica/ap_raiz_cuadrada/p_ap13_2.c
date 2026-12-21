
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

/* Anula las funciones de ra°z cuadrada definidas en 'mapfap' */
#define DEFINE_FUNCIONES_MATEMATICAS_RAIZ_CUADRADA_MAP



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

int v_g_controla_instruccion=1;

int _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f)
{
   char let;
   
   F_MAP(map, a,b,c,d,e,f);
   cambia_instruccion(a,b,c,d,e,f);

   vg_numero_de_instruccion++;
   //imprime_cadena("                                    ");
   gotoxy(47,5);
   printf("Nß de inst:%6d",vg_numero_de_instruccion);

   if(v_g_controla_instruccion){
    let=muestra_valores_de_la_memoria_MAP();
    if(let==27) v_g_controla_instruccion=0;
   }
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











/* CONSTANTES PARA LA DETECCI‡N DE ERRORES EN LAS FUNCIONES
*/
/* FORMATO DE DATO */
/*
#define MAP_ERR_FD_NO_LINEAL         1 // ocupa mas de una l°nea
#define MAP_ERR_FD_DISTINTO          2 // formato distinto
#define MAP_ERR_FD_NO_UNIFORME       3 // dato no uniforme
#define MAP_ERR_FD_EN_REPRESENTACION 4 // incorrecta representaci¢n de enteros
#define MAP_ERR_FD_OTRO              5 // otro error en el formato
*/

/* SELECCI‡N POR PATR‡N */
/*
#define MAP_ERR_SP_UBICACION_E       8 // ubicaci¢n no especial
#define MAP_ERR_SP_UBICACION_I       9 // ubicaci¢n no especial inversa
#define MAP_ERR_SP_SIN_SEPARACION   10 // no posee separaci¢n
#define MAP_ERR_SP_S_DISTINTO       11 // separaci¢n distinta
#define MAP_ERR_SP_SUPERPOSICION    12 // los datos se superponen
#define MAP_ERR_SP_L_DISTINTO       13 // no est†n en la misma l°nea
#define MAP_ERR_SP_OTRO             14 // otro error en la selecci¢n
*/

/* PARA LA FUNCI‡N
*/
/*
#define MAP_ERR_BOOL                16 // error en funci¢n booleana
#define MAP_ERR_COMP                32 // error en funci¢n de comparaci¢n
#define MAP_ERR_CMPL                48 // error en funci¢n de complemento
#define MAP_ERR_CONV                64 // error en funci¢n de conversi¢n
#define MAP_ERR_DESP                80 // error en funci¢n de desplazamiento
#define MAP_ERR_INCR                96 // error en funci¢n de incremento y decremento
#define MAP_ERR_MBIT               112 // error en funci¢n de manipulaci¢n de bits
#define MAP_ERR_MULT               128 // error en la multiplicaci¢n
#define MAP_ERR_SUMA               144 // error en la suma
#define MAP_ERR_REST               160 // error en la resta
#define MAP_ERR_DIVI               176 // error en la divisi¢n
#define MAP_ERR_RAIZ               192 // error en la ra°z cuadrada
*/


// PREVIO PREVIO PREVIO
#ifndef MAP_ERR_RAIZ
 #define MAP_ERR_RAIZ               0 // error en la divisi¢n
#endif

/*   ORDEN DE DATOS PARA LA RA÷Z CUADRADA
     -------------------------------------
EJEMPLO:
                                celda
    8   7   6   5   4   3   2   1
  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
  ≥  a≥ x1≥  a≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ 3
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ 4
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ 5
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ * ≥   ≥ * ≥   ≥ * ≥   ≥ * ≥   ≥ 6
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
  b: radicando
  s: cociente
  x1,x2,x3,x4,x5,x6,x7: auxiliares
  *: bits utilizados pero no modificados

  RESTRICCIONES DE UBICACI‡N:
  x1,s,x3,x4,x5: con ubicaci¢n especial
  x6,x7: con ubicaci¢n especial inversa
  a: en cualquier posici¢n
  x2: en cualquier posici¢n, menos en el orden especial (a la izquierda)

  Ning£n dato se tiene que superponer
*/

/* Ra°z Cuadrada
*/
int MAPOLUES_raiz_cuadrada(MAP *map,// puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 2l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 2l
        MAP_FORMATO_DE_DATO *x5,    // auxiliar 5, 2l
        MAP_FORMATO_DE_DATO *x6,    // auxiliar 6, 2l
        MAP_FORMATO_DE_DATO *x7)    // auxiliar 7, 2l
{
   //              a,   s,  x1,  x2,  x3,  x4,  x5,  x6,   x7
   unsigned int   m1,  m3,  m4,  m5,  m6,  m7,  m8,  m9,  m10;
   unsigned int dir1,dir3,dir4,dir5,dir6,dir7,dir8,dir9,dir10;
   unsigned int dto1,dto3,dto4,dto5,dto6,dto7,dto8,dto9,dto10;
   unsigned int dir_mitad,dto_mitad;//para los datos que se dividen: x1 y x2
   unsigned int dto_aux,dir_aux;
   unsigned int m_suma1,m_suma2;//suma de m†scaras
   unsigned int m_ax,m_bx;
   unsigned int dirax,dirbx;
   int tam, aux;
   unsigned int dto,dir;
   int i,j,cont;
   int salto;
   unsigned int dto_suma,dir_suma;
   unsigned int dto_completo;
   unsigned int primer_uno,mascara_primer_uno,primer_uno2;
   unsigned int spc_dato=_spc_dato,spc_dir=_spc_dir;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_RAIZ|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_RAIZ|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(s)) return MAP_ERR_RAIZ|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x6)) return MAP_ERR_RAIZ|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(x1,s)) return MAP_ERR_RAIZ|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x3)) return MAP_ERR_RAIZ|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x4)) return MAP_ERR_RAIZ|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x5)) return MAP_ERR_RAIZ|MAP_ERR_FD_DISTINTO;
   
   if(MAP_compara_formato_de_dato(x6,x7)) return MAP_ERR_RAIZ|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_RAIZ|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_RAIZ|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x2)) return MAP_ERR_RAIZ|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x6)) return MAP_ERR_RAIZ|MAP_ERR_FD_NO_UNIFORME;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto3=s->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir3=s->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto4=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir4=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto5=x2->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir5=x2->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto6=x3->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir6=x3->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto7=x4->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir7=x4->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto8=x5->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir8=x5->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto9=x6->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir9=x6->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto10=x7->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir10=x7->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto4);
   mascara_primer_uno=primer_uno-1;
   dir_mitad=dto3&(~(dto3>>1));
   dto_mitad=dto1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1;              dir3&=~dto3; dir4&=~dto4;
   dir5&=~dto5; dir6&=~dto6; dir7&=~dto7; dir8&=~dto8;
   dir9&=~dto9; dir10&=~dto10;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto4,spc_dir|dir4)) return MAP_ERR_RAIZ|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto4&1) return MAP_ERR_RAIZ|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto1)) return MAP_ERR_RAIZ|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto5)) return MAP_ERR_RAIZ|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto9)) return MAP_ERR_RAIZ|MAP_ERR_SP_S_DISTINTO;
   //tama§o
   if(dir_mitad&dto1) return MAP_ERR_RAIZ|MAP_ERR_SP_OTRO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(s->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m6=1<<(x3->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m7=1<<(x4->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m8=1<<(x5->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m9=1<<(x6->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m10=1<<(x7->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n de x1,s,x3,x4 y x5
   m_suma1=m_suma2=m4;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m6;
   if(m_suma1==m_suma2) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m7;
   if(m_suma1==m_suma2) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m8;
   if(m_suma1==m_suma2) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   //superposici¢n de x6, x7 y x2
   m_suma1=m_suma2=m9;
   m_suma2|=m10;
   if(m_suma1==m_suma2) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   if(dir9==dir5){
    m_suma1=m_suma2;
    m_suma2|=m5;
    if(m_suma1==m_suma2) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   }
   //a
   m_suma1=m3|m4|m6|m7|m8;
   if(m1&m_suma1){
    if((dir1&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   }
   m_suma1=m9|m10;
   if(m1&m_suma1){
    if((dir1&mascara_primer_uno)==(dir9&mascara_primer_uno)) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1&m5){
    if((dir1&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   }

   if((dir3&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
#endif

   dto=dto4|spc_dato;
   dir=dir4|spc_dir;
   tam=a->tam;

   //busca dos auxiliares no modificables
   m_suma1=m9|m10;
   if(dir5==dir9) m_suma1|=m5;
   if((dir1&mascara_primer_uno)==mascara_primer_uno) m_suma1|=m1;
   for(i=0,j=1;i<CANTIDAD_DE_BITS_MAP;i++,j<<=1){
    if(m_suma1!=(m_suma1|j)) break;
   }
   if(i>=CANTIDAD_DE_BITS_MAP) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   m_ax=j;
   m_suma1|=m_ax;
   for(i=0,j=1;i<CANTIDAD_DE_BITS_MAP;i++,j<<=1){
    if(m_suma1!=(m_suma1|j)) break;
   }
   if(i>=CANTIDAD_DE_BITS_MAP) return MAP_ERR_RAIZ|MAP_ERR_SP_SUPERPOSICION;
   m_bx=j;
   dirax=dirbx=dir9;

   ////////////////////////////////////////////////////////////////
   // TRASLACI‡N DE a
   ////////////////////////////////////////////////////////////////
   dto_completo=spc_dato|dto4|mascara_primer_uno;
   dto_suma=spc_dato|dto1;
   dir_suma=dir|dir1;
   //borra x7 y s
   _F_MAP(map,0,0,  0,  0,dto_completo,dir|dir10);
   _F_MAP(map,1,0,  0,m10,dto,dir|dir10);
   _F_MAP(map,1,0,  0, m3,dto,dir);
   //copia a en x7
   if(dir1&dir_mitad){//a no se desplaza
    _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma);
    if((dir10&mascara_primer_uno)>(dir1&mascara_primer_uno)){
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir|dir_mitad|dir10,dto_suma,primer_uno);
     _F_MAP(map,7,salto,m10,m10,dto_suma,dir|dir_mitad|dir10);           
    }
    else{
     _F_MAP(map,1,0,m10,m10,dto_suma,dir|dir_mitad|dir10);
    }
   }
   else{//a se desplaza a la izquierda
    //copia a en s, para el desplazamiento
    _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma);
    if(dir1&mascara_primer_uno){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir,dto_suma,primer_uno);
     _F_MAP(map,3,salto,m3,m3,dto_suma,dir);
    }
    MAPLUSE_desplazamiento_a_la_izquierda_pot2(
              map,spc_dato,dto3,dir,m3,tam);
              
    _F_MAP(map,0,0,m3,m3,dto_suma,dir|dir_mitad);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_mitad,dir|dir_mitad|dir10,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m10,m10,dto_suma,dir|dir_mitad|dir10);
   }

   ///////////////////////////////////////////////////////////
   // INICIALIZA LOS VALORES PARA LA RA÷Z CUADRADA
   ///////////////////////////////////////////////////////////
   dto_completo=spc_dato|dto4|mascara_primer_uno;
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto_completo,dir);
   _F_MAP(map,1,0, 0, m3|m4|m6|m7|m8,dto,dir);//borra x1,s,x3,x4 y x5
   _F_MAP(map,1,0, 0, m10,spc_dato|dto1,dir|dir10);//borra primera parte de x7
   _F_MAP(map,1,0, 0, m5,dto,dir|dir5);//borra x2
   //escribe uno en el pen£ltimo bit de x2
   _F_MAP(map,1,0,m5, m5,spc_dato,dir|(dto5&(~primer_uno))|dir5);

   ///////////////////////////////////////////////////////////
   // COMIENZO DE LA RA÷Z CUADRADA
   ///////////////////////////////////////////////////////////
   //       a,   s,  x1,  x2,  x3,  x4,  x5,  x6,   x7
   //int   m1,  m3,  m4,  m5,  m6,  m7,  m8,  m9,  m10;
   dir_suma=dir|dir5;
   dto_aux=dto4&(dto4<<1);
   primer_uno2=MAPU_primer_uno_de_dato(dto_aux);
   dto_suma=spc_dato|dto_aux;

   aux=(tam>>1)+(tam>>2);
   for(i=0;i<aux;i++){
    //escribe el uno de x2 en s
    _F_MAP(map,0,0,m5,m5,dto,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto,primer_uno);
    _F_MAP(map,3,salto,m3,m3,dto,dir);
    //suma completa de doble longitud entre x1 y s,
    //el resultado queda en x3 y x4
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato,dto4,dir,m4,m3, m6,m7,m8);
    //escribe cero con el uno de x2 en s
    _F_MAP(map,0,0,m5,m5,dto,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto,primer_uno);
    _F_MAP(map,3,salto, 0,m3,dto,dir);

    //copia x3 en x6 y los auxiliares no modificables (*) en x4 y x5
    _F_MAP(map,0,0, 0, 0,dto_completo,dir);
    _F_MAP(map,1,0, 0, m7|m8,dto,dir);//borra x4 y x5
    _F_MAP(map,1,0, 0, m9,dto,dir|dir9);//borra x6

    _F_MAP(map,0,0,m6,m6,dto,dir);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir|dir9,dto,primer_uno);
    _F_MAP(map,7,salto,m9,m9,dto,dir|dir9);

    _F_MAP(map,0,0,m_ax,m_ax,dto,dir|dirax);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dirax,dir,dto,primer_uno);
    _F_MAP(map,3,salto,m7,m7,dto,dir);

    _F_MAP(map,0,0,m_bx,m_bx,dto,dir|dirbx);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dirbx,dir,dto,primer_uno);
    _F_MAP(map,3,salto,m8,m8,dto,dir);
    //menor o igual en m¢dulo
    MAPOLUI_menor_o_igual_cdym(
             map,spc_dato,dto9,dir|dir9,m9,m10,m_ax,m_bx);
    //traslada el primer bit de bx a la primer celda
    _F_MAP(map,0,0, 0,m_bx,spc_dato,dir|dirbx);
    salto=MAP_recorrido_con_salto_descendente(map,dir|dirbx,dir,spc_dato,0);
    _F_MAP(map,2,salto,0,0,spc_dato,dir);
    //expansi¢n
    //MAPU_expansion(map,spc_dato,dto4,dir|dirbx);
    MAPUE_expansion(map,spc_dato,dto4,dir);
    j=dir+1;
    while(j<dirbx){
     _F_MAP(map,6,0, 0, 0,spc_dato|dto4,j);
     j++;
    }
    _F_MAP(map,6,0, 0, 0,spc_dato|dto4,dirbx);
    //copia del resultado de la suma en x1, en forma condicional
    _F_MAP(map,3,0, 0,m4,dto,dir);
    _F_MAP(map,2,0,m6,m6,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    //escribe uno, en forma condicional
    _F_MAP(map,2,0, 0, 0,dto,dir);//repara expansi¢n
    _F_MAP(map,2,0,m5,m5,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir|primer_uno,dto_suma,primer_uno2);
    _F_MAP(map,7,salto,m3,m3,dto_suma,dir|primer_uno);
    //copia x4 y x5 en los auxiliares no modificables (*)
    _F_MAP(map,0,0, 0, 0,dto,dir|dirax);
    _F_MAP(map,1,0, 0, m_ax|m_bx,dto,dir|dirax);//borra ax y bx

    _F_MAP(map,0,0,m7,m7,dto,dir);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir|dirax,dto,primer_uno);
    _F_MAP(map,7,salto,m_ax,m_ax,dto,dir|dirax);

    _F_MAP(map,0,0,m8,m8,dto,dir);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir|dirbx,dto,primer_uno);
    _F_MAP(map,7,salto,m_bx,m_bx,dto,dir|dirbx);
    //desplazamiento de 1 bit a la derecha de s
    MAPLUSE_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto3,dir,m3,1);
    //desplazamiento de 2 bit a la derecha de x2
    MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto5,dir_suma,m5,2);
   }

   return 0;
}










/**************************************************/

/*
int MAP_escribe_double(MAP *map,
                       unsigned int spc_dato,
                       unsigned int spc_dir,
                       MAP_FORMATO_DE_DATO *a,
                       double d)
{
   convierte_punto_flotante_en_punto_fijo_64_bits(a,d);
   escribe_dato_distribuido(map,spc_dato,spc_dir,a);
}
*/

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
   int dto,dir,dto1,dto2,dir1,dir_mitad;
   int activa_proceso,tam;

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
//   tam_de_ep=8192;
//   tam_bit=32;

   inicializa_datos(fd);

   //configuraci¢n para la multiplicaci¢n de 4 bits
   dto2=0x3;
   //configuraci¢n para la multiplicaci¢n de 8 bits
//   dto2=0x7;
   //configuraci¢n para la multiplicaci¢n de 16 bits
//   dto2=0xf;
   //configuraci¢n para la multiplicaci¢n de 32 bits
//   dto2=0x1f;
   //configuraci¢n para la multiplicaci¢n de 64 bits
//   dto2=0x3f;

//   dto2=0x3ff;

   tam=dto2+1;
   dto2<<=MAP_CONSTANTE_DE_DESPLAZAMIENTO+2;
   dto1=dto2|(dto2<<1);
   dir=0x0;// E
   dir1=CANTIDAD_DE_BITS_MAP;
   dir_mitad=dto1&(~(dto1>>1));

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++)
    fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   // fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;

   i=dir|dir1|dir_mitad|0;
   MAP_configura_dato_b(fd[0],dto2,i,tam>>1);//a
   i=dir|dir_mitad|dir1|6;
   MAP_configura_dato_b(fd[1],dto2,i,0);//b

//   MAP_configura_dato_b(fd[0],dto2,dir|dir1,0);//a
//   MAP_configura_dato_b(fd[1],dto2,dir|dir_mitad|dir1,0);//b
//   MAP_configura_dato_b(fd[2],dto1,dir|0x1,(tam>>1)+(tam>>2));//s
   MAP_configura_dato_b(fd[2],dto1,dir|0x1,tam);//s
   
   MAP_configura_dato_b(fd[3],dto1,dir|0x0,0);//x1
   MAP_configura_dato_b(fd[4],dto1,dir|dir1*2|0x1,0);//x2
   MAP_configura_dato_b(fd[5],dto1,dir|0x2,0);//x3
   MAP_configura_dato_b(fd[6],dto1,dir|0x3,0);//x4
   MAP_configura_dato_b(fd[7],dto1,dir|0x4,0);//x5

   MAP_configura_dato_b(fd[8],dto1,dir|dir1*3|0x2,0);//x6
   MAP_configura_dato_b(fd[9],dto1,dir|dir1*3|0x3,0);//x7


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


//   MAP_escribe_double(map,0,0,fd[0],14589.3336);//a
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],1);
//   MAP_escribe_double(map,0,0,fd[1],-1000);//b
   MAP_asigna_flotante128_en_serie(map,0,0,fd[1],-1000);

   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

/*****************************/

   /*********************************************/
   activa_proceso=MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN;
   /*********************************************/


   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUES_raiz_cuadrada         ");
   //MAPOLUES_raiz_cuadrada(MAP *map,// puntero del bloque
   //     unsigned int _spc_dato,     // dato de la distribuci¢n compleja
   //     unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
   //     MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
   //     MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
   //     MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
   //     MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 2l
   //     MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 2l
   //     MAP_FORMATO_DE_DATO *x5,    // auxiliar 5, 2l
   //     MAP_FORMATO_DE_DATO *x6,    // auxiliar 6, 2l
   //     MAP_FORMATO_DE_DATO *x7)
   i=MAPOLUES_raiz_cuadrada(
            map,0,0,fd[0], fd[2],fd[3],fd[4],fd[5],fd[6],fd[7], fd[8],fd[9]);
   imprime_cadena(" Fin de MAPOLUES_raiz_cuadrada  ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

