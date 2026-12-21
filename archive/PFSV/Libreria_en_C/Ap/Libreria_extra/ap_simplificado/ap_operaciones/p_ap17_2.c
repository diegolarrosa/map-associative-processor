/*
  PRUEBA FUNCIONES DEL ARCHIVO " mapsfap.c"

  Funciones:
  ---------

  - Definici¢n de variables
  - Inicializaci¢n
  - Manejo de operaciones
  

  FECHA: 23-12-2004
  CREADOR: DIEGO GERARDO LARROSA
*/


/* Anula las funciones de operaciones definidas en 'mapsfap' */
#define DEFINE_FUNCIONES_SIMPLIFICADO_DE_OPERACIONES_MAP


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
//#define MAP_SC_MAXIMA_CANTIDAD_DE_ELEMENTOS  1024

//#define MAP_SC_FIN 0// determina el valor de terminaci¢n del arreglo
/* MÇtodos de repetici¢n.
 Se ubica en el primer lugar del arreglo de configuraci¢n
*/
//#define MAP_SC_REPITE_ULTIMO 1// repite el £ltimo valor del arreglo
//#define MAP_SC_REPITE_TODO   2// repite desde el primero al £ltimo
/* Indicador del tipo de operaci¢n
*/
/*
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

#define MAP_SC_UIZQ  (MAP_SC_UIZQ_|MAP_SC_MUEV)
#define MAP_SC_UDER  (MAP_SC_UDER_|MAP_SC_MUEV)
#define MAP_SC_OPUN  (MAP_SC_OPUN_|MAP_SC_UIZQ|MAP_SC_UDER|MAP_SC_MUEV)
#define MAP_SC_BIZQ  (MAP_SC_BIZQ_|MAP_SC_UIZQ|MAP_SC_MUEV)
#define MAP_SC_BDER  (MAP_SC_BDER_|MAP_SC_UDER|MAP_SC_MUEV)
#define MAP_SC_OPBI  (MAP_SC_OPBI_|MAP_SC_BIZQ|MAP_SC_BDER|MAP_SC_OPUN|MAP_SC_MUEV)
#define MAP_SC_SDER  (MAP_SC_SDER_|MAP_SC_BDER|MAP_SC_MUEV)
#define MAP_SC_SIZQ  (MAP_SC_SIZQ_|MAP_SC_BIZQ|MAP_SC_MUEV)
#define MAP_SC_SUMA  (MAP_SC_SUMA_|MAP_SC_SIZQ|MAP_SC_BIZQ|MAP_SC_OPBI|MAP_SC_MUEV)

#define MAP_SC_RAIZ  (MAP_SC_RAIZ_|MAP_SC_SUMA|MAP_SC_MUEV)
#define MAP_SC_MULT  (MAP_SC_MULT_|MAP_SC_SIZQ|MAP_SC_OPUN|MAP_SC_MUEV)
#define MAP_SC_DIVI  (MAP_SC_DIVI_|MAP_SC_SUMA|MAP_SC_MUEV)
// Indica que se pueden realizar todas las operaciones
#define MAP_SC_TODO  (MAP_SC_RAIZ|MAP_SC_MULT|MAP_SC_DIVI|MAP_SC_MUEV)
*/


/* Define errores */
//#define MAP_S_ERROR_SIN_MEMORIA            1// no hay memoria
//#define MAP_S_ERROR_SIN_MEMORIA_ASOCIATIVA 2// no hay memoria asociativa

/* Define tama§o m†ximo de los arreglos auxiliares */
//#define MAP_S_TAM_AUX  8// Para arreglos

/* Selecciona el control del °ndice de la distribuci¢n compleja */
//#define MAP_S_SCI_E    0//por elemento de procesamiento
//#define MAP_S_SCI_V    1//por varible

/* Configur aci¢n de niveles */
//#define MAP_SC_N_FIN  -1// f°n de configuraci¢n de niveles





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









/* * * * * * * * *  DETECTA ERRORES * * * * * * * * * * */

/* Detecta errores en la relaci¢n de las variables. Deben pertenecer
 al mismo elemento de procesamiento, o a un sub elemento */
#define MAP_S_CONTROL_DE_RELACION_DE_VARIABLES  1

/* Error en la relaci¢n de variables */
#define MAP_S_ERROR_DE_RV     1
/* Error, no se encontr¢ espacio para realizar la operaci¢n */
#define MAP_S_ERROR_DE_EO     2
/* Error, sin determinar */
#define MAP_S_ERROR_SIN_D     3
/* Error, sin terminar */
#define MAP_S_ERROR_SIN_T     4

