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


/* Anula las funciones de desplazamiento definidas en 'mapfap' */
#define DEFINE_FUNCIONES_DE_DESPLAZAMIENTO_MAP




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











/* Detecta errores */
/*
#define MAP_ACTIVA_DETECCION_DE_ERRORES 1
*/

/* Calcula el °ndice de desplazamiento que genera n,
a partir de la f¢rmula: n=1<<i, i: °ndice */
/*
int indice_de_desplazamiento(int n)
{
   int i,k;
   
#if MAP_ACTIVA_DETECCION_DE_ERRORES != 0
   // Detecta errores, no se produce un bucle infinito
   for(i=0,k=1;(n!=k)&&(i<32);i++,k<<=1);
   if(i<32) return i;
   else     return 0;
#else
   for(i=0,k=1;n!=k;i++,k<<=1);
   return i;
#endif
}
*/

/*  Busca salto m£ltiple ascendente
*/
/*
int MAP_busca_salto_multiple_ascendente(int primer_uno, int salto)
{
   //Completar

   return 0;// no posee salto m£ltiple
}
*/

/*  Busca salto m£ltiple descendente
*/
/*
int MAP_busca_salto_multiple_descendente(int primer_uno, int salto)
{
   //Completar

   return 0;// no posee salto m£ltiple
}
*/



/* Desplazamiento de bits a la izquierda, sin auxiliar.
Con 'n_bits' potencia de dos
ca1:con arrastre de uno
*/
int MAPLUSE_desplazamiento_a_la_izquierda_ca1_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   int salto;
   unsigned int dir_aux,  // salto en cascada
                dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   primer_uno=MAPU_primer_uno_de_dato(dto);
   if(n_bits==1){// Menor desplazamiento
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;
    //primera parte de desplazamiento
    _F_MAP(map,0,0,0,m,dto_suma,dir);
    _F_MAP(map,1,0,m,m,dto_suma,dir);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,7,salto,0,m,dto_suma,dir);
    //escribe uno en el primer bit
    _F_MAP(map,1,0,m,m,spc_dato,dir);

    return 0;
   }

   if(n_bits==2){
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;

    for(i=0;i<2;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,0,m,dto_suma,dir);
     _F_MAP(map,1,0,m,m,dto_suma,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,dto_suma,primer_uno);
     _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir,dto_suma,primer_uno);
     _F_MAP(map,7,salto,0,m,dto_suma,dir);
     //borra primer bit
     _F_MAP(map,1,0,m,m,spc_dato,dir);
    }
    return 0;
   }
   
   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

#if UN_SALTO_EN_CASCADA_MAP != 1   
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
#else
   q=0;
#endif

   if(q==0){//el desplazamiento se divide en dos partes
    MAPLUSE_desplazamiento_a_la_izquierda_ca1_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    MAPLUSE_desplazamiento_a_la_izquierda_ca1_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,0,m,dto_suma,dir);
   _F_MAP(map,1,0,m,m,dto_suma,dir);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
   _F_MAP(map,7,salto,0,m,dto_suma,dir);
   //escribe uno en el primer bit
   _F_MAP(map,1,0,m,m,spc_dato|dto_resto,dir);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,0,m,dto_suma,dir_suma);
   _F_MAP(map,1,0,m,m,dto_suma,dir_suma);
   _F_MAP(map,6,salto,0,0,dto_suma,dir);
   //no selecciona los primeros bits, no pueden tener cero
   _F_MAP(map,0,0,0,m,spc_dato|dto_resto,dir);

   _F_MAP(map,7,salto,0,m,dto_suma,dir_suma);

   return 0;
}

int MAPLU_desplazamiento_a_la_izquierda_ca1_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   unsigned int dto1;
   int salto;
   unsigned int dir_aux,  // salto en cascada
                dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   if(!(dto&1)){//datos con bits separados
    aux=MAPU_primer_uno_de_dato(dto)-1;
    if((dir&aux)==0){//E
     return MAPLUSE_desplazamiento_a_la_izquierda_ca1_pot2(
           map,spc_dato,dto,dir,m,n_bits);
    }
    else if(dir==aux){//I
     // Falta completar
     return -10;
    }
    else{
     // Falta completar
     return -10;
    }
   }

#if MAP_ACTIVA_DETECCION_DE_ERRORES != 0
   if(n_bits<=1) return 1;
#endif
   if(n_bits==2){// Menor desplazamiento
    dto1=dto&(dto<<1);
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto1;
    //primera parte de desplazamiento
    _F_MAP(map,0,0,0,m,dto_suma,dir);
    _F_MAP(map,1,0,m,m,dto_suma,dir);
    _F_MAP(map,6,0,0,0,dto_suma,dir_suma);
    _F_MAP(map,7,0,0,m,dto_suma,dir);
    //escribe uno en el primer bit
    _F_MAP(map,1,0,m,m,spc_dato,dir);
    
    //segunda parte de desplazamiento
    _F_MAP(map,0,0,0,m,dto_suma,dir_suma);
    _F_MAP(map,1,0,m,m,dto_suma,dir_suma);
    _F_MAP(map,6,0,0,0,dto_suma,dir);
    //no selecciona el primer bit, no puede tener cero
    _F_MAP(map,0,0,0,m,spc_dato,dir);
    
    _F_MAP(map,7,0,0,m,dto_suma,dir_suma);

    return 0;
   }

   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto
   primer_uno=MAPU_primer_uno_de_dato(dto);

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

#if UN_SALTO_EN_CASCADA_MAP != 1   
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
#else
   q=0;
