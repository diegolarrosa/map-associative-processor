/*****************************************************************************

                     FUNCIONES PARA LA
                     LA CREACI”N DE APLICACIONES DE LA
                     MEMORIA ASOCIATIVA

CREADOR: DIEGO GERARDO LARROSA
FECHA:  30-06-04
*****************************************************************************/

#include "mapfap.h"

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
*/

/* Compara dos formatos */
int MAP_compara_formato_de_dato(MAP_FORMATO_DE_DATO *a, MAP_FORMATO_DE_DATO *b)
{
   if(a->dato_patron!=b->dato_patron) return 1;
   if((a->dir_patron&(~MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO))!=
       (b->dir_patron&(~MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO))) return 2;

   return 0;
}


/* Controla que los datos sean uniformes */
int MAP_controla_uniforme_formato_de_dato(MAP_FORMATO_DE_DATO *a)
{
   int i,j,q;
   unsigned int d=a->dato_patron;

   for(i=j=0,q=0;i<32;i++){
    if(q==0){//el anterior era cero
     if(d&(1<<i)) q=1;//el bit es uno
    }
    else{//el anterior era uno
     if(!(d&(1<<i))){//el bit es cero
      q=0;
      j++;
     }
    }
   }
   
   if(j<2) return 0;// uniforme
   else return 1;   // no uniforme
}

/* Controla que el dato estÇ alineado */
int MAP_controla_alineacion_formato_de_dato(MAP_FORMATO_DE_DATO *a)
{
   if(a->dato_patron&(MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO))
          return 1;// dato no alineado
   else   return 0;// dato alineado
}

#define MAP_CONTROL_DE_SELECCION_POR_PATRON  1//activa control para los
//valores de la selecci¢n por patr¢n















/*******************************************************************************
                         AritmÈtica
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_ARITMETICAS_MAP

// Suma en complemento a dos
int MAP_suma_c2(MAP *map,                    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION  *ad ) // estructura de datos auxiliares
{

}

// Suma en complemento a uno
int MAP_suma_c1(MAP *map,                    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION  *ad ) // estructura de datos auxiliares
{

}

// Resta en complemento a dos
int MAP_resta_c2(MAP *map,                     // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// Resta en complemento a uno
int MAP_resta_c1(MAP *map,                     // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// MultiplicaciÛn en complemento a dos
int MAP_multiplicacion_c2(MAP *map,     // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// MultiplicaciÛn en complemento a uno
int MAP_multiplicacion_c1(MAP *map,     // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// DivisiÛn en complemento a dos
int MAP_division_c2(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// DivisiÛn en complemento a uno
int MAP_division_c1(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

#endif



















/*******************************************************************************
                       Funciones matem·ticas
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_MATEMATICAS_MAP

// RaÌz cuadrada
int MAP_raiz_cuadrada(MAP *map,      // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

#endif















/*******************************************************************************
                         Funciones para la comparaciÛn
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_PARA_LA_COMPARACION_MAP

// Igual en complemento a dos
int MAP_igual_c2(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// Igual en complemento a uno
int MAP_igual_c1(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// Menor o igual en complemento a dos
int MAP_menor_o_igual_c2(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// Menor o igual en complemento a uno
int MAP_menor_o_igual_c1(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// Menor o igual en complemento a dos
int MAP_mayor_o_igual_c2(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// Menor o igual en complemento a uno
int MAP_mayor_o_igual_c1(MAP *map,               // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,      // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

#endif














/*******************************************************************************
                         Complemento
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_COMPLEMENTO_MAP

// En complemento a dos
int MAP_complemento_c2(MAP *map,   // puntero del bloque
        unsigned int spc_dato,     // dato de la distribuciÛn compleja
        unsigned int spc_dir,        // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// En complemento a uno
int MAP_complemento_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,     // dato de la distribuciÛn compleja
        unsigned int spc_dir,        // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

#endif














/*******************************************************************************
                         Incremento y decremento
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_INCREMENTO_MAP

/* T1: con dos instrucciones por celda */
int MAPLOT1_incremento(MAP *map,      // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   int dto1,dir1,dto,dir,m1,m2;
   int i,j;
   int aux,anterior,dif;
   int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int t_p_2,salto;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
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

   //borra auxiliar (pone unos)
//   _F_MAP(map,0,0, 0,  0,dto,dir);
//   _F_MAP(map,1,0, m2, m2,dto,dir);

   //copia en auxiliar
   _F_MAP(map,0,0, 0, m1,dto,dir);
   _F_MAP(map,1,0, 0, m2,dto,dir);
   //proceso en serie
   //primer bit
   _F_MAP(map,1,0, m1, m1,spc_dato,dir);
   _F_MAP(map,0,0, m2, m2,spc_dato,dir);
   //el resto de los bits
   t_p_2=a->tam;
   j=inc_dir=0;
   i=1;
   while(t_p_2>i){
    incremento_de_dir(&inc_dir,dto1,i);
#if UN_SALTO_EN_CASCADA_MAP == 1
//#if (CANTIDAD_DE_SALTOS_MAP == 1) && (CANTIDAD_DE_SALTOS_ADICIONAL_MAP == 0)
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m1, m1,spc_dato,dir|inc_dir);
    _F_MAP(map,6,0, m2, m2,spc_dato,dir|inc_dir);
#else
    salto=MAP_busca_maximo_salto_en_cascada(&j,inc_dir,spc_dato);
    while(inc_dir>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
     salto=MAP_busca_maximo_salto_en_cascada(&j,inc_dir,spc_dato);
    }
    _F_MAP(map,7,salto, m1, m1,spc_dato,dir|inc_dir);
    _F_MAP(map,6,salto, m2, m2,spc_dato,dir|inc_dir);
#endif
    i++;
   }
   //fin de proceso
   _F_MAP(map,1,0, 0, m1,dto,dir);

   return 0;
}

