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


/* Anula las funciones de manipulación de bits definidas en 'mapfap' */
#define DEFINE_FUNCIONES_DE_MANIPULACION_DE_BITS_MAP


//Cambia la configuraci¢n
//#include "cmap_01.h"
#include "cmap_02.h"

#include<map/map2.c>
#include "map/ap/mapext.c"

unsigned int MAP_calcula_seleccion_por_patron_int(
                   unsigned int sp_dato,    // dato de la selecci¢n por patr¢n
                   unsigned int _sp_dir,    // direcci¢n de la selecci¢n por patr¢n
                   unsigned int tam,        // tama¤o en bits
                   unsigned int _primer_uno); // primer uno del dato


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

/*
int MAP_lee_bit_de_int(int i, int dato)
{
   int q;

   if(dato&(1<<i)) q=1;
   else q=0;
   
   return q;
}
*/
/* escribe 'q' en 'dato', en la posici¢n de bit 'i'
*/
/*
int MAP_escribe_bit_de_int(int i, int *dato, int q)
{
   if(q) *dato|=1<<i;// escribe uno
   else  *dato&=~(1<<i);// escribe cero

   return 0;
}
*/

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

int MAPU_incremento_de_dir(int *inc_dir, int dto, int i)
{//copia el contenido de 'i' en 'inc_dir', con el patr¢n de unos de 'dto'
   int j,k;

   k=i;
   for(j=0;!(dto&(1<<j));j++,k<<=1);
   *inc_dir=k;
   
   return 0;
}


/* funci¢n que calcula la selecci¢n por patr¢n, con los bits de un 'int'
*/
unsigned int MAP_calcula_seleccion_por_patron_int(
                   unsigned int sp_dato,    // dato de la selecci¢n por patr¢n
                   unsigned int _sp_dir,    // direcci¢n de la selecci¢n por patr¢n
                   unsigned int tam,        // tama¤o en bits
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
    MAP_escribe_bit_de_int(i,&salida,1);
    j++;
   }

   return salida;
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
   primer_uno=MAP_primer_uno_de_dato(aux1);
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

   MAP_incremento_de_dir(&inc_dir,a->dato_patron,pos);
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

   MAP_incremento_de_dir(&inc_dir,a->dato_patron,pos);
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
        unsigned int m)      // m scara
{
   _F_MAP(map,0,0, 0, 0,dto,dir);//selecciona todo
   _F_MAP(map,1,0, d, m,dto,dir);//escribe uno

   return 0;
}

/*
// Distribuci¢n
int MAP_distribucion(MAP *map,         // puntero del bloque
        unsigned int spc_dato,   // dato de la distribución compleja
        unsigned int spc_dir,     // dirección de la distribución compleja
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
        unsigned int m)         // m scara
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
    else    primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,d,m,dto_suma,dir_suma);

    aux=dto1&dto_aux;
    dto_aux>>=1;
    dir_aux>>=1;
   }
   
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
    else    primer_uno=MAP_primer_uno_de_dato(spc_dato);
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
    else    primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_ue,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,6,salto, 0, 0,dto_suma,dir_suma);

    aux=dto1&dto_aux;
    dto_aux>>=1;
    dir_aux>>=1;
   }
   if(dir_resto){
    if(aux) primer_uno=MAPU_primer_uno_de_dato(aux);
    else    primer_uno=MAP_primer_uno_de_dato(spc_dato);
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
    else    primer_uno=MAP_primer_uno_de_dato(spc_dato);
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
    else    primer_uno=MAP_primer_uno_de_dato(spc_dato);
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
    else    primer_uno=MAP_primer_uno_de_dato(spc_dato);
    dto_suma=spc_dato|aux;
    salto=MAP_recorrido_con_salto_descendente(
            map,dir_ue|dir_aux_ant,dir_ue|dir_resto,dto_suma,primer_uno);
    _F_MAP(map,2,salto, 0, 0,dto_suma,dir);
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
   
   // tama¤o del elemento de procesamiento
   tam_de_ep=128;
   tam_bit=32;

   inicializa_datos(fd);
/*
   MAP_configura_dato_b(fd[0],0x7c,0x0,0);
   MAP_configura_dato_b(fd[1],0x7c,0x1,0);
   MAP_configura_dato_b(fd[2],0x7c,0x2,0);
*/

   MAP_configura_dato_b(fd[0],0xd4,0x1d,0);
   MAP_configura_dato_b(fd[1],0xc,0x1,0);
   MAP_configura_dato_b(fd[2],0xc,0x2,0);

   MAP_configura_dato_b(fd[3],0x70,0x0|0,0);
   MAP_configura_dato_b(fd[4],0x70,0x3c|1,0);