#endif

   if(q==0){//el desplazamiento se divide en dos partes
    MAPLU_desplazamiento_a_la_izquierda_ca1_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    MAPLU_desplazamiento_a_la_izquierda_ca1_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,0,m,dto_suma,dir);
   _F_MAP(map,1,0,m,m,dto_suma,dir);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
   _F_MAP(map,7,salto,0,m,dto_suma,dir);
   //borra primeros bits
   _F_MAP(map,1,0,m,m,spc_dato|dto_resto,dir);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,0,m,dto_suma,dir_suma);
   _F_MAP(map,1,0,m,m,dto_suma,dir_suma);
   _F_MAP(map,6,salto,0,0,dto_suma,dir);
   //no selecciona primeros bits, no pueden tener uno
   _F_MAP(map,0,0,0,m,spc_dato|dto_resto,dir);

   _F_MAP(map,7,salto,0,m,dto_suma,dir_suma);

   return 0;
}


/* Desplazamiento de bits a la izquierda, sin auxiliar.
Con 'n_bits' potencia de dos
*/
int MAPLUSE_desplazamiento_a_la_izquierda_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   int salto;
   unsigned int dir_aux,
                dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   primer_uno=MAPU_primer_uno_de_dato(dto);
   if(n_bits==1){// Menor desplazamiento
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;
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

    return 0;
   }

   if(n_bits==2){
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;

    for(i=0;i<2;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,m,m,dto_suma,dir);
     _F_MAP(map,1,0, 0,m,dto_suma,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,dto_suma,primer_uno);
     _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir,dto_suma,primer_uno);
     _F_MAP(map,7,salto,m,m,dto_suma,dir);
     //borra primer bit
     _F_MAP(map,1,0, 0,m,spc_dato,dir);
    }
    return 0;
   }
   
   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

#if UN_SALTO_EN_CASCADA_MAP != 1   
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
#else
   q=0;
#endif

   if(q==0){//el desplazamiento se divide en dos partes
    MAPLUSE_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    MAPLUSE_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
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

/* Desplazamiento de bits a la izquierda, sin auxiliar.
Con 'n_bits' potencia de dos
*/
int MAPLUS_desplazamiento_a_la_izquierda_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i;
   int salto;
   unsigned int dir_aux;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;

   if((dir&(MAPU_primer_uno_de_dato(dto)-1))==0){//E
    return MAPLUSE_desplazamiento_a_la_izquierda_pot2(
          map,spc_dato,dto,dir,m,n_bits);
   }

   primer_uno=dto&(~(dto<<1));
   dir_aux=primer_uno>>1;
   dir_suma=dir+dir_aux;
   dto_suma=spc_dato|dto;
   dir_suma&=~dto_suma;

   for(i=0;i<n_bits;i++){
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
   }

   return 0;
}


int MAPLU_desplazamiento_a_la_izquierda_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   unsigned int dto1;
   int salto;
   unsigned int dir_aux,  // salto en cascada
                dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   if(!(dto&1)){//datos con bits separados
    aux=MAPU_primer_uno_de_dato(dto)-1;
    if((dir&aux)==0){//E
     return MAPLUSE_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto,dir,m,n_bits);
    }
    else if(dir==aux){//I
     return MAPLUS_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto,dir,m,n_bits);
    }
    else{
     return MAPLUS_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto,dir,m,n_bits);
    }
   }

#if MAP_ACTIVA_DETECCION_DE_ERRORES != 0
   if(n_bits<=1) return 1;
#endif
   if(n_bits==2){// Menor desplazamiento
    dto1=dto&(dto<<1);
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto1;
    //primera parte de desplazamiento
    _F_MAP(map,0,0,m,m,dto_suma,dir);
    _F_MAP(map,1,0,0,m,dto_suma,dir);
    _F_MAP(map,6,0,0,0,dto_suma,dir_suma);
    _F_MAP(map,7,0,m,m,dto_suma,dir);
    //borra primer bit
    _F_MAP(map,1,0,0,m,spc_dato,dir);
    
    //segunda parte de desplazamiento
    _F_MAP(map,0,0,m,m,dto_suma,dir_suma);
    _F_MAP(map,1,0,0,m,dto_suma,dir_suma);
    _F_MAP(map,6,0,0,0,dto_suma,dir);
    //no selecciona el primer bit, no puede tener uno
    _F_MAP(map,0,0,m,m,spc_dato,dir);
    
    _F_MAP(map,7,0,m,m,dto_suma,dir_suma);

    return 0;
   }

   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto
   primer_uno=MAPU_primer_uno_de_dato(dto);

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

#if UN_SALTO_EN_CASCADA_MAP != 1   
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
#else
   q=0;
#endif

   if(q==0){//el desplazamiento se divide en dos partes
    MAPLU_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    MAPLU_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir);
   _F_MAP(map,1,0,0,m,dto_suma,dir);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
   _F_MAP(map,7,salto,m,m,dto_suma,dir);
    //borra primeros bits
    _F_MAP(map,1,0,0,m,spc_dato|dto_resto,dir);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir_suma);
   _F_MAP(map,1,0,0,m,dto_suma,dir_suma);
   _F_MAP(map,6,salto,0,0,dto_suma,dir);
    //no selecciona primeros bits, no pueden tener uno
    _F_MAP(map,0,0,m,m,spc_dato|dto_resto,dir);

   _F_MAP(map,7,salto,m,m,dto_suma,dir_suma);

   return 0;
}