/* Calcula la distribuci¢n compleja, a partir del elemento de procesamiento */
int MAP_S_calcula_distribucion_compleja(
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal,// elemento de procesamiento principal
              unsigned int *spc_dato,             // dato de la distribuci¢n compleja
              unsigned int *spc_dir)              // direcci¢n de la distribuci¢n compleja
{
   unsigned int dir_aux,dato_aux,ind_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   dato_aux=dir_aux=0;
   if(ep_principal->ep_a!=NULL){
    dato_aux=ep_principal->ep_a->sp_dato;
    dir_aux=ep_principal->ep_a->sp_dir;
   }
   ep_aux=ep;
   while(ep_aux!=ep_principal){
    if(ep_aux->dc_sel==MAP_SEL_DC){// selecciona todo
     dato_aux|=ep_aux->m;
    }
    else{// if(p_aux->dc_sel==MAP_NO_SEL_DC){// selecciona uno
     ind_aux=ep_aux->i_sel<<ep_aux->desp_tam_elemento_de_procesamiento;
     dir_aux|=ep_aux->m&ind_aux;
    }
    ep_aux=ep_aux->ep_sup;
   }
   *spc_dato=dato_aux;
   *spc_dir=dir_aux;

   return 0;
}

/* Transforma 'a' al tipo de dato indicado por 't_d_d_convertido' */
int MAP_S_transforma_tipo_de_dato(
                    MAP *map,
                    unsigned int spc_dato,  // dato de la distribuci¢n compleja
                    unsigned int spc_dir,   // direcci¢n de la distribuci¢n compleja
                    int t_d_d_inicial,      // tipo de dato inicial
                    int t_d_d_convertido,   // tipo de dato convertido
                    MAP_FORMATO_DE_DATO *a, // dato
                    MAP_FORMATO_DE_DATO *x1,// auxiliar 1
                    MAP_FORMATO_DE_DATO *x2,// auxiliar 2
                    MAP_FORMATO_DE_DATO *desborde)// auxiliar 2
{
   MAP_FORMATO_DE_DATO x_aux;

   if(t_d_d_inicial==t_d_d_convertido) return 0;// no hace falta una conversi¢n
   if(t_d_d_inicial==MAP_COMPLEMENTO_A_UNO){
    if(t_d_d_convertido==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_de_complemento_a_1_a_complemento_a_2_b(
                 map,spc_dato,spc_dir,a,x1,x2,
                 MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN);
     a->tipo=MAP_COMPLEMENTO_A_DOS;
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
   }
   else if(t_d_d_inicial==MAP_COMPLEMENTO_A_DOS){
    if(t_d_d_convertido==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_de_complemento_a_2_a_complemento_a_1_b(
                 map,spc_dato,spc_dir,a,x1,x2,
                 MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN);
     if(desborde!=NULL){
      MAPOLUE_detecta_error_en_complemento_c2(map,spc_dato,spc_dir,a,x1);
      MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,a->tam-1);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,desborde,0);
     }
     a->tipo=MAP_COMPLEMENTO_A_UNO;
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
   }
   else{
    return MAP_S_ERROR_SIN_T;
   }

   return 0;
}

/* Desplaza 'a', hasta que coincida con la coma */
int MAP_S_ordena_la_coma(
                    MAP *map,
                    unsigned int spc_dato,  // dato de la distribuci¢n compleja
                    unsigned int spc_dir,   // direcci¢n de la distribuci¢n compleja
                    MAP_FORMATO_DE_DATO *a, // dato
                    MAP_FORMATO_DE_DATO *x1,// auxiliar 1
                    int coma)               // posici¢n final de la coma
{
   int dif_coma;// diferencia de coma

   dif_coma=coma-a->coma;
   if(dif_coma>=0){// desplazamiento a la izquierda
    MAPLUSE_desplazamiento_a_la_izquierda(map,spc_dato,spc_dir,a,dif_coma);
   }
   else{// desplazamiento a la derecha y mantenimiento del signo
    dif_coma=-dif_coma;// m¢dulo de dif_coma
    MAPLUSE_desplazamiento_a_la_derecha_cmds(map,spc_dato,spc_dir,a,x1,dif_coma);
   }

   return 0;
}

/* Crea un sub formato de dato */
int MAP_S_crea_sub_formato_de_dato(
                  MAP_FORMATO_DE_DATO *fd_i,// inicial
                  MAP_FORMATO_DE_DATO *fd_s,// sub formato de dato
                  unsigned int dto,         // dato del sub formato de dato
                  int tam,                  // tama§o del sub formato de dato
                  int pos)                  // posici¢n del sub formato de dato
{
   unsigned int primer_uno,dir_ad;

   *fd_s=*fd_i;
   fd_s->dato_patron=dto;
   fd_s->tam=tam;
   primer_uno=MAPU_primer_uno_de_dato(fd_i->dato_patron);
   dir_ad=(pos<<MAP_CONSTANTE_DE_DESPLAZAMIENTO)*primer_uno;
   fd_s->dir_patron|=dir_ad;

   return 0;
}

