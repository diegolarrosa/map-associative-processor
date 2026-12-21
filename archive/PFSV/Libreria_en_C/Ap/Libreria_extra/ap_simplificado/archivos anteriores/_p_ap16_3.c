/*
  PRUEBA FUNCIONES DEL ARCHIVO " mapsfap.c"

  Funciones:
  ---------

  - Definici╒n de variables
  - Inicializaci╒n
  - Manejo de operaciones
  

  FECHA: 07-12-2004
  CREADOR: DIEGO GERARDO LARROSA
*/


/* Anula las funciones de asignaci╒n definidas en 'mapsfap' */
#define DEFINE_FUNCIONES_SIMPLIFICADO_DE_ASIGNACION_MAP


//Cambia la configuraci╒n
//#include "cmap_01.h"
#include "cmap_02.h"

#include<map/map2.c>
#include "map/ap/mapext.c"

#include "map/ap/mapadm.c"
#include "map/ap/mapfap.c"
#include "map/ap/mapasig.c"
#include "map/ap/mapsfap.c"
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
   printf("N╖ de instr:%5d",vg_numero_de_instruccion);

   muestra_valores_de_la_memoria_MAP();
}


/**************************************************/


/***************************************************
          Desarrollo previo de "mapfap.c"

          Funciones de manipulaci╒n de bits
          *************************************
*/



/* Incremento y decremento */

/*
MAP: funci╒n para la memoria asociativa

O;   funci╒n que posee un algoritmo que funciona s╒lo si los datos est═n
  ordenados verticalmente

 ORDEN VERTICAL:
 -------------------
 | ш ш ш ш ш ш ш ш | --> dato 1, primera fila
 |                 |
 | ш ш ш ш ш ш ш ш | --> dato 2, segunda fila
 |                 |
 | ш ш ш ш ш ш ш ш | --> dato 3, tercera fila
 -------------------
 
-----------------------------------------------------------------------

L:   Funciona s╒lo si los datos est═n alineados, no tienen m═s de un
  bit por celda
                                  з--> celda 2
                                  Ё з--> celda 1
 --------------------------------------
 | ш ш ш ╟  ш ш ш ╟  ш ш ш ╟  ш ш ш ╟ | ---> primer bit de cada celda
 |                                    |
 | ш ш ш ш  ш ш ш ш  ш ш ш ш  ш ш ш ш |
 |                                    |
 | ш ш ш ш  ш ш ш ш  ш ш ш ш  ш ш ш ш |
 |                                    |
 | ш ш ш ш  ш ш ш ш  ш ш ш ш  ш ш ш ш |
 --------------------------------------

-----------------------------------------------------------------------

U:   Funciona s╒lo si los datos est═n separados uniformemente

SEPARACIЮN UNIFORME:
                              4 celdas
          <------> <------> <------>
 --------------------------------------
 | ш ш ш ╟  ш ш ш ╟  ш ш ш ╟  ш ш ш ╟ |
 |                                    |
 --------------------------------------

SEPARACIЮN NO UNIFORME:
                              3 celdas
                            <----> з--> 1 celda
 --------------------------------------
 | ш ш ╟ ╟  ш ш ╟ ╟  ш ш ╟ ╟  ш ш ╟ ╟ |
 |                                    |
 --------------------------------------
 
-----------------------------------------------------------------------

E:   Funciona s╒lo si los datos est═n ubicados en la primer celda

UBICACIЮN ESPECIAL:
                   posici╒n = 4 x 2 = 8
                  Ё                  posici╒n = 4 x 0 = 0
                                   
 --------------------------------------
 | ш ш ш ╟  ш ш ш ╟  ш ш ш ╟  ш ш ш ╟ |
 |                                    |
 --------------------------------------

UBICACIЮN NO ESPECIAL:
                 posici╒n = 4 x 2 + 1 = 9
                Ё                  posici╒n = 4 x 0 + 1 = 1
                                 
 --------------------------------------
 | ш ш ╟ ш  ш ш ╟ ш  ш ш ╟ ш  ш ш ╟ ш |
 |                                    |
 --------------------------------------

-----------------------------------------------------------------------

I:   Funciona s╒lo si los datos est═n ubicados en la ёltima celda

UBICACIЮN ESPECIAL INVERSA:
             posici╒n = 4 x 2 + 3 = 11
            Ё                  posici╒n = 4 x 0 + 3 = 3
                             
 --------------------------------------
 | ╟ ш ш ш  ╟ ш ш ш  ╟ ш ш ш  ╟ ш ш ш |
 |                                    |
 --------------------------------------

UBICACIЮN NO ESPECIAL INVERSA:
                 posici╒n = 4 x 2 + 1 = 9
                Ё                  posici╒n = 4 x 0 + 1 = 1
                                 
 --------------------------------------
 | ш ш ╟ ш  ш ш ╟ ш  ш ш ╟ ш  ш ш ╟ ш |
 |                                    |
 --------------------------------------
*/




// T3: con saltos potencia de dos
int _MAPLOUT3_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci╒n compleja
        unsigned int spc_dir,         // direcci╒n de la distribuci╒n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   int dto1,dir1,dto,dir,m1,m2,m3;
   int dto_izq1,dto_izq,dir_izq,dir_izq2;
   int dto_aux,dir_aux;
   int i,j;
   int aux,anterior,dif;
   int inc_dir;//variable de incremento de direcci╒n, de la selecci╒n por patr╒n
   int t_p_2,salto;
   int primer_uno;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return -1;

   if(MAP_controla_uniforme_formato_de_dato(a)) return -2;