int MAPLOT1_incremento_y_borrado(MAP *map,// puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   MAPL_escribe(map,spc_dato,spc_dir,x1,1);
   MAPLOT1_incremento(map,spc_dato,spc_dir,a,x1);

   return 0;
}

int MAPLOT1_decremento(MAP *map,      // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   int dto1,dir1,dto,dir,m1,m2;
   int i,j;
   int aux,anterior,dif;
   int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int t_p_2,salto;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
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

   //borra auxiliar
//   _F_MAP(map,0,0, 0,  0,dto,dir);
//   _F_MAP(map,1,0, 0, m2,dto,dir);

   //copia en auxiliar
   _F_MAP(map,0,0, m1, m1,dto,dir);
   _F_MAP(map,1,0, m2, m2,dto,dir);
   //proceso en serie
   //primer bit
   _F_MAP(map,1,0, 0, m1,spc_dato,dir);
   _F_MAP(map,0,0, 0, m2,spc_dato,dir);
   //el resto de los bits
   t_p_2=a->tam;
   j=inc_dir=0;
   i=1;
   while(t_p_2>i){
    incremento_de_dir(&inc_dir,dto1,i);
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,7,0, 0, m1,spc_dato,dir|inc_dir);
    _F_MAP(map,6,0, 0, m2,spc_dato,dir|inc_dir);
#else
    salto=MAP_busca_maximo_salto_en_cascada(&j,inc_dir,spc_dato);
    while(inc_dir>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
     salto=MAP_busca_maximo_salto_en_cascada(&j,inc_dir,spc_dato);
    }
    _F_MAP(map,7,salto, 0, m1,spc_dato,dir|inc_dir);
    _F_MAP(map,6,salto, 0, m2,spc_dato,dir|inc_dir);
#endif
    i++;
   }
   //fin de proceso
   _F_MAP(map,1,0, m1, m1,dto,dir);

   return 0;
}