/* Controla la relaci¢n de tres variables */
int MAP_S_controla_relacion_de_variables_3(
           MAP_S_DATO *v1, MAP_S_DATO *v2, MAP_S_DATO *v3)
{
   int i;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   if(v1->ep->nivel<=v2->ep->nivel){
    if(v1->ep->nivel<=v3->ep->nivel){// caso 1: v1<=v2 y v1<=v3
     ep=v2->ep;
     for(i=v2->ep->nivel;i>v1->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v1->ep) return 1;
     ep=v3->ep;
     for(i=v3->ep->nivel;i>v1->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v1->ep) return 1;
    }
    else{// caso 2: v3<v1<=v2
     ep=v2->ep;
     for(i=v2->ep->nivel;i>v3->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v3->ep) return 1;
     ep=v1->ep;
     for(i=v1->ep->nivel;i>v3->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v3->ep) return 1;
    }
   }
   else{
    if(v2->ep->nivel<=v3->ep->nivel){// caso 2: v2<v1 y v2<=v3
     ep=v1->ep;
     for(i=v1->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v2->ep) return 1;
     ep=v3->ep;
     for(i=v3->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v2->ep) return 1;
    }
    else{// caso 2: v3<v2<v1
     ep=v2->ep;
     for(i=v2->ep->nivel;i>v3->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v3->ep) return 1;
     ep=v1->ep;
     for(i=v1->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v2->ep) return 1;
    }
   }

   return 0;
}

/* Calcula el formato de dato */
int MAP_S_calcula_formato_de_dato(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_ini,           // formato inicial
           MAP_FORMATO_DE_DATO *fd_des)           // formato destino
{
   unsigned int dir_aux,ind_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   dir_aux=0;
   ep=a->ep;
   while(ep!=ep_p){
    if(ep->sci==MAP_S_SCI_E){// control por elemento de procesamiento
     ind_aux=ep->i_sel<<ep->desp_tam_elemento_de_procesamiento;
    }
    else{// control por variable
     ind_aux=a->a_i_sel[ep->nivel-1]<<ep->desp_tam_elemento_de_procesamiento;
    }
    dir_aux|=ep->m&ind_aux;
    ep=ep->ep_sup;
   }
   *fd_des=*fd_ini;
   fd_des->dir_patron|=dir_aux;

   return 0;
}

/* Sector que se utiliza del formato de operaci¢n */
#define MAP_S_FO_DERECHA    0
#define MAP_S_FO_IZQUIERDA  1

/*
  -----------------------------------------------------------------------
   Definici¢n de algoritmos para la busqueda de la ubicaci¢n del
  formato de operaci¢n
  -----------------------------------------------------------------------
*/
/* Algoritmo que calcula la ubicaci¢n, bas†ndose en el primer formato de dato */
#define MAP_S_ALGORITMO_POR_PRIMER_FD 1
int MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *izq_o_der,                        // izquierda o derecha
          int *pos,                              // dato de posici¢n
          unsigned int t_op_izq,                 // tipo de operaci¢n izquierda
          unsigned int t_op_der,                 // tipo de operaci¢n derecha
          MAP_FORMATO_DE_DATO *fd1)              // formato de dato 1
{
   int i_asc,// °ndice ascendente, suma 1
       i_des;// °ndice descendente, resta 1
   int inicial;// posici¢n del dato 1
   int n_msfo;
   unsigned int m_de_busq;// m†scara de b£squeda
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   n_msfo=ep_principal->n_msfo;
   // primer °ndice
   inicial=fd1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   inicial>>=ep_p->desp_tam_operacion;
   if((inicial<0)||(inicial>=n_msfo)) return 1;
   // busca el primero
   if(ep_principal->msfo[inicial].clases_de_op|t_op_izq){
    *izq_o_der=MAP_S_FO_IZQUIERDA;
    *pos=inicial;
    return 0;
   }
   if(ep_principal->msfo[inicial].clases_de_op|t_op_der){
    *izq_o_der=MAP_S_FO_DERECHA;
    *pos=inicial;
    return 0;
   }
   // b£squeda radial
   m_de_busq=t_op_izq|t_op_der;
   for(i_asc=inicial+1,i_des=inicial-1;
       (i_asc<n_msfo)||(i_des>=0);i_asc++,i_des--){
    if(i_asc<n_msfo){
     if(ep_principal->msfo[i_asc].clases_de_op|m_de_busq){
      if(ep_principal->msfo[i_asc].clases_de_op|t_op_der){
       *izq_o_der=MAP_S_FO_DERECHA;
       *pos=inicial;
       return 0;
      }
      if(ep_principal->msfo[i_asc].clases_de_op|t_op_izq){
       *izq_o_der=MAP_S_FO_IZQUIERDA;
       *pos=inicial;
       return 0;
      }
     }
    }
    if(i_des>=0){
     if(ep_principal->msfo[i_des].clases_de_op|m_de_busq){
      if(ep_principal->msfo[i_des].clases_de_op|t_op_izq){
       *izq_o_der=MAP_S_FO_IZQUIERDA;
       *pos=inicial;
       return 0;
      }
      if(ep_principal->msfo[i_des].clases_de_op|t_op_der){
       *izq_o_der=MAP_S_FO_DERECHA;
       *pos=inicial;
       return 0;
      }
     }
    }
   }
   
   return 1;
}