/* Desplazamiento de un bit a la izquierda, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_izquierda(MAP *map,    // puntero del bloque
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
    _n_bits&=~ultimo_uno_n_bits;
    MAPLUSE_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto1,dir,m1,ultimo_uno_n_bits);
    if(_n_bits<=2) break;
    do{
       ultimo_uno_n_bits>>=1;
      }while(!(_n_bits&ultimo_uno_n_bits));
   }
#endif

   if(_n_bits){
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;

    for(i=0;i<_n_bits;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,m1,m1,dto,dir);
     _F_MAP(map,1,0, 0,m1,dto,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,dto,primer_uno);
     _F_MAP(map,6,salto,0,0,dto,dir_suma);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir,dto,primer_uno);
     _F_MAP(map,7,salto,m1,m1,dto,dir);
     //borra primer bit
     _F_MAP(map,1,0, 0,m1,spc_dato,dir);
    }
   }

   return 0;
}

/* Desplazamiento de bits a la izquierda, con auxiliar
*/
int MAPOLU_desplazamiento_a_la_izquierda(MAP *map,    // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1,    // auxiliar
        int n_bits)                 // cantidad de bits desplazados
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   int salto;
   unsigned int ultimo_uno_n_bits,_n_bits;
   unsigned int dto_aux,dir_aux,aux;
   unsigned int dto_suma,dir_suma;

   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_DESP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_DESP|MAP_ERR_FD_DISTINTO;//O

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_DESP|MAP_ERR_FD_NO_UNIFORME;//U
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   if(!(dto1&1)){//datos con bits separados
    aux=MAPU_primer_uno_de_dato(dto1)-1;
    if((dir1&aux)==0){//E
     return MAPLUSE_desplazamiento_a_la_izquierda(
                     map,spc_dato,spc_dir,a,n_bits);
    }
    else if(dir1==aux){//I
     // Falta completar
     return -10;
    }
    else{
     // Falta completar
     return -10;
    }
   }
   // Datos con bits juntos, un bit por celda
   
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   if(m1==m2) return MAP_ERR_DESP|MAP_ERR_SP_SUPERPOSICION;
#endif

   _n_bits=n_bits;
   ultimo_uno_n_bits=MAP_ultimo_uno_de_dato(n_bits);
   
   while(ultimo_uno_n_bits>1){
    _n_bits&=~ultimo_uno_n_bits;
    MAPLU_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto1,dir,m1,ultimo_uno_n_bits);
    if(_n_bits<=1) break;
    do{
       ultimo_uno_n_bits>>=1;
      }while(!(_n_bits&ultimo_uno_n_bits));
   }

   if(_n_bits){// se utiliza auxiliar.
    // Desplazamiento de un bit para datos en celdas consecutivas.
    aux=dto1<<1;
    dto_aux=dto1&aux;
    dir_aux=dto1&(~aux);
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto_aux;

    //borra auxiliar
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m2,dto,dir);
    
    _F_MAP(map,0,0,m1,m1,dto_suma,dir);
    _F_MAP(map,1,0, 0,m1,dto_suma,dir);
    _F_MAP(map,7,0,m2,m2,dto_suma,dir_suma);
    
    _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma);
    _F_MAP(map,1,0, 0,m1,dto_suma,dir_suma);
    _F_MAP(map,7,0,m1,m1,dto_suma,dir);
    //borra primer bit
    _F_MAP(map,1,0, 0,m1,spc_dato,dir);

    _F_MAP(map,0,0,m2,m2,dto_suma,dir_suma);
    _F_MAP(map,1,0,m1,m1,dto_suma,dir_suma);
   }

   return 0;
}




// DESPLAZAMIENTO A LA DERECHA

/* Desplazamiento de bits a la derecha, sin auxiliar.
Con 'n_bits' potencia de dos

ca1:  con arrastre de uno
*/
int MAPLUSE_desplazamiento_a_la_derecha_ca1_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   int salto;
   unsigned int dir_aux,  // salto en cascada
                dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   primer_uno=MAPU_primer_uno_de_dato(dto);
   if(n_bits==1){// Menor desplazamiento
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;
    //primera parte de desplazamiento
    _F_MAP(map,0,0,0,m,dto_suma,dir);
    _F_MAP(map,1,0,m,m,dto_suma,dir);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,3,salto,0,m,dto_suma,dir);
    //escribe uno en el £ltimo bit
    _F_MAP(map,1,0,m,m,spc_dato,dir|dto);

    return 0;
   }

   if(n_bits==2){
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;

    for(i=0;i<2;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,0,m,dto_suma,dir);
     _F_MAP(map,1,0,m,m,dto_suma,dir);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir,dir_suma,dto_suma,primer_uno);
     _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir,dto_suma,primer_uno);
     _F_MAP(map,3,salto,0,m,dto_suma,dir);
     //escribe uno en el £ltimo bit
     _F_MAP(map,1,0,m,m,spc_dato,dir|dto);
    }
    
    return 0;
   }

   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

#if UN_SALTO_EN_CASCADA_MAP != 1   
   q=MAP_busca_salto_multiple_descendente(primer_uno,dir_aux2);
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
#else
   q=0;
#endif
   
   if(q==0){//el desplazamiento se divide en dos partes
    MAPLUSE_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    MAPLUSE_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,0,m,dto_suma,dir_suma);
   _F_MAP(map,1,0,m,m,dto_suma,dir_suma);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_suma,dir,dto_suma,primer_uno);
   _F_MAP(map,2,salto,0,0,dto_suma,dir);
   _F_MAP(map,3,salto,0,m,dto_suma,dir_suma);
   //escribe uno en el £ltimo bit
   _F_MAP(map,1,0,m,m,spc_dato|dto_resto,dir_suma|dto_aux);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,0,m,dto_suma,dir);
   _F_MAP(map,1,0,m,m,dto_suma,dir);
   _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    //no selecciona los £ltimos bits, no pueden tener cero
    _F_MAP(map,0,0,0,m,spc_dato|dto_resto,dir_suma|dto_aux);

   _F_MAP(map,3,salto,0,m,dto_suma,dir);

   return 0;
}