#endif

   //cambia la forma de selecci╒n por patr╒n, de bits a celdas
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
   //desplaza un bit a la izquierda a la selecci╒n por patr╒n, sin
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
        unsigned int spc_dato,   // dato de la distribuci╒n compleja
        unsigned int spc_dir,    // direcci╒n de la distribuci╒n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b)  // dato a escribir
{
   unsigned int dto,dir,m1,m2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_MBIT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_MBIT|MAP_ERR_FD_DISTINTO;//O
#endif

   //cambia la forma de selecci╒n por patr╒n, de bits a celdas
   //horizontal
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici╒n
   if(m1==m2) return MAP_ERR_MBIT|MAP_ERR_SP_SUPERPOSICION;
#endif

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m2,dto,dir);

   _F_MAP(map,0,0,m1,m1,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);

   return 0;
}



















/* Sistema para la configuraci╒n del arreglo de formato de operaci╒n.
 Consiste en un arreglo de enteros:
 - primer valor: m┌todo de repetici╒n
 - hasta el penёltimo: indicador del tipo de operaci╒n que se puede realizar
 - ёltimo: valor de terminaci╒n
*/
/*M═xima cantidad de elementos de configuraci╒n */
#define MAP_SC_MAXIMA_CANTIDAD_DE_ELEMENTOS  1024

#define MAP_SC_FIN 0// determina el valor de terminaci╒n del arreglo
/* M┌todos de repetici╒n.
 Se ubica en el primer lugar del arreglo de configuraci╒n
*/
#define MAP_SC_REPITE_ULTIMO 1// repite el ёltimo valor del arreglo
#define MAP_SC_REPITE_TODO   2// repite desde el primero al ёltimo
/* Indicador del tipo de operaci╒n
*/
#define MAP_SC_MUEV      16// movimiento, tiene que estar en todas. [2 l║neas]

#define MAP_SC_RAIZ_     32// ra║z cuadrada. [9]
#define MAP_SC_MULT_     64// multiplicaci╒n. [9]
#define MAP_SC_DIVI_    128// divisi╒n. [8]
#define MAP_SC_SUMA_    256// suma doble. [5]
#define MAP_SC_SIZQ_    512// suma a la izquierda. [5]
#define MAP_SC_SDER_   1024// suma a la derecha. [5]
#define MAP_SC_OPBI_   2048// operaci╒n binaria doble (1 auxiliar). [4]
#define MAP_SC_BIZQ_   4096// operaci╒n binaria a la izquierda. [4]
#define MAP_SC_BDER_   8192// operaci╒n binaria a la derecha. [4]
#define MAP_SC_OPUN_  16384// operaci╒n unaria doble (1 auxiliar). [3]
#define MAP_SC_UIZQ_  32768// operaci╒n unaria a la izquierda. [3]
#define MAP_SC_UDER_  65536// operaci╒n unaria a la derecha. [3]

#define MAP_SC_UIZQ  (MAP_SC_UIZQ_|MAP_SC_MUEV)
#define MAP_SC_UDER  (MAP_SC_UDER_|MAP_SC_MUEV)
#define MAP_SC_OPUN  (MAP_SC_OPUN_|MAP_SC_UIZQ|MAP_SC_UDER|MAP_SC_MUEV)
#define MAP_SC_BIZQ  (MAP_SC_BIZQ_|MAP_SC_UIZQ|MAP_SC_MUEV)
#define MAP_SC_BDER  (MAP_SC_BDER_|MAP_SC_UDER|MAP_SC_MUEV)
#define MAP_SC_OPBI  (MAP_SC_OPBI_|MAP_SC_BIZQ|MAP_SC_BDER|MAP_SC_MUEV)
#define MAP_SC_SDER  (MAP_SC_SDER_|MAP_SC_BDER|MAP_SC_MUEV)
#define MAP_SC_SIZQ  (MAP_SC_SIZQ_|MAP_SC_BIZQ|MAP_SC_MUEV)
#define MAP_SC_SUMA  (MAP_SC_SUMA_|MAP_SC_SIZQ|MAP_SC_BIZQ|MAP_SC_OPBI|MAP_SC_MUEV)

#define MAP_SC_RAIZ  (MAP_SC_RAIZ_|MAP_SC_SUMA|MAP_SC_MUEV)
#define MAP_SC_MULT  (MAP_SC_MULT_|MAP_SC_SIZQ|MAP_SC_MUEV)
#define MAP_SC_DIVI  (MAP_SC_DIVI_|MAP_SC_SUMA|MAP_SC_MUEV)
// Indica que se pueden realizar todas las operaciones
#define MAP_SC_TODO  (MAP_SC_RAIZ|MAP_SC_MULT|MAP_SC_DIVI|MAP_SC_MUEV)

/* Configuraciones de ejemplo */

/* Sucesi╒n generada: TODO, MUEV, MUEV, MUEV, MUEV, ... */
unsigned int c_map_sc_ej1[]={
                             MAP_SC_REPITE_ULTIMO,// m┌todo de repetici╒n
                             MAP_SC_TODO,
                             MAP_SC_MUEV,
                             MAP_SC_FIN// Fin del arreglo
                            };