int MAPLOT1_decremento_y_borrado(MAP *map,// puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   MAPLOT1_decremento(map,spc_dato,spc_dir,a,x1);

   return 0;
}

/* T2: con una instrucci¢n por celda */
int MAPLOUT2_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2)      // auxiliar 2
{
   int dto1,dir1,dto,dir,m1,m2,m3,m4,m5;
   int dto_izq,dir_izq,dir_izq2;
   int i,j;
   int aux,anterior,dif;
   int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int t_p_2,salto;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
   if(MAP_compara_formato_de_dato(a,x2)) return -1;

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
   m3=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=m2|m3;
   m5=m1|m3;
   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq=dto1&(dto1<<1);
   dir_izq=dto1&(~dto_izq);
   dto_izq|=spc_dato;
   
   dir_izq2=dir_izq<<1;

   //borra auxiliares
//   _F_MAP(map,0,0, 0,  0,dto,dir);
//   _F_MAP(map,1,0, 0, m4,dto,dir);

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
   salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq,dto_izq);
   while(dir_izq>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq,dto_izq);
   }
   _F_MAP(map,7,salto, m2, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto, m1, m1,dto_izq,dir|dir_izq);

   salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq2,dto_izq);
   while(dir_izq2>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq2,dto_izq);
   }
   _F_MAP(map,7,salto, m2, m2,dto_izq,dir|dir_izq2);
#endif

   //proceso en serie
   //primer bit
   _F_MAP(map,0,0, 0, 0,spc_dato,dir);
   //el resto de los bits
   t_p_2=a->tam;
   j=inc_dir=0;
   i=1;
   while(t_p_2>i){
    incremento_de_dir(&inc_dir,dto1,i);
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,6,0, m2, m2,spc_dato,dir|inc_dir);
#else
    salto=MAP_busca_maximo_salto_en_cascada(&j,inc_dir,spc_dato);
    while(inc_dir>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
     salto=MAP_busca_maximo_salto_en_cascada(&j,inc_dir,spc_dato);
    }
    _F_MAP(map,6,salto, m2, m2,spc_dato,dir|inc_dir);
#endif
    i++;
   }
   //fin de proceso
   _F_MAP(map,1,0, m3, m3,dto,dir);
   
   _F_MAP(map,0,0, m5, m5,dto,dir);
   _F_MAP(map,1,0,  0, m5,dto,dir);
   _F_MAP(map,0,0, m3, m5,dto,dir);
   _F_MAP(map,1,0, m1, m5,dto,dir);

   return 0;
}

int MAPLOUT2_incremento_y_borrado(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2)      // auxiliar 2
{
   int dto1,dir1,dto,dir,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
   if(MAP_compara_formato_de_dato(a,x2)) return -1;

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
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=m2|m3;

   MAP_escribe_con_dato_y_mascara(map,dto,dir,0,m4);
   MAPLOUT2_incremento(map,spc_dato,spc_dir,a,x1,x2);

   return 0;
}

int MAPLOUT2_decremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2)      // auxiliar 2
{
   int dto1,dir1,dto,dir,m1,m2,m3,m4,m5;
   int dto_izq,dir_izq,dir_izq2;
   int i,j;
   int aux,anterior,dif;
   int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int t_p_2,salto;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
   if(MAP_compara_formato_de_dato(a,x2)) return -1;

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
   m3=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=m2|m3;
   m5=m1|m3;
   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq=dto1&(dto1<<1);
   dir_izq=dto1&(~dto_izq);
   dto_izq|=spc_dato;
   
   dir_izq2=dir_izq<<1;

   //borra auxiliares
//   _F_MAP(map,0,0, 0,  0,dto,dir);
//   _F_MAP(map,1,0, 0, m4,dto,dir);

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
   salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq,dto_izq);
   while(dir_izq>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq,dto_izq);
   }
   _F_MAP(map,7,salto, m2, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto, m1, m1,dto_izq,dir|dir_izq);

   salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq2,dto_izq);
   while(dir_izq2>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq2,dto_izq);
   }
   _F_MAP(map,7,salto, m2, m2,dto_izq,dir|dir_izq2);
