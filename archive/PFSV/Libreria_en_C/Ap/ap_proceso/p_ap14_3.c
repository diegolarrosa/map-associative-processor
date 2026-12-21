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



  FECHA: 28-07-2004
  CREADOR: DIEGO GERARDO LARROSA
*/


/* Anula las funciones de control de proceso definidas en 'mapfap' */
#define DEFINE_FUNCIONES_DE_CONTROL_DE_PROCESO_MAP


//Cambia la configuraci¢n
//#include "cmap_01.h"
//#include "cmap_02.h"
#include "cmap_03.h"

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
   printf("Nß de instr:%5d",vg_numero_de_instruccion);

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
*/




// T3: con saltos potencia de dos
int _MAPLOUT3_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   int dto1,dir1,dto,dir,m1,m2,m3;
   int dto_izq1,dto_izq,dir_izq,dir_izq2;
   int dto_aux,dir_aux;
   int i,j;
   int aux,anterior,dif;
   int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int t_p_2,salto;
   int primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return -1;

   if(MAP_controla_uniforme_formato_de_dato(a)) return -2;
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
   m3=m1|m2;
   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq1=dto1&(dto1<<1);
   dir_izq=dto1&(~dto_izq1);
   dto_izq=dto_izq1|spc_dato;
   
   dir_izq2=dir_izq<<1;

   t_p_2=a->tam;

   //borra auxiliar (con unos)
//   _F_MAP(map,0,0, 0,  0,dto,dir);
//   _F_MAP(map,1,0,m2, m2,dto,dir);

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
   while(t_p_2>=(1<<(i+1))){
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
    if(dto_izq1) primer_uno=MAPU_primer_uno_de_dato(dto_izq1);
    else         primer_uno=MAP_primer_uno_de_dato(spc_dato);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir|dir_izq,dto_izq,primer_uno);
   _F_MAP(map,7,salto,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto, m1, m3,dto_izq,dir|dir_izq);

   j=dir_izq;
    if(dto_izq1) primer_uno=MAPU_primer_uno_de_dato(dto_izq1);
    else         primer_uno=MAP_primer_uno_de_dato(spc_dato);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir|dir_izq2,dto_izq,primer_uno);
   _F_MAP(map,7,salto, 0, m2,dto_izq,dir|dir_izq2);
   //traslado de uno
   i=2;
   dir_aux=dir_izq2;
   while(t_p_2>=(1<<(i+1))){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir|dir_aux,spc_dato|dto_aux,primer_uno);
    _F_MAP(map,7,salto, m2, m2,spc_dato|dto_aux,dir|dir_aux);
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
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|j,dir|dir_aux,spc_dato|dto_aux,primer_uno);
    _F_MAP(map,7,salto, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    i--;
   }
#endif

   //fin de proceso
   _F_MAP(map,0,0,  0, m3,dto,dir);
   _F_MAP(map,1,0, m3, m3,dto,dir);

   _F_MAP(map,0,0,  0, m2,dto,dir);
   _F_MAP(map,1,0, m2, m3,dto,dir);

   return 0;
}

/* Copia el dato de 'a' en 'b'
*/
int _MAPOL_copia(MAP *map,        // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b)  // dato a escribir
{
   unsigned int dto,dir,m1,m2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_MBIT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_MBIT|MAP_ERR_FD_DISTINTO;//O
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_MBIT|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);

   _F_MAP(map,0,0,m1,m1,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);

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
#define MAP_ERR_SP_DISTINTO         15 // selecci¢n por patr¢n distinta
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
#define MAP_ERR_PROC               208 // error en funci¢n de procesamiento
*/


// PREVIO PREVIO PREVIO
#ifndef MAP_ERR_PROC
 #define MAP_ERR_PROC               0 // error en funci¢n de procesamiento
#endif




/* Prueba si puede desplazar n_bits en forma m£ltiple
- si retorna 1: salto m£ltiple
- si retorna 0: no puede realizar el salto m£ltiple
*/
int MAP_prueba_desplazamiento_multiple(
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        int n_bits)
{
   int i,j,q;
   int salto;
   unsigned int dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   primer_uno=MAPU_primer_uno_de_dato(dto);

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

   q=MAP_busca_salto_multiple_ascendente(primer_uno,dir_aux2);
   if(q==0){
    //Comprobaci¢n salto por salto
    q=1;
    dto_suma=spc_dato|dto_aux;
    for(i=0;i<=aux;i+=primer_uno){
     j=dir|i;
     if(i<=dto_resto) dir_suma=j|dir_aux2;
     else             dir_suma=j&(~dir_aux2);
     salto=MAP_busca_maximo_salto_en_cascada(&j,dir_suma,dto_suma);
     if(j!=dir_suma){//no contiene el salto requerido
      q=0;
      break;
     }
    }
   }

   return q;
}

/* Desplazamiento de bits a la izquierda m£ltiple.
*/
int MAPLUE_desplazamiento_a_la_izquierda_mul_copia(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        unsigned int desp_minimo,   // desplazamiento m°nomo
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j;
   int salto;
   unsigned int dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   primer_uno=MAPU_primer_uno_de_dato(dto);

   indice=indice_de_desplazamiento(desp_minimo);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));

   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;

   //primera parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir);
   _F_MAP(map,1,0,0,m,dto_suma,dir);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   for(i=desp_minimo;i<n_bits;i+=desp_minimo){
    _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
    _F_MAP(map,6,salto,0,0,dto_suma,dir);
   }
   _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
   _F_MAP(map,7,salto,m,m,dto_suma,dir);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir_suma);
   _F_MAP(map,1,0,0,m,dto_suma,dir_suma);
   for(i=desp_minimo;i<n_bits;i+=desp_minimo){
    _F_MAP(map,6,salto,0,0,dto_suma,dir);
    _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
   }
   _F_MAP(map,6,salto,0,0,dto_suma,dir);
   _F_MAP(map,7,salto,m,m,dto_suma,dir_suma);

   return 0;
}


