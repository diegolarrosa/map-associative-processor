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


/* Anula las funciones de conversi¢n definidas en 'mapfap' */
#define DEFINE_FUNCIONES_DE_CONVERSION_MAP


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
   imprime_cadena("                                    ");
   printf("N§ de instr:%5d",vg_numero_de_instruccion);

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
   if(dto_izq1) primer_uno=MAPU_primer_uno_de_dato(dto_izq1);
   else         primer_uno=MAP_primer_uno_de_dato(spc_dato);
   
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
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir|dir_izq,dto_izq,primer_uno);
   _F_MAP(map,7,salto,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto, m1, m3,dto_izq,dir|dir_izq);

   j=dir_izq;
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|j,dir|dir_izq2,dto_izq,primer_uno);
   _F_MAP(map,7,salto, 0, m2,dto_izq,dir|dir_izq2);
   //traslado de uno
   i=2;
   dir_aux=dir_izq2;
   while(t_p_2>=(1<<(i+1))){
    dto_aux=dto1&(dto1<<i);
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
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
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=MAP_primer_uno_de_dato(spc_dato);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir);
    j=0;
    dir_aux=dir_aux>>1;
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












/*
CAMBIA LA FORMA DE REPRESENTACIàN DE NéMEROS ENTEROS
*/
/* DE COMPLEMENTO A DOS A COMPLEMENTO A UNO */
int MAPOLUE_de_complemento_a_2_a_complemento_a_1(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // operando en complemento a dos
        MAP_FORMATO_DE_DATO *r,  // resultado en complemento a uno
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2, // auxiliar 2
        int seleccion_de_proceso)
{

   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6,m7;
   int salto;
   unsigned int ultimo_bit,dto_completo;
   unsigned int dir_suma;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_CONV|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_CONV|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_CONV|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_CONV|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_CONV|MAP_ERR_FD_NO_UNIFORME;

   if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_CONV|MAP_ERR_FD_EN_REPRESENTACION;
   if(r->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_CONV|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_CONV|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_CONV|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_CONV|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_CONV|MAP_ERR_SP_SUPERPOSICION;
#endif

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
    dir_suma=dir|dto_completo;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto1,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,6,salto, 0,  0,spc_dato,dir_suma);
   }
   //expansi¢n del £ltimo bit
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   //escribe
   _F_MAP(map,1,0,m6,m6,dto,dir);
   //copia 'a' en 'r'
   _F_MAP(map,0,0,m1,m1,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);
   //incremento con saltos potencia de dos
   MAPLOUET3_decremento(map,spc_dato,spc_dir,r,x2,MAP_SEL_P_MEDIO);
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