/* Desplazamiento de bits a la derecha, sin auxiliar.
Con 'n_bits' potencia de dos

ca1:  con arrastre de uno
*/
int MAPLUS_desplazamiento_a_la_derecha_ca1_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i;
   int salto;
   unsigned int dir_aux;  // salto en cascada
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;

   if((dir&(MAPU_primer_uno_de_dato(dto)-1))==0){//E
    return MAPLUSE_desplazamiento_a_la_derecha_ca1_pot2(
          map,spc_dato,dto,dir,m,n_bits);
   }

   primer_uno=dto&(~(dto<<1));
   dir_aux=primer_uno>>1;
   dir_suma=dir+dir_aux;
   dto_suma=spc_dato|dto;
   dir_suma&=~dto_suma;

   for(i=0;i<n_bits;i++){
    // Desplaza un bit a la vez
    _F_MAP(map,0,0,0,m,dto_suma,dir);
    _F_MAP(map,1,0,m,m,dto_suma,dir);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,3,salto,0,m,dto_suma,dir);
    //escribe uno en el £ltimo bit
    _F_MAP(map,1,0,m,m,spc_dato,dir|dto);
   }
    
   return 0;
}

/* Desplazamiento a la derecha con arrastre de uno */
int MAPLU_desplazamiento_a_la_derecha_ca1_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   unsigned int dto1;
   int salto;
   unsigned int dir_aux,  // salto en cascada
                dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   if(!(dto&1)){//datos con bits separados
    aux=MAPU_primer_uno_de_dato(dto)-1;
    if((dir&aux)==0){//E
     return MAPLUSE_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto,dir,m,n_bits);
    }
    else if(dir==aux){//I
     return MAPLUS_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto,dir,m,n_bits);
    }
    else{
     return MAPLUS_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto,dir,m,n_bits);
    }
   }

#if MAP_ACTIVA_DETECCION_DE_ERRORES != 0
   if(n_bits<=1) return 1;
#endif
   if(n_bits==2){// Menor desplazamiento
    dto1=dto&(dto<<1);
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto1;
    //primera parte de desplazamiento
    _F_MAP(map,0,0,0,m,dto_suma,dir_suma);
    _F_MAP(map,1,0,m,m,dto_suma,dir_suma);
    _F_MAP(map,2,0,0,0,dto_suma,dir);
    _F_MAP(map,3,0,0,m,dto_suma,dir_suma);
    //escribe uno en el £ltimo bit
    _F_MAP(map,1,0,m,m,spc_dato,dir_suma|dto1);
    
    //segunda parte de desplazamiento
    _F_MAP(map,0,0,0,m,dto_suma,dir);
    _F_MAP(map,1,0,m,m,dto_suma,dir);
    _F_MAP(map,2,0,0,0,dto_suma,dir_suma);
    //no selecciona el £ltimo bit, no puede tener uno
    _F_MAP(map,0,0,0,m,spc_dato,dir_suma|dto1);
    
    _F_MAP(map,3,0,0,m,dto_suma,dir);

    return 0;
   }

   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto
   primer_uno=MAPU_primer_uno_de_dato(dto);

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

#if UN_SALTO_EN_CASCADA_MAP != 1   
   q=MAP_busca_salto_multiple_descendente(primer_uno,dir_aux2);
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
#else
   q=0;
#endif

   if(q==0){//el desplazamiento se divide en dos partes
    MAPLU_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    MAPLU_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,0,m,dto_suma,dir_suma);
   _F_MAP(map,1,0,m,m,dto_suma,dir_suma);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_suma,dir,dto_suma,primer_uno);
   _F_MAP(map,2,salto,0,0,dto_suma,dir);
   _F_MAP(map,3,salto,0,m,dto_suma,dir_suma);
    //escribe uno en el £ltimo bit
    _F_MAP(map,1,0,m,m,spc_dato|dto_resto,dir_suma|dto_aux);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,0,m,dto_suma,dir);
   _F_MAP(map,1,0,m,m,dto_suma,dir);
   _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    //no selecciona primeros bits, no pueden tener uno
    _F_MAP(map,0,0,0,m,spc_dato|dto_resto,dir_suma|dto_aux);

   _F_MAP(map,3,salto,0,m,dto_suma,dir);

   return 0;
}



/* Desplazamiento de bits a la derecha, sin auxiliar.
Con 'n_bits' potencia de dos
*/
int MAPLUSE_desplazamiento_a_la_derecha_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   int salto;
   unsigned int dir_aux,  // salto en cascada
                dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   primer_uno=MAPU_primer_uno_de_dato(dto);
   if(n_bits==1){// Menor desplazamiento
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;
    //primera parte de desplazamiento
    _F_MAP(map,0,0,m,m,dto_suma,dir);
    _F_MAP(map,1,0,0,m,dto_suma,dir);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,3,salto,m,m,dto_suma,dir);
    //borra £ltimo bit
    _F_MAP(map,1,0,0,m,spc_dato,dir|dto);

    return 0;
   }

   if(n_bits==2){
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;

    for(i=0;i<2;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,m,m,dto_suma,dir);
     _F_MAP(map,1,0, 0,m,dto_suma,dir);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir,dir_suma,dto_suma,primer_uno);
     _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir,dto_suma,primer_uno);
     _F_MAP(map,3,salto,m,m,dto_suma,dir);
     //borra £ltimo bit
     _F_MAP(map,1,0, 0,m,spc_dato,dir|dto);
    }
    
    return 0;
   }

   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