/* Para operaciones de tama§o normal */
int MAP_S_busca_ubicacion_de_formato_de_operacion_01(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                 // tipo de operaci¢n izquierda
          MAP_FORMATO_DE_DATO *fd1)              // formato de dato 1
{
   int i_asc,// °ndice ascendente, suma 1
       i_des;// °ndice descendente, resta 1
   int inicial;// posici¢n del dato 1
   int n_msfo;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   n_msfo=ep_principal->n_msfo;
   // primer °ndice
   inicial=fd1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   inicial>>=ep_p->desp_tam_operacion;
   if((inicial<0)||(inicial>=n_msfo)) return 1;
   // busca el primero
   if(ep_principal->msfo[inicial].clases_de_op|t_op){
    *pos=inicial;
    return 0;
   }
   // b£squeda radial
   for(i_asc=inicial+1,i_des=inicial-1;
       (i_asc<n_msfo)||(i_des>=0);i_asc++,i_des--){
    if(i_asc<n_msfo){
     if(ep_principal->msfo[i_asc].clases_de_op|t_op){
      *pos=inicial;
      return 0;
     }
    }
    if(i_des>=0){
     if(ep_principal->msfo[i_des].clases_de_op|t_op){
      *pos=inicial;
      return 0;
     }
    }
   }
   
   return 1;
}

/* Cambia el algoritmo para buscar la ubicaci¢n del formato de operaci¢n */
#ifndef MAP_S_CONTROL_DE_UFOM
 #define MAP_S_CONTROL_DE_UFOM  MAP_S_ALGORITMO_POR_PRIMER_FD
#endif

/* Funci¢n que sirve para buscar una ubicaci¢n para realizar las distintas
 operaciones con la mitad de tama§o, para tres */
int MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *izq_o_der,                        // izquierda o derecha
          int *pos,                              // dato de posici¢n
          unsigned int t_op_izq,                 // tipo de operaci¢n izquierda
          unsigned int t_op_der,                 // tipo de operaci¢n derecha
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2,              // formato de dato 2
          MAP_FORMATO_DE_DATO *fd3)              // formato de dato 3
{
#if MAP_S_CONTROL_DE_UFOM == MAP_S_ALGORITMO_POR_PRIMER_FD
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
             ep_p,izq_o_der,pos,t_op_izq,t_op_der,fd1)) return 1;
#endif

   return 0;
}

/* Cambia el algoritmo para buscar la ubicaci¢n del formato de operaci¢n */
#ifndef MAP_S_CONTROL_DE_UFO
 #define MAP_S_CONTROL_DE_UFO  MAP_S_ALGORITMO_POR_PRIMER_FD
#endif

/* Funci¢n que sirve para buscar una ubicaci¢n para realizar las distintas
 operaciones de tama§o normal, para tres */
int MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                 // tipo de operaci¢n izquierda
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2,              // formato de dato 2
          MAP_FORMATO_DE_DATO *fd3)              // formato de dato 3
{
#if MAP_S_CONTROL_DE_UFO == MAP_S_ALGORITMO_POR_PRIMER_FD
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd1)) return 1;
#endif

   return 0;
}

/* Algoritmo por primer dato */
#define MAP_S_ALGORITMO_POR_PRIMER_D 1

/* Cambia el algoritmo para buscar el tipo de dato */
#ifndef MAP_S_CONTROL_DE_TD
 #define MAP_S_CONTROL_DE_TD  MAP_S_ALGORITMO_POR_PRIMER_D
#endif

/* Busca el tipo de dato que se utilizar† para realizar la operaci¢n,
 para tres datos */
int MAP_S_busca_tipo_de_dato_3(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
#if MAP_S_CONTROL_DE_TD == MAP_S_ALGORITMO_POR_PRIMER_D
   return a->d->tipo;
#endif

   return MAP_COMPLEMENTO_A_DOS;// valor por defecto
}

/* Determina si se procesa en punto fijo o punto flotante */
int MAP_S_punto_fijo_o_punto_flotante_3(
           MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_PUNTO_FIJO;
}


/********************* ARITMêTICA ***********************/

