/*
  PRUEBA FUNCIONES DEL ARCHIVO " mapsfap.c"

  Funciones:
  ---------

  - Definici¢n de variables
  - Inicializaci¢n
  - Manejo de operaciones
  

  FECHA: 22-12-2004
  CREADOR: DIEGO GERARDO LARROSA
*/


/* Anula las funciones de variables definidas en 'mapsfap' */
#define DEFINE_FUNCIONES_SIMPLIFICADO_DE_VARIABLES_MAP


//Cambia la configuraci¢n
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



















/* Sistema para la configuraci¢n del arreglo de formato de operaci¢n.
 Consiste en un arreglo de enteros:
 - primer valor: mÇtodo de repetici¢n
 - hasta el pen£ltimo: indicador del tipo de operaci¢n que se puede realizar
 - £ltimo: valor de terminaci¢n
*/
/*M†xima cantidad de elementos de configuraci¢n */
#define MAP_SC_MAXIMA_CANTIDAD_DE_ELEMENTOS  1024

#define MAP_SC_FIN 0// determina el valor de terminaci¢n del arreglo
/* MÇtodos de repetici¢n.
 Se ubica en el primer lugar del arreglo de configuraci¢n
*/
#define MAP_SC_REPITE_ULTIMO 1// repite el £ltimo valor del arreglo
#define MAP_SC_REPITE_TODO   2// repite desde el primero al £ltimo
/* Indicador del tipo de operaci¢n
*/
#define MAP_SC_MUEV      16// movimiento, tiene que estar en todas. [2 l°neas]

#define MAP_SC_RAIZ_     32// ra°z cuadrada. [9]
#define MAP_SC_MULT_     64// multiplicaci¢n. [9]
#define MAP_SC_DIVI_    128// divisi¢n. [8]
#define MAP_SC_SUMA_    256// suma doble. [5]
#define MAP_SC_SIZQ_    512// suma a la izquierda. [5]
#define MAP_SC_SDER_   1024// suma a la derecha. [5]
#define MAP_SC_OPBI_   2048// operaci¢n binaria doble (1 auxiliar). [4]
#define MAP_SC_BIZQ_   4096// operaci¢n binaria a la izquierda. [4]
#define MAP_SC_BDER_   8192// operaci¢n binaria a la derecha. [4]
#define MAP_SC_OPUN_  16384// operaci¢n unaria doble (1 auxiliar). [3]
#define MAP_SC_UIZQ_  32768// operaci¢n unaria a la izquierda. [3]
#define MAP_SC_UDER_  65536// operaci¢n unaria a la derecha. [3]

#define MAP_SC_EFLO_ 131072// extensi¢n para punto flotante
#define MAP_SC_EDES_ 262144// extensi¢n para el desbordamiento

#define MAP_SC_UIZQ  (MAP_SC_UIZQ_|MAP_SC_MUEV)
#define MAP_SC_UDER  (MAP_SC_UDER_|MAP_SC_MUEV)
#define MAP_SC_OPUN  (MAP_SC_OPUN_|MAP_SC_UIZQ|MAP_SC_UDER|MAP_SC_MUEV)
#define MAP_SC_BIZQ  (MAP_SC_BIZQ_|MAP_SC_UIZQ|MAP_SC_MUEV)
#define MAP_SC_BDER  (MAP_SC_BDER_|MAP_SC_UDER|MAP_SC_MUEV)
#define MAP_SC_OPBI  (MAP_SC_OPBI_|MAP_SC_BIZQ|MAP_SC_BDER|MAP_SC_OPUN|MAP_SC_MUEV)
#define MAP_SC_SDER  (MAP_SC_SDER_|MAP_SC_BDER|MAP_SC_MUEV|MAP_SC_EFLO_|MAP_SC_EDES_)
#define MAP_SC_SIZQ  (MAP_SC_SIZQ_|MAP_SC_BIZQ|MAP_SC_MUEV|MAP_SC_EFLO_|MAP_SC_EDES_)
#define MAP_SC_SUMA  (MAP_SC_SUMA_|MAP_SC_SIZQ|MAP_SC_SDER|MAP_SC_OPBI|MAP_SC_MUEV)

#define MAP_SC_RAIZ  (MAP_SC_RAIZ_|MAP_SC_SUMA|MAP_SC_MUEV)
#define MAP_SC_MULT  (MAP_SC_MULT_|MAP_SC_SIZQ|MAP_SC_OPUN|MAP_SC_MUEV)
#define MAP_SC_DIVI  (MAP_SC_DIVI_|MAP_SC_SUMA|MAP_SC_MUEV)
// Indica que se pueden realizar todas las operaciones
#define MAP_SC_TODO  (MAP_SC_RAIZ|MAP_SC_MULT|MAP_SC_DIVI|MAP_SC_MUEV)

/* Configuraciones de ejemplo */
/* Sucesi¢n generada: TODO, MUEV, MUEV, MUEV, MUEV, ... */
unsigned int c_map_sc_ej1[]={
                             MAP_SC_REPITE_ULTIMO,// mÇtodo de repetici¢n
                             MAP_SC_TODO,
                             MAP_SC_MUEV,
                             MAP_SC_FIN// Fin del arreglo
                            };
/* Sucesi¢n generada: TODO, MUEV, TODO, MUEV, TODO, ... */
unsigned int c_map_sc_ej2[]={
                             MAP_SC_REPITE_TODO,// mÇtodo de repetici¢n
                             MAP_SC_TODO,
                             MAP_SC_MUEV,
                             MAP_SC_FIN// Fin del arreglo
                            };


/* Define errores */
#define MAP_S_ERROR_SIN_MEMORIA            1// no hay memoria
#define MAP_S_ERROR_SIN_MEMORIA_ASOCIATIVA 2// no hay memoria asociativa

/* Define tama§o m†ximo de los arreglos auxiliares */
#define MAP_S_TAM_AUX  8// Para arreglos

/* Selecciona el control del °ndice de la distribuci¢n compleja */
#define MAP_S_SCI_E    0//por elemento de procesamiento
#define MAP_S_SCI_V    1//por varible

/* Configur aci¢n de niveles */
#define MAP_SC_N_FIN  -1// f°n de configuraci¢n de niveles


/**/
struct MAP_S_PILA_DE_FORMATO_DE_DATO{
          MAP_FORMATO_DE_DATO fd;

          struct MAP_S_PILA_DE_FORMATO_DE_DATO *ant;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

};

/* Estructura que contiene los punteros de los datos auxiliares */
struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES{
          // Auxiliares de tama§o normal a la derecha
          int n_aux_der;// n£mero de elementos del arreglo
          int i_aux_der;// contador
          MAP_FORMATO_DE_DATO **aux_der;//arreglo de punteros
          // Auxiliares de tama§o normal a la izquierda
          int n_aux_izq;// n£mero de elementos del arreglo
          int i_aux_izq;// contador
          MAP_FORMATO_DE_DATO **aux_izq;//arreglo de punteros
          // Auxiliares de tama§o doble
          int n_aux_td;// n£mero de elementos del arreglo
          int i_aux_td;// contador
          MAP_FORMATO_DE_DATO **aux_td;//arreglo de punteros
          // Auxiliares de tama§o variable
          int n_aux_tv;// n£mero de elementos del arreglo
          int i_aux_tv;// contador
          MAP_FORMATO_DE_DATO **aux_tv;//arreglo de punteros

};

/* Estructura del formato de operaci¢n */
typedef struct MAP_S_FORMATO_DE_OPERACION{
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
          
          // LISTA DE ÷NDICES DE DATOS AUXILIARES
          //CON UBICACI‡N ESPECIAL
          struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_ue;
          //CON UBICACI‡N ESPECIAL INVERSA
          struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_ui;
          //CON UBICACI‡N NO ESPECIAL
          struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_un;

} MAP_S_FORMATO_DE_OPERACION;


/* Estructura del elemento de procesamiento */
typedef struct MAP_S_ELEMENTO_DE_PROCESAMIENTO{
          int tam_elemento_de_procesamiento;// tama§o en celdas del elemento
          int desp_tam_elemento_de_procesamiento;// valor de desplazamiento, para acelerar c†lculos
          int tam_operacion;// tama§o en celdas de cada formato de operaci¢n, potencia de dos
          int desp_tam_operacion;
          int n_bits_datos_asignables;// n£mero total de bits de datos asignables
          // Informaci¢n de los datos de tama§o normal
          int tam_dato;// tama§o del dato en celdas
          unsigned int dto;// formato de los datos
          unsigned int primer_uno;// primer uno del formato de dato
          // formatos de datos, para el movimiento
          MAP_FORMATO_DE_DATO fd_mov1;
          MAP_FORMATO_DE_DATO fd_mov2;

          int n_msfo;// n£mero de estructuras MAP_S_FORMATO_DE_OPERACION
          MAP_S_FORMATO_DE_OPERACION *msfo;// arreglo

          //    DISTRIBUCI‡N COMPLEJA DESCENDENTE
          // Nivel
          int nivel;
          // Configuraci¢n de niveles
          int *cfn;
          // Selecciona el control del °ndice de la distribuci¢n compleja
          //por variable, o por elemento de procesamiento.
          int sci;// MAP_S_SCI_V: por variable
                  // MAP_S_SCI_E: por elemento de procesamiento
          // Cantidad de elementos, potencia de dos
          int n_2;
          // M†scara de bits, para seleccionar el sector de influencia
          unsigned int m;
          // M†scara de bits, para seleccionar la posici¢n de la variable
          unsigned int m2;
          // Clase de selecci¢n, todo o uno
          int dc_sel;// MAP_NO_SEL_DC  0// Selecciona uno
                     // MAP_SEL_DC     1// Selecciona todo el elemento de procesamiento
          // ÷ndice de selecci¢n
          int i_sel;
          // Pila de niveles, para variables multidimensionales.
          // Contien el puntero del nivel superior.
          // Si es el primer nivel, contiene NULL
          struct MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_sup;

          //    DISTRIBUCI‡N COMPLEJA ASCENDENTE
          struct MAP_ELEMENTO_DE_PROCESAMIENTO *ep_a;

          //    MEMORIA
          MAP *map;// Puntero a la memoria

} MAP_S_ELEMENTO_DE_PROCESAMIENTO;


/* Representaci¢n de reales */
#define MAP_S_PUNTO_FIJO     1
#define MAP_S_PUNTO_FLOTANTE 2