#if UN_SALTO_EN_CASCADA_MAP != 1   
   q=MAP_busca_salto_multiple_descendente(primer_uno,dir_aux2);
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
#else
   q=0;
#endif
   
   if(q==0){//el desplazamiento se divide en dos partes
    MAPLUSE_desplazamiento_a_la_derecha_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    MAPLUSE_desplazamiento_a_la_derecha_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir_suma);
   _F_MAP(map,1,0,0,m,dto_suma,dir_suma);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_suma,dir,dto_suma,primer_uno);
   _F_MAP(map,2,salto,0,0,dto_suma,dir);
   _F_MAP(map,3,salto,m,m,dto_suma,dir_suma);
   //borra £ltimo bit
   _F_MAP(map,1,0,0,m,spc_dato|dto_resto,dir_suma|dto_aux);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir);
   _F_MAP(map,1,0,0,m,dto_suma,dir);
   _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    //no selecciona los £ltimos bits, no pueden tener uno
    _F_MAP(map,0,0,m,m,spc_dato|dto_resto,dir_suma|dto_aux);

   _F_MAP(map,3,salto,m,m,dto_suma,dir);

   return 0;
}


/* Desplazamiento de bits a la derecha, sin auxiliar.
Con 'n_bits' potencia de dos
*/
int MAPLUS_desplazamiento_a_la_derecha_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i;
   int salto;
   unsigned int dir_aux;  // salto en cascada
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;

   if((dir&(MAPU_primer_uno_de_dato(dto)-1))==0){//E
    return MAPLUSE_desplazamiento_a_la_derecha_pot2(
          map,spc_dato,dto,dir,m,n_bits);
   }

   primer_uno=dto&(~(dto<<1));
   dir_aux=primer_uno>>1;
   dir_suma=dir+dir_aux;
   dto_suma=spc_dato|dto;
   dir_suma&=~dto_suma;

   for(i=0;i<n_bits;i++){
    // Desplaza un bit a la vez
    _F_MAP(map,0,0,m,m,dto_suma,dir);
    _F_MAP(map,1,0, 0,m,dto_suma,dir);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,3,salto,m,m,dto_suma,dir);
    //borra £ltimo bit
    _F_MAP(map,1,0, 0,m,spc_dato,dir|dto);
   }

   return 0;
}


int MAPLU_desplazamiento_a_la_derecha_pot2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m,             // m†scara
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   unsigned int dto1;
   int salto;
   unsigned int dir_aux,  // salto en cascada
                dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   if(!(dto&1)){//datos con bits separados
    aux=MAPU_primer_uno_de_dato(dto)-1;
    if((dir&aux)==0){//E
     return MAPLUSE_desplazamiento_a_la_derecha_pot2(
           map,spc_dato,dto,dir,m,n_bits);
    }
    else if(dir==aux){//I
     return MAPLUS_desplazamiento_a_la_derecha_pot2(
           map,spc_dato,dto,dir,m,n_bits);
    }
    else{
     return MAPLUS_desplazamiento_a_la_derecha_pot2(
           map,spc_dato,dto,dir,m,n_bits);
    }
   }

#if MAP_ACTIVA_DETECCION_DE_ERRORES != 0
   if(n_bits<=1) return 1;
#endif
   if(n_bits==2){// Menor desplazamiento
    dto1=dto&(dto<<1);
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto1;
    //primera parte de desplazamiento
    _F_MAP(map,0,0,m,m,dto_suma,dir_suma);
    _F_MAP(map,1,0,0,m,dto_suma,dir_suma);
    _F_MAP(map,2,0,0,0,dto_suma,dir);
    _F_MAP(map,3,0,m,m,dto_suma,dir_suma);
    //borra £ltimo bit
    _F_MAP(map,1,0,0,m,spc_dato,dir_suma|dto1);
    
    //segunda parte de desplazamiento
    _F_MAP(map,0,0,m,m,dto_suma,dir);
    _F_MAP(map,1,0,0,m,dto_suma,dir);
    _F_MAP(map,2,0,0,0,dto_suma,dir_suma);
    //no selecciona el £ltimo bit, no puede tener uno
    _F_MAP(map,0,0,m,m,spc_dato,dir_suma|dto1);
    
    _F_MAP(map,3,0,m,m,dto_suma,dir);

    return 0;
   }

   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto
   primer_uno=MAPU_primer_uno_de_dato(dto);

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

#if UN_SALTO_EN_CASCADA_MAP != 1   
   q=MAP_busca_salto_multiple_descendente(primer_uno,dir_aux2);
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
#else
   q=0;
#endif

   if(q==0){//el desplazamiento se divide en dos partes
    MAPLU_desplazamiento_a_la_derecha_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    MAPLU_desplazamiento_a_la_derecha_pot2(
           map,spc_dato,dto,dir,m,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir_suma);
   _F_MAP(map,1,0,0,m,dto_suma,dir_suma);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_suma,dir,dto_suma,primer_uno);
   _F_MAP(map,2,salto,0,0,dto_suma,dir);
   _F_MAP(map,3,salto,m,m,dto_suma,dir_suma);
    //borra £ltimos bits
    _F_MAP(map,1,0,0,m,spc_dato|dto_resto,dir_suma|dto_aux);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,m,m,dto_suma,dir);
   _F_MAP(map,1,0,0,m,dto_suma,dir);
   _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    //no selecciona primeros bits, no pueden tener uno
    _F_MAP(map,0,0,m,m,spc_dato|dto_resto,dir_suma|dto_aux);

   _F_MAP(map,3,salto,m,m,dto_suma,dir);

   return 0;
}

