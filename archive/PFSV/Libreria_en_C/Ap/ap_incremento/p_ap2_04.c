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

/* Anula las funciones de incremento definidas en 'mapfap' */
#define DEFINE_FUNCIONES_DE_INCREMENTO_MAP

/* Anula las funciones de manejo de datos definidas en 'maputil' */
#define DEFINE_FUNCIONES_UTILES_DE_MANEJO_DE_DATOS_Y_CONFIGURACION_MAP

//Cambia la configuraci¢n
//#include "cmap_01.h"
#include "cmap_04.h"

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

/***************************************************
          Desarrollo previo de "maputil.c"

          Funciones de utilidades de la memoria
          *************************************
*/


/**************************************************/


/***************************************************
          Desarrollo previo de "mapadm.c"

          Funciones de utilidades de la memoria
          *************************************
*/


/**************************************************/


/***************************************************
          Desarrollo previo de "mapfap.c"

          Funciones de utilidades de la memoria
          *************************************
*/

/*
int MAPO_and(MAP *map,              // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO == 1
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
   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m4=m1|m2;

   //Comienzo de instrucciones -AND-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);
   _F_MAP(map, 0,0,m4,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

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
*/

/*
// Compara dos formatos
int MAP_compara_formato_de_dato(MAP_FORMATO_DE_DATO *a, MAP_FORMATO_DE_DATO *b)
{
   if(a->dato_patron!=b->dato_patron) return 1;
   if((a->dir_patron&(~MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO))!=
       (b->dir_patron&(~MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO))) return 2;

   return 0;
}


// Controla que los datos sean uniformes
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

// Controla que el dato est‚ alineado
int MAP_controla_alineacion_formato_de_dato(MAP_FORMATO_DE_DATO *a)
{
   if(a->dato_patron&(MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO))
          return 1;// dato no alineado
   else   return 0;// dato alineado
}

#define MAP_CONTROL_DE_SELECCION_POR_PATRON  1//activa control para los
//valores de la selecci¢n por patr¢n

int lee_bit_de_int(int i, int dato)
{
   int q;

   if(dato&(1<<i)) q=1;
   else q=0;
   
   return q;
}

int escribe_bit_de_int(int i, int *dato, int q)
{
   int q1;

   if(q) *dato|=1<<i;// escribe uno
   else  *dato&=~(1<<i);// escribe cero

   return 0;
}

int incremento_de_dir(int *inc_dir, int dto, int i)
{//copia el contenido de 'i' en 'inc_dir', con el patr¢n de unos de 'dto1'
   int j,k;

   for(j=0,k=0;j<32;j++){
    if(lee_bit_de_int(j,dto)){
     escribe_bit_de_int(j,inc_dir,lee_bit_de_int(k,i));
     k++;
    }
   }
   
   return 0;
}

// incrementa en un bit la direcci¢n, en relaci¢n al dato de la selecci¢n
// por patr¢n.
//
// Ejemplo:
// 01100101  --> dato
// -00--0-0  --> direcci¢n
// -00--0-1  --> direcci¢n + 1
// -00--1-0  --> direcci¢n + 2
// -00--1-1  --> direcci¢n + 3
// -01--0-0  --> direcci¢n + 4
// -01--0-1  --> direcci¢n + 5

int MAP_incremento_tipo_seleccion_por_patron(int *inc_dir, int dto)
{

}

// Busca en el sistema, el ¡ndice del menor salto en cascada que
//se inicia en 'desde', sin llegar a 'hasta'
int MAP_busca_minimo_salto_en_cascada(int *desde, int hasta)
{//Devuelve el ¡ndice del salto en cascada
   int i,j,salto,dif;
   int aux1,aux2,q;

   dif=hasta-(*desde);
   aux1=aux2=0;
   //depende del orden ascendente de los saltos
   for(i=CANTIDAD_DE_SALTOS_MAP-1;i>=0;i--){
    aux1=TIPO_DE_SALTO_MAP(i);
    if(dif>=aux1) break;
   }
   q=0;
   //depende del orden ascendente de los saltos adicionales
   for(j=CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP-1;
       j>=CANTIDAD_DE_SALTOS_MAP;j--){
    aux2=TIPO_DE_SALTO_MAP(j);
    if(dif>=aux2){ q=1; break;}
   }
   if(aux2>aux1){
    if(q){
     salto=j;
     (*desde)+=aux2;
    }
    else{
     salto=i;
     (*desde)+=aux1;
    }
   }
   else{
    salto=i;
    (*desde)+=aux1;
   }

   return salto;
}
*/

/* Escribe 'q', por medio del formato de dato, para datos lineales */
/*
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
*/

/* Escribe 'q', por medio del formato de dato */
/*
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
*/