/* Suma a y b, el resultado lo escribe en r

 PUNTO FIJO:
 ----------

    CARACTER÷STICAS DE "a, b y r":
    
 - Pueden pertenecer a cualquier parte del arreglo multidimensional
 - Pueden pertenecer a distintas partes del arreglo multidimensional
 - Pueden tener cualquier tama§o
 - Pueden tener tama§os distintos
 - Pueden tener posiciones de coma distintas

    CARACTER÷STICAS DE LA SUMA:

 - Calcula el desbordamiento
 - No calcula el posible desbordamiento producido al unificar las comas
*/
int MAP_S_suma(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x5;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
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
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_SIZQ_,MAP_SC_SDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.n_aux_der<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[4];
     x4=msfo->p_ue.aux_der[0];
     x5=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.n_aux_izq<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[4];
     x4=msfo->p_ue.aux_izq[0];
     x5=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

    // Translaci¢n de operandos
    tam=ep_p->tam_dato;
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // borra x1
     MAPL_escribe(map,spc_dato,spc_dir,x1,0);
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // borra x2
     MAPL_escribe(map,spc_dato,spc_dir,x2,0);
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma, con relaci¢n al resultado
    if(fd_a.coma!=fd_r.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_r.coma);
    }
    if(fd_b.coma!=fd_r.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_r.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=MAP_S_busca_tipo_de_dato_3(a,b,r);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_a.tipo,tipo_de_dato,x1,x3,x4,r->desborde);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,r->desborde);
    // Suma
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     x3->tipo=MAP_COMPLEMENTO_A_UNO;
     MAPOLUE_suma_con_dos_auxiliares_c1(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     x3->tipo=MAP_COMPLEMENTO_A_DOS;
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Detecci¢n de errores
    if(r->desborde!=NULL){
     MAPOLUE_detecta_error_en_la_suma(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAP_S_crea_sub_formato_de_dato(x4,&x_aux,0,1,tam-1);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,r->desborde,0);
     if(a->desborde!=NULL){
      if(a->desborde!=r->desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,a->desborde,r->desborde,0);
     }
     if(b->desborde!=NULL){
      if(b->desborde!=r->desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,b->desborde,r->desborde,0);
     }
    }
    // Transformaci¢n del resultado
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  tipo_de_dato,fd_r.tipo,x3,x1,x2,r->desborde);
    // Translaci¢n del resultado
    if(fd_r.tam<tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*x3;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(r->desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x4,fd_r.tam-1);
      x1->tipo=MAP_COMPLEMENTO_A_DOS;
      x3->tipo=MAP_COMPLEMENTO_A_DOS;
      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x3,x4);
      MAP_S_crea_sub_formato_de_dato(x4,&x_aux,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,r->desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Resta a y b, el resultado lo escribe en r
*/
int MAP_S_resta(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x5;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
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
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
        ep_p,&izq_o_der,&pos,MAP_SC_SIZQ_,MAP_SC_SDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.n_aux_der<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[4];
     x4=msfo->p_ue.aux_der[0];
     x5=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.n_aux_izq<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[4];
     x4=msfo->p_ue.aux_izq[0];
     x5=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

    // Translaci¢n de operandos
    tam=ep_p->tam_dato;
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // borra x1
     MAPL_escribe(map,spc_dato,spc_dir,x1,0);
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // borra x2
     MAPL_escribe(map,spc_dato,spc_dir,x2,0);
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma, con relaci¢n al resultado
    if(fd_a.coma!=fd_r.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_r.coma);
    }
    if(fd_b.coma!=fd_r.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_r.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=MAP_S_busca_tipo_de_dato_3(a,b,r);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_a.tipo,tipo_de_dato,x1,x3,x4,r->desborde);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                 fd_b.tipo,tipo_de_dato,x2,x3,x4,r->desborde);
    // Suma
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     x3->tipo=MAP_COMPLEMENTO_A_UNO;
     MAPOL_complemento_c1(map,spc_dato,spc_dir,x2,x3);
     MAPOLUE_suma_con_dos_auxiliares_c1(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     x3->tipo=MAP_COMPLEMENTO_A_DOS;
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOL_copia(map,spc_dato,spc_dir,x3,x2);
     if(r->desborde!=NULL){
      MAPOLUE_detecta_error_en_complemento_c2(map,spc_dato,spc_dir,x2,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux,0,1,tam-1);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,r->desborde,0);
     }
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Detecci¢n de errores
    if(r->desborde!=NULL){
     MAPOLUE_detecta_error_en_la_suma(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAP_S_crea_sub_formato_de_dato(x4,&x_aux,0,1,tam-1);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,r->desborde,0);
     if(a->desborde!=NULL){
      if(a->desborde!=r->desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,a->desborde,r->desborde,0);
     }
     if(b->desborde!=NULL){
      if(b->desborde!=r->desborde)
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,b->desborde,r->desborde,0);
     }
    }
    // Transformaci¢n del resultado
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  tipo_de_dato,fd_r.tipo,x3,x1,x2,r->desborde);
    // Translaci¢n del resultado
    if(fd_r.tam<tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*x3;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(r->desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x4,fd_r.tam-1);
      x1->tipo=MAP_COMPLEMENTO_A_DOS;
      x3->tipo=MAP_COMPLEMENTO_A_DOS;
      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x3,x4);
      MAP_S_crea_sub_formato_de_dato(x4,&x_aux,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,r->desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------


    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Multiplica a y b, el resultado lo escribe en r
*/
int MAP_S_multiplicacion(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{


}

/* Divide a y b, el resultado lo escribe en r
*/
int MAP_S_division(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{


}












/**************************************************/











#define IMPRIME_POS_X 2
#define IMPRIME_POS_Y 4

#define IMPRIME_CANTIDAD_DE_CARACTERES 16

/**/
int imprime_pila_de_s_dato(struct MAP_PILA_DE_S_DATO *p)
{
   int i,x;
   struct MAP_PILA_DE_S_DATO *sig;

   i=0;
   sig=p->sig;
   while(sig!=NULL){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y);
    printf("€");
    sig=sig->sig;
    i++;
   }
   for(;i<IMPRIME_CANTIDAD_DE_CARACTERES;i++){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y);
    printf("∞");
   }

   return 0;
}

/**/
int imprime_pila_de_formato_de_dato(MAP_S_FORMATO_DE_OPERACION *p)
{
   int i,x;
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

   i=0;
   sig=p->sig;
   while(sig!=NULL){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y+2);
    printf("€");
    sig=sig->sig;
    i++;
   }
   for(;i<IMPRIME_CANTIDAD_DE_CARACTERES;i++){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y+2);
    printf("∞");
   }

   return 0;
}

