/*
  PRUEBA FUNCIONES DEL ARCHIVO "mapsfap.c"

  Autor: Diego Gerardo Larrosa
  Fecha: 08-02-2007
*/

#ifndef   __F_MV_H__
#define   __F_MV_H__

#include "map/map2.h"


/*€ € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € */
/*
     SISTEMA PARA MOSTRAR EL CONTENIDO DE LAS VARIABLES
     --------------------------------------------------

    Puede mostrar hasta 4 niveles, y todo el contenido, de una
  variable multidimensional.
    TambiÇn se pueden ejecutar operaciones, cambiar variables
  y n£meros.
    El valor de las variables se representa con 6 d°gitos,
  inclu°do el signo, y con colores, para representar un mayor
  rango.

  COLORES PARA REPRESENTAR DISTINTOS VALORES:
 - gris:     el n£mero por       1; rango de        -99.000  a         99.000
 - verde:    "    "     "     1000; rango de     -99999      a      99999
 - amarillo: "    "     "  1000000; rango de  -99999000      a  999990000
 - anaranjado: desborde del n£mero, no entra en el rango amarillo
 - rojo: desborde del n£mero, por falta de bits
 - color de fondo azul: el resultado no es igual al que obtuvo el micro
 - color de fondo gris: la variable de error no existe
 
    Todo se muestra en una matriz bidimensional. En las filas se
  imprimen las palabras, y en las columnas se imprime el arreglo
  multidimensional.

  FORMA DE REPRESENTAR EL ARREGLO MULTIDIMENSIONAL:
 - para cada nivel, y hasta el cuarto, se muestran dos columnas
 que indican el sector que se visualiza en la pantalla.
 - si los niveles son mas de cuatro, se representan los dos £ltimos
 y el primero. Entre ellos se ponen dos puntos, para indicar
 que hay m†s niveles.

  EJECUCI‡N DE OPERACIONES:
 - la lista de operaciones que se ejecutaron, se muestra debajo de
 todo. Se la puede recorrer con las teclas 'Inicio' y 'Fin'
 - la lista de operaciones que se pueden ejecutar, se muestra
 arriba. Los valores numÇricos se ingresan con el teclado numÇrico,
 las variables se pueden cambiar con 'q', 'w', 'e', 'a',
 's' y 'd'. Se la pude recorrer con la tecla 'Insert'.
 - Para ejecutar la operaci¢n seleccionada, se presiona 'Intro'.
 
  TECLADO:
 - 'Escape': salir.
 - cursor: recorrido de la matriz.
 - 'Retrocede P†gina' y 'Avanza P†gina': selecci¢n de operaci¢n.
 - 'Inicio' y 'Fin': ver lista de operaciones ejecutadas.
 - 'Insert': cambiar variable visualizada
 - 'Entrar': ejecutar una operaci¢n.
 - 'q', 'w', 'e', 'a', 's' y 'd': seleccionar las variables de
 una operaci¢n.
 - teclado numÇrico y el punto: selecci¢nar el valor que se le
 asigna a una operaci¢n.
 - 'c': activa o desactiva la detecci¢n de errores de las operaciones,
 comparadas con el micro
  
  PANTALLA:
 - matriz bidimensional, que representa una multidimensional.
 - °ndices horizontales y verticales de la matriz.
 - lista de operaciones a ejecutar.
 - lista de operaciones ejecutadas.
 - indicadores multidimensionales verticales, ubicados a la derecha
 de la matriz.
 - se pueden mostrar hasta 8 valores horizontales y verticales,
 de la matriz, al mismo tiempo.
 - Informaci¢n del bloque de memoria asociativa.
 - Porcentaje de presici¢n para realizar las operaciones, en comparaci¢n
 con el micro. Porcentaje auxiliar que compara dos digitos.

  EJEMPLO DE VISUALIZACI‡N: de 4 niveles

€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€
€   PROGRAMA PARA EJECUTAR OPERACIONES Y VISUALIZAR LAS VARIABLES                €
€   BLOQUE DE MEMORIA:  8 palabras de  16 celdas;                                €
€   DISTRIBUCI‡N COMPLEJA:  2, 2, 2                                              €
€   VARIABLES: a: 32.32 bits, b: 32.32, c: 32.32, d: 32.32                       €
€      Operaci¢n:  suma(d,a,a)                                                   €
€  7          MUESTRA VARIABLE:   a                              0             0 €
€ ⁄ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒøÕª Õª Õª Õª   €
€ ≥-19.125 -45.366  45.580 -58.222  57.451  11.236  -1.125 -15.266≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥                                                               ≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥ 14.588  47.211 -66.178 -58.360   6.001 -44.451 -50.200 -85.524≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥                                                               ≥Õπ ∞∫ ∞∫ ∞∫   €
€ ≥  5.022 -53.999 -10.201 -77.387 -15.320  99.362 -58.255 -91.125≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥                                                               ≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥-28.987  24.258 -20.369  28.367 -36.147 -66.364  33.243 -58.760≥∞∫ ∞∫ ∞∫ ∞∫   €
€ ≥                                                               ≥Õπ Õπ ∞∫  ∫   €
€ ≥ 11.588  47.211 -66.178 -58.360   7.001 -44.451 -50.200 -85.524≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥                                                               ≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥-28.987  24.258 -20.369  28.367 -36.147 -66.364  33.243 -58.760≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥                                                               ≥Õπ ∞∫ ∞∫  ∫   €
€ ≥-84.125 -45.366  45.580 -58.222  57.451  10.236  -2.125 -15.266≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥                                                               ≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥  3.022 -53.999 -10.201 -77.387 -15.320  99.362 -58.255 -91.125≥∞∫ ∞∫ ∞∫  ∫   €
€ ≥                                                               ≥Õπ Õπ Õπ  ∫   €
€                                                                              7 €
€ instrucci¢n:  15> suma(a,b,d);               PRECISI‡N: 88.12%, 100.00%        €
€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€

*/

