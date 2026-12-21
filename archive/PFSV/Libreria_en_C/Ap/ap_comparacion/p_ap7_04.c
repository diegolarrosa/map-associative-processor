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


/* Anula las funciones de comparación definidas en 'mapfap' */
#define DEFINE_FUNCIONES_PARA_LA_COMPARACION_MAP



//Cambia la configuraci¢n
#include "cmap_01.h"
//#include "cmap_02.h"

#include<map/map2.c>
#include "map/ap/mapext.c"
//#include "mapext.c"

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
   printf("N§ de instr:%4d",vg_numero_de_instruccion);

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

E:   Funciona s¢lo si los datos est n ubicados en la primer celda

UBICACIàN ESPECIAL:
                   posici¢n = 4 x 2 = 8
                  ³                  posici¢n = 4 x 0 = 0
                                   
 --------------------------------------
 | Û Û Û °  Û Û Û °  Û Û Û °  Û Û Û ° |
 |                                    |
 --------------------------------------

UBICACIàN NO ESPECIAL:
                 posici¢n = 4 x 2 + 1 = 9
                ³                  posici¢n = 4 x 0 + 1 = 1
                                 
 --------------------------------------
 | Û Û ° Û  Û Û ° Û  Û Û ° Û  Û Û ° Û |
 |                                    |
 --------------------------------------

-----------------------------------------------------------------------

I:   Funciona s¢lo si los datos est n ubicados en la £ltima celda

UBICACIàN ESPECIAL INVERSA:
             posici¢n = 4 x 2 + 3 = 11
            ³                  posici¢n = 4 x 0 + 3 = 3
                             
 --------------------------------------
 | ° Û Û Û  ° Û Û Û  ° Û Û Û  ° Û Û Û |
 |                                    |
 --------------------------------------

UBICACIàN NO ESPECIAL INVERSA:
                 posici¢n = 4 x 2 + 1 = 9
                ³                  posici¢n = 4 x 0 + 1 = 1
                                 
 --------------------------------------
 | Û Û ° Û  Û Û ° Û  Û Û ° Û  Û Û ° Û |
 |                                    |
 --------------------------------------
*/