/**/
int imprime_pila_de_formato_de_operacion(struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p)
{
   int i,x;
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *sig;

   i=0;
   sig=p->sig;
   while(sig!=NULL){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y+4);
    printf("€");
    sig=sig->sig;
    i++;
   }
   for(;i<IMPRIME_CANTIDAD_DE_CARACTERES;i++){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y+4);
    printf("∞");
   }

   return 0;
}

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

/**/
int prueba_pilas()
{
   MAP_S_DATO d;
   int tam,coma;
   char car;
   struct MAP_PILA_DE_S_DATO psd;
   MAP_S_DEFINE_VARIABLE dv;
   MAP_S_FORMATO_DE_OPERACION msfo;
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION pfo;

   clrscr();// borra la pantalla

   gotoxy(1,1);
   printf("    Prueba MAP_PILA_DE_S_DATO                  ");
   tam=4;coma=0;
   MAP_S_comienzo_define_var(&dv);
   imprime_pila_de_s_dato(&dv.psd);
   car=getch();
   if(car==0) car=getch();
   while(car!=27){
    if((car=='a')||(car=='A'))
     MAP_S_define_var_fijo(&dv,&d,tam,coma);
    else if((car=='q')||(car=='Q'))
     MAP_S_quita_un_elemento_de_la_pila_de_s_dato(&dv.psd);
    imprime_pila_de_s_dato(&dv.psd);
    car=getch();
    if(car==0) car=getch();
   }

   gotoxy(1,1);
   printf("    Prueba MAP_S_PILA_DE_FORMATO_DE_DATO       ");
   MAP_S_inicializa_pila_de_formato_de_dato(&msfo);
   imprime_pila_de_formato_de_dato(&msfo);
   car=getch();
   if(car==0) car=getch();
   while(car!=27){
    if((car=='a')||(car=='A'))
     MAP_S_carga_pila_de_formato_de_dato(&msfo);
    else if((car=='q')||(car=='Q'))
     MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato(&msfo);
    imprime_pila_de_formato_de_dato(&msfo);
    car=getch();
    if(car==0) car=getch();
   }

   gotoxy(1,1);
   printf("    Prueba MAP_PILA_DE_S_FORMATO_DE_OPERACION  ");
   MAP_S_inicializa_pila_de_formato_de_operacion(&pfo);
   imprime_pila_de_formato_de_operacion(&pfo);
   car=getch();
   if(car==0) car=getch();
   while(car!=27){
    if((car=='a')||(car=='A'))
     MAP_S_carga_pila_de_formato_de_operacion(&pfo);
    else if((car=='q')||(car=='Q'))
     MAP_S_quita_un_elemento_de_la_pila_de_formato_de_operacion(&pfo);
    imprime_pila_de_formato_de_operacion(&pfo);
    car=getch();
    if(car==0) car=getch();
   }

   return 0;
}







/*
#define MAP_DATO_MODIFICABLE                 0
#define MAP_DATO_NO_MODIFICABLE              1
#define MAP_DATO_AUXILIAR                    0
#define MAP_DATO                             2
#define MAP_DATO_RESULTADO                   4
*/

#define POSICION_INICIAL_DE_X  4
#define POSICION_INICIAL_DE_Y 10

/* Imprime en modo texto */
int imprime_caracter_de_formato_de_operacion(unsigned int i,
                                             char car,
                                             int x_ad1,
                                             int x_ad2)
{
   int x,y,inv_x,aux_y;
   int x_ad;

   x=i>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   y=i&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO;

   inv_x=80-(x+x_ad1+x_ad2+POSICION_INICIAL_DE_X);
   if((inv_x<1)||(inv_x>80)) return 1;
   aux_y=y*2+POSICION_INICIAL_DE_Y;
   if((aux_y<1)||(aux_y>25)) return 1;
   
   gotoxy(inv_x,aux_y);
   cprintf("%c",car);
   
   return 0;
}

/* Funci¢n copiada para imprimir */
int _MAP_S_compara_formato_de_dato_con_la_pila(
           MAP_S_FORMATO_DE_OPERACION *msfo,// contiene la pila de datos
           unsigned int dto,// dato
           unsigned int dir,
           int tam)         // tama§o del dato
{
   unsigned int m;// m†scara para comparar dos datos
   int comp;
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

   sig=msfo->sig;
   while(sig!=NULL){
    m=~sig->fd.dato_patron;
    m&=~dto;
    if((dir&m)==((sig->fd.dir_patron)&m)){
     if(tam>sig->fd.tam) comp=4;// el dato de an†lisis es mayor que el analizado
     else                comp=0;
     if(sig->fd.acceso&MAP_DATO_NO_MODIFICABLE) return comp|1;// intersecci¢n
     else                                       return comp|2;
    }
    sig=sig->sig;
   }

   return 0;
}