//MV: muestra variables

//cuenta instrucciones

int vg_numero_de_instruccion;



/* COLOR */
#define MAP_S_MV_BLANCO           15
#define MAP_S_MV_ROJO              4
#define MAP_S_MV_ROJO_CLARO       12
#define MAP_S_MV_VERDE             2
#define MAP_S_MV_VERDE_CLARO      10
#define MAP_S_MV_AZUL              1
#define MAP_S_MV_AZUL_CLARO        9
#define MAP_S_MV_CELESTE          11
#define MAP_S_MV_GRIS              8
#define MAP_S_MV_GRIS_CLARO        7
#define MAP_S_MV_AMARILLO         14
#define MAP_S_MV_AMARILLO_CLARO   14
#define MAP_S_MV_ANARANJADO        6

#define MAP_S_MV_FONDO_NEGRO       0
#define MAP_S_MV_FONDO_GRIS        7
#define MAP_S_MV_FONDO_AZUL        1

/* Estructura de los n£meros que se visualizan del
 arreglo multidimensional */
struct MAP_S_MV_NUMERO{
        int x_r,y_r;// posici¢n relativa en la pantalla, se carga una vez
        // buffer
        int no_sel;// no se selecciona, imprime vacio
        double n;// n£mero
        int color_letra;// indicador de escala de valor y desbordamiento
        int color_fondo;// indicador de comparaci¢n de c†lculo, con el micro
};

/* Estructura para visualizar un nivel */
struct MAP_S_MV_NIVEL{
        // se carga una vez
        int tam;// cantidad de formatos de operaci¢n
        unsigned int masc;// n†scara para calcular la ubicaci¢n, en relaci¢n
                          //a las celdas del nivel
        int tam_b;// tama§o de la barra de desplazamiento
        int color;// verde: menor o igual a 128 celdas
                  // rojo:  mayor a 128 celdas
        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del nivel
        // Se actualiza
        int x_r;// posici¢n del nivel
        int desb;// si est† activado se imprimen puntos, que indican
                 //que hay m†s de 4 niveles. s¢lo para la pen£ltima posici¢n
        int i_pos;// °ndice de posici¢n de la barra de desplazamiento
        int inicial,final;// indica si se imprimen los caracteres: 'Õª' y 'Õº'
        int m_inicial,m_final;// indica si se imprimen los caracteres medios:
                              //'Õπ' y 'Õπ'
        int y_b;// posici¢n de la barra de desplazamiento
};