/* Desplazamiento de bits a la izquierda, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_izquierda_copia_cdym(MAP *map,  // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   unsigned int dto;
   int salto;
   int i;
   unsigned int primer_uno,ultimo_uno_n_bits,dir_aux;
   unsigned int dir_suma;
   int _n_bits;
   
   dto=dto1|spc_dato;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   if(dto1&1) return MAP_ERR_DESP|MAP_ERR_SP_SIN_SEPARACION;//S
#endif

   _n_bits=n_bits;
#if UN_SALTO_EN_CASCADA_MAP != 1
   ultimo_uno_n_bits=MAP_ultimo_uno_de_dato(_n_bits);
   
   while(ultimo_uno_n_bits>2){
    if(_n_bits>=ultimo_uno_n_bits){
     if(MAP_prueba_desplazamiento_multiple(
             spc_dato,dto1,dir,ultimo_uno_n_bits)){
      i=ultimo_uno_n_bits-1;
      MAPLUE_desplazamiento_a_la_izquierda_mul_copia(
              map,spc_dato,dto1,dir,m1,ultimo_uno_n_bits,_n_bits&(~i));
      _n_bits&=i;
     }
    }
    if(_n_bits<=2) break;
    ultimo_uno_n_bits>>=1;
   }
#endif

   if(_n_bits){
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;

    // Desplaza un bit
    _F_MAP(map,0,0,m1,m1,dto,dir);
    _F_MAP(map,1,0, 0,m1,dto,dir);
    for(i=1;i<_n_bits;i++){
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,dto,primer_uno);
     _F_MAP(map,6,salto,0,0,dto,dir_suma);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir,dto,primer_uno);
     _F_MAP(map,6,salto,0,0,dto,dir);
    }
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,dto,primer_uno);
    _F_MAP(map,6,salto,0,0,dto,dir_suma);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir,dto,primer_uno);
    _F_MAP(map,7,salto,m1,m1,dto,dir);
   }

   return 0;
}

/* Desplazamiento de un bit a la izquierda, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_izquierda_copia(MAP *map,  // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        int n_bits)                 // cantidad de bits desplazados
{
   unsigned int dto1,dir1,dto,dir,m1;
   int salto;
   int i;
   unsigned int primer_uno,ultimo_uno_n_bits,dir_aux;
   unsigned int dir_suma;
   int _n_bits;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_DESP|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_DESP|MAP_ERR_FD_NO_UNIFORME;//U
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(dto1&1) return MAP_ERR_DESP|MAP_ERR_SP_SIN_SEPARACION;//S
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   _n_bits=n_bits;
#if UN_SALTO_EN_CASCADA_MAP != 1
   ultimo_uno_n_bits=MAP_ultimo_uno_de_dato(_n_bits);
   
   while(ultimo_uno_n_bits>2){
    if(_n_bits>=ultimo_uno_n_bits){
     if(MAP_prueba_desplazamiento_multiple(
             spc_dato,dto1,dir,ultimo_uno_n_bits)){
      i=ultimo_uno_n_bits-1;
      MAPLUE_desplazamiento_a_la_izquierda_mul_copia(
              map,spc_dato,dto1,dir,m1,ultimo_uno_n_bits,_n_bits&(~i));
      _n_bits&=i;
     }
    }
    if(_n_bits<=2) break;
    ultimo_uno_n_bits>>=1;
   }
#endif

   if(_n_bits){
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;

    // Desplaza un bit
    _F_MAP(map,0,0,m1,m1,dto,dir);
    _F_MAP(map,1,0, 0,m1,dto,dir);
    for(i=1;i<_n_bits;i++){
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,dto,primer_uno);
     _F_MAP(map,6,salto,0,0,dto,dir_suma);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir,dto,primer_uno);
     _F_MAP(map,6,salto,0,0,dto,dir);
    }
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,dto,primer_uno);
    _F_MAP(map,6,salto,0,0,dto,dir_suma);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir,dto,primer_uno);
    _F_MAP(map,7,salto,m1,m1,dto,dir);
   }

   return 0;
}

/// DESPLAZAMIENTO A LA DERECHA

/* Desplazamiento de bits a la derecha m£ltiple.
*/
int MAPLUE_desplazamiento_a_la_derecha_mul_copia(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        unsigned int desp_minimo,   // desplazamiento m°nomo
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j;
   int salto;
   unsigned int dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   primer_uno=MAPU_primer_uno_de_dato(dto);

   indice=indice_de_desplazamiento(desp_minimo);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));

   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;

   //primera parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir_suma);
   _F_MAP(map,1,0,0,m,dto_suma,dir_suma);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_suma,dir,dto_suma,primer_uno);
   for(i=desp_minimo;i<n_bits;i+=desp_minimo){
    _F_MAP(map,2,salto,0,0,dto_suma,dir);
    _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
   }
   _F_MAP(map,2,salto,0,0,dto_suma,dir);
   _F_MAP(map,3,salto,m,m,dto_suma,dir_suma);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir);
   _F_MAP(map,1,0,0,m,dto_suma,dir);
   for(i=desp_minimo;i<n_bits;i+=desp_minimo){
    _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    _F_MAP(map,2,salto,0,0,dto_suma,dir);
   }
   _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
   _F_MAP(map,3,salto,m,m,dto_suma,dir);

   return 0;
}