/*
  // incremento de dos bits
   MAP_configura_dato_b(fd[0],0x4,0x0,0);
   MAP_configura_dato_b(fd[1],0x4,0x1,0);
   MAP_configura_dato_b(fd[2],0x4,0x2,0);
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
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],3);
//   escribe_dato_distribuido(map,0,0,fd[0]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-1011.222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],-201.51222);
//   escribe_dato_distribuido(map,0,0,fd[1]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[1],-201.51222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[2],-6201.615);
//   escribe_dato_distribuido(map,0,0,fd[2]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[2],-6201.615);
   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

/* PRUEBA DESPLAZAMIENTO */
/*
   clrscr();
   i=7;
   i<<=7;
   imprime_int(i,1,2);
   getch();

   j=~i;
   imprime_int(j,1,4);
    getch();
   j>>=3;
   imprime_int(j,1,6);
    getch();
   j>>=2;
   imprime_int(j,1,8);
   getch();

   j=i&(~(i<<1));
   imprime_int(j,1,4);
   getch();

   j=(i&(~(i<<1)))-1;
   imprime_int(j,1,6);
   getch();

   j=~((i&(~(i<<1)))-1);
   imprime_int(j,1,8);
   getch();

   exit(0);
*/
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
   imprime_cadena(" ESCRITURA                    ");
   i=MAP_escribe(map,0,0,fd[0],0);
   imprime_cadena(" Fin de ESCRITURA             ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   vg_numero_de_instruccion=0;
   imprime_cadena(" ESCRITURA por bit            ");
   for(pos=0;pos<10;pos++){
    vg_numero_de_instruccion=0;
    i=MAP_escribe_un_bit(map,0,0,fd[0],pos,0);
    //if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
   }
   imprime_cadena(" Fin de ESCRITURA  por bit      ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" ESCRITURA CON DATO Y MµSCARA        ");
   //        unsigned int dto,    // dato de la selecci¢n por patr¢n
   //        unsigned int dir,    // direcci¢n de la selecci¢n por patr¢n
   //        unsigned int d,      // dato a escribir
   //        unsigned int m)      // m scara
   i=MAP_escribe_con_dato_y_mascara(map, 0x7,0, 0x6,0x7);
   imprime_cadena(" Fin de ESCRITURA CON DATO Y MµSCARA ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/
/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" EXPANSIàN con escritura UE   ");
   //        unsigned int spc_dato, // dato de la distribuci¢n compleja
   //        unsigned int dto,      // dato
   //        unsigned int dir,      // direcci¢n
   //        unsigned int d,        // dato
   //        unsigned int m)        // m scara
   i=MAPUE_expansion_con_escritura(map,0, 0x1e,0,1,1);
   imprime_cadena(" Fin de EXPANSIàN con esc UE  ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/
/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" EXPANSIàN UE                 ");
   //        unsigned int spc_dato, // dato de la distribuci¢n compleja
   //        unsigned int dto,      // dato
   //        unsigned int dir)      // direcci¢n
   i=MAPUE_expansion(map,0, 0x1e,0);
   imprime_cadena(" Fin de EXPANSIàN UE          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" EXPANSIàN U                  ");
   //        unsigned int spc_dato, // dato de la distribuci¢n compleja
   //        unsigned int dto,      // dato
   //        unsigned int dir)      // direcci¢n
   i=MAPU_expansion(map,0, 0x18,1);
   imprime_cadena(" Fin de EXPANSIàN U           ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/
/*
//   dto=0xe; dir=0x0;
   dto=0x18; dir=0x7;
   _F_MAP(map,0,0, 0, 0,0x0,0x1f);
   vg_numero_de_instruccion=0;
   imprime_cadena(" EXPANSIàN UE, ultima celda   ");
   //        unsigned int spc_dato, // dato de la distribuci¢n compleja
   //        unsigned int dto,      // dato
   //        unsigned int dir)      // direcci¢n
   i=MAPUI_expansion_de_la_ultima_celda(map,0, dto,dir);
////////
   _F_MAP(map,0,0, 0, 0,dto,dir);
////////
   imprime_cadena(" Fin de EXPANSIàN UE, ultima c");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   dto=0x18; dir=0x4;
   _F_MAP(map,0,0, 0, 0,0x0,0x1f);
   vg_numero_de_instruccion=0;
   imprime_cadena(" EXPANSIàN U, ultima celda    ");
   //        unsigned int spc_dato, // dato de la distribuci¢n compleja
   //        unsigned int dto,      // dato
   //        unsigned int dir)      // direcci¢n
   i=MAPU_expansion_de_la_ultima_celda(map,0, dto,dir);
////////
   _F_MAP(map,0,0, 0, 0,dto,dir);
////////
   imprime_cadena(" Fin de EXPANSIàN U, ultima c ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUS_copia_en_diagonal          ");
   //MAPLUS_copia_en_diagonal(MAP *map,        // puntero del bloque
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // dato a copiar
   //     MAP_FORMATO_DE_DATO *b)
   i=MAPLUS_copia_en_diagonal(map,0,0,fd[3],fd[4]);
   imprime_cadena(" Fin de MAPLUS_copia_en_diagonal   ");
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