#endif

   //proceso en serie
   //primer bit
   _F_MAP(map,0,0, 0, 0,spc_dato,dir);
   //el resto de los bits
   t_p_2=a->tam;
   j=inc_dir=0;
   i=1;
   while(t_p_2>i){
    incremento_de_dir(&inc_dir,dto1,i);
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,6,0, 0, m2,spc_dato,dir|inc_dir);
#else
    salto=MAP_busca_maximo_salto_en_cascada(&j,inc_dir,spc_dato);
    while(inc_dir>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
     salto=MAP_busca_maximo_salto_en_cascada(&j,inc_dir,spc_dato);
    }
    _F_MAP(map,6,salto, 0, m2,spc_dato,dir|inc_dir);
#endif
    i++;
   }
   //fin de proceso
   _F_MAP(map,1,0, m3, m3,dto,dir);
   
   _F_MAP(map,0,0, m5, m5,dto,dir);
   _F_MAP(map,1,0,  0, m5,dto,dir);
   _F_MAP(map,0,0, m3, m5,dto,dir);
   _F_MAP(map,1,0, m1, m5,dto,dir);

   return 0;
}

int MAPLOUT2_decremento_y_borrado(MAP *map,// puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1,      // auxiliar 1
        MAP_FORMATO_DE_DATO *x2)      // auxiliar 2
{
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   MAPLOUT2_decremento(map,spc_dato,spc_dir,a,x1,x2);

   return 0;
}

/* T3: con saltos potencia de dos */
int MAPLOUT3_incremento(MAP *map,     // puntero del bloque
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
   salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq,dto_izq);
   while(dir_izq>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq,dto_izq);
   }
   _F_MAP(map,7,salto,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto, m1, m3,dto_izq,dir|dir_izq);

   salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq2,dto_izq);
   while(dir_izq2>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq2,dto_izq);
   }
   _F_MAP(map,7,salto, 0, m2,dto_izq,dir|dir_izq2);
   //traslado de uno
   i=2;
   dir_aux=dir_izq2;
   while(t_p_2>=(1<<(i+1))){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_aux,spc_dato|dto_aux);
    while(dir_aux>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato|dto_aux,dir|j);
     salto=MAP_busca_maximo_salto_en_cascada(&j,dir_aux,spc_dato|dto_aux);
    }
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
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_aux,spc_dato|dto_aux);
    while(dir_aux>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato|dto_aux,dir|j);
     salto=MAP_busca_maximo_salto_en_cascada(&j,dir_aux,spc_dato|dto_aux);
    }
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

int MAPLOUT3_incremento_y_borrado(MAP *map,// puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
  MAPL_escribe(map,spc_dato,spc_dir,x1,1);
  MAPLOUT3_incremento(map,spc_dato,spc_dir,a,x1);

  return 0;
}

int MAPLOUT3_decremento(MAP *map,     // puntero del bloque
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
   salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq,dto_izq);
   while(dir_izq>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq,dto_izq);
   }
   _F_MAP(map,7,salto,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto,  0, m3,dto_izq,dir|dir_izq);

   salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq2,dto_izq);
   while(dir_izq2>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_izq2,dto_izq);
   }
   _F_MAP(map,7,salto, 0, m2,dto_izq,dir|dir_izq2);
   //traslado de uno
   i=2;
   dir_aux=dir_izq2;
   while(t_p_2>=(1<<(i+1))){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_aux,spc_dato|dto_aux);
    while(dir_aux>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato|dto_aux,dir|j);
     salto=MAP_busca_maximo_salto_en_cascada(&j,dir_aux,spc_dato|dto_aux);
    }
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
    salto=MAP_busca_maximo_salto_en_cascada(&j,dir_aux,spc_dato|dto_aux);
    while(dir_aux>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato|dto_aux,dir|j);
     salto=MAP_busca_maximo_salto_en_cascada(&j,dir_aux,spc_dato|dto_aux);
    }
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