/* Desplazamiento de un bit a la derecha, sin auxiliar
*/
int MAPLUSE_desplazamiento_a_la_derecha(MAP *map,    // puntero del bloque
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
    _n_bits&=~ultimo_uno_n_bits;
    MAPLUSE_desplazamiento_a_la_derecha_pot2(
           map,spc_dato,dto1,dir,m1,ultimo_uno_n_bits);
    if(_n_bits<=2) break;
    do{
       ultimo_uno_n_bits>>=1;
      }while(!(_n_bits&ultimo_uno_n_bits));
   }
#endif

   if(_n_bits){
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;

    for(i=0;i<_n_bits;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,m1,m1,dto,dir);
     _F_MAP(map,1,0, 0,m1,dto,dir);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir,dir_suma,dto,primer_uno);
     _F_MAP(map,2,salto,0,0,dto,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir,dto,primer_uno);
     _F_MAP(map,3,salto,m1,m1,dto,dir);
     //borra £ltimo bit
     _F_MAP(map,1,0, 0,m1,spc_dato,dir|dto1);
    }
   }

   return 0;
}

/* Desplazamiento de bits a la derecha, con auxiliar
*/
int MAPOLU_desplazamiento_a_la_derecha(MAP *map,    // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1,    // auxiliar
        int n_bits)                 // cantidad de bits desplazados
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   int salto;
   unsigned int ultimo_uno_n_bits;
   unsigned int dto_aux,dir_aux,aux;
   unsigned int dto_suma,dir_suma;
   int _n_bits;

   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_DESP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_DESP|MAP_ERR_FD_DISTINTO;//O

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_DESP|MAP_ERR_FD_NO_UNIFORME;//U
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   if(!(dto1&1)){//datos con bits separados
    aux=MAPU_primer_uno_de_dato(dto1)-1;
    if((dir1&aux)==0){//E
     return MAPLUSE_desplazamiento_a_la_derecha(
                     map,spc_dato,spc_dir,a,n_bits);
    }
    else if(dir1==aux){//I
     // Falta completar
     return -10;
    }
    else{
     // Falta completar
     return -10;
    }
   }
   // Datos con bits juntos, un bit por celda

   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   if(m1==m2) return MAP_ERR_DESP|MAP_ERR_SP_SUPERPOSICION;
#endif

   _n_bits=n_bits;
   ultimo_uno_n_bits=MAP_ultimo_uno_de_dato(n_bits);
   
   while(ultimo_uno_n_bits>1){
    _n_bits&=~ultimo_uno_n_bits;
    MAPLU_desplazamiento_a_la_derecha_pot2(
           map,spc_dato,dto1,dir,m1,ultimo_uno_n_bits);
    if(_n_bits<=1) break;
    do{
       ultimo_uno_n_bits>>=1;
      }while(!(_n_bits&ultimo_uno_n_bits));
   }

   if(_n_bits){// se utiliza auxiliar.
    // Desplazamiento de un bit para datos en celdas consecutivas.
    aux=dto<<1;
    dto_aux=dto&aux;
    dir_aux=dto&(~aux);
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto_aux;

    //borra auxiliar
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m2,dto,dir);
    
    _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma);
    _F_MAP(map,1,0, 0,m1,dto_suma,dir_suma);
    _F_MAP(map,3,0,m2,m2,dto_suma,dir);
    
    _F_MAP(map,0,0,m1,m1,dto_suma,dir);
    _F_MAP(map,1,0, 0,m1,dto_suma,dir);
    _F_MAP(map,3,0,m1,m1,dto_suma,dir_suma);
    //borra £ltimo bit
    _F_MAP(map,1,0, 0,m1,spc_dato,dir_suma|dto_aux);

    _F_MAP(map,0,0,m2,m2,dto_suma,dir);
    _F_MAP(map,1,0,m1,m1,dto_suma,dir);
   }

   return 0;
}


/* Desplazamiento de un bit a la derecha, sin auxiliar
cmds: con mantenimiento de signo
*/
int MAPLUS_desplazamiento_a_la_derecha_cmds(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        int n_bits)                 // cantidad de bits desplazados
{
   unsigned int dto1,dir1,dto,dir,m1,dto_penultimo;
   int salto;
   int i;
   unsigned int primer_uno,_primer_uno,dir_aux;
   unsigned int dir_suma,dto_suma;
   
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

   if(n_bits){
    dto_penultimo=dto1&(dto1<<1);
    primer_uno=dto1&(~(dto1<<1));
    _primer_uno=MAP_primer_uno_de_dato(spc_dato);
    dir_aux=primer_uno>>1;
    dir_suma=dir+dir_aux;
    dto_suma=spc_dato|dto;
    dir_suma&=~dto_suma;

    for(i=0;i<n_bits;i++){
     // Desplaza de a un bit
     _F_MAP(map,0,0,m1,m1,dto,dir);
     _F_MAP(map,1,0, 0,m1,dto,dir);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir,dir_suma,dto,primer_uno);
     _F_MAP(map,2,salto,0,0,dto,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir,dto,primer_uno);
     _F_MAP(map,3,salto,m1,m1,dto,dir);
     //borra £ltimo bit
     _F_MAP(map,1,0, 0,m1,spc_dato,dir|dto1);
     //corrige el signo
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir|dto_penultimo,dir|dto1,spc_dato,_primer_uno);
     _F_MAP(map,7,salto,m1,m1,spc_dato,dir|dto1);
    }
   }

   return 0;
}

