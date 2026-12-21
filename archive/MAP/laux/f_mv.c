/*
  PRUEBA FUNCIONES DEL ARCHIVO "mapsfap.c"

  Autor: Diego Gerardo Larrosa
  Fecha: 02-01-2006
*/

#include "f_mv.h"


/*Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û */
/*
     SISTEMA PARA MOSTRAR EL CONTENIDO DE LAS VARIABLES
     --------------------------------------------------

    Puede mostrar hasta 4 niveles, y todo el contenido, de una
  variable multidimensional.
    Tambi‚n se pueden ejecutar operaciones, cambiar variables
  y n£meros.
    El valor de las variables se representa con 6 d¡gitos,
  inclu¡do el signo, y con colores, para representar un mayor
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
 que hay m s niveles.

  EJECUCIàN DE OPERACIONES:
 - la lista de operaciones que se ejecutaron, se muestra debajo de
 todo. Se la puede recorrer con las teclas 'Inicio' y 'Fin'
 - la lista de operaciones que se pueden ejecutar, se muestra
 arriba. Los valores num‚ricos se ingresan con el teclado num‚rico,
 las variables se pueden cambiar con 'q', 'w', 'e', 'a',
 's' y 'd'. Se la pude recorrer con la tecla 'Insert'.
 - Para ejecutar la operaci¢n seleccionada, se presiona 'Intro'.
 
  TECLADO:
 - 'Escape': salir.
 - cursor: recorrido de la matriz.
 - 'Retrocede P gina' y 'Avanza P gina': selecci¢n de operaci¢n.
 - 'Inicio' y 'Fin': ver lista de operaciones ejecutadas.
 - 'Insert': cambiar variable visualizada
 - 'Entrar': ejecutar una operaci¢n.
 - 'q', 'w', 'e', 'a', 's' y 'd': seleccionar las variables de
 una operaci¢n.
 - teclado num‚rico y el punto: selecci¢nar el valor que se le
 asigna a una operaci¢n.
 - 'c': activa o desactiva la detecci¢n de errores de las operaciones,
 comparadas con el micro
  
  PANTALLA:
 - matriz bidimensional, que representa una multidimensional.
 - ¡ndices horizontales y verticales de la matriz.
 - lista de operaciones a ejecutar.
 - lista de operaciones ejecutadas.
 - indicadores multidimensionales verticales, ubicados a la derecha
 de la matriz.
 - se pueden mostrar hasta 8 valores horizontales y verticales,
 de la matriz, al mismo tiempo.
 - Informaci¢n del bloque de memoria asociativa.
 - Porcentaje de presici¢n para realizar las operaciones, en comparaci¢n
 con el micro. Porcentaje auxiliar que compara dos digitos.

  EJEMPLO DE VISUALIZACIàN: de 4 niveles

ÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛ
Û   PROGRAMA PARA EJECUTAR OPERACIONES Y VISUALIZAR LAS VARIABLES                Û
Û   BLOQUE DE MEMORIA:  8 palabras de  16 celdas;                                Û
Û   DISTRIBUCIàN COMPLEJA:  2, 2, 2                                              Û
Û   VARIABLES: a: 32.32 bits, b: 32.32, c: 32.32, d: 32.32                       Û
Û      Operaci¢n:  suma(d,a,a)                                                   Û
Û  7          MUESTRA VARIABLE:   a                              0             0 Û
Û ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿Í» Í» Í» Í»   Û
Û ³-19.125 -45.366  45.580 -58.222  57.451  11.236  -1.125 -15.266³°º °º °º °º   Û
Û ³                                                               ³°º °º °º °º   Û
Û ³ 14.588  47.211 -66.178 -58.360   6.001 -44.451 -50.200 -85.524³°º °º °º °º   Û
Û ³                                                               ³Í¹ °º °º °º   Û
Û ³  5.022 -53.999 -10.201 -77.387 -15.320  99.362 -58.255 -91.125³°º °º °º °º   Û
Û ³                                                               ³°º °º °º °º   Û
Û ³-28.987  24.258 -20.369  28.367 -36.147 -66.364  33.243 -58.760³°º °º °º °º   Û
Û ³                                                               ³Í¹ Í¹ °º  º   Û
Û ³ 11.588  47.211 -66.178 -58.360   7.001 -44.451 -50.200 -85.524³°º °º °º  º   Û
Û ³                                                               ³°º °º °º  º   Û
Û ³-28.987  24.258 -20.369  28.367 -36.147 -66.364  33.243 -58.760³°º °º °º  º   Û
Û ³                                                               ³Í¹ °º °º  º   Û
Û ³-84.125 -45.366  45.580 -58.222  57.451  10.236  -2.125 -15.266³°º °º °º  º   Û
Û ³                                                               ³°º °º °º  º   Û
Û ³  3.022 -53.999 -10.201 -77.387 -15.320  99.362 -58.255 -91.125³°º °º °º  º   Û
Û ³                                                               ³Í¹ Í¹ Í¹  º   Û
Û                                                                              7 Û
Û instrucci¢n:  15> suma(a,b,d);               PRECISIàN: 88.12%, 100.00%        Û
ÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛ

*/

//MV: muestra variables

//cuenta instrucciones
/*
int vg_numero_de_instruccion;
*/

/* COLOR */
/*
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
*/

/* Estructura de los n£meros que se visualizan del
 arreglo multidimensional */
/*
struct MAP_S_MV_NUMERO{
        int x_r,y_r;// posici¢n relativa en la pantalla, se carga una vez
        // buffer
        int no_sel;// no se selecciona, imprime vacio
        double n;// n£mero
        int color_letra;// indicador de escala de valor y desbordamiento
        int color_fondo;// indicador de comparaci¢n de c lculo, con el micro
};
*/

/* Estructura para visualizar un nivel */
/*
struct MAP_S_MV_NIVEL{
        // se carga una vez
        int tam;// cantidad de formatos de operaci¢n
        unsigned int masc;// n scara para calcular la ubicaci¢n, en relaci¢n
                          //a las celdas del nivel
        int tam_b;// tama¤o de la barra de desplazamiento
        int color;// verde: menor o igual a 128 celdas
                  // rojo:  mayor a 128 celdas
        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del nivel
        // Se actualiza
        int x_r;// posici¢n del nivel
        int desb;// si est  activado se imprimen puntos, que indican
                 //que hay m s de 4 niveles. s¢lo para la pen£ltima posici¢n
        int i_pos;// ¡ndice de posici¢n de la barra de desplazamiento
        int inicial,final;// indica si se imprimen los caracteres: 'Í»' y 'Í¼'
        int m_inicial,m_final;// indica si se imprimen los caracteres medios:
                              //'Í¹' y 'Í¹'
        int y_b;// posici¢n de la barra de desplazamiento
};
*/

/* Estructura para visualizar todos los niveles */
/*
struct MAP_S_MV_NIVELES{
        int x_r,y_r;// posici¢n relativa en la pantalla
        int n_niv;// cantidad de niveles
        struct MAP_S_MV_NIVEL *niv;// arreglo de niveles
        int i_niv_min;// ¡ndice de nivel m¡nimo
        int actualiza;// activa la actualizaci¢n de los valores
};
*/


/*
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
        long double val;// balor num‚rico de la pila, puede contener cualquier tipo de dato
        int max;// m xima cantidad de elementos de la pila
        int cont;// contador de elementos de la pila
        struct MAP_S_MV_PILA_DE_NUMEROS *sig;// comienzo de la pila
};
*/

/*
struct MAP_S_MV_VARIABLE{
        char cad[30];// nombre
        MAP_S_DATO *v;// puntero de la variable
};
*/

/*
struct MAP_S_MV_ARGUMENTO_VARIABLE{
        int x_r;// posici¢n relativa en la pantalla, se carga una vez
        int max;// m xima cantidad de caracteres de la variable
        int ind;// ¡ndice de la variable
};
*/

/* Selecci¢n de argumento */
//#define MAP_S_MV_ORDEN_VARIABLE     1
//#define MAP_S_MV_ORDEN_NUMERO       2

// Pase r pido MAP_S_MV_operacion_
/* Estructura para contener los datos de una operaci¢n */
/*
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
        int ind_num;// ¡ndice del n£mero seleccionado
};
*/

/* Estructura para contener los datos de todas las operaciones */
/*
struct MAP_S_MV_OPERACIONES{
        int x,y;// posici¢n en la pantalla
        int n_o;// cantidad de operaciones
        struct MAP_S_MV_OPERACION *o;// arreglo de operaciones
        int ind;// ¡ndice de la operaci¢n actual
        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_actual;// nivel seleccionado
        int actualiza;// activa la actualizaci¢n de los valores
};
*/

/*
struct MAP_S_MV_INDICES{
        int color;// color de los ¡ndices
        // ¡ndices de bloque
        int i_b_inicio,i_b_fin;
        int pos_b_i_x,pos_b_i_y;// posici¢n del ¡ndice inicio
        int pos_b_f_x,pos_b_f_y;// posici¢n del ¡ndice fin
        // ¡ndices de palabra
        int i_p_inicio,i_p_fin;
        int pos_p_i_x,pos_p_i_y;// posici¢n del ¡ndice inicio
        int pos_p_f_x,pos_p_f_y;// posici¢n del ¡ndice fin
};
*/

/* Estructura para contener el cuadro de n£meros */
/*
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
        struct MAP_S_MV_INDICES ind;// informaci¢n de los ¡ndices
        // Cambia por cada variable
        struct MAP_S_MV_ARGUMENTO_VARIABLE var;// variable seleccionada
        int n_x,n_y;// ancho y alto del arreglo bidimensional
        int l_inf,l_sup,l_izq,l_der;// indica si se imprime la l¡nea o marco
        int l_izq2,l_der2;
        struct MAP_S_MV_NIVELES niv;// informaci¢n de los niveles
        int actualiza;// activa la actualizaci¢n de los valores
        int imprime_todo;// actualizaci¢n completa, cuando cambia de variable
};
*/

/*
struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS{
        char cad[81];// cadena de texto
        struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS *sig;
};

struct MAP_S_MV_LISTA_DE_OPERACIONES_EJECUTADAS{
        int color,color_fondo;
        int x,y;// posici¢n en la pantalla
        int cont;// contador de operaciones ejecutadas
        struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS *sig;
        int ind;// ¡ndice de la pila seleccionada
        int actualiza;// activa la actualizaci¢n de los valores
};
*/

/*
struct MAP_S_MV_LISTA_DE_VARIABLES{
        int n_var;// cantidad de punteros del arreglo
        struct MAP_S_MV_VARIABLE *var;// arreglo de variables
};
*/


// Pase r pido MAP_S_MV_imprime
// Pase r pido MAP_S_MV_muestra_el_contenido_de_4_variables
// Pase r pido MAP_S_MV_cambia_variable_arriba

/* Contiene los datos necesarios para dibujar la pantalla */
/*
struct MAP_S_MV_PANTALLA{
        int pos_tex_x,pos_tex_y;// posici¢n del texto
        char cad_titulo[81],cad_bloque[81],cad_dc[81],cad_variables[81];
        int color_fondo;
        int color_letra1,// t¡tulos y palabras que no cambian
            color_letra2,// ¡ndices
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
*/


/* sirve para mostrar los resultados incorrectos en color */
/*
int vg_detecta_resultados_incorrectos;
*/
/*
#ifndef MAP_S_OC_OPERACION_BINARIA
 #define MAP_S_OC_OPERACION_BINARIA(v1,v2,v3)
#endif

#ifndef MAP_S_OC_OPERACION_UNARIA
 #define MAP_S_OC_OPERACION_UNARIA(v1,v2)
#endif

#ifndef MAP_S_OC_OPERACION_UNARIA2
 #define MAP_S_OC_OPERACION_UNARIA2(v1)
#endif
*/

/**/
int MAP_S_OC_operacion_binaria(MAP_S_DATO *v1, MAP_S_DATO *v2, MAP_S_DATO *v3)
{
   return MAP_S_OC_OPERACION_BINARIA(v1,v2,v3);
}

/**/
int MAP_S_OC_operacion_unaria(MAP_S_DATO *v1, MAP_S_DATO *v2)
{
   return MAP_S_OC_OPERACION_UNARIA(v1,v2);
}

/**/
int MAP_S_OC_operacion_unaria2(MAP_S_DATO *v1)
{
   return MAP_S_OC_OPERACION_UNARIA2(v1);
}


/* Para la comparaci¢n */
//#define __MAP_S_OC_COMPARACION_BINARIA__
//#define __MAP_S_OC_COMPARACION_UNARIA__

/*
#ifndef MAP_S_OC_COMPARACION_BINARIA
 #define MAP_S_OC_COMPARACION_BINARIA(v1,v2)
#endif

#ifndef MAP_S_OC_COMPARACION_UNARIA
 #define MAP_S_OC_COMPARACION_UNARIA(v1)
#endif
*/