//DE COMPLEMENTO A UNO A COMPLEMENTO A DOS
int _MAPOLUE_de_complemento_a_1_a_complemento_a_2(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // dirección de la distribuci¢n compleja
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
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return -5;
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














/* Cambia la transformaci¢n del cero, para n£meros en complemento a uno
*/
#ifndef MAP_ACTIVA_TRANSFORMACION_DEL_CERO_POSITIVO
 #define MAP_ACTIVA_TRANSFORMACION_DEL_CERO_POSITIVO   1
#endif


/* Comparaci¢n de todos los bits del dato, con saltos en cascada
potencia de dos.

Utilidad:
- Transformaci¢n del cero
- B£squeda
*/
/*
- Si todos los bits poseen uno, el primer bit queda en uno
- Si al menos un bit posee cero, el primer bit cambia a cero
*/
int MAPLUE_compara_todos_unos_descendente(MAP *map,// puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso)
{
   unsigned int dto_aux,dir_aux;
   int salto;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_paso;
   unsigned int primer_uno;

   dir_aux=primer_paso=dto1&(~(dto1<<1));
   dto_aux=dto1;

   do{
    dto_aux=dto1&(dto_aux<<1);
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto_aux;
    if(primer_paso==dir_aux){
     if(seleccion_de_proceso&MAP_SEL_P_INICIO){
     _F_MAP(map,0,0, 0, m,dto_suma,dir_suma);
     }
    }
    else _F_MAP(map,0,0, 0, m,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,3,salto, 0, m,dto_suma,dir);

    dir_aux<<=1;
   }while(dto_aux!=0);

   return 0;
}

/*
- Si todos los bits poseen cero, el primer bit queda en cero
- Si al menos un bit posee uno, el primer bit cambia a uno
*/
int MAPLUE_compara_todos_ceros_descendente(MAP *map,// puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso)
{
   unsigned int dto_aux,dir_aux;
   int salto;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_paso;
   unsigned int primer_uno;

   dir_aux=primer_paso=dto1&(~(dto1<<1));
   dto_aux=dto1;

   do{
    dto_aux=dto1&(dto_aux<<1);
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto_aux;
    if(primer_paso==dir_aux){
     if(seleccion_de_proceso&MAP_SEL_P_INICIO){
     _F_MAP(map,0,0, m, m,dto_suma,dir_suma);
     }
    }
    else _F_MAP(map,0,0, m, m,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,3,salto, m, m,dto_suma,dir);

    dir_aux<<=1;
   }while(dto_aux!=0);

   return 0;
}

/*
- Si todos los bits poseen uno, el £ltimo bit queda en uno
- Si al menos un bit posee cero, el £ltimo bit cambia a cero
*/
int MAPLUI_compara_todos_unos_ascendente(MAP *map,// puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso)
{
   unsigned int dto_aux,dir_aux,dir_aux_ant,dto_aux2;
   int salto;
   unsigned int ultimo_bit,dto_completo;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_paso;
   unsigned int primer_uno;

   ultimo_bit=dto1&(~(dto1>>1));
   dto_completo=(ultimo_bit<<1)-1;

   dto_aux2=dto1;
   dir_aux=dir_aux_ant=primer_paso=dto_completo&(~dto_aux2);
   dto_aux2<<=1;

   do{
    dto_aux=dto1&dto_aux2;
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    dto_suma=spc_dato|dto_aux;
    if(primer_paso==dir_aux){
     if(seleccion_de_proceso&MAP_SEL_P_INICIO){
     _F_MAP(map,0,0, 0, m,dto_suma,dir|dir_aux);
     }
    }
    else _F_MAP(map,0,0, 0, m,dto_suma,dir|dir_aux);
    dir_aux=dto_completo&(~dto_aux2);
    dir_suma=dir|dir_aux;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux_ant,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto, 0, m,dto_suma,dir_suma);

    dir_aux_ant=dir_aux;
    dto_aux2<<=1;
   }while(dto_aux!=0);

   return 0;
}

/*
- Si todos los bits poseen cero, el £ltimo bit queda en cero
- Si al menos un bit posee uno, el £ltimo bit cambia a uno
*/
int MAPLUI_compara_todos_ceros_ascendente(MAP *map,// puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso)
{
   unsigned int dto_aux,dir_aux,dir_aux_ant,dto_aux2;
   int salto;
   unsigned int ultimo_bit,dto_completo;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_paso;
   unsigned int primer_uno;

   ultimo_bit=dto1&(~(dto1>>1));
   dto_completo=(ultimo_bit<<1)-1;

   dto_aux2=dto1;
   dir_aux=dir_aux_ant=primer_paso=dto_completo&(~dto_aux2);
   dto_aux2<<=1;

   do{
    dto_aux=dto1&dto_aux2;
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    dto_suma=spc_dato|dto_aux;
    if(primer_paso==dir_aux){
     if(seleccion_de_proceso&MAP_SEL_P_INICIO){
     _F_MAP(map,0,0, m, m,dto_suma,dir|dir_aux);
     }
    }
    else _F_MAP(map,0,0, m, m,dto_suma,dir|dir_aux);
    dir_aux=dto_completo&(~dto_aux2);
    dir_suma=dir|dir_aux;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux_ant,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto, m, m,dto_suma,dir_suma);

    dir_aux_ant=dir_aux;
    dto_aux2<<=1;
   }while(dto_aux!=0);

   return 0;
}



/* Rellena con unos a partir del £ltimo uno

Utilidad:
- Comparaci¢n
*/
int MAPLUI_rellena_con_unos_ultimo_uno(MAP *map,  // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso)
{
   unsigned int dto_aux,dir_aux,dir_aux_ant,dto_aux2;
   int salto;
   unsigned int ultimo_bit,dto_completo;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_paso;
   unsigned int primer_uno;

   ultimo_bit=dto1&(~(dto1>>1));
   dto_completo=(ultimo_bit<<1)-1;

   dto_aux2=dto1;
   dir_aux=dir_aux_ant=primer_paso=dto_completo&(~dto_aux2);
   dto_aux2<<=1;
   dto_aux=dto1&dto_aux2;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   while(dto_aux!=0){
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    dto_suma=spc_dato|dto_aux;
    if(primer_paso==dir_aux){
     if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
     _F_MAP(map,0,0, m, m,dto_suma,dir|dir_aux);
     }
    }
    else _F_MAP(map,0,0, m, m,dto_suma,dir|dir_aux);
    dir_aux=dto_completo&(~dto_aux2);
    dir_suma=dir|dir_aux;
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux_ant,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,3,salto, m, m,dto_suma,dir_suma);

    dir_aux_ant=dir_aux;
    dto_aux2<<=1;
    dto_aux=dto1&dto_aux2;
   }
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   dto_aux2=~dto1;
   dto_aux=dto1&dto_aux2;
   dir_aux=dir_aux_ant=primer_paso=dto_completo;
   while(dto_aux!=dto1){
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    dto_suma=spc_dato|dto_aux;
    if(primer_paso==dir_aux){
     if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
     _F_MAP(map,0,0, m, m,dto_suma,dir|dir_aux);
     }
    }
    else _F_MAP(map,0,0, m, m,dto_suma,dir|dir_aux);
    dir_aux>>=1;
    dir_suma=dir|dir_aux;
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux_ant,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,3,salto, m, m,dto_suma,dir_suma);

    dir_aux_ant=dir_aux;
    dto_aux2>>=1;
    dto_aux=dto1&dto_aux2;
   }
   }

   return 0;
}