/* Estructura para visualizar todos los niveles */
struct MAP_S_MV_NIVELES{
        int x_r,y_r;// posici¢n relativa en la pantalla
        int n_niv;// cantidad de niveles
        struct MAP_S_MV_NIVEL *niv;// arreglo de niveles
        int i_niv_min;// °ndice de nivel m°nimo
        int actualiza;// activa la actualizaci¢n de los valores
};


struct MAP_S_MV_PILA_DE_NUMEROS{
        char car;// caracter del n£mero (0-9,-,+,.)
        struct MAP_S_MV_PILA_DE_NUMEROS *sig;// elemento siguiente
};

struct MAP_S_MV_ARGUMENTO_NUMERO{
        int color;
        int x;// posici¢n en la pantalla
        int tipo;// tipo de dato que se puede ingresar
                 // entero: ............ 1
                 // flotante: .......... 2
                 // entero positivo: ... 3
        long double val;// balor numÇrico de la pila, puede contener cualquier tipo de dato
        int max;// m†xima cantidad de elementos de la pila
        int cont;// contador de elementos de la pila
        struct MAP_S_MV_PILA_DE_NUMEROS *sig;// comienzo de la pila
};

struct MAP_S_MV_VARIABLE{
        char cad[30];// nombre
        MAP_S_DATO *v;// puntero de la variable
};

struct MAP_S_MV_ARGUMENTO_VARIABLE{
        int x_r;// posici¢n relativa en la pantalla, se carga una vez
        int max;// m†xima cantidad de caracteres de la variable
        int ind;// °ndice de la variable
};

/* Selecci¢n de argumento */
#define MAP_S_MV_ORDEN_VARIABLE     1
#define MAP_S_MV_ORDEN_NUMERO       2

// Pase r†pido MAP_S_MV_operacion_
/* Estructura para contener los datos de una operaci¢n */
struct MAP_S_MV_OPERACION{
        int tipo;// tipo de operaci¢n
        char cad[81];
        int n_orden;// cantidad de datos de orden
        int *orden;// arreglo de indicadores del orden de los
                   //argumentos de la operaci¢n
                   // variable: .... 1
                   // n£mero: ...... 2
        int n_var;// cantidad de variables
        struct MAP_S_MV_ARGUMENTO_VARIABLE *var;// arreglo de variables
        int n_num;// cantidad de n£meros
        struct MAP_S_MV_ARGUMENTO_NUMERO *num;// arreglo de n£meros
        int ind_num;// °ndice del n£mero seleccionado
};

/* Estructura para contener los datos de todas las operaciones */
struct MAP_S_MV_OPERACIONES{
        int x,y;// posici¢n en la pantalla
        int n_o;// cantidad de operaciones
        struct MAP_S_MV_OPERACION *o;// arreglo de operaciones
        int ind;// °ndice de la operaci¢n actual
        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_actual;// nivel seleccionado
        int actualiza;// activa la actualizaci¢n de los valores
};

struct MAP_S_MV_INDICES{
        int color;// color de los °ndices
        // °ndices de bloque
        int i_b_inicio,i_b_fin;
        int pos_b_i_x,pos_b_i_y;// posici¢n del °ndice inicio
        int pos_b_f_x,pos_b_f_y;// posici¢n del °ndice fin
        // °ndices de palabra
        int i_p_inicio,i_p_fin;
        int pos_p_i_x,pos_p_i_y;// posici¢n del °ndice inicio
        int pos_p_f_x,pos_p_f_y;// posici¢n del °ndice fin
};