/* Escribe 'd' en los bits habilitados por m */
/*
int MAP_escribe_con_dato_y_mascara(MAP *map, // puntero del bloque
        unsigned int dto,    // dato de la selecci¢n por patr¢n
        unsigned int dir,    // direcci¢n de la selecci¢n por patr¢n
        unsigned int d,      // dato a escribir
        unsigned int m)      // m scara
{
   _F_MAP(map,0,0, 0, 0,dto,dir);//selecciona todo
   _F_MAP(map,1,0, d, m,dto,dir);//escribe uno
}
*/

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
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m1, m1,spc_dato,dir|inc_dir);
    _F_MAP(map,6,0, m2, m2,spc_dato,dir|inc_dir);
#else
    salto=MAP_busca_minimo_salto_en_cascada(&j,inc_dir);
    while(inc_dir>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
     salto=MAP_busca_minimo_salto_en_cascada(&j,inc_dir);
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
//#if CANTIDAD_DE_SALTOS_MAP == 1
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,7,0, 0, m1,spc_dato,dir|inc_dir);
    _F_MAP(map,6,0, 0, m2,spc_dato,dir|inc_dir);
#else
    salto=MAP_busca_minimo_salto_en_cascada(&j,inc_dir);
    while(inc_dir>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
     salto=MAP_busca_minimo_salto_en_cascada(&j,inc_dir);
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
//#if CANTIDAD_DE_SALTOS_MAP == 1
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
   salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq);
   while(dir_izq>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq);
   }
   _F_MAP(map,7,salto, m2, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto, m1, m1,dto_izq,dir|dir_izq);

   salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq2);
   while(dir_izq2>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq2);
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
    salto=MAP_busca_minimo_salto_en_cascada(&j,inc_dir);
    while(inc_dir>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
     salto=MAP_busca_minimo_salto_en_cascada(&j,inc_dir);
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
   salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq);
   while(dir_izq>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq);
   }
   _F_MAP(map,7,salto, m2, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto, m1, m1,dto_izq,dir|dir_izq);

   salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq2);
   while(dir_izq2>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq2);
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
//#if CANTIDAD_DE_SALTOS_MAP == 1
#if UN_SALTO_EN_CASCADA_MAP == 1
    j++;
    while(inc_dir>j){
     _F_MAP(map,6,0, 0, 0,spc_dato,dir|j);
     j++;
    }
    _F_MAP(map,6,0, 0, m2,spc_dato,dir|inc_dir);