/**/
long double MAP_S_OC_comparacion_binaria(long double v1, long double v2)
{
   return MAP_S_OC_COMPARACION_BINARIA(v1,v2);
}

/**/
long double MAP_S_OC_comparacion_unaria(long double v1)
{
   return MAP_S_OC_COMPARACION_UNARIA(v1);
}

/////////////////////////// FUNCIONES /////////////////////////////////////

/* Posici¢n de los elementos en la pantalla */
/*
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
*/

/* Cantidad de operaciones */
/*
#define MAP_S_MV_CANTIDAD_DE_OPERACIONES  43
*/
/* Selecci¢n de operaciones */
/*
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
*/
/* EXTENSIàN PARA LAS OPERACIONE COMPUESTAS */
/*
#define MAP_S_MV_OP_BINARIA                  168
#define MAP_S_MV_OP_UNARIA                   169
#define MAP_S_MV_OP_UNARIA2                  170


#ifndef MAP_S_MV_INDICE
 #define MAP_S_MV_INDICE 40
#endif
*/

/*
int MAP_S_suma(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
int MAP_S_resta(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_multiplicacion(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_division(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_raiz_cuadrada(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
int MAP_S_asig_ent(MAP_S_DATO *a, long long int numero);
int MAP_S_asig_flot(MAP_S_DATO *a, long double numero);

// serie
int MAP_S_asig_flot_serie(MAP_S_DATO *a, long double numero, int indice);
//long double MAP_S_lee_flot_serie(MAP_S_DATO *a, int indice);

// selecci¢n del arreglo
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_busca_nivel(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_inf,// nivel inferior
           int nivel)// nivel

int MAP_S_cambia_dc_ci(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           int control)// configuraci¢n de control de ¡ndice
                       // MAP_S_SCI_E: 0//por elemento de procesamiento
                       // MAP_S_SCI_V: 1//por variable

int MAP_S_cambia_dc_fs(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int dc_sel)                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC:    1// selecciona todo
                                      //MAP_NO_SEL_DC: 0// selecciona uno

int MAP_S_cambia_dc_fi(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int i_sel)                 // configuraci¢n de ¡ndice

int MAP_S_cambia_indice_de_variable(
                          int nivel,
                          MAP_S_DATO *d,// variable a configurar
                          int i_sel)    // configuraci¢n de ¡ndice

int MAP_S_incremento(MAP_S_DATO *a)
int MAP_S_decremento(MAP_S_DATO *a)
int MAP_S_desplazamiento_d(MAP_S_DATO *a, int n_bits)
int MAP_S_desplazamiento_i(MAP_S_DATO *a, int n_bits)
int MAP_S_convierte_de_c1_a_c2(MAP_S_DATO *a)
int MAP_S_convierte_de_c2_a_c1(MAP_S_DATO *a)

int MAP_S_invierte(MAP_S_DATO *a)

int MAP_S_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
int MAP_S_menor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
int MAP_S_mayor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
int MAP_S_menor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
int MAP_S_mayor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
int MAP_S_mayor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q)
int MAP_S_menor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q)
int MAP_S_positivo(MAP_S_DATO *a, MAP_S_DATO *q)
int MAP_S_negativo(MAP_S_DATO *a, MAP_S_DATO *q)

int MAP_S_si_q_es_uno_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
int MAP_S_si_q_es_cero_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
int MAP_S_copia(MAP_S_DATO *a, MAP_S_DATO *r)
*/

/* Carga una operaci¢n binaria */
int MAP_S_MV_carga_operacion_binaria(int tipo,
                                     char *cad,
                                     struct MAP_S_MV_OPERACION *o)
{
   int i;

   o->tipo=tipo;
   strcpy(o->cad,cad);
   o->n_orden=3;// cantidad de argumentos de la funci¢n
   o->orden=calloc(o->n_orden,sizeof(int));
   if(o->orden==NULL) return 1;
   o->orden[0]=MAP_S_MV_ORDEN_VARIABLE;
   o->orden[1]=MAP_S_MV_ORDEN_VARIABLE;
   o->orden[2]=MAP_S_MV_ORDEN_VARIABLE;
   o->n_var=3;// cantidad de variables de la funci¢n
   o->var=calloc(o->n_var,sizeof(struct MAP_S_MV_ARGUMENTO_VARIABLE));
   if(o->var==NULL) return 1;
   for(i=0;i<o->n_var;i++) o->var[i].max=1;
   o->var[0].ind=0;
   o->var[1].ind=1;
   o->var[2].ind=2;

   o->n_num=0;
   o->num=NULL;

   return 0;
}

int MAP_S_MV_carga_operacion_unaria(int tipo,
                                     char *cad,
                                     struct MAP_S_MV_OPERACION *o)
{
   int i;

   o->tipo=tipo;
   strcpy(o->cad,cad);
   o->n_orden=2;// cantidad de argumentos de la funci¢n
   o->orden=calloc(o->n_orden,sizeof(int));
   if(o->orden==NULL) return 1;
   o->orden[0]=MAP_S_MV_ORDEN_VARIABLE;
   o->orden[1]=MAP_S_MV_ORDEN_VARIABLE;
   o->n_var=2;// cantidad de variables de la funci¢n
   o->var=calloc(o->n_var,sizeof(struct MAP_S_MV_ARGUMENTO_VARIABLE));
   if(o->var==NULL) return 1;
   for(i=0;i<o->n_var;i++) o->var[i].max=1;
   o->var[0].ind=0;
   o->var[1].ind=1;

   o->n_num=0;
   o->num=NULL;

   return 0;
}

/* Carga una operaci¢n */
int MAP_S_MV_carga_operacion(int tipo,
                             char *cad,
                             struct MAP_S_MV_OPERACION *o,
                             int c1,// configuraci¢n, para seleccionar variable o n£mero
                             int c2,
                             int c3)
{
   int i;

   o->tipo=tipo;
   strcpy(o->cad,cad);
   i=0;
   if(c1) i++;
   if(c2) i++;
   if(c3) i++;
   o->n_orden=i;// cantidad de argumentos de la funci¢n
   o->orden=calloc(o->n_orden,sizeof(int));
   if(o->orden==NULL) return 1;
   if(i>=1) o->orden[0]=c1;
   if(i>=2) o->orden[1]=c2;
   if(i>=3) o->orden[2]=c3;
   i=0;
   if(c1&MAP_S_MV_ORDEN_VARIABLE) i++;
   if(c2&MAP_S_MV_ORDEN_VARIABLE) i++;
   if(c3&MAP_S_MV_ORDEN_VARIABLE) i++;
   o->n_var=i;// cantidad de variables de la funci¢n
   o->var=calloc(o->n_var,sizeof(struct MAP_S_MV_ARGUMENTO_VARIABLE));
   if(o->var==NULL) return 1;
   for(i=0;i<o->n_var;i++) o->var[i].max=1;
   i=0;
   if(c1&MAP_S_MV_ORDEN_VARIABLE){
    o->var[i].ind=0;
    i++;
   }
   if(c2&MAP_S_MV_ORDEN_VARIABLE){
    o->var[i].ind=1;
    i++;
   }
   if(c3&MAP_S_MV_ORDEN_VARIABLE){
    o->var[i].ind=2;
   }
   i=0;
   if(c1&MAP_S_MV_ORDEN_NUMERO) i++;
   if(c2&MAP_S_MV_ORDEN_NUMERO) i++;
   if(c3&MAP_S_MV_ORDEN_NUMERO) i++;
   o->n_num=i;// cantidad de variables de la funci¢n
   o->num=calloc(o->n_num,sizeof(struct MAP_S_MV_ARGUMENTO_NUMERO));
   if(o->num==NULL) return 1;
   for(i=0;i<o->n_num;i++){
    o->num[i].val=0.0;
    o->num[i].cont=0;
    o->num[i].max=7;
   }
   i=0;
   if(c1&MAP_S_MV_ORDEN_NUMERO){
    if(c1&8) o->num[i].tipo=2;// flotante
    else     o->num[i].tipo=3;// entero positivo
    i++;
   }
   if(c2&MAP_S_MV_ORDEN_NUMERO){
    if(c2&8) o->num[i].tipo=2;
    else     o->num[i].tipo=3;
    i++;
   }
   if(c3&MAP_S_MV_ORDEN_NUMERO){
    if(c3&8) o->num[i].tipo=2;
    else     o->num[i].tipo=3;
   }

   return 0;
}

/* Carga todas las operaciones */
int MAP_S_MV_carga_operaciones(struct MAP_S_MV_OPERACIONES *op)
{
   int i;

   // carga n£meros aleatorios
   i=0; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_ALEATORIO,"aleatorio",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);
   // escritura
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_ASIG_ENT,"asig_ent",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_ASIG_FLOT,"asig_flot",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO|8,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_ASIG_FLOT_SERIE,"asig_flot_serie",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO|8,MAP_S_MV_ORDEN_NUMERO);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_COPIA,"copia",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_VARIABLE,0);
   // aritm‚tica
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_SUMA,"suma",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_RESTA,"resta",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_MULTIPLICACION,
                                     "multiplicacion",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_DIVISION,"division",&(op->o[i]));
   // matem tica
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_RAIZ_CUADRADA,
                                     "raiz_cuadrada",&(op->o[i]));
   // booleanas
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_OR,"or",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_AND,"and",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_XOR,"xor",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_NAND,"nand",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_NOR,"nor",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_XNOR,"xnor",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_NOT,"not",&(op->o[i]));
   // incremento y decremento
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_INCREMENTO,"incremento",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_DECREMENTO,"decremento",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);
   // desplazamiento
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_DESPLAZAMIENTO_D,"desplazamiento_d",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_DESPLAZAMIENTO_I,"desplazamiento_i",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO,0);
   // conversi¢n
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CONVIERTE_DE_C1_A_C2,"convierte_de_c1_a_c2",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CONVIERTE_DE_C2_A_C1,"convierte_de_c2_a_c1",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);

   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_INVIERTE,"invierte",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);
   // comparaci¢n
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_IGUAL,"igual",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_MENOR,"menor",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_MAYOR,"mayor",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_MENOR_O_IGUAL,"menor_o_igual",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_MAYOR_O_IGUAL,"mayor_o_igual",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_MAYOR_O_IGUAL_QUE_CERO,"mayor_o_igual_que_cero",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_MENOR_O_IGUAL_QUE_CERO,"menor_o_igual_que_cero",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_POSITIVO,"positivo",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_NEGATIVO,"negativo",&(op->o[i]));
   // control de proceso
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_SI_Q_ES_UNO_COPIA,"si_q_es_uno_copia",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_SI_Q_ES_CERO_COPIA,"si_q_es_cero_copia",&(op->o[i]));
       
   // configuraci¢n, selecci¢n de nivel e ¡ndices
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_BUSCA_NIVEL,"busca_nivel",&(op->o[i]),
       MAP_S_MV_ORDEN_NUMERO,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CAMBIA_DC_CI,"cambia_dc_ci",&(op->o[i]),
       MAP_S_MV_ORDEN_NUMERO,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CAMBIA_DC_FS,"cambia_dc_fs",&(op->o[i]),
       MAP_S_MV_ORDEN_NUMERO,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CAMBIA_DC_FI,"cambia_dc_fi",&(op->o[i]),
       MAP_S_MV_ORDEN_NUMERO,0,0);
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_CAMBIA_INDICE_DE_VARIABLE,"cambia_indice_de_variable",&(op->o[i]),
       MAP_S_MV_ORDEN_NUMERO,MAP_S_MV_ORDEN_VARIABLE,MAP_S_MV_ORDEN_NUMERO);

   // OPERACIONES COMPUESTAS
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_binaria(MAP_S_MV_OP_BINARIA,"op_binaria",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion_unaria(MAP_S_MV_OP_UNARIA,"op_unaria",&(op->o[i]));
   i++; if(i>=op->n_o) return 0;
   MAP_S_MV_carga_operacion(MAP_S_MV_OP_UNARIA2,"op_unaria2",&(op->o[i]),
       MAP_S_MV_ORDEN_VARIABLE,0,0);

   return 0;
}

int MAP_S_MV_calcula_tam_y_color_de_barra_de_desplazamiento(
              int tam, int *color)
{
   if(tam>128) *color=MAP_S_MV_ROJO_CLARO;
   else        *color=MAP_S_MV_VERDE_CLARO;
   if(tam>=128) return 1;
   if(tam==64) return 2;
   if(tam==32) return 4;
   if(tam==16) return 8;
   if(tam<=8) return 16;
}