/* Estructura para contener el cuadro de n£meros */
struct MAP_S_MV_CUADRO{
        int x,y;// posici¢n en la pantalla
        // dato del bloque
        int cantidad_de_palabras;// cantidad de palabras
        int cantidad_de_celdas_por_p;// cantidad de celdas por palabra
        
        char cad_var[81];// cadena
        int pos_cad_var_x,pos_cad_var_y;// posici¢n de la cadena
        int n_num;// cantidad total de n£meros
        struct MAP_S_MV_NUMERO *num;// arreglo bidimensional
        int pos_var_x,pos_var_y;// posici¢n de la variable
        struct MAP_S_MV_INDICES ind;// informaci¢n de los °ndices
        // Cambia por cada variable
        struct MAP_S_MV_ARGUMENTO_VARIABLE var;// variable seleccionada
        int n_x,n_y;// ancho y alto del arreglo bidimensional
        int l_inf,l_sup,l_izq,l_der;// indica si se imprime la l°nea o marco
        int l_izq2,l_der2;
        struct MAP_S_MV_NIVELES niv;// informaci¢n de los niveles
        int actualiza;// activa la actualizaci¢n de los valores
        int imprime_todo;// actualizaci¢n completa, cuando cambia de variable
};

struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS{
        char cad[81];// cadena de texto
        struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS *sig;
};

struct MAP_S_MV_LISTA_DE_OPERACIONES_EJECUTADAS{
        int color,color_fondo;
        int x,y;// posici¢n en la pantalla
        int cont;// contador de operaciones ejecutadas
        struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS *sig;
        int ind;// °ndice de la pila seleccionada
        int actualiza;// activa la actualizaci¢n de los valores
};

struct MAP_S_MV_LISTA_DE_VARIABLES{
        int n_var;// cantidad de punteros del arreglo
        struct MAP_S_MV_VARIABLE *var;// arreglo de variables
};


// Pase r†pido MAP_S_MV_imprime
// Pase r†pido MAP_S_MV_muestra_el_contenido_de_4_variables
// Pase r†pido MAP_S_MV_cambia_variable_arriba

/* Contiene los datos necesarios para dibujar la pantalla */
struct MAP_S_MV_PANTALLA{
        int pos_tex_x,pos_tex_y;// posici¢n del texto
        char cad_titulo[81],cad_bloque[81],cad_dc[81],cad_variables[81];
        int color_fondo;
        int color_letra1,// t°tulos y palabras que no cambian
            color_letra2,// °ndices
            color_letra3,// valores seleccionables
            color_letra4,// marcos
            color_letra5,// texto com£n
            color_letra6;// texto resaltado
        struct MAP_S_MV_OPERACIONES op;
        struct MAP_S_MV_CUADRO c;
        struct MAP_S_MV_LISTA_DE_OPERACIONES_EJECUTADAS l;
        struct MAP_S_MV_LISTA_DE_VARIABLES lv;
        int actualiza;// activa la actualizaci¢n de los valores
};


/* sirve para mostrar los resultados incorrectos en color */
int vg_detecta_resultados_incorrectos;


#ifndef MAP_S_OC_OPERACION_BINARIA
 #define MAP_S_OC_OPERACION_BINARIA(v1,v2,v3)
#endif

#ifndef MAP_S_OC_OPERACION_UNARIA
 #define MAP_S_OC_OPERACION_UNARIA(v1,v2)
#endif

#ifndef MAP_S_OC_OPERACION_UNARIA2
 #define MAP_S_OC_OPERACION_UNARIA2(v1)
#endif

/**/
int MAP_S_OC_operacion_binaria(MAP_S_DATO *v1, MAP_S_DATO *v2, MAP_S_DATO *v3);

/**/
int MAP_S_OC_operacion_unaria(MAP_S_DATO *v1, MAP_S_DATO *v2);