/* Desplazamiento de un bit a la derecha, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_derecha_copia_cdym(MAP *map,  // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   unsigned int dto;
   int salto;
   int i;
   unsigned int primer_uno,ultimo_uno_n_bits,dir_aux;
   unsigned int dir_suma;
   int _n_bits;
   
   dto=dto1|spc_dato;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   if(dto1&1) return MAP_ERR_DESP|MAP_ERR_SP_SIN_SEPARACION;//S
#endif

   _n_bits=n_bits;
#if UN_SALTO_EN_CASCADA_MAP != 1
   ultimo_uno_n_bits=MAP_ultimo_uno_de_dato(_n_bits);
   
   while(ultimo_uno_n_bits>2){
    if(_n_bits>=ultimo_uno_n_bits){
     if(MAP_prueba_desplazamiento_multiple(
             spc_dato,dto1,dir,ultimo_uno_n_bits)){
      i=ultimo_uno_n_bits-1;
      MAPLUE_desplazamiento_a_la_derecha_mul_copia(
              map,spc_dato,dto1,dir,m1,ultimo_uno_n_bits,_n_bits&(~i));
      _n_bits&=i;
     }
    }
    if(_n_bits<=2) break;
    ultimo_uno_n_bits>>=1;
   }
#endif

   if(_n_bits){
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;

    // Desplaza un bit
    _F_MAP(map,0,0,m1,m1,dto,dir);
    _F_MAP(map,1,0, 0,m1,dto,dir);
    for(i=1;i<_n_bits;i++){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir,dir_suma,dto,primer_uno);
     _F_MAP(map,2,salto,0,0,dto,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir,dto,primer_uno);
     _F_MAP(map,2,salto,0,0,dto,dir);
    }
    salto=MAP_recorrido_con_salto_descendente(
               map,dir,dir_suma,dto,primer_uno);
    _F_MAP(map,2,salto,0,0,dto,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto,primer_uno);
    _F_MAP(map,3,salto,m1,m1,dto,dir);
   }

   return 0;
}

/* Desplazamiento de un bit a la derecha, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_derecha_copia(MAP *map,  // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        int n_bits)                 // cantidad de bits desplazados
{
   unsigned int dto1,dir1,dto,dir,m1;
   int salto;
   int i;
   unsigned int primer_uno,ultimo_uno_n_bits,dir_aux;
   unsigned int dir_suma;
   int _n_bits;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_DESP|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_DESP|MAP_ERR_FD_NO_UNIFORME;//U
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(dto1&1) return MAP_ERR_DESP|MAP_ERR_SP_SIN_SEPARACION;//S
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   _n_bits=n_bits;
#if UN_SALTO_EN_CASCADA_MAP != 1
   ultimo_uno_n_bits=MAP_ultimo_uno_de_dato(_n_bits);
   
   while(ultimo_uno_n_bits>2){
    if(_n_bits>=ultimo_uno_n_bits){
     if(MAP_prueba_desplazamiento_multiple(
             spc_dato,dto1,dir,ultimo_uno_n_bits)){
      i=ultimo_uno_n_bits-1;
      MAPLUE_desplazamiento_a_la_derecha_mul_copia(
              map,spc_dato,dto1,dir,m1,ultimo_uno_n_bits,_n_bits&(~i));
      _n_bits&=i;
     }
    }
    if(_n_bits<=2) break;
    ultimo_uno_n_bits>>=1;
   }
#endif

   if(_n_bits){
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;

    // Desplaza un bit
    _F_MAP(map,0,0,m1,m1,dto,dir);
    _F_MAP(map,1,0, 0,m1,dto,dir);
    for(i=1;i<_n_bits;i++){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir,dir_suma,dto,primer_uno);
     _F_MAP(map,2,salto,0,0,dto,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir,dto,primer_uno);
     _F_MAP(map,2,salto,0,0,dto,dir);
    }
    salto=MAP_recorrido_con_salto_descendente(
               map,dir,dir_suma,dto,primer_uno);
    _F_MAP(map,2,salto,0,0,dto,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto,primer_uno);
    _F_MAP(map,3,salto,m1,m1,dto,dir);
   }

   return 0;
}


/*   ORDEN DE DATOS PARA EL MOVIMIENTO
     ---------------------------------
EJEMPLO:
                                                                  celda
    16  15  14  13  12  11  10   9   8   7   6   5   4   3   2   1
  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ∫   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 1 bit
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒŒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ∫   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 2
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒŒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1∫   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 3
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒŒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2∫   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 4
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒŒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥  a≥   ≥  a≥   ∫   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 5
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒŒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ∫   ≥   ≥   ≥   ≥   ≥   ≥  q≥   ≥ 6
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒŒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ∫   ≥  b≥   ≥  b≥   ≥   ≥   ≥   ≥ 7
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒŒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ∫   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
  b: dato a desplazar
  a: dato desplazado
  q: dato de un bit que condiciona el proceso
  x1 y x2: auxiliar

  RESTRICCIONES DE UBICACI‡N:
  
  x1 y x2: con ubicaci¢n especial
  a, b y q: en cualquier posici¢n

  Ning£n dato se tiene que superponer
*/

