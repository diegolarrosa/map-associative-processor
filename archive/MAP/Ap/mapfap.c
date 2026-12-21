/*****************************************************************************

                     FUNCIONES PARA LA
                     LA CREACI”N DE APLICACIONES DE LA
                     MEMORIA ASOCIATIVA

Autor: Diego Gerardo Larrosa
Fecha:  27-11-04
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

UBICACI‡N NO ESPECIAL:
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

/* Controla que los datos tengan una ubicaci¢n especial, tambiÇn
tienen que ser uniformes
*/
int MAP_controla_ubicacion_de_seleccion_por_patron(int dto, int dir)
{
   if(dir&((dto&(~(dto<<1)))-1))
        return 1;//ubicaci¢n no especial
   else return 0;//ubicaci¢n especial
}

/* Controla que los datos tengan una ubicaci¢n especial inversa, tambiÇn
tienen que ser uniformes
*/
int MAP_controla_ubicacion_inv_de_seleccion_por_patron(int dto, int dir)
{
   int m_primer_uno;// m†scara

   m_primer_uno=(dto&(~(dto<<1)))-1;
   if((dir&m_primer_uno)!=m_primer_uno)
        return 1;//ubicaci¢n no especial inversa
   else return 0;//ubicaci¢n especial inversa
}


//#define MAP_CONTROL_DE_SELECCION_POR_PATRON  1//activa control para los
//valores de la selecci¢n por patr¢n



/* Encuentra y devuelve el primer uno de 'dto'
*/
int MAP_primer_uno_de_dato(int dto)
{
   int i;
   
   for(i=1;(!(dto&i))&&i;i<<=1);

   return i;
}

/* Encuentra y devuelve el primer uno de 'dto',
para datos uniformes
*/
int MAPU_primer_uno_de_dato(int dto)
{
   return dto&(~(dto<<1));
}

/* Encuentra y devuelve el £ltimo uno de 'dto'
*/
int MAP_ultimo_uno_de_dato(int dto)
{// Retorna el £ltimo uno de dto
   int i;
   
   if(dto==0) return 0;
   for(i=1<<30;(!(dto&i))&&i;i>>=1);
   
   return i;
}

/* Encuentra y devuelve el £ltimo uno de 'dto',
para datos uniformes
*/
int MAPU_ultimo_uno_de_dato(int dto)
{// Retorna el £ltimo uno de dto
   return dto&(~(dto>>1));
}


/* Detecta errores */
//#define MAP_ACTIVA_DETECCION_DE_ERRORES 1

/* Calcula el °ndice de desplazamiento que genera n,
a partir de la f¢rmula: n=1<<i, i: °ndice */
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

/* Calcula el °ndice de desplazamiento que genera n,
a partir de la f¢rmula: n=1<<i, i: °ndice */
int indice_de_desplazamiento64(long long int n)
{
   int i;
   long long int k;
   
#if MAP_ACTIVA_DETECCION_DE_ERRORES != 0
   // Detecta errores, no se produce un bucle infinito
   for(i=0,k=1LL;(n!=k)&&(i<64);i++,k<<=1LL);
   if(i<64) return i;
   else     return 0;
#else
   for(i=0,k=1LL;n!=k;i++,k<<=1LL);
   return i;
#endif
}


//#ifndef DEFINE_FUNCIONES_DE_MANIPULACION_DE_BITS_MAP

int MAP_lee_bit_de_int(int i, int dato)
{
   int q;

   if(dato&(1<<i)) q=1;
   else q=0;
   
   return q;
}

/* escribe 'q' en 'dato', en la posici¢n de bit 'i'
*/
int MAP_escribe_bit_de_int(int i, int *dato, int q)
{
   if(q) *dato|=1<<i;// escribe uno
   else  *dato&=~(1<<i);// escribe cero

   return 0;
}

#ifndef DEFINE_FUNCIONES_DE_MANIPULACION_DE_BITS_MAP

int MAP_incremento_de_dir(int *inc_dir, int dto, int i)
{//copia el contenido de 'i' en 'inc_dir', con el patr¢n de unos de 'dto'
   int j,k;

   *inc_dir=0;
   for(j=0,k=0;j<32;j++){
    if(MAP_lee_bit_de_int(j,dto)){
     MAP_escribe_bit_de_int(j,inc_dir,MAP_lee_bit_de_int(k,i));
     k++;
    }
   }
   
   return 0;
}

int MAPU_incremento_de_dir(unsigned int *inc_dir,unsigned int dto, int i)
{//copia el contenido de 'i' en 'inc_dir', con el patr¢n de unos de 'dto'
   if((dto&0x1f)==0x10){//caso mas com˙n, separaciÛn == 2
    *inc_dir=i<<4;
    return 0;
   }
   if((dto&0x3f)==0x20){//separaciÛn == 4
    *inc_dir=i<<5;
    return 0;
   }
   if((dto&0x7f)==0x40){//separaciÛn == 8
    *inc_dir=i<<6;
    return 0;
   }
   if(!dto){// un bit, dto==0
    *inc_dir=0;
    return 0;
   }
   {
    int j,k;
    k=i;
    if(!(dto&0x7f)){//separaciÛn >= 16
     k<<=7;
     for(j=7;!(dto&(1<<j));j++,k<<=1);
     *inc_dir=k;   
     return 0;    
    }
    for(j=0;!(dto&(1<<j));j++,k<<=1);
    *inc_dir=k;
   }
   return 0;
}

/* funci¢n que calcula la selecci¢n por patr¢n, con los bits de un 'int'
*/
unsigned int MAP_calcula_seleccion_por_patron_int(
                   unsigned int sp_dato,    // dato de la selecci¢n por patr¢n
                   unsigned int _sp_dir,    // direcci¢n de la selecci¢n por patr¢n
                   unsigned int tam,        // tama§o en bits
                   unsigned int _primer_uno) // primer uno del dato
{
   int i,j;
   unsigned int sp_dir,salida;
   unsigned int primer_uno;

   sp_dir=_sp_dir&(~sp_dato);
   if(_primer_uno==0) primer_uno=1;
   else               primer_uno=_primer_uno;
   salida=0; j=0;
   for(i=sp_dir;i<tam;i+=primer_uno){
    if((sp_dato|sp_dir)!=(sp_dato|i)) continue;
    MAP_escribe_bit_de_int(i,(int *)&salida,1);
    j++;
   }

   return salida;
}

#endif






/*******************************************************************************
                         AritmÇtica
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_ARITMETICAS_SUMA_MAP


//#ifndef MAP_CONTROLA_SUMA_CON_DOS_AUXILIARES
// #define MAP_CONTROLA_SUMA_CON_DOS_AUXILIARES  8
//#endif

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

   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);

   //compara el bit de acarreo
   //- si es cero escribe unos y no incrementa
   _F_MAP(map,0,0, 0,m4,spc_dato,dir|dto1);
   if(dto_completo>dto1){
    //traslada la comparaci¢n al £ltimo bit de la palabra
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
   else         primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
     primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|j,dir|dto_izq1,spc_dato,primer_uno);
     _F_MAP(map,2,salto, 0, 0,spc_dato,dir|dto_izq1);
    }
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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

#endif





#ifndef DEFINE_FUNCIONES_ARITMETICAS_RESTA_MAP

/* Resta en complemento a dos, con dos l°neas auxiliares
*/
int MAPOLUE_resta_con_dos_auxiliares_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2)    // auxiliar 2
{
   if(MAPOLUE_complemento_c2(map,spc_dato,spc_dir,b,x1,x2,7)) return MAP_ERR_REST;
   if(MAPOL_copia(map,spc_dato,spc_dir,x1,b)) return MAP_ERR_REST;
   if(MAPOLUE_suma_con_dos_auxiliares_c2(
               map,spc_dato,spc_dir,a,b,r,x1,x2)) return MAP_ERR_REST;

   return 0;
}

/* Resta en complemento a dos, con una l°nea auxiliar.
*/
int MAPOLUE_resta_con_un_auxiliar_c2(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   if(MAPOLUE_complemento_c2(map,spc_dato,spc_dir,b,r,x1,7)) return MAP_ERR_REST;
   if(MAPOL_copia(map,spc_dato,spc_dir,r,b)) return MAP_ERR_REST;
   if(MAPOLUE_suma_con_un_auxiliar_c2(
               map,spc_dato,spc_dir,a,b,r,x1)) return MAP_ERR_REST;

   return 0;
}

/* Resta en complemento a uno, con dos l°neas auxiliares
*/
int MAPOLUE_resta_con_dos_auxiliares_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2)    // auxiliar 2
{
   if(MAPOL_complemento_c1(map,spc_dato,spc_dir,b,x1)) return MAP_ERR_REST;
   if(MAPOL_copia(map,spc_dato,spc_dir,x1,b)) return MAP_ERR_REST;
   if(MAPOLUE_suma_con_dos_auxiliares_c1(
               map,spc_dato,spc_dir,a,b,r,x1,x2)) return MAP_ERR_REST;

   return 0;
}

/* Resta en complemento a uno, con una l°nea auxiliar
*/
int MAPOLUE_resta_con_un_auxiliar_c1(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   if(MAPOL_complemento_c1(map,spc_dato,spc_dir,b,x1)) return MAP_ERR_REST;
   if(MAPOL_copia(map,spc_dato,spc_dir,x1,b)) return MAP_ERR_REST;
   if(MAPOLUE_suma_con_un_auxiliar_c1(
               map,spc_dato,spc_dir,a,b,r,x1)) return MAP_ERR_REST;

   return 0;
}

#endif