/* Inicializa todo */
int MAP_S_MV_inicializa(
              struct MAP_S_MV_PANTALLA *pant,
              MAP_S_DATO *a,
              MAP_S_DATO *b,
              MAP_S_DATO *c,
              MAP_S_DATO *d)
{
   int i,j,i_aux;
   int color;
   int pos_x_nivel;
   char cad_aux[256],cad_aux2[256];
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux1,*ep_aux2,
                                   *ep_inf;// puntero del nivel inferior
   struct MAP_DISTRIBUCION_COMPLEJA *p_aux;

   pant->actualiza=1;
   // Inicializa color
   pant->color_fondo=MAP_S_MV_FONDO_NEGRO;
   pant->color_letra1=MAP_S_MV_BLANCO;// t¡tulos y palabras que no cambian
   pant->color_letra2=MAP_S_MV_AMARILLO_CLARO;// ¡ndices
   pant->color_letra3=MAP_S_MV_VERDE_CLARO;// valores seleccionables
   pant->color_letra4=MAP_S_MV_BLANCO;// marcos
   pant->color_letra5=MAP_S_MV_GRIS_CLARO;// texto simple
   pant->color_letra6=MAP_S_MV_CELESTE;// texto resaltado

   // Inicializa lista de variables
   pant->lv.n_var=4;
   pant->lv.var=calloc(pant->lv.n_var,sizeof(struct MAP_S_MV_VARIABLE));
   if(pant->lv.var==NULL) return 1;
   pant->lv.var[0].v=a;
   pant->lv.var[1].v=b;
   pant->lv.var[2].v=c;
   pant->lv.var[3].v=d;
   strcpy(pant->lv.var[0].cad,"a");
   strcpy(pant->lv.var[1].cad,"b");
   strcpy(pant->lv.var[2].cad,"c");
   strcpy(pant->lv.var[3].cad,"d");

   // Inicializa operaciones
   pant->op.x=MAP_S_MV_POS_OPERACIONES_X;
   pant->op.y=MAP_S_MV_POS_OPERACIONES_Y;
   pant->op.n_o=MAP_S_MV_CANTIDAD_DE_OPERACIONES;
   pant->op.o=calloc(pant->op.n_o,sizeof(struct MAP_S_MV_OPERACION));
   if(pant->op.o==NULL) return 1;
   for(i=0;i<pant->op.n_o;i++){
    pant->op.o[i].orden=NULL;
    pant->op.o[i].var=NULL;
    pant->op.o[i].num=NULL;
   }
   pant->op.ind=0;
   pant->op.actualiza=1;
   MAP_S_MV_carga_operaciones(&(pant->op));

   // Inicializa niveles
   if(a->ep->nivel>=b->ep->nivel) ep_aux1=a->ep;
   else                           ep_aux1=b->ep;
   if(c->ep->nivel>=d->ep->nivel) ep_aux2=c->ep;
   else                           ep_aux2=d->ep;
   if(ep_aux1->nivel>=ep_aux2->nivel) ep_inf=ep_aux1;
   else                               ep_inf=ep_aux2;

/*
   printf("\nPRUEBA: 102   ");
   if(ep_inf->map==NULL) printf("NULL  102");
   getch();
*/
   // Inicializa cuadro
   if(ep_inf->nivel<=4) pant->c.n_x=8;
   else                 pant->c.n_x=4;
   if(pant->c.n_x==8) pos_x_nivel=0;
   else               pos_x_nivel=32;
   pant->c.n_num=8*8;
   pant->c.num=calloc(pant->c.n_num,sizeof(struct MAP_S_MV_NUMERO));
   if(pant->c.num==NULL) return 1;
   strcpy(pant->c.cad_var,"MUESTRA VARIABLE:");
   pant->c.x=MAP_S_MV_POS_CUADRO_X;
   pant->c.y=MAP_S_MV_POS_CUADRO_Y;
   pant->c.pos_cad_var_x=pant->c.x+6;
   pant->c.pos_cad_var_y=pant->c.y-1;
   pant->c.pos_var_x=pant->c.x+26;
   pant->c.pos_var_y=pant->c.y-1;
   pant->c.ind.color=pant->color_letra2;// color de los ¡ndices
   pant->c.ind.pos_b_f_x=pant->c.x;
   pant->c.ind.pos_b_f_y=pant->c.y-1;// posici¢n del ¡ndice inicio
   pant->c.ind.pos_b_i_x=pant->c.x+60-pos_x_nivel;
   pant->c.ind.pos_b_i_y=pant->c.y-1;// posici¢n del ¡ndice fin
   pant->c.ind.pos_p_i_x=75;
   pant->c.ind.pos_p_i_y=pant->c.y-1;// posici¢n del ¡ndice inicio
   pant->c.ind.pos_p_f_x=75;
   pant->c.ind.pos_p_f_y=pant->c.y+18;// posici¢n del ¡ndice fin
   pant->c.var.x_r=pant->c.pos_var_x;
   pant->c.var.max=1;
   pant->c.var.ind=0;
   pant->c.l_der2=0;
   pant->c.l_izq2=0;
   pant->c.actualiza=1;
   pant->c.imprime_todo=1;
   // arreglo de n£meros
   for(i=0;i<pant->c.n_x;i++){
    for(j=0;j<8;j++){
     i_aux=i*8+j;
     if(i_aux<pant->c.n_num){
      pant->c.num[i_aux].x_r=pant->c.x+63-(i*8)-pos_x_nivel;
      pant->c.num[i_aux].y_r=pant->c.y+1+(j*2);
     }
    }
   }

   // Inicializa niveles, termina
   pant->c.niv.x_r=pant->c.x+MAP_S_MV_POS_NIVEL_X-pos_x_nivel;
   pant->c.niv.y_r=pant->c.y+MAP_S_MV_POS_NIVEL_Y;
   pant->c.niv.n_niv=ep_inf->nivel;
   pant->c.niv.niv=calloc(pant->c.niv.n_niv,sizeof(struct MAP_S_MV_NIVEL));
   if(pant->c.niv.niv==NULL) return 1;
   ep_aux1=ep_inf;
   for(i=0;(i<pant->c.niv.n_niv)&&(ep_aux1!=NULL);i++){
    pant->c.niv.niv[i].ep=ep_aux1;
    pant->c.niv.niv[i].tam=ep_aux1->tam_elemento_de_procesamiento/
                           ep_aux1->tam_operacion;
    pant->c.niv.niv[i].masc=pant->c.niv.niv[i].tam-1;
    pant->c.niv.niv[i].tam_b=
                   MAP_S_MV_calcula_tam_y_color_de_barra_de_desplazamiento(
                             pant->c.niv.niv[i].tam,&color);
    pant->c.niv.niv[i].color=color;
    pant->c.niv.niv[i].desb=0;
    ep_aux1=ep_aux1->ep_sup;
   }
   pant->c.niv.actualiza=1;

   // Inicializa texto
   pant->pos_tex_x=MAP_S_MV_POS_TEXTO_X;
   pant->pos_tex_y=MAP_S_MV_POS_TEXTO_Y;
//   i=pant->c.niv.n_niv-1;
   i=0;
   strcpy(pant->cad_titulo,"PROGRAMA PARA EJECUTAR OPERACIONES Y VISUALIZAR LAS VARIABLES");
   if(pant->c.niv.niv[i].ep->map!=NULL){
    sprintf(cad_aux,"BLOQUE DE MEMORIA: %4d palabras de %4d celdas; FO: %4d celdas",
            pant->c.niv.niv[i].ep->map->bloque,
            pant->c.niv.niv[i].ep->map->t_p_2,
            pant->c.niv.niv[i].ep->tam_operacion);
   }
   else{
    sprintf(cad_aux,"BLOQUE DE MEMORIA: NULL");
   }
   strcpy(pant->cad_bloque,cad_aux);
   sprintf(cad_aux,"DISTRIBUCIàN COMPLEJA: ");
   if(pant->c.niv.niv[i].ep->ep_a!=NULL){
    p_aux=pant->c.niv.niv[i].ep->ep_a->p;
    while(p_aux!=NULL){
     sprintf(cad_aux2,"%d, ",p_aux->n_2);
     strcat(cad_aux,cad_aux2);
     p_aux=p_aux->p;
    }
   }
   sprintf(cad_aux2," ");
   strcat(cad_aux,cad_aux2);
   for(i=pant->c.niv.n_niv-2;i>=0;i--){
    sprintf(cad_aux2,"%d, ",pant->c.niv.niv[i].ep->n_2);
    strcat(cad_aux,cad_aux2);
   }
   strcpy(pant->cad_dc,cad_aux);
   
//   sprintf(pant->cad_variables,"VARIABLES: a: %d.%d bits, b: %d.%d, c: %d.%d, d: %d.%d",
//          a->d->tam-a->d->coma,a->d->coma,
//          b->d->tam-b->d->coma,b->d->coma,
//          c->d->tam-c->d->coma,c->d->coma,
//          d->d->tam-d->d->coma,d->d->coma);
          
   sprintf(pant->cad_variables,"VARIABLES:");
   if(a->rr&MAP_S_PUNTO_FIJO){
    sprintf(cad_aux," a: %d.%d bits, ",a->d->tam-a->d->coma,a->d->coma);
   } else{
    sprintf(cad_aux,"(a: %d.%d bits),",a->mantisa->tam,a->exponente->tam);
   }
   strcat(pant->cad_variables,cad_aux);
   if(b->rr&MAP_S_PUNTO_FIJO){
    sprintf(cad_aux," b: %d.%d bits, ",b->d->tam-b->d->coma,b->d->coma);
   }
   else{
    sprintf(cad_aux,"(b: %d.%d bits),",b->mantisa->tam,b->exponente->tam);
   }
   strcat(pant->cad_variables,cad_aux);
   if(c->rr&MAP_S_PUNTO_FIJO){
    sprintf(cad_aux," c: %d.%d bits, ",c->d->tam-c->d->coma,c->d->coma);
   }
   else{
    sprintf(cad_aux,"(c: %d.%d bits),",c->mantisa->tam,c->exponente->tam);
   }
   strcat(pant->cad_variables,cad_aux);
   if(d->rr&MAP_S_PUNTO_FIJO){
    sprintf(cad_aux," d: %d.%d bits, ",d->d->tam-d->d->coma,d->d->coma);
   }
   else{
    sprintf(cad_aux,"(d: %d.%d bits),",d->mantisa->tam,d->exponente->tam);
   }
   strcat(pant->cad_variables,cad_aux);
   // termina de inicializar cuadro
   i=pant->c.niv.n_niv-1;
   pant->c.cantidad_de_palabras=pant->c.niv.niv[i].ep->map->bloque;
   pant->c.cantidad_de_celdas_por_p=pant->c.niv.niv[i].ep->map->t_p_2;
   if(pant->c.cantidad_de_celdas_por_p>=8){
    pant->c.n_y=8;
   }
   else{
    pant->c.n_y=pant->c.cantidad_de_celdas_por_p;
   }
   // termina de inicializar operaciones
   i=pant->c.niv.n_niv-1;
   pant->op.ep_actual=pant->c.niv.niv[i].ep;

   // Inicializa lista de operaciones ejecutadas
   pant->l.color=MAP_S_MV_VERDE_CLARO;
   pant->l.color_fondo=MAP_S_MV_FONDO_AZUL;
   pant->l.x=MAP_S_MV_POS_LISTA_X;
   pant->l.y=MAP_S_MV_POS_LISTA_Y;
   pant->l.sig=NULL;
   pant->l.cont=0;
   pant->l.ind=0;
   pant->l.actualiza=1;

   return 0;
}

/**/
int MAP_S_MV_calcula_numero_de_cuadro(long double *n, int *color_letra)
{
   short aux;
   long double n_aux;

   if(((*n)>=100)||((*n)<=-100)){
    *n/=1000.0f;
    *color_letra=MAP_S_MV_VERDE;
    if(((*n)>=100)||((*n)<=-100)){// n< 100000
     *n/=1000.0;
     *color_letra=MAP_S_MV_AMARILLO;
     if(((*n)>=100)||((*n)<=-100)){// n< 100000000
      aux=*n;
      *n=aux;
      if(((*n)>=100)||((*n)<=-100)){// n< 100000000
       *n/=1000.0;
      }
      *color_letra=MAP_S_MV_AZUL_CLARO;
     }
    }
   }
   else{// n<100
    *color_letra=MAP_S_MV_GRIS_CLARO;
   }

   return 0;
}