/**/
int MAP_S_OC_operacion_unaria2(MAP_S_DATO *v1);


/* Para la comparaci¢n */
//#define __MAP_S_OC_COMPARACION_BINARIA__
//#define __MAP_S_OC_COMPARACION_UNARIA__

#ifndef MAP_S_OC_COMPARACION_BINARIA
 #define MAP_S_OC_COMPARACION_BINARIA(v1,v2)
#endif

#ifndef MAP_S_OC_COMPARACION_UNARIA
 #define MAP_S_OC_COMPARACION_UNARIA(v1)
#endif

/**/
long double MAP_S_OC_comparacion_binaria(long double v1, long double v2);

/**/
long double MAP_S_OC_comparacion_unaria(long double v1);

/////////////////////////// FUNCIONES /////////////////////////////////////

/* Posici¢n de los elementos en la pantalla */
#define MAP_S_MV_POS_TEXTO_X          4
#define MAP_S_MV_POS_TEXTO_Y          1
#define MAP_S_MV_POS_CUADRO_X         2
#define MAP_S_MV_POS_CUADRO_Y         7
#define MAP_S_MV_POS_NIVEL_X         65
#define MAP_S_MV_POS_NIVEL_Y          0
#define MAP_S_MV_POS_LISTA_X          2
#define MAP_S_MV_POS_LISTA_Y         25
#define MAP_S_MV_POS_OPERACIONES_X    2
#define MAP_S_MV_POS_OPERACIONES_Y    5

/* Cantidad de operaciones */
#define MAP_S_MV_CANTIDAD_DE_OPERACIONES  43
/* Selecci¢n de operaciones */
#define MAP_S_MV_SUMA                          1
#define MAP_S_MV_RESTA                         2
#define MAP_S_MV_MULTIPLICACION                3
#define MAP_S_MV_DIVISION                      4
#define MAP_S_MV_RAIZ_CUADRADA                 5

#define MAP_S_MV_ALEATORIO                     8

#define MAP_S_MV_ASIG_ENT                     10
#define MAP_S_MV_ASIG_FLOT                    11

#define MAP_S_MV_ASIG_FLOT_SERIE              20
#define MAP_S_MV_LEE_FLOT_SERIE               21

#define MAP_S_MV_COPIA                        22

#define MAP_S_MV_BUSCA_NIVEL                  30
#define MAP_S_MV_CAMBIA_DC_CI                 31
#define MAP_S_MV_CAMBIA_DC_FS                 32
#define MAP_S_MV_CAMBIA_DC_FI                 33
#define MAP_S_MV_CAMBIA_INDICE_DE_VARIABLE    34

#define MAP_S_MV_OR                          100
#define MAP_S_MV_AND                         101
#define MAP_S_MV_XOR                         102
#define MAP_S_MV_NAND                        103
#define MAP_S_MV_NOR                         104
#define MAP_S_MV_XNOR                        105
#define MAP_S_MV_NOT                         106

#define MAP_S_MV_INCREMENTO                  150
#define MAP_S_MV_DECREMENTO                  151
#define MAP_S_MV_DESPLAZAMIENTO_D            152
#define MAP_S_MV_DESPLAZAMIENTO_I            153
#define MAP_S_MV_CONVIERTE_DE_C1_A_C2        154
#define MAP_S_MV_CONVIERTE_DE_C2_A_C1        155
#define MAP_S_MV_INVIERTE                    156
#define MAP_S_MV_IGUAL                       157
#define MAP_S_MV_MENOR                       158
#define MAP_S_MV_MAYOR                       159
#define MAP_S_MV_MENOR_O_IGUAL               160
#define MAP_S_MV_MAYOR_O_IGUAL               161
#define MAP_S_MV_MAYOR_O_IGUAL_QUE_CERO      162
#define MAP_S_MV_MENOR_O_IGUAL_QUE_CERO      163
#define MAP_S_MV_POSITIVO                    164
#define MAP_S_MV_NEGATIVO                    165
#define MAP_S_MV_SI_Q_ES_UNO_COPIA           166
#define MAP_S_MV_SI_Q_ES_CERO_COPIA          167
/* EXTENSI‡N PARA LAS OPERACIONE COMPUESTAS */
#define MAP_S_MV_OP_BINARIA                  168
#define MAP_S_MV_OP_UNARIA                   169
#define MAP_S_MV_OP_UNARIA2                  170