#ifndef DEFINE_FUNCIONES_ARITMETICAS_MULTIPLICACION_MAP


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

  RESTRICCIONES DE UBICACI‡N:
  
  x1,s,x3,x4,x5,x6: con ubicaci¢n especial
  a y b: en cualquier posici¢n
  x2: en cualquier posici¢n, menos en el orden especial (a la izquierda)

  Ning£n dato se tiene que superponer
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
   //              a,   b,   s,  x1,  x2,  x3,  x4,  x5,  x6
   unsigned int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8,  m9;
   unsigned int dir1,dir2,dir3,dir4,dir5,dir6,dir7,dir8,dir9;
   unsigned int dto1,dto2,dto3,dto4,dto5,dto6,dto7,dto8,dto9;
   unsigned int dir_mitad,dto_mitad;//para los datos que se dividen: x1, s y x3
   unsigned int dto_desp,//dato para el desplazamiento
                dto_s1,//selecciona 4 bits
                dto_s2;//selecciona el resto de los bits
   unsigned int dto_aux,dir_aux,dir_ultimo_bit1,dir_ultimo_bit2;
   unsigned int m_suma1,m_suma2;//suma de m†scaras
   unsigned int m_a,m_b,dir_a,dir_b,simetria_ayb;
   int tam;
   unsigned int dto,dir;
   int i,cont;
   int salto;
   unsigned int dto_suma,dir_suma;
   unsigned int dto_completo;
   unsigned int primer_uno,mascara_primer_uno,_primer_uno,primer_uno_spc;
   unsigned int spc_dato=_spc_dato,spc_dir=_spc_dir;
   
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

   //if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_MULT|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_MULT|MAP_ERR_FD_EN_REPRESENTACION;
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
   primer_uno_spc=0;//MAP_primer_uno_de_dato(spc_dato);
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
   //posici¢n de x2
   if((dir5&mascara_primer_uno)==0) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   //separaci¢n
   if(dto4&1) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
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
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,primer_uno);
     _F_MAP(map,2,salto, 0,m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
     //copia negativo
     _F_MAP(map,0,0, 0,m_a,dto,dir|dir_a);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,primer_uno);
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
    // borra x2 y s
    _F_MAP(map,0,0, 0, 0,dto|mascara_primer_uno,dir);
    _F_MAP(map,1,0, 0,m5,dto,dir|dir5);
    _F_MAP(map,1,0, 0,m3,dto,dir);
    if((dir_a&dir_mitad)==0){//a, no se desplaza
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir5;
     if((dir_b&dir_mitad)==0){//b se desplaza a la izquierda
      //copia b en s
      _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
      if(dir3<dir_b){
       salto=MAP_recorrido_con_salto_descendente(
                  map,dir|dir_b,dir,dto_suma,primer_uno);
       _F_MAP(map,2,salto, 0, 0,dto_suma,dir);
      }
      _F_MAP(map,1,0,m3,m3,dto_suma,dir);
      
      MAPLUSE_desplazamiento_a_la_izquierda_pot2(
               map,spc_dato,dto3,dir,m3,tam);
      //copia de s a x2
      _F_MAP(map,0,0,m3,m3,dto_suma,dir|dir_mitad);
      salto=MAP_recorrido_con_salto_ascendente(
                map,dir|dir_mitad,dir_suma|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,7,0,m5,m5,dto_suma,dir_suma|dir_mitad);
     }
     else{// b no se desplaza
      _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
      if((dir5|dir_mitad)>dir_b){
       salto=MAP_recorrido_con_salto_ascendente(
                  map,dir|dir_b,dir_suma|dir_mitad,dto_suma,primer_uno);
       _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma|dir_mitad);
      }
      else if((dir5|dir_mitad)<dir_b){
       salto=MAP_recorrido_con_salto_descendente(
                  map,dir|dir_b,dir_suma|dir_mitad,dto_suma,primer_uno);
       _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma|dir_mitad);
      }
      else{
       _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma|dir_mitad);
      }
     }
     //copia a en x2
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir5>dir_a){
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_a,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma);
     }
     else if(dir5<dir_a){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma);
     }
     else{
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
     }
    }
    else{//a, se desplaza a la derecha
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir_mitad|dir5;

     //copia a en s
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir_mitad<dir_a){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir|dir_mitad);
     }
     _F_MAP(map,1,0,m3,m3,dto_suma,dir|dir_mitad);
      
     MAPLUSE_desplazamiento_a_la_derecha_pot2(
              map,spc_dato,dto3,dir,m3,tam);
     //copia de s a x2
     _F_MAP(map,0,0,m3,m3,dto_suma,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir|dir5,dto_suma,primer_uno);
     _F_MAP(map,7,0,m5,m5,dto_suma,dir|dir5);

     //copia b en x2
     _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
     if((dir5|dir_mitad)>dir_b){
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_b,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma);
     }
     else if((dir5|dir_mitad)<dir_b){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_b,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma);
     }
     else{
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
     }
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
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,primer_uno);
    _F_MAP(map,2,salto, 0,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    //copia negativo
    _F_MAP(map,0,0, 0,m5,dto,dir|dir5);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,primer_uno);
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
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,spc_dato,primer_uno_spc);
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
    //desplazamiento a la derecha de un bit de x2 y s
    MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto3,dir,m3,1);
    MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto5,dir|dir5,m5,1);
    //suma de cuatro bits entre x1 y s, el resultado queda en x3 y x4
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato|dto_s2,dto_s1,dir_suma,m4,m3, m6,m7,m8);
    //expande el primer bit de s
    _F_MAP(map,0,0,m3,m3,spc_dato,dir);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,spc_dato,primer_uno_spc);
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
    else       _primer_uno=primer_uno_spc;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma|dto_s1,dir_aux|dto_s1,dto_aux,_primer_uno);
    _F_MAP(map,7,salto,m5,m5,dto_aux,dir_aux|dto_s1);
   }
   //suma completa
   _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m6,dto_suma,dir_suma);
   _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma|dir5);
   _F_MAP(map,0,0,m5,m5,spc_dato,dir|dto7|dir5);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir_suma|dir5,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,7,salto,m6,m6,dto_suma,dir_suma);
   MAPOLUE_suma_con_dos_auxiliares_cdym(
            map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);
   _F_MAP(map,0,0, 0, 0,dto_suma|dto_completo,dir_suma);
   _F_MAP(map,1,0, 0,m5,dto_suma,dir_suma|dir5);
   _F_MAP(map,1,0, 0,m3,dto_suma,dir_suma);
   _F_MAP(map,0,0,m7,m7,dto_suma,dir_suma);
   _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);

   cont=4;
   while(cont<tam){
    for(i=0;i<4;i++){//pasa 4 veces
     //desplazamiento a la derecha de un bit de x2 y s
     MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto3,dir,m3,1);
     MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto5,dir|dir5,m5,1);
     //suma de cuatro bits entre x1 y s, el resultado queda en x3 y x4
     MAPOLUE_suma_con_dos_auxiliares_cdym(
              map,spc_dato|dto_s2,dto_s1,dir_suma,m4,m3, m6,m7,m8);
     //expande el primer bit de s
     _F_MAP(map,0,0,m3,m3,spc_dato,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,spc_dato,primer_uno_spc);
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
     else       _primer_uno=primer_uno_spc;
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
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma|dir5,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m6,m6,dto_suma,dir_suma);
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);
    _F_MAP(map,0,0, 0, 0,dto_suma|dto_completo,dir_suma);
    _F_MAP(map,1,0, 0,m5,dto_suma,dir_suma|dir5);
    _F_MAP(map,1,0, 0,m3,dto_suma,dir_suma);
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
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto,m_a,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_a,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }

   if(dir_ultimo_bit1<dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_b,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }
   
   _F_MAP(map,0,0,m4,m4,spc_dato,dir|dir4|dto4);
   //traslada a la £ltima celda
   if((dir4|dto4)<(dir4|dir_mitad|dto_completo)){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir4|dto4,dir|dir_mitad|dto_completo,
               spc_dato,primer_uno_spc);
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
   //              a,   b,   s,  x1,  x2,  x3,  x4,  x5,  x6
   unsigned int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8,  m9;
   unsigned int dir1,dir2,dir3,dir4,dir5,dir6,dir7,dir8,dir9;
   unsigned int dto1,dto2,dto3,dto4,dto5,dto6,dto7,dto8,dto9;
   unsigned int dir_mitad,dto_mitad;//para los datos que se dividen: x1, s y x3
   unsigned int dto_desp,//dato para el desplazamiento
                dto_s1,//selecciona 4 bits
                dto_s2;//selecciona el resto de los bits
   unsigned int dto_aux,dir_aux,dir_ultimo_bit1,dir_ultimo_bit2;
   unsigned int m_suma1,m_suma2;//suma de m†scaras
   unsigned int m_a,m_b,dir_a,dir_b,simetria_ayb;
   int tam;
   unsigned int dto,dir;
   int i,cont;
   int salto;
   unsigned int dto_suma,dir_suma;
   unsigned int ultimo_bit,dto_completo;
   unsigned int primer_uno,mascara_primer_uno,_primer_uno,primer_uno_spc;
   unsigned int spc_dato=_spc_dato,spc_dir=_spc_dir;
   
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

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_MULT|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_MULT|MAP_ERR_FD_EN_REPRESENTACION;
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
   primer_uno_spc=0;//MAP_primer_uno_de_dato(spc_dato);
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
   //posici¢n de x2
   if((dir5&mascara_primer_uno)==0) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   //separaci¢n
   if(dto4&1) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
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
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,primer_uno);
     _F_MAP(map,2,salto, 0,m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
     //copia negativo
     _F_MAP(map,0,0, 0,m_a,dto,dir|dir_a);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,primer_uno);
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
    // borra x2 y s
    _F_MAP(map,0,0, 0, 0,dto|mascara_primer_uno,dir);
    _F_MAP(map,1,0, 0,m5,dto,dir|dir5);
    _F_MAP(map,1,0, 0,m3,dto,dir);
    if((dir_a&dir_mitad)==0){//a, no se desplaza
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir5;
     if((dir_b&dir_mitad)==0){//b se desplaza a la izquierda
      //copia b en s
      _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
      if(dir3<dir_b){
       salto=MAP_recorrido_con_salto_descendente(
                  map,dir|dir_b,dir,dto_suma,primer_uno);
       _F_MAP(map,2,salto, 0, 0,dto_suma,dir);
      }
      _F_MAP(map,1,0,m3,m3,dto_suma,dir);
      
      MAPLUSE_desplazamiento_a_la_izquierda_pot2(
               map,spc_dato,dto3,dir,m3,tam);
      //copia de s a x2
      _F_MAP(map,0,0,m3,m3,dto_suma,dir|dir_mitad);
      salto=MAP_recorrido_con_salto_ascendente(
                map,dir|dir_mitad,dir_suma|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,7,0,m5,m5,dto_suma,dir_suma|dir_mitad);
     }
     else{// b no se desplaza
      _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
      if((dir5|dir_mitad)>dir_b){
       salto=MAP_recorrido_con_salto_ascendente(
                  map,dir|dir_b,dir_suma|dir_mitad,dto_suma,primer_uno);
       _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma|dir_mitad);
      }
      else if((dir5|dir_mitad)<dir_b){
       salto=MAP_recorrido_con_salto_descendente(
                  map,dir|dir_b,dir_suma|dir_mitad,dto_suma,primer_uno);
       _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma|dir_mitad);
      }
      else{
       _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma|dir_mitad);
      }
     }
     //copia a en x2
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir5>dir_a){
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_a,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma);
     }
     else if(dir5<dir_a){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma);
     }
     else{
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
     }
    }
    else{//a, se desplaza a la derecha
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir_mitad|dir5;

     //copia a en s
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir_mitad<dir_a){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir|dir_mitad);
     }
     _F_MAP(map,1,0,m3,m3,dto_suma,dir|dir_mitad);
      
     MAPLUSE_desplazamiento_a_la_derecha_pot2(
              map,spc_dato,dto3,dir,m3,tam);
     //copia de s a x2
     _F_MAP(map,0,0,m3,m3,dto_suma,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir|dir5,dto_suma,primer_uno);
     _F_MAP(map,7,0,m5,m5,dto_suma,dir|dir5);

     //copia b en x2
     _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
     if((dir5|dir_mitad)>dir_b){
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_b,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma);
     }
     else if((dir5|dir_mitad)<dir_b){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_b,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma);
     }
     else{
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
     }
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
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,primer_uno);
    _F_MAP(map,2,salto, 0,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    //copia negativo
    _F_MAP(map,0,0, 0,m5,dto,dir|dir5);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,primer_uno);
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
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,spc_dato,primer_uno_spc);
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
    //desplazamiento a la derecha de un bit de x2 y s
    MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto3,dir,m3,1);
    MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto5,dir|dir5,m5,1);
    //suma de cuatro bits entre x1 y s, el resultado queda en x3 y x4
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato|dto_s2,dto_s1,dir_suma,m4,m3, m6,m7,m8);
    //expande el primer bit de s
    _F_MAP(map,0,0,m3,m3,spc_dato,dir);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,spc_dato,primer_uno_spc);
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
    else       _primer_uno=primer_uno_spc;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma|dto_s1,dir_aux|dto_s1,dto_aux,_primer_uno);
    _F_MAP(map,7,salto,m5,m5,dto_aux,dir_aux|dto_s1);
   }
   //suma completa
   _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m6,dto_suma,dir_suma);
   _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma|dir5);
   _F_MAP(map,0,0,m5,m5,spc_dato,dir|dto7|dir5);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir_suma|dir5,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,7,salto,m6,m6,dto_suma,dir_suma);
   MAPOLUE_suma_con_dos_auxiliares_cdym(
            map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);
   _F_MAP(map,0,0, 0, 0,dto_suma|dto_completo,dir_suma);
   _F_MAP(map,1,0, 0,m5,dto_suma,dir_suma|dir5);
   _F_MAP(map,1,0, 0,m3,dto_suma,dir_suma);
   _F_MAP(map,0,0,m7,m7,dto_suma,dir_suma);
   _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);

   cont=4;
   while(cont<tam){
    for(i=0;i<4;i++){//pasa 4 veces
     //desplazamiento a la derecha de un bit de x2 y s
     MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto3,dir,m3,1);
     MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto5,dir|dir5,m5,1);
     //suma de cuatro bits entre x1 y s, el resultado queda en x3 y x4
     MAPOLUE_suma_con_dos_auxiliares_cdym(
              map,spc_dato|dto_s2,dto_s1,dir_suma,m4,m3, m6,m7,m8);
     //expande el primer bit de s
     _F_MAP(map,0,0,m3,m3,spc_dato,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,spc_dato,primer_uno_spc);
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
     else       _primer_uno=primer_uno_spc;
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
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma|dir5,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m6,m6,dto_suma,dir_suma);
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);
    _F_MAP(map,0,0, 0, 0,dto_suma|dto_completo,dir_suma);
    _F_MAP(map,1,0, 0,m5,dto_suma,dir_suma|dir5);
    _F_MAP(map,1,0, 0,m3,dto_suma,dir_suma);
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
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto,m_a,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_a,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }

   if(dir_ultimo_bit1<dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_b,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }
   
   _F_MAP(map,0,0,m4,m4,spc_dato,dir|dir4|dto4);
   //traslada a la £ltima celda
   if((dir4|dto4)<(dir4|dir_mitad|dto_completo)){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir4|dto4,dir|dir_mitad|dto_completo,
               spc_dato,primer_uno_spc);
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

#endif




#ifndef DEFINE_FUNCIONES_ARITMETICAS_DIVISION_MAP


/*   ORDEN DE DATOS PARA LA DIVISI‡N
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
  ≥   ≥ x4≥   ≥ x4≥   ≥ x4≥   ≥ x4≥ 4
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x5≥   ≥ x5≥   ≥ x5≥   ≥ x5≥ 5
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
  b: divisor
  a: dividendo
  s: cociente
  x1,x2,x3,x4,x5: auxiliares

  RESTRICCIONES DE UBICACI‡N:
  x1,s,x3,x4,x5: con ubicaci¢n especial
  a y b: en cualquier posici¢n
  x2: en cualquier posici¢n, menos en el orden especial (a la izquierda)

  Ning£n dato se tiene que superponer
*/