int MAPLOUT3_decremento_y_borrado(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   MAPL_escribe(map,spc_dato,spc_dir,x1,1);
   MAPLOUT3_decremento(map,spc_dato,spc_dir,a,x1);

   return 0;
}

/* T4: de dos bits */
int MAPLOT4_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   int dto1,dir1,dto,dir,m1,m2,m3;
   int salto;
   int i,j;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
   //el tama§o de los datos no puede ser mayor de dos bits
   if(a->tam>2) return -1;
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

   //borra auxiliar
//   _F_MAP(map,0,0, 0,  0,dto,dir);
//   _F_MAP(map,1,0, 0, m2,dto,dir);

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
   salto=MAP_busca_maximo_salto_en_cascada(&j,dto1,spc_dato);
   while(dto1>j){
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dto1,spc_dato);
   }
   _F_MAP(map,7,salto, m2, m2,spc_dato,dir|dto1);
#endif

   //fin de proceso
   _F_MAP(map,0,0,  0, m3,dto,dir);
   _F_MAP(map,1,0, m3, m3,dto,dir);

   _F_MAP(map,0,0, m1, m3,dto,dir);
   _F_MAP(map,1,0, m2, m3,dto,dir);

   return 0;
}

int MAPLOT4_incremento_y_borrado(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   MAPLOT4_incremento(map,spc_dato,spc_dir,a,x1);

   return 0;
}

int MAPLOT4_decremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   int dto1,dir1,dto,dir,m1,m2,m3;
   int salto;
   int i,j;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
   //el tama§o de los datos no puede ser mayor de dos bits
   if(a->tam>2) return -1;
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

   //borra auxiliar
//   _F_MAP(map,0,0, 0,  0,dto,dir);
//   _F_MAP(map,1,0, 0, m2,dto,dir);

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
   salto=MAP_busca_maximo_salto_en_cascada(&j,dto1,spc_dato);
   while(dto1>j){
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,dto1,spc_dato);
   }
   _F_MAP(map,7,salto, m2, m2,spc_dato,dir|dto1);
#endif

   //fin de proceso
   _F_MAP(map,0,0,  0, m3,dto,dir);
   _F_MAP(map,1,0, m3, m3,dto,dir);

   _F_MAP(map,0,0, m1, m3,dto,dir);
   _F_MAP(map,1,0, m2, m3,dto,dir);

   return 0;
}

int MAPLOT4_decremento_y_borrado(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   MAPLOT4_decremento(map,spc_dato,spc_dir,a,x1);

   return 0;
}


#endif