/* Transforma el cero positivo en cero negativo, para datos en
COMPLEMENTO A UNO
*/
int MAPOLUE_transforma_el_cero_positivo_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);
   //copia
   _F_MAP(map,0,0,m1,m1,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);
   //se necesita la copia previa con unos
   MAPLUE_compara_todos_ceros_descendente(map,spc_dato,dto1,m2,dir,0x0);
   _F_MAP(map,0,0, 0,m2,spc_dato,dir);
   MAPUE_expansion(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m1,m1,dto,dir);

   return 0;
}


/* Transforma el cero negativo en cero positivo, para datos en
COMPLEMENTO A UNO
*/
int MAPOLUE_transforma_el_cero_negativo_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar (con unos)
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);
   //copia
   _F_MAP(map,0,0, 0,m1,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);
   //se necesita la copia previa con ceros
   MAPLUE_compara_todos_unos_descendente(map,spc_dato,dto1,m2,dir,0x0);
   _F_MAP(map,0,0,m2,m2,spc_dato,dir);
   MAPUE_expansion(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0, 0,m1,dto,dir);

   return 0;
}



/* Transforma el cero positivo en cero negativo, para datos en
COMPLEMENTO A UNO, y ubicaci¢n especial inversa
*/
int MAPOLUI_transforma_el_cero_positivo_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   //I
   if(MAP_controla_ubicacion_inv_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_I;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);
   //copia
   _F_MAP(map,0,0,m1,m1,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);
   //se necesita la copia previa con unos
   MAPLUI_compara_todos_ceros_ascendente(map,spc_dato,dto1,m2,dir,0x0);
   _F_MAP(map,0,0, 0,m2,spc_dato,dir|dto1);
   MAPUI_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m1,m1,dto,dir);

   return 0;
}

/* Transforma el cero negativo en cero positivo, para datos en
COMPLEMENTO A UNO, y ubicaci¢n especial inversa
*/
int MAPOLUI_transforma_el_cero_negativo_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   //I
   if(MAP_controla_ubicacion_inv_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_I;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar (con unos)
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);
   //copia
   _F_MAP(map,0,0, 0,m1,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);
   //se necesita la copia previa con ceros
   MAPLUI_compara_todos_unos_ascendente(map,spc_dato,dto1,m2,dir,0x0);
   _F_MAP(map,0,0,m2,m2,spc_dato,dir|dto1);
   MAPUI_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0, 0,m1,dto,dir);

   return 0;
}



/* Igual en complemento a dos, para datos
con orden especial
- Si el primer bit de 'r' es cero ---> datos iguales
- Si el primer bit de 'r' es uno  ---> datos distintos
*/
int MAPOLUE_igual_c2(MAP *map,      // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // auxiliar
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3, m4;
   int salto;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1   
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif
   
   m4=m1|m2;
   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);

   _F_MAP(map,0,0, 0,m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   _F_MAP(map,0,0,m4,m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);

   MAPLUE_compara_todos_ceros_descendente(map,spc_dato,dto1,m3,dir,0x7);

   return 0;
}

/* Igual en complemento a uno
- Si el primer bit de 'r' es cero ---> datos iguales
- Si el primer bit de 'r' es uno  ---> datos distintos
*/
int MAPOLUE_igual_c1(MAP *map,      // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // auxiliar
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3, m4;
   int salto;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1   
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m1|m2;

#if MAP_ACTIVA_TRANSFORMACION_DEL_CERO_POSITIVO == 1
   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   MAPOLUE_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,a,r);
   }
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   MAPOLUE_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,b,r);
   }