/* Divisi¢n en complemento a dos
*/
int MAPOLUES_division_c2(MAP *map, // puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 2l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 2l
        MAP_FORMATO_DE_DATO *x5)    // auxiliar 5, 2l
{
   //              a,   b,   s,  x1,  x2,  x3,  x4,  x5
   unsigned int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8;
   unsigned int dir1,dir2,dir3,dir4,dir5,dir6,dir7,dir8;
   unsigned int dto1,dto2,dto3,dto4,dto5,dto6,dto7,dto8;
   unsigned int dir_mitad,dto_mitad;//para los datos que se dividen: x1 y x2
   unsigned int dto_desp,//dato para el desplazamiento
                dto_s1,//selecciona 4 bits
                dto_s2;//selecciona el resto de los bits
   unsigned int dto_aux,dir_aux,dir_ultimo_bit1,dir_ultimo_bit2;
   unsigned int m_suma1,m_suma2;//suma de m†scaras
   unsigned int m_a,m_b,dir_a,dir_b,simetria_ayb;
   int tam;
   unsigned int dto,dir;
   int i,cont;
   int salto;
   unsigned int dto_suma,dir_suma;
   unsigned int ultimo_bit,dto_completo;
   unsigned int primer_uno,mascara_primer_uno,_primer_uno,primer_uno_spc;
   unsigned int spc_dato=_spc_dato,spc_dir=_spc_dir;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(s)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(x1,s)) return MAP_ERR_DIVI|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x3)) return MAP_ERR_DIVI|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x4)) return MAP_ERR_DIVI|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x5)) return MAP_ERR_DIVI|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x2)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_UNIFORME;

   //if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_DIVI|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_DIVI|MAP_ERR_FD_EN_REPRESENTACION;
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

   primer_uno=MAPU_primer_uno_de_dato(dto4);
   primer_uno_spc=0;//MAP_primer_uno_de_dato(spc_dato);
   mascara_primer_uno=primer_uno-1;
   dir_mitad=dto3&(~(dto3>>1));
   dto_mitad=dto1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3; dir4&=~dto4;
   dir5&=~dto5; dir6&=~dto6; dir7&=~dto7; dir8&=~dto8;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto4,spc_dir|dir4)) return MAP_ERR_DIVI|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto4&1) return MAP_ERR_DIVI|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto1)) return MAP_ERR_DIVI|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_DIVI|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto5)) return MAP_ERR_DIVI|MAP_ERR_SP_S_DISTINTO;
   //tama§o
   if(dir_mitad&dto1) return MAP_ERR_DIVI|MAP_ERR_SP_OTRO;
   if(dir_mitad&dto2) return MAP_ERR_DIVI|MAP_ERR_SP_OTRO;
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

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m4;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m6;
   if(m_suma1==m_suma2) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m7;
   if(m_suma1==m_suma2) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m8;
   if(m_suma1==m_suma2) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;

   m_suma1=m3|m4|m6|m7|m8;
   //a
   if(m1&m_suma1){
    if((dir1&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1&m5){
    if((dir1&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   }
   //b
   if(m2&m_suma1){
    if((dir2&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2&m5){
    if((dir2&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   }

   if((dir3&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
#endif

   dto=dto4|spc_dato;
   dir=dir4|spc_dir;
   tam=a->tam;

   dir_a=dir1; m_a=m1;// dividendo
   dir_b=dir2; m_b=m2;// divisor

   //detecta si a y b se pueden convertir al mismo tiempo
   simetria_ayb=0;
   if(((dir_a&dir_mitad)==0)&&(dir_b&dir_mitad)&&
      ((dir_a&mascara_primer_uno)==(dir_b&mascara_primer_uno))&&
      (m_a==m_b)) simetria_ayb=1;
   ////////////////////////////////////////////////////////////////
   // CONVERSI‡N DEL DIVIDENDO EN POSITIVO Y EL DIVISOR EN NEGATIVO
   ////////////////////////////////////////////////////////////////
   dto_completo=dto1|mascara_primer_uno;
   if(simetria_ayb){
    // borra x1, s y x3
    _F_MAP(map,0,0,0,0,dto,dir);
    _F_MAP(map,1,0,0,m3|m4|m6,dto,dir);
    //traslada el £ltimo bit de a y b a la £ltima celda
    dto_suma=spc_dato|dir_mitad;
    dir_suma=dir|dir_a|dto1;
    _F_MAP(map,0,0,m_a,m_a,spc_dato,dir|dir_a|dto1);//positivo
    _F_MAP(map,0,0,  0,m_b,spc_dato,dir|dir_b|dto1);//negativo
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
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,primer_uno);
     _F_MAP(map,2,salto, 0,m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
     //copia negativo
     _F_MAP(map,0,0, 0,m_a,dto,dir|dir_a);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,primer_uno);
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
    m_suma2=m4|m3|m6;
    _F_MAP(map,0,0, m3, m_suma2,dto,dir);
    _F_MAP(map,1,0, m_suma1, m_suma1,dto,dir);

    _F_MAP(map,0,0, m3, m3|m6,dto,dir);
    _F_MAP(map,1,0, m6, m_suma1,dto,dir);
   }
   else{///////////////////////////////////////////
    // borra s y x2
    _F_MAP(map,0,0, 0, 0,dto|dir5,dir);
    _F_MAP(map,1,0, 0,m5,dto,dir|dir5);
    _F_MAP(map,1,0, 0,m3,dto,dir);
    if((dir_a&dir_mitad)==0){//a, no se desplaza
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir5;
     //copia a en x2
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir5>dir_a){
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_a,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma);
     }
     else if(dir5<dir_a){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma);
     }
     else{
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
     }
    }
    else{//a, se desplaza a la derecha
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir_mitad|dir5;

     //copia a en s
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir_mitad<dir_a){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir|dir_mitad);
     }
     _F_MAP(map,1,0,m3,m3,dto_suma,dir|dir_mitad);
      
     MAPLUSE_desplazamiento_a_la_derecha_pot2(
              map,spc_dato,dto3,dir,m3,tam);
     //copia de s a x2
     _F_MAP(map,0,0,m3,m3,dto_suma,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir|dir5,dto_suma,primer_uno);
     _F_MAP(map,7,0,m5,m5,dto_suma,dir|dir5);
    }

    // borra s
    _F_MAP(map,0,0, 0, 0,dto,dir);
    _F_MAP(map,1,0, 0,m3,dto,dir);
    if((dir_b&dir_mitad)==0){//b se desplaza a la izquierda
     //copia b en s
     _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
     if(dir3<dir_b){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_b,dir,dto_suma,primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir);
     }
     _F_MAP(map,1,0,m3,m3,dto_suma,dir);
      
     MAPLUSE_desplazamiento_a_la_izquierda_pot2(
              map,spc_dato,dto3,dir,m3,tam);
     //copia de s a x2
     _F_MAP(map,0,0,m3,m3,dto_suma,dir|dir_mitad);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir|dir_mitad,dir_suma|dir_mitad,dto_suma,primer_uno);
     _F_MAP(map,7,0,m5,m5,dto_suma,dir_suma|dir_mitad);
    }
    else{// b no se desplaza
     _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
     if((dir5|dir_mitad)>dir_b){
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_b,dir_suma|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma|dir_mitad);
     }
     else if((dir5|dir_mitad)<dir_b){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_b,dir_suma|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma|dir_mitad);
     }
     else{
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma|dir_mitad);
     }
    }
    
    //transforma a y b, que se encuentran en x2
    // borra x1, s y x3
    _F_MAP(map,0,0,0,0,dto,dir);
    _F_MAP(map,1,0,0,m3|m4|m6,dto,dir);
    //traslada el £ltimo bit de a y b a la £ltima celda
    dto_suma=spc_dato|dir_mitad;
    dir_suma=dir|dir5|dto1;

    _F_MAP(map,0,0,m5,m5,spc_dato,dir_suma);//positivo
    _F_MAP(map,0,0, 0,m5,spc_dato,dir_suma|dir_mitad);//negativo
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
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,primer_uno);
    _F_MAP(map,2,salto, 0,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    //copia negativo
    _F_MAP(map,0,0, 0,m5,dto,dir|dir5);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,primer_uno);
    _F_MAP(map,2,salto,m3,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);

    //incrementa si es negativo
    MAPLOUET3_incremento_cdym(
               map,spc_dato|dir_mitad,dto1,dir,m4,m6,MAP_SEL_P_MEDIO);
    //fin de incremento
    m_suma1=m4|m6;
    m_suma2=m4|m3|m6;
    _F_MAP(map,0,0, m3, m_suma2,dto,dir);
    _F_MAP(map,1,0, m_suma1, m_suma1,dto,dir);

    _F_MAP(map,0,0, m3, m3|m6,dto,dir);
    _F_MAP(map,1,0, m6, m_suma1,dto,dir);
   }
   ///////////////////////////////////////////////////////////
   // INICIALIZA LOS VALORES PARA LA DIVISI‡N
   ///////////////////////////////////////////////////////////
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto|dir5,dir);
   _F_MAP(map,1,0, 0, m5,dto,dir|dir5);//borra x2
   _F_MAP(map,1,0, 0, m3|m6|m7|m8,dto,dir);//borra s,x3,x4 y x5
   //copia b de x1 en s, y borra
   _F_MAP(map,0,0,m4,m4,spc_dato|dto1,dir|dir_mitad);
   _F_MAP(map,1,0,m3,m4|m3,spc_dato|dto1,dir|dir_mitad);

   ///////////////////////////////////////////////////////////
   // COMIENZO DE LA DIVISI‡N
   ///////////////////////////////////////////////////////////
   //       a,   b,   s,  x1,  x2,  x3,  x4,  x5
   //int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8;
   dir_suma=dir|dir5;
   dto_suma=spc_dato|dto4;
   dto_completo=dto4|mascara_primer_uno;

   for(i=0;i<tam;i++){
    //desplazamiento de un bit a la derecha de s
    //escribe uno en el £ltimo bit
    MAPLU_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto3,dir|dir3,m3,1);
    //desplazamiento de un bit a la izquierda de x2
    MAPLU_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto5,dir_suma,m5,1);
    
    //suma completa de doble longitud entre x1 y s,
    //el resultado queda en x3 y x4
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato,dto4,dir,m4,m3, m6,m7,m8);
    //traslada el bit de signo "positivo", a la £ltima celda
    _F_MAP(map,0,0, 0,m6,spc_dato,dir|dto4);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto4,dir|dto_completo,spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dto_completo);
    //expande
    MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto5,dir5);
    //escribe en forma condicional un uno en el primer bit de x2
    _F_MAP(map,1,0,m3,m3,spc_dato,dir_suma);
    //traslada a la celda posterior
    if((dir_suma)>(dir|1)){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir|1,dto,primer_uno);
     _F_MAP(map,2,salto, 0, 0,dto,dir|1);
    }
    //copia x3 en x1
    _F_MAP(map,3,0, 0,m4,dto,dir);
    _F_MAP(map,2,0,m6,m6,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
   }

   //Calcula parte fraccionaria

   //preparaci¢n
   MAPLU_desplazamiento_a_la_izquierda_pot2(
          map,spc_dato,dto4,dir,m4,tam);
   MAPLU_desplazamiento_a_la_izquierda_pot2(
          map,spc_dato,dto3,dir,m3,tam);

   for(i=0;i<tam;i++){
    //desplazamiento de un bit a la derecha de s
    //escribe uno en el £ltimo bit
    MAPLU_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto3,dir|dir3,m3,1);
    //desplazamiento de un bit a la izquierda de x2
    MAPLU_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto5,dir_suma,m5,1);
    
    //suma completa de doble longitud entre x1 y s,
    //el resultado queda en x3 y x4
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato,dto4,dir,m4,m3, m6,m7,m8);
    //traslada el bit de signo "positivo", a la £ltima celda
    _F_MAP(map,0,0, 0,m6,spc_dato,dir|dto4);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto4,dir|dto_completo,spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dto_completo);
    //expande
    MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto5,dir5);
    //escribe en forma condicional un uno en el primer bit de x2
    _F_MAP(map,1,0,m3,m3,spc_dato,dir_suma);
    //traslada a la celda posterior
    if((dir_suma)>(dir|1)){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir|1,dto,primer_uno);
     _F_MAP(map,2,salto, 0, 0,dto,dir|1);
    }
    //copia x3 en x1
    _F_MAP(map,3,0, 0,m4,dto,dir);
    _F_MAP(map,2,0,m6,m6,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
   }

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
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto,m_a,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_a,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }

   if(dir_ultimo_bit1<dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_b,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }
   
   _F_MAP(map,0,0,m4,m4,spc_dato,dir|dto4);
   //traslada a la £ltima celda
   if(dto4<dto_completo){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto4,dir|dto_completo,spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dto_completo);
   }
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto4,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);

   ////////  copia x2 en s  ////////
   // cambia la ubicaci¢n del resultado
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   _F_MAP(map,0,0,m5,m5,dto,dir|dir5);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir|dir5,dir,dto,primer_uno);
   _F_MAP(map,3,salto,m3,m3,dto,dir);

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