/*******************************************************************************
                         ConversiÛn
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_CONVERSION_MAP

int MAP_de_complemento_a_2_a_complemento_a_1(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,     // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

int MAP_de_complemento_a_1_a_complemento_a_2(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,     // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

#endif













/*******************************************************************************
                         ManipulaciÛn de bits
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_MANIPULACION_DE_BITS_MAP

/* Escribe 'q', por medio del formato de dato, para datos lineales */
int MAPL_escribe(MAP *map,       // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        int q)                   // selecciona si se escribe uno o cero
{
   unsigned int dto,dir,m;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;
   //vertical
   m=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   if(q)
    _F_MAP(map,1,0, m, m,dto,dir);//escribe uno
   else
    _F_MAP(map,1,0, 0, m,dto,dir);//escribe cero

   return 0;
}

/* Escribe 'q', por medio del formato de dato */
int MAP_escribe(MAP *map,        // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        int q)                   // selecciona si se escribe uno o cero
{
   unsigned int dto,dir,m;
   unsigned int aux1,aux2;

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;
   //vertical
   aux1=a->dato_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO;
   aux2=a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO;
#if UTILIZA_TABLA_DE_FORMATO_DE_DATO == 1
   m=vg_tabla_formato_de_dato[aux1|(aux2<<MAP_CONSTANTE_DE_DESPLAZAMIENTO)];
#else
   m=calcula_seleccion_por_patron_int(aux1,aux2);
#endif

   //borra auxiliar
   _F_MAP(map,0,0,0,0,dto,dir);
   if(q)
    _F_MAP(map,1,0,m,m,dto,dir);//escribe uno
   else
    _F_MAP(map,1,0,0,m,dto,dir);//escribe cero

   return 0;
}

/* Escribe 'd' en los bits habilitados por m */
int MAP_escribe_con_dato_y_mascara(MAP *map, // puntero del bloque
        unsigned int dto,    // dato de la selecci¢n por patr¢n
        unsigned int dir,    // direcci¢n de la selecci¢n por patr¢n
        unsigned int d,      // dato a escribir
        unsigned int m)      // m†scara
{
   _F_MAP(map,0,0, 0, 0,dto,dir);//selecciona todo
   _F_MAP(map,1,0, d, m,dto,dir);//escribe uno
}

// Desplazamiento
int MAP_desplazamiento_a_la_izquierda(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,     // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad, // estructura de datos auxiliares
        int n_bits) // cantidad de bits desplazados
{

}

int MAP_desplazamiento_a_la_derecha(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,     // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad, // estructura de datos auxiliares
        int n_bits) // cantidad de bits desplazados
{

}

// DistribuciÛn
int MAP_distribucion(MAP *map,         // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,     // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

// ExpanciÛn
int MAP_expancion(MAP *map,            // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,     // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

#endif












/*******************************************************************************
                         Operaciones booleanas
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_BOOLEANAS_MAP

/*
RESTRICCIONES:
  - el tama§o de los operandos tiene que ser potencia de dos
  - los operandos y el resultado tienen que tener el mismo tama§o
  - los bits de los opernados y el resultado tienen que estar alineados
*/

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
*/

int MAPLO_and(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuciÛn compleja
        unsigned int spc_dir,       // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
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
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=m1|m2;

   //Comienzo de instrucciones -AND-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);
   _F_MAP(map, 0,0,m4,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

int MAPLO_or(MAP *map,              // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuciÛn compleja
        unsigned int spc_dir,       // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=m1|m2;

   //Comienzo de instrucciones -OR-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);
   _F_MAP(map, 0,0, 0,m4,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);

   return 0;
}

int MAPLO_xor(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuciÛn compleja
        unsigned int spc_dir,       // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=m1|m2;

   //Comienzo de instrucciones -XOR-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);
   _F_MAP(map, 0,0,m1,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);
   _F_MAP(map, 0,0,m2,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

int MAPLO_not(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuciÛn compleja
        unsigned int spc_dir,       // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   //Comienzo de instrucciones -NOT-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m2,dto,dir);
   _F_MAP(map, 0,0, 0,m1,dto,dir);
   _F_MAP(map, 1,0,m2,m2,dto,dir);

   return 0;
}

int MAPLO_nand(MAP *map,            // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuciÛn compleja
        unsigned int spc_dir,       // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=m1|m2;

   //Comienzo de instrucciones -NAND-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);
   _F_MAP(map, 0,0,m4,m4,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);

   return 0;
}

int MAPLO_nor(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuciÛn compleja
        unsigned int spc_dir,       // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=m1|m2;

   //Comienzo de instrucciones -NOR-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);
   _F_MAP(map, 0,0, 0,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

int MAPLO_xnor(MAP *map,            // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuciÛn compleja
        unsigned int spc_dir,       // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=m1|m2;

   //Comienzo de instrucciones -XNOR-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);
   _F_MAP(map, 0,0, 0,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);
   _F_MAP(map, 0,0,m4,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

#endif