/* Actualiza los valores de los niveles */
int MAP_S_MV_actualiza_valores_niveles(struct MAP_S_MV_PANTALLA *pant)
{
   int i,j,i_pos,k,inicio,escala,iu;
   MAP_S_DATO *d;
   struct MAP_S_MV_CUADRO *cuad;
   struct MAP_S_MV_NIVELES *niv;

   cuad=&(pant->c);
   niv=&(cuad->niv);
   if(niv->actualiza==0) return 0;// no actualiza
   i=cuad->var.ind;
   if(i<pant->lv.n_var) d=pant->lv.var[i].v;
   else                 d=pant->lv.var[0].v;
   // niveles
   niv->i_niv_min=niv->n_niv-d->ep->nivel;
   if(d->ep->nivel>=15) k=1;// desborde de niveles
   else                 k=0;
   inicio=cuad->ind.i_p_inicio;
   for(i=niv->i_niv_min,j=0;i<niv->n_niv;i++,j++){
    niv->niv[i].x_r=niv->x_r+(j*3);
    i_pos=inicio>>3;
    if(niv->niv[i].tam>128){
     escala=niv->niv[i].tam>>7;// escala=niv->niv[i].tam/128
     i_pos/=escala;
    }
    if(niv->niv[i].tam_b==1) i_pos&=0xf;
    else if(niv->niv[i].tam_b==2) i_pos&=0x7;
    else if(niv->niv[i].tam_b==4) i_pos&=0x3;
    else if(niv->niv[i].tam_b==8) i_pos&=0x1;
    niv->niv[i].y_b=niv->y_r+1+(i_pos*niv->niv[i].tam_b);
    niv->niv[i].i_pos=i_pos;
    iu=niv->n_niv-1;
    if(inicio==0) niv->niv[i].inicial=1;
    else          niv->niv[i].inicial=0;
    if((inicio+8)>=niv->niv[iu].tam) niv->niv[i].final=1;
    else                             niv->niv[i].final=0;

    if(inicio!=0){
     if((inicio&niv->niv[i].masc)==0) niv->niv[i].m_inicial=1;
     else                             niv->niv[i].m_inicial=0;
    }
    else                              niv->niv[i].m_inicial=0;
    if((inicio+8)<niv->niv[iu].tam){
     if(((inicio+8)&niv->niv[i].masc)==0) niv->niv[i].m_final=1;
     else                                 niv->niv[i].m_final=0;
    }
    else                                  niv->niv[i].m_final=0;

    niv->niv[i].desb=0;
    if(k&&(j==12)) niv->niv[i].desb=1;
   }

   return 0;
}






/* Actualiza todos los valores del cuadro */
int MAP_S_MV_actualiza_valores_cuadro(struct MAP_S_MV_PANTALLA *pant)
{
   int i,j,i_aux,k,aux;
   int inicio,inicio_bloque;
   //unsigned int masc;
   int escala;
   unsigned int spc_dato,spc_dir,dir,dir2;
   int color_letra,color_fondo;
   long double n;
   MAP_S_DATO *d;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;
   struct MAP_S_MV_CUADRO *cuad;
   struct MAP_S_MV_NIVELES *niv;

   cuad=&(pant->c);
   niv=&(cuad->niv);
   if(cuad->actualiza==0) return 0;// no actualiza
   if(cuad->imprime_todo==1){// inicia ¡ndices
    cuad->ind.i_b_inicio=0;
    cuad->ind.i_b_fin=cuad->n_x-1;
    cuad->ind.i_p_inicio=0;
    cuad->ind.i_p_fin=7;
   }
   i=cuad->var.ind;
   if(i<pant->lv.n_var) d=pant->lv.var[i].v;
   else                 d=pant->lv.var[0].v;
   i=cuad->niv.n_niv-1;
   if(i>=0) ep_principal=cuad->niv.niv[i].ep;
   else     ep_principal=cuad->niv.niv[0].ep;
   // calcula cuadro
   inicio=cuad->ind.i_p_inicio;
   inicio_bloque=cuad->ind.i_b_inicio;
   MAP_S_calcula_distribucion_compleja(d->ep,ep_principal,&spc_dato,&spc_dir);
   MAP_S_calcula_dir_distribucion_compleja_de_var(d,&dir2);
   spc_dir|=dir2;
   for(i=0;i<cuad->n_x;i++){
    k=i+inicio_bloque;
    for(j=0;j<8;j++){
     dir=(j+inicio)*d->ep->tam_operacion;
     i_aux=i*8+j;
     if(i_aux>=cuad->n_num) continue;
     if(k>=ep_principal->map->bloque){
      cuad->num[i_aux].no_sel=1;// no selecciona
      continue;
     }
     if((spc_dato|spc_dir)!=(spc_dato|dir)){
      cuad->num[i_aux].no_sel=1;// no selecciona
      continue;
     }
     cuad->num[i_aux].no_sel=0;// selecciona
     if(d->rr&MAP_S_PUNTO_FIJO){
      n=MAP_lee_flotante128_en_serie(ep_principal->map,k,dir,d->d);
     }
     else{
      n=MAP_flot_d_lee_en_serie(ep_principal->map,k,dir,dir,
                                                  d->exponente,d->mantisa);
      // n=MAP_lee_flotante128_en_serie(ep_principal->map,k,dir,d->exponente);
     }
     MAP_S_MV_calcula_numero_de_cuadro(&n,&color_letra);
     color_fondo=pant->color_fondo;
     if(vg_detecta_resultados_incorrectos){
      if(d->rr&MAP_S_PUNTO_FIJO){
//       if(d->desborde!=NULL){
//        aux=MAP_lee_flotante128_en_serie(ep_principal->map,k,dir,d->desborde);
//        if(aux) color_fondo=MAP_S_MV_FONDO_AZUL;
//       }
//       else color_fondo=MAP_S_MV_FONDO_GRIS;
      }
      else{
//       if(d->f_error!=NULL){
//        aux=MAP_lee_flotante128_en_serie(ep_principal->map,k,dir,d->f_error);
//        if(aux) color_fondo=MAP_S_MV_FONDO_AZUL;
//       }
//       else color_fondo=MAP_S_MV_FONDO_GRIS;
      }
     }

     cuad->num[i_aux].n=n;
     cuad->num[i_aux].color_letra=color_letra;
     cuad->num[i_aux].color_fondo=color_fondo;
    }
   }
   // marcos
   i=cuad->niv.n_niv-1;
   if(cuad->ind.i_b_inicio==0) cuad->l_der=1;
   else                        cuad->l_der=0;
   if(cuad->ind.i_p_inicio==0) cuad->l_sup=1;
   else                        cuad->l_sup=0;
   if(cuad->ind.i_b_fin>=(cuad->cantidad_de_palabras-1)) cuad->l_izq=1;
   else                                                  cuad->l_izq=0;
   if(cuad->ind.i_p_fin>=(cuad->niv.niv[i].tam-1)) cuad->l_inf=1;
   else                                            cuad->l_inf=0;
   // niveles
   MAP_S_MV_actualiza_valores_niveles(pant);

   return 0;
}

/**/
int MAP_S_MV_imprime_cadena(const char *cad, int max)
{
   int i,tam;

   tam=strlen(cad);
   for(i=tam;i<max;i++) cprintf(" ");
   cprintf("%s",cad);

   return 0;
}