/* Visualiza formato de operaci¢n */
int MAP_S_visualiza_formato_de_operacion_escala(
           MAP_S_FORMATO_DE_OPERACION *msfo,// formato de operaci¢n
           int primer_uno,                  // primer uno de los datos
           int tam_op,                      // tama§o de la operaci¢n
           unsigned int dir,                // direcci¢n del formato
           unsigned int dir_comp,           // direcci¢n del formato escalado
           int x_ad1,                       // posici¢n x adicional 1
           int x_ad2,                       // posici¢n x adicional 2
           int tam_dato,                    // tama§o de dato de comparaci¢n
           unsigned int dto,                // dato de comparaci¢n
           int i_desp)
{
   int i,j,j1,j2,j3,i1;
   int tam_dato_bit,tam_op_bit;
   int primer_uno_bit;

   primer_uno_bit=primer_uno*CANTIDAD_DE_BITS_MAP;
   tam_dato_bit=tam_dato*primer_uno_bit;
   tam_op_bit=tam_op*CANTIDAD_DE_BITS_MAP;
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
      i1=(j3>>i_desp)|j2|j1|dir_comp;
      j=_MAP_S_compara_formato_de_dato_con_la_pila(msfo,dto,i,tam_dato);
      if(j==1){// dato
       textcolor(9);
       imprime_caracter_de_formato_de_operacion(i1,'≤',x_ad1,x_ad2);
      }
      else if(j==2){// auxiliar
       textcolor(10);
       imprime_caracter_de_formato_de_operacion(i1,'∞',x_ad1,x_ad2);
      }
      else if(j==5){// dato de menor tama§o
       textcolor(1);
       imprime_caracter_de_formato_de_operacion(i1,'∞',x_ad1,x_ad2);
      }
      else if(j==6){
       textcolor(2);
       imprime_caracter_de_formato_de_operacion(i1,'∞',x_ad1,x_ad2);
      }
      else{
       textcolor(7);
       imprime_caracter_de_formato_de_operacion(i1,'x',x_ad1,x_ad2);
      }
     }
    }
   }

   return 0;
}

/**/
int imprime_orden_de_variables_escala2(
                         MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,int inicio)
{
   int i,j,x,y;
   int tam_op,dir,dir_bit;
   int tam_comp;
   unsigned int dto_comp;
   int i_desp;
   unsigned int dir_comp,dir_bit_comp;
   int aux;

   if(ep->primer_uno<=2)      aux=4;
   else if(ep->primer_uno==4) aux=2;
   else                       aux=1;
   tam_comp=ep->tam_dato>>2;
   dto_comp=ep->dto&(ep->dto>>2);
   i_desp=indice_de_desplazamiento(tam_comp);
   dir=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   dir_comp=(ep->tam_operacion>>i_desp)*CANTIDAD_DE_BITS_MAP;
   for(i=inicio,j=0;(i<ep->n_msfo)&&(j<aux);i++,j++){// imprime hasta cuatro
    dir_bit=dir*i;
    dir_bit_comp=dir_comp*i;
    x=80-(j*(ep->tam_operacion>>i_desp)+POSICION_INICIAL_DE_X+10+3*j);
    if((x>=1)&&(x<=80)){
     y=POSICION_INICIAL_DE_Y-2;
     if((y>=1)&&(y<=25)){
      gotoxy(x,y);
      textcolor(12);
      cprintf("Num Op:%4d",i);
     }
    }
    MAP_S_visualiza_formato_de_operacion_escala(
           &(ep->msfo[i]),ep->primer_uno,
           ep->tam_operacion,dir_bit,dir_bit_comp,
           3*j,-((ep->tam_operacion>>i_desp)*inicio),
           tam_comp,dto_comp,i_desp);
   }

   return 0;
}

/**/
int imprime_orden_de_variables_escala(MAP_S_DEFINE_VARIABLE *dv)
{
   char car,car1;
   int i,aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   ep=&(dv->ep);

   textbackground(0);
   clrscr();

   gotoxy(1,1);
   textcolor(14);
   cprintf("     MUESTRA LA UBICACI‡N DE LAS VARIABLES");
   cprintf(" EN EL ELEMENTO DE PROCESAMIENTO: ");
   textcolor(7);
   gotoxy(2,3);
   cprintf(" Separaci¢n de las variables:");
   textcolor(15);
   cprintf(" %2d",ep->primer_uno);
   textcolor(7);
   gotoxy(2,4);
   cprintf(" Tama§o m†ximo de las variables:");
   textcolor(15);
   cprintf(" %5d",ep->tam_dato);
   textcolor(7);
   gotoxy(2,5);
   cprintf(" N£mero de celdas por operaci¢n:");
   textcolor(15);
   cprintf(" %5d",ep->tam_operacion);
   textcolor(7);
   gotoxy(2,6);
   cprintf(" N£mero de celdas del elemento de procesamiento:");
   textcolor(15);
   cprintf(" %5d",ep->tam_elemento_de_procesamiento);
   
   if(ep->primer_uno<=2)      aux=3;
   else if(ep->primer_uno==4) aux=1;
   else                       aux=0;
   i=0;
   imprime_orden_de_variables_escala2(ep,i);
   car=getch();
   car1=0;
   if(car==0) car1=getch();
   while(car!=27){
    if(car1==77){//derecha
     i--;
     if(i<0) i++;
    }
    else if(car1==75){//izquierda
     i++;
     if((i+aux)>=ep->n_msfo) i--;
    }
    else if(car1==72){//arriba
     i+=4;
     if((i+aux)>=ep->n_msfo){
      i=ep->n_msfo-1-aux;
      if(i<0) i=0;
     }
    }
    else if(car1==80){//abajo
     i-=4;
     if(i<0) i=0;
    }
    imprime_orden_de_variables_escala2(ep,i);
    car=getch();
    car1=0;
    if(car==0) car1=getch();
   }

   return 0;
}