/* Divisi¢n en complemento a uno
*/
int MAPOLUES_division_c1(MAP *map, // puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 2l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 2l
        MAP_FORMATO_DE_DATO *x5)    // auxiliar 5, 2l
{
   //              a,   b,   s,  x1,  x2,  x3,  x4,  x5
   unsigned int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8;
   unsigned int dir1,dir2,dir3,dir4,dir5,dir6,dir7,dir8;
   unsigned int dto1,dto2,dto3,dto4,dto5,dto6,dto7,dto8;
   unsigned int dir_mitad,dto_mitad;//para los datos que se dividen: x1 y x2
   unsigned int dto_desp,//dato para el desplazamiento
                dto_s1,//selecciona 4 bits
                dto_s2;//selecciona el resto de los bits
   unsigned int dto_aux,dir_aux,dir_ultimo_bit1,dir_ultimo_bit2;
   unsigned int m_suma1,m_suma2;//suma de m†scaras
   unsigned int m_a,m_b,dir_a,dir_b,simetria_ayb;
   int tam;
   unsigned int dto,dir;
   int i,cont;
   int salto;
   unsigned int dto_suma,dir_suma;
   unsigned int ultimo_bit,dto_completo;
   unsigned int primer_uno,mascara_primer_uno,_primer_uno,primer_uno_spc;
   unsigned int spc_dato=_spc_dato,spc_dir=_spc_dir;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(s)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(x1,s)) return MAP_ERR_DIVI|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x3)) return MAP_ERR_DIVI|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x4)) return MAP_ERR_DIVI|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x5)) return MAP_ERR_DIVI|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x2)) return MAP_ERR_DIVI|MAP_ERR_FD_NO_UNIFORME;

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_DIVI|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_DIVI|MAP_ERR_FD_EN_REPRESENTACION;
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

   primer_uno=MAPU_primer_uno_de_dato(dto4);
   primer_uno_spc=0;//MAP_primer_uno_de_dato(spc_dato);
   mascara_primer_uno=primer_uno-1;
   dir_mitad=dto3&(~(dto3>>1));
   dto_mitad=dto1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3; dir4&=~dto4;
   dir5&=~dto5; dir6&=~dto6; dir7&=~dto7; dir8&=~dto8;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto4,spc_dir|dir4)) return MAP_ERR_DIVI|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto4&1) return MAP_ERR_DIVI|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto1)) return MAP_ERR_DIVI|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_DIVI|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto5)) return MAP_ERR_DIVI|MAP_ERR_SP_S_DISTINTO;
   //tama§o
   if(dir_mitad&dto1) return MAP_ERR_DIVI|MAP_ERR_SP_OTRO;
   if(dir_mitad&dto2) return MAP_ERR_DIVI|MAP_ERR_SP_OTRO;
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

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m4;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m6;
   if(m_suma1==m_suma2) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m7;
   if(m_suma1==m_suma2) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m8;
   if(m_suma1==m_suma2) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;

   m_suma1=m3|m4|m6|m7|m8;
   //a
   if(m1&m_suma1){
    if((dir1&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1&m5){
    if((dir1&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   }
   //b
   if(m2&m_suma1){
    if((dir2&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2&m5){
    if((dir2&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
   }

   if((dir3&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_DIVI|MAP_ERR_SP_SUPERPOSICION;
#endif

   dto=dto4|spc_dato;
   dir=dir4|spc_dir;
   tam=a->tam;

   dir_a=dir1; m_a=m1;// dividendo
   dir_b=dir2; m_b=m2;// divisor

   //detecta si a y b se pueden convertir al mismo tiempo
   simetria_ayb=0;
   if(((dir_a&dir_mitad)==0)&&(dir_b&dir_mitad)&&
      ((dir_a&mascara_primer_uno)==(dir_b&mascara_primer_uno))&&
      (m_a==m_b)) simetria_ayb=1;
   ////////////////////////////////////////////////////////////////
   // CONVERSI‡N DEL DIVIDENDO EN POSITIVO Y EL DIVISOR EN NEGATIVO
   ////////////////////////////////////////////////////////////////
   dto_completo=dto1|mascara_primer_uno;
   if(simetria_ayb){
    // borra x1, s y x3
    _F_MAP(map,0,0,0,0,dto,dir);
    _F_MAP(map,1,0,0,m3|m4|m6,dto,dir);
    //traslada el £ltimo bit de a y b a la £ltima celda
    dto_suma=spc_dato|dir_mitad;
    dir_suma=dir|dir_a|dto1;
    _F_MAP(map,0,0,m_a,m_a,spc_dato,dir|dir_a|dto1);//positivo
    _F_MAP(map,0,0,  0,m_b,spc_dato,dir|dir_b|dto1);//negativo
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
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,primer_uno);
     _F_MAP(map,2,salto, 0,m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
     //copia negativo
     _F_MAP(map,0,0, 0,m_a,dto,dir|dir_a);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,primer_uno);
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
    //transforma a 'b' en complemento a dos
    dir_suma=dir|dir_mitad;
    dto_suma=spc_dato|dto1;
    _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
    _F_MAP(map,1,0,m_suma1,m_suma1,dto_suma,dir_suma);
    MAPLOUET3_incremento_cdym(
               map,spc_dato,dto1,dir_suma,m4,m6,MAP_SEL_P_MEDIO);
    //fin de incremento
    m_suma1=m4|m6;
    m_suma2=m4|m3|m6;
    _F_MAP(map,0,0, m3, m_suma2,dto_suma,dir_suma);
    _F_MAP(map,1,0, m_suma1, m_suma1,dto_suma,dir_suma);

    _F_MAP(map,0,0, m3, m3|m6,dto_suma,dir_suma);
    _F_MAP(map,1,0, m6, m_suma1,dto_suma,dir_suma);
   }
   else{///////////////////////////////////////////
    // borra s y x2
    _F_MAP(map,0,0, 0, 0,dto|dir5,dir);
    _F_MAP(map,1,0, 0,m5,dto,dir|dir5);
    _F_MAP(map,1,0, 0,m3,dto,dir);
    if((dir_a&dir_mitad)==0){//a, no se desplaza
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir5;
     //copia a en x2
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir5>dir_a){
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_a,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma);
     }
     else if(dir5<dir_a){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma);
     }
     else{
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
     }
    }
    else{//a, se desplaza a la derecha
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir_mitad|dir5;

     //copia a en s
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir_mitad<dir_a){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir|dir_mitad);
     }
     _F_MAP(map,1,0,m3,m3,dto_suma,dir|dir_mitad);
      
     MAPLUSE_desplazamiento_a_la_derecha_pot2(
              map,spc_dato,dto3,dir,m3,tam);
     //copia de s a x2
     _F_MAP(map,0,0,m3,m3,dto_suma,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir|dir5,dto_suma,primer_uno);
     _F_MAP(map,7,0,m5,m5,dto_suma,dir|dir5);
    }

    // borra s
    _F_MAP(map,0,0, 0, 0,dto,dir);
    _F_MAP(map,1,0, 0,m3,dto,dir);
    if((dir_b&dir_mitad)==0){//b se desplaza a la izquierda
     //copia b en s
     _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
     if(dir3<dir_b){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_b,dir,dto_suma,primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir);
     }
     _F_MAP(map,1,0,m3,m3,dto_suma,dir);
      
     MAPLUSE_desplazamiento_a_la_izquierda_pot2(
              map,spc_dato,dto3,dir,m3,tam);
     //copia de s a x2
     _F_MAP(map,0,0,m3,m3,dto_suma,dir|dir_mitad);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir|dir_mitad,dir_suma|dir_mitad,dto_suma,primer_uno);
     _F_MAP(map,7,0,m5,m5,dto_suma,dir_suma|dir_mitad);
    }
    else{// b no se desplaza
     _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
     if((dir5|dir_mitad)>dir_b){
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_b,dir_suma|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma|dir_mitad);
     }
     else if((dir5|dir_mitad)<dir_b){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_b,dir_suma|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma|dir_mitad);
     }
     else{
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma|dir_mitad);
     }
    }
    
    //transforma a y b, que se encuentran en x2
    // borra x1, s y x3
    _F_MAP(map,0,0,0,0,dto,dir);
    _F_MAP(map,1,0,0,m3|m4|m6,dto,dir);
    //traslada el £ltimo bit de a y b a la £ltima celda
    dto_suma=spc_dato|dir_mitad;
    dir_suma=dir|dir5|dto1;

    _F_MAP(map,0,0,m5,m5,spc_dato,dir_suma);//positivo
    _F_MAP(map,0,0, 0,m5,spc_dato,dir_suma|dir_mitad);//negativo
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
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,primer_uno);
    _F_MAP(map,2,salto, 0,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    //copia negativo
    _F_MAP(map,0,0, 0,m5,dto,dir|dir5);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,primer_uno);
    _F_MAP(map,2,salto,m3,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);

    //transforma a 'b' en complemento a dos
    dir_suma=dir|dir_mitad;
    dto_suma=spc_dato|dto1;
    _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
    _F_MAP(map,1,0,m3|m6,m3|m6,dto_suma,dir_suma);
    MAPLOUET3_incremento_cdym(
               map,spc_dato,dto1,dir_suma,m4,m6,MAP_SEL_P_MEDIO);
    //fin de incremento
    m_suma1=m4|m6;
    m_suma2=m4|m3|m6;
    _F_MAP(map,0,0, m3, m_suma2,dto_suma,dir_suma);
    _F_MAP(map,1,0, m_suma1, m_suma1,dto_suma,dir_suma);

    _F_MAP(map,0,0, m3, m3|m6,dto_suma,dir_suma);
    _F_MAP(map,1,0, m6, m_suma1,dto_suma,dir_suma);
   }
   ///////////////////////////////////////////////////////////
   // INICIALIZA LOS VALORES PARA LA DIVISI‡N
   ///////////////////////////////////////////////////////////
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto|dir5,dir);
   _F_MAP(map,1,0, 0, m5,dto,dir|dir5);//borra x2
   _F_MAP(map,1,0, 0, m3|m6|m7|m8,dto,dir);//borra s,x3,x4 y x5
   //copia b de x1 en s, y borra
   _F_MAP(map,0,0,m4,m4,spc_dato|dto1,dir|dir_mitad);
   _F_MAP(map,1,0,m3,m4|m3,spc_dato|dto1,dir|dir_mitad);

   ///////////////////////////////////////////////////////////
   // COMIENZO DE LA DIVISI‡N
   ///////////////////////////////////////////////////////////
   //       a,   b,   s,  x1,  x2,  x3,  x4,  x5
   //int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8;
   dir_suma=dir|dir5;
   dto_suma=spc_dato|dto4;
   dto_completo=dto4|mascara_primer_uno;

   for(i=0;i<tam;i++){
    //desplazamiento de un bit a la derecha de s
    //escribe uno en el £ltimo bit
    MAPLU_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto3,dir|dir3,m3,1);
    //desplazamiento de un bit a la izquierda de x2
    MAPLU_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto5,dir_suma,m5,1);
    
    //suma completa de doble longitud entre x1 y s,
    //el resultado queda en x3 y x4
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato,dto4,dir,m4,m3, m6,m7,m8);
    //traslada el bit de signo "positivo", a la £ltima celda
    _F_MAP(map,0,0, 0,m6,spc_dato,dir|dto4);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto4,dir|dto_completo,spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dto_completo);
    //expande
    MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto5,dir5);
    //escribe en forma condicional un uno en el primer bit de x2
    _F_MAP(map,1,0,m3,m3,spc_dato,dir_suma);
    //traslada a la celda posterior
    if((dir_suma)>(dir|1)){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir|1,dto,primer_uno);
     _F_MAP(map,2,salto, 0, 0,dto,dir|1);
    }
    //copia x3 en x1
    _F_MAP(map,3,0, 0,m4,dto,dir);
    _F_MAP(map,2,0,m6,m6,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
   }

   //Calcula parte fraccionaria

   //preparaci¢n
   MAPLU_desplazamiento_a_la_izquierda_pot2(
          map,spc_dato,dto4,dir,m4,tam);
   MAPLU_desplazamiento_a_la_izquierda_pot2(
          map,spc_dato,dto3,dir,m3,tam);

   for(i=0;i<tam;i++){
    //desplazamiento de un bit a la derecha de s
    //escribe uno en el £ltimo bit
    MAPLU_desplazamiento_a_la_derecha_ca1_pot2(
           map,spc_dato,dto3,dir|dir3,m3,1);
    //desplazamiento de un bit a la izquierda de x2
    MAPLU_desplazamiento_a_la_izquierda_pot2(
           map,spc_dato,dto5,dir_suma,m5,1);
    
    //suma completa de doble longitud entre x1 y s,
    //el resultado queda en x3 y x4
    MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato,dto4,dir,m4,m3, m6,m7,m8);
    //traslada el bit de signo "positivo", a la £ltima celda
    _F_MAP(map,0,0, 0,m6,spc_dato,dir|dto4);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto4,dir|dto_completo,spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dto_completo);
    //expande
    MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto5,dir5);
    //escribe en forma condicional un uno en el primer bit de x2
    _F_MAP(map,1,0,m3,m3,spc_dato,dir_suma);
    
    //traslada a la celda posterior
    if((dir_suma)>(dir|1)){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir|1,dto,primer_uno);
     _F_MAP(map,2,salto, 0, 0,dto,dir|1);
    }
    //copia x3 en x1
    _F_MAP(map,3,0, 0,m4,dto,dir);
    _F_MAP(map,2,0,m6,m6,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
   }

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
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto,m_a,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_a,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }

   if(dir_ultimo_bit1<dir_ultimo_bit2){
    _F_MAP(map,0,0, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
    _F_MAP(map,0,0,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
    _F_MAP(map,0,0,m_b,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }
   
   _F_MAP(map,0,0,m4,m4,spc_dato,dir|dto4);
   //traslada a la £ltima celda
   if(dto4<dto_completo){
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto4,dir|dto_completo,spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dto_completo);
   }
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto4,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);

   ////////  copia x2 en s  ////////
   // cambia la ubicaci¢n del resultado
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   _F_MAP(map,0,0,m5,m5,dto,dir|dir5);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir|dir5,dir,dto,primer_uno);
   _F_MAP(map,3,salto,m3,m3,dto,dir);

   //si x1 es uno, invierte s
   _F_MAP(map,0,0,m4,m3|m4,dto,dir);
   _F_MAP(map,1,0,m3|m6,m3|m6,dto,dir);
   _F_MAP(map,0,0,m4,m6|m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);

   return 0;
}

#endif





/*******************************************************************************
                       Funciones matem†ticas
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_MATEMATICAS_RAIZ_CUADRADA_MAP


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

   //aux=(tam>>1)+(tam>>2);
   aux=tam;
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

#endif





/*******************************************************************************
                         Funciones para la comparaci¢n
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_PARA_LA_COMPARACION_MAP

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
        unsigned int m,        // m†scara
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
        unsigned int m,        // m†scara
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
        unsigned int m,        // m†scara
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
        unsigned int m,        // m†scara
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
        unsigned int m,        // m†scara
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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

/* Rellena con unos a partir del £ltimo uno, para la normalizaci¢n

Utilidad:
- Normalizaci¢n
*/
int MAPLUI_rellena_con_unos_ultimo_uno_2(MAP *map,  // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m†scara
        unsigned int dir)// direcci¢n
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

   while(dto_aux!=0){
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
    dto_suma=spc_dato|dto_aux;
    _F_MAP(map,0,0, m, m,dto_suma,dir|dir_aux);
    dir_aux=dto_completo&(~dto_aux2);
    dir_suma=dir|dir_aux;
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux_ant,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,3,salto, m, m,dto_suma,dir_suma);

    dir_aux_ant=dir_aux;
    dto_aux2<<=1;
    dto_aux=dto1&dto_aux2;
   }


   dto_aux2=~dto1;
   dto_aux=dto1&dto_aux2;
   dir_aux=dir_aux_ant=primer_paso=dto_completo;
   while(dto_aux!=dto1){
    if(dto_aux) primer_uno=MAPU_primer_uno_de_dato(dto_aux);
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
    dto_suma=spc_dato|dto_aux;
    if(primer_paso==dir_aux){
     _F_MAP(map,0,0, 0, 0,dto_suma,dir|dir_aux);
     _F_MAP(map,1,0, 0, m,dto_suma,dir|dir_aux);
     _F_MAP(map,0,0, m, m,dto_suma,dir|dir_aux);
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

/* FUNCI‡N PARA COMA FLOTANTE
 Compara e indica si el exponente le da al n£mero, un valor de cero
 - si indica cero, el primer bit de r queda en cero
 - si indica no cero, el primer bit de r cambia a uno
*/
int MAPOLUE_si_el_exponente_indica_cero(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_COMP|MAP_ERR_FD_DISTINTO;//O

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_COMP|MAP_ERR_FD_NO_UNIFORME;//U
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
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2) return MAP_ERR_COMP|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);
   //copia
   _F_MAP(map,0,0,m1,m1,dto,dir);
   _F_MAP(map,0,0, 0,m1,spc_dato,dir|dto1);// invierte el £ltimo bit
   _F_MAP(map,1,0,m2,m2,dto,dir);
   //se necesita la copia previa con unos
   MAPLUE_compara_todos_ceros_descendente(map,spc_dato,dto1,m2,dir,0x0);

   return 0;
}


/* Si la mantisa contiene todos los bits en cero, el primer bit queda en cero,
de lo contrario cambia a uno
 
linea 1:   XXXX(mantisa)XXXXXX 
*/
int MAPLUE_indica_si_el_dato_no_es_cero(MAP *map,// puntero del bloque
        unsigned int spc_dato,                   // dato de la distribuci¢n compleja
        unsigned int spc_dir,                    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *mantisa)            // mantisa
{
   unsigned int dto,dto1;
   unsigned int dir,dir1/*,dir_aux,dir_aux_ant*/;
   unsigned int m1;
   unsigned int primer_uno,_primer_uno;
   int salto;

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=mantisa->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=mantisa->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;

   //vertical
   m1=1<<(mantisa->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   // COMIENZO DE LA COMPARACION

   _primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   primer_uno=MAPU_primer_uno_de_dato(dto1);

   // Si hay algun uno en la mantisa, escribe uno en el primer bit, de lo
   //contrario, queda en cero
   MAPLUE_compara_todos_ceros_descendente(map,spc_dato,dto1,m1,dir,1);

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

cdym: con dato y m†scara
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

cdym: con dato y m†scara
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
        unsigned int spc_dir,      // direcciÛn de la distribuci¢n compleja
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
        unsigned int spc_dir,      // direcciÛn de la distribuci¢n compleja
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
        unsigned int spc_dir,      // direcciÛn de la distribuci¢n compleja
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
        unsigned int spc_dir,      // direcciÛn de la distribuci¢n compleja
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

#endif





/*******************************************************************************
                         Complemento
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_COMPLEMENTO_MAP


/* En complemento a dos */
int MAPOLUE_complemento_c2(MAP *map, // puntero del bloque
        unsigned int spc_dato,       // dato de la distribuci¢n compleja
        unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,      // operando
        MAP_FORMATO_DE_DATO *r,      // resultado
        MAP_FORMATO_DE_DATO *x1,     // auxiliar 1
        int seleccion_de_proceso)
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_CMPL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_CMPL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_CMPL|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_CMPL|MAP_ERR_FD_NO_UNIFORME;

   //if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_CMPL|MAP_ERR_FD_EN_REPRESENTACION;
   //if(r->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_CMPL|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_CMPL|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_CMPL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_CMPL|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m2|m3;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m3,m4,dto,dir);
   //copia
   _F_MAP(map,0,0, 0,m1,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //incremento con saltos potencia de dos
   MAPLOUET3_incremento_cdym(map,spc_dato,dto1,dir,m2,m3,MAP_SEL_P_MEDIO);
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,0,0, 0,m4,dto,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);

   _F_MAP(map,0,0, 0,m3,dto,dir);
   _F_MAP(map,1,0,m3,m4,dto,dir);
   }

   return 0;
}

/* En complemento a uno */
int MAPOL_complemento_c1(MAP *map,   // puntero del bloque
        unsigned int spc_dato,       // dato de la distribuciÛn compleja
        unsigned int spc_dir,        // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,      // operando
        MAP_FORMATO_DE_DATO *r)      // resultado
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_CMPL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_CMPL|MAP_ERR_FD_DISTINTO;

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_CMPL|MAP_ERR_FD_EN_REPRESENTACION;
   //if(r->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_CMPL|MAP_ERR_FD_EN_REPRESENTACION;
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
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   if(m1==m2) return MAP_ERR_CMPL|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);

   _F_MAP(map,0,0, 0,m1,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);

   return 0;
}