/* Expande el bit de signo
*/
int MAPOLUE_expande_el_bit_de_signo(MAP *map,    // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1,    // auxiliar
        int pos)                    // posici¢n del bit de signo
{
   int j;
   unsigned int dto1,dir1,dto,dir,m1,m2;
   unsigned int dto_izq1,dto_izq,dir_izq,dir_izq2;
   unsigned int dir_pos;
   int salto;
   unsigned int ultimo_uno_n_bits;
   unsigned int dto_aux,dir_aux,aux;
   unsigned int dto_suma,dir_suma;
   unsigned int primer_uno,_primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_DESP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_DESP|MAP_ERR_FD_DISTINTO;//O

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
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_DESP|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   if(m1==m2) return MAP_ERR_DESP|MAP_ERR_SP_SUPERPOSICION;
#endif
   // borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);
   // deselecciona todos
   _F_MAP(map,0,0,m2,m2,dto,dir);

   MAPU_incremento_de_dir(&dir_pos,dto1,pos);
   _F_MAP(map,0,0,m1,m1,spc_dato,dir|dir_pos);
   _F_MAP(map,1,0,m2,m2,spc_dato,dir|dir_pos);

   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq1=dto1&(dto1<<1);
   dir_izq=dto1&(~dto_izq1);
   dto_izq=dto_izq1|spc_dato;
   if(dto_izq1) primer_uno=MAPU_primer_uno_de_dato(dto_izq1);
   else         primer_uno=MAP_primer_uno_de_dato(spc_dato);
   
   dir_izq2=dir_izq<<1;

   j=0;
#if UN_SALTO_EN_CASCADA_MAP == 1
   j=dir_izq;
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
    _F_MAP(map,7,0,m2,m2,spc_dato|dto_aux,dir|dir_aux);
    aux>>=1;
    dto_aux=dto1&(~aux);
   }
#else
   //primer desplazamiento
   j=dir_izq;
   dir_suma=dir|dir_izq2;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto,m2,m2,dto_izq,dir_suma);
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
    _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma);
    dto_aux=dto1&(dto_aux<<1);
   }
   //borra el primer bit
   _F_MAP(map,0,0, 0, 0,spc_dato,dir);
   _F_MAP(map,1,0, 0,m2,spc_dato,dir);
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
    _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma);
    aux>>=1;
    dto_aux=dto1&(~aux);
   }
#endif

   //termina
   _F_MAP(map,1,0,m1,m1,dto,dir);

   return 0;
}

/* Expande el bit de signo
cdym: con dato y m†scara
*/
int MAPOLUE_expande_el_bit_de_signo_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m†scara de operando
        unsigned int m2,            // m†scara de auxiliar
        int pos)                    // posici¢n del bit de signo
{
   int j;
   unsigned int dto;
   unsigned int dto_izq1,dto_izq,dir_izq,dir_izq2;
   unsigned int dir_pos;
   int salto;
   unsigned int ultimo_uno_n_bits;
   unsigned int dto_aux,dir_aux,aux;
   unsigned int dto_suma,dir_suma;
   unsigned int primer_uno,_primer_uno;

   dto=dto1|spc_dato;

   // borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);
   // deselecciona todos
   _F_MAP(map,0,0,m2,m2,dto,dir);

   MAPU_incremento_de_dir(&dir_pos,dto1,pos);
   _F_MAP(map,0,0,m1,m1,spc_dato,dir|dir_pos);
   _F_MAP(map,1,0,m2,m2,spc_dato,dir|dir_pos);

   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq1=dto1&(dto1<<1);
   dir_izq=dto1&(~dto_izq1);
   dto_izq=dto_izq1|spc_dato;
   if(dto_izq1) primer_uno=MAPU_primer_uno_de_dato(dto_izq1);
   else         primer_uno=MAP_primer_uno_de_dato(spc_dato);
   
   dir_izq2=dir_izq<<1;

   j=0;
#if UN_SALTO_EN_CASCADA_MAP == 1
   j=dir_izq;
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
    _F_MAP(map,7,0,m2,m2,spc_dato|dto_aux,dir|dir_aux);
    aux>>=1;
    dto_aux=dto1&(~aux);
   }
#else
   //primer desplazamiento
   j=dir_izq;
   dir_suma=dir|dir_izq2;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir_suma,dto_izq,primer_uno);
   _F_MAP(map,7,salto,m2,m2,dto_izq,dir_suma);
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
    _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma);
    dto_aux=dto1&(dto_aux<<1);
   }
   //borra el primer bit
   _F_MAP(map,0,0, 0, 0,spc_dato,dir);
   _F_MAP(map,1,0, 0,m2,spc_dato,dir);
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
    _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma);
    aux>>=1;
    dto_aux=dto1&(~aux);
   }
#endif

   //termina
   _F_MAP(map,1,0,m1,m1,dto,dir);

   return 0;
}

/* Desplazamiento de n bits a la derecha, sin auxiliar
cmds: con mantenimiento de signo
*/
int MAPLUSE_desplazamiento_a_la_derecha_cmds(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1,    // auxiliar
        int n_bits)                 // cantidad de bits desplazados
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   int salto;
   int i,pos;
   unsigned int primer_uno,ultimo_uno_n_bits,dir_aux;
   unsigned int dir_suma;
   int _n_bits;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_DESP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_DESP|MAP_ERR_FD_DISTINTO;//O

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
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   if(m1==m2) return MAP_ERR_DESP|MAP_ERR_SP_SUPERPOSICION;
#endif

   _n_bits=n_bits;