/* Mueve el contenido de 'a' a 'b'
*/
int MAPLUSE_mueve(MAP *map,      // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int _spc_dir,   // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b,  // dato a escribir
        MAP_FORMATO_DE_DATO *x1) // auxiliar
{
   int j;
   unsigned int   m1,  m2,  m3;
   unsigned int dto1,dto2,dto3;
   unsigned int dir1,dir2,dir3;
   int salto;
   unsigned int dto,dir,dir_suma1,dir_suma2,dto_suma;
   unsigned int dir_aux,dto_aux;
   unsigned int primer_uno,mascara_primer_uno;
   int n_desplazamiento;
   unsigned int spc_dir=_spc_dir;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto3=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir3=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto3);
   mascara_primer_uno=primer_uno-1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto3,spc_dir|dir3)) return MAP_ERR_PROC|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto1&1) return MAP_ERR_PROC|MAP_ERR_SP_SIN_SEPARACION;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto3)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;

   if(dto1!=dto2) return MAP_ERR_PROC|MAP_ERR_SP_DISTINTO;
   //x1 tiene que abarcar a 'a' y a 'b'
   if(((dto1|dir1)&(~mascara_primer_uno))>dto3) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;
   if(((dto2|dir2)&(~mascara_primer_uno))>dto3) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2){
    if(dir1==dir2) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1==m3){
    if((dir1&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2==m3){
    if((dir2&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
#endif
   dto=spc_dato|dto3;
   dir=spc_dir|dir3;

   ///////////////////////////////////////////////////////////
   // COMIENZO
   ///////////////////////////////////////////////////////////
   //       a,   b,  x1
   //int   m1,  m2,  m3
   dto_suma=spc_dato|dto1;
   if((dir1&(~mascara_primer_uno))==(dir2&(~mascara_primer_uno))){
    //no hace falta un desplazamiento
    dir_suma1=spc_dir|dir1;
    dir_suma2=spc_dir|dir2;

    _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma1);
    if(dir1>dir2){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma1,dir_suma2,dto_suma,primer_uno);
     _F_MAP(map,3,salto,m2,m2,dto_suma,dir_suma2);
    }
    else if(dir1<dir2){
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma1,dir_suma2,dto_suma,primer_uno);
     _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma2);
    }
    else{
     _F_MAP(map,1,0,m2,m2,dto_suma,dir_suma2);
    }
   }
   else{// con desplazamiento
    dir_suma1=spc_dir|dir1;
    dir_aux=dir1&(~mascara_primer_uno);
    dir_suma2=spc_dir|dir_aux;

    //borra x1
    _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma2);
    _F_MAP(map,1,0, 0,m3,dto_suma,dir_suma2);
    //copia 'a' en x1
    _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma1);
    if((dir1&mascara_primer_uno)>0){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma1,dir_suma2,dto_suma,primer_uno);
     _F_MAP(map,3,salto,m3,m3,dto_suma,dir_suma2);
    }
    else{
     _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma2);
    }
    j=indice_de_desplazamiento(primer_uno);
    n_desplazamiento=
                 (dir1&(~mascara_primer_uno))-(dir2&(~mascara_primer_uno));
    if(n_desplazamiento<0) n_desplazamiento=-n_desplazamiento;//positivo
    n_desplazamiento>>=j;
    //desplazamiento tipo copia, de x1
    if((dir1&(~mascara_primer_uno))>(dir2&(~mascara_primer_uno))){
     //a la derecha
     MAPLUSE_desplazamiento_a_la_derecha_copia_cdym(
              map,spc_dato,dto3,dir,m3,n_desplazamiento);
    }
    else{//a la izquierda
     MAPLUSE_desplazamiento_a_la_izquierda_copia_cdym(
              map,spc_dato,dto3,dir,m3,n_desplazamiento);
    }
    dir_suma1=spc_dir|dir2;
    //copia 'x1' en b
    dir_aux=dir2&(~mascara_primer_uno);
    dir_suma2=spc_dir|dir_aux;
    
    _F_MAP(map,0,0,m3,m3,dto_suma,dir_suma2);
    if((dir2&mascara_primer_uno)>0){
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma2,dir_suma1,dto_suma,primer_uno);
     _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma1);
    }
    else{
     _F_MAP(map,1,0,m2,m2,dto_suma,dir_suma1);
    }
   }

   return 0;
}