#ifndef MAP_S_MV_INDICE
 #define MAP_S_MV_INDICE 40
#endif



/* Carga una operaci¢n binaria */
int MAP_S_MV_carga_operacion_binaria(int tipo,
                                     char *cad,
                                     struct MAP_S_MV_OPERACION *o);

int MAP_S_MV_carga_operacion_unaria(int tipo,
                                     char *cad,
                                     struct MAP_S_MV_OPERACION *o);

/* Carga una operaci¢n */
int MAP_S_MV_carga_operacion(int tipo,
                             char *cad,
                             struct MAP_S_MV_OPERACION *o,
                             int c1,// configuraci¢n, para seleccionar variable o n£mero
                             int c2,
                             int c3);

/* Carga todas las operaciones */
int MAP_S_MV_carga_operaciones(struct MAP_S_MV_OPERACIONES *op);

int MAP_S_MV_calcula_tam_y_color_de_barra_de_desplazamiento(
              int tam, int *color);

/* Inicializa todo */
int MAP_S_MV_inicializa(
              struct MAP_S_MV_PANTALLA *pant,
              MAP_S_DATO *a,
              MAP_S_DATO *b,
              MAP_S_DATO *c,
              MAP_S_DATO *d);

/**/
int MAP_S_MV_calcula_numero_de_cuadro(long double *n, int *color_letra);

/* Actualiza los valores de los niveles */
int MAP_S_MV_actualiza_valores_niveles(struct MAP_S_MV_PANTALLA *pant);






/* Actualiza todos los valores del cuadro */
int MAP_S_MV_actualiza_valores_cuadro(struct MAP_S_MV_PANTALLA *pant);

/**/
int MAP_S_MV_imprime_cadena(const char *cad, int max);

/*********************************************************
                     IMPRIME
**********************************************************/
int MAP_S_MV_imprime(struct MAP_S_MV_PANTALLA *pant);

/* Teclado */
#define MAP_S_MV_TEC_IZQUIERDA             0x100
#define MAP_S_MV_TEC_DERECHA               0x200
#define MAP_S_MV_TEC_ARRIBA                0x300
#define MAP_S_MV_TEC_ABAJO                 0x400

#define MAP_S_MV_TEC_RETROCEDE_PAGINA      0x500
#define MAP_S_MV_TEC_AVANZA_PAGINA         0x600
#define MAP_S_MV_TEC_INICIO                0x700
#define MAP_S_MV_TEC_FIN                   0x800
#define MAP_S_MV_TEC_INSERT                0x900
#define MAP_S_MV_TEC_SUPR                  0xa00

#define MAP_S_MV_TEC_F1                    0xb00
#define MAP_S_MV_TEC_F2                    0xc00
#define MAP_S_MV_TEC_F3                    0xd00
#define MAP_S_MV_TEC_F4                    0xe00
#define MAP_S_MV_TEC_F5                    0xf00
#define MAP_S_MV_TEC_F6                   0x1000
#define MAP_S_MV_TEC_F7                   0x1100
#define MAP_S_MV_TEC_F8                   0x1200
#define MAP_S_MV_TEC_F9                   0x1300

/**/
int MAP_S_MV_lee_caracter();

int MAP_S_MV_caracter_cursor(int car);

int MAP_S_MV_caracter_pagina(int car);

int MAP_S_MV_caracter_inicio_fin(int car);

int MAP_S_MV_caracter_supr(int car);

int MAP_S_MV_caracter_numero(int car);

int MAP_S_MV_caracter_signo(int car);

int MAP_S_MV_caracter_punto(int car);