#else
   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   MAPOLUE_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,a,r);
   }
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   MAPOLUE_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,b,r);
   }
#endif

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);

   _F_MAP(map,0,0, 0,m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   _F_MAP(map,0,0,m4,m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);

   MAPLUE_compara_todos_ceros_descendente(map,spc_dato,dto1,m3,dir,0x7);

   return 0;
}


/* Igual en complemento a dos, para datos
con orden especial inverso
- Si el £ltimo bit de 'r' es cero ---> datos iguales
- Si el £ltimo bit de 'r' es uno  ---> datos distintos
*/
int MAPOLUI_igual_c2(MAP *map,      // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // auxiliar
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3, m4;
   int salto;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   //I
   if(MAP_controla_ubicacion_inv_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_I;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1   
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m1|m2;
   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);

   _F_MAP(map,0,0, 0,m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   _F_MAP(map,0,0,m4,m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);

   MAPLUI_compara_todos_ceros_ascendente(map,spc_dato,dto1,m3,dir,0x7);

   return 0;
}

/* Igual en complemento a uno
- Si el £ltimo bit de 'r' es cero ---> datos iguales
- Si el £ltimo bit de 'r' es uno  ---> datos distintos
*/
int MAPOLUI_igual_c1(MAP *map,      // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // auxiliar
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3, m4;
   int salto;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   //I
   if(MAP_controla_ubicacion_inv_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_I;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1   
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m1|m2;

#if MAP_ACTIVA_TRANSFORMACION_DEL_CERO_POSITIVO == 1
   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   MAPOLUI_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,a,r);
   }
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   MAPOLUI_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,b,r);
   }
#else
   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   MAPOLUI_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,a,r);
   }
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   MAPOLUI_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,b,r);
   }
#endif

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);

   _F_MAP(map,0,0, 0,m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   _F_MAP(map,0,0,m4,m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);

   MAPLUI_compara_todos_ceros_ascendente(map,spc_dato,dto1,m3,dir,0x7);

   return 0;
}


/* Menor o igual en m¢dulo

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' menor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' menor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'

cdym: con dato y m scara
*/
int MAPOLUI_menor_o_igual_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // operando 1
        unsigned int m2,            // operando 2
        unsigned int m3,            // auxiliar 1
        unsigned int m4)            // auxiliar 2
{
   unsigned int dto, m5,m6,m7;
   int salto;
   unsigned int dir_suma;
   unsigned int m_suma1,m_suma2;

   dto=dto1|spc_dato;

   m5=m3|m4;
   m6=m1|m2;
   m7=m1|m2|m3;
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);

   //   PROCESO DE 'r1'
   _F_MAP(map,0,0,m2,m6,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_INICIO);
   //borra £ltimo bit
   dir_suma=dir|dto1;
   _F_MAP(map,0,0, 0, 0,spc_dato,dir_suma);
   _F_MAP(map,1,0, 0,m3,spc_dato,dir_suma);

   _F_MAP(map,0,0,m2,m6,spc_dato,dir_suma);
   _F_MAP(map,1,0,m3,m3,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_FIN);

   //   PROCESO DE 'r2'
   _F_MAP(map,0,0,m1,m7,dto,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_INICIO);

   _F_MAP(map,0,0,m1,m7,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_FIN);
           
   return 0;
}

/* Menor o igual en complemento a dos

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' menor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' menor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'

cdym: con dato y m scara
*/
int MAPOLUI_menor_o_igual_c2_cdym(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto1,          // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // operando 1
        unsigned int m2,            // operando 2
        unsigned int m3,            // auxiliar 1
        unsigned int m4)            // auxiliar 2
{
   unsigned int dto, m5,m6,m7;
   int salto;
   unsigned int dir_suma;
   unsigned int m_suma1,m_suma2;

   dto=dto1|spc_dato;

   m5=m3|m4;
   m6=m1|m2;
   m7=m1|m2|m3;

   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);

   //   PROCESO DE 'r1'
   _F_MAP(map,0,0,m2,m6,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_INICIO);
   //borra £ltimo bit
   dir_suma=dir|dto1;
   _F_MAP(map,0,0, 0, 0,spc_dato,dir_suma);
   _F_MAP(map,1,0, 0,m3,spc_dato,dir_suma);

   _F_MAP(map,0,0,m1,m6,spc_dato,dir_suma);
   _F_MAP(map,1,0,m3,m3,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_FIN);

   //   PROCESO DE 'r2'
   _F_MAP(map,0,0,m1,m7,dto,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_INICIO);

   _F_MAP(map,0,0,m2,m7,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_FIN);
           
   return 0;
}