/* Mueve el contenido de 'a' a 'b', si 'q' contiene uno
*/
int MAPLUSE_mueve_si_q_es_uno(MAP *map,  // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int _spc_dir,   // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a mover
        MAP_FORMATO_DE_DATO *b,  // dato a escribir
        MAP_FORMATO_DE_DATO *q,  // dato que condiciona el proceso
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2) // auxiliar 2
{
   int j;
   unsigned int   m1,  m2,  m3,  m4,  m5;
   unsigned int dto1,dto2,dto3,dto4,dto5;
   unsigned int dir1,dir2,dir3,dir4,dir5;
   int salto;
   unsigned int dto,dir,dir_suma,dto_suma;
   unsigned int dir_aux,dto_aux;
   unsigned int primer_uno,mascara_primer_uno;
   int n_desplazamiento;
   unsigned int spc_dir=_spc_dir;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;

   if(MAP_compara_formato_de_dato(x1,x2)) return MAP_ERR_PROC|MAP_ERR_FD_DISTINTO;//O

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
   if(q->tam!=1) return MAP_ERR_PROC|MAP_ERR_FD_OTRO;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto3=q->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir3=q->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto4=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir4=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto5=x2->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir5=x2->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto4);
   mascara_primer_uno=primer_uno-1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3; dir4&=~dto4; dir5&=~dto5;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto4,spc_dir|dir4)) return MAP_ERR_PROC|MAP_ERR_SP_UBICACION_E;
   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto5,spc_dir|dir5)) return MAP_ERR_PROC|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto1&1) return MAP_ERR_PROC|MAP_ERR_SP_SIN_SEPARACION;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto4)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;

   if(dto1!=dto2) return MAP_ERR_PROC|MAP_ERR_SP_DISTINTO;
   //x1 tiene que abarcar a 'a' y a 'b'
   if(((dto1|dir1)&(~mascara_primer_uno))>dto4) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;
   if(((dto2|dir2)&(~mascara_primer_uno))>dto4) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(q->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2){
    if(dir1==dir2) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1==m4){
    if((dir1&mascara_primer_uno)==(dir4&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2==m4){
    if((dir2&mascara_primer_uno)==(dir4&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m3==m4){
    if((dir3&mascara_primer_uno)==(dir4&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1==m5){
    if((dir1&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2==m5){
    if((dir2&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m3==m5){
    if((dir3&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m3==m2){
    if((dir3&mascara_primer_uno)==(dir2&mascara_primer_uno)){
     if((dir3&(~dto2))==(dir2&(~mascara_primer_uno))) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
    }
   }
#endif
   dto=spc_dato|dto4;
   dir=spc_dir|dir4;

   ///////////////////////////////////////////////////////////
   // COMIENZO
   ///////////////////////////////////////////////////////////
   //       a,   b,   q,  x1,  x2
   //int   m1,  m2,  m3,  m4,  m5
   dto_suma=spc_dato|dto1;
   dir_aux=dir2&(~mascara_primer_uno);
   dir_suma=spc_dir|dir_aux;
   //borra x2, en la parte de b
   _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m5,dto_suma,dir_suma);
   //compara q con uno
   _F_MAP(map,0,0,m3,m3,spc_dato,spc_dir|dir3);
   //traslada q a la primer celda de b, en x2
   if(dir3<dir_aux){
    salto=MAP_recorrido_con_salto_ascendente(
               map,spc_dir|dir3,dir_suma,spc_dato,0);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
   }
   else if(dir3>dir_aux){
    salto=MAP_recorrido_con_salto_descendente(
               map,spc_dir|dir3,dir_suma,spc_dato,0);
    _F_MAP(map,2,salto, 0, 0,spc_dato,dir_suma);
   }
   MAPUE_expansion(map,spc_dato,dto2,dir_suma);
   _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
   //borra b, condicionado por x2
   if(dir2&mascara_primer_uno){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,spc_dir|dir2,dto_suma,primer_uno);
    _F_MAP(map,7,salto, 0,m2,dto_suma,spc_dir|dir2);
   }
   else{
    _F_MAP(map,1,0, 0,m2,dto_suma,spc_dir|dir2);
   }

   if((dir1&(~mascara_primer_uno))==(dir2&(~mascara_primer_uno))){
    //no hace falta un desplazamiento
    dir_suma=spc_dir|dir1;
    dir_aux=dir1&(~mascara_primer_uno);

    if(dir1&mascara_primer_uno){
     _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,spc_dir|dir_aux,dto_suma,primer_uno);
     _F_MAP(map,2,0,m5,m5,dto_suma,spc_dir|dir_aux);
    }
    else{
     _F_MAP(map,0,0,m1|m5,m1|m5,dto_suma,spc_dir|dir_aux);
    }
    
    if(dir2&mascara_primer_uno){
     salto=MAP_recorrido_con_salto_ascendente(
                map,spc_dir|dir_aux,spc_dir|dir2,dto_suma,primer_uno);
     _F_MAP(map,7,salto,m2,m2,dto_suma,spc_dir|dir2);
    }
    else{
     _F_MAP(map,1,0,m2,m2,dto_suma,spc_dir|dir2);
    }
   }
   else{// con desplazamiento
    dir_suma=spc_dir|dir1;
    dir_aux=dir1&(~mascara_primer_uno);

    //borra x1, en la parte de a
    _F_MAP(map,0,0, 0, 0,dto_suma,spc_dir|dir_aux);
    _F_MAP(map,1,0, 0,m4,dto_suma,spc_dir|dir_aux);
    //copia 'a' en x1
    _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma);
    if((dir1&mascara_primer_uno)>0){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,spc_dir|dir_aux,dto_suma,primer_uno);
     _F_MAP(map,3,salto,m4,m4,dto_suma,spc_dir|dir_aux);
    }
    else{
     _F_MAP(map,1,0,m4,m4,dto_suma,spc_dir|dir_aux);
    }
    j=indice_de_desplazamiento(primer_uno);
    n_desplazamiento=
                 (dir1&(~mascara_primer_uno))-(dir2&(~mascara_primer_uno));
    if(n_desplazamiento<0) n_desplazamiento=-n_desplazamiento;//positivo
    n_desplazamiento>>=j;
    //desplazamiento tipo copia, de x1
    if((dir1&(~mascara_primer_uno))>(dir2&(~mascara_primer_uno))){
     //a la derecha
     MAPLUSE_desplazamiento_a_la_derecha_copia_cdym(
              map,spc_dato,dto4,dir,m4,n_desplazamiento);
    }
    else{//a la izquierda
     MAPLUSE_desplazamiento_a_la_izquierda_copia_cdym(
              map,spc_dato,dto4,dir,m4,n_desplazamiento);
    }
    dir_suma=spc_dir|dir2;
    
    //copia 'x1' en b, condicionado por x2
    dir_aux=dir2&(~mascara_primer_uno);
    _F_MAP(map,0,0,m4|m5,m4|m5,dto_suma,spc_dir|dir_aux);
    if((dir2&mascara_primer_uno)>0){
     salto=MAP_recorrido_con_salto_ascendente(
                map,spc_dir|dir_aux,dir_suma,dto_suma,primer_uno);
     _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma);
    }
    else{
     _F_MAP(map,1,0,m2,m2,dto_suma,dir_suma);
    }
   }

   return 0;
}

/* Mueve el contenido de 'a' a 'b', si 'q' contiene cero
*/
int MAPLUSE_mueve_si_q_es_cero(MAP *map,  // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int _spc_dir,   // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a mover
        MAP_FORMATO_DE_DATO *b,  // dato a escribir
        MAP_FORMATO_DE_DATO *q,  // dato que condiciona el proceso
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2) // auxiliar 2
{
   int j;
   unsigned int   m1,  m2,  m3,  m4,  m5;
   unsigned int dto1,dto2,dto3,dto4,dto5;
   unsigned int dir1,dir2,dir3,dir4,dir5;
   int salto;
   unsigned int dto,dir,dir_suma,dto_suma;
   unsigned int dir_aux,dto_aux;
   unsigned int primer_uno,mascara_primer_uno;
   int n_desplazamiento;
   unsigned int spc_dir=_spc_dir;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;

   if(MAP_compara_formato_de_dato(x1,x2)) return MAP_ERR_PROC|MAP_ERR_FD_DISTINTO;//O

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
   if(q->tam!=1) return MAP_ERR_PROC|MAP_ERR_FD_OTRO;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto3=q->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir3=q->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto4=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir4=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto5=x2->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir5=x2->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto4);
   mascara_primer_uno=primer_uno-1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3; dir4&=~dto4; dir5&=~dto5;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto4,spc_dir|dir4)) return MAP_ERR_PROC|MAP_ERR_SP_UBICACION_E;
   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto5,spc_dir|dir5)) return MAP_ERR_PROC|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto1&1) return MAP_ERR_PROC|MAP_ERR_SP_SIN_SEPARACION;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto4)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;

   if(dto1!=dto2) return MAP_ERR_PROC|MAP_ERR_SP_DISTINTO;
   //x1 tiene que abarcar a 'a' y a 'b'
   if(((dto1|dir1)&(~mascara_primer_uno))>dto4) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;
   if(((dto2|dir2)&(~mascara_primer_uno))>dto4) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(q->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2){
    if(dir1==dir2) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1==m4){
    if((dir1&mascara_primer_uno)==(dir4&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2==m4){
    if((dir2&mascara_primer_uno)==(dir4&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m3==m4){
    if((dir3&mascara_primer_uno)==(dir4&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1==m5){
    if((dir1&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2==m5){
    if((dir2&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m3==m5){
    if((dir3&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m3==m2){
    if((dir3&mascara_primer_uno)==(dir2&mascara_primer_uno)){
     if((dir3&(~dto2))==(dir2&(~mascara_primer_uno))) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
    }
   }
#endif
   dto=spc_dato|dto4;
   dir=spc_dir|dir4;

   ///////////////////////////////////////////////////////////
   // COMIENZO
   ///////////////////////////////////////////////////////////
   //       a,   b,   q,  x1,  x2
   //int   m1,  m2,  m3,  m4,  m5
   dto_suma=spc_dato|dto1;
   dir_aux=dir2&(~mascara_primer_uno);
   dir_suma=spc_dir|dir_aux;
   //borra con unos a x2, en la parte de b
   _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
   _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
   //compara q con uno
   _F_MAP(map,0,0,m3,m3,spc_dato,spc_dir|dir3);
   //traslada q a la primer celda de b, en x2
   if(dir3<dir_aux){
    salto=MAP_recorrido_con_salto_ascendente(
               map,spc_dir|dir3,dir_suma,spc_dato,0);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
   }
   else if(dir3>dir_aux){
    salto=MAP_recorrido_con_salto_descendente(
               map,spc_dir|dir3,dir_suma,spc_dato,0);
    _F_MAP(map,2,salto, 0, 0,spc_dato,dir_suma);
   }
   MAPUE_expansion(map,spc_dato,dto2,dir_suma);
   _F_MAP(map,1,0, 0,m5,dto_suma,dir_suma);
   //borra b, condicionado por x2
   if(dir2&mascara_primer_uno){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,spc_dir|dir2,dto_suma,primer_uno);
    _F_MAP(map,7,salto, 0,m2,dto_suma,spc_dir|dir2);
   }
   else{
    _F_MAP(map,1,0, 0,m2,dto_suma,spc_dir|dir2);
   }

   if((dir1&(~mascara_primer_uno))==(dir2&(~mascara_primer_uno))){
    //no hace falta un desplazamiento
    dir_suma=spc_dir|dir1;
    dir_aux=dir1&(~mascara_primer_uno);

    if(dir1&mascara_primer_uno){
     _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,spc_dir|dir_aux,dto_suma,primer_uno);
     _F_MAP(map,2,0,m5,m5,dto_suma,spc_dir|dir_aux);
    }
    else{
     _F_MAP(map,0,0,m1|m5,m1|m5,dto_suma,spc_dir|dir_aux);
    }
    
    if(dir2&mascara_primer_uno){
     salto=MAP_recorrido_con_salto_ascendente(
                map,spc_dir|dir_aux,spc_dir|dir2,dto_suma,primer_uno);
     _F_MAP(map,7,salto,m2,m2,dto_suma,spc_dir|dir2);
    }
    else{
     _F_MAP(map,1,0,m2,m2,dto_suma,spc_dir|dir2);
    }
   }
   else{// con desplazamiento
    dir_suma=spc_dir|dir1;
    dir_aux=dir1&(~mascara_primer_uno);

    //borra x1, en la parte de a
    _F_MAP(map,0,0, 0, 0,dto_suma,spc_dir|dir_aux);
    _F_MAP(map,1,0, 0,m4,dto_suma,spc_dir|dir_aux);
    //copia 'a' en x1
    _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma);
    if((dir1&mascara_primer_uno)>0){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,spc_dir|dir_aux,dto_suma,primer_uno);
     _F_MAP(map,3,salto,m4,m4,dto_suma,spc_dir|dir_aux);
    }
    else{
     _F_MAP(map,1,0,m4,m4,dto_suma,spc_dir|dir_aux);
    }
    j=indice_de_desplazamiento(primer_uno);
    n_desplazamiento=
                 (dir1&(~mascara_primer_uno))-(dir2&(~mascara_primer_uno));
    if(n_desplazamiento<0) n_desplazamiento=-n_desplazamiento;//positivo
    n_desplazamiento>>=j;
    //desplazamiento tipo copia, de x1
    if((dir1&(~mascara_primer_uno))>(dir2&(~mascara_primer_uno))){
     //a la derecha
     MAPLUSE_desplazamiento_a_la_derecha_copia_cdym(
              map,spc_dato,dto4,dir,m4,n_desplazamiento);
    }
    else{//a la izquierda
     MAPLUSE_desplazamiento_a_la_izquierda_copia_cdym(
              map,spc_dato,dto4,dir,m4,n_desplazamiento);
    }
    dir_suma=spc_dir|dir2;
    
    //copia 'x1' en b, condicionado por x2
    dir_aux=dir2&(~mascara_primer_uno);
    _F_MAP(map,0,0,m4|m5,m4|m5,dto_suma,spc_dir|dir_aux);
    if((dir2&mascara_primer_uno)>0){
     salto=MAP_recorrido_con_salto_ascendente(
                map,spc_dir|dir_aux,dir_suma,dto_suma,primer_uno);
     _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma);
    }
    else{
     _F_MAP(map,1,0,m2,m2,dto_suma,dir_suma);
    }
   }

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
   int primer_uno,m,aux1,aux2;
   int pos;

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
*/

   MAP_configura_dato_b(fd[0],0x10,(CANTIDAD_DE_BITS_MAP*4)|0x4,0);
   MAP_configura_dato_b(fd[1],0x10,(CANTIDAD_DE_BITS_MAP*/*5*/9)|0x6,0);
   MAP_configura_dato_b(fd[2],0x0, (CANTIDAD_DE_BITS_MAP*1)|0x5,0);
   MAP_configura_dato_b(fd[3],0xf0,0x2,0);
   MAP_configura_dato_b(fd[4],0xf0,0x3,0);

/*
  // incremento de dos bits
   MAP_configura_dato_b(fd[0],0x4,0x0,0);
   MAP_configura_dato_b(fd[1],0x4,0x1,0);
   MAP_configura_dato_b(fd[2],0x4,0x2,0);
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
//    sprintf(cad,"bits de celdas (i=2,q=%d)",j);
//    imprime_cadena(cad);


   //--------------- PRUEBA FUNCIONES ------------------
   aux1=0xe;
   aux2=0x1;
   primer_uno=MAP_primer_uno_de_dato(aux1);
   m=MAP_calcula_seleccion_por_patron_int(
          aux1,aux2,MASCARA_DATOS_CELDA_MAP+1,primer_uno);
   clrscr();
   printf("dto:%d, dir:%d,....... m:%d",aux1,aux2,m);
   imprime_int(m,1,3);
   getch();
//   exit(0);

///////////
////////////
//////////////
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
////   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-1011.222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],255);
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

/*****************************/

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" ESCRITURA L                  ");
   i=MAPL_escribe(map,0,0,fd[0],0);
   imprime_cadena(" Fin de ESCRITURA L           ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_desp_a_la_izquierda_copia  ");
   //MAPLUSE_desplazamiento_a_la_izquierda_copia(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando
   //     int n_bits)
   i=MAPLUSE_desplazamiento_a_la_izquierda_copia(map,0,0,fd[0],11);
   imprime_cadena(" Fin de MAPLUSE_desp_a_la_izquierda_copia");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_desp_a_la_derecha_copia  ");
   //MAPLUSE_desplazamiento_a_la_derecha_copia(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando
   //     int n_bits)
   i=MAPLUSE_desplazamiento_a_la_derecha_copia(map,0,0,fd[0],11);
   imprime_cadena(" Fin de MAPLUSE_desp_a_la_derecha_copia");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_desp_a_la_iz_copia_cdym  ");
   //MAPLUSE_desplazamiento_a_la_izquierda_copia_cdym(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int dto1,          // dato
   //     unsigned int dir,           // direcci¢n
   //     unsigned int m1,            // m†scara
   //     int n_bits)                 // cantidad de bits desplazados
   i=MAPLUSE_desplazamiento_a_la_izquierda_copia_cdym(map,0,0x1e,0,1,11);
   imprime_cadena(" Fin de MAPLUSE_desp_a_la_iz_copia_cdym");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_desp_a_la_de_copia_cdym  ");
   //MAPLUSE_desplazamiento_a_la_derecha_copia_cdym(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int dto1,          // dato
   //     unsigned int dir,           // direcci¢n
   //     unsigned int m1,            // m†scara
   //     int n_bits)                 // cantidad de bits desplazados
   i=MAPLUSE_desplazamiento_a_la_derecha_copia_cdym(map,0,0x1e,0,1,11);
   imprime_cadena(" Fin de MAPLUSE_desp_a_la_de_copia_cdym");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_mueve ");
   // MAPLUSE_mueve(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // dato a mover
   //     MAP_FORMATO_DE_DATO *b,  // dato a escribir
   //     MAP_FORMATO_DE_DATO *x1) // auxiliar 1
   i=15&MAPLUSE_mueve(map,0,0,fd[0],fd[1],fd[3]);
   imprime_cadena(" Fin de MAPLUSE_mueve");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_mueve_si_q_es_uno ");
   // MAPLUSE_mueve_si_q_es_uno(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // dato a mover
   //     MAP_FORMATO_DE_DATO *b,  // dato a escribir
   //     MAP_FORMATO_DE_DATO *q,  // dato que condiciona el proceso
   //     MAP_FORMATO_DE_DATO *x1, // auxiliar 1
   //     MAP_FORMATO_DE_DATO *x2)
   i=MAPLUSE_mueve_si_q_es_uno(map,0,0,fd[0],fd[1],fd[2],fd[3],fd[4]);
   imprime_cadena(" Fin de MAPLUSE_mueve_si_q_es_uno");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