/* Sucesi╒n generada: TODO, MUEV, TODO, MUEV, TODO, ... */
unsigned int c_map_sc_ej2[]={
                             MAP_SC_REPITE_TODO,// m┌todo de repetici╒n
                             MAP_SC_TODO,
                             MAP_SC_MUEV,
                             MAP_SC_FIN// Fin del arreglo
                            };
                          


/* Contiene informaci╒n de configuraci╒n del sistema simplificado */
struct MAP_S_DATOS_DE_CONFIGURACION{
          // Nёmero de celdas de separaci╒n entre cada bit
          //de todos los datos (primer_uno), generalmente '2'
          int separacion;
          
          // Configura el arreglo de formato de operaci╒n
          unsigned int *cfo;

          // Deja un espacio libre en cada formato de operaci╒n,
          //que se mide en datos
          int n_datos_no_asignables;
};


/* Define errores */
#define MAP_S_ERROR_SIN_MEMORIA 1// no hay memoria

/* Define tama╓o m═ximo de los arreglos auxiliares */
#define MAP_S_TAM_AUX           12// Para arreglos de tama╓o normal (3)
#define MAP_S_TAM_AUX_DOBLE     10// Para arreglos de tama╓o doble (8)
#define MAP_S_TAM_AUX_VARIABLE   2// Para arreglos de tama╓o variable (0)

/**/
struct MAP_S_PILA_DE_FORMATO_DE_DATO{
          MAP_FORMATO_DE_DATO fd;

          struct MAP_S_PILA_DE_FORMATO_DE_DATO *ant;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

};

/* Estructura que contiene los punteros de los datos auxiliares */
struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES{
          // Auxiliares de tama╓o normal
          int n_aux;// nёmero de elementos del arreglo
          int i_aux;// contador
          MAP_FORMATO_DE_DATO **aux;//arreglo de punteros
          // Auxiliares de tama╓o doble
          int n_aux_td;// nёmero de elementos del arreglo
          int i_aux_td;// contador
          MAP_FORMATO_DE_DATO **aux_td;//arreglo de punteros
          // Auxiliares de tama╓o variable
          int n_aux_tv;// nёmero de elementos del arreglo
          int i_aux_tv;// contador
          MAP_FORMATO_DE_DATO **aux_tv;//arreglo de punteros

};

/* Estructura del formato de operaci╒n */
typedef struct MAP_S_FORMATO_DE_OPERACION{
          // Informaci╒n
//          int tam_op;// tama╓o total en celdas de la operaci╒n, potencia de dos
//          int tam_dato;// tama╓o del dato en celdas
//          unsigned int dto;// formato de los datos
//          unsigned int primer_uno;// primer uno del formato de dato
          unsigned int clases_de_op;// arreglo de bits indicadores de las
                                    //clases de operaciones que se pueden
                                    //realizar
                                    
          // Contador de bits de datos asignables
          int cont_bits_datos_asignables;
          
          // Pila de datos
          // Contiene todos los datos
          int n_datos;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *ant;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;
          
          // LISTA DE жNDICES DE DATOS AUXILIARES

          //CON UBICACIЮN ESPECIAL
          struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_ue;
          //CON UBICACIЮN ESPECIAL INVERSA
          struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_ui;
          //CON UBICACIЮN NO ESPECIAL
          struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_un;

} MAP_S_FORMATO_DE_OPERACION;


/* Estructura del elemento de procesamiento */
typedef struct MAP_S_ELEMENTO_DE_PROCESAMIENTO{
          int tam_elemento_de_procesamiento;// tama╓o en celdas del elemento
          int tam_operacion;// tama╓o en celdas de cada formato de operaci╒n, potencia de dos
          int n_bits_datos_asignables;// nёmero total de bits de datos asignables
          // Informaci╒n de los datos de tama╓o normal
          int tam_dato;// tama╓o del dato en celdas
          unsigned int dto;// formato de los datos
          unsigned int primer_uno;// primer uno del formato de dato

          int n_msfo;// nёmero de estructuras MAP_S_FORMATO_DE_OPERACION
          MAP_S_FORMATO_DE_OPERACION *msfo;// arreglo

} MAP_S_ELEMENTO_DE_PROCESAMIENTO;


/* Representaci╒n de reales */
#define MAP_S_PUNTO_FIJO     1
#define MAP_S_PUNTO_FLOTANTE 2

/* Estructura para datos del sistema simplificado */
typedef struct MAP_S_DATO{
          // representaci╒n de reales
          unsigned int rr;// arreglo de bits indicadores
                            // 1: punto fijo
                            // 2: punto flotante
                            // 3: fijo y flotante
          MAP_FORMATO_DE_DATO *d;// dato
          
          // INFORMACIЮN ALTERNATIVA
          // signo del dato,
          MAP_FORMATO_DE_DATO *s;// 1: negativo
                                 // 0: positivo
          // indicador de desbordamiento del dato
          MAP_FORMATO_DE_DATO *desborde;// 1: desbordamiento
                                        // 0: sin desbordamiento
          // Para datos en punto flotante
          MAP_FORMATO_DE_DATO *s_mantisa,// signo de mantisa
                              *exponente,// exponente
                              *mantisa;  // mantisa
          // PUNTERO AL ELEMENTO DE PROCESAMIENTO
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

} MAP_S_DATO;


/* Pila auxiliar, para acumular formatos de datos.
 - En el primer elemento no se acumulan datos */
