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

/* Anula las funciones de multiplicaci¢n definidas en 'mapfap' */
#define DEFINE_FUNCIONES_ARITMETICAS_MULTIPLICACION_MAP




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
*/

/*   ORDEN DE DATOS PARA LA MULTIPLICACI‡N
     -------------------------------------
EJEMPLO:
                                celda
    8   7   6   5   4   3   2   1
  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
  ≥  b≥ x1≥  b≥ x1≥  a≥ x1≥  a≥ x1≥ 1 bit
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x3≥   ≥ x3≥   ≥ x3≥   ≥ x3≥ 3
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x4≥   ≥ x4≥   ≥   ≥   ≥   ≥ 4
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x5≥   ≥ x5≥   ≥   ≥   ≥   ≥ 5
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x6≥   ≥ x6≥   ≥   ≥   ≥   ≥ 6
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
  b: multiplicando
  a: multiplicador
  s: producto
  x1,x2,x3,x4,x5,x6: auxiliares

  x1,s,x3,x4,x5,x6: con orden especial
*/

/* Multiplicaci¢n en complemento a dos
*/
int MAPOLUES_multiplicacion_c2(MAP *map, // puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 1l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 1l
        MAP_FORMATO_DE_DATO *x5,    // auxiliar 5, 1l
        MAP_FORMATO_DE_DATO *x6)    // auxiliar 6, 1l
{
   //     a,   b,   s,  x1,  x2,  x3,  x4,  x5,  x6
   int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8,  m9;
   int dir1,dir2,dir3,dir4,dir5,dir6,dir7,dir8,dir9;
   int dto1,dto2,dto3,dto4,dto5,dto6,dto7,dto8,dto9;
   int dir_mitad,dto_mitad;//para los datos que se dividen: x1, s y x3
   int dto_desp,//dato para el desplazamiento
       dto_s1,//selecciona 4 bits
       dto_s2;//selecciona el resto de los bits
   int dto_aux,dir_aux,dir_ultimo_bit1,dir_ultimo_bit2;
   int m_suma1,m_suma2;//suma de m†scaras
   int m_a,m_b,dir_a,dir_b,simetria_ayb;
   int tam;
   int dto,dir;
   int i,j,cont;
   int salto;
   int dto_suma,dir_suma;
   int ultimo_bit,dto_completo;
   int primer_uno,mascara_primer_uno,_primer_uno;
   int spc_dato=_spc_dato,spc_dir=_spc_dir;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x4)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x2)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(x1,s)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x3)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;

   if(MAP_compara_formato_de_dato(x4,x5)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x4,x6)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x4)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x2)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;

   if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_MULT|MAP_ERR_FD_EN_REPRESENTACION;
   if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_MULT|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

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

   primer_uno=MAPU_primer_uno_de_dato(dto4);
   mascara_primer_uno=primer_uno-1;
   dir_mitad=dto3&(~(dto3>>1));
   dto_mitad=dto1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3; dir4&=~dto4;
   dir5&=~dto5; dir6&=~dto6; dir7&=~dto7; dir8&=~dto8;
   dir9&=~dto9;
   
   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto4,spc_dir|dir4)) return MAP_ERR_MULT|MAP_ERR_SP_UBICACION_E;
   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto7,spc_dir|dir7)) return MAP_ERR_MULT|MAP_ERR_SP_UBICACION_E;
   //x2 debe tener una posici¢n media, entre 0 y el primer uno
   if((dir5&mascara_primer_uno)!=(primer_uno>>1)) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   //separaci¢n
   if(dto4&1) return MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto7)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto1)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto5)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   //tama§o
   if(dir_mitad&dto1) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   if(dir_mitad&dto2) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   if(dir_mitad&dto7) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   //ubicaci¢n
   if((dir_mitad&dir7)==0) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(s->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m6=1<<(x3->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m7=1<<(x4->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m8=1<<(x5->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m9=1<<(x6->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m3;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m6;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m7;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m8;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m9;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m3==m4)||(m3==m6)||(m3==m7)||(m3==m8)||(m3==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m4==m6)||(m4==m7)||(m4==m8)||(m4==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m6==m7)||(m6==m8)||(m6==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m7==m8)||(m7==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if(m8==m9) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m3|m4|m6;
   m_suma2=m7|m8|m9;
   //a
   if(m1&m_suma1){
    if((dir1&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1&m_suma2){
    dir_suma=mascara_primer_uno|dir_mitad;
    if((dir1&dir_suma)==(dir3&dir_suma)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1&m5){
    if((dir1&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   //b
   if(m2&m_suma1){
    if((dir2&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2&m_suma2){
    dir_suma=mascara_primer_uno|dir_mitad;
    if((dir2&dir_suma)==(dir3&dir_suma)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2&m5){
    if((dir2&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   //x2 en la misma l°nea que s
   if(m3!=m5) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   if((dir3&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
#endif

   dto=dto4|spc_dato;
   dir=dir4|spc_dir;
   tam=a->tam;
   //selecciona multiplicando y multiplicador, seg£n su ubicaci¢n
   if((dir1&dir_mitad)==0){//a en la primera posici¢n
    dir_a=dir1; m_a=m1;// multiplicador
    dir_b=dir2; m_b=m2;// multiplicando
   }
   else{//a en la segunda posici¢n
    dir_a=dir2; m_a=m2;// multiplicador 
    dir_b=dir1; m_b=m1;// multiplicando
   }
   //detecta si a y b se pueden convertir en positivo al mismo tiempo
   simetria_ayb=0;
   if(((dir_a&dir_mitad)==0)&&(dir_b&dir_mitad)&&
      ((dir_a&mascara_primer_uno)==(dir_b&mascara_primer_uno))&&
      (m_a==m_b)) simetria_ayb=1;
   ///////////////////////////////////////////////////////////
   // CONVERSI‡N DEL MULTIPLICANDO Y MULTIPLICADOR EN POSITIVO
   ///////////////////////////////////////////////////////////
   dto_completo=dto1|mascara_primer_uno;
   if(simetria_ayb){
    // borra x1, s y x3
    _F_MAP(map,0,0,0,0,dto,dir);
    _F_MAP(map,1,0,0,m3|m4|m6,dto,dir);
    //traslada el £ltimo bit de a y b a la £ltima celda
    dto_suma=spc_dato|dir_mitad;
    dir_suma=dir|dir_a|dto1;
    _F_MAP(map,0,0,m_a,m_a,dto_suma,dir_suma);
    if(dto_completo>(dir_a|dto1)){
     //traslada la comparaci¢n al £ltimo bit de la palabra
     _primer_uno=MAPU_primer_uno_de_dato(dir_mitad);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir|dto_completo,dto_suma,_primer_uno);
     _F_MAP(map,6,salto, 0, 0,dto_suma,dir|dto_completo);
    }
    //expansi¢n del £ltimo bit
    MAPU_expansion_de_la_ultima_celda(map,dto_suma,dto1,dir);
    m_suma1=m3|m6;
    _F_MAP(map,1,0,m_suma1,m_suma1,dto,dir);

    if(dir_a&mascara_primer_uno){
     //copia positivo
     _F_MAP(map,0,0,m_a,m_a,dto,dir|dir_a);
     _primer_uno=MAPU_primer_uno_de_dato(dto1);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,_primer_uno);
     _F_MAP(map,2,salto, 0,m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
     //copia negativo
     _F_MAP(map,0,0, 0,m_a,dto,dir|dir_a);
     _primer_uno=MAPU_primer_uno_de_dato(dto1);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,_primer_uno);
     _F_MAP(map,2,salto,m3,m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
    }
    else{
     //copia positivo
     _F_MAP(map,0,0,m_a,m_a|m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
     //copia negativo
     _F_MAP(map,0,0,m3,m_a|m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
    }
    //incrementa si es negativo
    MAPLOUET3_incremento_cdym(
               map,spc_dato|dir_mitad,dto1,dir,m4,m6,MAP_SEL_P_MEDIO);
    //fin de incremento
    m_suma1=m4|m6;
    m_suma2=m3|m4|m6;
    _F_MAP(map,0,0, m3, m_suma2,dto,dir);
    _F_MAP(map,1,0, m_suma1, m_suma1,dto,dir);

    _F_MAP(map,0,0, m3, m3|m6,dto,dir);
    _F_MAP(map,1,0, m6, m_suma1,dto,dir);
   }
   else{///////////////////////////////////////////
    // borra x2
    _F_MAP(map,0,0, 0, 0,dto,dir|dir5);
    _F_MAP(map,1,0, 0,m5,dto,dir|dir5);
    if((dir_a&dir_mitad)==0){//a, no se desplaza
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir5;
     if((dir_b&dir_mitad)==0){//b, se desplaza a la izquierda
      //copia b en x2
      _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
      if(dir5>dir_b){
       _primer_uno=MAPU_primer_uno_de_dato(dto1);
       salto=MAP_recorrido_con_salto_ascendente(
                  map,dir|dir_b,dir_suma,dto_suma,_primer_uno);
       _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);
      }
      else if(dir5<dir_b){
       _primer_uno=MAPU_primer_uno_de_dato(dto1);
       salto=MAP_recorrido_con_salto_descendente(
                  map,dir|dir_b,dir_suma,dto_suma,_primer_uno);
       _F_MAP(map,2,salto, 0, 0,dto_suma,dir_suma);
      }
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
      
      MAPLUSE_desplazamiento_a_la_izquierda_pot2(
               map,spc_dato,dto5,dir_suma,m5,tam);
     }
     //copia a en x2
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir5>dir_a){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_a,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);
     }
     else if(dir5<dir_a){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir_suma);
     }
     _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
    }
    else{//a, se desplaza a la derecha
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir_mitad|dir5;

     //copia a en x2
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if((dir5|dir_mitad)>dir_a){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_a,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);
     }
     else if((dir5|dir_mitad)<dir_a){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir_suma);
     }
     _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
      
     MAPLUSE_desplazamiento_a_la_derecha_pot2(
              map,spc_dato,dto5,dir|dir5,m5,tam);

     //copia b en x2
     _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
     if((dir5|dir_mitad)>dir_b){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_b,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);
     }
     else if((dir5|dir_mitad)<dir_b){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_b,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir_suma);
     }
     _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
    }
    
    //transforma a y b, que se encuentran en x2, en positivo
    // borra x1, s y x3
    _F_MAP(map,0,0,0,0,dto,dir);
    _F_MAP(map,1,0,0,m3|m4|m6,dto,dir);
    //traslada el £ltimo bit de a y b a la £ltima celda
    dto_suma=spc_dato|dir_mitad;
    dir_suma=dir|dir5|dto1;
    _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma);
    if(dto_completo>(dir5|dto1)){
     //traslada la comparaci¢n al £ltimo bit de la palabra
     _primer_uno=MAPU_primer_uno_de_dato(dir_mitad);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir|dto_completo,dto_suma,_primer_uno);
     _F_MAP(map,6,salto, 0, 0,dto_suma,dir|dto_completo);
    }
    //expansi¢n del £ltimo bit
    MAPU_expansion_de_la_ultima_celda(map,dto_suma,dto1,dir);
    m_suma1=m3|m6;
    _F_MAP(map,1,0,m_suma1,m_suma1,dto,dir);

    //copia positivo
    _F_MAP(map,0,0,m5,m5,dto,dir|dir5);
    _primer_uno=MAPU_primer_uno_de_dato(dto1);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,_primer_uno);
    _F_MAP(map,2,salto, 0,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    //copia negativo
    _F_MAP(map,0,0, 0,m5,dto,dir|dir5);
    _primer_uno=MAPU_primer_uno_de_dato(dto1);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,_primer_uno);
    _F_MAP(map,2,salto,m3,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);

    //incrementa si es negativo
    MAPLOUET3_incremento_cdym(
               map,spc_dato|dir_mitad,dto1,dir,m4,m6,MAP_SEL_P_MEDIO);
    //fin de incremento
    m_suma1=m4|m6;
    m_suma2=m3|m4|m6;
    _F_MAP(map,0,0, m3, m_suma2,dto,dir);
    _F_MAP(map,1,0, m_suma1, m_suma1,dto,dir);

    _F_MAP(map,0,0, m3, m3|m6,dto,dir);
    _F_MAP(map,1,0, m6, m_suma1,dto,dir);
   }
   ///////////////////////////////////////////////////////////
   // INICIALIZA LOS VALORES PARA LA MULTIPLICACI‡N
   ///////////////////////////////////////////////////////////
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto|mascara_primer_uno,dir);
   _F_MAP(map,1,0, 0, m3|m6,dto,dir);//borra s y x3
   _F_MAP(map,1,0, 0, m5,dto,dir|dir5);//borra x2
   _F_MAP(map,1,0, 0, m7|m8|m9,dto7,dir|dir7);//borra x4, x5 y x6
   //copia a en s
   _F_MAP(map,0,0,m4,m4,spc_dato|dto1,dir);
   _F_MAP(map,1,0,m3,m3,spc_dato|dto1,dir);

   ///////////////////////////////////////////////////////////
   // COMIENZO DE LA MULTIPLICACI‡N
   ///////////////////////////////////////////////////////////
   //       a,   b,   s,  x1,  x2,  x3,  x4,  x5,  x6
   //int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8,  m9;
   //expande el primer bit de s
   dir_suma=dir|dir7;
   dto_suma=spc_dato|dto7;
   _F_MAP(map,0,0,m3,m3,spc_dato,dir);
   _primer_uno=MAP_primer_uno_de_dato(spc_dato);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,spc_dato,_primer_uno);
   _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
   MAPUE_expansion(map,spc_dato,dto7,dir_suma);
   _F_MAP(map,6,0, 0, 0,dto_suma,dir_suma|1);//traslada una celda a la derecha
   //copia b en s (condicional, a la celda posterior)
   _F_MAP(map,2,0,m4,m4,dto_suma,dir_suma);
   _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);

   dto_desp=dto3|(primer_uno>>1);
   dto_s1=primer_uno|(primer_uno<<1);
   dto_s2=dto7&(~dto_s1);
   dir_aux=dir_suma|dir5;
   dto_aux=spc_dato|dto_s2;
   for(i=0;i<3;i++){//pasa 3 veces
    //desplazamiento de dos bits a la derecha, que desplaza un bit de x2 y s
    MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto_desp,dir,m3,2);
    //suma de cuatro bits entre x1 y s, el resultado queda en x3 y x4
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato|dto_s2,dto_s1,dir_suma,m4,m3, m6,m7,m8);
    //expande el primer bit de s
    _F_MAP(map,0,0,m3,m3,spc_dato,dir);
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,spc_dato,_primer_uno);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
    MAPUE_expansion(map,spc_dato,dto7,dir_suma);
    _F_MAP(map,6,0, 0, 0,dto_suma,dir_suma|1);//traslada una celda a la derecha
    //copia el resultado de la suma en forma condicional
    _F_MAP(map,3,0, 0,m3,dto_suma,dir_suma);
    _F_MAP(map,2,0,m6,m6,dto_suma,dir_suma);
    _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
    //copia el acarreo en forma condicional
    _F_MAP(map,2,0,m7,m7,dto_aux,dir_suma|dto_s1);
    if(dto_s2) _primer_uno=MAPU_primer_uno_de_dato(dto_s2);
    else       _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma|dto_s1,dir_aux|dto_s1,dto_aux,_primer_uno);
    _F_MAP(map,7,salto,m5,m5,dto_aux,dir_aux|dto_s1);
   }
   //suma completa
   _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m6,dto_suma,dir_suma);
   _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma|dir5);
   _F_MAP(map,0,0,m5,m5,spc_dato,dir|dto7|dir5);
   _primer_uno=MAPU_primer_uno_de_dato(dto1);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir_suma|dir5,dir_suma,dto_suma,_primer_uno);
   _F_MAP(map,7,salto,m6,m6,dto_suma,dir_suma);
   MAPOLUE_suma_con_dos_auxiliares_cdym(
            map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);
   _F_MAP(map,0,0, 0, 0,dto_suma|dir5,dir_suma);
   _F_MAP(map,1,0, 0,m5,dto_suma|dir5,dir_suma);
   _F_MAP(map,0,0,m7,m7,dto_suma,dir_suma);
   _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);

   cont=4;
   while(cont<tam){
    for(i=0;i<4;i++){//pasa 4 veces
     //desplazamiento de dos bits a la derecha, que desplaza un bit de x2 y s
     MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto_desp,dir,m3,2);
     //suma de cuatro bits entre x1 y s, el resultado queda en x3 y x4
     MAPOLUE_suma_con_dos_auxiliares_cdym(
              map,spc_dato|dto_s2,dto_s1,dir_suma,m4,m3, m6,m7,m8);
     //expande el primer bit de s
     _F_MAP(map,0,0,m3,m3,spc_dato,dir);
     _primer_uno=MAP_primer_uno_de_dato(spc_dato);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,spc_dato,_primer_uno);
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
     MAPUE_expansion(map,spc_dato,dto7,dir_suma);
     _F_MAP(map,6,0, 0, 0,dto_suma,dir_suma|1);//traslada una celda a la derecha
     //copia el resultado de la suma en forma condicional
     _F_MAP(map,3,0, 0,m3,dto_suma,dir_suma);
     _F_MAP(map,2,0,m6,m6,dto_suma,dir_suma);
     _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
     //copia el acarreo en forma condicional
     _F_MAP(map,2,0,m7,m7,dto_aux,dir_suma|dto_s1);
     if(dto_s2) _primer_uno=MAPU_primer_uno_de_dato(dto_s2);
     else       _primer_uno=MAP_primer_uno_de_dato(spc_dato);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma|dto_s1,dir_aux|dto_s1,dto_aux,_primer_uno);
     _F_MAP(map,7,salto,m5,m5,dto_aux,dir_aux|dto_s1);
     cont++;
    }
    //suma completa
    _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
    _F_MAP(map,1,0, 0,m6,dto_suma,dir_suma);
    _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma|dir5);
    _F_MAP(map,0,0,m5,m5,spc_dato,dir|dto7|dir5);
    _primer_uno=MAPU_primer_uno_de_dato(dto1);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma|dir5,dir_suma,dto_suma,_primer_uno);
    _F_MAP(map,7,salto,m6,m6,dto_suma,dir_suma);
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);
    _F_MAP(map,0,0, 0, 0,dto_suma|dir5,dir_suma);
    _F_MAP(map,1,0, 0,m5,dto_suma|dir5,dir_suma);
    _F_MAP(map,0,0,m7,m7,dto_suma,dir_suma);
    _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
   }
   //desplazamiento de dos bits a la derecha, que desplaza un bit de x2 y s
   MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto_desp,dir,m3,2);

   ///////////////////////////////////////////////////////////
   // CONVERSI‡N FINAL
   ///////////////////////////////////////////////////////////
   //borra x1 y x3
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m4|m6,dto,dir);
   //si el resultado es negativo escribir uno en x1
   dir_ultimo_bit1=dir_a|dto1;
   dir_ultimo_bit2=dir_b|dto1;
   if(dir_ultimo_bit1<dir_ultimo_bit2){
    _F_MAP(map,0,0,m_a,m_a,spc_dato,dir|dir_ultimo_bit1);
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,_primer_uno);
    _F_MAP(map,6,salto, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,_primer_uno);
    _F_MAP(map,6,salto,m_a,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_a,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,_primer_uno);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,_primer_uno);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }

   if(dir_ultimo_bit1<dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,_primer_uno);
    _F_MAP(map,6,salto,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,_primer_uno);
    _F_MAP(map,6,salto, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_b,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,_primer_uno);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,_primer_uno);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }
   
   _F_MAP(map,0,0,m4,m4,spc_dato,dir|dir4|dto4);
   //traslada a la £ltima celda
   if((dir4|dto4)<(dir_mitad|dto_completo)){
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir4|dto4,dir|dir_mitad|dto_completo,
               spc_dato,_primer_uno);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dir_mitad|dto_completo);
   }
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto4,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   //si x1 es uno, invierte s
   _F_MAP(map,0,0,m4,m3|m4,dto,dir);
   _F_MAP(map,1,0,m3|m6,m3|m6,dto,dir);
   _F_MAP(map,0,0,m4,m6|m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   //incrementa uno
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m6,m6,dto,dir);
   MAPLOUET3_incremento_cdym(map,spc_dato,dto4,dir,m3,m6,MAP_SEL_P_MEDIO);
   _F_MAP(map,0,0, 0,m4,dto,dir);
   _F_MAP(map,1,0,m6,m6,dto,dir);
   MAPLOUET3_incremento_cdym(map,spc_dato,dto4,dir,m3,m6,MAP_SEL_P_FIN);

   return 0;
}

