/* Detecta error de complemento en complemento a dos */
int MAPOLUE_detecta_error_en_complemento_c2(MAP *map, // puntero del bloque
        unsigned int spc_dato,       // dato de la distribuci¢n compleja
        unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,      // operando
        MAP_FORMATO_DE_DATO *x1)     // auxiliar 1
{
   unsigned int dto1,dir1,dto,dir,m1,m2;
   int salto;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_CMPL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_CMPL|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_CMPL|MAP_ERR_FD_NO_UNIFORME;

   //if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_CMPL|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_CMPL|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_CMPL|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);
   //copia todo menos el £ltimo bit
   _F_MAP(map,0,0,m1,m1,dto,dir);
   _F_MAP(map,0,0,m2,m2,spc_dato,dir|dto1);
   _F_MAP(map,1,0,m2,m2,dto,dir);

   MAPLUE_compara_todos_ceros_descendente(
           map,spc_dato,dto1,m2,dir,MAP_SEL_P_INICIO);
   _F_MAP(map,0,0, 0,m2,spc_dato,dir);
   salto=MAP_recorrido_con_salto_ascendente(map,dir,dir|dto1,spc_dato,0);
   _F_MAP(map,6,salto,m1,m1,spc_dato,dir|dto1);
   _F_MAP(map,1,0,m2,m2,spc_dato,dir|dto1);

   return 0;
}

#endif





/*******************************************************************************
                         Incremento y decremento
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_INCREMENTO_MAP


/* T6: con cuatro instrucciones por celda. Para la suma
cdym: Con dato y m†scara.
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
   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   MAP_incremento_de_dir((int *)&inc_dir,dto1,i);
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
    MAP_incremento_de_dir((int *)&inc_dir,dto1,i);
   }
   }
   
   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,1,0, 0, m1,dto_suma,dir);
   }

   return 0;
}

/* T1: con dos instrucciones por celda
cdym: Con dato y m†scara.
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
   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   while(dto1>inc_dir){
    MAP_incremento_de_dir((int *)&inc_dir,dto1,i);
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
   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   while(tam>i){
    MAP_incremento_de_dir((int *)&inc_dir,dto1,i);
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
   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   while(tam>i){
    MAP_incremento_de_dir((int *)&inc_dir,dto1,i);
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
   else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
   else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
   else         primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
cdym: con dato y m†scara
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
   else         primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
   else         primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
   //el tama§o de los datos no puede ser mayor de dos bits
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
   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
   //el tama§o de los datos no puede ser mayor de dos bits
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
   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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

#endif





/*******************************************************************************
                         Conversi¢n
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_CONVERSION_MAP


/*
CAMBIA LA FORMA DE REPRESENTACI‡N DE NÈMEROS ENTEROS
*/
/* DE COMPLEMENTO A DOS A COMPLEMENTO A UNO */
int MAPOLUE_de_complemento_a_2_a_complemento_a_1(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcciÛn de la distribuci¢n compleja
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

   //if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_CONV|MAP_ERR_FD_EN_REPRESENTACION;
   //if(r->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_CONV|MAP_ERR_FD_EN_REPRESENTACION;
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
    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
        unsigned int spc_dir,    // direcciÛn de la distribuci¢n compleja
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

   //if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return MAP_ERR_CONV|MAP_ERR_FD_EN_REPRESENTACION;
   //if(r->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_CONV|MAP_ERR_FD_EN_REPRESENTACION;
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
    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
CAMBIA LA FORMA DE REPRESENTACI‡N DE NÈMEROS ENTEROS
*/
/* DE COMPLEMENTO A DOS A COMPLEMENTO A UNO */
int MAPOLUE_de_complemento_a_2_a_complemento_a_1_b(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcciÛn de la distribuci¢n compleja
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
    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
        unsigned int spc_dir,    // direcciÛn de la distribuci¢n compleja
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
    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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

#endif





/*******************************************************************************
                         Manipulaci¢n de bits
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_MANIPULACION_DE_BITS_MAP


/* Copia el dato de 'a' en 'b'
*/
int MAPOL_copia(MAP *map,        // puntero del bloque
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

/* Copia condicional a q
 - si q==0, b queda igual
 - si q==1, copia a en b
*/
int MAPOL_copia_cond_uno(MAP *map,// puntero del bloque
        unsigned int spc_dato,    // dato de la distribuci¢n compleja
        unsigned int spc_dir,     // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *q,   // dato a comparar
        MAP_FORMATO_DE_DATO *a,   // dato a copiar
        MAP_FORMATO_DE_DATO *b)   // dato a escribir
{
   unsigned int dto,dir,m1,m2,m3;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_MBIT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_MBIT|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,q)) return MAP_ERR_MBIT|MAP_ERR_FD_DISTINTO;//O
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
   m3=1<<(q->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar condicional
   _F_MAP(map,0,0,m3,m3,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);

   _F_MAP(map,0,0,m1|m3,m1|m3,dto,dir);
   _F_MAP(map,1,0,   m2,   m2,dto,dir);

   return 0;
}

/* Copia condicional a q
 - si q==1, b queda igual
 - si q==0, copia a en b
*/
int MAPOL_copia_cond_cero(MAP *map,// puntero del bloque
        unsigned int spc_dato,    // dato de la distribuci¢n compleja
        unsigned int spc_dir,     // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *q,   // dato a comparar
        MAP_FORMATO_DE_DATO *a,   // dato a copiar
        MAP_FORMATO_DE_DATO *b)   // dato a escribir
{
   unsigned int dto,dir,m1,m2,m3;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_MBIT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_MBIT|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,q)) return MAP_ERR_MBIT|MAP_ERR_FD_DISTINTO;//O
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
   m3=1<<(q->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar condicional
   _F_MAP(map,0,0, 0,m3,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);

   _F_MAP(map,0,0,m1,m1|m3,dto,dir);
   _F_MAP(map,1,0,m2,   m2,dto,dir);

   return 0;
}

/* Copia a en b */
int MAPLUS_copia_en_diagonal(MAP *map,        // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b)  // dato a escribir
{
   unsigned int dto1,dir1,dto2,dir2,m1,m2;
   unsigned int dto_suma,dir_suma,primer_uno;
   int salto;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_MBIT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_MBIT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_MBIT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_MBIT|MAP_ERR_FD_NO_UNIFORME;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   
   dto2=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir1&=~dto1; dir2&=~dto2;
   if(dto1!=dto2) return MAP_ERR_MBIT|MAP_ERR_SP_OTRO;
   if(dto1&1) return MAP_ERR_MBIT|MAP_ERR_SP_S_DISTINTO;// separaci¢n
#endif

   dto_suma=dto1|spc_dato;
   dir_suma=dir2|spc_dir;
   
   primer_uno=MAPU_primer_uno_de_dato(dto1);
   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m2,dto_suma,dir_suma);

   _F_MAP(map,0,0,m1,m1,dto_suma,spc_dir|dir1);
   if(dir1<dir2){
    salto=MAP_recorrido_con_salto_ascendente(
               map,spc_dir|dir1,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma);
   }
   else if(dir1>dir2){
    salto=MAP_recorrido_con_salto_descendente(
               map,spc_dir|dir1,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,3,salto,m2,m2,dto_suma,dir_suma);
   }
   else{
    _F_MAP(map,1,0,m2,m2,dto_suma,dir_suma);
   }

   return 0;
}

/* Escribe 'q', por medio del formato de dato, para datos lineales */
int MAPL_escribe(MAP *map,       // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        int q)                   // selecciona si se escribe uno o cero
{
   unsigned int dto,dir,m;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_MBIT|MAP_ERR_FD_NO_LINEAL;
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
   unsigned int primer_uno;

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
   primer_uno=MAPU_primer_uno_de_dato(aux1);
   m=MAP_calcula_seleccion_por_patron_int(
          aux1,aux2,MASCARA_DATOS_CELDA_MAP+1,primer_uno);
#endif

   //borra auxiliar
   _F_MAP(map,0,0,0,0,dto,dir);
   if(q)
    _F_MAP(map,1,0,m,m,dto,dir);//escribe uno
   else
    _F_MAP(map,1,0,0,m,dto,dir);//escribe cero

   return 0;
}

/* Copia a en b, los dos poseen un bit */
int MAP_copia_dato_de_un_bit(MAP *map,   // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b,  // dato destino
        int seleccion_de_proceso)
{
   unsigned int dir1,dir2,m1,m2;
   int salto;
   unsigned int primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(a->tam!=1) return MAP_ERR_MBIT|MAP_ERR_FD_OTRO;
   if(b->tam!=1) return MAP_ERR_MBIT|MAP_ERR_FD_OTRO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1|=spc_dir;
   dir2|=spc_dir;
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra destino
   _F_MAP(map,0,0, 0, 0,spc_dato,dir2);
   _F_MAP(map,1,0, 0,m2,spc_dato,dir2);
   }
   _F_MAP(map,0,0,m1,m1,spc_dato,dir1);
   if(dir1<dir2){// ascendente
    salto=MAP_recorrido_con_salto_ascendente(map,dir1,dir2,spc_dato,0);
    _F_MAP(map,7,salto,m2,m2,spc_dato,dir2);
   }
   else if(dir1>dir2){// descendente
    salto=MAP_recorrido_con_salto_descendente(map,dir1,dir2,spc_dato,0);
    _F_MAP(map,3,salto,m2,m2,spc_dato,dir2);
   }
   else{// igual
    _F_MAP(map,1,0,m2,m2,spc_dato,dir2);
   }

   return 0;
}

/* Selecciona todas las celdas que contienen el dato */
int MAP_selecciona_celdas(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a)     // dato
{
   unsigned int dto,dir;

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   //selecciona
   _F_MAP(map,0,0,0,0,dto,dir);

   return 0;
}

/* Escribe 'q', por medio del formato de dato */
int MAP_escribe_un_bit(MAP *map, // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        unsigned int pos,        // selecciona la posici¢n del bit a escribir
        int q)                   // selecciona si se escribe uno o cero
{
   unsigned int dto,dir,m;
   unsigned int aux;
   unsigned int inc_dir;
   unsigned int primer_uno;

   MAP_incremento_de_dir((int *)&inc_dir,a->dato_patron,pos);
   dir=a->dir_patron&(~a->dato_patron);
   aux=inc_dir|dir;
   dir=aux>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   m=1<<(aux&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   //borra auxiliar
   _F_MAP(map,0,0,0,0,spc_dato,dir);
   if(q)
    _F_MAP(map,1,0,m,m,spc_dato,dir);//escribe uno
   else
    _F_MAP(map,1,0,0,m,spc_dato,dir);//escribe cero

   return 0;
}

/* Escribe 'q', por medio del formato de dato
ss: sin selecci¢n
*/
int MAP_escribe_un_bit_ss(MAP *map, // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        unsigned int pos,        // selecciona la posici¢n del bit a escribir
        int q)                   // selecciona si se escribe uno o cero
{
   unsigned int dto,dir,m;
   unsigned int aux;
   unsigned int inc_dir;
   unsigned int primer_uno;

   MAP_incremento_de_dir((int *)&inc_dir,a->dato_patron,pos);
   dir=a->dir_patron&(~a->dato_patron);
   aux=inc_dir|dir;
   dir=aux>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   m=1<<(aux&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   //borra auxiliar
   //_F_MAP(map,0,0,0,0,spc_dato,dir);
   if(q)
    _F_MAP(map,1,0,m,m,spc_dato,dir);//escribe uno
   else
    _F_MAP(map,1,0,0,m,spc_dato,dir);//escribe cero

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

   return 0;
}

/*
// Distribuci¢n
int MAP_distribucion(MAP *map,         // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,     // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}
*/

/* Expanci¢n con escritura de la informaci¢n de la primer celda */
int MAPUE_expansion_con_escritura(MAP *map,  // puntero del bloque
        unsigned int spc_dato,  // dato de la distribuci¢n compleja
        unsigned int dto1,      // dato
        unsigned int dir,       // direcci¢n
        unsigned int d,         // dato
        unsigned int m)         // m†scara
{
   unsigned int dto_aux,dir_aux;
   unsigned int aux;
   int salto;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;

   dto_aux=~dto1;
   aux=dto1&dto_aux;
   dto_aux>>=1;
   dir_aux=dto1&dto_aux;

   while(aux!=dto1){//para datos con ubicaci¢n especial
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|aux;
    if(aux) primer_uno=MAPU_primer_uno_de_dato(aux);
    else    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,d,m,dto_suma,dir_suma);

    aux=dto1&dto_aux;
    dto_aux>>=1;
    dir_aux>>=1;
   }
   
   return 0;
}

/* Expanci¢n con escritura de la informaci¢n de la primer celda
 Para uso final
*/
int MAPUE_expansion_con_escritura2(MAP *map,  // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a)  // dato a escribir
{
   unsigned int dto,dto1,dir,m;
   //unsigned int primer_uno;

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=spc_dato|dto1;
   dir|=spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
#endif
   //vertical
   m=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   MAPUE_expansion_con_escritura(map,spc_dato,dto1,dir,m,m);

   return 0;
}

/* Expanci¢n de la informaci¢n de la primer celda */
int MAPUE_expansion(MAP *map,  // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,      // dato
        unsigned int dir)      // direcci¢n
{
   unsigned int dto_aux,dir_aux;
   unsigned int aux;
   int salto;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;

   dto_aux=~dto1;
   aux=dto1&dto_aux;
   dto_aux>>=1;
   dir_aux=dto1&dto_aux;

   while(aux!=dto1){//para datos con ubicaci¢n especial
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|aux;
    if(aux) primer_uno=MAPU_primer_uno_de_dato(aux);
    else    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);

    aux=dto1&dto_aux;
    dto_aux>>=1;
    dir_aux>>=1;
   }
   
   return 0;
}

int MAPU_expansion(MAP *map,   // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int dir)      // direcci¢n
{
   unsigned int dto_aux,dir_aux;
   unsigned int aux;
   int salto;
   unsigned int dir_ue,//dir con ubicaci¢n especial
                dir_resto;//resto de los bits de la ubicaci¢n especial
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;

   aux=(dto1&(~(dto1<<1)))-1;
   dir_ue=dir&(~aux);
   dir_resto=dir&aux;
   
   dto_aux=~dto1;
   aux=dto1&dto_aux;
   dto_aux>>=1;
   dir_aux=dto1&dto_aux;

   while(aux!=dto1){//para datos con ubicaci¢n especial
    dir_suma=dir_ue|dir_aux;
    dto_suma=spc_dato|aux;
    if(aux) primer_uno=MAPU_primer_uno_de_dato(aux);
    else    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_ue,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);

    aux=dto1&dto_aux;
    dto_aux>>=1;
    dir_aux>>=1;
   }
   if(dir_resto){
    if(aux) primer_uno=MAPU_primer_uno_de_dato(aux);
    else    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
    dir_suma=dir_ue|dir_resto;
    dto_suma=spc_dato|aux;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_ue,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);
   }

   return 0;
}

/* Expanci¢n de la informaci¢n de la £ltima celda */
int MAPUI_expansion_de_la_ultima_celda(MAP *map,  // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int dir)      // direcci¢n
{
   unsigned int dto_aux,dir_aux,dir_aux_ant;
   unsigned int aux;
   int salto;
   unsigned int ultimo_bit,dto_completo;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;
   
   ultimo_bit=dto1&(~(dto1>>1));
   dto_completo=(ultimo_bit<<1)-1;
   
   dto_aux=~dto_completo;
   aux=dto_completo&dto_aux;
   dir_aux_ant=dto_completo&(~dto_aux);
   dto_aux>>=1;
   dir_aux=dto_completo&(~dto_aux);

   while(aux!=dto1){//para datos con ubicaci¢n especial
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|aux;
    if(aux) primer_uno=MAPU_primer_uno_de_dato(aux);
    else    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux_ant,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,2,salto, 0, 0,dto_suma,dir_suma);

    aux=dto_completo&dto_aux;
    dir_aux_ant=dir_aux;
    dto_aux>>=1;
    dir_aux=dto_completo&(~dto_aux);
   }
   
   return 0;
}

int MAPU_expansion_de_la_ultima_celda(MAP *map,   // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int dir)      // direcci¢n
{
   unsigned int dto_aux,dir_aux,dir_aux_ant;
   unsigned int aux;
   int salto;
   unsigned int dir_ue,//dir con ubicaci¢n especial
                dir_resto;//resto de los bits de la ubicaci¢n especial
   unsigned int ultimo_bit,dto_completo;
   unsigned int dir_suma,dto_suma;
   unsigned int primer_uno;
   
   aux=(dto1&(~(dto1<<1)))-1;
   dir_ue=dir&(~aux);
   dir_resto=dir&aux;

   ultimo_bit=dto1&(~(dto1>>1));
   dto_completo=(ultimo_bit<<1)-1;
   
   dto_aux=~dto_completo;
   aux=dto_completo&dto_aux;
   dir_aux_ant=dto_completo&(~dto_aux);
   dto_aux>>=1;
   dir_aux=dto_completo&(~dto_aux);

   while(aux!=dto1){//para datos con ubicaci¢n especial
    dir_suma=dir_ue|dir_aux;
    dto_suma=spc_dato|aux;
    if(aux) primer_uno=MAPU_primer_uno_de_dato(aux);
    else    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_ue|dir_aux_ant,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,2,salto, 0, 0,dto_suma,dir_suma);

    aux=dto_completo&dto_aux;
    dir_aux_ant=dir_aux;
    dto_aux>>=1;
    dir_aux=dto_completo&(~dto_aux);
   }
   if(dir_aux_ant>dir_resto){
    if(aux) primer_uno=MAPU_primer_uno_de_dato(aux);
    else    primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
    dto_suma=spc_dato|aux;
    salto=MAP_recorrido_con_salto_descendente(
            map,dir_ue|dir_aux_ant,dir_ue|dir_resto,dto_suma,primer_uno);
    _F_MAP(map,2,salto, 0, 0,dto_suma,dir);
   }
   
   return 0;
}

#endif





/*******************************************************************************
                         Control de proceso
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_CONTROL_DE_PROCESO_MAP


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
//   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;
//   if(primer_uno!=MAPU_primer_uno_de_dato(dto3)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;

   if(dto1!=dto2) return MAP_ERR_PROC|MAP_ERR_SP_DISTINTO;
   //x1 tiene que abarcar a 'a' y a 'b'
//   if(((dto1|dir1)&(~mascara_primer_uno))>dto3) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;//error
//   if(((dto2|dir2)&(~mascara_primer_uno))>dto3) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;//error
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
//   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;
//   if(primer_uno!=MAPU_primer_uno_de_dato(dto4)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;

   if(dto1!=dto2) return MAP_ERR_PROC|MAP_ERR_SP_DISTINTO;
   //x1 tiene que abarcar a 'a' y a 'b'
//   if(((dto1|dir1)&(~mascara_primer_uno))>dto4) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;
//   if(((dto2|dir2)&(~mascara_primer_uno))>dto4) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;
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
//   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;
//   if(primer_uno!=MAPU_primer_uno_de_dato(dto4)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;

   if(dto1!=dto2) return MAP_ERR_PROC|MAP_ERR_SP_DISTINTO;
   //x1 tiene que abarcar a 'a' y a 'b'
//   if(((dto1|dir1)&(~mascara_primer_uno))>dto4) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;
//   if(((dto2|dir2)&(~mascara_primer_uno))>dto4) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;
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
   //borra a x2, en la parte de b
   _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m5,dto_suma,dir_suma);
   //compara q con cero
   _F_MAP(map,0,0, 0,m3,spc_dato,spc_dir|dir3);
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

#endif





/*******************************************************************************
                         Desplazamiento
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_DE_DESPLAZAMIENTO_MAP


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
    _primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
   else         primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
   else         primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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
    else        primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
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

/* Desplazamiento de un bit a la derecha, sin auxiliar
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
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;
   //vertical
   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);
   
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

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
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);
   
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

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
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);
   
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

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
   unsigned int dto,dir,m1,m2;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   if(m1==m2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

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
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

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
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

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
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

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





/*******************************************************************************
                        Coma flotante
*******************************************************************************/

/*******************************************************************
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE

  Est† basado en el sistema de coma fija o punto fijo.

            CARACTER÷STICAS:
            ---------------
 - Mantisa y exponente en complemento a dos
 - El m†ximo tama§o de la mantisa, es el m†ximo tama§o de un
  n£mero en punto fijo
 - El m†ximo tama§o del exponente, es la mitad del m†ximo
  tama§o de un n£mero en punto fijo
 - En la normalizaci¢n se dejan dos bits de signo, a la
  izquierda. De esta manera se evita el desbordamiento en la
  suma y la resta, y se simplifica la ra°z cuadrada.
 - Al invertir la mantisa, no se incrementa.
 
  NORMALIZACI‡N:
  -------------
  Se dejan dos bits de signo, a la izquierda. Permite la
 simplificaci¢n de algunos c†lculos, pero se pierde un bit en la
 mantisa. De esta manera, una mantisa de 32 bits en realidad
 posee 31 bits £tiles.

  PASOS EN LA SUMA Y LA RESTA:
  ---------------------------
 - Transladar la mantisa y el exponente.
 - Comparar los exponentes.
 - Ordenar las mantisas y los exponentes, como resultado de la
  comparaci¢n. El mayor arriba.
 - Restar exponentes.
 - Ordenar la coma de la mantisa de abajo.
 - Sumar o restar mantisas.
 - Normalizar resultado a la derecha, para prevenir desbordamiento.
 - Normalizar resultado.
 - Agrupar las normalizaciones, por medio del decremento del
  exponente, resultado de la normalizaci¢n, para las mantisas
  que fueron normalizadas a la derecha.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Transladar el resultado.

  PASOS EN LA MULTIPLICACI‡N:
  --------------------------
 - Transladar mantisas.
 - Multiplicar mantisas.
 - Normalizar resultado.
 - Transladar exponentes.
 - Sumar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Transladar el resultado.

  PASOS EN LA DIVISI‡N:
  --------------------
 - Transladar mantisas.
 - Dividir mantisas.
 - Normalizar resultado.
 - Transladar exponentes.
 - Restar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Transladar el resultado.

  PASOS EN LA RA÷Z CUADRADA:
  -------------------------
 - Transladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra°z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Transladar el resultado.


        REPRESENTACI‡N DE NÈMEROS CON DESBORDAMIENTO:
        --------------------------------------------
  Ejemplos:
  
 - Mantisa:............. 8 bits
 - Exponente:........... 4 bits
 
  CERO:
  ----
  1000 00000000
  
  + infinito:
  ----------
  0111 00111111

  - infinito:
  ----------
  0111 11000000


  CORRECCI‡N DE ERRORES EN EL DESBORDAMIENTO DE LA SUMA DE MANTISAS:
  -----------------------------------------------------------------

  Ejemplo de sumas de dos bits:
 ⁄ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
 ≥-Primer n£mero  ≥ 00≥ 01≥ 10≥ 11≥ 00≥ 01≥ 10≥ 11≥ 00≥ 01≥ 10≥ 11≥ 00≥ 01≥ 10≥ 11≥
 ≥                ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥
 ≥-Segundo n£mero ≥ 00≥ 00≥ 00≥ 00≥ 01≥ 01≥ 01≥ 01≥ 10≥ 10≥ 10≥ 10≥ 11≥ 11≥ 11≥ 11≥
 ≥                ≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥
 ≥-Resultado      ≥ 00≥ 01≥ 10≥ 11≥ 01≥ 10≥ 11≥ 00≥ 10≥ 11≥ 00≥ 01≥ 11≥ 00≥ 01≥ 10≥
 ≥-Bit indicador  ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 1 ≥ 0 ≥ 0 ≥ 1 ≥ 1 ≥ 0 ≥ 1 ≥ 1 ≥ 1 ≥
 ≥de signo de     ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥
 ≥desbordamiento  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥
 √ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ Suma decimal   ≥  0≥  1≥ -2≥ -1≥  0≥  1≥ -2≥ -1≥  0≥  1≥ -2≥ -1≥  0≥  1≥ -2≥ -1≥
 ≥                ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥
 ≥                ≥  0≥  0≥  0≥  0≥  1≥  1≥  1≥  1≥ -2≥ -2≥ -2≥ -2≥ -1≥ -1≥ -1≥ -1≥
 ≥                ≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥
 ≥                ≥  0≥  1≥ -2≥ -1≥  1≥  2≥ -1≥  0≥ -2≥ -1≥ -4≥ -3≥ -1≥  0≥ -3≥ -2≥
 √ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ Desbordamiento ≥   ≥   ≥   ≥   ≥   ≥ X ≥   ≥   ≥   ≥   ≥ X ≥ X ≥   ≥   ≥ X ≥   ≥
 √ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ Signo          ≥ + ≥ + ≥ - ≥ - ≥ + ≥ + ≥ - ≥ + ≥ - ≥ - ≥ - ≥ - ≥ - ≥ + ≥ - ≥ - ≥
 ¿ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ

    
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
********************************************************************/


#ifndef DEFINE_FUNCIONES_PARA_COMA_FLOTANTE_NORMALIZA_MAP


/*   NORMALIZACI‡N:
     -------------
 EJEMPLO: (exponente 4 bits, mantisa 8 bits)

 No normalizado:
  0011 00010000 =  16 x 2^3 = 16 x 8 = 128

 Normalizado:
  0010 00100000 =  32 x 2^2 = 32 x 4 = 128

*/

/* Desplazamiento de bits a la izquierda condicionado.
 Con 'n_bits' potencia de dos.
 cond: condicionado
*/
int MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m†scara del dato desplazado
        unsigned int m2,            // m†scara del condicionador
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
    _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
    _F_MAP(map,1,0, 0,m1,dto_suma,dir);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,6,salto,m2,m2,dto_suma,dir);
    _F_MAP(map,1,0,m1,m1,dto_suma,dir);
    //borra primer bit
    _F_MAP(map,1,0,0,m1,spc_dato,dir);

    return 0;
   }

   if(n_bits==2){
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;

    for(i=0;i<2;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
     _F_MAP(map,1,0, 0,m1,dto_suma,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,dto_suma,primer_uno);
     _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir,dto_suma,primer_uno);
     _F_MAP(map,6,salto,m2,m2,dto_suma,dir);
     _F_MAP(map,1,0,m1,m1,dto_suma,dir);
     //borra primer bit
     _F_MAP(map,1,0, 0,m1,spc_dato,dir);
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
    MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(
           map,spc_dato,dto,dir,m1,m2,dir_aux);
    MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(
           map,spc_dato,dto,dir,m1,m2,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
   _F_MAP(map,1,0, 0,m1,dto_suma,dir);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
   _F_MAP(map,6,salto,m2,m2,dto_suma,dir);
   _F_MAP(map,1,0,m1,m1,dto_suma,dir);
   //borra primer bit
   _F_MAP(map,1,0,0,m1,spc_dato|dto_resto,dir);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m1,dto_suma,dir_suma);
   _F_MAP(map,6,salto,0,0,dto_suma,dir);
   //no selecciona los primeros bits, no pueden tener uno
   _F_MAP(map,0,0,m1|m2,m1|m2,spc_dato|dto_resto,dir);

   _F_MAP(map,6,salto,m2,m2,dto_suma,dir_suma);
   _F_MAP(map,1,0,m1,m1,dto_suma,dir_suma);

   return 0;
}