struct MAP_PILA_DE_S_DATO{
          // informaci╒n del dato
          // para punto fijo
          int tam,      // tama╓o en bits de la variable
              coma;     // posici╒n de la coma
          // para punto flotante
          // --------COMPLETAR---------
          // para punto fijo y flotante
          unsigned int rr;// arreglo de bits indicadores
          MAP_S_DATO *d;// puntero del dato a ordenar
          
          // elemento anterior, va del ёltimo al primero
          struct MAP_PILA_DE_S_DATO *ant;
          // elemento siguiente, va del primero al ёltimo
          struct MAP_PILA_DE_S_DATO *sig;
};

/* Pila auxiliar, para acumular formatos de operaci╒n,
 - En el primer elemento no se acumulan datos */
struct MAP_PILA_DE_S_FORMATO_DE_OPERACION{
          // informaci╒n de la pila
          MAP_S_FORMATO_DE_OPERACION msfo;
          
          // elemento anterior, va del ёltimo al primero
          struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *ant;
          // elemento siguiente, va del primero al ёltimo
          struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *sig;
};





/* --- FUNCIЮN UTILIZADA POR EL USUARIO ---
 Carga la configuraci╒n
*/
int MAP_S_carga_configuracion(struct MAP_S_DATOS_DE_CONFIGURACION *conf)
{
   conf->separacion=1<<1;
   conf->cfo=c_map_sc_ej1;
   conf->n_datos_no_asignables=2;

   return 0;
}

/* --- FUNCIЮN UTILIZADA POR EL USUARIO ---
 Comienzo para la definici╒n de variables
*/
int MAP_S_comienzo_define_var(struct MAP_PILA_DE_S_DATO *pila)
{
   pila->ant=NULL;
   pila->sig=NULL;

   return 0;
}

/* funci╒n copia de "mapadm" */
int MAP_S_calcula_valor_minimo_potencia_de_dos(int n)
{
   int i,aux;

   for(i=0;i<32;i++) if((1<<i)>=n) break;
   aux=1<<i;

   return aux;
}

/* --- FUNCIЮN UTILIZADA POR EL USUARIO ---
 Definici╒n de variables en punto fijo
*/
int MAP_S_define_var_fijo(
                  // pila para acumular
                  struct MAP_PILA_DE_S_DATO *pila,// lo ёnico que se utiliza
                                                  // de esta pila es el 'ant'
                  MAP_S_DATO *d,// variable a definir
                  int tam,      // tama╓o en bits de la variable
                  int coma)     // posici╒n de la coma
{
   struct MAP_PILA_DE_S_DATO *aux;
   // crea un elemento
   aux=calloc(1,sizeof(struct MAP_PILA_DE_S_DATO));
   if(aux==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   // para punto fijo
   aux->rr=MAP_S_PUNTO_FIJO;
   aux->tam=MAP_S_calcula_valor_minimo_potencia_de_dos(tam);
   if((coma>=aux->tam)||(coma<0)) aux->coma=0;
   else                           aux->coma=coma;
   aux->d=d;
   // pone toda la pila dentro del elemento creado
   aux->sig=NULL;// ёltimo elemento
   if(pila->ant==NULL) pila->sig=aux;// primer elemento
   else                pila->ant->sig=aux;
   aux->ant=pila->ant;
   pila->ant=aux;
  
   return 0;
}

/* Quita y elimina un elemento, del primero al ёltimo */
int MAP_S_quita_un_elemento_de_la_pila_de_s_dato(
           struct MAP_PILA_DE_S_DATO *pila)
{
   struct MAP_PILA_DE_S_DATO *aux;

   if(pila->sig==NULL) return 0;// no tiene elementos
   aux=pila->sig;
   pila->sig=aux->sig;
   free(aux);
   if(pila->sig==NULL) pila->ant=NULL;

   return 0;
}

/* Busca m═ximo tama╓o de dato en la pila */
int MAP_S_busca_maximo_tam_de_dato_en_la_pila(struct MAP_PILA_DE_S_DATO *pila)
{
   int i,tam;
   struct MAP_PILA_DE_S_DATO *p_aux;

   tam=0;//inicial
   p_aux=pila->ant;
   while(p_aux!=NULL){
    if(p_aux->tam>tam) tam=p_aux->tam;
    p_aux=p_aux->ant;
   }

   return tam;
}

/* Devuelve 1 si la pila no est═ vac║a */
int MAP_S_pila_no_vacia(struct MAP_PILA_DE_S_DATO *pila)
{
   if(pila->sig!=NULL) return 1;// pila no vac║a
   else                return 0;
}

/* Obtiene el ║ndice del ёltimo elemento */
int MAP_S_obtiene_el_indice_de_ultimo(unsigned int *cfo)
{
   int i;

   for(i=0;(cfo[i]!=MAP_SC_FIN)&&(i<MAP_SC_MAXIMA_CANTIDAD_DE_ELEMENTOS);i++)
    break;
   if(i==0) return 0;
   else     return i-1;
}

/* Segёn el ║ndice, determina la clase de operaci╒n */
unsigned int MAP_S_obtiene_clase_de_operacion(
                    unsigned int *cfo,// Arreglo de clases de operaciones
                    unsigned int masc,// M═scara de bits, para la repetici╒n
                    int i_ultimo,     // жndice de ёltimo elemento
                    int indice)       // жndice
{
   int i;
   unsigned int aux;

   if(cfo[0]==MAP_SC_FIN){// Conjunto vac║o
    return MAP_SC_FIN;
   }
   else if(cfo[0]==MAP_SC_REPITE_ULTIMO){
    if((indice+1)<i_ultimo) return cfo[indice+1];
    else                    return cfo[i_ultimo];
   }
   else if(cfo[0]==MAP_SC_REPITE_TODO){
    aux=indice&masc;
    if((aux+1)<i_ultimo) return cfo[aux+1];
    else                 return cfo[i_ultimo];
   }

   return MAP_SC_FIN;// error
}

/* Inicializa */
int MAP_S_inicializa_pila_de_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p_fo)
{
   p_fo->ant=NULL;
   p_fo->sig=NULL;
}