/* Desplazamiento de bits a la izquierda, sin auxiliar.
Con 'n_bits' potencia de dos
*/
/*
int __MAPLUSE_desplazamiento_a_la_izquierda_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   int dto1,dir1;
   int salto;
   int dir_aux,  // salto en cascada
       dto_aux,  // primera parte del dato
       dto_resto;// segunda parte del dato
   int aux;
   int dir_suma,dto_suma;
   int indice;
   int primer_uno;

   if(n_bits==1){// Menor desplazamiento
    dto1=dto&(dto<<1);
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto1;
    //primera parte de desplazamiento
    _F_MAP(map,0,0,m,m,dto_suma,dir);
    _F_MAP(map,1,0,0,m,dto_suma,dir);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m,m,dto_suma,dir);
    //borra primer bit
    _F_MAP(map,1,0,0,m,spc_dato,dir);

    //segunda parte de desplazamiento
    _F_MAP(map,0,0,m,m,dto_suma,dir_suma);
    _F_MAP(map,1,0,0,m,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,6,salto,0,0,dto_suma,dir);
    //no selecciona el primer bit, no puede tener uno
    _F_MAP(map,0,0,m,m,spc_dato,dir);
    
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m,m,dto_suma,dir_suma);

    return 0;
   }

   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto
   primer_uno=MAPU_primer_uno_de_dato(dto);

//   indice=indice_de_desplazamiento(n_bits);
   indice=indice_de_desplazamiento(dir_aux);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
//   dir_aux=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto


//   clrscr();
//   printf("n_bits:%d",n_bits);
//   printf("\nindice:%d, dto_aux:%d, dto_resto:%d, dir_aux:%d, aux:%d",
//             indice   , dto_aux   , dto_resto   , dir_aux   , aux);
//   getch();

//   exit(33);


   
   //Comprobaci¢n salto por salto
   dto_suma=spc_dato|dto_aux;
   q=0;
   for(i=0;i<=aux;i+=primer_uno){
    j=dir|i;
    if(i<=dto_resto) dir_suma=j|dir_aux;
    else             dir_suma=j&(~dir_aux);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_suma,dto_suma);
    if(j!=dir_suma){//no contiene el salto requerido
     q=1;
     break;
    }
   }
   if(q){//el desplazamiento se divide en dos partes

//    exit(99);
    
    __MAPLUSE_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    __MAPLUSE_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir);
   _F_MAP(map,1,0,0,m,dto_suma,dir);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
   _F_MAP(map,7,salto,m,m,dto_suma,dir);
   //borra primer bit
   _F_MAP(map,1,0,0,m,spc_dato|dto_resto,dir);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir_suma);
   _F_MAP(map,1,0,0,m,dto_suma,dir_suma);
   _F_MAP(map,6,salto,0,0,dto_suma,dir);
    //no selecciona los primeros bits, no pueden tener uno
    _F_MAP(map,0,0,m,m,spc_dato|dto_resto,dir);

   _F_MAP(map,7,salto,m,m,dto_suma,dir_suma);

   return 0;
}
*/