/* Cantidad de bits de las variables */
#define MAP_S_TDV      32
/* Posici¢n de la coma de las variables */
#define MAP_S_PCV       0
/* Separaci¢n, en celdas, de variables */
#define MAP_S_SEP       4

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
   MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV);
   MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV);
   MAP_S_define_var_fijo(&dv,&q,1,MAP_S_PCV);
   /* Termina la definici¢n de las variables */
   MAP_S_crea_elemento_de_procesamiento(
          &dv,8,MAP_S_TDV*MAP_S_SEP*2,MAP_S_SEP,cfo_ej,NULL);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   MAP_S_crea_arreglo_de_ep(&dv,10);

   imprime_orden_de_variables_escala(&dv);// Muestra todo
   /* Definici¢n adicional de variables */
   MAP_S_define_var_ad_fijo(&dv,&v1,MAP_S_TDV,MAP_S_PCV);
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
   MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV);
   MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV);
   MAP_S_define_var_fijo(&dv,&c,MAP_S_TDV,MAP_S_PCV);

   if(d!=NULL)
    for(i=0;i<NUMERO_DE_VARIABLES;i++)
     MAP_S_define_var_fijo(&dv,&(d[i]),MAP_S_TDV,MAP_S_PCV);

   MAP_S_define_var_fijo(&dv,&q,1,MAP_S_PCV);
   /* Termina la definici¢n de las variables */
   MAP_S_fin_define_var(&dv,MAP_S_SEP,cfo_ej,NULL);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   MAP_S_crea_arreglo_de_ep(&dv,10);

   imprime_orden_de_variables_escala(&dv);// Muestra todo

   /* Definici¢n adicional de variables */
   MAP_S_define_var_ad_fijo(&dv,&v1,MAP_S_TDV,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&v2,MAP_S_TDV,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&v3,MAP_S_TDV,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo

   MAP_S_define_var_ad_fijo(&dv,&q1,128,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q2,256,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q3,512,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q4,64,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q5,512,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo

   /* Libera la memoria */
   MAP_S_libera_define_var(&dv);
   
   return 0;
}

int prueba_sistema_simplificado_aux()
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
   int cfn_def[]={
                  4,// cantidad de datos por linea
                  0,0,0,0,
                  0,0,0,0,
                  0,0,0,0,
                  3,3,3,3,
                  //2,2,2,2,
                  0,1,1,1,
                  1,1,0,1,
                  1,1,0,1,
                  1,1,0,1,
                  MAP_SC_FIN// Fin del arreglo bidimensional
                 };

   d=calloc(NUMERO_DE_VARIABLES,sizeof(MAP_S_DATO));

   /* Tiene que ir al principio */
   MAP_S_inicializa(&dv);
   /* Comienzo */
   MAP_S_comienzo_define_var(&dv);
   /* Definici¢n de variables */
   MAP_S_define_var_fijo(&dv,&a,MAP_S_TDV,MAP_S_PCV);
   MAP_S_define_var_fijo(&dv,&b,MAP_S_TDV,MAP_S_PCV);
   MAP_S_define_var_fijo(&dv,&c,MAP_S_TDV,MAP_S_PCV);

   if(d!=NULL)
    for(i=0;i<NUMERO_DE_VARIABLES;i++)
     MAP_S_define_var_fijo(&dv,&(d[i]),MAP_S_TDV,MAP_S_PCV);

   MAP_S_define_var_fijo(&dv,&q,1,MAP_S_PCV);
   /* Termina la definici¢n de las variables */
   MAP_S_fin_define_var(&dv,MAP_S_SEP,cfo_ej,cfn_def);
   /* Crea un a arreglo de 10 elementos, en la memoria asociativa */
   MAP_S_crea_arreglo_de_ep(&dv,10);

   imprime_orden_de_variables_escala(&dv);// Muestra todo

   /* Definici¢n adicional de variables */
   MAP_S_define_var_ad_fijo(&dv,&v1,MAP_S_TDV,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&v2,MAP_S_TDV,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&v3,MAP_S_TDV,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo

   MAP_S_define_var_ad_fijo(&dv,&q1,MAP_S_TDV,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q2,MAP_S_TDV,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q3,MAP_S_TDV,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q4,MAP_S_TDV,MAP_S_PCV);
   imprime_orden_de_variables_escala(&dv);// Muestra todo
   MAP_S_define_var_ad_fijo(&dv,&q5,MAP_S_TDV,MAP_S_PCV);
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
   prueba_sistema_simplificado_aux();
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