/*********************************************************
                     IMPRIME
**********************************************************/
int MAP_S_MV_imprime(struct MAP_S_MV_PANTALLA *pant)
{
   int i,j,aux,i_aux,ind,iu;
   int k,q,cont;
   int pos_x_nivel,valor_de_desborde_nivel;
   char cad[81];
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;
   struct MAP_S_MV_CUADRO *cuad;
   struct MAP_S_MV_NIVELES *niv;
   struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS *lsig;

   if(pant->actualiza){
    textbackground(pant->color_fondo);
    clrscr();
    textcolor(pant->color_letra1);
    gotoxy(pant->pos_tex_x,pant->pos_tex_y);
    cprintf("%s",pant->cad_titulo);
    textcolor(pant->color_letra5);
    gotoxy(pant->pos_tex_x,pant->pos_tex_y+1);
    cprintf("%s",pant->cad_bloque);
    gotoxy(pant->pos_tex_x,pant->pos_tex_y+2);
    cprintf("%s",pant->cad_dc);
    gotoxy(pant->pos_tex_x,pant->pos_tex_y+3);
    cprintf("%s",pant->cad_variables);
    //operaci¢n
    textcolor(pant->color_letra1);
    gotoxy(pant->op.x,pant->op.y);
    cprintf("Operaci¢n:");
    // cuadro
    textcolor(pant->color_letra1);
    gotoxy(pant->c.pos_cad_var_x,pant->c.pos_cad_var_y);
    cprintf("%s",pant->c.cad_var);
   }
   // operaci¢n
   op=&(pant->op);
   if(op->actualiza){
    int cont_var,cont_num;// contadores
    
    textbackground(1);
    if(op->ind<op->n_o) ind=op->ind;
    else                ind=0;
    textcolor(pant->color_letra6);
    gotoxy(pant->op.x+11,pant->op.y);
    cprintf(" %s",op->o[ind].cad);
    //(
    textcolor(pant->color_letra1);
    cprintf("(");
    textcolor(pant->color_letra3);
    for(i=cont_var=cont_num=0;i<op->o[ind].n_orden;i++){
     if(op->o[ind].orden[i]==MAP_S_MV_ORDEN_VARIABLE){
      if(cont_var<op->o[ind].n_var){
       aux=op->o[ind].var[cont_var].ind;
       if(aux<pant->lv.n_var){
        MAP_S_MV_imprime_cadena(pant->lv.var[aux].cad,
                                  op->o[ind].var[cont_var].max);
       }
       else MAP_S_MV_imprime_cadena("Y",op->o[ind].var[cont_var].max);
      }
      else MAP_S_MV_imprime_cadena("X",op->o[ind].var[cont_var].max);
      cont_var++;
     }
     else{// MAP_S_MV_ORDEN_NUMERO
      if(cont_num<op->o[ind].n_num){
       if(op->o[ind].ind_num==cont_num) textcolor(MAP_S_MV_ROJO_CLARO);
       else                             textcolor(MAP_S_MV_VERDE_CLARO);
       sig=op->o[ind].num[cont_num].sig;
       if(sig!=NULL){
        j=op->o[ind].num[cont_num].cont;
        cad[j]='\0';
        j--;
        while((sig!=NULL)&&(j>=0)){
         cad[j]=sig->car;
         j--;
         sig=sig->sig;
        }
        MAP_S_MV_imprime_cadena(cad,op->o[ind].num[cont_num].max);
       }
       else MAP_S_MV_imprime_cadena("",op->o[ind].num[cont_num].max);
      }
      else MAP_S_MV_imprime_cadena("X",op->o[ind].num[cont_num].max);
      op->o[ind].num[cont_num].x=wherex();
      cont_num++;
     }
     if((i+1)<op->o[ind].n_orden){
      textcolor(pant->color_letra1);
      cprintf(",");
      textcolor(pant->color_letra3);
     }
    }
    //)
    textcolor(pant->color_letra1);
    cprintf(");");
    textcolor(pant->color_letra6);
    cprintf(" niv:%d",op->ep_actual->nivel);
    j=wherex(); for(i=j;i<80;i++) cprintf(" ");
    textbackground(pant->color_fondo);
   }
   // cuadro
   cuad=&(pant->c);
   if(cuad->n_x==8) pos_x_nivel=0;
   else             pos_x_nivel=32;
   if(cuad->n_x==8) valor_de_desborde_nivel=4;
   else             valor_de_desborde_nivel=14;
   if(cuad->imprime_todo){
    gotoxy(cuad->pos_cad_var_x+18,cuad->pos_cad_var_y);
    textcolor(pant->color_letra3);
    aux=cuad->var.ind;
    cprintf(" %s",pant->lv.var[aux].cad);
   }
   if(cuad->actualiza){
    for(i=0;i<cuad->n_x;i++){
     for(j=0;j<cuad->n_y;j++){
      i_aux=i*8+j;
      cad[0]='\0';
      if(cuad->num[i_aux].no_sel==0){
       sprintf(cad,"%2.3f",cuad->num[i_aux].n);
      }
      textbackground(cuad->num[i_aux].color_fondo);
      textcolor(cuad->num[i_aux].color_letra);
      gotoxy(cuad->num[i_aux].x_r-6,cuad->num[i_aux].y_r);
      MAP_S_MV_imprime_cadena(cad,7);
     }
    }
    textbackground(pant->color_fondo);
    // marcos
    textcolor(pant->color_letra4);
    gotoxy(cuad->x+1,cuad->y);
    for(i=0;i<(63-pos_x_nivel);i++){
     if(cuad->l_sup) cprintf("Ä");
     else            cprintf(" ");
    }
    gotoxy(cuad->x+1,cuad->y+17);
    for(i=0;i<(63-pos_x_nivel);i++){
     if(cuad->l_inf) cprintf("Ä");
     else            cprintf(" ");
    }
    if(cuad->l_izq!=cuad->l_izq2)
     for(i=0;i<16;i++){
      gotoxy(cuad->x,cuad->y+1+i);
      if(cuad->l_izq) cprintf("³");
      else            cprintf(" ");
     }
    cuad->l_izq2=cuad->l_izq;
    if(cuad->l_der!=cuad->l_der2)
     for(i=0;i<16;i++){
      gotoxy(cuad->x+64-pos_x_nivel,cuad->y+1+i);
      if(cuad->l_der) cprintf("³");
      else            cprintf(" ");
     }
    cuad->l_der2=cuad->l_der;
    //¿ Ú À Ù
    if(cuad->l_izq){
     gotoxy(cuad->x,cuad->y);
     if(cuad->l_sup) cprintf("Ú");
     else            cprintf("³");
     gotoxy(cuad->x,cuad->y+17);
     if(cuad->l_inf) cprintf("À");
     else            cprintf("³");
    }
    else{
     gotoxy(cuad->x,cuad->y);
     if(cuad->l_sup) cprintf("Ä");
     else            cprintf(" ");
     gotoxy(cuad->x,cuad->y+17);
     if(cuad->l_inf) cprintf("Ä");
     else            cprintf(" ");
    }

    if(cuad->l_der){
     gotoxy(cuad->x+64-pos_x_nivel,cuad->y);
     if(cuad->l_sup) cprintf("¿");
     else            cprintf("³");
     gotoxy(cuad->x+64-pos_x_nivel,cuad->y+17);
     if(cuad->l_inf) cprintf("Ù");
     else            cprintf("³");
    }
    else{
     gotoxy(cuad->x+64-pos_x_nivel,cuad->y);
     if(cuad->l_sup) cprintf("Ä");
     else            cprintf(" ");
     gotoxy(cuad->x+64-pos_x_nivel,cuad->y+17);
     if(cuad->l_inf) cprintf("Ä");
     else            cprintf(" ");
    }
    // ¡ndices
    textcolor(pant->color_letra2);
    gotoxy(cuad->ind.pos_b_i_x,cuad->ind.pos_b_i_y);
    cprintf("%4d",cuad->ind.i_b_inicio);
    gotoxy(cuad->ind.pos_b_f_x,cuad->ind.pos_b_f_y);
    cprintf("%4d",cuad->ind.i_b_fin);
    gotoxy(cuad->ind.pos_p_i_x,cuad->ind.pos_p_i_y);
    cprintf("%5d",cuad->ind.i_p_inicio);
    gotoxy(cuad->ind.pos_p_f_x,cuad->ind.pos_p_f_y);
    cprintf("%5d",cuad->ind.i_p_fin);
   }
   // niveles
   niv=&(cuad->niv);
   if(niv->actualiza){
    for(i=niv->i_niv_min,j=0;j<valor_de_desborde_nivel;i++,j++){
     if(i<niv->n_niv){// se imprime nivel
      iu=i;
      if(niv->n_niv>valor_de_desborde_nivel){
       if(j==(valor_de_desborde_nivel-1)) iu=niv->n_niv-1;
      }
      if(cuad->imprime_todo){
       if(niv->niv[i].desb){
        for(k=0;k<18;k++){
         gotoxy(niv->niv[niv->i_niv_min].x_r+j*3,niv->y_r+k);
         cprintf("..");
        }
        continue;
       }
       if(niv->niv[iu].tam_b==16){
        for(k=0;k<17;k++){
         gotoxy(niv->niv[i].x_r,niv->y_r+k);
         if(k&((niv->niv[iu].tam<<1)-1)){
          textcolor(niv->niv[iu].color);
          cprintf("°");
          textcolor(pant->color_letra4);
          cprintf("º");
         }
         else{
          if(k!=16){
           textcolor(pant->color_letra4);
           cprintf("Í¹");
          }
          else{
           textcolor(pant->color_letra4);
           cprintf(" º");
          }
         }
        }
       }
       else{
        for(k=0;k<17;k++){
         gotoxy(niv->niv[i].x_r+1,niv->y_r+k);
         textcolor(pant->color_letra4);
         cprintf("º");
        }
       }
      }
      if(niv->niv[i].desb){
       for(k=0;k<18;k++){
        gotoxy(niv->niv[niv->i_niv_min].x_r+j*3,niv->y_r+k);
        cprintf("..");
       }
       continue;
      }
      if(niv->niv[iu].tam_b<16){// barra de desplazamiento
       for(k=cont=q=0;k<16;k++){
        gotoxy(niv->niv[i].x_r,niv->y_r+1+k);
        if((niv->y_r+1+k)==niv->niv[iu].y_b) q=1;
        if(q){
         textcolor(niv->niv[iu].color);
         cprintf("°");
         cont++;
         if(cont>=niv->niv[iu].tam_b) q=0;
        }
        else{
         cprintf(" ");
        }
       }
      }
      textcolor(pant->color_letra4);
      gotoxy(niv->niv[i].x_r,niv->y_r);
    
      if(niv->niv[iu].inicial)        cprintf("Í»");
      else if(niv->niv[iu].m_inicial) cprintf("Í¹");
      else                            cprintf(" º");
      gotoxy(niv->niv[i].x_r,niv->y_r+17);
      if(niv->niv[iu].final)        cprintf("Í¼");
      else if(niv->niv[iu].m_final) cprintf("Í¹");
      else                          cprintf(" º");
     }
     else{// completa con espacios
      if(cuad->imprime_todo){
       for(k=0;k<18;k++){
        gotoxy(niv->niv[niv->i_niv_min].x_r+j*3,niv->y_r+k);
        cprintf("  ");
       }
      }
     }
    }
   }
   //lista de operaciones ejecutadas
   if(pant->l.actualiza){
    if(pant->l.sig!=NULL){
     textbackground(pant->l.color_fondo);
     textcolor(pant->l.color);
     cad[0]='\0';
     lsig=pant->l.sig;
     i=pant->l.cont-1;
     while(lsig!=NULL){
      if((pant->l.ind)==i){
       strcpy(cad,lsig->cad);
       break;
      }
      lsig=lsig->sig;
      i--;
     }
     gotoxy(pant->l.x,pant->l.y);
     cprintf("%s",cad);
     j=wherex(); for(i=j;i<70;i++) cprintf(" ");
     textbackground(pant->color_fondo);
    }
   }
   // ubica el cursor
   if(op->ind<op->n_o) ind=op->ind;
   else                ind=0;
   if(op->o[ind].n_num>=0){
    i=op->o[ind].ind_num;
    j=op->o[ind].num[i].x-1;
    if(j<1) j=1;
    if(j>79) j=79;
    gotoxy(j,op->y);
   }
   // desactiva todo
   pant->actualiza=0;
   op->actualiza=0;
   cuad->imprime_todo=0;
   cuad->actualiza=0;
   niv->actualiza=0;
   pant->l.actualiza=0;

   return 0;
}

/* Teclado */
/*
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
*/

/**/
int MAP_S_MV_lee_caracter()
{
   char c;

   c=getch();
   if(c==27) return 27;
   while(kbhit()){
    c=getch();
    if(c==27) return 27;
   }
   if(c==0){
    c=getch();
    if(c==77) return MAP_S_MV_TEC_DERECHA;
    else if(c==75) return MAP_S_MV_TEC_IZQUIERDA;
    else if(c==80) return MAP_S_MV_TEC_ABAJO;
    else if(c==72) return MAP_S_MV_TEC_ARRIBA;
    else if(c==73) return MAP_S_MV_TEC_RETROCEDE_PAGINA;
    else if(c==81) return MAP_S_MV_TEC_AVANZA_PAGINA;
    else if(c==71) return MAP_S_MV_TEC_INICIO;
    else if(c==79) return MAP_S_MV_TEC_FIN;
    else if(c==82) return MAP_S_MV_TEC_INSERT;
    else if(c==83) return MAP_S_MV_TEC_SUPR;
    
    else if(c==59) return MAP_S_MV_TEC_F1;
    else if(c==60) return MAP_S_MV_TEC_F2;
    else if(c==61) return MAP_S_MV_TEC_F3;
    else if(c==62) return MAP_S_MV_TEC_F4;
    else if(c==63) return MAP_S_MV_TEC_F5;
    else if(c==64) return MAP_S_MV_TEC_F6;
    else if(c==65) return MAP_S_MV_TEC_F7;
    else if(c==66) return MAP_S_MV_TEC_F8;
    else if(c==67) return MAP_S_MV_TEC_F9;
   }

   return c;
}

int MAP_S_MV_caracter_cursor(int car)
{
   if(car==MAP_S_MV_TEC_IZQUIERDA) return 1;
   if(car==MAP_S_MV_TEC_DERECHA) return 1;
   if(car==MAP_S_MV_TEC_ARRIBA) return 1;
   if(car==MAP_S_MV_TEC_ABAJO) return 1;

   return 0;
}

int MAP_S_MV_caracter_pagina(int car)
{
   if(car==MAP_S_MV_TEC_RETROCEDE_PAGINA) return 1;
   if(car==MAP_S_MV_TEC_AVANZA_PAGINA) return 1;

   return 0;
}

int MAP_S_MV_caracter_inicio_fin(int car)
{
   if(car==MAP_S_MV_TEC_INICIO) return 1;
   if(car==MAP_S_MV_TEC_FIN) return 1;

   return 0;
}

int MAP_S_MV_caracter_supr(int car)
{
   if(car==MAP_S_MV_TEC_SUPR) return 1;

   return 0;
}

int MAP_S_MV_caracter_numero(int car)
{
   if((car>=48)&&(car<=57)) return 1;
   if(car=='-') return 1;
   if(car=='+') return 1;
   if(car=='.') return 1;

   return 0;
}

int MAP_S_MV_caracter_signo(int car)
{
   if(car=='-') return 1;
   if(car=='+') return 1;

   return 0;
}

int MAP_S_MV_caracter_punto(int car)
{
   if(car=='.') return 1;

   return 0;
}

int MAP_S_MV_caracter_entrar(int car)
{
   if(car==13) return 1;

   return 0;
}

int MAP_S_MV_caracter_insertar(int car)
{
   if(car==MAP_S_MV_TEC_INSERT) return 1;

   return 0;
}

int MAP_S_MV_caracter_espacio(int car)
{
   if(car==' ') return 1;

   return 0;
}

int MAP_S_MV_caracter_para_operacion(int car)
{
   if(car=='a') return 1;
   if(car=='s') return 1;
   if(car=='d') return 1;
   if(car=='f') return 1;
   if(car=='A') return 1;
   if(car=='S') return 1;
   if(car=='D') return 1;
   if(car=='F') return 1;

   if(car=='q') return 1;
   if(car=='w') return 1;
   if(car=='e') return 1;
   if(car=='r') return 1;
   if(car=='Q') return 1;
   if(car=='W') return 1;
   if(car=='E') return 1;
   if(car=='R') return 1;

   return 0;
}

int MAP_S_MV_cambia_variable_arriba(struct MAP_S_MV_PANTALLA *pant, int pos)
{
   int i,n_var;
   struct MAP_S_MV_OPERACIONES *op;

   op=&(pant->op);
   i=op->ind;
   if(pos<op->o[i].n_var){
    n_var=pant->lv.n_var;
    (op->o[i].var[pos].ind)++;
    if(op->o[i].var[pos].ind>=n_var){
     (op->o[i].var[pos].ind)--;
     return 1;// no se modifica
    }
   }
   else return 1;// no se modifica

   return 0;
}

int MAP_S_MV_cambia_variable_abajo(struct MAP_S_MV_PANTALLA *pant, int pos)
{
   int i;
   struct MAP_S_MV_OPERACIONES *op;

   op=&(pant->op);
   i=op->ind;
   if(pos<op->o[i].n_var){
    (op->o[i].var[pos].ind)--;
    if(op->o[i].var[pos].ind<0){
     op->o[i].var[pos].ind=0;
     return 1;// no se modifica
    }
   }
   else return 1;// no se modifica

   return 0;
}

int MAP_S_MV_agrega_signo(struct MAP_S_MV_PANTALLA *pant, char car)
{
   int ind,ind_num;
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;

   op=&(pant->op);
   ind=op->ind;
   if(op->o[ind].n_num==0) return 1;
   
   ind_num=op->o[ind].ind_num;
   if((op->o[ind].num[ind_num].tipo==3)&&(car=='-')) return 1;// positivo
   if(op->o[ind].num[ind_num].sig!=NULL) return 1;// tiene que ser el primero
   if((op->o[ind].num[ind_num].cont+1)>=(op->o[ind].num[ind_num].max)) return 1;
   sig=calloc(1,sizeof(struct MAP_S_MV_PILA_DE_NUMEROS));
   if(sig==NULL) return 2;
   sig->car=car;
   sig->sig=op->o[ind].num[ind_num].sig;
   op->o[ind].num[ind_num].sig=sig;
   (op->o[ind].num[ind_num].cont)++;

   return 0;
}