/* Carga un elemento a la pila */
int MAP_S_carga_pila_de_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p_fo)
{
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *aux;
   // crea un elemento
   aux=calloc(1,sizeof(struct MAP_PILA_DE_S_FORMATO_DE_OPERACION));
   if(aux==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   // pone toda la pila dentro del elemento creado
   aux->sig=NULL;// ёltimo elemento
   if(p_fo->ant==NULL) p_fo->sig=aux;// primer elemento
   else                p_fo->ant->sig=aux;
   aux->ant=p_fo->ant;
   p_fo->ant=aux;
  
   return 0;
}

/* Quita y elimina un elemento, del primero al ёltimo */
int MAP_S_quita_un_elemento_de_la_pila_de_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *pila)
{
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *aux;

   if(pila->sig==NULL) return 0;// no tiene elementos
   aux=pila->sig;
   pila->sig=aux->sig;
   free(aux);
   if(pila->sig==NULL) pila->ant=NULL;

   return 0;
}


/* Inicializa pila de formatos de datos */
int MAP_S_inicializa_pila_de_formato_de_dato(MAP_S_FORMATO_DE_OPERACION *msfo)
{
   msfo->ant=NULL;
   msfo->sig=NULL;
}

/* Carga un elemento a la pila de formatos de datos */
int MAP_S_carga_pila_de_formato_de_dato(MAP_S_FORMATO_DE_OPERACION *msfo)
{
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *aux;
   // crea un elemento
   aux=calloc(1,sizeof(struct MAP_S_PILA_DE_FORMATO_DE_DATO));
   if(aux==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   // incrementa uno al contador de datos
   (msfo->n_datos)++;
   // pone toda la pila dentro del elemento creado
   aux->sig=NULL;// ёltimo elemento
   if(msfo->ant==NULL) msfo->sig=aux;// primer elemento
   else                msfo->ant->sig=aux;
   aux->ant=msfo->ant;
   msfo->ant=aux;
  
   return 0;
}

/* Quita y elimina un elemento, del primero al ёltimo */
int MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato(
           MAP_S_FORMATO_DE_OPERACION *msfo)
{
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *aux;

   if(msfo->sig==NULL) return 0;// no tiene elementos
   aux=msfo->sig;
   msfo->sig=aux->sig;
   free(aux);
   if(msfo->sig==NULL) msfo->ant=NULL;

   return 0;
}

/* Inicializa punteros a datos auxiliares */
int MAP_S_inicializa_punteros_a_datos_auxiliares(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p)
{
   p->n_aux=MAP_S_TAM_AUX;
   p->i_aux=0;
   p->aux=calloc(MAP_S_TAM_AUX,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   p->n_aux_td=MAP_S_TAM_AUX_DOBLE;
   p->i_aux_td=0;
   p->aux_td=calloc(MAP_S_TAM_AUX_DOBLE,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux_td==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   p->n_aux_tv=MAP_S_TAM_AUX_VARIABLE;
   p->i_aux_tv=0;
   p->aux_tv=calloc(MAP_S_TAM_AUX_VARIABLE,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux_tv==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   return 0;
}

/* carga un puntero, de auxiliares de tama╓o normal */
int MAP_S_carga_puntero_a_datos_auxiliares(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd)
{
   int i;

   i=p->i_aux;
   p->aux[i]=fd;
   (p->i_aux)++;

   return 0;
}

/* carga un puntero, de auxiliares de tama╓o doble */
int MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd)
{
   int i;

   i=p->i_aux_td;
   p->aux_td[i]=fd;
   (p->i_aux_td)++;

   return 0;
}

/*
struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES{
      // Auxiliares de tama╓o normal
      int n_aux;// nёmero de elementos del arreglo
      MAP_FORMATO_DE_DATO **aux;//arreglo de punteros
      // Auxiliares de tama╓o doble
      int n_aux_td;// nёmero de elementos del arreglo
      MAP_FORMATO_DE_DATO **aux_td;//arreglo de punteros
      // Auxiliares de tama╓o variable
      int n_aux_tv;// nёmero de elementos del arreglo
      MAP_FORMATO_DE_DATO **aux_tv;//arreglo de punteros
};
typedef struct MAP_S_FORMATO_DE_OPERACION{
      unsigned int clases_de_op;
      int cont_bits_datos_asignables;// Contador de bits de datos asignables
      // Pila de datos
      int n_datos;// Contiene todos los datos
      struct MAP_S_PILA_DE_FORMATO_DE_DATO *ant;
      struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

      struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_ue;//CON UBICACIЮN ESPECIAL
      struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_ui;//CON UBICACIЮN ESPECIAL INVERSA
      struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_un;//CON UBICACIЮN NO ESPECIAL
} MAP_S_FORMATO_DE_OPERACION;
*/
/* Carga un elemento en la pila, al cual lo inicializa y le ingresa los datos
*/
int MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p_fo,// pila a cargar
           unsigned int cl_op,// clase de operaci╒n a crear
           struct MAP_PILA_DE_S_DATO *pila,// datos a ordenar
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// puntero del elemento de procesamiento
           int n_datos_no_asignables,// Cantidad de datos que no se asignar═n
           int indice)// ║ndice del formato de dato
{
   unsigned int dir,       // para ubicaci╒n especial
                dir_x2,    // para 'x2'
                dir_ultimo,// para ubicaci╒n especial inversa
                dir_mitad; // para datos de tama╓o normal
   // Direcciones para los datos
   unsigned int dir_bit,
                dir_bit_x2,
                dir_bit_ultimo,
                dir_bit_mitad;
   unsigned int dto,dto_doble;
   unsigned int ultimo_uno;
   int j;

   dir=ep->tam_operacion*indice;// direcci╒n en celdas
   dir_bit=dir*CANTIDAD_DE_BITS_MAP;
   dir_x2=(ep->primer_uno)>>1;
   dir_bit_x2=(dir_x2|dir)*CANTIDAD_DE_BITS_MAP;// para 'x2'
   dir_ultimo=(ep->primer_uno)-1;
   dir_bit_ultimo=(dir_ultimo|dir)*CANTIDAD_DE_BITS_MAP;
   
   dir_mitad=(ep->tam_operacion)>>1;
   dir_bit_mitad=(dir_mitad|dir)*CANTIDAD_DE_BITS_MAP;
   dto=ep->dto;
   ultimo_uno=MAPU_ultimo_uno_de_dato(dto);
   dto_doble=dto|(ultimo_uno<<1);
   
   if(MAP_S_carga_pila_de_formato_de_operacion(p_fo))
      return MAP_S_ERROR_SIN_MEMORIA;
      
   p_fo->sig->msfo.clases_de_op=cl_op;
   p_fo->sig->msfo.cont_bits_datos_asignables=ep->n_bits_datos_asignables;
   p_fo->sig->msfo.n_datos=0;
   p_fo->sig->msfo.ant=NULL;
   p_fo->sig->msfo.sig=NULL;
   MAP_S_inicializa_punteros_a_datos_auxiliares(&(p_fo->sig->msfo.p_ue));
   MAP_S_inicializa_punteros_a_datos_auxiliares(&(p_fo->sig->msfo.p_ui));
   MAP_S_inicializa_punteros_a_datos_auxiliares(&(p_fo->sig->msfo.p_un));

   MAP_S_inicializa_pila_de_formato_de_dato(&(p_fo->sig->msfo));

   if(cl_op==MAP_SC_TODO){// Se pueden realizar todas las operaciones
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  здддбдддбдддбдддбдддбдддбдддбддд©
   //  Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё 1 bit
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё x2Ё  sЁ x2Ё  sЁ x2Ё  sЁ x2Ё  sЁ 2
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё x6Ё x3Ё x6Ё x3Ё x6Ё x3Ё x6Ё x3Ё 3
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё x7Ё x4Ё x7Ё x4Ё x7Ё x4Ё x7Ё x4Ё 4
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё * Ё x5Ё * Ё x5Ё * Ё x5Ё * Ё x5Ё 5
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё * Ё x8Ё * Ё x8Ё * Ё   Ё * Ё   Ё 6
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 7
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 8
   //  юдддадддадддадддадддадддадддаддды
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    //    MAP_configura_dato_b(fd,dto,dir,coma);
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|0,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|1,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|2,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|3,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|4,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir_bit_x2|1,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_un),&(p_fo->sig->msfo.ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),
                         dto_doble,dir_bit_ultimo|2,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ui),&(p_fo->sig->msfo.ant->fd));
    // x7
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),
                         dto_doble,dir_bit_ultimo|3,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ui),&(p_fo->sig->msfo.ant->fd));
    // para la multiplicaci╒n
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto,dir_bit_mitad|3,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto,dir_bit_mitad|4,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // y6 o x8
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto,dir_bit_mitad|5,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    
   }
   else if(cl_op==MAP_SC_DIVI){
   //   ORDEN DE DATOS PARA LA DIVISIЮN
   //    8   7   6   5   4   3   2   1
   //  здддбдддбдддбдддбдддбдддбдддбддд©
   //  Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё 1 bit
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё x2Ё  sЁ x2Ё  sЁ x2Ё  sЁ x2Ё  sЁ 2
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё  bЁ x3Ё  bЁ x3Ё  aЁ x3Ё  aЁ x3Ё 3
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x4Ё   Ё x4Ё   Ё x4Ё   Ё x4Ё 4
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x5Ё   Ё x5Ё   Ё x5Ё   Ё x5Ё 5
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 6
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 7
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 8
   //  юдддадддадддадддадддадддадддаддды
   // b y a: (es 'x6' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    //    MAP_configura_dato_b(fd,dto,dir,coma);
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|0,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|1,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|2,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|3,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|4,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir_bit_x2|1,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_un),&(p_fo->sig->msfo.ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),
                         dto_doble,dir_bit_ultimo|2,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;                     
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ui),&(p_fo->sig->msfo.ant->fd));

   }
   else if(cl_op==MAP_SC_MULT){
   //   ORDEN DE DATOS PARA LA MULTIPLICACIЮN
   //    8   7   6   5   4   3   2   1
   //  здддбдддбдддбдддбдддбдддбдддбддд©
   //  Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё 1 bit
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё x2Ё  sЁ x2Ё  sЁ x2Ё  sЁ x2Ё  sЁ 2
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё  bЁ x3Ё  bЁ x3Ё  aЁ x3Ё  aЁ x3Ё 3
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё y4Ё   Ё y4Ё   Ё   Ё   Ё   Ё 4
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё y5Ё   Ё y5Ё   Ё   Ё   Ё   Ё 5
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё y6Ё   Ё y6Ё   Ё   Ё   Ё   Ё 6
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 7
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 8
   //  юдддадддадддадддадддадддадддаддды
   // b y a: (es 'x6' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    //    MAP_configura_dato_b(fd,dto,dir,coma);
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|0,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|1,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir|2,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto_doble,dir_bit_x2|1,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    p_fo->sig->msfo.p_un.aux_td[0]=&(p_fo->sig->msfo.ant->fd);
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_un),&(p_fo->sig->msfo.ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),
                         dto_doble,dir_bit_ultimo|2,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;                     
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(p_fo->sig->msfo.p_ui),&(p_fo->sig->msfo.ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto,dir_bit_mitad|3,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto,dir_bit_mitad|4,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));
    // y6
    if(MAP_S_carga_pila_de_formato_de_dato(&(p_fo->sig->msfo))) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(p_fo->sig->msfo.ant->fd),dto,dir_bit_mitad|5,0);
    p_fo->sig->msfo.cont_bits_datos_asignables-=p_fo->sig->msfo.ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares(
           &(p_fo->sig->msfo.p_ue),&(p_fo->sig->msfo.ant->fd));

   }
   else if(cl_op==MAP_SC_RAIZ){
   //   ORDEN DE DATOS PARA LA RAжZ CUADRADA
   //    8   7   6   5   4   3   2   1
   //  здддбдддбдддбдддбдддбдддбдддбддд©
   //  Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё 1 bit
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё x2Ё  sЁ x2Ё  sЁ x2Ё  sЁ x2Ё  sЁ 2
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё x6Ё x3Ё x6Ё x3Ё x6Ё x3Ё x6Ё x3Ё 3
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё x7Ё x4Ё x7Ё x4Ё x7Ё x4Ё x7Ё x4Ё 4
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё * Ё x5Ё * Ё x5Ё * Ё x5Ё * Ё x5Ё 5
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё * Ё  aЁ * Ё  aЁ * Ё   Ё * Ё   Ё 6
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 7
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 8
   //  юдддадддадддадддадддадддадддаддды
   // a: (es 'x8' de MAP_SC_TODO)

   }
   else if(cl_op==MAP_SC_SUMA){
   //   ORDEN DE DATOS PARA LA SUMA DE 2 AUXILIARES
   //    8   7   6   5   4   3   2   1
   //  здддбдддбдддбдддбдддбдддбдддбддд©
   //  Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё 1 bit
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x2Ё   Ё x2Ё   Ё x2Ё   Ё x2Ё 2
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x3Ё   Ё x3Ё   Ё x3Ё   Ё x3Ё 3
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x4Ё   Ё x4Ё   Ё x4Ё   Ё x4Ё 4
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x5Ё   Ё x5Ё   Ё x5Ё   Ё x5Ё 5
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 6
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 7
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 8
   //  юдддадддадддадддадддадддадддаддды
   // x2: (es 's' de MAP_SC_TODO)

   }
   else if(cl_op==MAP_SC_SIZQ){

   }
   else if(cl_op==MAP_SC_SDER){

   }
   else if(cl_op==MAP_SC_OPBI){
   //   ORDEN DE DATOS PARA LAS OPERACIONES BINARIAS
   //    8   7   6   5   4   3   2   1
   //  здддбдддбдддбдддбдддбдддбдддбддд©
   //  Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё 1 bit
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x2Ё   Ё x2Ё   Ё x2Ё   Ё x2Ё 2
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x3Ё   Ё x3Ё   Ё x3Ё   Ё x3Ё 3
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x4Ё   Ё x4Ё   Ё x4Ё   Ё x4Ё 4
   //  юдддадддадддадддадддадддадддаддды
   // x2: (es 's' de MAP_SC_TODO)
   
   }
   else if(cl_op==MAP_SC_BDER){

   }
   else if(cl_op==MAP_SC_BIZQ){

   }
   else if(cl_op==MAP_SC_OPUN){
   //   ORDEN DE DATOS PARA LAS OPERACIONES UNARIAS
   //    8   7   6   5   4   3   2   1
   //  здддбдддбдддбдддбдддбдддбдддбддд©
   //  Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё 1 bit
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x2Ё   Ё x2Ё   Ё x2Ё   Ё x2Ё 2
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x3Ё   Ё x3Ё   Ё x3Ё   Ё x3Ё 3
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 4
   //  юдддадддадддадддадддадддадддаддды
   // x2: (es 's' de MAP_SC_TODO)

   }
   else if(cl_op==MAP_SC_UDER){

   }
   else if(cl_op==MAP_SC_UIZQ){

   }
   else if(cl_op==MAP_SC_MUEV){
   //   ORDEN DE DATOS PARA EL MOVIMIENTO DE DATOS
   //    8   7   6   5   4   3   2   1
   //  здддбдддбдддбдддбдддбдддбдддбддд©
   //  Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё   Ё x1Ё 1 bit
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё x2Ё   Ё x2Ё   Ё x2Ё   Ё x2Ё 2
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 3
   //  цдддедддедддедддедддедддедддеддд╢
   //  Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё   Ё 4
   //  юдддадддадддадддадддадддадддаддды
   // x2: (es 's' de MAP_SC_TODO)

   }
   else{

   }


   return 0;
}