/* Estructura para datos del sistema simplificado */
typedef struct MAP_S_DATO{
          // representaci¢n de reales
          unsigned int rr;// arreglo de bits indicadores
                            // 1: punto fijo
                            // 2: punto flotante
                            // 3: fijo y flotante
          MAP_FORMATO_DE_DATO *d;// dato
          
          // INFORMACI‡N ALTERNATIVA
          // signo del dato,
          MAP_FORMATO_DE_DATO *s;// 1: negativo
                                 // 0: positivo
          // indicador de desbordamiento del dato
          MAP_FORMATO_DE_DATO *desborde;// 1: desbordamiento
                                        // 0: sin desbordamiento
          // Para datos en punto flotante
          MAP_FORMATO_DE_DATO *exponente,// exponente
                              *mantisa;  // mantisa
          MAP_FORMATO_DE_DATO *f_error;  // error en coma flotante
          // PUNTERO AL ELEMENTO DE PROCESAMIENTO
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;
          // ARREGLO DE ÷NDICES DE SELECCI‡N, PARA VARIABLES MULTIDIMENSIONALES
          int *a_i_sel;

} MAP_S_DATO;


/* Pila auxiliar, para acumular formatos de datos.
 - En el primer elemento no se acumulan datos */
struct MAP_PILA_DE_S_DATO{
          // informaci¢n del dato
          // para coma fija
          int coma,     // posici¢n de la coma
              tipo;     // tipo de dato
          // para coma flotante
          int tam_e;
          // para coma fija y flotante
          int tam;        // tama§o en bits de la variable, y tama§o de la mantisa para coma flotante
          unsigned int rr;// arreglo de bits indicadores
          MAP_S_DATO *d;  // puntero del dato a ordenar
          
          // elemento anterior, va del £ltimo al primero
          struct MAP_PILA_DE_S_DATO *ant;
          // elemento siguiente, va del primero al £ltimo
          struct MAP_PILA_DE_S_DATO *sig;
};

/* Pila auxiliar, para acumular formatos de operaci¢n,
 - En el primer elemento no se acumulan datos */
struct MAP_PILA_DE_S_FORMATO_DE_OPERACION{
          // informaci¢n de la pila
          MAP_S_FORMATO_DE_OPERACION msfo;
          
          // elemento anterior, va del £ltimo al primero
          struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *ant;
          // elemento siguiente, va del primero al £ltimo
          struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *sig;
};

/* Estructura para la definici¢n de variables */
typedef struct MAP_S_DEFINE_VARIABLE{
          // Elemento de procesamiento
          MAP_S_ELEMENTO_DE_PROCESAMIENTO ep;
          // Pila auxiliar de datos, para la definici¢n de variables
          struct MAP_PILA_DE_S_DATO psd;

} MAP_S_DEFINE_VARIABLE;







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
   aux->sig=NULL;// £ltimo elemento
   if(msfo->ant==NULL) msfo->sig=aux;// primer elemento
   else                msfo->ant->sig=aux;
   aux->ant=msfo->ant;
   msfo->ant=aux;
  
   return 0;
}