/* Multiplicaci¢n en complemento a uno
*/
int MAPOLUES_multiplicacion_c1(MAP *map, // puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 1l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 1l
        MAP_FORMATO_DE_DATO *x5,    // auxiliar 5, 1l
        MAP_FORMATO_DE_DATO *x6)    // auxiliar 6, 1l
{
   //     a,   b,   s,  x1,  x2,  x3,  x4,  x5,  x6
   int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8,  m9;
   int dir1,dir2,dir3,dir4,dir5,dir6,dir7,dir8,dir9;
   int dto1,dto2,dto3,dto4,dto5,dto6,dto7,dto8,dto9;
   int dir_mitad,dto_mitad;//para los datos que se dividen: x1, s y x3
   int dto_desp,//dato para el desplazamiento
       dto_s1,//selecciona 4 bits
       dto_s2;//selecciona el resto de los bits
   int dto_aux,dir_aux,dir_ultimo_bit1,dir_ultimo_bit2;
   int m_suma1,m_suma2;//suma de m†scaras
   int m_a,m_b,dir_a,dir_b,simetria_ayb;
   int tam;
   int dto,dir;
   int i,j,cont;
   int salto;
   int dto_suma,dir_suma;
   int ultimo_bit,dto_completo;
   int primer_uno,mascara_primer_uno,_primer_uno;
   int spc_dato=_spc_dato,spc_dir=_spc_dir;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x4)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x2)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(x1,s)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x3)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;

   if(MAP_compara_formato_de_dato(x4,x5)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x4,x6)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x4)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x2)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;

   if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_MULT|MAP_ERR_FD_EN_REPRESENTACION;
   if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_MULT|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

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

   primer_uno=MAPU_primer_uno_de_dato(dto4);
   mascara_primer_uno=primer_uno-1;
   dir_mitad=dto3&(~(dto3>>1));
   dto_mitad=dto1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3; dir4&=~dto4;
   dir5&=~dto5; dir6&=~dto6; dir7&=~dto7; dir8&=~dto8;
   dir9&=~dto9;
   
   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto4,spc_dir|dir4)) return MAP_ERR_MULT|MAP_ERR_SP_UBICACION_E;
   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto7,spc_dir|dir7)) return MAP_ERR_MULT|MAP_ERR_SP_UBICACION_E;
   //x2 debe tener una posici¢n media, entre 0 y el primer uno
   if((dir5&mascara_primer_uno)!=(primer_uno>>1)) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   //separaci¢n
   if(dto4&1) return MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto7)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto1)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto5)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   //tama§o
   if(dir_mitad&dto1) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   if(dir_mitad&dto2) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   if(dir_mitad&dto7) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   //ubicaci¢n
   if((dir_mitad&dir7)==0) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(s->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m6=1<<(x3->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m7=1<<(x4->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m8=1<<(x5->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m9=1<<(x6->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m3;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m6;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m7;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m8;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m9;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m3==m4)||(m3==m6)||(m3==m7)||(m3==m8)||(m3==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m4==m6)||(m4==m7)||(m4==m8)||(m4==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m6==m7)||(m6==m8)||(m6==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m7==m8)||(m7==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if(m8==m9) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m3|m4|m6;
   m_suma2=m7|m8|m9;
   //a
   if(m1&m_suma1){
    if((dir1&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1&m_suma2){
    dir_suma=mascara_primer_uno|dir_mitad;
    if((dir1&dir_suma)==(dir3&dir_suma)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1&m5){
    if((dir1&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   //b
   if(m2&m_suma1){
    if((dir2&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2&m_suma2){
    dir_suma=mascara_primer_uno|dir_mitad;
    if((dir2&dir_suma)==(dir3&dir_suma)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2&m5){
    if((dir2&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   //x2 en la misma l°nea que s
   if(m3!=m5) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   if((dir3&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
#endif

   dto=dto4|spc_dato;
   dir=dir4|spc_dir;
   tam=a->tam;
   //selecciona multiplicando y multiplicador, seg£n su ubicaci¢n
   if((dir1&dir_mitad)==0){//a en la primera posici¢n
    dir_a=dir1; m_a=m1;// multiplicador
    dir_b=dir2; m_b=m2;// multiplicando
   }
   else{//a en la segunda posici¢n
    dir_a=dir2; m_a=m2;// multiplicador 
    dir_b=dir1; m_b=m1;// multiplicando
   }
   //detecta si a y b se pueden convertir en positivo al mismo tiempo
   simetria_ayb=0;
   if(((dir_a&dir_mitad)==0)&&(dir_b&dir_mitad)&&
      ((dir_a&mascara_primer_uno)==(dir_b&mascara_primer_uno))&&
      (m_a==m_b)) simetria_ayb=1;
   ///////////////////////////////////////////////////////////
   // CONVERSI‡N DEL MULTIPLICANDO Y MULTIPLICADOR EN POSITIVO
   ///////////////////////////////////////////////////////////
   dto_completo=dto1|mascara_primer_uno;
   if(simetria_ayb){
    // borra x1, s y x3
    _F_MAP(map,0,0,0,0,dto,dir);
    _F_MAP(map,1,0,0,m3|m4|m6,dto,dir);
    //traslada el £ltimo bit de a y b a la £ltima celda
    dto_suma=spc_dato|dir_mitad;
    dir_suma=dir|dir_a|dto1;
    _F_MAP(map,0,0,m_a,m_a,dto_suma,dir_suma);
    if(dto_completo>(dir_a|dto1)){
     //traslada la comparaci¢n al £ltimo bit de la palabra
     _primer_uno=MAPU_primer_uno_de_dato(dir_mitad);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir|dto_completo,dto_suma,_primer_uno);
     _F_MAP(map,6,salto, 0, 0,dto_suma,dir|dto_completo);
    }
    //expansi¢n del £ltimo bit
    MAPU_expansion_de_la_ultima_celda(map,dto_suma,dto1,dir);
    m_suma1=m3|m6;
    _F_MAP(map,1,0,m_suma1,m_suma1,dto,dir);

    if(dir_a&mascara_primer_uno){
     //copia positivo
     _F_MAP(map,0,0,m_a,m_a,dto,dir|dir_a);
     _primer_uno=MAPU_primer_uno_de_dato(dto1);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,_primer_uno);
     _F_MAP(map,2,salto, 0,m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
     //copia negativo
     _F_MAP(map,0,0, 0,m_a,dto,dir|dir_a);
     _primer_uno=MAPU_primer_uno_de_dato(dto1);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,_primer_uno);
     _F_MAP(map,2,salto,m3,m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
    }
    else{
     //copia positivo
     _F_MAP(map,0,0,m_a,m_a|m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
     //copia negativo
     _F_MAP(map,0,0,m3,m_a|m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
    }
   }
   else{///////////////////////////////////////////
    // borra x2
    _F_MAP(map,0,0, 0, 0,dto,dir|dir5);
    _F_MAP(map,1,0, 0,m5,dto,dir|dir5);
    if((dir_a&dir_mitad)==0){//a, no se desplaza
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir5;
     if((dir_b&dir_mitad)==0){//b, se desplaza a la izquierda
      //copia b en x2
      _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
      if(dir5>dir_b){
       _primer_uno=MAPU_primer_uno_de_dato(dto1);
       salto=MAP_recorrido_con_salto_ascendente(
                  map,dir|dir_b,dir_suma,dto_suma,_primer_uno);
       _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);
      }
      else if(dir5<dir_b){
       _primer_uno=MAPU_primer_uno_de_dato(dto1);
       salto=MAP_recorrido_con_salto_descendente(
                  map,dir|dir_b,dir_suma,dto_suma,_primer_uno);
       _F_MAP(map,2,salto, 0, 0,dto_suma,dir_suma);
      }
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);


      




//     exit(35);


     
      
      MAPLUSE_desplazamiento_a_la_izquierda_pot2(
               map,spc_dato,dto5,dir_suma,m5,tam);
     }
     //copia a en x2
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir5>dir_a){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_a,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);
     }
     else if(dir5<dir_a){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir_suma);
     }
     _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
    }
    else{//a, se desplaza a la derecha
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir_mitad|dir5;

     //copia a en x2
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if((dir5|dir_mitad)>dir_a){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_a,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);
     }
     else if((dir5|dir_mitad)<dir_a){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir_suma);
     }
     _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
      
     MAPLUSE_desplazamiento_a_la_derecha_pot2(
              map,spc_dato,dto5,dir|dir5,m5,tam);

     //copia b en x2
     _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
     if((dir5|dir_mitad)>dir_b){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_b,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);
     }
     else if((dir5|dir_mitad)<dir_b){
      _primer_uno=MAPU_primer_uno_de_dato(dto1);
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_b,dir_suma,dto_suma,_primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir_suma);
     }
     _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
    }
    
    //transforma a y b, que se encuentran en x2, en positivo
    // borra x1, s y x3
    _F_MAP(map,0,0,0,0,dto,dir);
    _F_MAP(map,1,0,0,m3|m4|m6,dto,dir);
    //traslada el £ltimo bit de a y b a la £ltima celda
    dto_suma=spc_dato|dir_mitad;
    dir_suma=dir|dir5|dto1;
    _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma);
    if(dto_completo>(dir5|dto1)){
     //traslada la comparaci¢n al £ltimo bit de la palabra
     _primer_uno=MAPU_primer_uno_de_dato(dir_mitad);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir|dto_completo,dto_suma,_primer_uno);
     _F_MAP(map,6,salto, 0, 0,dto_suma,dir|dto_completo);
    }
    //expansi¢n del £ltimo bit
    MAPU_expansion_de_la_ultima_celda(map,dto_suma,dto1,dir);
    m_suma1=m3|m6;
    _F_MAP(map,1,0,m_suma1,m_suma1,dto,dir);

    //copia positivo
    _F_MAP(map,0,0,m5,m5,dto,dir|dir5);
    _primer_uno=MAPU_primer_uno_de_dato(dto1);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,_primer_uno);
    _F_MAP(map,2,salto, 0,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    //copia negativo
    _F_MAP(map,0,0, 0,m5,dto,dir|dir5);
    _primer_uno=MAPU_primer_uno_de_dato(dto1);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,_primer_uno);
    _F_MAP(map,2,salto,m3,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
   }
   ///////////////////////////////////////////////////////////
   // INICIALIZA LOS VALORES PARA LA MULTIPLICACI‡N
   ///////////////////////////////////////////////////////////
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto|mascara_primer_uno,dir);
   _F_MAP(map,1,0, 0, m3|m6,dto,dir);//borra s y x3
   _F_MAP(map,1,0, 0, m5,dto,dir|dir5);//borra x2
   _F_MAP(map,1,0, 0, m7|m8|m9,dto7,dir|dir7);//borra x4, x5 y x6
   //copia a en s
   _F_MAP(map,0,0,m4,m4,spc_dato|dto1,dir);
   _F_MAP(map,1,0,m3,m3,spc_dato|dto1,dir);

   ///////////////////////////////////////////////////////////
   // COMIENZO DE LA MULTIPLICACI‡N
   ///////////////////////////////////////////////////////////
   //       a,   b,   s,  x1,  x2,  x3,  x4,  x5,  x6
   //int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8,  m9;
   //expande el primer bit de s
   dir_suma=dir|dir7;
   dto_suma=spc_dato|dto7;
   _F_MAP(map,0,0,m3,m3,spc_dato,dir);
   _primer_uno=MAP_primer_uno_de_dato(spc_dato);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,spc_dato,_primer_uno);
   _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
   MAPUE_expansion(map,spc_dato,dto7,dir_suma);
   _F_MAP(map,6,0, 0, 0,dto_suma,dir_suma|1);//traslada una celda a la derecha
   //copia b en s (condicional, a la celda posterior)
   _F_MAP(map,2,0,m4,m4,dto_suma,dir_suma);
   _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);

   dto_desp=dto3|(primer_uno>>1);
   dto_s1=primer_uno|(primer_uno<<1);
   dto_s2=dto7&(~dto_s1);
   dir_aux=dir_suma|dir5;
   dto_aux=spc_dato|dto_s2;
   for(i=0;i<3;i++){//pasa 3 veces
    //desplazamiento de dos bits a la derecha, que desplaza un bit de x2 y s
    MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto_desp,dir,m3,2);
    //suma de cuatro bits entre x1 y s, el resultado queda en x3 y x4
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato|dto_s2,dto_s1,dir_suma,m4,m3, m6,m7,m8);
    //expande el primer bit de s
    _F_MAP(map,0,0,m3,m3,spc_dato,dir);
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,spc_dato,_primer_uno);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
    MAPUE_expansion(map,spc_dato,dto7,dir_suma);
    _F_MAP(map,6,0, 0, 0,dto_suma,dir_suma|1);//traslada una celda a la derecha
    //copia el resultado de la suma en forma condicional
    _F_MAP(map,3,0, 0,m3,dto_suma,dir_suma);
    _F_MAP(map,2,0,m6,m6,dto_suma,dir_suma);
    _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
    //copia el acarreo en forma condicional
    _F_MAP(map,2,0,m7,m7,dto_aux,dir_suma|dto_s1);
    if(dto_s2) _primer_uno=MAPU_primer_uno_de_dato(dto_s2);
    else       _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma|dto_s1,dir_aux|dto_s1,dto_aux,_primer_uno);
    _F_MAP(map,7,salto,m5,m5,dto_aux,dir_aux|dto_s1);
   }
   //suma completa
   _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m6,dto_suma,dir_suma);
   _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma|dir5);
   _F_MAP(map,0,0,m5,m5,spc_dato,dir|dto7|dir5);
   _primer_uno=MAPU_primer_uno_de_dato(dto1);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir_suma|dir5,dir_suma,dto_suma,_primer_uno);
   _F_MAP(map,7,salto,m6,m6,dto_suma,dir_suma);
   MAPOLUE_suma_con_dos_auxiliares_cdym(
            map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);
   _F_MAP(map,0,0, 0, 0,dto_suma|dir5,dir_suma);
   _F_MAP(map,1,0, 0,m5,dto_suma|dir5,dir_suma);
   _F_MAP(map,0,0,m7,m7,dto_suma,dir_suma);
   _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);

   cont=4;
   while(cont<tam){
    for(i=0;i<4;i++){//pasa 4 veces
     //desplazamiento de dos bits a la derecha, que desplaza un bit de x2 y s
     MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto_desp,dir,m3,2);
     //suma de cuatro bits entre x1 y s, el resultado queda en x3 y x4
     MAPOLUE_suma_con_dos_auxiliares_cdym(
              map,spc_dato|dto_s2,dto_s1,dir_suma,m4,m3, m6,m7,m8);
     //expande el primer bit de s
     _F_MAP(map,0,0,m3,m3,spc_dato,dir);
     _primer_uno=MAP_primer_uno_de_dato(spc_dato);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,spc_dato,_primer_uno);
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
     MAPUE_expansion(map,spc_dato,dto7,dir_suma);
     _F_MAP(map,6,0, 0, 0,dto_suma,dir_suma|1);//traslada una celda a la derecha
     //copia el resultado de la suma en forma condicional
     _F_MAP(map,3,0, 0,m3,dto_suma,dir_suma);
     _F_MAP(map,2,0,m6,m6,dto_suma,dir_suma);
     _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
     //copia el acarreo en forma condicional
     _F_MAP(map,2,0,m7,m7,dto_aux,dir_suma|dto_s1);
     if(dto_s2) _primer_uno=MAPU_primer_uno_de_dato(dto_s2);
     else       _primer_uno=MAP_primer_uno_de_dato(spc_dato);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma|dto_s1,dir_aux|dto_s1,dto_aux,_primer_uno);
     _F_MAP(map,7,salto,m5,m5,dto_aux,dir_aux|dto_s1);
     cont++;
    }
    //suma completa
    _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
    _F_MAP(map,1,0, 0,m6,dto_suma,dir_suma);
    _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma|dir5);
    _F_MAP(map,0,0,m5,m5,spc_dato,dir|dto7|dir5);
    _primer_uno=MAPU_primer_uno_de_dato(dto1);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma|dir5,dir_suma,dto_suma,_primer_uno);
    _F_MAP(map,7,salto,m6,m6,dto_suma,dir_suma);
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);
    _F_MAP(map,0,0, 0, 0,dto_suma|dir5,dir_suma);
    _F_MAP(map,1,0, 0,m5,dto_suma|dir5,dir_suma);
    _F_MAP(map,0,0,m7,m7,dto_suma,dir_suma);
    _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
   }
   //desplazamiento de dos bits a la derecha, que desplaza un bit de x2 y s
   MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto_desp,dir,m3,2);

   ///////////////////////////////////////////////////////////
   // CONVERSI‡N FINAL
   ///////////////////////////////////////////////////////////
   //borra x1 y x3
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m4|m6,dto,dir);
   //si el resultado es negativo escribir uno en x1
   dir_ultimo_bit1=dir_a|dto1;
   dir_ultimo_bit2=dir_b|dto1;
   if(dir_ultimo_bit1<dir_ultimo_bit2){
    _F_MAP(map,0,0,m_a,m_a,spc_dato,dir|dir_ultimo_bit1);
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,_primer_uno);
    _F_MAP(map,6,salto, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,_primer_uno);
    _F_MAP(map,6,salto,m_a,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_a,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,_primer_uno);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,_primer_uno);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }

   if(dir_ultimo_bit1<dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,_primer_uno);
    _F_MAP(map,6,salto,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,_primer_uno);
    _F_MAP(map,6,salto, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_b,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,_primer_uno);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,_primer_uno);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }
   
   _F_MAP(map,0,0,m4,m4,spc_dato,dir|dir4|dto4);
   //traslada a la £ltima celda
   if((dir4|dto4)<(dir_mitad|dto_completo)){
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir4|dto4,dir|dir_mitad|dto_completo,
               spc_dato,_primer_uno);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dir_mitad|dto_completo);
   }
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto4,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   //si x1 es uno, invierte s
   _F_MAP(map,0,0,m4,m3|m4,dto,dir);
   _F_MAP(map,1,0,m3|m6,m3|m6,dto,dir);
   _F_MAP(map,0,0,m4,m6|m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   
   return 0;
}