/* --- FUNCIЮN UTILIZADA POR EL USUARIO ---
 F║n de la definici╒n de variables

 PROCESO:
 - Determina el tama╓o del formato de operaci╒n, a partir de la variable
 de mayor tama╓o.
 - Ordena las variables definidas, en el patr╒n de formatos de operaci╒n
*/
int MAP_S_fin_define_var(struct MAP_PILA_DE_S_DATO *pila,
                         MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// puntero del elemento de procesamiento
                         struct MAP_S_DATOS_DE_CONFIGURACION *conf)
{
   int i,j,tam_max;
   unsigned int dto;
   unsigned int cl_op,masc;
   int i_ultimo,//║ndice de ёltimo elemento de configuraci╒n
       i_desp;//║ndice de desplazamiento del primer uno
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION p_fo;
   int n_datos_no_asignables;

   tam_max=MAP_S_busca_maximo_tam_de_dato_en_la_pila(pila);
   if(tam_max<4) return 0;
   MAP_S_inicializa_pila_de_formato_de_operacion(&p_fo);
   n_datos_no_asignables=conf->n_datos_no_asignables;
   i_desp=indice_de_desplazamiento(conf->separacion);
   dto=(tam_max-1)<<i_desp;// uniforme

   ep->tam_operacion=tam_max*conf->separacion*2;// cantidad de celdas de la operaci╒n
   ep->n_bits_datos_asignables=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   ep->tam_dato=tam_max;
   ep->dto=dto;
   ep->primer_uno=conf->separacion;