/* Quita y elimina un elemento, del primero al £ltimo */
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

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Comienzo para la definici¢n de variables
*/
int MAP_S_comienzo_define_var(MAP_S_DEFINE_VARIABLE *dv)
{
   dv->psd.ant=NULL;
   dv->psd.sig=NULL;

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Se tiene que utilizar al principio, evita errores de memoria
*/
int MAP_S_inicializa(MAP_S_DEFINE_VARIABLE *dv)
{
   dv->ep.n_msfo=0;
   dv->ep.msfo=NULL;
   dv->ep.ep_sup=NULL;
   dv->ep.ep_a=NULL;
   dv->ep.map=NULL;
   MAP_S_comienzo_define_var(dv);

   return 0;
}

/* funci¢n copia de "mapadm" */
int MAP_S_calcula_valor_minimo_potencia_de_dos(int n)
{
   int i,aux;

   for(i=0;i<32;i++) if((1<<i)>=n) break;
   aux=1<<i;

   return aux;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Definici¢n de variables en punto fijo
*/
int MAP_S_define_var_fijo(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam,      // tama§o en bits de la variable
                  int coma,     // posici¢n de la coma
                  int tipo)     // tipo de dato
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
   aux->tipo=tipo;
   aux->d=d;
   // pone toda la pila dentro del elemento creado
   aux->sig=NULL;// £ltimo elemento
   if(dv->psd.ant==NULL) dv->psd.sig=aux;// primer elemento
   else                dv->psd.ant->sig=aux;
   aux->ant=dv->psd.ant;
   dv->psd.ant=aux;
  
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Definici¢n de variables en coma flotante
*/
int MAP_S_define_var_flot(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam_m,    // tama§o en bits de la mantisa
                  int tam_e)    // tama§o en bits del exponente
{
   struct MAP_PILA_DE_S_DATO *aux;

   // crea un elemento
   aux=calloc(1,sizeof(struct MAP_PILA_DE_S_DATO));
   if(aux==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   // para punto fijo
   aux->rr=MAP_S_PUNTO_FLOTANTE;
   aux->tam=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_m);
   aux->tam_e=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_e);
   aux->tipo=MAP_COMPLEMENTO_A_DOS;
   aux->d=d;
   // pone toda la pila dentro del elemento creado
   aux->sig=NULL;// £ltimo elemento
   if(dv->psd.ant==NULL) dv->psd.sig=aux;// primer elemento
   else                  dv->psd.ant->sig=aux;
   aux->ant=dv->psd.ant;
   dv->psd.ant=aux;
  
   return 0;
}

/* Compara los datos de la pila con el dato
- 1: no hay intersecci¢n
- 0: el dato se intersecta con alguno de la pila
*/
int MAP_S_compara_formato_de_dato_con_la_pila(
           MAP_S_FORMATO_DE_OPERACION *msfo,// contiene la pila de datos
           unsigned int dto,// dato
           unsigned int dir)
{
   unsigned int m;// m†scara para comparar dos datos
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

   sig=msfo->sig;
   while(sig!=NULL){
    m=~(sig->fd.dato_patron);
    m&=~dto;
    if((dir&m)==((sig->fd.dir_patron)&m)) return 0;// intersecci¢n
    sig=sig->sig;
   }

   return 1;
}

/* Obtiene el °ndice del £ltimo elemento */
int MAP_S_obtiene_el_indice_de_ultimo_de_cfn(int *cfn)
{
   int i;

   for(i=0;
       (cfn[i]!=MAP_SC_N_FIN)&&(i<MAP_SC_MAXIMA_CANTIDAD_DE_ELEMENTOS);i++);
   if(i==0) return 0;
   else     return i-1;
}

/* Busca nivel */
int MAP_S_busca_nivel_en_configuracion(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  int indice)
{
   int i,i_ultimo,n1,n2,aux,escala;

   if(ep->cfn==NULL) return 1;// nivel 1
   i_ultimo=MAP_S_obtiene_el_indice_de_ultimo_de_cfn(ep->cfn);
   n1=ep->cfn[0];// cantidad de datos horizontales de la configuraci¢n
   n2=ep->primer_uno*2;// cantidad de datos horizontales a comparar
   if(n1<=n2){
    escala=n2/n1;
    aux=(indice>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)/escala;
    aux=n1-aux-1;
    i=aux|((indice&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO)*n1);
    if((i+1)>i_ultimo) return 1;
    return ep->cfn[i+1];
   }
   else{
    escala=n1/n2;
    aux=(indice>>MAP_CONSTANTE_DE_DESPLAZAMIENTO);
    aux*=escala;
    aux=n1-aux-1;
    i=aux|((indice&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO)*n1);  
    if((i+1)>i_ultimo) return 1;
    return ep->cfn[i+1];
   }

   return 0;
}

/* Busca la ubicaci¢n del dato */
int MAP_S_busca_ubicacion_de_dato(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           MAP_S_FORMATO_DE_OPERACION *msfo,// formato de operaci¢n
           unsigned int dir,                // direcci¢n del formato
           int tam,                         // tama§o de dato
           unsigned int dto_aux,            // dato
           unsigned int *dir_aux)           // direcci¢n a buscar
{
   int i,j1,j2,j3,q,j3_aux;
   int tam_dato_bit,tam_op_bit;
   int primer_uno_bit;
   int n;

   primer_uno_bit=ep->primer_uno*CANTIDAD_DE_BITS_MAP;
   tam_dato_bit=tam*primer_uno_bit;
   tam_op_bit=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   q=0;
   // Recorre todo el formato de operaci¢n, en busca de una ubicaci¢n.
   // El recorrido est† dise§ado para optimizar el espacio de memoria en el
   //formato de operaci¢n
   for(j1=CANTIDAD_DE_BITS_MAP-1;j1>=0;j1--){
    // movimiento vertical
    for(j2=0;j2<primer_uno_bit;j2+=CANTIDAD_DE_BITS_MAP){
     // primer movimiento horizontal
     for(j3=0;j3<tam_op_bit;j3+=tam_dato_bit){
      // segundo movimiento horizontal
      i=j3|j2|j1|dir;
      j3_aux=(j3/ep->tam_dato)&(~(primer_uno_bit-1));
      n=MAP_S_busca_nivel_en_configuracion(ep,j3_aux|j2|j1);
      if(n!=ep->nivel) continue;
      q=MAP_S_compara_formato_de_dato_con_la_pila(msfo,dto_aux,i);
      if(q) break;
     }
     if(q) break;
    }
    if(q) break;
   }
   if(j1<0) return 1;// no se encontr¢ una ubicaci¢n
   *dir_aux=i;

   return 0;
}

/* Busca la ubicaci¢n de la mantisa y el exponente, para punto flotante */
int MAP_S_busca_ubicacion_de_mantisa_y_exponente(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           MAP_S_FORMATO_DE_OPERACION *msfo,// formato de operaci¢n
           unsigned int dir,                // direcci¢n del formato
           // mantisa
           int tam,                         // tama§o de dato
           unsigned int dto_aux,            // dato
           unsigned int *dir_aux,           // direcci¢n a buscar
           // exponente
           int tam_e,                       // tama§o de dato
           unsigned int dto_aux_e,          // dato
           unsigned int *dir_aux_e)         // direcci¢n a buscar
{
   int i,i2, j1,j2,j3, q,q1, j3_aux;
   int tam_dato_bit,tam_dato_exp_bit,tam_op_bit,tam_op_mitad_bit;
   int primer_uno_bit;
   int n;

   primer_uno_bit=ep->primer_uno*CANTIDAD_DE_BITS_MAP;
   tam_dato_bit=tam*primer_uno_bit;
   tam_dato_exp_bit=tam_e*primer_uno_bit;
   tam_op_bit=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   tam_op_mitad_bit=tam_op_bit>>1;
   q=0;
   // Recorre todo el formato de operaci¢n, en busca de una ubicaci¢n.
   // El recorrido est† dise§ado para optimizar el espacio de memoria en el
   //formato de operaci¢n
   for(j1=CANTIDAD_DE_BITS_MAP-1;j1>=0;j1--){
    // movimiento vertical
    for(j2=0;j2<primer_uno_bit;j2+=CANTIDAD_DE_BITS_MAP){
     // primer movimiento horizontal
     
     // mantisa
     q1=0;
     for(j3=tam_op_mitad_bit;j3<tam_op_bit;j3+=tam_dato_bit){
      // segundo movimiento horizontal
      i=j3|j2|j1|dir;
      j3_aux=(j3/ep->tam_dato)&(~(primer_uno_bit-1));
      n=MAP_S_busca_nivel_en_configuracion(ep,j3_aux|j2|j1);
      if(n!=ep->nivel) continue;
      q1=MAP_S_compara_formato_de_dato_con_la_pila(msfo,dto_aux,i);
      if(q1) break;
     }
     // exponente
     if(q1){
      for(j3=0;j3<tam_op_mitad_bit;j3+=tam_dato_exp_bit){
       // segundo movimiento horizontal
       i2=j3|j2|j1|dir;
       j3_aux=(j3/ep->tam_dato)&(~(primer_uno_bit-1));
       n=MAP_S_busca_nivel_en_configuracion(ep,j3_aux|j2|j1);
       if(n!=ep->nivel) continue;
       q=MAP_S_compara_formato_de_dato_con_la_pila(msfo,dto_aux_e,i2);
       if(q) break;
      }
     }
     if(q) break;
    }
    if(q) break;
   }
   if(j1<0) return 1;// no se encontr¢ una ubicaci¢n
   *dir_aux=i;
   *dir_aux_e=i2;

   return 0;
}

/**/
int MAP_S_busca_define_var_ad_fijo(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  MAP_S_FORMATO_DE_OPERACION *msfo,
                  MAP_S_DATO *d,        // variable a definir
                  int tam,              // tama§o en bits de la variable
                  int coma,             // posici¢n de la coma
                  unsigned int dto_aux, // dato
                  unsigned int dir_bit) // direcci¢n inicial por bit
{
   unsigned int dir_aux;

   if(MAP_S_busca_ubicacion_de_dato(
             ep,msfo,dir_bit,tam,dto_aux,&dir_aux)) return 0;// no tiene lugar
    
   if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
   MAP_configura_dato_b(&(msfo->ant->fd),dto_aux,dir_aux,coma);
   msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
   msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
   msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
   d->d=&(msfo->ant->fd);
   d->rr=MAP_S_PUNTO_FIJO;

   return 1;// variable definida
}

/**/
int MAP_S_busca_define_var_ad_flot(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  MAP_S_FORMATO_DE_OPERACION *msfo,
                  MAP_S_DATO *d,          // variable a definir
                  int tam_m,              // tama§o en bits de la mantisa
                  unsigned int dto_aux_m, // dato mantisa
                  int tam_e,              // tama§o en bits del exponente
                  unsigned int dto_aux_e, // dato exponente
                  unsigned int dir_bit)   // direcci¢n inicial por bit
{
   unsigned int dir_aux_m,dir_aux_e;

   if(MAP_S_busca_ubicacion_de_mantisa_y_exponente(
             ep,msfo,dir_bit,tam_m,dto_aux_m,&dir_aux_m,
             tam_e,dto_aux_e,&dir_aux_e)) return 0;// no tiene lugar
   // mantisa
   if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
   MAP_configura_dato_b(&(msfo->ant->fd),dto_aux_m,dir_aux_m,0);
   msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
   msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
   msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
   d->mantisa=&(msfo->ant->fd);
   // exponente
   if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
   MAP_configura_dato_b(&(msfo->ant->fd),dto_aux_e,dir_aux_e,0);
   msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
   msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
   msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
   d->exponente=&(msfo->ant->fd);
   d->rr=MAP_S_PUNTO_FLOTANTE;

   return 1;// variable definida
}

/**/
int MAP_S_busca_define_var_ad_flot_b(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  MAP_S_FORMATO_DE_OPERACION *msfo,
                  MAP_S_DATO *d,          // variable a definir
                  int tam_m,              // tama§o en bits de la mantisa
                  unsigned int dto_aux_m, // dato mantisa
                  int tam_e,              // tama§o en bits del exponente
                  unsigned int dto_aux_e, // dato exponente
                  unsigned int dir_bit)   // direcci¢n inicial por bit
{
   unsigned int dir_aux_m,dir_aux_e;
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *ant;

   if(MAP_S_busca_ubicacion_de_dato(
             ep,msfo,dir_bit,tam_m,dto_aux_m,&dir_aux_m)) return 0;// no tiene lugar
   ant=msfo->ant;
   //mantisa
   if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
   MAP_configura_dato_b(&(msfo->ant->fd),dto_aux_m,dir_aux_m,0);
   msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
   msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
   msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
   d->mantisa=&(msfo->ant->fd);

   if(MAP_S_busca_ubicacion_de_dato(
             ep,msfo,dir_bit,tam_e,dto_aux_e,&dir_aux_e)){
    msfo->cont_bits_datos_asignables+=msfo->ant->fd.tam;
    d->mantisa=NULL;
    free(msfo->ant);
    msfo->ant=ant;
    return 0;// no tiene lugar
   }
   // exponente
   if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
   MAP_configura_dato_b(&(msfo->ant->fd),dto_aux_e,dir_aux_e,0);
   msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
   msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
   msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
   d->exponente=&(msfo->ant->fd);
   d->rr=MAP_S_PUNTO_FLOTANTE;

   return 1;// variable definida
}

/**/
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_busca_elemento_de_procesamiento_principal(
                                        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *aux;

   aux=ep;
   while(aux->ep_sup!=NULL){
    aux=aux->ep_sup;
   }

   return aux;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Definici¢n de variables en punto fijo, la agrega al elemento de
 procesamiento ya definido.
  Hace una b£zqueda de ubicaci¢n, del primero al £ltimo, de los formatos
 de operaci¢n

ad: adicional
*/
int MAP_S_define_var_ad_fijo(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam,      // tama§o en bits de la variable
                  int coma,     // posici¢n de la coma
                  int tipo)     // tipo de dato
{
   int i,aux;
   int tam2;
   unsigned int dir_bit,dto_aux;
   int cantidad_de_formatos_de_operacion;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_principal;// puntero del elemento de procesamiento

   ep=&(dv->ep);

   d->rr=0;
   d->d=NULL;
   d->s=NULL;
   d->desborde=NULL;
   //d->s_mantisa=NULL;
   d->exponente=NULL;
   d->mantisa=NULL;
   d->f_error=NULL;
   d->ep=ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   if(ep->msfo==NULL) return 1;
   tam2=MAP_S_calcula_valor_minimo_potencia_de_dos(tam);
   if(tam2>ep->tam_dato) return 2;
   d->a_i_sel=calloc(ep->nivel,sizeof(int));
   for(i=0;i<ep->nivel;i++) d->a_i_sel[i]=0;

   dto_aux=(tam2-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   aux=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   cantidad_de_formatos_de_operacion=ep->tam_elemento_de_procesamiento>>
                                     ep->desp_tam_operacion;
   if(cantidad_de_formatos_de_operacion>ep_principal->n_msfo) return 3;
   for(i=0;i<cantidad_de_formatos_de_operacion;i++){
    dir_bit=aux*i;
    if(MAP_S_busca_define_var_ad_fijo(ep,
              &(ep_principal->msfo[i]),d,tam2,coma,dto_aux,dir_bit)) break;
   }
   if(i>=cantidad_de_formatos_de_operacion) return 4;
   d->d->tipo=tipo;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Definici¢n de variables en coma flotante, la agrega al elemento de
 procesamiento ya definido.
  Hace una b£zqueda de ubicaci¢n, del primero al £ltimo, de los formatos
 de operaci¢n

ad: adicional
*/
int MAP_S_define_var_ad_flot(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam_m,    // tama§o en bits de la mantisa
                  int tam_e)    // tama§o en bits del exponente
{
   int i,aux;
   int tam2_m,tam2_e;
   unsigned int dir_bit,dto_aux_m,dto_aux_e;
   int cantidad_de_formatos_de_operacion;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_principal;// puntero del elemento de procesamiento

   ep=&(dv->ep);

   d->rr=0;
   d->d=NULL;
   d->s=NULL;
   d->desborde=NULL;

   d->exponente=NULL;
   d->mantisa=NULL;
   d->f_error=NULL;
   d->ep=ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   if(ep->msfo==NULL) return 1;
   tam2_m=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_m);
   if(tam2_m>ep->tam_dato) return 2;
   tam2_e=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_e);
   if(tam2_e>(ep->tam_dato>>1)) return 2;
   d->a_i_sel=calloc(ep->nivel,sizeof(int));
   for(i=0;i<ep->nivel;i++) d->a_i_sel[i]=0;

   dto_aux_m=(tam2_m-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   dto_aux_e=(tam2_e-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   aux=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   cantidad_de_formatos_de_operacion=ep->tam_elemento_de_procesamiento>>
                                     ep->desp_tam_operacion;
   if(cantidad_de_formatos_de_operacion>ep_principal->n_msfo) return 3;
   for(i=0;i<cantidad_de_formatos_de_operacion;i++){
    dir_bit=aux*i;
    if(MAP_S_busca_define_var_ad_flot(ep,
     &(ep_principal->msfo[i]),d,tam2_m,dto_aux_m,tam2_e,dto_aux_e,dir_bit)) break;
   }
   if(i>=cantidad_de_formatos_de_operacion){
    for(i=0;i<cantidad_de_formatos_de_operacion;i++){
     dir_bit=aux*i;
     if(MAP_S_busca_define_var_ad_flot_b(ep,
      &(ep_principal->msfo[i]),d,tam2_m,dto_aux_m,tam2_e,dto_aux_e,dir_bit)) break;
    }
   }
   if(i>=cantidad_de_formatos_de_operacion) return 4;
   //d->d->tipo=tipo;
   
   return 0;
}

/* Quita y elimina un elemento, del primero al £ltimo */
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

/* Busca m†ximo tama§o de dato en la pila */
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

/* Devuelve 1 si la pila no est† vac°a */
int MAP_S_pila_no_vacia(struct MAP_PILA_DE_S_DATO *pila)
{
   if(pila->sig!=NULL) return 1;// pila no vac°a
   else                return 0;
}

/* Devuelve 1 si el formato de operaci¢n no est† lleno */
int MAP_S_formato_de_operacion_no_lleno(
           MAP_S_FORMATO_DE_OPERACION *msfo, int n)
{
   if(msfo->cont_bits_datos_asignables>=n) return 1;// no lleno
   else                                    return 0;
}

/* Obtiene el °ndice del £ltimo elemento */
int MAP_S_obtiene_el_indice_de_ultimo(unsigned int *cfo)
{
   int i;

   for(i=0;(cfo[i]!=MAP_SC_FIN)&&(i<MAP_SC_MAXIMA_CANTIDAD_DE_ELEMENTOS);i++);
   if(i==0) return 0;
   else     return i-1;
}

/* Seg£n el °ndice, determina la clase de operaci¢n */
int MAP_S_obtiene_clase_de_operacion(
                    unsigned int *cfo,// Arreglo de clases de operaciones
                    unsigned int masc,// M†scara de bits, para la repetici¢n
                    int i_ultimo,     // ÷ndice de £ltimo elemento
                    int indice)       // ÷ndice
{
   int i;
   unsigned int aux;

   if(cfo[0]==MAP_SC_FIN){// Conjunto vac°o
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
   aux->sig=NULL;// £ltimo elemento
   if(p_fo->ant==NULL) p_fo->sig=aux;// primer elemento
   else                p_fo->ant->sig=aux;
   aux->ant=p_fo->ant;
   p_fo->ant=aux;
  
   return 0;
}

/* Quita y elimina un elemento, del primero al £ltimo */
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

/* Inicializa punteros a datos auxiliares */
int MAP_S_inicializa_punteros_a_datos_auxiliares(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p)
{
   p->n_aux_izq=MAP_S_TAM_AUX;
   p->i_aux_izq=0;
   p->aux_izq=calloc(MAP_S_TAM_AUX,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux_izq==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   p->n_aux_der=MAP_S_TAM_AUX;
   p->i_aux_der=0;
   p->aux_der=calloc(MAP_S_TAM_AUX,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux_der==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   p->n_aux_td=MAP_S_TAM_AUX;
   p->i_aux_td=0;
   p->aux_td=calloc(MAP_S_TAM_AUX,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux_td==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   p->n_aux_tv=MAP_S_TAM_AUX;
   p->i_aux_tv=0;
   p->aux_tv=calloc(MAP_S_TAM_AUX,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux_tv==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   return 0;
}

/* carga un puntero, de auxiliares de tama§o normal a la izquierda */
int MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd)
{
   int i;

   i=p->i_aux_izq;
   if(i>=p->n_aux_izq) return 1;// desborde
   p->aux_izq[i]=fd;
   (p->i_aux_izq)++;

   return 0;
}

/* carga un puntero, de auxiliares de tama§o normal a la derecha */
int MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd)
{
   int i;

   i=p->i_aux_der;
   if(i>=p->n_aux_der) return 1;// desborde
   p->aux_der[i]=fd;
   (p->i_aux_der)++;

   return 0;
}

/* carga un puntero, de auxiliares de tama§o doble */
int MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd)
{
   int i;

   i=p->i_aux_td;
   if(i>=p->n_aux_td) return 1;// desborde
   p->aux_td[i]=fd;
   (p->i_aux_td)++;

   return 0;
}

/* carga un puntero, de auxiliares de tama§o variable */
int MAP_S_carga_puntero_a_datos_auxiliares_tam_variable(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd)
{
   int i;

   i=p->i_aux_tv;
   if(i>=p->n_aux_tv) return 1;// desborde
   p->aux_tv[i]=fd;
   (p->i_aux_tv)++;

   return 0;
}


/* Carga un elemento en la pila, al cual lo inicializa y le ingresa los datos
*/
int MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p_fo,// pila a cargar
           unsigned int cl_op,// clase de operaci¢n a crear
           MAP_S_DEFINE_VARIABLE *dv,// puntero para la definici¢n de variables
           int indice,// °ndice del formato de operaci¢n
           int *cfn)// configura los niveles de asignaci¢n
{
   unsigned int dir,       // para ubicaci¢n especial
                dir_x2,    // para 'x2'
                dir_ultimo,// para ubicaci¢n especial inversa
                dir_mitad; // para datos de tama§o normal
   // Direcciones para los datos
   unsigned int dir_bit,
                dir_bit_x2,
                dir_bit_ultimo,
                dir_bit_mitad,
                dir_bit_mitad_ultimo;
                
   unsigned int dir_bit_desbordamiento;
   unsigned int dto,dto_doble;
   unsigned int ultimo_uno;
   int j,i;
   MAP_S_FORMATO_DE_OPERACION *msfo;
   unsigned int dir_aux,dto_aux,dir_aux_e,dto_aux_e;
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;
   struct MAP_PILA_DE_S_DATO *pila;// datos a ordenar
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del elemento de procesamiento

   ep=&(dv->ep);
   pila=&(dv->psd);

   dir=ep->tam_operacion*indice;// direcci¢n en celdas
   dir_bit=dir*CANTIDAD_DE_BITS_MAP;
   dir_x2=(ep->primer_uno)>>1;
   dir_bit_x2=(dir_x2|dir)*CANTIDAD_DE_BITS_MAP;// para 'x2'
   dir_ultimo=(ep->primer_uno)-1;
   dir_bit_ultimo=(dir_ultimo|dir)*CANTIDAD_DE_BITS_MAP;
   
   dir_mitad=(ep->tam_operacion)>>1;
   dir_bit_mitad=(dir_mitad|dir)*CANTIDAD_DE_BITS_MAP;
   dir_bit_mitad_ultimo=(dir_mitad|dir_ultimo|dir)*CANTIDAD_DE_BITS_MAP;
   dto=ep->dto;
   ultimo_uno=MAPU_ultimo_uno_de_dato(dto);
   dto_doble=dto|(ultimo_uno<<1);
   
   if(MAP_S_carga_pila_de_formato_de_operacion(p_fo))
      return MAP_S_ERROR_SIN_MEMORIA;
   msfo=&(p_fo->ant->msfo);
      
   msfo->clases_de_op=cl_op;
   msfo->cont_bits_datos_asignables=ep->n_bits_datos_asignables;
   msfo->n_datos=0;
   msfo->ant=NULL;
   msfo->sig=NULL;
   MAP_S_inicializa_punteros_a_datos_auxiliares(&(msfo->p_ue));
   MAP_S_inicializa_punteros_a_datos_auxiliares(&(msfo->p_ui));
   MAP_S_inicializa_punteros_a_datos_auxiliares(&(msfo->p_un));

   MAP_S_inicializa_pila_de_formato_de_dato(msfo);

   if(cl_op==MAP_SC_TODO){// Se pueden realizar todas las operaciones
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ * ≥ x8≥ * ≥ x8≥ * ≥   ≥ * ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    //    MAP_configura_dato_b(fd,dto,dir_bit,coma);
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_x2|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_un),&(msfo->ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // x7
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // derecha
    // x6der a
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // x6izq b
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // para la multiplicaci¢n       
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|5,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    
   }
   else if(cl_op==MAP_SC_DIVI){
   //   ORDEN DE DATOS PARA LA DIVISI‡N
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥  b≥ x3≥  b≥ x3≥  a≥ x3≥  a≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x4≥   ≥ x4≥   ≥ x4≥   ≥ x4≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x5≥   ≥ x5≥   ≥ x5≥   ≥ x5≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // b y a: (es 'x6' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_x2|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_un),&(msfo->ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // derecha
    // x6der a
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // x6izq b
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // para la multiplicaci¢n       
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_MULT){
   //   ORDEN DE DATOS PARA LA MULTIPLICACI‡N
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥  b≥ x3≥  b≥ x3≥  a≥ x3≥  a≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ y4≥   ≥ y4≥   ≥   ≥   ≥   ≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ y5≥   ≥ y5≥   ≥   ≥   ≥   ≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ y6≥   ≥ y6≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // b y a: (es 'x6' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_x2|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_un),&(msfo->ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // derecha
    // x6der a
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // x6izq b
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // para la multiplicaci¢n       
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|5,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_RAIZ){
   //   ORDEN DE DATOS PARA LA RA÷Z CUADRADA
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ * ≥  a≥ * ≥  a≥ * ≥   ≥ * ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // a: (es 'x8' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_x2|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_un),&(msfo->ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // x7
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // para la multiplicaci¢n       
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|5,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_SUMA){
   //   ORDEN DE DATOS PARA LA SUMA DE 2 AUXILIARES
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x3≥   ≥ x3≥   ≥ x3≥   ≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x4≥   ≥ x4≥   ≥ x4≥   ≥ x4≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x5≥   ≥ x5≥   ≥ x5≥   ≥ x5≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // x2: (es 's' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_SIZQ){
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_SDER){
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_OPBI){
   //   ORDEN DE DATOS PARA LAS OPERACIONES BINARIAS
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x3≥   ≥ x3≥   ≥ x3≥   ≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x4≥   ≥ x4≥   ≥ x4≥   ≥ x4≥ 4
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // x2: (es 's' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
   
   }
   else if(cl_op==MAP_SC_BDER){
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_BIZQ){
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_OPUN){
   //   ORDEN DE DATOS PARA LAS OPERACIONES UNARIAS
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x3≥   ≥ x3≥   ≥ x3≥   ≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // x2: (es 's' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_UDER){
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_UIZQ){
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(cl_op==MAP_SC_MUEV){
   //   ORDEN DE DATOS PARA EL MOVIMIENTO DE DATOS
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // x2: (es 's' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else{// por defecto
    msfo->clases_de_op=MAP_SC_MUEV;
   //   ORDEN DE DATOS PARA EL MOVIMIENTO DE DATOS
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // x2: (es 's' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }

   if(cl_op&MAP_SC_EFLO_){
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥ e ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // e: auxiliar para contener el exponente, para variables en punto
   // flotante. Tiene la mitad de tama§o que las variables.
    // e
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto&(dto>>1),dir_bit_mitad|6,0);
    msfo->cont_bits_datos_asignables-=(msfo->ant->fd.tam>>1);
    MAP_S_carga_puntero_a_datos_auxiliares_tam_variable(
           &(msfo->p_ue),&(msfo->ant->fd));
   }

   if(cl_op&MAP_SC_EDES_){
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ d ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // d: auxiliar para contener el desbordamiento. Tiene un bit.
    // d
    dir_bit_desbordamiento=
          (((ep->tam_dato-1)*ep->primer_uno)|dir_mitad|dir)*CANTIDAD_DE_BITS_MAP;
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),0,dir_bit_desbordamiento|6,0);
    msfo->cont_bits_datos_asignables-=1;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_variable(
           &(msfo->p_ue),&(msfo->ant->fd));
   }

   // Configura todos los datos como modificables y auxiliares
   sig=msfo->sig;
   while(sig!=NULL){
    sig->fd.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;
    sig=sig->sig;
   }

   if(MAP_S_pila_no_vacia(pila)==0) return 0;// pila vac°a
   
   do{
    pila->sig->d->rr=0;
    pila->sig->d->d=NULL;
    pila->sig->d->s=NULL;
    pila->sig->d->desborde=NULL;
    //pila->sig->d->s_mantisa=NULL;
    pila->sig->d->exponente=NULL;
    pila->sig->d->mantisa=NULL;
    pila->sig->d->f_error=NULL;
    pila->sig->d->ep=ep;
    pila->sig->d->a_i_sel=calloc(ep->nivel,sizeof(int));
    if((pila->sig->rr)&MAP_S_PUNTO_FIJO){
    
     dto_aux=((pila->sig->tam)-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
     if(MAP_S_busca_ubicacion_de_dato(ep,
      msfo,dir_bit,pila->sig->tam,dto_aux,&dir_aux)) break;
     if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
     MAP_configura_dato_b(&(msfo->ant->fd),dto_aux,dir_aux,pila->sig->coma);
     msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
     msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
     msfo->ant->fd.tipo=pila->sig->tipo;
     msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
     pila->sig->d->d=&(msfo->ant->fd);
     pila->sig->d->rr|=MAP_S_PUNTO_FIJO;
    }
    if((pila->sig->rr)&MAP_S_PUNTO_FLOTANTE){
     ////////////////////////////////
     dto_aux=((pila->sig->tam)-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
     dto_aux_e=((pila->sig->tam_e)-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
     if(MAP_S_busca_ubicacion_de_mantisa_y_exponente(ep,msfo,dir_bit,
               pila->sig->tam,dto_aux,&dir_aux,
               pila->sig->tam_e,dto_aux_e,&dir_aux_e)==0){ // no tiene lugar
      // mantisa
      if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
      MAP_configura_dato_b(&(msfo->ant->fd),dto_aux,dir_aux,0);
      msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
      msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
      msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
      pila->sig->d->mantisa=&(msfo->ant->fd);
      pila->sig->d->rr=MAP_S_PUNTO_FLOTANTE;
      // exponente
      if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
      MAP_configura_dato_b(&(msfo->ant->fd),dto_aux_e,dir_aux_e,0);
      msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
      msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
      msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
      pila->sig->d->exponente=&(msfo->ant->fd);
      pila->sig->d->rr=MAP_S_PUNTO_FLOTANTE;
     }
     else{
      if(MAP_S_busca_ubicacion_de_dato(
                ep,msfo,dir_bit,pila->sig->tam,dto_aux,&dir_aux)) return 0;// no tiene lugar
      if(MAP_S_busca_ubicacion_de_dato(
                ep,msfo,dir_bit,pila->sig->tam_e,dto_aux_e,&dir_aux_e)) return 0;// no tiene lugar
      //mantisa
      if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
      MAP_configura_dato_b(&(msfo->ant->fd),dto_aux,dir_aux,0);
      msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
      msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
      msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
      pila->sig->d->mantisa=&(msfo->ant->fd);
      pila->sig->d->rr=MAP_S_PUNTO_FLOTANTE;
      // exponente
      if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
      MAP_configura_dato_b(&(msfo->ant->fd),dto_aux_e,dir_aux_e,0);
      msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
      msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
      msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
      pila->sig->d->exponente=&(msfo->ant->fd);
      pila->sig->d->rr=MAP_S_PUNTO_FLOTANTE;
     }
     ///////////////////////////////////////////
    }

    MAP_S_quita_un_elemento_de_la_pila_de_s_dato(pila);
   }while(MAP_S_pila_no_vacia(pila));

   return 0;
}


/* Separaci¢n de celdas de los datos datos */
#define MAP_S_SEPARACION_MINIMA 2
/* N£mero de datos no asignables por cada formato de operaci¢n */
#define MAP_S_NUMERO_DE_DATOS_NO_ASIGNABLES 5

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 F°n de la definici¢n de variables

 PROCESO:
 - Determina el tama§o del formato de operaci¢n, a partir de la variable
 de mayor tama§o.
 - Ordena las variables definidas, en el patr¢n de formatos de operaci¢n
*/
int MAP_S_fin_define_var(MAP_S_DEFINE_VARIABLE *dv,
                         int separacion1,// n£mero de celdas de separaci¢n entre cada bit
                                        //de todos los datos (primer_uno), generalmente '2'
                         unsigned int *cfo1,// configura el arreglo de formato de operaci¢n
                         int *cfn1)// configura los niveles de asignaci¢n
{
   int i,j,tam_max;
   unsigned int dto,dto_aux;
   unsigned int cl_op,masc;
   int i_ultimo;//°ndice de £ltimo elemento de configuraci¢n
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION p_fo,*sig;
   int n_msfo;
   int separacion;
   struct MAP_PILA_DE_S_DATO *pila;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del elemento de procesamiento
   unsigned int *cfo;
   // Sucesi¢n generada: TODO, MUEV, MUEV, MUEV, MUEV, ...
   unsigned int cfo_def[]={
                           MAP_SC_REPITE_ULTIMO,// mÇtodo de repetici¢n
                           MAP_SC_TODO,
                           MAP_SC_MUEV,
                           MAP_SC_FIN// Fin del arreglo
                          };
   int *cfn;
   int cfn_def[]={
                  4,// cantidad de datos por linea
                  0,0,0,0,
                  0,0,0,0,
                  0,0,0,0,
                  3,3,3,3,
                  2,2,2,2,
                  1,1,1,1,
                  1,1,1,1,
                  1,1,1,1,
                  MAP_SC_N_FIN// Fin del arreglo bidimensional
                 };

   ep=&(dv->ep);
   pila=&(dv->psd);
   if(cfo1==NULL) cfo=cfo_def;
   else           cfo=cfo1;
   if(cfn1==NULL) cfn=cfn_def;
   else           cfn=cfn1;
   tam_max=MAP_S_busca_maximo_tam_de_dato_en_la_pila(pila);
   if(tam_max<4) return 0;
   MAP_S_inicializa_pila_de_formato_de_operacion(&p_fo);
   separacion=MAP_S_calcula_valor_minimo_potencia_de_dos(separacion1);
   if(separacion<MAP_S_SEPARACION_MINIMA) separacion=MAP_S_SEPARACION_MINIMA;

   dto=(tam_max-1)*separacion*CANTIDAD_DE_BITS_MAP;// uniforme

   ep->tam_operacion=tam_max*separacion*2;// cantidad de celdas de la operaci¢n
   ep->desp_tam_operacion=indice_de_desplazamiento(ep->tam_operacion);
   ep->n_bits_datos_asignables=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   ep->tam_dato=tam_max;
   ep->dto=dto;
   ep->primer_uno=separacion;
   // Primer nivel
   ep->ep_sup=NULL;
   ep->nivel=1;
   ep->cfn=cfn;
   
   ep->sci=MAP_S_SCI_E;// por elemento de procesamiento
   ep->n_2=0;
   ep->m=0;
   ep->dc_sel=MAP_SEL_DC;// Selecciona todo el elemento de procesamiento
   ep->i_sel=0;
   ep->ep_a=NULL;
   ep->map=NULL;

   i_ultimo=MAP_S_obtiene_el_indice_de_ultimo(cfo);
   masc=MAP_S_calcula_valor_minimo_potencia_de_dos(i_ultimo)-1;
   i=0;
   while(MAP_S_pila_no_vacia(pila)){
    cl_op=MAP_S_obtiene_clase_de_operacion(cfo,masc,i_ultimo,i);
    MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           &p_fo,cl_op,dv,i,cfn);
    i++;
   }
   n_msfo=MAP_S_calcula_valor_minimo_potencia_de_dos(i);
   for(;i<n_msfo;i++){
    cl_op=MAP_S_obtiene_clase_de_operacion(cfo,masc,i_ultimo,i);
    MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           &p_fo,cl_op,dv,i,cfn);
   }
   ep->tam_elemento_de_procesamiento=ep->tam_operacion*n_msfo;
   ep->desp_tam_elemento_de_procesamiento=
        indice_de_desplazamiento(ep->tam_elemento_de_procesamiento);
   // m†scara 2
   ep->m2=(ep->tam_elemento_de_procesamiento-1)&(~(ep->tam_operacion-1));
   // Formato de dato para el movimiento
   dto_aux=ep->tam_elemento_de_procesamiento/separacion;
   dto_aux=(dto_aux-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   MAP_configura_dato_b(&(ep->fd_mov1),dto_aux,0,0);
   ep->fd_mov1.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;
   MAP_configura_dato_b(&(ep->fd_mov2),dto_aux,1,0);
   ep->fd_mov2.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;

   ep->msfo=calloc(n_msfo,sizeof(MAP_S_FORMATO_DE_OPERACION));
   if(ep->msfo==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   ep->n_msfo=n_msfo;

   sig=p_fo.sig;
   for(j=0;(j<n_msfo)&&(sig!=NULL);j++){
    ep->msfo[j]=sig->msfo;
    MAP_S_quita_un_elemento_de_la_pila_de_formato_de_operacion(&p_fo);
    sig=p_fo.sig;
   }

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Crea un elemento de procesamiento
 - El tama§o del elemento de procesamiento es fijo
 - Reemplaza a la funci¢n 'MAP_S_fin_define_var'
 - Crea un elemento en el primer nivel
*/
int MAP_S_crea_elemento_de_procesamiento(
           MAP_S_DEFINE_VARIABLE *dv,
           int numero_de_formatos_operacion,// cantidad de formatos de operaci¢n
           int tam_de_formatos_de_operacion,// tama§o de formatos de operaci¢n
           int separacion1,// n£mero de celdas de separaci¢n entre cada bit
                           //de todos los datos (primer_uno), generalmente '2'
           unsigned int *cfo1,// configura el arreglo de formato de operaci¢n
           int *cfn1)// configura la asignaci¢n de niveles
{
   int i,j,tam_dato;
   unsigned int dto,dto_aux;
   unsigned int cl_op,masc;
   int i_ultimo;//°ndice de £ltimo elemento de configuraci¢n
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION p_fo,*sig;
   int n_msfo;
   int separacion;
   struct MAP_PILA_DE_S_DATO *pila;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del elemento de procesamiento
   unsigned int *cfo;
   // Sucesi¢n generada: TODO, MUEV, MUEV, MUEV, MUEV, ...
   unsigned int cfo_def[]={
                           MAP_SC_REPITE_ULTIMO,// mÇtodo de repetici¢n
                           MAP_SC_TODO,
                           MAP_SC_MUEV,
                           MAP_SC_FIN// Fin del arreglo
                          };
   int *cfn;
   int cfn_def[]={
                  4,// cantidad de datos por linea
                  0,0,0,0,
                  0,0,0,0,
                  0,0,0,0,
                  3,3,3,3,
                  2,2,2,2,
                  1,1,1,1,
                  1,1,1,1,
                  1,1,1,1,
                  MAP_SC_N_FIN// Fin del arreglo bidimensional
                 };

   ep=&(dv->ep);
   pila=&(dv->psd);
   if(cfo1==NULL) cfo=cfo_def;
   else           cfo=cfo1;
   if(cfn1==NULL) cfn=cfn_def;
   else           cfn=cfn1;

   MAP_S_inicializa_pila_de_formato_de_operacion(&p_fo);
   separacion=MAP_S_calcula_valor_minimo_potencia_de_dos(separacion1);
   if(separacion<MAP_S_SEPARACION_MINIMA) separacion=MAP_S_SEPARACION_MINIMA;

   tam_dato=MAP_S_calcula_valor_minimo_potencia_de_dos(
                 tam_de_formatos_de_operacion);
   tam_dato>>=1;//dividido dos
   tam_dato/=separacion;
   if(tam_dato<4) return 0;
   dto=(tam_dato-1)*separacion*CANTIDAD_DE_BITS_MAP;// uniforme

   ep->tam_operacion=tam_dato*separacion*2;// cantidad de celdas de la operaci¢n
   ep->desp_tam_operacion=indice_de_desplazamiento(ep->tam_operacion);
   ep->n_bits_datos_asignables=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   ep->tam_dato=tam_dato;
   ep->dto=dto;
   ep->primer_uno=separacion;
   // Primer nivel
   ep->ep_sup=NULL;
   ep->nivel=1;
   ep->cfn=cfn;
   
   ep->sci=MAP_S_SCI_E;// por elemento de procesamiento
   ep->n_2=0;
   ep->m=0;
   ep->dc_sel=MAP_SEL_DC;// Selecciona todo el elemento de procesamiento
   ep->i_sel=0;
   ep->ep_a=NULL;
   ep->map=NULL;

   i_ultimo=MAP_S_obtiene_el_indice_de_ultimo(cfo);
   masc=MAP_S_calcula_valor_minimo_potencia_de_dos(i_ultimo)-1;
   n_msfo=MAP_S_calcula_valor_minimo_potencia_de_dos(
                 numero_de_formatos_operacion);

   ep->tam_elemento_de_procesamiento=ep->tam_operacion*n_msfo;
   ep->desp_tam_elemento_de_procesamiento=
        indice_de_desplazamiento(ep->tam_elemento_de_procesamiento);
   // calcula m†scara 2
   ep->m2=(ep->tam_elemento_de_procesamiento-1)&(~(ep->tam_operacion-1));
   // Formato de dato para el movimiento
   dto_aux=ep->tam_elemento_de_procesamiento/separacion;
   dto_aux=(dto_aux-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   MAP_configura_dato_b(&(ep->fd_mov1),dto_aux,0,0);
   ep->fd_mov1.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;
   MAP_configura_dato_b(&(ep->fd_mov2),dto_aux,1,0);
   ep->fd_mov2.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;

   ep->msfo=calloc(n_msfo,sizeof(MAP_S_FORMATO_DE_OPERACION));
   if(ep->msfo==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   ep->n_msfo=n_msfo;
   for(i=0;i<n_msfo;i++){
    cl_op=MAP_S_obtiene_clase_de_operacion(cfo,masc,i_ultimo,i);
    MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           &p_fo,cl_op,dv,i,cfn);
    ep->msfo[i]=p_fo.sig->msfo;
    MAP_S_quita_un_elemento_de_la_pila_de_formato_de_operacion(&p_fo);
   }

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Crea un arreglo de elementos de procesamiento, y lo ubica
en la memoria asociativa.
*/
int MAP_S_crea_arreglo_de_ep(MAP_S_DEFINE_VARIABLE *dv,int cantidad_de_ep)
{
   int tam_ep;// tama§o del elemento de procesamiento
   MAP *map;

   if(dv->ep.ep_a==NULL){
    tam_ep=dv->ep.tam_elemento_de_procesamiento;
   }
   else{
    tam_ep=calcula_palabra_dc_MAP(dv->ep.ep_a);
   }
   // Crea un bloque
   map=asignar_MAP(cantidad_de_ep,tam_ep);
   if(map==NULL) return MAP_S_ERROR_SIN_MEMORIA_ASOCIATIVA;
   dv->ep.map=map;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Libera la memoria asignada al elemento de procesamiento
*/
int MAP_S_libera_define_var(MAP_S_DEFINE_VARIABLE *dv)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;
   int i;

   ep=&(dv->ep);

   for(i=0;i<ep->n_msfo;i++){
    while(ep->msfo[i].sig!=NULL){
     MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato(&(ep->msfo[i]));
    }
    free(ep->msfo[i].p_ue.aux_der);
    free(ep->msfo[i].p_ue.aux_izq);
    free(ep->msfo[i].p_ue.aux_td);
    free(ep->msfo[i].p_ue.aux_tv);

    free(ep->msfo[i].p_ui.aux_der);
    free(ep->msfo[i].p_ui.aux_izq);
    free(ep->msfo[i].p_ui.aux_td);
    free(ep->msfo[i].p_ui.aux_tv);

    free(ep->msfo[i].p_un.aux_der);
    free(ep->msfo[i].p_un.aux_izq);
    free(ep->msfo[i].p_un.aux_td);
    free(ep->msfo[i].p_un.aux_tv);
   }
   free(ep->msfo);
   ep->msfo=NULL;
   ep->n_msfo=0;
   
   return 0;
}

/*******************************************************************
 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
 
 Nivel 1                ---------> nivel mayor
        
        Nivel 2
              
              Nivel 3   ---------> nivel menor
 
        SISTEMA MULTIDIMENSIONAL (POR NIVELES):
        --------------------------------------
  Cada nivel se representa por una estructura de elemento de
 procesamiento, y no hay l°mite en la cantidad de niveles.
  En el primer nivel se guardan todas las variables, de los
 diferentes niveles. Cada nivel posee un espacio de memoria, en el
 cual puede acumular variables. El espacio de memoria para cada
 nivel, se puede modificar.
  El primer nivel es el de mayor cantidad de celdas, y en los
 siguientes niveles va disminuyendo.

 DEFINICI‡N DE NIVELES:
 ---------------------
  Se tiene que definir el primer nivel, el cual sirve de base
 para el siguiente, de esa manera se forman todos los niveles.

 DEFINICI‡N DE VARIABLES POR NIVELES:
 -----------------------------------
  Se tiene que indicar el nivel y los datos de la variable.

 CONFIGURACI‡N DE NIVELES:
 ------------------------
  Consiste en seleccionar dos cosas:
 - Selecciona todo el nivel
 - Selecciona un elemento del nivel, y se tiene que indicar el
 °ndice del elemento.

 OPERACIONES CON VARIABLES:
 -------------------------
  No se puede seleccionar todo, en los niveles comprendidos entre el
 nivel en el que se realiza la operaci¢n, y el nivel menor, indicado
 por una variable.

 1- VARIABLES DE UN MISMO NIVEL, QUE SE PROCESAN EN EL MISMO NIVEL:
   No es necesaria la configuraci¢n de niveles.
   
 2- VARIABLES DE UN MISMO NIVEL, QUE SE PROCESAN EN UN NIVEL MAYOR:
   Se tiene que seleccionar un °ndice por cada nivel, hasta llegar al
  nivel de las variables.
   
 3- VARIABLES DE DISTINTOS NIVELES, QUE SE PROCESAN EN EL NIVEL
    MAYOR, INDICADO POR UNA VARIABLE:
   Se tiene que seleccionar un °ndice por cada nivel, desde el mayor
  hasta llegar al menor.
    
 4- VARIABLES DE DISTINTOS NIVELES, QUE SE PROCESAN EN UN NIVEL
    MAYOR, A LAS VARIABLES:
   Se tiene que seleccionar un °ndice por cada nivel, hasta llegar al
  menor nivel de las variables.

 ERRORES:
 -------
 - No se pueden definir dos niveles que descienden de un mismo nivel
 - No se puede definir un vivel que no descienda del £ltimo
 definido anteriormente.
 - Se puede generar un error si la configuraci¢n de clases de
 formatos de operaci¢n, no se repite con relaci¢n al menor nivel.
 - No se puede procesar una variable en un nivel inferior al que
 pertenece.

 VENTAJAS DE LA PROGRAMACI‡N MULTIDIMENSIONAL:
 --------------------------------------------
 - A mayor nivel, mayor es la cantidad de variables que se pueden
 definir
 - A menor nivel, mayor es la capacidad de procesamiento en
 paralelo
  Conbinando estas caracter°sticas se pueden crear programas de un
 buÇn rendimiento.
 

 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
********************************************************************/

/**/
int MAP_S_carga_variables(
           MAP_S_DEFINE_VARIABLE *dv,
           MAP_S_FORMATO_DE_OPERACION *msfo,
           int indice)
{
   int i;
   unsigned int dir_aux,dto_aux;
   unsigned int dir,dir_bit;
   struct MAP_PILA_DE_S_DATO *pila;// datos a ordenar
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del elemento de procesamiento

   ep=&(dv->ep);
   pila=&(dv->psd);

   dir=ep->tam_operacion*indice;// direcci¢n en celdas
   dir_bit=dir*CANTIDAD_DE_BITS_MAP;

   if(MAP_S_pila_no_vacia(pila)==0) return 0;// pila vac°a
   
   do{
    dto_aux=((pila->sig->tam)-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
    if(MAP_S_busca_ubicacion_de_dato(ep,
     msfo,dir_bit,pila->sig->tam,dto_aux,&dir_aux)) break;
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    pila->sig->d->rr=0;
    pila->sig->d->d=NULL;
    pila->sig->d->s=NULL;
    pila->sig->d->desborde=NULL;
    //pila->sig->d->s_mantisa=NULL;
    pila->sig->d->exponente=NULL;
    pila->sig->d->mantisa=NULL;
    pila->sig->d->f_error=NULL;
    pila->sig->d->ep=ep;
    pila->sig->d->a_i_sel=calloc(ep->nivel,sizeof(int));
    for(i=0;i<ep->nivel;i++) pila->sig->d->a_i_sel[i]=0;
    if((pila->sig->rr)&MAP_S_PUNTO_FIJO){
     MAP_configura_dato_b(&(msfo->ant->fd),dto_aux,dir_aux,pila->sig->coma);
     msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
     msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
     msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
     pila->sig->d->d=&(msfo->ant->fd);
     pila->sig->d->rr|=MAP_S_PUNTO_FIJO;
    }
    if((pila->sig->rr)&MAP_S_PUNTO_FLOTANTE){
     // --- NO DEFINIDO -------
    }

    MAP_S_quita_un_elemento_de_la_pila_de_s_dato(pila);
   }while(MAP_S_pila_no_vacia(pila));

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Crea un sub elemento de procesamiento
 - El tama§o del elemento de procesamiento es fijo
 - Reemplaza a la funci¢n 'MAP_S_fin_define_var'
 - Crea un elemento en otro nivel
*/
int MAP_S_crea_sub_elemento_de_procesamiento(
           MAP_S_DEFINE_VARIABLE *dv,
           MAP_S_DEFINE_VARIABLE *dv_sub,
           int numero_de_partes)// cantidad de elementos en que se divide
{
   int i,n_msfo;
   unsigned int m1,m2;
   unsigned int dto_aux;
   struct MAP_PILA_DE_S_DATO *pila;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_sub;// puntero del elemento de procesamiento
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;

   ep=&(dv->ep);
   ep_sub=&(dv_sub->ep);
   pila=&(dv->psd);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   dv_sub->ep=dv->ep;
   n_msfo=MAP_S_calcula_valor_minimo_potencia_de_dos(numero_de_partes);
   ep_sub->n_msfo=n_msfo;
   ep_sub->tam_elemento_de_procesamiento=
    ep->tam_elemento_de_procesamiento/n_msfo;
   ep_sub->desp_tam_elemento_de_procesamiento=
        indice_de_desplazamiento(ep_sub->tam_elemento_de_procesamiento);
   // Formato de dato para el movimiento
   dto_aux=ep_sub->tam_elemento_de_procesamiento/ep_sub->primer_uno;
   dto_aux=(dto_aux-1)*ep_sub->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   MAP_configura_dato_b(&(ep_sub->fd_mov1),dto_aux,0,0);
   ep_sub->fd_mov1.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;
   MAP_configura_dato_b(&(ep_sub->fd_mov2),dto_aux,1,0);
   ep_sub->fd_mov2.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;

   ep_sub->ep_sup=ep;
   ep_sub->nivel=ep->nivel+1;
   ep_sub->n_2=n_msfo;
   // Calcula m†scara
   m1=ep->tam_elemento_de_procesamiento-1;
   m2=ep_sub->tam_elemento_de_procesamiento-1;
   ep_sub->m=m1&(~m2);
   ep_sub->m2=m2&(~(ep_sub->tam_operacion-1));

   for(i=0;i<n_msfo;i++){
    MAP_S_carga_variables(dv_sub,ep_principal->msfo,i);
   }

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia el control del °ndice de la distribuci¢n compleja, para
  un elemento de procesamiento.
*/
int MAP_S_cambia_dc_ci(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           int control)// configuraci¢n de control de °ndice
                       // MAP_S_SCI_E //por elemento de procesamiento
                       // MAP_S_SCI_V //por variable
{
   ep->sci=control;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---

  niv: con selecci¢n de nivel
*/
int MAP_S_cambia_dc_ci_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// nivel inferior
           int nivel,// nivel en el que se realiza el cambio
           int control)// configuraci¢n de control de °ndice
                       // MAP_S_SCI_E //por elemento de procesamiento
                       // MAP_S_SCI_V //por variable
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   ep_aux=ep;
   if((nivel>ep_aux->nivel)||(nivel<1)) return 1;
   while(ep_aux!=NULL){
    if(ep_aux->nivel==nivel){
     ep_aux->sci=control;
     break;
    }
    ep_aux=ep_aux->ep_sup;
   }
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia la forma de selecci¢n y el °ndice de la distribuci¢n compleja,
  para un elemento de procesamiento.
*/
int MAP_S_cambia_dc_fsi(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int dc_sel,                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno
           int i_sel)                 // configuraci¢n de °ndice
{
   ep->dc_sel=dc_sel;
   ep->i_sel=i_sel;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO --- */
int MAP_S_cambia_dc_fsi_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int nivel,
           int dc_sel,                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno
           int i_sel)                 // configuraci¢n de °ndice
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   ep_aux=ep;
   if((nivel>ep_aux->nivel)||(nivel<1)) return 1;
   while(ep_aux!=NULL){
    if(ep_aux->nivel==nivel){
     ep->dc_sel=dc_sel;
     ep->i_sel=i_sel;
     break;
    }
    ep_aux=ep_aux->ep_sup;
   }
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia la forma de selecci¢n de la distribuci¢n compleja,
  para un elemento de procesamiento.
*/
int MAP_S_cambia_dc_fs(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int dc_sel)                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno
{
   ep->dc_sel=dc_sel;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO --- */
int MAP_S_cambia_dc_fs_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int nivel,
           int dc_sel)                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   ep_aux=ep;
   if((nivel>ep_aux->nivel)||(nivel<1)) return 1;
   while(ep_aux!=NULL){
    if(ep_aux->nivel==nivel){
     ep->dc_sel=dc_sel;
     break;
    }
    ep_aux=ep_aux->ep_sup;
   }
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia el °ndice de la distribuci¢n compleja,
  para un elemento de procesamiento.
*/
int MAP_S_cambia_dc_fi(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int i_sel)                 // configuraci¢n de °ndice
{
   ep->i_sel=i_sel;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO --- */
int MAP_S_cambia_dc_fi_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int nivel,
           int i_sel)                 // configuraci¢n de °ndice
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   ep_aux=ep;
   if((nivel>ep_aux->nivel)||(nivel<1)) return 1;
   while(ep_aux!=NULL){
    if(ep_aux->nivel==nivel){
     ep->i_sel=i_sel;
     break;
    }
    ep_aux=ep_aux->ep_sup;
   }
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia el °ndice de la distribuci¢n compleja,
  para una variable.
*/
int MAP_S_cambia_indice_de_variable(
                          int nivel,
                          MAP_S_DATO *d,// variable a configurar
                          int i_sel)    // configuraci¢n de °ndice
{
   int i;

   if(d->ep==NULL) return 1;
   if(nivel>d->ep->nivel) return 1;
   i=nivel-1;
   if(i<0) return 1;
   d->a_i_sel[i]=i_sel;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Busca el elemento de procesamiento que posee el mismo nivel
*/
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_busca_nivel(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_inf,// nivel inferior
           int nivel)// nivel
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   ep_aux=ep_inf;
   if((nivel>ep_aux->nivel)||(nivel<1)) return ep_inf;// error
   while(ep_aux!=NULL){
    if(ep_aux->nivel==nivel){
     return ep_aux;
    }
    ep_aux=ep_aux->ep_sup;
   }
   
   return ep_inf;// no se encontr¢ el nivel
}


/**************************************************/








#include "f_impov.c"


/* Cantidad de bits de las variables, o de las mantisas */
#define MAP_S_TDV       64
/* Cantidad de bits de los exponentes */
#define MAP_S_TDE       16

/* Posici¢n de la coma de las variables */
#define MAP_S_PCV       0
/* Separaci¢n, en celdas, de variables */
#define MAP_S_SEP       2

/* Tipo de dato */
#define MAP_S_T  MAP_COMPLEMENTO_A_DOS

#define NUMERO_DE_VARIABLES  33


/* FUNCI‡N QUE PRUEBA TODO EL SISTEMA

  Caracter°sticas:
 - El tama§o del formato de operaci¢n es fijo
 - El tama§o del elemento de procesamiento es fijo

  //////////////////////////////////////////////////////////////////////////
  //                 ORDEN GENERAL                                        //
  //////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////
  // Definici¢n en 'C'                                                    //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_DEFINE_VARIABLE dv;
  MAP_S_DATO a,b,v1;
  
  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Sirve para evitar errores en la utilizaci¢n  //
  //de variables.                                                         //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_inicializa(&dv);
  
  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Inicializa la definici¢n de variables        //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_comienzo_define_var(&dv);

  //////////////////////////////////////////////////////////////////////////
  // Definici¢n de variables                                              //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV);
  MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV);

  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Finaliza, o comienza la definici¢n de        //
  //variables                                                             //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_crea_elemento_de_procesamiento(
         &dv,2,MAP_S_TDV*MAP_S_SEP*2,MAP_S_SEP,NULL,NULL);

  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Crea un a arreglo de 10 elementos, en la     //
  //memoria asociativa                                                    //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_crea_arreglo_de_ep(&dv,10);

  //////////////////////////////////////////////////////////////////////////
  // Definici¢n adicional de variables                                    //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_define_var_ad_fijo(&dv,&v1,MAP_S_TDV,MAP_S_PCV);

  //////////////////////////////////////////////////////////////////////////
  // Devuelve la memoria retenida                                         //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_libera_define_var(&dv);
  
*/
int prueba_sistema_simplificado_02()
{
   int i;
   MAP_S_DEFINE_VARIABLE dv;

   MAP_S_DATO a,b;
   MAP_S_DATO v1,q;
   // Sucesi¢n generada: TODO, MUEV, TODO, MUEV, TODO, ...
   unsigned int cfo_ej[]={
                          MAP_SC_REPITE_TODO,// mÇtodo de repetici¢n
                          MAP_SC_TODO,
                          MAP_SC_MUEV,
                          MAP_SC_FIN// Fin del arreglo
                         };

   /* Tiene que ir al principio */
   MAP_S_inicializa(&dv);
   /* Comienzo */
   MAP_S_comienzo_define_var(&dv);
   /* Definici¢n de variables */
   MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&q,1,MAP_S_PCV,MAP_S_T);
   /* Termina la definici¢n de las variables */
   MAP_S_crea_elemento_de_procesamiento(
          &dv,8,MAP_S_TDV*MAP_S_SEP*2,MAP_S_SEP,cfo_ej,NULL);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   MAP_S_crea_arreglo_de_ep(&dv,10);

   imprime_orden_de_variables_escala(&dv);// Muestra todo
   /* Definici¢n adicional de variables */
   MAP_S_define_var_ad_fijo(&dv,&v1,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   /* Libera la memoria */
   MAP_S_libera_define_var(&dv);
   
   return 0;
}


/* FUNCI‡N QUE PRUEBA TODO EL SISTEMA

  Caracter°sticas:
 - El tama§o del formato de operaci¢n, lo define el tama§o de las variables
 - El tama§o del elemento de procesamiento, lo define la cantidad de
  variables

  //////////////////////////////////////////////////////////////////////////
  //                 ORDEN GENERAL                                        //
  //////////////////////////////////////////////////////////////////////////
  //////////////////////////////////////////////////////////////////////////
  // Definici¢n en 'C'                                                    //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_DEFINE_VARIABLE dv;
  MAP_S_DATO a,b,v1;
  
  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Sirve para evitar errores en la utilizaci¢n  //
  //de variables.                                                         //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_inicializa(&dv);
  
  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Inicializa la definici¢n de variables        //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_comienzo_define_var(&dv);

  //////////////////////////////////////////////////////////////////////////
  // Definici¢n de variables                                              //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV);
  MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV);

  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Finaliza la definici¢n de variables          //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_fin_define_var(&dv,MAP_S_SEP,NULL,NULL);

  //////////////////////////////////////////////////////////////////////////
  // Se define una s¢la vez. Crea un a arreglo de 10 elementos, en la     //
  //memoria asociativa                                                    //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_crea_arreglo_de_ep(&dv,10);

  //////////////////////////////////////////////////////////////////////////
  // Definici¢n adicional de variables                                    //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_define_var_ad_fijo(&dv,&v1,MAP_S_TDV,MAP_S_PCV);

  //////////////////////////////////////////////////////////////////////////
  // Devuelve la memoria retenida                                         //
  //////////////////////////////////////////////////////////////////////////
  MAP_S_libera_define_var(&dv);
  
*/
int prueba_sistema_simplificado_01()
{
   int i;
   MAP_S_DEFINE_VARIABLE dv;

   MAP_S_DATO a,b,c,*d;
   MAP_S_DATO v1,v2,v3,v4,q,q1,q2,q3,q4,q5;
   // Sucesi¢n generada: TODO, MUEV, TODO, MUEV, TODO, ...
   unsigned int cfo_ej[]={
                          MAP_SC_REPITE_TODO,// mÇtodo de repetici¢n
                          MAP_SC_TODO,
                          MAP_SC_MUEV,
                          MAP_SC_FIN// Fin del arreglo
                         };

   d=calloc(NUMERO_DE_VARIABLES,sizeof(MAP_S_DATO));

   /* Tiene que ir al principio */
   MAP_S_inicializa(&dv);
   /* Comienzo */
   MAP_S_comienzo_define_var(&dv);
   /* Definici¢n de variables */
   MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&c,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

   if(d!=NULL)
    for(i=0;i<NUMERO_DE_VARIABLES;i++)
     MAP_S_define_var_fijo(&dv,&(d[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);

   MAP_S_define_var_fijo(&dv,&q,1,MAP_S_PCV,MAP_S_T);
   /* Termina la definici¢n de las variables */
   MAP_S_fin_define_var(&dv,MAP_S_SEP,cfo_ej,NULL);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   MAP_S_crea_arreglo_de_ep(&dv,10);

   imprime_orden_de_variables_escala(&dv);// Muestra todo

   /* Definici¢n adicional de variables */
   MAP_S_define_var_ad_fijo(&dv,&v1,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&v2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&v3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo

   MAP_S_define_var_ad_fijo(&dv,&q1,128,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q2,256,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q3,512,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q4,64,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q5,512,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo

   /* Libera la memoria */
   MAP_S_libera_define_var(&dv);
   
   return 0;
}

int prueba_sistema_simplificado_aux()
{
   int i;
   MAP_S_DEFINE_VARIABLE dv,dv2;

   MAP_S_DATO a,b,c,*d,a2;
   MAP_S_DATO *v_aux;
   MAP_S_DATO v1,v2,v3,v4,q,q1,q2,q3,q4,q5;
   // Sucesi¢n generada: TODO, MUEV, TODO, MUEV, TODO, ...
   unsigned int cfo_ej[]={
                          MAP_SC_REPITE_TODO,// mÇtodo de repetici¢n
                          MAP_SC_TODO,
                          MAP_SC_MUEV,
                          MAP_SC_FIN// Fin del arreglo
                         };
   int cfn_def[]={
                  4,// cantidad de datos por linea
                  0,0,0,0,
                  0,0,0,0,
                  1,1,1,1,
                  1,1,1,1,
                  4,4,4,4,
                  3,3,3,3,
                  2,2,2,2,
                  1,1,1,1,
                  MAP_SC_N_FIN// Fin del arreglo bidimensional
                 };

   d=calloc(NUMERO_DE_VARIABLES,sizeof(MAP_S_DATO));

   /* Tiene que ir al principio */
   MAP_S_inicializa(&dv);
   MAP_S_inicializa(&dv2);
   /* Comienzo */
   MAP_S_comienzo_define_var(&dv);
   /* Definici¢n de variables */
   MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&c,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

/*
   if(d!=NULL)
    for(i=0;i<NUMERO_DE_VARIABLES;i++)
     MAP_S_define_var_fijo(&dv,&(d[i]),MAP_S_TDV,MAP_S_PCV,MAP_S_T);
*/
   MAP_S_define_var_fijo(&dv,&q,1,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&q1,1,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&q2,1,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&q3,1,MAP_S_PCV,MAP_S_T);
   MAP_S_define_var_fijo(&dv,&q4,1,MAP_S_PCV,MAP_S_T);
   /* Termina la definici¢n de las variables */
   MAP_S_crea_elemento_de_procesamiento(
          &dv,16,MAP_S_TDV*MAP_S_SEP*2,MAP_S_SEP,cfo_ej,cfn_def);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   MAP_S_crea_arreglo_de_ep(&dv,1);
   /* Crea sub elementos de procesamiento, para variables multidimensionales */
   MAP_S_crea_sub_elemento_de_procesamiento(&dv,&dv2,2);

   MAP_S_define_var_ad_fijo(&dv2,&a2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);


   //MAP_S_fin_define_var(&dv,MAP_S_SEP,cfo_ej,cfn_def);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   //MAP_S_crea_arreglo_de_ep(&dv,10);


   imprime_orden_de_variables_escala(&dv);// Muestra todo

   /* Definici¢n adicional de variables */
   MAP_S_define_var_ad_fijo(&dv,&v1,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&v2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&v3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
/*
   MAP_S_define_var_ad_fijo(&dv,&q1,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q3,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q4,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q5,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
*/
   /* Libera la memoria */
   MAP_S_libera_define_var(&dv);
   
   return 0;
}


int prueba_sistema_simplificado_flot()
{
   int i;
   MAP_S_DEFINE_VARIABLE dv,dv2;

   MAP_S_DATO a,b,c,a2;
   MAP_S_DATO *v_aux;
   MAP_S_DATO v1,v2,v3,v4,q,q1,q2,q3,q4,q5;
   // Sucesi¢n generada: TODO, MUEV, TODO, MUEV, TODO, ...
   unsigned int cfo_ej[]={
                          MAP_SC_REPITE_TODO,// mÇtodo de repetici¢n
                          MAP_SC_TODO,
                          MAP_SC_MUEV,
                          MAP_SC_FIN// Fin del arreglo
                         };
   int cfn_def[]={
                  4,// cantidad de datos por linea
                  2,2,2,2,
                  0,0,0,0,
                  1,1,2,2,
                  1,1,0,0,
                  4,4,4,4,
                  3,3,3,3,
                  1,1,1,1,
                  1,1,0,0,
                  MAP_SC_N_FIN// Fin del arreglo bidimensional
                 };

   /* Tiene que ir al principio */
   MAP_S_inicializa(&dv);
   MAP_S_inicializa(&dv2);
   /* Comienzo */
   MAP_S_comienzo_define_var(&dv);
   /* Definici¢n de variables */
//   MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
//   MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV,MAP_S_T);
   
   MAP_S_define_var_flot(&dv,&c,MAP_S_TDV,MAP_S_TDE);

//   MAP_S_define_var_fijo(&dv,&q,1,MAP_S_PCV,MAP_S_T);
   /* Termina la definici¢n de las variables */
   MAP_S_crea_elemento_de_procesamiento(
          &dv,16,MAP_S_TDV*MAP_S_SEP*2,MAP_S_SEP,cfo_ej,cfn_def);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   MAP_S_crea_arreglo_de_ep(&dv,1);
   /* Crea sub elementos de procesamiento, para variables multidimensionales */
   MAP_S_crea_sub_elemento_de_procesamiento(&dv,&dv2,2);

//   MAP_S_define_var_ad_fijo(&dv2,&a2,MAP_S_TDV,MAP_S_PCV,MAP_S_T);

   imprime_orden_de_variables_escala(&dv);// Muestra todo

   /* Definici¢n adicional de variables */
   MAP_S_define_var_ad_flot(&dv,&v1,MAP_S_TDV,MAP_S_TDE);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_flot(&dv,&v2,MAP_S_TDV,MAP_S_TDE);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_flot(&dv,&v3,MAP_S_TDV,MAP_S_TDE);
   imprime_orden_de_variables_escala(&dv);// Muestra todo

   /* Libera la memoria */
   MAP_S_libera_define_var(&dv);
   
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
   //prueba_pilas();
   //prueba_sistema_simplificado_01();
   //prueba_sistema_simplificado_02();
   
   //prueba_sistema_simplificado_aux();
   prueba_sistema_simplificado_flot();
   exit(0);
   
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


   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