/**************************************************/


int MAP_escribe_double(MAP *map,
                       unsigned int spc_dato,
                       unsigned int spc_dir,
                       MAP_FORMATO_DE_DATO *a,
                       double d)
{
   convierte_punto_flotante_en_punto_fijo_64_bits(a,d);
   escribe_dato_distribuido(map,spc_dato,spc_dir,a);
}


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
   int dto,dir,dto1,dto2,dir1,dir_mitad;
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

   dto2<<=MAP_CONSTANTE_DE_DESPLAZAMIENTO+1;
   dto1=dto2|(dto2<<1);
   dir=0x0;// E
   dir1=CANTIDAD_DE_BITS_MAP;
   dir_mitad=dto1&(~(dto1>>1));

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++)
   // fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
    fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;

   MAP_configura_dato_b(fd[0],dto2,dir|dir1|6,0);//a
   MAP_configura_dato_b(fd[1],dto2,dir|/*dir_mitad|/*dir1|*/6,0);//b

//   MAP_configura_dato_b(fd[0],dto2,dir|dir1,0);//a
//   MAP_configura_dato_b(fd[1],dto2,dir|dir_mitad|dir1,0);//b
   MAP_configura_dato_b(fd[2],dto1,dir|0x1,0);//s
   
   MAP_configura_dato_b(fd[3],dto1,dir|0x0,0);//x1
   MAP_configura_dato_b(fd[4],dto1,dir|dir1|0x1,0);//x2
   MAP_configura_dato_b(fd[5],dto1,dir|0x2,0);//x3
   MAP_configura_dato_b(fd[6],dto2,dir|dir_mitad|0x3,0);//x4
   MAP_configura_dato_b(fd[7],dto2,dir|dir_mitad|0x4,0);//x5
   MAP_configura_dato_b(fd[8],dto2,dir|dir_mitad|0x5,0);//x6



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

   
   MAP_escribe_double(map,0,0,fd[0],5);//a
   MAP_escribe_double(map,0,0,fd[1],-6);//b

   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