   i_ultimo=MAP_S_obtiene_el_indice_de_ultimo(conf->cfo);
   masc=MAP_S_calcula_valor_minimo_potencia_de_dos(i_ultimo)-1;
   i=0;
   while(MAP_S_pila_no_vacia(pila)){
    cl_op=MAP_S_obtiene_clase_de_operacion(conf->cfo,masc,i_ultimo,i);
    MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           &p_fo,cl_op,pila,ep,n_datos_no_asignables,i);
    i++;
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
                           0,0,0,0,0,0,//instrucci╒n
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
   
   // tama╓o del elemento de procesamiento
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
   //--------- SIN - DISTRIBUCIЮN COMPLEJA --------------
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
   //     unsigned int spc_dato,      // dato de la distribuci╒n compleja
   //     unsigned int spc_dir,       // direcci╒n de la distribuci╒n compleja
   //     MAP_FORMATO_DE_DATO *a,     // operando
   //     int n_bits)
   i=MAPLUSE_desplazamiento_a_la_izquierda_copia(map,0,0,fd[0],11);
   imprime_cadena(" Fin de MAPLUSE_desp_a_la_izquierda_copia");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_desp_a_la_derecha_copia  ");
   //MAPLUSE_desplazamiento_a_la_derecha_copia(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci╒n compleja
   //     unsigned int spc_dir,       // direcci╒n de la distribuci╒n compleja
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
   //     unsigned int spc_dato,      // dato de la distribuci╒n compleja
   //     unsigned int dto1,          // dato
   //     unsigned int dir,           // direcci╒n
   //     unsigned int m1,            // m═scara
   //     int n_bits)                 // cantidad de bits desplazados
   i=MAPLUSE_desplazamiento_a_la_izquierda_copia_cdym(map,0,0x1e,0,1,11);
   imprime_cadena(" Fin de MAPLUSE_desp_a_la_iz_copia_cdym");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_desp_a_la_de_copia_cdym  ");
   //MAPLUSE_desplazamiento_a_la_derecha_copia_cdym(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato,      // dato de la distribuci╒n compleja
   //     unsigned int dto1,          // dato
   //     unsigned int dir,           // direcci╒n
   //     unsigned int m1,            // m═scara
   //     int n_bits)                 // cantidad de bits desplazados
   i=MAPLUSE_desplazamiento_a_la_derecha_copia_cdym(map,0,0x1e,0,1,11);
   imprime_cadena(" Fin de MAPLUSE_desp_a_la_de_copia_cdym");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_mueve_si_q_es_uno ");
   // MAPLUSE_mueve_si_q_es_uno(MAP *map,  // puntero del bloque
   //     unsigned int spc_dato,   // dato de la distribuci╒n compleja
   //     unsigned int spc_dir,    // direcci╒n de la distribuci╒n compleja
   //     MAP_FORMATO_DE_DATO *a,  // dato a mover
   //     MAP_FORMATO_DE_DATO *b,  // dato a escribir
   //     MAP_FORMATO_DE_DATO *q,  // dato que condiciona el proceso
   //     MAP_FORMATO_DE_DATO *x1, // auxiliar 1
   //     MAP_FORMATO_DE_DATO *x2)
   i=MAPLUSE_mueve_si_q_es_uno(map,0,0,fd[0],fd[1],fd[2],fd[3],fd[4]);
   imprime_cadena(" Fin de MAPLUSE_mueve_si_q_es_uno");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