#else
    salto=MAP_busca_minimo_salto_en_cascada(&j,inc_dir);
    while(inc_dir>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
     salto=MAP_busca_minimo_salto_en_cascada(&j,inc_dir);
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
//#if CANTIDAD_DE_SALTOS_MAP == 1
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
   salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq);
   while(dir_izq>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq);
   }
   _F_MAP(map,7,salto,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto, m1, m3,dto_izq,dir|dir_izq);

   salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq2);
   while(dir_izq2>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq2);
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
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_aux);
    while(dir_aux>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato|dto_aux,dir|j);
     salto=MAP_busca_minimo_salto_en_cascada(&j,dir_aux);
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
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_aux);
    while(dir_aux>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato|dto_aux,dir|j);
     salto=MAP_busca_minimo_salto_en_cascada(&j,dir_aux);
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
//#if CANTIDAD_DE_SALTOS_MAP == 1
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
   salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq);
   while(dir_izq>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq);
   }
   _F_MAP(map,7,salto,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto,  0, m3,dto_izq,dir|dir_izq);

   salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq2);
   while(dir_izq2>j){
    _F_MAP(map,6,salto, 0, 0,dto_izq,dir|j);
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_izq2);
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
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_aux);
    while(dir_aux>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato|dto_aux,dir|j);
     salto=MAP_busca_minimo_salto_en_cascada(&j,dir_aux);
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
    salto=MAP_busca_minimo_salto_en_cascada(&j,dir_aux);
    while(dir_aux>j){
     _F_MAP(map,6,salto, 0, 0,spc_dato|dto_aux,dir|j);
     salto=MAP_busca_minimo_salto_en_cascada(&j,dir_aux);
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
   //el tama¤o de los datos no puede ser mayor de dos bits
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
   salto=MAP_busca_minimo_salto_en_cascada(&j,dto1);
   while(dto1>j){
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
    salto=MAP_busca_minimo_salto_en_cascada(&j,dto1);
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
   //el tama¤o de los datos no puede ser mayor de dos bits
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
   salto=MAP_busca_minimo_salto_en_cascada(&j,dto1);
   while(dto1>j){
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|j);
    salto=MAP_busca_minimo_salto_en_cascada(&j,dto1);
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

/**************************************************/


/* Configura datos con par metros sencillos. Para datos que poseen solo un
bit por cada celda */
int MAP_configura_dato(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                       int tam,                //tama¤o en celdas del dato
                       int coma,               //posici¢n en bits de la coma
                       int ub_h,               //¡ndice de la ubicaci¢n horizontal
                       int ub_v                //¡ndice de la ubicaci¢n vertical
                      )
{
   int aux;

   aux=calcula_valor_minimo_potencia_de_dos(tam);
   if((coma>=0)&&(coma<aux)) fd->coma=coma;
   else {
    fd->coma=0;
    fd->error|=MAP_ERROR_COMA;
   }
   fd->dato_patron=(aux-1)<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   fd->dir_patron=(aux<<MAP_CONSTANTE_DE_DESPLAZAMIENTO)*ub_h+ub_v;
   calcula_cantidad_de_bits_del_formato(fd);

   return 0;
}

/* Configura datos con par metros binarios. Para todo tipo de datos */
int MAP_configura_dato_b(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                         int dto,             //dato de la selecci¢n por patr¢n
                         int dir,             //direcci¢n de la selecci¢n por patr¢n
                         int coma             //posici¢n en bits de la coma
                        )
{
   fd->dato_patron=dto;
   fd->dir_patron=dir;
   calcula_cantidad_de_bits_del_formato(fd);

   if((coma>=0)&&(coma<fd->tam)) fd->coma=coma;
   else {
    fd->coma=0;
    fd->error|=MAP_ERROR_COMA;
   }

   return 0;
}


int imprime_cadena(const char *cad)
{
   gotoxy(1,5);
   printf("%s",cad);
}

int inicializa_datos(MAP_FORMATO_DE_DATO **fd)
{
   int i;

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]=calloc(1,sizeof(struct MAP_FORMATO_DE_DATO));
   }

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
    fd[i]->acceso=0;
    fd[i]->dato_patron=0;
    fd[i]->dir_patron=0;
    fd[i]->tam=8;
    fd[i]->coma=0;
    fd[i]->error=0;
    fd[i]->dato=0;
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

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   
   // tama¤o del elemento de procesamiento
   tam_de_ep=128;
   tam_bit=32;

   inicializa_datos(fd);
/*
   MAP_configura_dato_b(fd[0],0x7c,0x0,0);
   MAP_configura_dato_b(fd[1],0x7c,0x1,0);
   MAP_configura_dato_b(fd[2],0x7c,0x2,0);
*/
/*
   MAP_configura_dato_b(fd[0],0x1c,0x0,0);
   MAP_configura_dato_b(fd[1],0x1c,0x1,0);
   MAP_configura_dato_b(fd[2],0x1c,0x2,0);
*/

  // incremento de dos bits
   MAP_configura_dato_b(fd[0],0x4,0x0,0);
   MAP_configura_dato_b(fd[1],0x4,0x1,0);
   MAP_configura_dato_b(fd[2],0x4,0x2,0);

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
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-1011.222);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],3);
   escribe_dato_distribuido(map,0,0,fd[0]);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],-201.51222);
   escribe_dato_distribuido(map,0,0,fd[1]);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[2],-6201.615);
   escribe_dato_distribuido(map,0,0,fd[2]);
   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO b LOT1 (+)        ");
   i=MAPLOT1_incremento_y_borrado(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de INCREMENTO  LOT1      ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO b LOT1 (-)        ");
   i=MAPLOT1_decremento_y_borrado(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de DECREMENTO  LOT1      ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO b LOUT2 (+)       ");
   i=MAPLOUT2_incremento_y_borrado(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de INCREMENTO  LOUT2     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO b LOUT2 (-)       ");
   i=MAPLOUT2_decremento_y_borrado(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de DECREMENTO  LOUT2     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO b LOUT3 (+)       ");
   i=MAPLOUT3_incremento_y_borrado(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de INCREMENTO  LOUT3     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO b LOUT3 (-)       ");
   i=MAPLOUT3_decremento_y_borrado(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de DECREMENTO  LOUT3     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO b LOT4 (+)       ");
   i=MAPLOT4_incremento_y_borrado(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de INCREMENTO  LOT4     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO b LOT4 (-)       ");
   i=MAPLOT4_decremento_y_borrado(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de DECREMENTO  LOT4     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


/*
///////////////////////////////
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO LOUT3 (+)       ");
   i=MAPLOUT3_incremento(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de INCREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
///////////////////////////////
   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO LOUT3 (-)       ");
   i=MAPLOUT3_decremento(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de DECREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO LOUT2 (+)       ");
   i=MAPLOUT2_incremento(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de INCREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO LOUT2 (-)       ");
   i=MAPLOUT2_decremento(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de DECREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