/* Menor o igual en complemento a dos

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' menor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' menor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'
*/
int MAPOLUI_menor_o_igual_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,     // dato de la distribuci¢n compleja
        unsigned int spc_dir,      // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,    // operando 1
        MAP_FORMATO_DE_DATO *b,    // operando 2
        MAP_FORMATO_DE_DATO *r1,   // resultado 1
        MAP_FORMATO_DE_DATO *r2)   // resultado 2
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6,m7;
   int salto;
   unsigned int dir_suma;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r1)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r2)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
   if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   //I
   if(MAP_controla_ubicacion_inv_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_I;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(r2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1   
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m3|m4;
   m6=m1|m2;
   m7=m1|m2|m3;
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);

   //   PROCESO DE 'r1'
   _F_MAP(map,0,0,m2,m6,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_INICIO);
   //borra £ltimo bit
   dir_suma=dir|dto1;
   _F_MAP(map,0,0, 0, 0,spc_dato,dir_suma);
   _F_MAP(map,1,0, 0,m3,spc_dato,dir_suma);

   _F_MAP(map,0,0,m1,m6,spc_dato,dir_suma);
   _F_MAP(map,1,0,m3,m3,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_FIN);

   //   PROCESO DE 'r2'
   _F_MAP(map,0,0,m1,m7,dto,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_INICIO);

   _F_MAP(map,0,0,m2,m7,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_FIN);
           
   return 0;
}

/* Menor o igual en complemento a uno

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' menor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' menor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'
*/
int MAPOLUI_menor_o_igual_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,     // dato de la distribuci¢n compleja
        unsigned int spc_dir,      // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,    // operando 1
        MAP_FORMATO_DE_DATO *b,    // operando 2
        MAP_FORMATO_DE_DATO *r1,   // resultado 1
        MAP_FORMATO_DE_DATO *r2,   // resultado 2
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6,m7;
   int salto;
   unsigned int dir_suma;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r1)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r2)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   //I
   if(MAP_controla_ubicacion_inv_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_I;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(r2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1   
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m3|m4;
   m6=m1|m2;
   m7=m1|m2|m3;

#if MAP_ACTIVA_TRANSFORMACION_DEL_CERO_POSITIVO == 1
   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   MAPOLUI_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,a,r1);
   }
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   MAPOLUI_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,b,r1);
   }
#else
   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   MAPOLUI_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,a,r1);
   }
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   MAPOLUI_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,b,r1);
   }
#endif

   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);

   //   PROCESO DE 'r1'
   _F_MAP(map,0,0,m2,m6,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_INICIO);
   //borra £ltimo bit
   dir_suma=dir|dto1;
   _F_MAP(map,0,0, 0, 0,spc_dato,dir_suma);
   _F_MAP(map,1,0, 0,m3,spc_dato,dir_suma);

   _F_MAP(map,0,0,m1,m6,spc_dato,dir_suma);
   _F_MAP(map,1,0,m3,m3,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_FIN);

   //   PROCESO DE 'r2'
   _F_MAP(map,0,0,m1,m7,dto,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_INICIO);

   _F_MAP(map,0,0,m2,m7,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_FIN);
           
   return 0;
}



/* Mayor o igual en complemento a dos

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' mayor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' mayor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'
*/
int MAPOLUI_mayor_o_igual_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,     // dato de la distribuci¢n compleja
        unsigned int spc_dir,      // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,    // operando 1
        MAP_FORMATO_DE_DATO *b,    // operando 2
        MAP_FORMATO_DE_DATO *r1,   // resultado 1
        MAP_FORMATO_DE_DATO *r2)   // resultado 2
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6,m7;
   int salto;
   unsigned int dir_suma;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r1)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r2)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
   if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   //I
   if(MAP_controla_ubicacion_inv_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_I;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(r2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1   
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m3|m4;
   m6=m1|m2;
   m7=m1|m2|m3;
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);

   //   PROCESO DE 'r1'
   _F_MAP(map,0,0,m1,m6,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_INICIO);
   //borra £ltimo bit
   dir_suma=dir|dto1;
   _F_MAP(map,0,0, 0, 0,spc_dato,dir_suma);
   _F_MAP(map,1,0, 0,m3,spc_dato,dir_suma);

   _F_MAP(map,0,0,m2,m6,spc_dato,dir_suma);
   _F_MAP(map,1,0,m3,m3,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_FIN);

   //   PROCESO DE 'r2'
   _F_MAP(map,0,0,m2,m7,dto,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_INICIO);

   _F_MAP(map,0,0,m1,m7,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_FIN);
           
   return 0;
}