int MAP_S_MV_agrega_punto(struct MAP_S_MV_PANTALLA *pant, char car)
{
   int ind,ind_num,tipo;
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;

   op=&(pant->op);
   ind=op->ind;
   if(op->o[ind].n_num==0) return 1;
   
   ind_num=op->o[ind].ind_num;
   tipo=op->o[ind].num[ind_num].tipo;
   if((tipo==3)||(tipo==1)) return 1;// tiene que ser entero
   if((op->o[ind].num[ind_num].cont+1)>=(op->o[ind].num[ind_num].max)) return 1;
   sig=calloc(1,sizeof(struct MAP_S_MV_PILA_DE_NUMEROS));
   if(sig==NULL) return 2;
   sig->car=car;
   sig->sig=op->o[ind].num[ind_num].sig;
   op->o[ind].num[ind_num].sig=sig;
   (op->o[ind].num[ind_num].cont)++;

   return 0;
}

long double MAP_S_MV_calcula_valor_de_numero(
                                    struct MAP_S_MV_PILA_DE_NUMEROS *sig,
                                    int cont)// n£mero de caracteres
{
   int j;
   char cad[80];
   char *bp;
   long double val;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig_aux;

   cad[0]='\0';
   sig_aux=sig;
   j=cont;
   cad[j]='\0';
   j--;
   while((sig_aux!=NULL)&&(j>=0)){
    cad[j]=sig_aux->car;
    j--;
    sig_aux=sig_aux->sig;
   }
   val=_strtold(cad,&bp);

   return val;
}

int MAP_S_MV_agrega_numero(struct MAP_S_MV_PANTALLA *pant, char car)
{
   int ind,ind_num;
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;

   op=&(pant->op);
   ind=op->ind;
   if(op->o[ind].n_num==0) return 1;
   
   ind_num=op->o[ind].ind_num;
   if((op->o[ind].num[ind_num].cont+1)>=(op->o[ind].num[ind_num].max)) return 1;
   sig=calloc(1,sizeof(struct MAP_S_MV_PILA_DE_NUMEROS));
   if(sig==NULL) return 2;
   sig->car=car;
   sig->sig=op->o[ind].num[ind_num].sig;
   op->o[ind].num[ind_num].sig=sig;
   (op->o[ind].num[ind_num].cont)++;
   op->o[ind].num[ind_num].val=MAP_S_MV_calcula_valor_de_numero(sig,
                                          op->o[ind].num[ind_num].cont);

   return 0;
}

int MAP_S_MV_quita_numero(struct MAP_S_MV_PANTALLA *pant)
{
   int ind,ind_num;
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;

   op=&(pant->op);
   ind=op->ind;
   if(op->o[ind].n_num==0) return 1;
   
   ind_num=op->o[ind].ind_num;
   if(op->o[ind].num[ind_num].cont==0) return 1;
   if(op->o[ind].num[ind_num].sig==NULL) return 1;
   sig=op->o[ind].num[ind_num].sig->sig;
   free(op->o[ind].num[ind_num].sig);
   op->o[ind].num[ind_num].sig=sig;
   (op->o[ind].num[ind_num].cont)--;
   op->o[ind].num[ind_num].val=MAP_S_MV_calcula_valor_de_numero(sig,
                                          op->o[ind].num[ind_num].cont);

   return 0;
}

int MAP_S_MV_cambia_indice_de_numero(struct MAP_S_MV_PANTALLA *pant)
{
   int ind;
   struct MAP_S_MV_OPERACIONES *op;

   op=&(pant->op);
   ind=op->ind;
   if(op->o[ind].n_num<=1) return 1;
   
   (op->o[ind].ind_num)++;
   if(op->o[ind].ind_num>=op->o[ind].n_num){
    op->o[ind].ind_num=0;
   }

   return 0;
}

/*
struct MAP_S_MV_VAR_Y_NUM{
        MAP_S_DATO *v1;
        MAP_S_DATO *v2;
        MAP_S_DATO *v3;
        long double *n1;
        long double *n2;
        long double *n3;
};
*/

int MAP_S_MV_ejecuta_operacion_calcula_var_y_num(
         struct MAP_S_MV_PANTALLA *pant,
         struct MAP_S_MV_OPERACION *o,
         struct MAP_S_MV_VAR_Y_NUM *vyn)
{
   int i,ind_var;

   i=0;
   if(i<o->n_var){
    ind_var=o->var[i].ind;
    if(ind_var<pant->lv.n_var) vyn->v1=pant->lv.var[ind_var].v;
    else                       vyn->v1=NULL;
   }
   else vyn->v1=NULL;
   i++;
   if(i<o->n_var){
    ind_var=o->var[i].ind;
    if(ind_var<pant->lv.n_var) vyn->v2=pant->lv.var[ind_var].v;
    else                       vyn->v2=NULL;
   }
   else vyn->v2=NULL;
   i++;
   if(i<o->n_var){
    ind_var=o->var[i].ind;
    if(ind_var<pant->lv.n_var) vyn->v3=pant->lv.var[ind_var].v;
    else                       vyn->v3=NULL;
   }
   else vyn->v3=NULL;
   
   i=0;
   if(i<o->n_num){
    vyn->n1=&(o->num[i].val);
   }
   else vyn->n1=NULL;
   i++;
   if(i<o->n_num){
    vyn->n2=&(o->num[i].val);
   }
   else vyn->n2=NULL;
   i++;
   if(i<o->n_num){
    vyn->n3=&(o->num[i].val);
   }
   else vyn->n3=NULL;

   return 0;
}

/*
int MAP_S_suma(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
int MAP_S_resta(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_multiplicacion(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_division(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
//int MAP_S_raiz_cuadrada(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
int MAP_S_asig_ent(MAP_S_DATO *a, long long int numero);
int MAP_S_asig_flot(MAP_S_DATO *a, long double numero);

// serie
int MAP_S_asig_flot_serie(MAP_S_DATO *a, long double numero, int indice);
//long double MAP_S_lee_flot_serie(MAP_S_DATO *a, int indice);

// selecci¢n del arreglo
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_busca_nivel(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_inf,// nivel inferior
           int nivel)// nivel

int MAP_S_cambia_dc_ci(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           int control)// configuraci¢n de control de ¡ndice
                       // MAP_S_SCI_E: 0//por elemento de procesamiento
                       // MAP_S_SCI_V: 1//por variable

int MAP_S_cambia_dc_fs(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int dc_sel)                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC:    1// selecciona todo
                                      //MAP_NO_SEL_DC: 0// selecciona uno

int MAP_S_cambia_dc_fi(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int i_sel)                 // configuraci¢n de ¡ndice

int MAP_S_cambia_indice_de_variable(
                          int nivel,
                          MAP_S_DATO *d,// variable a configurar
                          int i_sel)    // configuraci¢n de ¡ndice

*/

/* Imprime en otra cadena */
int MAP_S_MV_imprime_cadena_en_cad(char *cad_s,const char *cad, int max)
{
   int i,tam;

   cad_s[0]='\0';
   tam=strlen(cad);
   for(i=tam;i<max;i++) strcat(cad_s," ");
   strcat(cad_s,cad);

   return 0;
}

int MAP_S_MV_imprime_operacion(struct MAP_S_MV_PANTALLA *pant, char *cad)
{
   int i,j;
   int cont_var,cont_num;// contadores
   int aux;
   int ind;
   char cad_aux[81],cad_aux2[81];
   struct MAP_S_MV_OPERACIONES *op;
   struct MAP_S_MV_PILA_DE_NUMEROS *sig;

   // operaci¢n
   op=&(pant->op);
    
   if(op->ind<op->n_o) ind=op->ind;
   else                ind=0;
   cad[0]='\0';
   
   sprintf(cad_aux,"op%4d> %s",pant->l.cont,op->o[ind].cad);
   strcat(cad,cad_aux);
   //(
   sprintf(cad_aux,"(");
   strcat(cad,cad_aux);
   for(i=cont_var=cont_num=0;i<op->o[ind].n_orden;i++){
    if(op->o[ind].orden[i]==MAP_S_MV_ORDEN_VARIABLE){
     if(cont_var<op->o[ind].n_var){
      aux=op->o[ind].var[cont_var].ind;
      if(aux<pant->lv.n_var){
       MAP_S_MV_imprime_cadena_en_cad(cad_aux,pant->lv.var[aux].cad,
                                       op->o[ind].var[cont_var].max);
       strcat(cad,cad_aux);                                
      }
      else{
       MAP_S_MV_imprime_cadena_en_cad(cad_aux,"Y",op->o[ind].var[cont_var].max);
       strcat(cad,cad_aux);
      }
     }
     else{
      MAP_S_MV_imprime_cadena_en_cad(cad_aux,"X",op->o[ind].var[cont_var].max);
      strcat(cad,cad_aux);
     }
     cont_var++;
    }
    else{// MAP_S_MV_ORDEN_NUMERO
     if(cont_num<op->o[ind].n_num){
      sig=op->o[ind].num[cont_num].sig;
      if(sig!=NULL){
       j=op->o[ind].num[cont_num].cont;
       cad_aux[j]='\0';
       j--;
       while((sig!=NULL)&&(j>=0)){
        cad_aux[j]=sig->car;
        j--;
        sig=sig->sig;
       }
       MAP_S_MV_imprime_cadena_en_cad(cad_aux2,cad_aux,op->o[ind].num[cont_num].max);
       strcat(cad,cad_aux2);
      }
      else{
       MAP_S_MV_imprime_cadena_en_cad(cad_aux,"",op->o[ind].num[cont_num].max);
       strcat(cad,cad_aux);
      }
     }
     else{
      MAP_S_MV_imprime_cadena_en_cad(cad_aux,"X",op->o[ind].num[cont_num].max);
      strcat(cad,cad_aux);
     }
     cont_num++;
    }
    if((i+1)<op->o[ind].n_orden){
     sprintf(cad_aux,",");
     strcat(cad,cad_aux);
    }
   }
   //)
   sprintf(cad_aux,")");
   strcat(cad,cad_aux);

   return 0;
}

/* Operaci¢n realizada por el micro, en serie */
long double MAP_S_MV_ejecuta_operacion_binaria_micro(
                                   int tipo,
                                   long double a,
                                   long double b)
{
   long double aux;
   long long int _aux,_a,_b;

   if(tipo==MAP_S_MV_SUMA){
    aux=a+b;
   }
   else if(tipo==MAP_S_MV_RESTA){
    aux=a-b;
   }
   else if(tipo==MAP_S_MV_MULTIPLICACION){
    aux=a*b;
   }
   else if(tipo==MAP_S_MV_DIVISION){
    if(b!=0.0) aux=a/b;
    else aux=0.0;// error
   }
   else if(tipo==MAP_S_MV_RAIZ_CUADRADA){
    if(a>=0.0) aux=sqrt(a);
    else aux=0.0;// error
   }
   else if(tipo==MAP_S_MV_OR){
    _a=a;
    _b=b;
    _aux=_a|_b;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_AND){
    _a=a;
    _b=b;
    _aux=_a&_b;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_XOR){
    _a=a;
    _b=b;
    _aux=_a^_b;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_NAND){
    _a=a;
    _b=b;
    _aux=~(_a&_b);
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_NOR){
    _a=a;
    _b=b;
    _aux=~(_a|_b);
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_XNOR){
    _a=a;
    _b=b;
    _aux=~(_a^_b);
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_NOT){
    _a=a;
    _aux=~_a;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_INCREMENTO){
    _a=a;
    _aux=_a++;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_DECREMENTO){
    _a=a;
    _aux=_a--;
    aux=_aux;
   }
   else if(tipo==MAP_S_MV_IGUAL){
    aux=a==b;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MENOR){
    aux=a<b;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MAYOR){
    aux=a>b;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MENOR_O_IGUAL){
    aux=a<=b;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MAYOR_O_IGUAL){
    aux=a>=b;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MAYOR_O_IGUAL_QUE_CERO){
    aux=a>=0.0;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_MENOR_O_IGUAL_QUE_CERO){
    aux=a<=0.0;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_POSITIVO){
    aux=a>0.0;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_NEGATIVO){
    aux=a<0.0;
    if(aux) aux=-1;
   }
   else if(tipo==MAP_S_MV_OP_BINARIA){
    aux=MAP_S_OC_comparacion_binaria(a,b);
   }
   else if(tipo==MAP_S_MV_OP_UNARIA){
    aux=MAP_S_OC_comparacion_unaria(a);
   }
   //else if(tipo==){
   //}

   return aux;
}