/*****************************/

   /*********************************************/
   activa_proceso=MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN;
   /*********************************************/

/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUES_multiplicacion_c2    ");
   //MAPOLUES_multiplicacion_c2(MAP *map, // puntero del bloque
   //     unsigned int _spc_dato,     // dato de la distribuci¢n compleja
   //     unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
   //     MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
   //     MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
   //     MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
   //     MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
   //     MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 1l
   //     MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 1l
   //     MAP_FORMATO_DE_DATO *x5,    // auxiliar 5, 1l
   //     MAP_FORMATO_DE_DATO *x6)
   i=MAPOLUES_multiplicacion_c2(
              map,0,0,fd[0],fd[1],fd[2],
                      fd[3],fd[4],fd[5],fd[6],fd[7],fd[8]);
   imprime_cadena(" Fin de MAPOLUES_multiplicacion_c2");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUES_multiplicacion_c1    ");
   //MAPOLUES_multiplicacion_c1(MAP *map, // puntero del bloque
   //     unsigned int _spc_dato,     // dato de la distribuci¢n compleja
   //     unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
   //     MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
   //     MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
   //     MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
   //     MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
   //     MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 1l
   //     MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 1l
   //     MAP_FORMATO_DE_DATO *x5,    // auxiliar 5, 1l
   //     MAP_FORMATO_DE_DATO *x6)
   i=MAPOLUES_multiplicacion_c1(
              map,0,0,fd[0],fd[1],fd[2],
                      fd[3],fd[4],fd[5],fd[6],fd[7],fd[8]);
   imprime_cadena(" Fin de MAPOLUES_multiplicacion_c1");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