/* Desplazamiento de bits a la derecha condicionado.
 Con 'n_bits' potencia de dos
 cond: condicionado
*/
int MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m†scara del dato desplazado
        unsigned int m2,            // m†scara del condicionador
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
    _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
    _F_MAP(map,1,0, 0,m1,dto_suma,dir);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,2,salto,m2,m2,dto_suma,dir);
    _F_MAP(map,1,0,m1,m1,dto_suma,dir);
    //borra £ltimo bit
    _F_MAP(map,1,0,0,m1,spc_dato,dir|dto);

    return 0;
   }

   if(n_bits==2){
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;

    for(i=0;i<2;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
     _F_MAP(map,1,0, 0,m1,dto_suma,dir);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir,dir_suma,dto_suma,primer_uno);
     _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir,dto_suma,primer_uno);
     _F_MAP(map,2,salto,m2,m2,dto_suma,dir);
     _F_MAP(map,1,0,m1,m1,dto_suma,dir);
     //borra £ltimo bit
     _F_MAP(map,1,0, 0,m1,spc_dato,dir|dto);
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
    MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(
           map,spc_dato,dto,dir,m1,m2,dir_aux);
    MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(
           map,spc_dato,dto,dir,m1,m2,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m1,dto_suma,dir_suma);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_suma,dir,dto_suma,primer_uno);
   _F_MAP(map,2,salto,0,0,dto_suma,dir);
   
   _F_MAP(map,2,salto,m2,m2,dto_suma,dir_suma);
   _F_MAP(map,1,0,m1,m1,dto_suma,dir_suma);
   //borra £ltimo bit
   _F_MAP(map,1,0,0,m1,spc_dato|dto_resto,dir_suma|dto_aux);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
   _F_MAP(map,1,0, 0,m1,dto_suma,dir);
   _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
   //no selecciona los £ltimos bits, no pueden tener uno
   _F_MAP(map,0,0,m1|m2,m1|m2,spc_dato|dto_resto,dir_suma|dto_aux);

   _F_MAP(map,2,salto,m2,m2,dto_suma,dir);
   _F_MAP(map,1,0,m1,m1,dto_suma,dir);

   return 0;
}