/* Define la cantidad de cifras para las dos precisiones */
/*
#define MAP_S_MV_CIFRAS_P1   2
#define MAP_S_MV_CIFRAS_P2  20
*/
/* Calcula la precisi¢n de la operaci¢n ejecutada, en comparaci¢n con el micro */
long double MAP_S_MV_calcula_precision(long double a, long double b, int cifra)
{
   long double aux;

   aux=(a+b)/(long double)((long double)(2.0)*(long double)(cifra*10.0));
   
   return aux;
}

long double MAP_S_MV_calcula_precision_2(long double a, int cifra)
{
   long double aux;

   aux=a/(long double)((long double)(2.0)*(long double)(cifra*10.0));
   
   return aux;
}

/* Ejecuta la operaci¢n, por medio de el micro, y compara el resultado */
int MAP_S_MV_compara_proceso_binario(MAP_S_DATO *a,
                                     MAP_S_DATO *b,
                                     MAP_S_DATO *r,
                                     int tipo,// tipo de operaci¢n
                                     double *p1,// porcentajes
                                     double *p2,
                                     int *n1,// cuenta operaciones
                                     int *n2,
                                     int *n3)
{
   int i,j;
   int cont,cont1,cont2;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_ri/*,fd_desborde*/;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;
   unsigned int spc_dato,spc_dir,dir;
   long double ma,mb,mr,mr_micro;
   long double precision1,precision2,aux;

   if(a->ep==NULL) return 1;
   if(b->ep==NULL) return 1;
   if(r->ep==NULL) return 1;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
    else ep_p=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p=b->ep;
    else ep_p=r->ep;
   }

   if(a->rr&MAP_S_PUNTO_FIJO){
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   } else{
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
   }
   if(b->rr&MAP_S_PUNTO_FIJO){
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   } else{
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
   }
   if(r->rr&MAP_S_PUNTO_FIJO){
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   } else{
    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
   }
   if(r->rr&MAP_S_PUNTO_FIJO){
//    MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_ri);
   } else{
//    MAP_S_calcula_formato_de_dato(ep_p,r,r->f_error,&fd_ri);
   }
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // contadores de operaciones correctas
   cont1=cont2=0;
   // contador de todas las operaciones
   cont=0;
   // ejecuta y compara
   for(i=0;i<ep_principal->map->bloque;i++){
    for(j=0;j<ep_principal->map->t_p_2;j++){
     dir=j*ep_p->tam_elemento_de_procesamiento;
     if((spc_dato|spc_dir)!=(spc_dato|dir)){
      continue;
     }
     if(a->rr&MAP_S_PUNTO_FIJO){
      ma=MAP_lee_flotante128_en_serie(ep_principal->map,i,dir,&fd_a);
     } else{
      ma=MAP_flot_d_lee_en_serie(ep_principal->map,i,dir,dir,&fd_ae,&fd_am);
     }
     if(b->rr&MAP_S_PUNTO_FIJO){
      mb=MAP_lee_flotante128_en_serie(ep_principal->map,i,dir,&fd_b);
     } else{
      mb=MAP_flot_d_lee_en_serie(ep_principal->map,i,dir,dir,&fd_be,&fd_bm);
     }
     if(r->rr&MAP_S_PUNTO_FIJO){
      mr=MAP_lee_flotante128_en_serie(ep_principal->map,i,dir,&fd_r);
     } else{
      mr=MAP_flot_d_lee_en_serie(ep_principal->map,i,dir,dir,&fd_re,&fd_rm);
     }
     mr_micro=MAP_S_MV_ejecuta_operacion_binaria_micro(tipo,ma,mb);
     precision1=MAP_S_MV_calcula_precision(ma,mb,MAP_S_MV_CIFRAS_P1);
     if(precision1<0) precision1=-precision1;// positivo
     precision2=MAP_S_MV_calcula_precision(ma,mb,MAP_S_MV_CIFRAS_P2);
     if(precision2<0) precision2=-precision2;// positivo
     aux=mr-mr_micro;
     if(aux<0) aux=-aux;// positivo
     if(aux<=precision1) cont1++;
     if(aux<=precision2){
      if(vg_detecta_resultados_incorrectos){
//       MAP_asigna_flotante128_en_serie(ep_principal->map,i,dir,&fd_ri,0);
      }
      cont2++;
     }
     else{// resultados incorrecto con fondo de color
      if(vg_detecta_resultados_incorrectos){
//       MAP_asigna_flotante128_en_serie(ep_principal->map,i,dir,&fd_ri,1);
      }
     }
     cont++;
    }
   }
   *n1=cont;
   *n2=cont1;
   *n3=cont2;
   *p1=((double)cont1*(double)100.0)/((double)cont);// porcentaje 1
   *p2=((double)cont2*(double)100.0)/((double)cont);// porcentaje 2

   return 0;
}

int MAP_S_MV_compara_proceso_unario(MAP_S_DATO *a,
                                    MAP_S_DATO *r,
                                    int tipo,// tipo de operaci¢n
                                    double *p1,// porcentajes
                                    double *p2,
                                    int *n1,// cuenta operaciones
                                    int *n2,
                                    int *n3)
{
   int i,j;
   int cont,cont1,cont2;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_ri, fd_am,fd_rm,fd_ae,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;
   unsigned int spc_dato,spc_dir,dir;
   long double ma,mr,mr_micro;
   long double precision1,precision2,aux;

   if(a->ep==NULL) return 1;
   if(r->ep==NULL) return 1;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p=a->ep;
   else ep_p=r->ep;
   
   if(a->rr&MAP_S_PUNTO_FIJO){
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   } else{
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
   }
   if(r->rr&MAP_S_PUNTO_FIJO){
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
   } else{
    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
   }
   if(r->rr&MAP_S_PUNTO_FIJO){
//    MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_ri);
   } else{
//    MAP_S_calcula_formato_de_dato(ep_p,r,r->f_error,&fd_ri);
   }
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // contadores de operaciones correctas
   cont1=cont2=0;
   // contador de todas las operaciones
   cont=0;
   // ejecuta y compara
   for(i=0;i<ep_principal->map->bloque;i++){
    for(j=0;j<ep_principal->map->t_p_2;j++){
     dir=j*ep_p->tam_elemento_de_procesamiento;
     if((spc_dato|spc_dir)!=(spc_dato|dir)){
      continue;
     }
     if(a->rr&MAP_S_PUNTO_FIJO){
      ma=MAP_lee_flotante128_en_serie(ep_principal->map,i,dir,&fd_a);
     } else{
      ma=MAP_flot_d_lee_en_serie(ep_principal->map,i,dir,dir,&fd_ae,&fd_am);
     }
     if(r->rr&MAP_S_PUNTO_FIJO){
      mr=MAP_lee_flotante128_en_serie(ep_principal->map,i,dir,&fd_r);
     } else{
      mr=MAP_flot_d_lee_en_serie(ep_principal->map,i,dir,dir,&fd_re,&fd_rm);
     }
     mr_micro=MAP_S_MV_ejecuta_operacion_binaria_micro(tipo,ma,0.0);
     precision1=MAP_S_MV_calcula_precision_2(ma,MAP_S_MV_CIFRAS_P1);
     if(precision1<0) precision1=-precision1;// positivo
     precision2=MAP_S_MV_calcula_precision_2(ma,MAP_S_MV_CIFRAS_P2);
     if(precision2<0) precision2=-precision2;// positivo
     aux=mr-mr_micro;
     if(aux<0) aux=-aux;// positivo
     if(aux<=precision1) cont1++;
     if(aux<=precision2){
      if(vg_detecta_resultados_incorrectos){
//       MAP_asigna_flotante128_en_serie(ep_principal->map,i,dir,&fd_ri,0);
      }
      cont2++;
     }
     else{// resultados incorrecto con fondo de color
      if(vg_detecta_resultados_incorrectos){
//       MAP_asigna_flotante128_en_serie(ep_principal->map,i,dir,&fd_ri,1);
      }
     }
     cont++;
    }
   }
   *n1=cont;
   *n2=cont1;
   *n3=cont2;
   *p1=((double)cont1*(double)100.0)/((double)cont);// porcentaje 1
   *p2=((double)cont2*(double)100.0)/((double)cont);// porcentaje 2

   return 0;
}


int MAP_S_MV_imprime_mensaje_de_espera(char *cad)
{
   gotoxy(MAP_S_MV_POS_CUADRO_X+22,MAP_S_MV_POS_CUADRO_Y+6);
   textcolor(MAP_S_MV_ROJO_CLARO);
   cprintf("%s",cad);

   return 0;
}

/* Carga n£meros aleatorios */
/*
int MAP_S_MV_aleatorio(MAP_S_DATO *v)
{
   int i,j;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;
   unsigned int spc_dato,spc_dir,dir;
   long double num;

   if(v->ep==NULL) return MAP_S_ERROR_SIN_D;
   ep_p=v->ep;

   //MAP_S_calcula_formato_de_dato(ep_p,v,v->d,&fd_v);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // escribe
   for(i=0;i<map->bloque;i++){
    for(j=0;j<map->t_p_2;j++){
     dir=j*ep_p->tam_elemento_de_procesamiento;
     if((spc_dato|spc_dir)!=(spc_dato|dir)){
      continue;
     }
     num=random()%100000;
     num/=1000.0f;
     if(v->rr&MAP_S_PUNTO_FIJO){
      MAP_asigna_flotante128_en_serie(map,i,dir,v->d,num);
     }
     if(v->rr&MAP_S_PUNTO_FLOTANTE){
      MAP_flot_d_asigna_en_serie(map,i,dir,dir,v->exponente,v->mantisa,num);
     }
    }
   }

   return 0;
}
*/
/* Carga n£meros aleatorios */
int MAP_S_MV_aleatorio(MAP_S_DATO *v)
{
   int i,j;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;
   unsigned int spc_dato,spc_dir,dir;
   long double num;

   if(v->ep==NULL) return 1;
   ep_p=v->ep;

   //MAP_S_calcula_formato_de_dato(ep_p,v,v->d,&fd_v);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // escribe
   for(i=0;i<map->bloque;i++){
    for(j=0;j<map->t_p_2;j++){
     dir=j*ep_p->tam_elemento_de_procesamiento;
     if((spc_dato|spc_dir)!=(spc_dato|dir)){
      continue;
     }
     num=random()%100000;
     num/=1000.0f;
     if(random()%2) num=-num;
     if((random()%4)==0) num/=1000;
     if(v->rr&MAP_S_PUNTO_FIJO){
      MAP_asigna_flotante128_en_serie(map,i,dir,v->d,num);
     }
     if(v->rr&MAP_S_PUNTO_FLOTANTE){
      MAP_flot_d_asigna_en_serie(map,i,dir,dir,v->exponente,v->mantisa,num);
     }
    }
   }

   return 0;
}