#if UN_SALTO_EN_CASCADA_MAP != 1
   ultimo_uno_n_bits=MAP_ultimo_uno_de_dato(_n_bits);
   
   while(ultimo_uno_n_bits>2){
    _n_bits&=~ultimo_uno_n_bits;
    MAPLUSE_desplazamiento_a_la_derecha_pot2(
           map,spc_dato,dto1,dir,m1,ultimo_uno_n_bits);
    if(_n_bits<=2) break;
    do{
       ultimo_uno_n_bits>>=1;
      }while(!(_n_bits&ultimo_uno_n_bits));
   }
#endif

   if(_n_bits){
    primer_uno=dto1&(~(dto1<<1));
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;

    for(i=0;i<_n_bits;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,m1,m1,dto,dir);
     _F_MAP(map,1,0, 0,m1,dto,dir);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir,dir_suma,dto,primer_uno);
     _F_MAP(map,2,salto,0,0,dto,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir,dto,primer_uno);
     _F_MAP(map,3,salto,m1,m1,dto,dir);
     //borra £ltimo bit
     _F_MAP(map,1,0, 0,m1,spc_dato,dir|dto1);
    }
   }
   
   // Si el desplazamiento es mayor al tama§o del dato, el signo se pierde
   pos=a->tam-1-n_bits;
   if(pos>=0)
    MAPOLUE_expande_el_bit_de_signo_cdym(map,spc_dato,dto1,dir,m1,m2,pos);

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

   dto=0x78;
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
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],151);
//   escribe_dato_distribuido(map,0,0,fd[0]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-1);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],151);
//   escribe_dato_distribuido(map,0,0,fd[1]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[1],-148);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[2],-62.615);
//   escribe_dato_distribuido(map,0,0,fd[2]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[2],-62.615);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[3],-15.615);
//   escribe_dato_distribuido(map,0,0,fd[3]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[3],-15.615);
   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

/*****************************/

   /*********************************************/
   activa_proceso=MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN;
   /*********************************************/

/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLU_desplazamiento_a_la_izquierda");
   //MAPOLU_desplazamiento_a_la_izquierda(MAP *map,    // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando
   //     MAP_FORMATO_DE_DATO *x1,    // auxiliar
   //     int n_bits)                 // cantidad de bits desplazados
   i=MAPOLU_desplazamiento_a_la_izquierda(map,0,0,fd[0],fd[1],10);
   imprime_cadena(" Fin de MAPOLU_desplazamiento_a_la_iz");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLU_desplazamiento_a_la_derecha");
   //MAPOLU_desplazamiento_a_la_derecha(MAP *map,    // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando
   //     MAP_FORMATO_DE_DATO *x1,    // auxiliar
   //     int n_bits)                 // cantidad de bits desplazados
   i=MAPOLU_desplazamiento_a_la_derecha(map,0,0,fd[0],fd[1],8);
   imprime_cadena(" Fin de MAPOLU_desplazamiento_a_la_d");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/


/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_desplazamiento_a_la_izda_pot2");
   //MAPLUSE_desplazamiento_a_la_izquierda_pot2(MAP *map, // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int dto,           // dato
   //     unsigned int dir,           // direcci¢n
   //     unsigned int m,             // m†scara
   //     int n_bits)
   i=MAPLUSE_desplazamiento_a_la_izquierda_pot2(
              map,0,0x1e,0,1,1);
   imprime_cadena(" Fin de MAPLUSE_desplazamiento_a_la_iz_pot2");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_desplazamiento_a_la_der_pot2");
   //MAPLUSE_desplazamiento_a_la_derecha_pot2(MAP *map, // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int dto,           // dato
   //     unsigned int dir,           // direcci¢n
   //     unsigned int m,             // m†scara
   //     int n_bits)
   i=MAPLUSE_desplazamiento_a_la_derecha_pot2(
              map,0,0x1e,0,1,1);
   imprime_cadena(" Fin de MAPLUSE_desplazamiento_a_la_de_pot2");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLU_desplazamiento_a_la_der_ca1_p2");
   //MAPLUSE_desplazamiento_a_la_derecha_ca1_pot2(MAP *map, // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int dto,           // dato
   //     unsigned int dir,           // direcci¢n
   //     unsigned int m,             // m†scara
   //     int n_bits)
   i=MAPLU_desplazamiento_a_la_derecha_ca1_pot2(
              map,0,0x1e,1,1,1);
   imprime_cadena(" Fin de MAPLU_desplnto_a_la_de_ca1_p2");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUS_desplazamiento_a_la_derecha_cmds");
   //MAPLUS_desplazamiento_a_la_derecha_cmds(MAP *map,// puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando
   //     int n_bits)                 // cantidad de bits desplazados
   i=MAPLUS_desplazamiento_a_la_derecha_cmds(
              map,0,0,fd[0],4);
   imprime_cadena(" Fin de MAPLUS_desp_a_la_derecha_cmds   ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUE_expande_el_bit_de_signo        ");
   //MAPOLUE_expande_el_bit_de_signo(MAP *map,    // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando
   //     MAP_FORMATO_DE_DATO *x1,    // auxiliar
   //     int pos)                    // posici¢n del bit de signo
   i=MAPOLUE_expande_el_bit_de_signo(map,0,0,fd[0],fd[1],8);
   imprime_cadena(" Fin de MAPOLUE_expande_el_bit_de_signo ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