/* Mayor o igual en complemento a uno

Para el primer bit de r1 y r2
- Si r2[0] es cero --------------------> 'a' mayor o igual que 'b'
- Si r1[0] es uno y r2[0] es cero -----> 'a' mayor que 'b'
- Si r1[0] es cero y r2[0] es cero ----> 'a' igual que 'b'
*/
int MAPOLUI_mayor_o_igual_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,     // dato de la distribuci¢n compleja
        unsigned int spc_dir,      // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,    // operando 1
        MAP_FORMATO_DE_DATO *b,    // operando 2
        MAP_FORMATO_DE_DATO *r1,   // resultado 1
        MAP_FORMATO_DE_DATO *r2,   // resultado 2
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6,m7;
   int salto;
   unsigned int dir_suma;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r1)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r2)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_COMP|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   //I
   if(MAP_controla_ubicacion_inv_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_COMP|MAP_ERR_SP_UBICACION_I;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(r2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1   
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m3|m4;
   m6=m1|m2;
   m7=m1|m2|m3;

#if MAP_ACTIVA_TRANSFORMACION_DEL_CERO_POSITIVO == 1
   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   MAPOLUI_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,a,r1);
   }
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   MAPOLUI_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,b,r1);
   }
#else
   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   MAPOLUI_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,a,r1);
   }
   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   MAPOLUI_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,b,r1);
   }