/**/
int MAP_S_MV_ejecuta_operacion(struct MAP_S_MV_PANTALLA *pant)
{
   int j,i,k;
   int ind,tipo;
   char cad_aux[81];
   struct MAP_S_MV_OPERACIONES *op;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_inf;
   struct MAP_S_MV_VAR_Y_NUM vyn;
   struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS *sig;
   // para la comparaci¢n
   int n1,n2,n3;
   double p1,p2;
   int activa_comparacion;

   op=&(pant->op);
   ind=op->ind;
   vg_numero_de_instruccion=0;// contador de instrucciones
   MAP_S_MV_imprime_mensaje_de_espera("PROCESANDO ...");
   ep_inf=pant->c.niv.niv[0].ep;
   MAP_S_MV_ejecuta_operacion_calcula_var_y_num(pant,&(op->o[ind]),&vyn);
   tipo=op->o[ind].tipo;
   activa_comparacion=0;

   if(tipo==MAP_S_MV_ALEATORIO){
    j=MAP_S_MV_aleatorio(vyn.v1);
   }
   else if(tipo==MAP_S_MV_SUMA){
    j=MAP_S_suma(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_RESTA){
    j=MAP_S_resta(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MULTIPLICACION){
    j=MAP_S_multiplicacion(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_DIVISION){
    j=MAP_S_division(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_RAIZ_CUADRADA){
    j=MAP_S_raiz_cuadrada(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_OR){
    j=MAP_S_or(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_AND){
    j=MAP_S_and(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_XOR){
    j=MAP_S_xor(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_NAND){
    j=MAP_S_nand(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_NOR){
    j=MAP_S_nor(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_XNOR){
    j=MAP_S_xnor(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_NOT){
    j=MAP_S_not(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_INCREMENTO){
    j=MAP_S_incremento(vyn.v1);
   }
   else if(tipo==MAP_S_MV_DECREMENTO){
    j=MAP_S_decremento(vyn.v1);
   }
   else if(tipo==MAP_S_MV_DESPLAZAMIENTO_D){
    j=MAP_S_desplazamiento_d(vyn.v1,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_DESPLAZAMIENTO_I){
    j=MAP_S_desplazamiento_i(vyn.v1,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_CONVIERTE_DE_C1_A_C2){
    j=MAP_S_convierte_de_c1_a_c2(vyn.v1);
   }
   else if(tipo==MAP_S_MV_CONVIERTE_DE_C2_A_C1){
    j=MAP_S_convierte_de_c2_a_c1(vyn.v1);
   }
   else if(tipo==MAP_S_MV_INVIERTE){
    j=MAP_S_invierte(vyn.v1);
   }
   else if(tipo==MAP_S_MV_IGUAL){
    j=MAP_S_igual(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MENOR){
    j=MAP_S_menor(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MAYOR){
    j=MAP_S_mayor(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MENOR_O_IGUAL){
    j=MAP_S_menor_o_igual(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MAYOR_O_IGUAL){
    j=MAP_S_mayor_o_igual(vyn.v1,vyn.v2,vyn.v3);
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MAYOR_O_IGUAL_QUE_CERO){
    j=MAP_S_mayor_o_igual_que_cero(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_MENOR_O_IGUAL_QUE_CERO){
    j=MAP_S_menor_o_igual_que_cero(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_POSITIVO){
    j=MAP_S_positivo(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_NEGATIVO){
    j=MAP_S_negativo(vyn.v1,vyn.v2);
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
   }
   else if(tipo==MAP_S_MV_SI_Q_ES_UNO_COPIA){
    j=MAP_S_si_q_es_uno_copia(vyn.v1,vyn.v2,vyn.v3);
   }
   else if(tipo==MAP_S_MV_SI_Q_ES_CERO_COPIA){
    j=MAP_S_si_q_es_cero_copia(vyn.v1,vyn.v2,vyn.v3);
   }
   else if(tipo==MAP_S_MV_ASIG_ENT){
    j=MAP_S_asig_ent(vyn.v1,(long long int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_ASIG_FLOT){
    j=MAP_S_asig_flot(vyn.v1,*(vyn.n1));
   }
   else if(tipo==MAP_S_MV_ASIG_FLOT_SERIE){
    j=MAP_S_asig_flot_serie(vyn.v1,*(vyn.n1),(int)(*(vyn.n2)));
   }
   else if(tipo==MAP_S_MV_COPIA){
    j=MAP_S_copia(vyn.v1,vyn.v2);
   }
   else if(tipo==MAP_S_MV_BUSCA_NIVEL){
    op->ep_actual=MAP_S_busca_nivel(ep_inf,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_CAMBIA_DC_CI){
    j=MAP_S_cambia_dc_ci(op->ep_actual,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_CAMBIA_DC_FS){
    j=MAP_S_cambia_dc_fs(op->ep_actual,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_CAMBIA_DC_FI){
    j=MAP_S_cambia_dc_fi(op->ep_actual,(int)(*(vyn.n1)));
   }
   else if(tipo==MAP_S_MV_CAMBIA_INDICE_DE_VARIABLE){
    j=MAP_S_cambia_indice_de_variable((int)(*(vyn.n1)),vyn.v1,(int)(*(vyn.n2)));
   }
   else if(tipo==MAP_S_MV_OP_BINARIA){
    j=MAP_S_OC_operacion_binaria(vyn.v1,vyn.v2,vyn.v3);
    #ifdef __MAP_S_OC_COMPARACION_BINARIA__
    if(MAP_S_MV_compara_proceso_binario(vyn.v1,vyn.v2,vyn.v3,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
    #endif
   }
   else if(tipo==MAP_S_MV_OP_UNARIA){
    j=MAP_S_OC_operacion_unaria(vyn.v1,vyn.v2);
    #ifdef __MAP_S_OC_COMPARACION_UNARIA__
    if(MAP_S_MV_compara_proceso_unario(vyn.v1,vyn.v2,
                                     tipo,&p1,&p2,&n1,&n2,&n3)==0){
     activa_comparacion=1;
    }
    #endif
   }
   else if(tipo==MAP_S_MV_OP_UNARIA2){
    j=MAP_S_OC_operacion_unaria2(vyn.v1);
   }
   //MAP_S_MV_imprime_mensaje_de_espera("PROCESANDO ...");
   MAP_S_MV_imprime_mensaje_de_espera("              ");
   // agrega a la lista
   sig=calloc(1,sizeof(struct MAP_S_MV_PILA_DE_LISTA_DE_OPERACIONES_EJECUTADAS));
   if(sig==NULL) return 1;

   (pant->l.cont)++;
   pant->l.ind=pant->l.cont-1;// £ltimo
   MAP_S_MV_imprime_operacion(pant,sig->cad);
   if(activa_comparacion){
    sprintf(cad_aux,"%d,%d,%d,j:%d",n1,n2,n3,j);
    strcat(sig->cad,cad_aux);
   }
   sprintf(cad_aux,",itr:%4d,j:%d",vg_numero_de_instruccion,j);
   strcat(sig->cad,cad_aux);
   sig->sig=pant->l.sig;
   pant->l.sig=sig;

   return 0;
}

// Pase r pido MAP_S_MV_operacion_
/* Funci¢n principal */
int MAP_S_MV_muestra_el_contenido_de_4_variables(
              MAP_S_DATO *a,
              MAP_S_DATO *b,
              MAP_S_DATO *c,
              MAP_S_DATO *d)
{
   int i;
   int car;
   int cambia;
   struct MAP_S_MV_PANTALLA pant;

   if(a==NULL) return 1;
   if(b==NULL) return 1;
   if(c==NULL) return 1;
   if(d==NULL) return 1;
   if(a->ep==NULL) return 1;
   if(b->ep==NULL) return 1;
   if(c->ep==NULL) return 1;
   if(d->ep==NULL) return 1;
   
   MAP_S_MV_inicializa(&pant,a,b,c,d);
   MAP_S_MV_actualiza_valores_cuadro(&pant);
   MAP_S_MV_imprime(&pant);
   car=MAP_S_MV_lee_caracter();
   while(car!=27){
    cambia=1;
    if(MAP_S_MV_caracter_cursor(car)){// cursor
     // recorre contenido de variables
     if(car==MAP_S_MV_TEC_IZQUIERDA){//i_b_inicio,i_b_fin;
      pant.c.ind.i_b_inicio+=pant.c.n_x;
      if(pant.c.ind.i_b_inicio>=pant.c.cantidad_de_palabras){
       pant.c.ind.i_b_inicio-=pant.c.n_x;
       cambia=0;
      }
      else pant.c.ind.i_b_fin+=pant.c.n_x;
     }
     else if(car==MAP_S_MV_TEC_DERECHA){
      pant.c.ind.i_b_inicio-=pant.c.n_x;
      if(pant.c.ind.i_b_inicio<0){
       pant.c.ind.i_b_inicio+=pant.c.n_x;
       cambia=0;
      }
      else pant.c.ind.i_b_fin-=pant.c.n_x;
     }
     else if(car==MAP_S_MV_TEC_ARRIBA){//i_p_inicio,i_p_fin;
      pant.c.ind.i_p_inicio-=8;
      if(pant.c.ind.i_p_inicio<0){
       pant.c.ind.i_p_inicio+=8;
       cambia=0;
      }
      else pant.c.ind.i_p_fin-=8;
     }
     else if(car==MAP_S_MV_TEC_ABAJO){
      pant.c.ind.i_p_inicio+=8;
      i=pant.c.niv.n_niv-1;
      if(pant.c.ind.i_p_inicio>=pant.c.niv.niv[i].tam){
       pant.c.ind.i_p_inicio-=8;
       cambia=0;
      }
      else pant.c.ind.i_p_fin+=8;
     }
     if(cambia){
      pant.c.actualiza=1;
      pant.c.niv.actualiza=1;
      MAP_S_MV_actualiza_valores_cuadro(&pant);
     }
    }
    else if(MAP_S_MV_caracter_pagina(car)){// retrocede p gina, avanza p gina
     // cambia operaci¢n
     if(car==MAP_S_MV_TEC_AVANZA_PAGINA){
      (pant.op.ind)++;
      if(pant.op.ind>=pant.op.n_o){
       (pant.op.ind)--;
       cambia=0;
      }
     }
     else if(car==MAP_S_MV_TEC_RETROCEDE_PAGINA){
      (pant.op.ind)--;
      if(pant.op.ind<0){
       (pant.op.ind)++;
       cambia=0;
      }
     }
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    else if(MAP_S_MV_caracter_inicio_fin(car)){// inicio y fin
     // lista de operaciones ejecutadas
     if(car==MAP_S_MV_TEC_FIN){
      (pant.l.ind)++;
      if(pant.l.ind>=pant.l.cont){
       (pant.l.ind)--;
       cambia=0;
      }
     }
     else if(car==MAP_S_MV_TEC_INICIO){
      (pant.l.ind)--;
      if(pant.l.ind<0){
       (pant.l.ind)++;
       cambia=0;
      }
     }
     if(cambia){
      pant.l.actualiza=1;
     }
    }
    else if(MAP_S_MV_caracter_supr(car)){// supr
     if(MAP_S_MV_quita_numero(&pant)) cambia=0;
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    else if(MAP_S_MV_caracter_insertar(car)){// insert
     // cambia variable
     if(car==MAP_S_MV_TEC_INSERT){
      (pant.c.var.ind)++;
      if(pant.c.var.ind>=pant.lv.n_var){
       pant.c.var.ind=0;
      }
     }
     pant.c.imprime_todo=1;
     pant.c.actualiza=1;
     pant.c.niv.actualiza=1;
     MAP_S_MV_actualiza_valores_cuadro(&pant);
    }
    else if(MAP_S_MV_caracter_numero(car)){// 0-9, -, +, .
     if(MAP_S_MV_caracter_signo(car)){// -, +
      if(MAP_S_MV_agrega_signo(&pant,car)) cambia=0;
     }
     else if(MAP_S_MV_caracter_punto(car)){// .
      if(MAP_S_MV_agrega_punto(&pant,car)) cambia=0;
     }
     else{
      if(MAP_S_MV_agrega_numero(&pant,car)) cambia=0;
     }
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    else if(MAP_S_MV_caracter_entrar(car)){// intro
     // ejecuta operaci¢n
     if(MAP_S_MV_ejecuta_operacion(&pant)){
      cambia=0;
     }
     if(cambia){
      pant.op.actualiza=1;
      pant.l.actualiza=1;
      pant.c.imprime_todo=1;
      pant.c.actualiza=1;
      pant.c.niv.actualiza=1;
      MAP_S_MV_actualiza_valores_cuadro(&pant);
     }
    }
    else if(MAP_S_MV_caracter_espacio(car)){// espacio
     // cambia el n£mero seleccionado del argumento
     if(MAP_S_MV_cambia_indice_de_numero(&pant)) cambia=0;
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    else if(MAP_S_MV_caracter_para_operacion(car)){// q,w,e,r, a,s,d,f
     // selecciona argumentos
     if((car=='q')||(car=='Q')){// primera variable
      if(MAP_S_MV_cambia_variable_arriba(&pant,0)) cambia=0;
     }
     else if((car=='w')||(car=='W')){
      if(MAP_S_MV_cambia_variable_arriba(&pant,1)) cambia=0;
     }
     else if((car=='e')||(car=='E')){
      if(MAP_S_MV_cambia_variable_arriba(&pant,2)) cambia=0;
     }
     else if((car=='r')||(car=='R')){
      if(MAP_S_MV_cambia_variable_arriba(&pant,3)) cambia=0;
     }
     else if((car=='a')||(car=='A')){
      if(MAP_S_MV_cambia_variable_abajo(&pant,0)) cambia=0;
     }
     else if((car=='s')||(car=='S')){
      if(MAP_S_MV_cambia_variable_abajo(&pant,1)) cambia=0;
     }
     else if((car=='d')||(car=='D')){
      if(MAP_S_MV_cambia_variable_abajo(&pant,2)) cambia=0;
     }
     else if((car=='f')||(car=='F')){
      if(MAP_S_MV_cambia_variable_abajo(&pant,3)) cambia=0;
     }
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    else if((car=='c')||(car=='C')){// c, C
     // detecta los resultados incorrectos, cambiandolos de color
     vg_detecta_resultados_incorrectos=!vg_detecta_resultados_incorrectos;
    }
    else if((car=='o')||(car=='O')){// o, O
     // accede a una operaci¢n especifica
     // cambia operaci¢n
     if(pant.op.ind) pant.op.ind=0;
     else{
      pant.op.ind=MAP_S_MV_INDICE;
     }
     if(cambia){
      pant.op.actualiza=1;
     }
    }
    MAP_S_MV_imprime(&pant);
    car=MAP_S_MV_lee_caracter();
   }

   return 0;
}


/*Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û */