/* Normaliza 'a' con dos bits de signo. El resultado queda en 'a' y 'r'.
 2bs: dos bits de signo
*/
int MAPLUSE_normaliza_2bs(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato a normalizar
        MAP_FORMATO_DE_DATO *r,     // dato de la normalizaci¢n
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2)    // auxiliar 2
{
   int j,aux;
   unsigned int   m1,  m2,  m3,  m4;
   unsigned int dto1,dto2,dto3,dto4;
   unsigned int dir1,dir2,dir3,dir4;
   int salto;
   unsigned int dto,dir,dir_suma,dto_suma;
   unsigned int dir_aux,dto_aux;
   unsigned int primer_uno,mascara_primer_uno,ultimo_uno;
   unsigned int m_suma1,m_suma2;
   int n_desplazamiento;
   unsigned int spc_dir=_spc_dir;
   unsigned int dir_lee,// direcci¢n para saber si se realiza un desplazamiento.
                dir_esc;// direcci¢n para escribir el dato de 'r', que indica
                        //los desplazamientos realizados.
   MAP_FORMATO_DE_DATO *xi1;
   MAP_FORMATO_DE_DATO _xi1;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_UNIFORME;

   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=r->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=r->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto3=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir3=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto4=x2->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir4=x2->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto1);
   ultimo_uno=MAPU_ultimo_uno_de_dato(dto1);
   mascara_primer_uno=primer_uno-1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3; dir4&=~dto4;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto1,spc_dir|dir1)) return MAP_ERR_FLOT|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto1&1) return MAP_ERR_FLOT|MAP_ERR_SP_SIN_SEPARACION;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_FLOT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto3)) return MAP_ERR_FLOT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto4)) return MAP_ERR_FLOT|MAP_ERR_SP_S_DISTINTO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
#endif
   dto=spc_dato|dto1;
   dir=spc_dir|dir1;

   xi1=&_xi1;
   *xi1=*x1;
   xi1->dir_patron|=(primer_uno-1)*CANTIDAD_DE_BITS_MAP;

   ///////////////////////////////////////////////////////////
   // COMIENZO
   ///////////////////////////////////////////////////////////
   //       a,   r,  x1,  x2
   //int   m1,  m2,  m3,  m4

   dir_suma=dir|dto1;
   // auxiliar indicador de desplazamiento
   // borra r,x1,x2
   _F_MAP(map,0,0,0,0,dto,dir);
   _F_MAP(map,1,0,0,m2|m3|m4,dto,dir);
   // lee el signo y expande
   _F_MAP(map,0,0,m1,m1,spc_dato,dir_suma);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir_suma,dir_suma|mascara_primer_uno,spc_dato,0);
   _F_MAP(map,6,salto,0,0,spc_dato,dir_suma|mascara_primer_uno);
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   // copia a en x1, invierte para los negativos
   _F_MAP(map,0,0,m1,m1|m4,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   _F_MAP(map,0,0,m4,m1|m4,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);

   // intercambia datos con el auxiliar de ubicaci¢n inversa
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi1,r);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,xi1);
   // procesa
   MAPLUI_rellena_con_unos_ultimo_uno_2(
            map,spc_dato,dto1,m3,dir|mascara_primer_uno);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi1,x2);
   // recupera xi1
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,r,xi1);
   MAPLO_not(map,spc_dato,spc_dir,x2,x1);
   MAPLUSE_desplazamiento_a_la_izquierda(map,spc_dato,spc_dir,x1,2);

   ///////////////////////////////////////////////////////////
   // NORMALIZACI‡N
   ///////////////////////////////////////////////////////////
   dir_aux=ultimo_uno;
   dir_lee=dir_aux;
   aux=indice_de_desplazamiento(a->tam)-1;
   dir_esc=aux*primer_uno;
   n_desplazamiento=a->tam>>1;

   _F_MAP(map,0,0,0, 0,dto,dir);
   _F_MAP(map,1,0,0,m2,dto,dir);// borra r
   while(n_desplazamiento){
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m4,dto,dir);// borra x2
    _F_MAP(map,0,0,m3,m3,spc_dato,dir|dir_lee);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_lee,dir,spc_dato,0);
    _F_MAP(map,2,salto,0,0,spc_dato,dir);
    MAPUE_expansion(map,spc_dato,dto1,dir);
    // escribe dato
    _F_MAP(map,1,0,m2,m2,spc_dato,dir|dir_esc);
    // escribe auxiliar condicional
    _F_MAP(map,1,0,m4,m4,dto,dir);
    // desplazamientos a la izquerda, condicionados por x2
    MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(
             map,spc_dato,dto1,dir,m1,m4,n_desplazamiento);
    MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(
             map,spc_dato,dto1,dir,m3,m4,n_desplazamiento);

    dir_aux>>=1;
    dir_esc-=primer_uno;
    dir_lee|=dir_aux;
    n_desplazamiento>>=1;
   }

   return 0;
}

#endif


#ifndef DEFINE_FUNCIONES_PARA_COMA_FLOTANTE_NORMALIZA_DER_MAP

/* Normaliza 'a' un bit a la derecha con dos bits de signo.
 El resultado queda en 'a' y 'r'.
 Si todos los bits de r contienen '1' --> dato normalozado a la derecha
 2bs: dos bits de signo
*/
int MAPLUSE_normaliza_a_la_derecha_2bs(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato a normalizar
        MAP_FORMATO_DE_DATO *r)     // auxiliar 1
{
   int j,aux;
   unsigned int   m1,  m2;
   unsigned int dto1,dto2;
   unsigned int dir1,dir2;
   int salto;
   unsigned int dto,dir,dir_suma,dto_suma;
   //unsigned int dir_aux,dto_aux;
   unsigned int primer_uno,mascara_primer_uno,ultimo_uno;
   unsigned int m_suma1,m_suma2;
   int n_desplazamiento;
   unsigned int spc_dir=_spc_dir;
   unsigned int dir_penultima;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_UNIFORME;

   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=r->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=r->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto1);
   ultimo_uno=MAPU_ultimo_uno_de_dato(dto1);
   mascara_primer_uno=primer_uno-1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto1,spc_dir|dir1)) return MAP_ERR_FLOT|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto1&1) return MAP_ERR_FLOT|MAP_ERR_SP_SIN_SEPARACION;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_FLOT|MAP_ERR_SP_S_DISTINTO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
#endif
   dto=spc_dato|dto1;
   dir=spc_dir|dir1;
   ///////////////////////////////////////////////////////////
   // COMIENZO
   ///////////////////////////////////////////////////////////
   //       a,   r,  x1,  x2
   //int   m1,  m2,  m3,  m4

   dir_suma=dir|dto1;
   dir_penultima=dto1&(~primer_uno);
   // borra r
   _F_MAP(map,0,0,0,0,dto,dir);
   _F_MAP(map,1,0,0,m2,dto,dir);
   // si tiene un bit de signo, escribe uno en 'r'
   //01 positivo
   _F_MAP(map,0,0,m1,m1,spc_dato,dir|dir_penultima);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dir_penultima,dir_suma,spc_dato,0);
   _F_MAP(map,6,salto,0,m1,spc_dato,dir_suma);
   _F_MAP(map,1,0,m2,m2,spc_dato,dir_suma);
   //10 negativo
   _F_MAP(map,0,0, 0,m1,spc_dato,dir|dir_penultima);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dir_penultima,dir_suma,spc_dato,0);
   _F_MAP(map,6,salto,m1,m1,spc_dato,dir_suma);
   _F_MAP(map,1,0,m2,m2,spc_dato,dir_suma);
   
   _F_MAP(map,0,0,m2,m2,spc_dato,dir_suma);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir_suma,dir_suma|mascara_primer_uno,spc_dato,0);
   _F_MAP(map,6,salto,0,0,spc_dato,dir_suma|mascara_primer_uno);
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);
   // desplazamiento de un bit a la derecha, condicionado por r
   MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(
            map,spc_dato,dto1,dir,m1,m2,1);
   // mantiene el signo
   _F_MAP(map,0,0,m1,m1,spc_dato,dir|dir_penultima);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dir_penultima,dir_suma,spc_dato,0);
   _F_MAP(map,7,salto,m1,m1,spc_dato,dir_suma);

   return 0;
}

/* Normaliza 'a' (sin desplazamiento) un bit a la derecha con dos bits de signo.
 El resultado queda en 'a' y 'r'.
 Si todos los bits de r contienen '1' --> dato normalozado a la derecha
 2bs: dos bits de signo
 sd: sin desplazamiento
*/
int MAPLUSE_normaliza_a_la_derecha_2bs_sd(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato a normalizar
        MAP_FORMATO_DE_DATO *r)     // auxiliar 1
{
   int j,aux;
   unsigned int   m1,  m2;
   unsigned int dto1,dto2;
   unsigned int dir1,dir2;
   int salto;
   unsigned int dto,dir,dir_suma,dto_suma;
   //unsigned int dir_aux,dto_aux;
   unsigned int primer_uno,mascara_primer_uno,ultimo_uno;
   unsigned int m_suma1,m_suma2;
   int n_desplazamiento;
   unsigned int spc_dir=_spc_dir;
   unsigned int dir_penultima;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_UNIFORME;

   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=r->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=r->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto1);
   ultimo_uno=MAPU_ultimo_uno_de_dato(dto1);
   mascara_primer_uno=primer_uno-1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto1,spc_dir|dir1)) return MAP_ERR_FLOT|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto1&1) return MAP_ERR_FLOT|MAP_ERR_SP_SIN_SEPARACION;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_FLOT|MAP_ERR_SP_S_DISTINTO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
#endif
   dto=spc_dato|dto1;
   dir=spc_dir|dir1;
   ///////////////////////////////////////////////////////////
   // COMIENZO
   ///////////////////////////////////////////////////////////
   //       a,   r,  x1,  x2
   //int   m1,  m2,  m3,  m4

   dir_suma=dir|dto1;
   dir_penultima=dto1&(~primer_uno);
   // borra r
   _F_MAP(map,0,0,0,0,dto,dir);
   _F_MAP(map,1,0,0,m2,dto,dir);
   // si tiene un bit de signo, escribe uno en 'r'
   //01 positivo
   _F_MAP(map,0,0,m1,m1,spc_dato,dir|dir_penultima);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dir_penultima,dir_suma,spc_dato,0);
   _F_MAP(map,6,salto,0,m1,spc_dato,dir_suma);
   _F_MAP(map,1,0,m2,m2,spc_dato,dir_suma);
   //10 negativo
   _F_MAP(map,0,0, 0,m1,spc_dato,dir|dir_penultima);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dir_penultima,dir_suma,spc_dato,0);
   _F_MAP(map,6,salto,m1,m1,spc_dato,dir_suma);
   _F_MAP(map,1,0,m2,m2,spc_dato,dir_suma);
   
   _F_MAP(map,0,0,m2,m2,spc_dato,dir_suma);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir_suma,dir_suma|mascara_primer_uno,spc_dato,0);
   _F_MAP(map,6,salto,0,0,spc_dato,dir_suma|mascara_primer_uno);
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);

   return 0;
}

#endif


#ifndef DEFINE_FUNCIONES_PARA_COMA_FLOTANTE_ORDENA_COMA_MAP

/* Ordena la coma de 'a'.
 "el tama§o de 'b' es menor o igual a 'a'"
*/
int MAPLUSE_flot_ordena_la_coma(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato a normalizar
        MAP_FORMATO_DE_DATO *b,     // dato de la normalizaci¢n
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   int j,aux;
   unsigned int   m1,  m2,  m3;
   unsigned int dto1,dto2,dto3;
   unsigned int dir1,dir2,dir3;
   int salto;
   unsigned int dto,dir,dir_suma,dto_suma;
   unsigned int dir_aux,dto_aux;
   unsigned int primer_uno,mascara_primer_uno,ultimo_uno;
   unsigned int m_suma1,m_suma2;
   int n_desplazamiento;
   unsigned int spc_dir=_spc_dir;
   unsigned int dir_lee,dir_ant;// direcci¢n para saber si se realiza un desplazamiento.
   unsigned int control_de_tam_de_b;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_UNIFORME;

   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto3=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir3=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto1);
   ultimo_uno=MAPU_ultimo_uno_de_dato(dto1);
   mascara_primer_uno=primer_uno-1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto1,spc_dir|dir1)) return MAP_ERR_FLOT|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto1&1) return MAP_ERR_FLOT|MAP_ERR_SP_SIN_SEPARACION;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_FLOT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto3)) return MAP_ERR_FLOT|MAP_ERR_SP_S_DISTINTO;
   
   if(dir1!=dir2) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
#endif
   dto=spc_dato|dto1;
   dir=spc_dir|dir1;

   ///////////////////////////////////////////////////////////
   // COMIENZO
   ///////////////////////////////////////////////////////////
   //       a,   b,  x1
   //int   m1,  m2,  m3
   dir_aux=dto2;// el tama§o de 'b' es menor o igual a 'a'
   aux=indice_de_desplazamiento(a->tam)-1;
   dir_lee=aux*primer_uno;
   dir_suma=dir|dto1;

   if(dir_aux>dir_lee){// busca desplazamiento completo
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,m3,m3,dto,dir);// borra x1
    _F_MAP(map,0,0,0,m2,spc_dato,dir|dir_aux);
    dir_ant=dir_aux;
    dir_aux-=primer_uno;
    while(dir_aux>dir_lee){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_ant,dir|dir_aux,spc_dato,0);
     _F_MAP(map,2,salto,0,m2,spc_dato,dir|dir_aux);
     dir_ant=dir_aux;
     dir_aux-=primer_uno;
    }
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_ant,dir,spc_dato,0);
    _F_MAP(map,2,salto,0,0,spc_dato,dir);
    MAPUE_expansion(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0,0,m3,dto,dir);
    // desplazamiento completo
    _F_MAP(map,0,0,m3,m1|m3,spc_dato,dir_suma);// positivo
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir_suma|mascara_primer_uno,spc_dato,0);
    _F_MAP(map,6,salto,0,0,spc_dato,dir_suma|mascara_primer_uno);
    MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0, 0,m1,dto,dir);
    _F_MAP(map,0,0,m1|m3,m1|m3,spc_dato,dir_suma);// negativo
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir_suma|mascara_primer_uno,spc_dato,0);
    _F_MAP(map,6,salto,0,0,spc_dato,dir_suma|mascara_primer_uno);
    MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0,m1,m1,dto,dir);
   }

   dir_aux=ultimo_uno;
   dir_suma=dir_aux;
   dto_aux=dto1&(dto1>>1);
   n_desplazamiento=a->tam>>1;