int MAP_S_MV_caracter_entrar(int car);

int MAP_S_MV_caracter_insertar(int car);

int MAP_S_MV_caracter_espacio(int car);

int MAP_S_MV_caracter_para_operacion(int car);

int MAP_S_MV_cambia_variable_arriba(struct MAP_S_MV_PANTALLA *pant, int pos);

int MAP_S_MV_cambia_variable_abajo(struct MAP_S_MV_PANTALLA *pant, int pos);

int MAP_S_MV_agrega_signo(struct MAP_S_MV_PANTALLA *pant, char car);

int MAP_S_MV_agrega_punto(struct MAP_S_MV_PANTALLA *pant, char car);

long double MAP_S_MV_calcula_valor_de_numero(
                                    struct MAP_S_MV_PILA_DE_NUMEROS *sig,
                                    int cont);// n£mero de caracteres

int MAP_S_MV_agrega_numero(struct MAP_S_MV_PANTALLA *pant, char car);

int MAP_S_MV_quita_numero(struct MAP_S_MV_PANTALLA *pant);

int MAP_S_MV_cambia_indice_de_numero(struct MAP_S_MV_PANTALLA *pant);

struct MAP_S_MV_VAR_Y_NUM{
        MAP_S_DATO *v1;
        MAP_S_DATO *v2;
        MAP_S_DATO *v3;
        long double *n1;
        long double *n2;
        long double *n3;
};

int MAP_S_MV_ejecuta_operacion_calcula_var_y_num(
         struct MAP_S_MV_PANTALLA *pant,
         struct MAP_S_MV_OPERACION *o,
         struct MAP_S_MV_VAR_Y_NUM *vyn);


/* Imprime en otra cadena */
int MAP_S_MV_imprime_cadena_en_cad(char *cad_s,const char *cad, int max);

int MAP_S_MV_imprime_operacion(struct MAP_S_MV_PANTALLA *pant, char *cad);

/* Operaci¢n realizada por el micro, en serie */
long double MAP_S_MV_ejecuta_operacion_binaria_micro(
                                   int tipo,
                                   long double a,
                                   long double b);

/* Define la cantidad de cifras para las dos precisiones */
#define MAP_S_MV_CIFRAS_P1   2
#define MAP_S_MV_CIFRAS_P2  20

/* Calcula la precisi¢n de la operaci¢n ejecutada, en comparaci¢n con el micro */
long double MAP_S_MV_calcula_precision(long double a, long double b, int cifra);

long double MAP_S_MV_calcula_precision_2(long double a, int cifra);

/* Ejecuta la operaci¢n, por medio de el micro, y compara el resultado */
int MAP_S_MV_compara_proceso_binario(MAP_S_DATO *a,
                                     MAP_S_DATO *b,
                                     MAP_S_DATO *r,
                                     int tipo,// tipo de operaci¢n
                                     double *p1,// porcentajes
                                     double *p2,
                                     int *n1,// cuenta operaciones
                                     int *n2,
                                     int *n3);

int MAP_S_MV_compara_proceso_unario(MAP_S_DATO *a,
                                    MAP_S_DATO *r,
                                    int tipo,// tipo de operaci¢n
                                    double *p1,// porcentajes
                                    double *p2,
                                    int *n1,// cuenta operaciones
                                    int *n2,
                                    int *n3);


int MAP_S_MV_imprime_mensaje_de_espera(char *cad);

/* Carga n£meros aleatorios */
int MAP_S_MV_aleatorio(MAP_S_DATO *v);

/**/
int MAP_S_MV_ejecuta_operacion(struct MAP_S_MV_PANTALLA *pant);

// Pase r†pido MAP_S_MV_operacion_
/* Funci¢n principal */
int MAP_S_MV_muestra_el_contenido_de_4_variables(
              MAP_S_DATO *a,
              MAP_S_DATO *b,
              MAP_S_DATO *c,
              MAP_S_DATO *d);


/*€ € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € */

#endif