#endif

   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);

   //   PROCESO DE 'r1'
   _F_MAP(map,0,0,m1,m6,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_INICIO);
   //borra £ltimo bit
   dir_suma=dir|dto1;
   _F_MAP(map,0,0, 0, 0,spc_dato,dir_suma);
   _F_MAP(map,1,0, 0,m3,spc_dato,dir_suma);

   _F_MAP(map,0,0,m2,m6,spc_dato,dir_suma);
   _F_MAP(map,1,0,m3,m3,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m3,dir,MAP_SEL_P_FIN);

   //   PROCESO DE 'r2'
   _F_MAP(map,0,0,m2,m7,dto,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   //primera parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_INICIO);

   _F_MAP(map,0,0,m1,m7,spc_dato,dir_suma);
   //£ltima parte
   MAPLUI_rellena_con_unos_ultimo_uno(
           map,spc_dato,dto1,m4,dir,MAP_SEL_P_FIN);
           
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
   
   // tama¤o del elemento de procesamiento
   tam_de_ep=128;
   tam_bit=32;

   inicializa_datos(fd);
/*
   MAP_configura_dato_b(fd[0],0x7c,0x0,0);
   MAP_configura_dato_b(fd[1],0x7c,0x1,0);
   MAP_configura_dato_b(fd[2],0x7c,0x2,0);
   MAP_configura_dato_b(fd[3],0x7c,0x3,0);
*/

//   dto=0x78;
   dto=0x1c;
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

   //--------------- PRUEBA FUNCIONES ------------------
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
////   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-1011.222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-1);
//   escribe_dato_distribuido(map,0,0,fd[0]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-1);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],-1);
//   escribe_dato_distribuido(map,0,0,fd[1]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[1],-1);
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
   dto=0x7; dto<<=1;
   dir=0;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUE_compara_todos_unos_descendente");
//   MAPLUE_compara_todos_unos_descendente(MAP *map,// puntero del bloque
//        unsigned int spc_dato, // dato de la distribuci¢n compleja
//        unsigned int dto,      // dato
//        unsigned int m,        // m scara
//        unsigned int dir,      // direcci¢n
//        int seleccion_de_proceso)
   i=MAPLUE_compara_todos_unos_descendente(map,0,dto,2,dir,0xff);
   imprime_cadena(" Fin de MAPLUE_compara_todos_unos_des");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   dto=0x7; dto<<=1;
   dir=0;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUE_compara_todos_ceros_descendente");
//   MAPLUE_compara_todos_ceros_descendente(MAP *map,// puntero del bloque
//        unsigned int spc_dato, // dato de la distribuci¢n compleja
//        unsigned int dto,      // dato
//        unsigned int m,        // m scara
//        unsigned int dir,      // direcci¢n
//        int seleccion_de_proceso)
   i=MAPLUE_compara_todos_ceros_descendente(map,0,dto,1,dir,0xff);
   imprime_cadena(" Fin de MAPLUE_compara_todos_ceros_des");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
   
//////////////////////////////////////////////////////////////

   dto=0x7; dto<<=2; dir=3;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUI_compara_todos_unos_ascendente");
//   MAPLUI_compara_todos_unos_ascendente(MAP *map,// puntero del bloque
//        unsigned int spc_dato, // dato de la distribuci¢n compleja
//        unsigned int dto,      // dato
//        unsigned int m,        // m scara
//        unsigned int dir,      // direcci¢n
//        int seleccion_de_proceso)
   i=MAPLUI_compara_todos_unos_ascendente(map,0,dto,2,dir,0xff);
   imprime_cadena(" Fin de MAPLUI_compara_todos_unos_as");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   dto=0x7; dto<<=2; dir=3;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUI_compara_todos_ceros_ascendente");
//   MAPLUI_compara_todos_ceros_ascendente(MAP *map,// puntero del bloque
//        unsigned int spc_dato, // dato de la distribuci¢n compleja
//        unsigned int dto,      // dato
//        unsigned int m,        // m scara
//        unsigned int dir,      // direcci¢n
//        int seleccion_de_proceso)
   i=MAPLUI_compara_todos_ceros_ascendente(map,0,dto,1,dir,0xff);
   imprime_cadena(" Fin de MAPLUI_compara_todos_ceros_as");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUE_transforma_el_cero_pos");
//        MAPOLUE_transforma_el_cero_positivo_c1(MAP *map,   // puntero del bloque
//        unsigned int spc_dato,      // dato de la distribuci¢n compleja
//        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
//        MAP_FORMATO_DE_DATO *a,     // operando
//        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
   i=MAPOLUE_transforma_el_cero_positivo_c1(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de MAPOLUE_transforma_el_cero_p");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUE_transforma_el_cero_neg");
//        MAPOLUE_transforma_el_cero_negativo_c1(MAP *map,   // puntero del bloque
//        unsigned int spc_dato,      // dato de la distribuci¢n compleja
//        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
//        MAP_FORMATO_DE_DATO *a,     // operando
//        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
   i=MAPOLUE_transforma_el_cero_negativo_c1(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de MAPOLUE_transforma_el_cero_n");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUI_transforma_el_cero_pos");
//        MAPOLUI_transforma_el_cero_positivo_c1(MAP *map,   // puntero del bloque
//        unsigned int spc_dato,      // dato de la distribuci¢n compleja
//        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
//        MAP_FORMATO_DE_DATO *a,     // operando
//        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
   i=MAPOLUI_transforma_el_cero_positivo_c1(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de MAPOLUI_transforma_el_cero_p");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUI_transforma_el_cero_neg");
//        MAPOLUI_transforma_el_cero_negativo_c1(MAP *map,   // puntero del bloque
//        unsigned int spc_dato,      // dato de la distribuci¢n compleja
//        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
//        MAP_FORMATO_DE_DATO *a,     // operando
//        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
   i=MAPOLUI_transforma_el_cero_negativo_c1(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de MAPOLUI_transforma_el_cero_n");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   dto=0x7; dto<<=0;
   dir=(dto&(~(dto<<1)))-1;
   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUI_rellena_con_unos_ultimo_uno");
   //     MAPLUI_rellena_con_unos_ultimo_uno(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato, // dato de la distribuci¢n compleja
   //     unsigned int dto,      // dato
   //     unsigned int m,        // m scara
   //     unsigned int dir,      // direcci¢n
   //     int seleccion_de_proceso)
   i=MAPLUI_rellena_con_unos_ultimo_uno(map,0,dto,1,dir,7);
   imprime_cadena(" Fin de MAPLUI_rellena_con_unos_ultimo_u");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" IGUAL EN C2                  ");
//        unsigned int spc_dato,      // dato de la distribuci¢n compleja
//        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
//        MAP_FORMATO_DE_DATO *a,     // operando 1
//        MAP_FORMATO_DE_DATO *b,     // operando 2
//        MAP_FORMATO_DE_DATO *r,     // resultado
//        int seleccion_de_proceso)
   i=MAPOLUE_igual_c2(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de IGUAL EN C2           ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   
   vg_numero_de_instruccion=0;
   imprime_cadena(" IGUAL EN C1                  ");
//        unsigned int spc_dato,      // dato de la distribuci¢n compleja
//        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
//        MAP_FORMATO_DE_DATO *a,     // operando 1
//        MAP_FORMATO_DE_DATO *b,     // operando 2
//        MAP_FORMATO_DE_DATO *r,     // resultado
//        int seleccion_de_proceso)
   i=MAPOLUE_igual_c1(map,0,0,fd[0],fd[1],fd[2],0x7);
   imprime_cadena(" Fin de IGUAL EN C1           ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" IGUAL EN C2                  ");
//        unsigned int spc_dato,      // dato de la distribuci¢n compleja
//        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
//        MAP_FORMATO_DE_DATO *a,     // operando 1
//        MAP_FORMATO_DE_DATO *b,     // operando 2
//        MAP_FORMATO_DE_DATO *r,     // resultado
//        int seleccion_de_proceso)
   i=MAPOLUI_igual_c2(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de IGUAL EN C2           ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   imprime_cadena(" IGUAL EN C1                  ");
//        unsigned int spc_dato,      // dato de la distribuci¢n compleja
//        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
//        MAP_FORMATO_DE_DATO *a,     // operando 1
//        MAP_FORMATO_DE_DATO *b,     // operando 2
//        MAP_FORMATO_DE_DATO *r,     // resultado
//        int seleccion_de_proceso)
   i=MAPOLUI_igual_c1(map,0,0,fd[0],fd[1],fd[2],0x7);
   imprime_cadena(" Fin de IGUAL EN C1           ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUI_mayor_o_igual_c2    ");
   // MAPOLUI_mayor_o_igual_c2(MAP *map,// puntero del bloque
   //     unsigned int spc_dato,     // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,      // dirección de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,    // operando 1
   //     MAP_FORMATO_DE_DATO *b,    // operando 2
   //     MAP_FORMATO_DE_DATO *r1,   // resultado 1
   //     MAP_FORMATO_DE_DATO *r2)
   i=MAPOLUI_mayor_o_igual_c2(map,0,0,fd[0],fd[1],fd[2],fd[3]);
   imprime_cadena(" Fin de MAPOLUI_mayor_o_igual_c2");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUI_mayor_o_igual_c1    ");
   // MAPOLUI_mayor_o_igual_c1(MAP *map,// puntero del bloque
   //     unsigned int spc_dato,     // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,      // dirección de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,    // operando 1
   //     MAP_FORMATO_DE_DATO *b,    // operando 2
   //     MAP_FORMATO_DE_DATO *r1,   // resultado 1
   //     MAP_FORMATO_DE_DATO *r2)
   i=MAPOLUI_mayor_o_igual_c1(map,0,0,fd[0],fd[1],fd[2],fd[3],0x7);
   imprime_cadena(" Fin de MAPOLUI_mayor_o_igual_c1");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUI_menor_o_igual_c2    ");
   // MAPOLUI_menor_o_igual_c2(MAP *map,// puntero del bloque
   //     unsigned int spc_dato,     // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,      // dirección de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,    // operando 1
   //     MAP_FORMATO_DE_DATO *b,    // operando 2
   //     MAP_FORMATO_DE_DATO *r1,   // resultado 1
   //     MAP_FORMATO_DE_DATO *r2)
   i=MAPOLUI_menor_o_igual_c2(map,0,0,fd[0],fd[1],fd[2],fd[3]);
   imprime_cadena(" Fin de MAPOLUI_menor_o_igual_c2");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   for(i=0;i<4;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPOLUI_menor_o_igual_c1    ");
   // MAPOLUI_menor_o_igual_c1(MAP *map,// puntero del bloque
   //     unsigned int spc_dato,     // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,      // dirección de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,    // operando 1
   //     MAP_FORMATO_DE_DATO *b,    // operando 2
   //     MAP_FORMATO_DE_DATO *r1,   // resultado 1
   //     MAP_FORMATO_DE_DATO *r2)
   i=MAPOLUI_menor_o_igual_c1(map,0,0,fd[0],fd[1],fd[2],fd[3],0x7);
   imprime_cadena(" Fin de MAPOLUI_menor_o_igual_c1");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