/* DE COMPLEMENTO A UNO A COMPLEMENTO A DOS */
int MAPOLUE_de_complemento_a_1_a_complemento_a_2(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // operando en complemento a uno
        MAP_FORMATO_DE_DATO *r,  // resultado en complemento a dos
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2, // auxiliar 2
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6,m7;
   int salto;
   unsigned int ultimo_bit,dto_completo;
   unsigned int dir_suma;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_CONV|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_CONV|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_CONV|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_CONV|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_CONV|MAP_ERR_FD_NO_UNIFORME;

   if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_CONV|MAP_ERR_FD_EN_REPRESENTACION;
   if(r->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_CONV|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_CONV|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_CONV|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_CONV|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_CONV|MAP_ERR_SP_SUPERPOSICION;
#endif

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
    dir_suma=dir|dto_completo;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto1,dir_suma,spc_dato,primer_uno);
    _F_MAP(map,6,salto, 0,  0,spc_dato,dir_suma);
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


/*
CAMBIA LA FORMA DE REPRESENTACIàN DE NéMEROS ENTEROS
*/
/* DE COMPLEMENTO A DOS A COMPLEMENTO A UNO */
int MAPOLUE_de_complemento_a_2_a_complemento_a_1_b(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // operando en complemento a dos
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2, // auxiliar 2
        int seleccion_de_proceso)
{

   unsigned int dto1,dir1,dto,dir,m2,m3,m4, m5,m6,m7;
   int salto;
   unsigned int ultimo_bit,dto_completo;
   unsigned int dir_suma;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_CONV|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_CONV|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_CONV|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_CONV|MAP_ERR_FD_NO_UNIFORME;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_CONV|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m2=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_CONV|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_CONV|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m2|m4;
   m6=m3|m4;
   m7=m2|m3|m4;

   ultimo_bit=dto1&(~(dto1>>1));
   dto_completo=(ultimo_bit<<1)-1;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m6,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //compara el £ltimo bit de 'a'
   _F_MAP(map,0,0,m2,m2,spc_dato,dir|dto1);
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
   //escribe
   _F_MAP(map,1,0,m6,m6,dto,dir);
   //decremento con saltos potencia de dos
   MAPLOUET3_decremento(map,spc_dato,spc_dir,a,x2,MAP_SEL_P_MEDIO);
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

/* DE COMPLEMENTO A UNO A COMPLEMENTO A DOS */
int MAPOLUE_de_complemento_a_1_a_complemento_a_2_b(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // dirección de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // operando en complemento a uno
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2, // auxiliar 2
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m2,m3,m4, m5,m6,m7;
   int salto;
   unsigned int ultimo_bit,dto_completo;
   unsigned int dir_suma;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_CONV|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_CONV|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_CONV|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_CONV|MAP_ERR_FD_NO_UNIFORME;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_CONV|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m2=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_CONV|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_CONV|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m2|m4;
   m6=m3|m4;
   m7=m2|m3|m4;

   ultimo_bit=dto1&(~(dto1>>1));
   dto_completo=(ultimo_bit<<1)-1;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m6,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //compara el £ltimo bit de 'a'
   _F_MAP(map,0,0,m2,m2,spc_dato,dir|dto1);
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
   //escribe
   _F_MAP(map,1,0,m6,m6,dto,dir);
   //incremento con saltos potencia de dos
   MAPLOUET3_incremento(map,spc_dato,spc_dir,a,x2,MAP_SEL_P_MEDIO);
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

   dto=0x70;
   MAP_configura_dato_b(fd[0],dto,0x0,0);
   fd[0]->tipo=MAP_COMPLEMENTO_A_DOS;
   MAP_configura_dato_b(fd[1],dto,0x1,0);
   fd[1]->tipo=MAP_COMPLEMENTO_A_UNO;
   MAP_configura_dato_b(fd[2],dto,0x2,0);
   MAP_configura_dato_b(fd[3],dto,0x3,0);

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
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-3);
//   escribe_dato_distribuido(map,0,0,fd[0]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-3);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],-201.51222);
//   escribe_dato_distribuido(map,0,0,fd[1]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[1],-201.51222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[2],-6201.615);
//   escribe_dato_distribuido(map,0,0,fd[2]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[2],-6201.615);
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
   vg_numero_de_instruccion=0;
   imprime_cadena(" CONVIERTE DE C2 A C1         ");
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // dirección de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // operando en complemento a dos
   //     MAP_FORMATO_DE_DATO *r,  // resultado en complemento a uno
   //     MAP_FORMATO_DE_DATO *x1, // auxiliar 1
   //     MAP_FORMATO_DE_DATO *x2) // auxiliar 2
   i=MAPOLUE_de_complemento_a_2_a_complemento_a_1(
             map,0,0,fd[0],fd[1],fd[2],fd[3],activa_proceso);
   imprime_cadena(" Fin de CONVIERTE DE C2 A C1  ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" CONVIERTE DE C1 A C2         ");
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // dirección de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // operando en complemento a dos
   //     MAP_FORMATO_DE_DATO *r,  // resultado en complemento a uno
   //     MAP_FORMATO_DE_DATO *x1, // auxiliar 1
   //     MAP_FORMATO_DE_DATO *x2) // auxiliar 2
   i=MAPOLUE_de_complemento_a_1_a_complemento_a_2(
             map,0,0,fd[1],fd[0],fd[2],fd[3],activa_proceso);
   imprime_cadena(" Fin de CONVIERTE DE C1 A C2  ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   vg_numero_de_instruccion=0;
   imprime_cadena(" CONVIERTE DE C2 A C1 b        ");
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // dirección de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // operando en complemento a dos
   //     MAP_FORMATO_DE_DATO *x1, // auxiliar 1
   //     MAP_FORMATO_DE_DATO *x2) // auxiliar 2
   i=MAPOLUE_de_complemento_a_2_a_complemento_a_1_b(
             map,0,0,fd[0],fd[2],fd[3],activa_proceso);
   imprime_cadena(" Fin de CONVIERTE DE C2 A C1 b ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" CONVIERTE DE C1 A C2 b        ");
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // dirección de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // operando en complemento a dos
   //     MAP_FORMATO_DE_DATO *x1, // auxiliar 1
   //     MAP_FORMATO_DE_DATO *x2) // auxiliar 2
   i=MAPOLUE_de_complemento_a_1_a_complemento_a_2_b(
             map,0,0,fd[0],fd[2],fd[3],activa_proceso);
   imprime_cadena(" Fin de CONVIERTE DE C1 A C2 b ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