//   control_de_tam_de_b=MAPU_primer_uno_de_dato(dto2)<<1;
   control_de_tam_de_b=dto2+primer_uno;
   while(n_desplazamiento>1){
    if(dir_lee<control_de_tam_de_b){
     _F_MAP(map,0,0,0, 0,dto,dir);
     _F_MAP(map,1,0,0,m3,dto,dir);// borra x1
     _F_MAP(map,0,0,m2,m2,spc_dato,dir|dir_lee);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_lee,dir,spc_dato,0);
     _F_MAP(map,2,salto,0,0,spc_dato,dir);
     MAPUE_expansion(map,spc_dato,dto1,dir);
     _F_MAP(map,1,0,m3,m3,dto,dir);
     MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(
              map,spc_dato,dto1,dir,m1,m3,n_desplazamiento);
     // expansi¢n del signo
     _F_MAP(map,0,0,m1|m3,m1|m3,spc_dato,dir|(dir_suma-primer_uno));
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir|(dir_suma-primer_uno),dir|dir_suma,spc_dato,0);
     _F_MAP(map,6,salto,0,0,spc_dato,dir|dir_suma);
     MAPUE_expansion(map,spc_dato,dto_aux,dir|dir_suma);
     _F_MAP(map,1,0,m1,m1,spc_dato|dto_aux,dir|dir_suma);
    }
    dir_lee-=primer_uno;
    n_desplazamiento>>=1;
    dir_aux>>=1;
    dir_suma|=dir_aux;
    dto_aux=dto1&(dto_aux>>1);
   }

   _F_MAP(map,0,0,0, 0,dto,dir);
   _F_MAP(map,1,0,0,m3,dto,dir);// borra x1
   _F_MAP(map,0,0,m2,m2,spc_dato,dir|dir_lee);
   MAPUE_expansion(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(
            map,spc_dato,dto1,dir,m1,m3,n_desplazamiento);
   // expansi¢n del signo
   _F_MAP(map,0,0,m1|m3,m1|m3,spc_dato,dir|(dto1-primer_uno));
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|(dto1-primer_uno),dir|dto1,spc_dato,0);
   _F_MAP(map,7,salto,m1,m1,spc_dato,dir|dto1);

   return 0;
}

#endif


/*-----------------------------------------------------------
     Entrada y salida por celdas 

             c3                c2           c1
     XXXXXXXXXXXXXXXXXXX | XXXXXXXXXXX XXXXXXXXXXX  0
     XXXXXXXXXXXXXXXXXXX | XXXXXXXXXXX XXXXXXXXXXX  1
     XXXXXXXXXXXXXXXXXXX | AAAAAAAAAAA XXXXXXXXXXX  2
     XXXXXXXXXXXXXXXXXXX | AAAAAAAAAAA XXXXXXXXXXX  3
     XXXXXXXXXXXXXXXXXXX | AAAAAAAAAAA XXXXXXXXXXX  4
     YYYYYYYYYYYYYYYYYYY | YYYYYYYYYYY SSSSSSSSSSS  5
     YYYYYYYYYYYYYYYYYYY | YYYYYYYYYYY SSSSSSSSSSS  6
     YYYYYYYYYYYYYYYYYYY | YYYYYYYYYYY SSSSSSSSSSS  7
 
     X: ubicaciÛn de los auxiliares disponibles
     S: auxiliares adicionales
     A: resguardo de los datos que estaban en S
     Y: su contenido no se modifica

PROCESO DE ENTRADA:
 El proceso se divide en varias etapas:
  1- Comienzo, guarda la informaciÛn que se en cuentra 
    en S en la posiciÛn A.
  2- Escribir celdas, empezando de la posiciÛn n-1 en caso de
    escribir n celdas, hasta la posiciÛn cero.
  3- Borrar el auxiliar (0, c3).
  4- Trasladar el contenido de la primer celda a la 
    posiciÛn (0, c3).
  5- Desplazar los ocho auxiliares de c1 un bit a la derecha.
  6- Desplazar el auxiliar (0, c3) ocho bits a la izquierda.
  7- Repetir los pasos 5 y 6, tantas veces como celdas tenga 
    el dato a escribir.
  8- Escalar y trasladar el contenido de (0, c3) a la variable
    correspondiente.
  9- Restaurar el contenido de A en la posiciÛn S  
 DivisiÛn del proceso por funciones:
  comienzo 
  escribe_celdas
  ordena_para_la_entrada
  restaura
   
PROCESO DE SALIDA:
 El proceso tambiÈn se divide en varias etapas:
  1- Comienzo, guarda la informaciÛn que se en cuentra 
    en S en la posiciÛn A.
  2- Trasladar y escala el contenido de una variable al 
    auxiliar (0, c3).
  3- Trasladar los primeros ocho bits del aux (0, c3) a la 
    primer celda.
  4- Desplazar los ocho auxiliares de c1 un bit a la izquierda.
  5- Desplazar el auxiliar (0, c3) ocho bits a la derecha.
  6- Repetir los pasos 4 y 5, tantas veces como celdas tenga 
    el dato a leer.   
  7- Leer celdas, empezando de la posiciÛn n-1 en caso de
    escribir n celdas, hasta la posiciÛn cero.
  8- Restaurar el contenido de A en la posiciÛn S  
 DivisiÛn del proceso por funciones:
  comienzo, es el mismo de la entrada 
  ordena_para_la_salida
  lee_celdas
  restaura, es el mismo de la entrada
 
TENER EN CUENTA:
 - Siempre que halla una funciÛn Comienzo tiene que haber una 
   funciÛn Restaura.
 - La funciÛn Comienzo se inicia solamente con un indicador 
   de nivel, y tiene que ser el mismo que en la funciÛn Restaura.
 - Las ˙nicas operaciones admitidas entre Comienzo y Restaura
   son las de Escribe_celdas, Lee_celdas, Ordena_para_la_entrada y
   Ordena_para_la_salida.
 
-------------------------------------------------------------*/

/* Ordena para la entrada, para la entrada y salida
*/
int MAPUE_entrada_y_salida_por_celda_ordena_para_la_entrada(MAP *map,// puntero del bloque
        unsigned int spc_dato,       // dato de la distribuci¢n compleja
        unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *y1,     // auxiliar a la izquierda
        MAP_FORMATO_DE_DATO *x1,     // auxiliar a la derecha
        int n_celdas)                // cantidad de celdas a escribir
{
   unsigned int dto1,dir1,dto,dir,diry1,diry, my; 
   //unsigned int m1,m2,m3,m4,m5,m6,m7,m8;
   unsigned int dir_aux,m_aux;
   unsigned int dto_mitad1,dto_mitad,dir_mitad;
   unsigned int primer_uno;
   int salto,tam,cont,i;
   
#if CANTIDAD_DE_BITS_MAP < 8
   return 1;//Error de sistema
#endif
   
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;

   diry1=y1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   diry=diry1|spc_dir;
   
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical   
   my=1<<(y1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   //m1=1<<(0);
   //m2=1<<(1);
   //m3=1<<(2);
   //m4=1<<(3);
   //m5=1<<(4);
   //m6=1<<(5);
   //m7=1<<(6);
   //m8=1<<(7);

   //---------------- Ordena para la entrada -----------------
   primer_uno=dto1&(~(dto1<<1));   
   dto_mitad1=dto1&(dto1>>1);   
   dto_mitad=dto_mitad1|spc_dato;
   tam=x1->tam;   

   //borra auxiliar y1
   _F_MAP(map,0,0, 0, 0,dto,diry);
   _F_MAP(map,1,0, 0,my,dto,diry);

   for(cont=0;cont<n_celdas;cont++){
    if(cont){
     //desplazamiento de y1 ocho bits a la izquierda
     MAPLUSE_desplazamiento_a_la_izquierda_pot2(map,spc_dato,dto1,diry,my,8);
    }
    // escribe la primer celda, en y1
    for(i=0,dir_aux=diry1;(i<tam)&&(i<8);i++,dir_aux+=primer_uno){
     m_aux=1<<i;
     _F_MAP(map,0,0,m_aux,m_aux,spc_dato,dir);
     salto=MAP_recorrido_con_salto_ascendente(map,dir,diry|dir_aux,spc_dato,primer_uno);
     _F_MAP(map,7,salto,my,my,spc_dato,diry|dir_aux);     
     //desplazamiento de c1, un bit a la derecha
     MAPLUSE_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto_mitad1,dir,m_aux,1);     
    }   
   }

   return 0;
}

/* Ordena para la salida, para la entrada y salida
*/
int MAPUE_entrada_y_salida_por_celda_ordena_para_la_salida(MAP *map,// puntero del bloque
        unsigned int spc_dato,       // dato de la distribuci¢n compleja
        unsigned int spc_dir,        // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *y1,     // auxiliar a la izquierda
        MAP_FORMATO_DE_DATO *x1,     // auxiliar a la derecha
        int n_celdas)                // cantidad de celdas a leer
{
   unsigned int dto1,dir1,dto,dir,diry1,diry, my; 
   //unsigned int m1,m2,m3,m4,m5,m6,m7,m8, m10;
   unsigned int dir_aux,m_aux;
   unsigned int dto_mitad1,dto_mitad,dir_mitad;
   unsigned int primer_uno;
   int salto,tam,cont,i;
   
#if CANTIDAD_DE_BITS_MAP < 8
   return 1;//Error de sistema
#endif
   
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;

   diry1=y1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   diry=diry1|spc_dir;
   
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical   
   my=1<<(y1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   //m1=1<<(0);
   //m2=1<<(1);
   //m3=1<<(2);
   //m4=1<<(3);
   //m5=1<<(4);
   //m6=1<<(5);
   //m7=1<<(6);
   //m8=1<<(7);

   //m10=m1|m2|m3|m4|m5|m6|m7|m8;
   //---------------- Ordena para la entrada -----------------
   primer_uno=dto1&(~(dto1<<1));   
   dto_mitad1=dto1&(dto1>>1);   
   dto_mitad=dto_mitad1|spc_dato;
   tam=x1->tam;   

   //no borra auxiliares c1
   //_F_MAP(map,0,0, 0,  0,dto_mitad,dir);
   //_F_MAP(map,1,0, 0,m10,dto_mitad,dir);

   for(cont=0;cont<n_celdas;cont++){
    // escribe la primer celda, en y1
    for(i=0,dir_aux=diry1;(i<tam)&&(i<8);i++,dir_aux+=primer_uno){
     m_aux=1<<i;
     //desplazamiento de c1, un bit a la izquierda
     MAPLUSE_desplazamiento_a_la_izquierda_pot2(map,spc_dato,dto_mitad1,dir,m_aux,1);     
     _F_MAP(map,0,0,my,my,spc_dato,diry|dir_aux);     
     salto=MAP_recorrido_con_salto_descendente(map,diry|dir_aux,dir,spc_dato,primer_uno);
     _F_MAP(map,3,salto,m_aux,m_aux,spc_dato,dir);
    }   
    if((cont+1)<n_celdas){
     //desplazamiento de y1 ocho bits a la derecha
     MAPLUSE_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto1,diry,my,8);
    }
   }

   return 0;
}

/* Comienzo, para la entrada y salida
*/
int MAPUE_entrada_y_salida_por_celda_comienzo(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *x3,     // auxiliar 1, en la lÌnea 2
        MAP_FORMATO_DE_DATO *x4,     // auxiliar 2,  "  "   "   3
        MAP_FORMATO_DE_DATO *x5)     // auxiliar 3,  "  "   "   4
{
   unsigned int dto1,dir1,dto,dir,m3,m4,m5, m6,m7,m8, m10;
   unsigned int primer_uno;
   int salto,tam,cont;
   
#if CANTIDAD_DE_BITS_MAP < 8
   return 1;//Error de sistema
#endif
   
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=x3->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=x3->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m3=1<<(x3->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x4->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x5->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   m6=1<<(5);
   m7=1<<(6);
   m8=1<<(7);

   m10=m3|m4|m5;
   //---------------- Comienzo -----------------
   primer_uno=dto1&(~(dto1<<1));   
   tam=x3->tam>>1;   
   //borra auxiliares
   _F_MAP(map,0,0,  0,  0,dto,dir);
   _F_MAP(map,1,0,  0,m10,dto,dir);
   //copia _x6 en x3, _x7 en x4, _x8 en x5
   _F_MAP(map,0,0,m6,m6,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   _F_MAP(map,0,0,m7,m7,dto,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   _F_MAP(map,0,0,m8,m8,dto,dir);
   _F_MAP(map,1,0,m5,m5,dto,dir);
   
   MAPLUSE_desplazamiento_a_la_izquierda_pot2(map,spc_dato,dto1,dir,m3,tam);
   MAPLUSE_desplazamiento_a_la_izquierda_pot2(map,spc_dato,dto1,dir,m4,tam);
   MAPLUSE_desplazamiento_a_la_izquierda_pot2(map,spc_dato,dto1,dir,m5,tam);

   return 0;
}

/* Restaura, para la entrada y salida
*/
int MAPUE_entrada_y_salida_por_celda_restaura(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *x3,     // auxiliar 1, en la lÌnea 2
        MAP_FORMATO_DE_DATO *x4,     // auxiliar 2,  "  "   "   3
        MAP_FORMATO_DE_DATO *x5)     // auxiliar 3,  "  "   "   4
{
   unsigned int dto1,dir1,dto,dir,m3,m4,m5, m6,m7,m8, m11;
   unsigned int dto_mitad1,dto_mitad,dir_mitad;
   unsigned int primer_uno;
   int salto,tam,cont;
   
#if CANTIDAD_DE_BITS_MAP < 8
   return 1;//Error de sistema
#endif
   
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=x3->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=x3->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m3=1<<(x3->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x4->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x5->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   m6=1<<(5);
   m7=1<<(6);
   m8=1<<(7);

   //m10=m3|m4|m5;
   m11=m6|m7|m8;
   //---------------- Restaura -----------------
   primer_uno=dto1&(~(dto1<<1));
   dto_mitad1=dto1&(dto1>>1);   
   dto_mitad=dto_mitad1|spc_dato;
   tam=x3->tam>>1;   
   MAPLUSE_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto1,dir,m3,tam);
   MAPLUSE_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto1,dir,m4,tam);
   MAPLUSE_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto1,dir,m5,tam);

   //borra auxiliares
   _F_MAP(map,0,0,  0,  0,dto_mitad,dir);   
   _F_MAP(map,1,0,  0,m11,dto_mitad,dir);
   //copia x3 en _x6, x4 en _x7, x5 en _x8
   _F_MAP(map,0,0,m3,m3,dto_mitad,dir);
   _F_MAP(map,1,0,m6,m6,dto_mitad,dir);
   _F_MAP(map,0,0,m4,m4,dto_mitad,dir);
   _F_MAP(map,1,0,m7,m7,dto_mitad,dir);
   _F_MAP(map,0,0,m5,m5,dto_mitad,dir);
   _F_MAP(map,1,0,m8,m8,dto_mitad,dir);
   
   return 0;
}




