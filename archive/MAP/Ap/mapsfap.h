/*****************************************************************************

        FUNCIONES PARA LA SIMPLIFICACIàN DE "mapfap"

  Autor: Diego Gerardo Larrosa
  Fecha: 04-02-07
*****************************************************************************/

#ifndef   __MAPSFAP_H__
#define   __MAPSFAP_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "map/map2.h"


int MAP_S_activa_prueba(int activa);
int MAP_S_prueba_activada();

//#define MAP_NO_ASIGNA_VARIABLES_POR_NIVEL
//#define MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION

/*******************************************************************************
                         Variables
*******************************************************************************/

/* Sistema para la configuraci¢n del arreglo de formato de operaci¢n.
 Consiste en un arreglo de enteros:
 - primer valor: m‚todo de repetici¢n
 - hasta el pen£ltimo: indicador del tipo de operaci¢n que se puede realizar
 - £ltimo: valor de terminaci¢n
*/
/*M xima cantidad de elementos de configuraci¢n */
#define MAP_SC_MAXIMA_CANTIDAD_DE_ELEMENTOS  1024

#define MAP_SC_FIN 0// determina el valor de terminaci¢n del arreglo
/* M‚todos de repetici¢n.
 Se ubica en el primer lugar del arreglo de configuraci¢n
*/
#define MAP_SC_REPITE_ULTIMO 1// repite el £ltimo valor del arreglo
#define MAP_SC_REPITE_TODO   2// repite desde el primero al £ltimo
/* Indicador del tipo de operaci¢n
*/
#define MAP_SC_MUEV      16// movimiento, tiene que estar en todas. [2 l¡neas]

#define MAP_SC_RAIZ_     32// ra¡z cuadrada. [9]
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
// Variables auxiliares adicionales
#define MAP_SC_1AUX_  524288// agreega 1 auxiliar
#define MAP_SC_2AUX_ 1048576// agreega 2 auxiliares
#define MAP_SC_4AUX_ 2097152// agreega 4 auxiliares
#define MAP_SC_8AUX_ 4194304// agreega 8 auxiliares

#define MAP_SC_S2AU  (MAP_SC_SUMA|MAP_SC_2AUX_)// suma con 2 auxiliares agregados
#define MAP_SC_S4AU  (MAP_SC_SUMA|MAP_SC_4AUX_)
#define MAP_SC_S6AU  (MAP_SC_SUMA|MAP_SC_4AUX_|MAP_SC_2AUX_)
#define MAP_SC_S8AU  (MAP_SC_SUMA|MAP_SC_8AUX_)
#define MAP_SC_S10A  (MAP_SC_SUMA|MAP_SC_8AUX_|MAP_SC_2AUX_)
#define MAP_SC_S12A  (MAP_SC_SUMA|MAP_SC_8AUX_|MAP_SC_4AUX_)
#define MAP_SC_S14A  (MAP_SC_SUMA|MAP_SC_8AUX_|MAP_SC_4AUX_|MAP_SC_2AUX_)

#define MAP_SC_T2AU  (MAP_SC_TODO|MAP_SC_2AUX_)
#define MAP_SC_T4AU  (MAP_SC_TODO|MAP_SC_4AUX_)
#define MAP_SC_T6AU  (MAP_SC_TODO|MAP_SC_4AUX_|MAP_SC_2AUX_)
#define MAP_SC_T8AU  (MAP_SC_TODO|MAP_SC_8AUX_)
#define MAP_SC_T10A  (MAP_SC_TODO|MAP_SC_8AUX_|MAP_SC_2AUX_)
#define MAP_SC_T12A  (MAP_SC_TODO|MAP_SC_8AUX_|MAP_SC_4AUX_)
#define MAP_SC_T14A  (MAP_SC_TODO|MAP_SC_8AUX_|MAP_SC_4AUX_|MAP_SC_2AUX_)

/* Configuraciones de ejemplo */
/* Sucesi¢n generada: TODO, MUEV, MUEV, MUEV, MUEV, ... */
/*
unsigned int c_map_sc_ej1[]={
                             MAP_SC_REPITE_ULTIMO,// m‚todo de repetici¢n
                             MAP_SC_TODO,
                             MAP_SC_MUEV,
                             MAP_SC_FIN// Fin del arreglo
                            };
*/
/* Sucesi¢n generada: TODO, MUEV, TODO, MUEV, TODO, ... */
/*
unsigned int c_map_sc_ej2[]={
                             MAP_SC_REPITE_TODO,// m‚todo de repetici¢n
                             MAP_SC_TODO,
                             MAP_SC_MUEV,
                             MAP_SC_FIN// Fin del arreglo
                            };
*/

/* Define errores */
#define MAP_S_ERROR_SIN_MEMORIA            1// no hay memoria
#define MAP_S_ERROR_SIN_MEMORIA_ASOCIATIVA 2// no hay memoria asociativa

/* Define tama¤o m ximo de los arreglos auxiliares */
#define MAP_S_TAM_AUX  8// Para arreglos

/* Selecciona el control del ¡ndice de la distribuci¢n compleja */
#define MAP_S_SCI_E    0//por elemento de procesamiento
#define MAP_S_SCI_V    1//por varible

/* Configur aci¢n de niveles */
#define MAP_SC_N_FIN  -1// f¡n de configuraci¢n de niveles

/* Activa la detecci¢n de errores en las operaciones */
#define MAP_S_DETECTA_ERROR_DE_OPERACION  0// desborde y f_error

/**/
struct MAP_S_PILA_DE_FORMATO_DE_DATO{
          MAP_FORMATO_DE_DATO fd;

          struct MAP_S_PILA_DE_FORMATO_DE_DATO *ant;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

};

/* Estructura que contiene los punteros de los datos auxiliares */
struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES{
          // Auxiliares de tama¤o normal a la derecha
          int n_aux_der;// n£mero de elementos del arreglo
          int i_aux_der;// contador
          MAP_FORMATO_DE_DATO **aux_der;//arreglo de punteros
          unsigned int *dir_aux_der;// guarda un arreglo de direcciones por defecto
          
          // Auxiliares de tama¤o normal a la izquierda
          int n_aux_izq;// n£mero de elementos del arreglo
          int i_aux_izq;// contador
          MAP_FORMATO_DE_DATO **aux_izq;//arreglo de punteros
          unsigned int *dir_aux_izq;// guarda un arreglo de direcciones por defecto
          
          // Auxiliares de tama¤o doble
          int n_aux_td;// n£mero de elementos del arreglo
          int i_aux_td;// contador
          MAP_FORMATO_DE_DATO **aux_td;//arreglo de punteros
          unsigned int *dir_aux_td;// guarda un arreglo de direcciones por defecto
          
          // Auxiliares de tama¤o variable
          int n_aux_tv;// n£mero de elementos del arreglo
          int i_aux_tv;// contador
          MAP_FORMATO_DE_DATO **aux_tv;//arreglo de punteros
          unsigned int *dir_aux_tv;// guarda un arreglo de direcciones por defecto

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
          // Pila de datos resumen
          // Contiene los datos de los formtos resumen, es decir cada uno puede representar a varios formatos de datos
          // Sirve para hacer una comprobación rápida de todas las variables auxiliares
          int n_datos_r;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *ant_r;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig_r;
          
          unsigned int spc_dir;// guarda el último spc_dir que se agregó, para realizar menos cambios
          // LISTA DE ÖNDICES DE DATOS AUXILIARES
          //CON UBICACIàN ESPECIAL
          struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_ue;
          //CON UBICACIàN ESPECIAL INVERSA
          struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_ui;
          //CON UBICACIàN NO ESPECIAL
          struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_un;
          
          //EXTENCIàN DE AUXILIARES
          struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES p_au;

} MAP_S_FORMATO_DE_OPERACION;

/* Formato de operación para variables */
typedef struct MAP_S_FORMATO_DE_OPERACION_VAR{
          int cont_bits_datos_asignables;
          // Pila de datos
          // Contiene todos los datos
          int n_datos;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *ant;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

} MAP_S_FORMATO_DE_OPERACION_VAR;


/* Estructura del elemento de procesamiento */
typedef struct MAP_S_ELEMENTO_DE_PROCESAMIENTO{
          long long int tam_elemento_de_procesamiento;// tama¤o en celdas del elemento
          int desp_tam_elemento_de_procesamiento;// valor de desplazamiento, para acelerar c lculos
          int tam_operacion;// tama¤o en celdas de cada formato de operaci¢n, potencia de dos
          int desp_tam_operacion;
          int n_bits_datos_asignables;// n£mero total de bits de datos asignables
          // Informaci¢n de los datos de tama¤o normal
          int tam_dato;// tama¤o del dato en celdas
          unsigned int dto;// formato de los datos
          unsigned int primer_uno;// primer uno del formato de dato
          // formatos de datos, para el movimiento
          MAP_FORMATO_DE_DATO fd_mov1;
          MAP_FORMATO_DE_DATO fd_mov2;

          int n_msfo;// n£mero de estructuras MAP_S_FORMATO_DE_OPERACION
          MAP_S_FORMATO_DE_OPERACION *msfo;// arreglo
          int desp_ep_basico;// valor de desplazamiento, para acelerar cálculos, 
                             //desp de tam_elemento_de_procesamiento * n_msfo

          long long int n_msfo_var;// número de estructuras MAP_S_FORMATO_DE_OPERACION_VAR
          long long int i_msfo_var;// contador de inicialización
          MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var;// arreglo

          //    DISTRIBUCIàN COMPLEJA DESCENDENTE
          // Nivel
          int nivel;
          // Configuraci¢n de niveles
          int *cfn;
          // Selecciona el control del ¡ndice de la distribuci¢n compleja
          //por variable, o por elemento de procesamiento.
          int sci;// MAP_S_SCI_V: por variable
                  // MAP_S_SCI_E: por elemento de procesamiento
          // Cantidad de elementos, potencia de dos
          long long int n_2;
          // M scara de bits, para seleccionar el sector de influencia
          unsigned long long int m;
          // M scara de bits, para seleccionar la posici¢n de la variable
          unsigned long long int m2;
          // Clase de selecci¢n, todo o uno
          int dc_sel;// MAP_NO_SEL_DC  0// Selecciona uno
                     // MAP_SEL_DC     1// Selecciona todo el elemento de procesamiento
          // índice de selección
          long long int i_sel;
          // datos auxiliares para la asignaci¢n de ¡ndices multidimensionales
          int n_2_desp;// desplazamiento de bits de ¡ndice de selecci¢n. Es
                        // la cantidad de ceros de n_2.
          
          // Pila de niveles, para variables multidimensionales.
          // Contien el puntero del nivel superior.
          // Si es el primer nivel, contiene NULL
          struct MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_sup;

          //    DISTRIBUCIàN COMPLEJA ASCENDENTE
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
          
          // Para datos en punto flotante
          MAP_FORMATO_DE_DATO *exponente,// exponente
                              *mantisa;  // mantisa
          // PUNTERO AL ELEMENTO DE PROCESAMIENTO
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;
          // ARREGLO DE ÖNDICES DE SELECCIàN, PARA VARIABLES MULTIDIMENSIONALES
          int *a_i_sel;
          int *pos_ind_extra;//si un índice supera los 32 bits, se reemplaza por ind_extra
                            //en caso de no existir un nivel de mas de 32 bits, toma el valor -1
          long long int *ind_extra;//índice para el elemento mayor de 32 bits

          char normal;//indica si está normalizado
          
          // Punteros para poder quitar la variable
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *p_d;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *p_exponente;
          struct MAP_S_PILA_DE_FORMATO_DE_DATO *p_mantisa;
          MAP_S_FORMATO_DE_OPERACION_VAR *msfo;     
          int dir_niv,dir_niv_m,dir_niv_e;
          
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
          int tam;        // tama¤o en bits de la variable, y tama¤o de la mantisa para coma flotante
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
          // sirve para definir la cantidad de msfo, si es cero msfo toma la cantidad de elementos
          int nivel_basico;

} MAP_S_DEFINE_VARIABLE;


#include "map/sr/spampasr.h"




int MAP_S_inicializa_dir_msfo(MAP_S_FORMATO_DE_OPERACION *msfo);

int MAP_S_calcula_msfo(MAP_S_FORMATO_DE_OPERACION *msfo, unsigned int spc_dir);


/* Inicializa pila de formatos de datos */
int MAP_S_inicializa_pila_de_formato_de_dato(MAP_S_FORMATO_DE_OPERACION *msfo);

/* Carga un elemento a la pila de formatos de datos */
int MAP_S_carga_pila_de_formato_de_dato(MAP_S_FORMATO_DE_OPERACION *msfo);

/* Quita y elimina un elemento, del primero al £ltimo */
int MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato(
           MAP_S_FORMATO_DE_OPERACION *msfo);

/* Elimina una variable */
int MAP_S_free_var(MAP_S_DATO *d);

/* Función para poder definir la cantidad de msfo */
int MAP_S_carga_nivel_basico(MAP_S_DEFINE_VARIABLE *dv,int nivel_basico);

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
 Comienzo para la definici¢n de variables
*/
int MAP_S_comienzo_define_var(MAP_S_DEFINE_VARIABLE *dv);

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
 Se tiene que utilizar al principio, evita errores de memoria
*/
int MAP_S_inicializa(MAP_S_DEFINE_VARIABLE *dv);

/* funci¢n copia de "mapadm" */
int MAP_S_calcula_valor_minimo_potencia_de_dos(int n);

/* funci¢n copia de "mapadm" */
long long int MAP_S_calcula_valor_minimo_potencia_de_dos64(long long int n);

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
 Definici¢n de variables en punto fijo
*/
int MAP_S_define_var_fijo(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam,      // tama¤o en bits de la variable
                  int coma,     // posici¢n de la coma
                  int tipo);    // tipo de dato

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
 Definici¢n de variables en coma flotante
*/
int MAP_S_define_var_flot(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam_m,    // tama¤o en bits de la mantisa
                  int tam_e);   // tama¤o en bits del exponente

/* Compara dos datos
- 1: no hay intersecci¢n
- 0: el dato se intersecta
*/
int MAP_S_compara_formato_de_dato(unsigned int dto1,// dato 1
                                  unsigned int dir1,
                                  unsigned int dto2,// dato 2
                                  unsigned int dir2);

/* Compara los datos de la pila con el dato
- 1: no hay intersecci¢n
- 0: el dato se intersecta con alguno de la pila
*/
int MAP_S_compara_formato_de_dato_con_la_pila(
           MAP_S_FORMATO_DE_OPERACION *msfo,// contiene la pila de datos
           MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,// contiene la pila de datos
           unsigned int dto,// dato
           unsigned int dir,
           unsigned int dir_msfo);// dirección del formato de operación, para agregar a msfo

/* Obtiene el ¡ndice del £ltimo elemento */
int MAP_S_obtiene_el_indice_de_ultimo_de_cfn(int *cfn);

/* Busca nivel */
int MAP_S_busca_nivel_en_configuracion(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  int indice, int *ind);

/* Busca la ubicaci¢n del dato */
int MAP_S_busca_ubicacion_de_dato(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           MAP_S_FORMATO_DE_OPERACION *msfo,// formato de operaci¢n
           MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,// formato de operaci¢n
           unsigned int dir,                // direcci¢n del formato
           int tam,                         // tama¤o de dato
           unsigned int dto_aux,            // dato
           unsigned int *dir_aux,           // direcci¢n a buscar
           int *dir_niv);          

/* Busca la ubicaci¢n de la mantisa y el exponente, para punto flotante */
int MAP_S_busca_ubicacion_de_mantisa_y_exponente(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           MAP_S_FORMATO_DE_OPERACION *msfo,// formato de operaci¢n
           MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,// formato de operaci¢n
           unsigned int dir,                // direcci¢n del formato
           // mantisa
           int tam,                         // tama¤o de dato
           unsigned int dto_aux,            // dato
           unsigned int *dir_aux,           // direcci¢n a buscar
           // exponente
           int tam_e,                       // tama¤o de dato
           unsigned int dto_aux_e,          // dato
           unsigned int *dir_aux_e,         // direcci¢n a buscar
           int *dir_niv_m,
           int *dir_niv_e);        

/**/
int MAP_S_busca_define_var_ad_fijo(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  MAP_S_FORMATO_DE_OPERACION *msfo,
                  MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,
                  MAP_S_DATO *d,        // variable a definir
                  int tam,              // tama¤o en bits de la variable
                  int coma,             // posici¢n de la coma
                  unsigned int dto_aux, // dato
                  unsigned int dir_bit);// direcci¢n inicial por bit

/**/
int MAP_S_busca_define_var_ad_flot(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  MAP_S_FORMATO_DE_OPERACION *msfo,
                  MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,
                  MAP_S_DATO *d,          // variable a definir
                  int tam_m,              // tama¤o en bits de la mantisa
                  unsigned int dto_aux_m, // dato mantisa
                  int tam_e,              // tama¤o en bits del exponente
                  unsigned int dto_aux_e, // dato exponente
                  unsigned int dir_bit);  // direcci¢n inicial por bit

/**/
int MAP_S_busca_define_var_ad_flot_b(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  MAP_S_FORMATO_DE_OPERACION *msfo,
                  MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,
                  MAP_S_DATO *d,          // variable a definir
                  int tam_m,              // tama¤o en bits de la mantisa
                  unsigned int dto_aux_m, // dato mantisa
                  int tam_e,              // tama¤o en bits del exponente
                  unsigned int dto_aux_e, // dato exponente
                  unsigned int dir_bit);  // direcci¢n inicial por bit

/**/
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_busca_elemento_de_procesamiento_principal(
                                        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep);

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Definici¢n de variables en punto fijo, la agrega al elemento de
 procesamiento ya definido.
  Hace una b£zqueda de ubicaci¢n, del primero al £ltimo, de los formatos
 de operaci¢n

ad: adicional
*/
int MAP_S_define_var_ad_fijo(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam,      // tama¤o en bits de la variable
                  int coma,     // posici¢n de la coma
                  int tipo);    // tipo de dato

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Definici¢n de variables en punto fijo, la agrega al elemento de
 procesamiento ya definido.
  Hace una b£zqueda de ubicaci¢n, del primero al £ltimo, de los formatos
 de operaci¢n

ad: adicional

2: previamente se tiene que hacer una definici¢n como punto flotante
*/
int MAP_S_define_var_ad_fijo2(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam,      // tama¤o en bits de la variable
                  int coma,     // posici¢n de la coma
                  int tipo);    // tipo de dato

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Definici¢n de variables en coma flotante, la agrega al elemento de
 procesamiento ya definido.
  Hace una b£zqueda de ubicaci¢n, del primero al £ltimo, de los formatos
 de operaci¢n

ad: adicional
*/
int MAP_S_define_var_ad_flot(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam_m,    // tama¤o en bits de la mantisa
                  int tam_e);   // tama¤o en bits del exponente

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Definici¢n de variables en coma flotante, la agrega al elemento de
 procesamiento ya definido.
  Hace una b£zqueda de ubicaci¢n, del primero al £ltimo, de los formatos
 de operaci¢n

ad: adicional

2: previamente se tiene que hacer una definici¢n como punto fijo
*/
int MAP_S_define_var_ad_flot2(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam_m,    // tama¤o en bits de la mantisa
                  int tam_e);   // tama¤o en bits del exponente

/* Definici¢n de sub variables booleanas (1 bit)
- para punto flotante, usa la mantisa
*/
int MAP_S_define_sub_var_q(MAP_S_DATO *d, MAP_S_DATO *q, int pos);

/* Definici¢n de sub variables, mantisa
*/
int MAP_S_define_sub_var_m(MAP_S_DATO *d, MAP_S_DATO *m);

/* Definici¢n de sub variables, exponente
*/
int MAP_S_define_sub_var_e(MAP_S_DATO *d, MAP_S_DATO *e);

/* Definici¢n de sub variables booleanas (1 bit)
- para punto flotante, usa el exponente
*/
int MAP_S_define_sub_var_q_e(MAP_S_DATO *d, MAP_S_DATO *q, int pos);

/* Quita y elimina un elemento, del primero al £ltimo */
int MAP_S_quita_un_elemento_de_la_pila_de_s_dato(
           struct MAP_PILA_DE_S_DATO *pila);

/* Busca m ximo tama¤o de dato en la pila */
int MAP_S_busca_maximo_tam_de_dato_en_la_pila(struct MAP_PILA_DE_S_DATO *pila);

/* Devuelve 1 si la pila no est  vac¡a */
int MAP_S_pila_no_vacia(struct MAP_PILA_DE_S_DATO *pila);

/* Devuelve 1 si el formato de operaci¢n no est  lleno */
int MAP_S_formato_de_operacion_no_lleno(
           MAP_S_FORMATO_DE_OPERACION *msfo, int n);

/* Obtiene el ¡ndice del £ltimo elemento */
int MAP_S_obtiene_el_indice_de_ultimo(unsigned int *cfo);

/* Seg£n el ¡ndice, determina la clase de operaci¢n */
int MAP_S_obtiene_clase_de_operacion(
                    unsigned int *cfo,// Arreglo de clases de operaciones
                    unsigned int masc,// M scara de bits, para la repetici¢n
                    int i_ultimo,     // Öndice de £ltimo elemento
                    int indice);      // Öndice

/* Inicializa */
int MAP_S_inicializa_pila_de_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p_fo);

/* Carga un elemento a la pila */
int MAP_S_carga_pila_de_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p_fo);

/* Quita y elimina un elemento, del primero al £ltimo */
int MAP_S_quita_un_elemento_de_la_pila_de_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *pila);

/* Inicializa punteros a datos auxiliares */
int MAP_S_inicializa_punteros_a_datos_auxiliares(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p);

/* carga un puntero, de auxiliares de tama¤o normal a la izquierda */
int MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd);

/* carga un puntero, de auxiliares de tama¤o normal a la derecha */
int MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd);

/* carga un puntero, de auxiliares de tama¤o doble */
int MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd);

/* carga un puntero, de auxiliares de tama¤o variable */
int MAP_S_carga_puntero_a_datos_auxiliares_tam_variable(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd);


/* Carga un elemento en la pila, al cual lo inicializa y le ingresa los datos
*/
int MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p_fo,// pila a cargar
           unsigned int cl_op,// clase de operaci¢n a crear
           MAP_S_DEFINE_VARIABLE *dv,// puntero para la definici¢n de variables
           int indice,// ¡ndice del formato de operaci¢n
           int *cfn);// configura los niveles de asignaci¢n

   //if(MAP_SC_TODO==(MAP_SC_TODO&cl_op)){// Se pueden realizar todas las operaciones
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³ x1³   ³ x1³   ³ x1³   ³ x1³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ x6³ x3³ x6³ x3³ x6³ x3³ x6³ x3³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ x7³ x4³ x7³ x4³ x7³ x4³ x7³ x4³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ * ³ x5³ * ³ x5³ * ³ x5³ * ³ x5³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ * ³ x8³ * ³ x8³ * ³   ³ * ³   ³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ

   //else if(MAP_SC_DIVI==(MAP_SC_DIVI&cl_op)){
   //   ORDEN DE DATOS PARA LA DIVISIàN
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³ x1³   ³ x1³   ³ x1³   ³ x1³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³  b³ x3³  b³ x3³  a³ x3³  a³ x3³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x4³   ³ x4³   ³ x4³   ³ x4³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x5³   ³ x5³   ³ x5³   ³ x5³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   // b y a: (es 'x6' de MAP_SC_TODO)

   //else if(MAP_SC_MULT==(MAP_SC_MULT&cl_op)){
   //   ORDEN DE DATOS PARA LA MULTIPLICACIàN
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³ x1³   ³ x1³   ³ x1³   ³ x1³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³  b³ x3³  b³ x3³  a³ x3³  a³ x3³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ y4³   ³ y4³   ³   ³   ³   ³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ y5³   ³ y5³   ³   ³   ³   ³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ y6³   ³ y6³   ³   ³   ³   ³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   // b y a: (es 'x6' de MAP_SC_TODO)

   //else if(MAP_SC_RAIZ==(MAP_SC_RAIZ&cl_op)){
   //   ORDEN DE DATOS PARA LA RAÖZ CUADRADA
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³ x1³   ³ x1³   ³ x1³   ³ x1³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ x6³ x3³ x6³ x3³ x6³ x3³ x6³ x3³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ x7³ x4³ x7³ x4³ x7³ x4³ x7³ x4³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ * ³ x5³ * ³ x5³ * ³ x5³ * ³ x5³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ * ³  a³ * ³  a³ * ³   ³ * ³   ³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   // a: (es 'x8' de MAP_SC_TODO)

   //else if(MAP_SC_SUMA==(MAP_SC_SUMA&cl_op)){
   //   ORDEN DE DATOS PARA LA SUMA DE 2 AUXILIARES
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³ x1³   ³ x1³   ³ x1³   ³ x1³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x2³   ³ x2³   ³ x2³   ³ x2³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x3³   ³ x3³   ³ x3³   ³ x3³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x4³   ³ x4³   ³ x4³   ³ x4³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x5³   ³ x5³   ³ x5³   ³ x5³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   // x2: (es 's' de MAP_SC_TODO)

   //else if(MAP_SC_OPBI==(MAP_SC_OPBI&cl_op)){
   //   ORDEN DE DATOS PARA LAS OPERACIONES BINARIAS
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³ x1³   ³ x1³   ³ x1³   ³ x1³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x2³   ³ x2³   ³ x2³   ³ x2³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x3³   ³ x3³   ³ x3³   ³ x3³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x4³   ³ x4³   ³ x4³   ³ x4³ 4
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   // x2: (es 's' de MAP_SC_TODO)

   //else if(MAP_SC_OPUN==(MAP_SC_OPUN&cl_op)){
   //   ORDEN DE DATOS PARA LAS OPERACIONES UNARIAS
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³ x1³   ³ x1³   ³ x1³   ³ x1³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x2³   ³ x2³   ³ x2³   ³ x2³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x3³   ³ x3³   ³ x3³   ³ x3³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 4
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   // x2: (es 's' de MAP_SC_TODO)

   //else if(MAP_SC_MUEV==(MAP_SC_MUEV&cl_op)){
   //   ORDEN DE DATOS PARA EL MOVIMIENTO DE DATOS
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³ x1³   ³ x1³   ³ x1³   ³ x1³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x2³   ³ x2³   ³ x2³   ³ x2³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 4
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   // x2: (es 's' de MAP_SC_TODO)

   //else{// por defecto
   // msfo->clases_de_op=MAP_SC_MUEV;
   //   ORDEN DE DATOS PARA EL MOVIMIENTO DE DATOS
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³ x1³   ³ x1³   ³ x1³   ³ x1³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ x2³   ³ x2³   ³ x2³   ³ x2³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 4
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   // x2: (es 's' de MAP_SC_TODO)

   //if(cl_op&MAP_SC_EFLO_){
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³ e ³   ³   ³   ³   ³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   // e: auxiliar para contener el exponente, para variables en punto
   // flotante. Tiene la mitad de tama¤o que las variables.

   //if(cl_op&MAP_SC_EDES_){
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³ d ³   ³   ³   ³   ³   ³   ³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   // d: auxiliar para contener el desbordamiento. Tiene un bit.

   // AUXILIAREES AGREGADOS:
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³ A4³   ³ A4³   ³ A4³   ³ A4³   ³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ A4³   ³ A4³   ³ A4³   ³ A4³   ³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ A2³   ³ A2³   ³ A2³ A8³ A2³ A8³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ A8³   ³ A8³   ³ A8³ A8³ A8³ A8³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ A8³ A8³ A8³ A8³ A8³ A8³ A8³ A8³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ

   //if(cl_op&MAP_SC_2AUX_){// Se agregan auxiliares
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ A2³   ³ A2³   ³ A2³   ³ A2³   ³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ

   //if(cl_op&MAP_SC_4AUX_){// Se agregan auxiliares
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³ A4³   ³ A4³   ³ A4³   ³ A4³   ³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ A4³   ³ A4³   ³ A4³   ³ A4³   ³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ

   //if(cl_op&MAP_SC_8AUX_){// Se agregan auxiliares
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 1 bit
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 2
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 3
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 4
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³   ³   ³   ³ 5
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³   ³   ³   ³   ³   ³ A8³   ³ A8³ 6
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ A8³   ³ A8³   ³ A8³ A8³ A8³ A8³ 7
   //  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
   //  ³ A8³ A8³ A8³ A8³ A8³ A8³ A8³ A8³ 8
   //  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   //    8   7   6   5   4   3   2   1







/* Separaci¢n de celdas de los datos datos */
#define MAP_S_SEPARACION_MINIMA 2
/* N£mero de datos no asignables por cada formato de operaci¢n */
//#define MAP_S_NUMERO_DE_DATOS_NO_ASIGNABLES 5
#define MAP_S_NUMERO_DE_DATOS_NO_ASIGNABLES 0

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
 F¡n de la definici¢n de variables

 PROCESO:
 - Determina el tama¤o del formato de operaci¢n, a partir de la variable
 de mayor tama¤o.
 - Ordena las variables definidas, en el patr¢n de formatos de operaci¢n
*/
int MAP_S_fin_define_var(MAP_S_DEFINE_VARIABLE *dv,
                         int separacion1,// n£mero de celdas de separaci¢n entre cada bit
                                        //de todos los datos (primer_uno), generalmente '2'
                         unsigned int *cfo1,// configura el arreglo de formato de operaci¢n
                         int *cfn1);// configura los niveles de asignaci¢n

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Crea un elemento de procesamiento
 - El tama¤o del elemento de procesamiento es fijo
 - Reemplaza a la funci¢n 'MAP_S_fin_define_var'
 - Crea un elemento en el primer nivel
*/
int MAP_S_crea_elemento_de_procesamiento(
           MAP_S_DEFINE_VARIABLE *dv,
           long long int numero_de_formatos_operacion,// cantidad de formatos de operaci¢n
           int tam_de_formatos_de_operacion,// tama¤o de formatos de operaci¢n
           int separacion1,// n£mero de celdas de separaci¢n entre cada bit
                           //de todos los datos (primer_uno), generalmente '2'
           unsigned int *cfo1,// configura el arreglo de formato de operaci¢n
           int *cfn1);// configura la asignaci¢n de niveles

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
 Crea un arreglo de elementos de procesamiento, y lo ubica
en la memoria asociativa.
*/
int MAP_S_crea_arreglo_de_ep(MAP_S_DEFINE_VARIABLE *dv,long long int cantidad_de_ep);

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
 Libera la memoria asignada al elemento de procesamiento
*/
int MAP_S_libera_define_var(MAP_S_DEFINE_VARIABLE *dv);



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
 procesamiento, y no hay l¡mite en la cantidad de niveles.
  En el primer nivel se guardan todas las variables, de los
 diferentes niveles. Cada nivel posee un espacio de memoria, en el
 cual puede acumular variables. El espacio de memoria para cada
 nivel, se puede modificar.
  El primer nivel es el de mayor cantidad de celdas, y en los
 siguientes niveles va disminuyendo.

 DEFINICIàN DE NIVELES:
 ---------------------
  Se tiene que definir el primer nivel, el cual sirve de base
 para el siguiente, de esa manera se forman todos los niveles.

 DEFINICIàN DE VARIABLES POR NIVELES:
 -----------------------------------
  Se tiene que indicar el nivel y los datos de la variable.

 CONFIGURACIàN DE NIVELES:
 ------------------------
  Consiste en seleccionar dos cosas:
 - Selecciona todo el nivel
 - Selecciona un elemento del nivel, y se tiene que indicar el
 ¡ndice del elemento.

 OPERACIONES CON VARIABLES:
 -------------------------
  No se puede seleccionar todo, en los niveles comprendidos entre el
 nivel en el que se realiza la operaci¢n, y el nivel menor, indicado
 por una variable.

 1- VARIABLES DE UN MISMO NIVEL, QUE SE PROCESAN EN EL MISMO NIVEL:
   No es necesaria la configuraci¢n de niveles.
   
 2- VARIABLES DE UN MISMO NIVEL, QUE SE PROCESAN EN UN NIVEL MAYOR:
   Se tiene que seleccionar un ¡ndice por cada nivel, hasta llegar al
  nivel de las variables.
   
 3- VARIABLES DE DISTINTOS NIVELES, QUE SE PROCESAN EN EL NIVEL
    MAYOR, INDICADO POR UNA VARIABLE:
   Se tiene que seleccionar un ¡ndice por cada nivel, desde el mayor
  hasta llegar al menor.
    
 4- VARIABLES DE DISTINTOS NIVELES, QUE SE PROCESAN EN UN NIVEL
    MAYOR, A LAS VARIABLES:
   Se tiene que seleccionar un ¡ndice por cada nivel, hasta llegar al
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

 VENTAJAS DE LA PROGRAMACIàN MULTIDIMENSIONAL:
 --------------------------------------------
 - A mayor nivel, mayor es la cantidad de variables que se pueden
 definir
 - A menor nivel, mayor es la capacidad de procesamiento en
 paralelo
  Conbinando estas caracter¡sticas se pueden crear programas de un
 bu‚n rendimiento.
 

 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
********************************************************************/

/**/
int MAP_S_carga_variables(
           MAP_S_DEFINE_VARIABLE *dv,
           MAP_S_FORMATO_DE_OPERACION *msfo,
           MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,
           int indice);

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Crea un sub elemento de procesamiento
 - El tama¤o del elemento de procesamiento es fijo
 - Reemplaza a la funci¢n 'MAP_S_fin_define_var'
 - Crea un elemento en otro nivel
*/
int MAP_S_crea_sub_elemento_de_procesamiento(
           MAP_S_DEFINE_VARIABLE *dv,
           MAP_S_DEFINE_VARIABLE *dv_sub,
           long long int numero_de_partes);// cantidad de elementos en que se divide

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Cambia el control del ¡ndice de la distribuci¢n compleja, para
  un elemento de procesamiento.
*/
int MAP_S_cambia_dc_ci(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           int control);// configuraci¢n de control de ¡ndice
                        // MAP_S_SCI_E //por elemento de procesamiento
                        // MAP_S_SCI_V //por variable

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---

  niv: con selecci¢n de nivel
*/
int MAP_S_cambia_dc_ci_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// nivel inferior
           int nivel,// nivel en el que se realiza el cambio
           int control);// configuraci¢n de control de ¡ndice
                       // MAP_S_SCI_E //por elemento de procesamiento
                       // MAP_S_SCI_V //por variable

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Cambia la forma de selecci¢n y el ¡ndice de la distribuci¢n compleja,
  para un elemento de procesamiento.
*/
int MAP_S_cambia_dc_fsi(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int dc_sel,                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno
           int i_sel);                // configuraci¢n de ¡ndice

/* --- FUNCIàN UTILIZADA POR EL USUARIO --- */
int MAP_S_cambia_dc_fsi_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int nivel,
           int dc_sel,                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno
           int i_sel);                // configuraci¢n de ¡ndice

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Cambia la forma de selecci¢n de la distribuci¢n compleja,
  para un elemento de procesamiento.
*/
int MAP_S_cambia_dc_fs(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int dc_sel);               // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno

/* --- FUNCIàN UTILIZADA POR EL USUARIO --- */
int MAP_S_cambia_dc_fs_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int nivel,
           int dc_sel);               // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Cambia el ¡ndice de la distribuci¢n compleja,
  para un elemento de procesamiento.
*/
int MAP_S_cambia_dc_fi(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int i_sel);                // configuraci¢n de ¡ndice

/* --- FUNCIàN UTILIZADA POR EL USUARIO --- */
int MAP_S_cambia_dc_fi_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int nivel,
           int i_sel);                // configuraci¢n de ¡ndice

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Cambia el ¡ndice de la distribuci¢n compleja,
  para una variable.
*/
int MAP_S_cambia_indice_de_variable(
                          int nivel,
                          MAP_S_DATO *d,// variable a configurar
                          int i_sel);   // configuraci¢n de ¡ndice

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Cambia el ¡ndice de la distribuci¢n compleja,
  para una variable.
*/
int MAP_S_cambia_indice_de_variable64(
                          int nivel,
                          MAP_S_DATO *d,// variable a configurar
                          long long int i_sel);   // configuraci¢n de ¡ndice

/* --- FUNCIàN UTILIZADA POR EL USUARIO ---
  Busca el elemento de procesamiento que posee el mismo nivel
*/
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_busca_nivel(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_inf,// nivel inferior
           int nivel);// nivel



/*******************************************************************************
                         Operaciones
*******************************************************************************/


/*******************************************************************
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE

  Est  basado en el sistema de coma fija o punto fijo.

            CARACTERÖSTICAS:
            ---------------
 - Mantisa y exponente en complemento a dos
 - El m ximo tama¤o de la mantisa, es el m ximo tama¤o de un
  n£mero en punto fijo
 - El m ximo tama¤o del exponente, es la mitad del m ximo
  tama¤o de un n£mero en punto fijo
 - En la normalizaci¢n se dejan dos bits de signo, a la
  izquierda. De esta manera se evita el desbordamiento en la
  suma y la resta, y se simplifica la ra¡z cuadrada.
 - Al invertir la mantisa, no se incrementa.
 
  NORMALIZACIàN:
  -------------
  Se dejan dos bits de signo, a la izquierda. Permite la
 simplificaci¢n de algunos c lculos, pero se pierde un bit en la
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

  PASOS EN LA MULTIPLICACIàN:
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

  PASOS EN LA DIVISIàN:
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

  PASOS EN LA RAÖZ CUADRADA:
  -------------------------
 - Transladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra¡z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Transladar el resultado.


        REPRESENTACIàN DE NéMEROS CON DESBORDAMIENTO:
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


  CORRECCIàN DE ERRORES EN EL DESBORDAMIENTO DE LA SUMA DE MANTISAS:
  -----------------------------------------------------------------

  Ejemplo de sumas de dos bits:
 ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
 ³-Primer n£mero  ³ 00³ 01³ 10³ 11³ 00³ 01³ 10³ 11³ 00³ 01³ 10³ 11³ 00³ 01³ 10³ 11³
 ³                ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³
 ³-Segundo n£mero ³ 00³ 00³ 00³ 00³ 01³ 01³ 01³ 01³ 10³ 10³ 10³ 10³ 11³ 11³ 11³ 11³
 ³                ³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³
 ³-Resultado      ³ 00³ 01³ 10³ 11³ 01³ 10³ 11³ 00³ 10³ 11³ 00³ 01³ 11³ 00³ 01³ 10³
 ³-Bit indicador  ³ 0 ³ 0 ³ 0 ³ 0 ³ 0 ³ 0 ³ 0 ³ 1 ³ 0 ³ 0 ³ 1 ³ 1 ³ 0 ³ 1 ³ 1 ³ 1 ³
 ³de signo de     ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³
 ³desbordamiento  ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ Suma decimal   ³  0³  1³ -2³ -1³  0³  1³ -2³ -1³  0³  1³ -2³ -1³  0³  1³ -2³ -1³
 ³                ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³
 ³                ³  0³  0³  0³  0³  1³  1³  1³  1³ -2³ -2³ -2³ -2³ -1³ -1³ -1³ -1³
 ³                ³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³
 ³                ³  0³  1³ -2³ -1³  1³  2³ -1³  0³ -2³ -1³ -4³ -3³ -1³  0³ -3³ -2³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ Desbordamiento ³   ³   ³   ³   ³   ³ X ³   ³   ³   ³   ³ X ³ X ³   ³   ³ X ³   ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ Signo          ³ + ³ + ³ - ³ - ³ + ³ + ³ - ³ + ³ - ³ - ³ - ³ - ³ - ³ + ³ - ³ - ³
 ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ

    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
********************************************************************/




/* * * * * * * * *  DETECTA ERRORES * * * * * * * * * * */

/* Detecta errores en la relaci¢n de las variables. Deben pertenecer
 al mismo elemento de procesamiento, o a un sub elemento */
#ifndef MAP_S_CONTROL_DE_RELACION_DE_VARIABLES
 #define MAP_S_CONTROL_DE_RELACION_DE_VARIABLES  1
#endif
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
              unsigned int *spc_dir);             // direcci¢n de la distribuci¢n compleja

/* Calcula dir de la distribuci¢n compleja, a partir del elemento de procesamiento */
int MAP_S_calcula_dir_de_distribucion_compleja(
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal,// elemento de procesamiento principal
              unsigned int *spc_dir);             // direcci¢n de la distribuci¢n compleja

/* Calcula la direcci¢n de la distribuci¢n compleja, de una variable */
int MAP_S_calcula_dir_distribucion_compleja_de_var(
              MAP_S_DATO *var,
              unsigned int *spc_dir);              // direcci¢n de la distribuci¢n compleja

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
                    MAP_FORMATO_DE_DATO *desborde);// auxiliar 2

/* Desplaza 'a', hasta que coincida con la coma */
int MAP_S_ordena_la_coma(
                    MAP *map,
                    unsigned int spc_dato,  // dato de la distribuci¢n compleja
                    unsigned int spc_dir,   // direcci¢n de la distribuci¢n compleja
                    MAP_FORMATO_DE_DATO *a, // dato
                    MAP_FORMATO_DE_DATO *x1,// auxiliar 1
                    int coma);              // posici¢n final de la coma

/* Crea un sub formato de dato */
int MAP_S_crea_sub_formato_de_dato(
                  MAP_FORMATO_DE_DATO *fd_i,// inicial
                  MAP_FORMATO_DE_DATO *fd_s,// sub formato de dato
                  unsigned int dto,         // dato del sub formato de dato
                  int tam,                  // tama¤o del sub formato de dato
                  int pos);                 // posici¢n del sub formato de dato

/* Controla la relaci¢n de tres variables */
int MAP_S_controla_relacion_de_variables_3(
           MAP_S_DATO *v1, MAP_S_DATO *v2, MAP_S_DATO *v3);

/* Controla la relaci¢n de dos variables */
int MAP_S_controla_relacion_de_variables_2(
           MAP_S_DATO *v1, MAP_S_DATO *v2);

/* Calcula el formato de dato */
int MAP_S_calcula_formato_de_dato(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_ini,           // formato inicial
           MAP_FORMATO_DE_DATO *fd_des);          // formato destino

/* Sector que se utiliza del formato de operaci¢n */
#define MAP_S_FO_DERECHA    0
#define MAP_S_FO_IZQUIERDA  1

/*
  -----------------------------------------------------------------------
   Definici¢n de algoritmos para la busqueda de la ubicaci¢n del
  formato de operaci¢n
  -----------------------------------------------------------------------
*/
/* Algoritmo que calcula la ubicaci¢n, bas ndose en el primer formato de dato */
#define MAP_S_ALGORITMO_POR_PRIMER_FD 1
#define MAP_S_ALGORITMO_POR_FD_MEDIO  2
/*
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
int MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *izq_o_der,                        // izquierda o derecha
          int *pos,                              // dato de posici¢n
          unsigned int t_op_izq,                 // tipo de operaci¢n izquierda
          unsigned int t_op_der,                 // tipo de operaci¢n derecha
          MAP_FORMATO_DE_DATO *fd1);             // formato de dato 1
#endif
*/
/* B£squeda para datos auxiliares adicionales
*/
/*
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
int MAP_S_busca_ubicacion_de_formato_de_operacion_mitad_01_ad(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *izq_o_der,                        // izquierda o derecha
          int *pos,                              // dato de posici¢n
          unsigned int t_op_izq,                 // tipo de operaci¢n izquierda
          unsigned int t_op_der,                 // tipo de operaci¢n derecha
          unsigned int t_op_ad,                  // tipo de operaci¢n adicional
          MAP_FORMATO_DE_DATO *fd1);             // formato de dato 1
#endif
*/
/* Para operaciones de tama¤o normal */
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
int MAP_S_busca_ubicacion_de_formato_de_operacion_01(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                     // tipo de operaci¢n izquierda
          MAP_FORMATO_DE_DATO *fd1);             // formato de dato 1
//#endif
/* Cambia el algoritmo para buscar la ubicaci¢n del formato de operaci¢n */
//#ifndef MAP_S_CONTROL_DE_UFOM
// #define MAP_S_CONTROL_DE_UFOM  MAP_S_ALGORITMO_POR_PRIMER_FD
//#endif

/* Funci¢n que sirve para buscar una ubicaci¢n para realizar las distintas
 operaciones con la mitad de tama¤o, para tres */
/*
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
int MAP_S_busca_ubicacion_de_formato_de_operacion_3_mitad(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *izq_o_der,                        // izquierda o derecha
          int *pos,                              // dato de posici¢n
          unsigned int t_op_izq,                 // tipo de operaci¢n izquierda
          unsigned int t_op_der,                 // tipo de operaci¢n derecha
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2,              // formato de dato 2
          MAP_FORMATO_DE_DATO *fd3);             // formato de dato 3
#endif
*/

/*
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
int MAP_S_busca_ubicacion_de_formato_de_operacion_2_mitad(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *izq_o_der,                        // izquierda o derecha
          int *pos,                              // dato de posici¢n
          unsigned int t_op_izq,                 // tipo de operaci¢n izquierda
          unsigned int t_op_der,                 // tipo de operaci¢n derecha
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2);             // formato de dato 2
#endif
*/
/* Cambia el algoritmo para buscar la ubicaci¢n del formato de operaci¢n */
//#ifndef MAP_S_CONTROL_DE_UFO
// #define MAP_S_CONTROL_DE_UFO  MAP_S_ALGORITMO_POR_PRIMER_FD
//#endif

/* Funci¢n que sirve para buscar una ubicaci¢n para realizar las distintas
 operaciones de tama¤o normal, para tres */
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
int MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                     // tipo de operaci¢n
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2,              // formato de dato 2
          MAP_FORMATO_DE_DATO *fd3);             // formato de dato 3
//#endif

//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
int MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                     // tipo de operaci¢n
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2);             // formato de dato 2
//#endif
/* Algoritmo por primer dato */
#define MAP_S_ALGORITMO_POR_PRIMER_D 1
/* Algoritmo por ultimo dato */
#define MAP_S_ALGORITMO_POR_ULTIMO_D 2

/* Cambia el algoritmo para buscar el tipo de dato */
#ifndef MAP_S_CONTROL_DE_TD
 #define MAP_S_CONTROL_DE_TD  MAP_S_ALGORITMO_POR_ULTIMO_D
#endif

/* Busca el tipo de dato que se utilizar  para realizar la operaci¢n,
 para tres datos */
int MAP_S_busca_tipo_de_dato_3(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Determina si se procesa en punto fijo o punto flotante */
int MAP_S_punto_fijo_o_punto_flotante_3(
           MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

int MAP_S_punto_fijo_o_punto_flotante_2(
           MAP_S_DATO *a, MAP_S_DATO *r);

/* Para la comparaci¢n */
int MAP_S_calcula_datos_inversos(unsigned int primer_uno,
                                 MAP_FORMATO_DE_DATO *x1,
                                 MAP_FORMATO_DE_DATO *x2,
                                 MAP_FORMATO_DE_DATO *x3,
                                 MAP_FORMATO_DE_DATO *x4,

                                 MAP_FORMATO_DE_DATO *xi1,
                                 MAP_FORMATO_DE_DATO *xi2,
                                 MAP_FORMATO_DE_DATO *xi3,
                                 MAP_FORMATO_DE_DATO *xi4);

/*
    Datos guardados:
 xi1  ------  en  ------>  x1
 xi2  ------  en  ------>  x2
 xi3  ------  en  ------>  x3
 xi4  ------  en  ------>  x4

 x1   ------  en  ------>  xi3
 x2   ------  en  ------>  xi4

    Datos perdidos:
 x3
 x4
*/
int MAP_S_carga_datos_inversos(MAP *map,
                               unsigned int spc_dato,
                               unsigned int spc_dir,
                               MAP_FORMATO_DE_DATO *x1,
                               MAP_FORMATO_DE_DATO *x2,
                               MAP_FORMATO_DE_DATO *x3,
                               MAP_FORMATO_DE_DATO *x4,

                               MAP_FORMATO_DE_DATO *xi1,
                               MAP_FORMATO_DE_DATO *xi2,
                               MAP_FORMATO_DE_DATO *xi3,
                               MAP_FORMATO_DE_DATO *xi4);

/*
    Datos guardados:
 x1   ------  en  ------>  xi1
 x2   ------  en  ------>  xi2
 x3   ------  en  ------>  xi3
 x4   ------  en  ------>  xi4

 xi1  ------  en  ------>  x3
 xi2  ------  en  ------>  x4

    Datos perdidos:
 xi3
 xi4
*/
int MAP_S_descarga_datos_inversos(MAP *map,
                                  unsigned int spc_dato,
                                  unsigned int spc_dir,
                                  MAP_FORMATO_DE_DATO *x1,
                                  MAP_FORMATO_DE_DATO *x2,
                                  MAP_FORMATO_DE_DATO *x3,
                                  MAP_FORMATO_DE_DATO *x4,

                                  MAP_FORMATO_DE_DATO *xi1,
                                  MAP_FORMATO_DE_DATO *xi2,
                                  MAP_FORMATO_DE_DATO *xi3,
                                  MAP_FORMATO_DE_DATO *xi4);



/*************************************************************/
/*************** EXTENSIàN A COMA FLOTANTE *******************/

int MAP_S_max_tam_3(int tam1, int tam2, int tam3);

unsigned int MAP_S_max_u_tam_3(unsigned int tam1, unsigned int tam2, unsigned int tam3);

int MAP_S_max_tam_2(int tam1, int tam2);

unsigned int MAP_S_max_u_tam_2(unsigned int tam1, unsigned int tam2);

/* escala auxiliares */
int MAP_S_escala_auxiliares_5(int tam, unsigned int dto,
           MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
           MAP_FORMATO_DE_DATO *x3,
           MAP_FORMATO_DE_DATO *x4, MAP_FORMATO_DE_DATO *x5);// auxiliares del exponente

/* escala auxiliares */
int MAP_S_escala_auxiliares_4(int tam, unsigned int dto,
           MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
           MAP_FORMATO_DE_DATO *x3,
           MAP_FORMATO_DE_DATO *x4);// auxiliares del exponente

/* escala auxiliares */
int MAP_S_escala_auxiliares_3(int tam, unsigned int dto,
           MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
           MAP_FORMATO_DE_DATO *x3);// auxiliares del exponente

/* escala auxiliares */
int MAP_S_escala_auxiliares_2(int tam, unsigned int dto,
           MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2);// auxiliares del exponente

/* escala auxiliares */
int MAP_S_escala_auxiliares_1(int tam, unsigned int dto,
                              MAP_FORMATO_DE_DATO *x1);// auxiliares del exponente

/* Traslada y escala dato*/
int MAP_S_traslada_y_escala(
                MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                unsigned int spc_dir_ant, unsigned int spc_dir_aux,
                MAP_FORMATO_DE_DATO *fd_salida,
                MAP_FORMATO_DE_DATO *fd_destino,
                MAP_FORMATO_DE_DATO *x,
                MAP_FORMATO_DE_DATO *fd_mov);

/* Escala y traslada dato*/
int MAP_S_escala_y_traslada(
                MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                unsigned int spc_dir_ant, unsigned int spc_dir_aux,
                MAP_FORMATO_DE_DATO *fd_salida,
                MAP_FORMATO_DE_DATO *fd_destino,
                MAP_FORMATO_DE_DATO *x,
                MAP_FORMATO_DE_DATO *fd_mov);


/* No selecciona ninguna operaci¢n */
#define MAP_SC_NO_OP      0xffffffff


/* Cambia de punto flotante a punto fijo
 caa: con auxiliares adicionales
*/
int MAP_S_cambia_de_punto_flotante_a_punto_fijo_caa(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_des,           // formato destino
           int coma,                              // coma del punto fijo
           int ind_x);                            // ¡ndice del auxiliar adicional

/* Cambia de punto flotante a punto fijo
- psr: para la suma y la resta
- Los auxiliares los guarda a la derecha
*/
int MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_des,           // formato destino
           int coma,                              // coma del punto fijo
           int ind_x,                             // ¡ndice del auxiliar
           int *limita);                          // limita la b£squeda a la izquierda

/* Cambia de punto flotante a punto fijo
- pm: para la multiplicaci¢n
- Los auxiliares los guarda a la derecha
*/
/*
int MAP_S_cambia_de_punto_flotante_a_punto_fijo_pm(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_des,           // formato destino
           int coma,                              // coma del punto fijo
           int ind_x,                             // ¡ndice del auxiliar
           int *limita);                           // limita la b£squeda a la izquierda
*/

/* Cambia de punto fijo a punto flotante, a la derecha
- psr: para la suma y la resta
- Los auxiliares los guarda a la izquierda
*/
int MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_des_m,         // formato destino mantisa
           MAP_FORMATO_DE_DATO *fd_des_e,         // formato destino exponente
           unsigned int dato_mantisa,             // dato de la mantisa
           unsigned int dato_exponente,           // dato del exponente
           int tam_mant,                          // tama¤o de la mantisa
           int tam_exp,                           // tama¤o del exponente
           int ind_xm,                           // ¡ndice del auxiliar 1 mantisa
           int ind_xe);                          // ¡ndice del auxiliar 1 exponente

/* Cambia de punto fijo a punto flotante, a la izquierda
- pm: para la multiplicaci¢n
- Los auxiliares los guarda a la derecha
*/
int MAP_S_cambia_de_punto_fijo_a_punto_flotante_pm(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_des_m,         // formato destino mantisa
           MAP_FORMATO_DE_DATO *fd_des_e,         // formato destino exponente
           unsigned int dato_mantisa,             // dato de la mantisa
           unsigned int dato_exponente,           // dato del exponente
           int tam_mant,                          // tama¤o de la mantisa
           int tam_exp,                           // tama¤o del exponente
           int ind_xm,                            // ¡ndice del auxiliar 1 mantisa
           int ind_xe);                           // ¡ndice del auxiliar 1 exponente


/* Selecci¢n de suma o resta, para la funci¢n de coma flotante */
#define MAP_S_SELECCIONA_SUMA_FLOTANTE  1
#define MAP_S_SELECCIONA_RESTA_FLOTANTE 2

/*
  PASOS EN LA SUMA Y LA RESTA:
  ---------------------------
 - Trasladar la mantisa y el exponente.
 - Comparar los exponentes.
 - Ordenar las mantisas y los exponentes, como resultado de la
  comparaci¢n. El mayor arriba.
 - Restar exponentes.
 - Ordenar la coma de la mantisa de abajo.
 - Sumar o restar mantisas. 
 - Normalizar resultado a la derecha, para prevenir desbordamiento.
 - Normalizar resultado.
 - Agrupar las normalizaciones, por medio del decremento del
  exponente, resultado de la normalizaci¢n, para las mantisas
  que fueron normalizadas a la derecha. Si hay normalizaci¢n a la
  derecha, el resultado de la otra normalizaci¢n es cero.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Trasladar el resultado.
*/

int MAP_S_suma_o_resta_flotante(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r,
                                int seleccion_de_proceso);




/*************** EXTENSIàN A COMA FLOTANTE *******************/
/*************************************************************/


/********************* ARITMTICA ***********************/

/* Suma_n a y b, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int MAP_S_suma_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                 MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Suma a y b, el resultado lo escribe en r

 PUNTO FIJO:
 ----------

    CARACTERÖSTICAS DE "a, b y r":
    
 - Pueden pertenecer a cualquier parte del arreglo multidimensional
 - Pueden pertenecer a distintas partes del arreglo multidimensional
 - Pueden tener cualquier tama¤o
 - Pueden tener tama¤os distintos
 - Pueden tener posiciones de coma distintas

    CARACTERÖSTICAS DE LA SUMA:

 - Calcula el desbordamiento
 - No calcula el posible desbordamiento producido al unificar las comas
*/
int MAP_S_suma(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Resta a y b, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int MAP_S_resta_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Resta a y b, el resultado lo escribe en r
*/
int MAP_S_resta(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/*

  PASOS EN LA MULTIPLICACIàN:
  --------------------------
 - Trasladar mantisas.
 - Multiplicar mantisas.
 - Normalizar resultado.
 - Trasladar exponentes.
 - Sumar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Trasladar el resultado.
                                celda
    8   7   6   5   4   3   2   1
  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
  ³  b³ x1³  b³ x1³  a³ x1³  a³ x1³ 1 bit
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x3³   ³ x3³   ³ x3³   ³ x3³ 3
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x4³   ³ x4³   ³   ³   ³   ³ 4
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x5³   ³ x5³   ³   ³   ³   ³ 5
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x6³   ³ x6³   ³   ³   ³   ³ 6
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
  b: multiplicando
  a: multiplicador
  s: producto
  x1,x2,x3,x4,x5,x6: auxiliares
*/

/* Multiplica a y b, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int MAP_S_multiplicacion_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                           MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Multiplica a y b, el resultado lo escribe en r
*/
int MAP_S_multiplicacion(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/*
MAP_CAMBIO

  PASOS EN LA DIVISIàN:
  --------------------
 - Trasladar mantisas.
 - Dividir mantisas.
 - Normalizar resultado.
 - Trasladar exponentes.
 - Restar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Trasladar el resultado.
                                celda
    8   7   6   5   4   3   2   1
  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
  ³  b³ x1³  b³ x1³  a³ x1³  a³ x1³ 1 bit
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x3³   ³ x3³   ³ x3³   ³ x3³ 3
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x4³   ³ x4³   ³ x4³   ³ x4³ 4
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x5³   ³ x5³   ³ x5³   ³ x5³ 5
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 6
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
  b: divisor
  a: dividendo
  s: cociente
  x1,x2,x3,x4,x5: auxiliares
*/

/* Divide a y b, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int MAP_S_division_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Divide a y b, el resultado lo escribe en r
*/
int MAP_S_division(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);


/********************* MATEMµTICA ***********************/


/*
MAP_CAMBIO

  PASOS EN LA RAÖZ CUADRADA:
  -------------------------
 - Trasladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra¡z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Trasladar el resultado.
                                celda
    8   7   6   5   4   3   2   1
  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
  ³  a³ x1³  a³ x1³   ³ x1³   ³ x1³ 1 bit
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x6³ x3³ x6³ x3³ x6³ x3³ x6³ x3³ 3
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x7³ x4³ x7³ x4³ x7³ x4³ x7³ x4³ 4
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ * ³ x5³ * ³ x5³ * ³ x5³ * ³ x5³ 5
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ * ³   ³ * ³   ³ * ³   ³ * ³   ³ 6
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
  b: radicando
  s: cociente
  x1,x2,x3,x4,x5,x6,x7: auxiliares
  *: bits utilizados pero no modificados
*/

/* Obtiene la ra¡z cuadrada de a, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int MAP_S_raiz_cuadrada_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r);

/* Obtiene la ra¡z cuadrada de a, el resultado lo escribe en r
*/
int MAP_S_raiz_cuadrada(MAP_S_DATO *a, MAP_S_DATO *r);



/********************* BOOLEANAS ***********************/

/* Obtiene una or
 - n: con selecci¢n de nivel
*/
int MAP_S_or_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
               MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una or */
int MAP_S_or(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una and
 - n: con selecci¢n de nivel
*/
int MAP_S_and_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una and */
int MAP_S_and(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una xor
 - n: con selecci¢n de nivel
*/
int MAP_S_xor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una xor */
int MAP_S_xor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una nand
 - n: con selecci¢n de nivel
*/
int MAP_S_nand_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                 MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una nand */
int MAP_S_nand(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una nor
 - n: con selecci¢n de nivel
*/
int MAP_S_nor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una nor */
int MAP_S_nor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una xnor
 - n: con selecci¢n de nivel
*/
int MAP_S_xnor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                 MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una xnor */
int MAP_S_xnor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);

/* Obtiene una not
 - n: con selecci¢n de nivel
*/
int MAP_S_not_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *r);

/* Obtiene una not */
int MAP_S_not(MAP_S_DATO *a, MAP_S_DATO *r);



/**************** MANIPULACIàN DE BITS ******************/

/* Suma uno.
 Procesa los n£meros como enteros sin signo.
 - n: con selecci¢n de nivel
*/
int MAP_S_incremento_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a);

/* Suma uno.
 Procesa los n£meros como enteros sin signo.
*/
int MAP_S_incremento(MAP_S_DATO *a);

/* Resta uno.
 Procesa los n£meros como enteros sin signo.
 - n: con selecci¢n de nivel
*/
int MAP_S_decremento_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a);

/* Resta uno.
 Procesa los n£meros como enteros sin signo.
*/
int MAP_S_decremento(MAP_S_DATO *a);

/* Desplazamiento de n bits a la derecha
 - n: con selecci¢n de nivel
*/
int MAP_S_desplazamiento_d_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                             MAP_S_DATO *a, int n_bits);

/* Desplazamiento de n bits a la derecha */
int MAP_S_desplazamiento_d(MAP_S_DATO *a, int n_bits);

/* Desplazamiento de n bits a la izquierda
 - n: con selecci¢n de nivel
*/
int MAP_S_desplazamiento_i_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                             MAP_S_DATO *a, int n_bits);

/* Desplazamiento de n bits a la izquierda */
int MAP_S_desplazamiento_i(MAP_S_DATO *a, int n_bits);



/********************* CONVERSIàN ***********************/

/* Convierte de complemento a uno a complemento a dos
 - n: con selecci¢n de nivel
*/
int MAP_S_convierte_de_c1_a_c2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                 MAP_S_DATO *a);

/* Convierte de complemento a uno a complemento a dos
*/
int MAP_S_convierte_de_c1_a_c2(MAP_S_DATO *a);

/* Convierte de complemento a dos a complemento a uno
 - n: con selecci¢n de nivel
*/
int MAP_S_convierte_de_c2_a_c1_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                 MAP_S_DATO *a);

/* Convierte de complemento a dos a complemento a uno
*/
int MAP_S_convierte_de_c2_a_c1(MAP_S_DATO *a);




/********************* COMPLEMENTO **********************/


/* Invierte los n£meros
 - n: con selecci¢n de nivel
*/
int MAP_S_invierte_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a);

/* Invierte los n£meros
*/
int MAP_S_invierte(MAP_S_DATO *a);



/********************* COMPARACIàN **********************/

/* a igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_igual_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q);

/* a igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q);


/* MENOR FLOTANTE:

   TABLA DE LA VERDAD:
   ------------------

   ei: bit indicador de igualdad de la comparaci¢n del exponente
   er: bit resultado de la comparaci¢n del exponente
   mr: bit resultado de la comparaci¢n de la mantisa
   
   ms: bit indicador del signo de 'a'
   md: bit indicador de que los signos de las mantisas son distintos

   algoritmo:
   s=er
   si (ei==1){ s=0 y s=mr}
   si (md==1){ s=0 y s=ms}
 ÚÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
 ³md³ms³ei³er³mr³   ³ s ³dec³
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 0³ 0³ 0³   ³ 0 ³ 0 ³  er
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 0³ 0³ 1³   ³ 0 ³ 1 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 0³ 1³ 0³   ³ 1 ³ 2 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 0³ 1³ 1³   ³ 1 ³ 3 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 1³ 0³ 0³   ³ 0 ³ 4 ³  mr
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 1³ 0³ 1³   ³ 1 ³ 5 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 1³ 1³ 0³   ³ 0 ³ 6 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 1³ 1³ 1³   ³ 1 ³ 7 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 0³ 0³ 0³   ³ 0 ³ 8 ³  er
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 0³ 0³ 1³   ³ 0 ³ 9 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 0³ 1³ 0³   ³ 1 ³ 10³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 0³ 1³ 1³   ³ 1 ³ 11³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 1³ 0³ 0³   ³ 0 ³ 12³  mr
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 1³ 0³ 1³   ³ 1 ³ 13³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 1³ 1³ 0³   ³ 0 ³ 14³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 1³ 1³ 1³   ³ 1 ³ 15³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 0³ 0³ 0³   ³ 0 ³ 16³  ms
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 0³ 0³ 1³   ³ 0 ³ 17³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 0³ 1³ 0³   ³ 0 ³ 18³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 0³ 1³ 1³   ³ 0 ³ 19³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 1³ 0³ 0³   ³ 0 ³ 20³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 1³ 0³ 1³   ³ 0 ³ 21³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 1³ 1³ 0³   ³ 0 ³ 22³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 1³ 1³ 1³   ³ 0 ³ 23³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 0³ 0³ 0³   ³ 1 ³ 24³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 0³ 0³ 1³   ³ 1 ³ 25³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 0³ 1³ 0³   ³ 1 ³ 26³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 0³ 1³ 1³   ³ 1 ³ 27³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 1³ 0³ 0³   ³ 1 ³ 28³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 1³ 0³ 1³   ³ 1 ³ 29³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 1³ 1³ 0³   ³ 1 ³ 30³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 1³ 1³ 1³   ³ 1 ³ 31³  "
 ÀÄÄÁÄÄÁÄÄÁÄÄÁÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   

*/

/* a menor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_menor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q);

/* a menor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_menor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q);

/* a mayor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_mayor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q);

/* a mayor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_mayor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q);

/* a menor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_menor_o_igual_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q);

/* a menor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_menor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q);

/* a mayor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_mayor_o_igual_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q);

/* a mayor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_mayor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q);


/*
  Ejemplos:
 - Mantisa:............. 8 bits
 - Exponente:........... 4 bits
 
  CERO:        1000 00000000
  + infinito:  0111 00111111
  - infinito:  0111 11000000
int MAPOLUE_si_el_exponente_indica_cero(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r)     // resultado
- el primer bit de r queda en cero
*/


/* a es positivo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_mayor_o_igual_que_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *a, MAP_S_DATO *q);

/* a es positivo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_mayor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q);

/* a es negativo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_menor_o_igual_que_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *a, MAP_S_DATO *q);

/* a es negativo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_menor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q);

/* a es positivo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_positivo_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *q);

/* a es positivo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_positivo(MAP_S_DATO *a, MAP_S_DATO *q);

/* a es negativo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_negativo_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *q);

/* a es negativo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_negativo(MAP_S_DATO *a, MAP_S_DATO *q);


/* Si a es cero, escribe uno en el primer bit de r
*/
int MAP_S_si_es_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                       MAP_S_DATO *a, MAP_S_DATO *r);

/* Si a no es cero, escribe uno en el primer bit de r
*/
int MAP_S_si_no_es_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r);

/************* CONTROL DE FLUJO DE PROGRAMA **************/

/* Si q es uno copia a en b
 - n: con selecci¢n de nivel
*/
int MAP_S_si_q_es_uno_copia_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                              MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b);

/* Si q es uno copia a en b
*/
int MAP_S_si_q_es_uno_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b);

/* Si q es cero copia a en b
 - n: con selecci¢n de nivel
*/
int MAP_S_si_q_es_cero_copia_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                               MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b);

/* Si q es cero copia a en b
*/
int MAP_S_si_q_es_cero_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b);


/* Normaliza
*/
int MAP_S_normaliza_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a);







/********************* ASIGNACIàN ***********************/

/* Copia a en r
 - n: con selecci¢n de nivel
*/
int MAP_S_copia_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *r);

/* Copia a en r */
int MAP_S_copia(MAP_S_DATO *a, MAP_S_DATO *r);

/* Asigna entero de 32 bits
 - n: con selecci¢n de nivel
*/
int MAP_S_asig_ent_32_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                        MAP_S_DATO *a, int numero);

/* Asigna entero de 32 bits */
int MAP_S_asig_ent_32(MAP_S_DATO *a, int numero);

/* Asigna entero de 64 bits
 - n: con selecci¢n de nivel
*/
int MAP_S_asig_ent_64_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                        MAP_S_DATO *a, long long int numero);

/* Asigna entero de 64 bits */
int MAP_S_asig_ent_64(MAP_S_DATO *a, long long int numero);


/* Asigna entero de 64 bits
 - n: con selecci¢n de nivel
*/
int MAP_S_asig_ent_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, long long int numero);

/* Asigna entero de 64 bits */
int MAP_S_asig_ent(MAP_S_DATO *a, long long int numero);

/* Asigna flotante de 128 bits
 - n: con selecci¢n de nivel
*/
int MAP_S_asig_flot_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                      MAP_S_DATO *a, long double numero);

/* Asigna flotante de 128 bits */
int MAP_S_asig_flot(MAP_S_DATO *a, long double numero);



/********************* PROCESO EN SERIE ***********************/

/* Asigna flotante de 128 bits, en serie.
  El ¡ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
 - n: con selecci¢n de nivel
*/
int MAP_S_asig_flot_serie_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                            MAP_S_DATO *a, long double numero, int indice);

/* Asigna flotante de 128 bits, en serie.
  El ¡ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
*/
int MAP_S_asig_flot_serie(MAP_S_DATO *a, long double numero, int indice);

/* Lee flotante de 128 bits, en serie.
  El ¡ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
 - n: con selecci¢n de nivel
*/
long double MAP_S_lee_flot_serie_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *a, int indice);

/* Lee flotante de 128 bits, en serie.
  El ¡ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
*/
long double MAP_S_lee_flot_serie(MAP_S_DATO *a, int indice);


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
 
     X: ubicación de los auxiliares disponibles
     S: auxiliares adicionales
     A: resguardo de los datos que estaban en S
     Y: su contenido no se modifica

PROCESO DE ENTRADA:
 El proceso se divide en varias etapas:
  1- Comienzo, guarda la información que se en cuentra 
    en S en la posición A.
  2- Escribir celdas, empezando de la posición n-1 en caso de
    escribir n celdas, hasta la posición cero.
  3- Borrar el auxiliar (0, c3).
  4- Trasladar el contenido de la primer celda a la 
    posición (0, c3).
  5- Desplazar los ocho auxiliares de c1 un bit a la derecha.
  6- Desplazar el auxiliar (0, c3) ocho bits a la izquierda.
  7- Repetir los pasos 5 y 6, tantas veces como celdas tenga 
    el dato a escribir.
  8- Escalar y trasladar el contenido de (0, c3) a la variable
    correspondiente.
  9- Restaurar el contenido de A en la posición S  
 División del proceso por funciones:
  comienzo 
  escribe_celdas
  ordena_para_la_entrada
  restaura
   
PROCESO DE SALIDA:
 El proceso también se divide en varias etapas:
  1- Comienzo, guarda la información que se en cuentra 
    en S en la posición A.
  2- Trasladar y escala el contenido de una variable al 
    auxiliar (0, c3).
  3- Trasladar los primeros ocho bits del aux (0, c3) a la 
    primer celda.
  4- Desplazar los ocho auxiliares de c1 un bit a la izquierda.
  5- Desplazar el auxiliar (0, c3) ocho bits a la derecha.
  6- Repetir los pasos 4 y 5, tantas veces como celdas tenga 
    el dato a leer.   
  7- Leer celdas, empezando de la posición n-1 en caso de
    escribir n celdas, hasta la posición cero.
  8- Restaurar el contenido de A en la posición S  
 División del proceso por funciones:
  comienzo, es el mismo de la entrada 
  ordena_para_la_salida
  lee_celdas
  restaura, es el mismo de la entrada
 
TENER EN CUENTA:
 - Siempre que halla una función Comienzo tiene que haber una 
   función Restaura.
 - La función Comienzo se inicia solamente con un indicador 
   de nivel, y tiene que ser el mismo que en la función Restaura.
 - Las únicas operaciones admitidas entre Comienzo y Restaura
   son las de Escribe_celdas, Lee_celdas, Ordena_para_la_entrada y
   Ordena_para_la_salida.
 
-------------------------------------------------------------*/

/* Comienzo, para la entrada y salida por celda
eysc: entrada y salida por celda
*/
int MAP_S_eysc_comienzo_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,int activa_pos,int *_pos);

/* Restaura, para la entrada y salida por celda
eysc: entrada y salida por celda
*/
int MAP_S_eysc_restaura_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,int pos);

/* Ordena para la salida.
Actualiza los valores para poder leerlos por celda.
*/
int MAP_S_eysc_ordena_para_la_salida_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                       int n_celdas,int ind_y,int pos);

/* Ordena para la entrada.
Actualiza los valores una vez escritos por celda.
*/
int MAP_S_eysc_ordena_para_la_entrada_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                       int n_celdas,int ind_y,int pos);

/* Primer funcion
Si exponente es 1 procesa el exponente, de lo contrario procesa la mantisa
para flotantes.
activa_pos: es para saber si ya se buscó pos
*/
int MAP_S_eysc_extrae_var_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                            MAP_S_DATO *a,int ind_y,int exp,
                            int activa_pos,int *_pos);
                            
/* Ultima funcion
Actualiza los valores una vez escritos por celda.
Si exponente es 1 procesa el exponente, de lo contrario procesa la mantisa
para flotantes.
*/
int MAP_S_eysc_ingresa_var_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                             MAP_S_DATO *a,int ind_y,int exp,int pos);

/*******************************************************************************
                         Operaciones Compuestas
*******************************************************************************/



//OC: Operaciones compuestas

/**/
#define MAP_S_OC_CANTIDAD_DE_AUX_MAX  40

/* Estructura para contener todas las variables auxiliares, y los datos de
 la memoria.
*/
struct MAP_S_OC_AUX{
         MAP *map;
         unsigned int spc_dato,spc_dir;
         MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
         MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;
         MAP_S_FORMATO_DE_OPERACION *msfo;
         //Tama¤o m ximo de los auxiliares
         int rr;// representaci¢n de reales
         int tam,tam_m,tam_e;
         int coma;
         unsigned int dto,dto_m,dto_e;
         int tipo_de_dato;

         //Auxiliares adicionales
         int nx;// cantidad de auxiliares del arreglo
         MAP_FORMATO_DE_DATO **x;// arreglo de auxiliares de tama¤o normal
         //Arreglo que contiene la serie de variables auxiliares adicionales
         //asignadas, sirve para comparar y saber si se puede asignar otra
         //variable en un lugar determinado.
         int cont;// ¡ndice del auxiliar del arreglo
         MAP_FORMATO_DE_DATO fd_aux[MAP_S_OC_CANTIDAD_DE_AUX_MAX];// arreglo de auxiliares
         
};

/* Estructura para datos del sistema para operaciones compuestas */
typedef struct MAP_S_OC_DATO{
          // representaci¢n de reales
          unsigned int rr;// arreglo de bits indicadores
                            // 1: punto fijo
                            // 2: punto flotante
                            
          // Para datos en punto fijo
          MAP_FORMATO_DE_DATO d;// dato
          // Para datos en punto flotante
          MAP_FORMATO_DE_DATO e,// exponente
                              m;  // mantisa

} MAP_S_OC_DATO;


int MAP_S_OC_calcula_tam( MAP_S_DATO *a);

int MAP_S_OC_calcula_tam_e( MAP_S_DATO *a);


int MAP_S_OC_carga_fijo(struct MAP_S_OC_AUX *oc,
                        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal,
                        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                        MAP_S_FORMATO_DE_OPERACION *msfo,
                        MAP *map,
                        unsigned int spc_dato,
                        unsigned int spc_dir,
                        int tam,
                        int coma);

int MAP_S_OC_carga_flot(struct MAP_S_OC_AUX *oc,
                        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal,
                        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                        MAP_S_FORMATO_DE_OPERACION *msfo,
                        MAP *map,
                        unsigned int spc_dato,
                        unsigned int spc_dir,
                        int tam_m,
                        int tam_e,
                        unsigned int dto_m,
                        unsigned int dto_e);


/* Si un formato se intersecta, devuelve 0, si no devuelve 1
*/
int MAP_S_OC_compara_con_arreglo(struct MAP_S_OC_AUX *oc,
                                 MAP_FORMATO_DE_DATO *fd);

int MAP_S_OC_carga_aux(struct MAP_S_OC_AUX *oc, MAP_FORMATO_DE_DATO aux);

/*
*/
int MAP_S_OC_define_var(struct MAP_S_OC_AUX *oc, MAP_S_OC_DATO *d);

/* Definici¢n de variables booleanas (1 bit), y en punto fijo
*/
int MAP_S_OC_define_var_q(struct MAP_S_OC_AUX *oc, MAP_S_OC_DATO *d);


/* Definici¢n de variables enteras, y en punto fijo, Del tama¤o de la mantisa
*/
int MAP_S_OC_define_var_m(struct MAP_S_OC_AUX *oc, MAP_S_OC_DATO *d);

/* Definici¢n de variables enteras, y en punto fijo, Del tama¤o del exponente
*/
int MAP_S_OC_define_var_e(struct MAP_S_OC_AUX *oc, MAP_S_OC_DATO *d);



/* Definici¢n de sub variables booleanas (1 bit)
- para punto flotante, usa la mantisa
*/
int MAP_S_OC_define_sub_var_q(struct MAP_S_OC_AUX *oc,
                              MAP_S_OC_DATO *d, MAP_S_OC_DATO *q, int pos);

/* Definici¢n de sub variables, mantisa
*/
int MAP_S_OC_define_sub_var_m(struct MAP_S_OC_AUX *oc,
                              MAP_S_OC_DATO *d, MAP_S_OC_DATO *m);

/* Definici¢n de sub variables, exponente
*/
int MAP_S_OC_define_sub_var_e(struct MAP_S_OC_AUX *oc,
                              MAP_S_OC_DATO *d, MAP_S_OC_DATO *e);

/* Definici¢n de sub variables booleanas (1 bit)
- para punto flotante, usa el exponente
*/
int MAP_S_OC_define_sub_var_q_e(struct MAP_S_OC_AUX *oc,
                                MAP_S_OC_DATO *d, MAP_S_OC_DATO *q, int pos);


/* Funci¢n para inicializar las operaciones compuestas

    ACCIONES:
    --------
 - Busca un formato de operaci¢n
 - Transforma a y b, basado en c
 - Crea dos variables (sa y sb)
 - copia a en sa, y b en sb
*/
int MAP_S_OC_inicializa_3(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          struct MAP_S_OC_AUX *oc,
                          unsigned int t_op,// todo y adicionales
                          MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r,// entrada
                          int rr,
                          MAP_S_OC_DATO *sa, MAP_S_OC_DATO *sb);// salida

/* Funci¢n para inicializar las operaciones compuestas

    ACCIONES:
    --------
 - Busca un formato de operaci¢n
 - Transforma a y b, basado en b
 - Crea dos variables (sa y sb)
 - copia a en sa, y b en sb
*/
int MAP_S_OC_inicializa_2(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          struct MAP_S_OC_AUX *oc,
                          unsigned int t_op,// todo y adicionales
                          MAP_S_DATO *a, MAP_S_DATO *b,// entrada
                          int rr,
                          MAP_S_OC_DATO *sa, MAP_S_OC_DATO *sb);// salida


/* Funci¢n para inicializar las operaciones compuestas

    ACCIONES:
    --------
 - Busca un formato de operaci¢n
 - Transforma a, basado en r
 - Crea una variable (sa)
 - copia a en sa

 is: de 1 salida
*/
int MAP_S_OC_inicializa_2_1s(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          struct MAP_S_OC_AUX *oc,
                          unsigned int t_op,// todo y adicionales
                          MAP_S_DATO *a, MAP_S_DATO *r,// entrada
                          int rr,
                          MAP_S_OC_DATO *sa);// salida


/* Funci¢n para inicializar las operaciones compuestas

    ACCIONES:
    --------
 - Busca un formato de operaci¢n
 - Crea una variable (sa)
 - copia a en sa
*/
int MAP_S_OC_inicializa_1(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          struct MAP_S_OC_AUX *oc,
                          unsigned int t_op,// todo y adicionales
                          MAP_S_DATO *r,// entrada
                          int rr,
                          MAP_S_OC_DATO *sa);// salida



/* Funci¢n para finalizar las operaciones compuestas

    ACCIONES:
    --------
*/
int MAP_S_OC_finaliza(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          struct MAP_S_OC_AUX *oc,
                          MAP_S_OC_DATO *a,
                          MAP_S_DATO *r);// salida






/*
  PASOS EN LA SUMA Y LA RESTA:
  ---------------------------
 - Trasladar la mantisa y el exponente.
 - Comparar los exponentes.
 - Ordenar las mantisas y los exponentes, como resultado de la
  comparaci¢n. El mayor arriba.
 - Restar exponentes.
 - Ordenar la coma de la mantisa de abajo.
 - Sumar o restar mantisas. 
 - Normalizar resultado a la derecha, para prevenir desbordamiento.
 - Normalizar resultado.
 - Agrupar las normalizaciones, por medio del decremento del
  exponente, resultado de la normalizaci¢n, para las mantisas
  que fueron normalizadas a la derecha. Si hay normalizaci¢n a la
  derecha, el resultado de la otra normalizaci¢n es cero.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Trasladar el resultado.
*/

int MAP_S_OC_suma_o_resta_flotante(struct MAP_S_OC_AUX *oc,
                       MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r,
                       int seleccion_de_proceso);


/*************** EXTENSIàN A COMA FLOTANTE *******************/
/*************************************************************/




/********************* ARITMTICA ***********************/

/* Suma a y b, el resultado lo escribe en r
*/
int MAP_S_OC_suma(struct MAP_S_OC_AUX *oc,
                  MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r);


/* Resta a y b, el resultado lo escribe en r
*/
int MAP_S_OC_resta(struct MAP_S_OC_AUX *oc,
                   MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r);


/*

  PASOS EN LA MULTIPLICACIàN:
  --------------------------
 - Trasladar mantisas.
 - Multiplicar mantisas.
 - Normalizar resultado.
 - Trasladar exponentes.
 - Sumar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Trasladar el resultado.
                                celda
    8   7   6   5   4   3   2   1
  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
  ³  b³ x1³  b³ x1³  a³ x1³  a³ x1³ 1 bit
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x3³   ³ x3³   ³ x3³   ³ x3³ 3
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x4³   ³ x4³   ³   ³   ³   ³ 4
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x5³   ³ x5³   ³   ³   ³   ³ 5
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x6³   ³ x6³   ³   ³   ³   ³ 6
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
  b: multiplicando
  a: multiplicador
  s: producto
  x1,x2,x3,x4,x5,x6: auxiliares
*/

/* Multiplica a y b, el resultado lo escribe en r
*/
int MAP_S_OC_multiplicacion(struct MAP_S_OC_AUX *oc,
                            MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r);

/*
  PASOS EN LA DIVISIàN:
  --------------------
 - Trasladar mantisas.
 - Dividir mantisas.
 - Normalizar resultado.
 - Trasladar exponentes.
 - Restar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Trasladar el resultado.
                                celda
    8   7   6   5   4   3   2   1
  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
  ³  b³ x1³  b³ x1³  a³ x1³  a³ x1³ 1 bit
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x3³   ³ x3³   ³ x3³   ³ x3³ 3
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x4³   ³ x4³   ³ x4³   ³ x4³ 4
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³ x5³   ³ x5³   ³ x5³   ³ x5³ 5
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 6
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
  b: divisor
  a: dividendo
  s: cociente
  x1,x2,x3,x4,x5: auxiliares
*/

/* Divide a y b, el resultado lo escribe en r
*/
int MAP_S_OC_division(struct MAP_S_OC_AUX *oc,
                      MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r);


/********************* MATEMµTICA ***********************/


/*
  PASOS EN LA RAÖZ CUADRADA:
  -------------------------
 - Trasladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra¡z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Trasladar el resultado.
                                celda
    8   7   6   5   4   3   2   1
  ÚÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
  ³  a³ x1³  a³ x1³   ³ x1³   ³ x1³ 1 bit
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x2³  s³ x2³  s³ x2³  s³ x2³  s³ 2
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x6³ x3³ x6³ x3³ x6³ x3³ x6³ x3³ 3
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ x7³ x4³ x7³ x4³ x7³ x4³ x7³ x4³ 4
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ * ³ x5³ * ³ x5³ * ³ x5³ * ³ x5³ 5
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³ * ³   ³ * ³   ³ * ³   ³ * ³   ³ 6
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 7
  ÃÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
  ³   ³   ³   ³   ³   ³   ³   ³   ³ 8
  ÀÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
  b: radicando
  s: cociente
  x1,x2,x3,x4,x5,x6,x7: auxiliares
  *: bits utilizados pero no modificados
*/

/* Obtiene la ra¡z cuadrada de a, el resultado lo escribe en r
*/
int MAP_S_OC_raiz_cuadrada(struct MAP_S_OC_AUX *oc,
                           MAP_S_OC_DATO *a, MAP_S_OC_DATO *r);




/********************* BOOLEANAS ***********************/

/* Obtiene una or
*/
int MAP_S_OC_or(struct MAP_S_OC_AUX *oc,
                MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r);


/* Obtiene una and
*/
int MAP_S_OC_and(struct MAP_S_OC_AUX *oc,
                 MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r);


/* Obtiene una xor
*/
int MAP_S_OC_xor(struct MAP_S_OC_AUX *oc,
                 MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r);


/* Obtiene una nand
*/
int MAP_S_OC_nand(struct MAP_S_OC_AUX *oc,
                  MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r);


/* Obtiene una nor
*/
int MAP_S_OC_nor(struct MAP_S_OC_AUX *oc,
                 MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r);


/* Obtiene una xnor
*/
int MAP_S_OC_xnor(struct MAP_S_OC_AUX *oc,
                  MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *r);


/* Obtiene una not
*/
int MAP_S_OC_not(struct MAP_S_OC_AUX *oc,
                 MAP_S_OC_DATO *a, MAP_S_OC_DATO *r);




/**************** MANIPULACIàN DE BITS ******************/

/* Suma uno.
 Procesa los n£meros como enteros sin signo.
*/
int MAP_S_OC_incremento(struct MAP_S_OC_AUX *oc, MAP_S_OC_DATO *a);


/* Resta uno.
 Procesa los n£meros como enteros sin signo.
*/
int MAP_S_OC_decremento(struct MAP_S_OC_AUX *oc, MAP_S_OC_DATO *a);


/* Desplazamiento de n bits a la derecha
*/
int MAP_S_OC_desplazamiento_d(struct MAP_S_OC_AUX *oc,
                              MAP_S_OC_DATO *a, int n_bits);


/* Desplazamiento de n bits a la izquierda
*/
int MAP_S_OC_desplazamiento_i(struct MAP_S_OC_AUX *oc,
                              MAP_S_OC_DATO *a, int n_bits);



/********************* CONVERSIàN ***********************/

/* Convierte de complemento a uno a complemento a dos
*/
int MAP_S_OC_convierte_de_c1_a_c2(struct MAP_S_OC_AUX *oc, MAP_S_OC_DATO *a);


/* Convierte de complemento a dos a complemento a uno
*/
int MAP_S_OC_convierte_de_c2_a_c1(struct MAP_S_OC_AUX *oc, MAP_S_OC_DATO *a);




/********************* COMPLEMENTO **********************/


/* Invierte los n£meros
*/
int MAP_S_OC_invierte(struct MAP_S_OC_AUX *oc, MAP_S_OC_DATO *a);




/********************* COMPARACIàN **********************/

/* a igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_OC_igual(struct MAP_S_OC_AUX *oc,
                   MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *q);



/* MENOR FLOTANTE:

   TABLA DE LA VERDAD:
   ------------------

   ei: bit indicador de igualdad de la comparaci¢n del exponente
   er: bit resultado de la comparaci¢n del exponente
   mr: bit resultado de la comparaci¢n de la mantisa
   
   ms: bit indicador del signo de 'a'
   md: bit indicador de que los signos de las mantisas son distintos

   algoritmo:
   s=er
   si (ei==1){ s=0 y s=mr}
   si (md==1){ s=0 y s=ms}
 ÚÄÄÂÄÄÂÄÄÂÄÄÂÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
 ³md³ms³ei³er³mr³   ³ s ³dec³
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 0³ 0³ 0³   ³ 0 ³ 0 ³  er
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 0³ 0³ 1³   ³ 0 ³ 1 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 0³ 1³ 0³   ³ 1 ³ 2 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 0³ 1³ 1³   ³ 1 ³ 3 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 1³ 0³ 0³   ³ 0 ³ 4 ³  mr
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 1³ 0³ 1³   ³ 1 ³ 5 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 1³ 1³ 0³   ³ 0 ³ 6 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 0³ 1³ 1³ 1³   ³ 1 ³ 7 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 0³ 0³ 0³   ³ 0 ³ 8 ³  er
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 0³ 0³ 1³   ³ 0 ³ 9 ³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 0³ 1³ 0³   ³ 1 ³ 10³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 0³ 1³ 1³   ³ 1 ³ 11³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 1³ 0³ 0³   ³ 0 ³ 12³  mr
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 1³ 0³ 1³   ³ 1 ³ 13³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 1³ 1³ 0³   ³ 0 ³ 14³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 0³ 1³ 1³ 1³ 1³   ³ 1 ³ 15³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 0³ 0³ 0³   ³ 0 ³ 16³  ms
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 0³ 0³ 1³   ³ 0 ³ 17³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 0³ 1³ 0³   ³ 0 ³ 18³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 0³ 1³ 1³   ³ 0 ³ 19³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 1³ 0³ 0³   ³ 0 ³ 20³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 1³ 0³ 1³   ³ 0 ³ 21³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 1³ 1³ 0³   ³ 0 ³ 22³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 0³ 1³ 1³ 1³   ³ 0 ³ 23³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 0³ 0³ 0³   ³ 1 ³ 24³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 0³ 0³ 1³   ³ 1 ³ 25³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 0³ 1³ 0³   ³ 1 ³ 26³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 0³ 1³ 1³   ³ 1 ³ 27³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 1³ 0³ 0³   ³ 1 ³ 28³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 1³ 0³ 1³   ³ 1 ³ 29³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 1³ 1³ 0³   ³ 1 ³ 30³  "
 ÃÄÄÅÄÄÅÄÄÅÄÄÅÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ 1³ 1³ 1³ 1³ 1³   ³ 1 ³ 31³  "
 ÀÄÄÁÄÄÁÄÄÁÄÄÁÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ
   

*/

/* a menor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_OC_menor(struct MAP_S_OC_AUX *oc,
                   MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *q);


/* a mayor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_OC_mayor(struct MAP_S_OC_AUX *oc,
                   MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *q);


/* a menor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_OC_menor_o_igual(struct MAP_S_OC_AUX *oc,
                           MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *q);


/* a mayor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_OC_mayor_o_igual(struct MAP_S_OC_AUX *oc,
                      MAP_S_OC_DATO *a, MAP_S_OC_DATO *b, MAP_S_OC_DATO *q);



/*
  Ejemplos:
 - Mantisa:............. 8 bits
 - Exponente:........... 4 bits
 
  CERO:        1000 00000000
  + infinito:  0111 00111111
  - infinito:  0111 11000000
int MAPOLUE_si_el_exponente_indica_cero(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r)     // resultado
- el primer bit de r queda en cero
*/


/* a es positivo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_OC_mayor_o_igual_que_cero(struct MAP_S_OC_AUX *oc,
                                    MAP_S_OC_DATO *a, MAP_S_OC_DATO *q);


/* a es negativo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_OC_menor_o_igual_que_cero(struct MAP_S_OC_AUX *oc,
                                    MAP_S_OC_DATO *a, MAP_S_OC_DATO *q);


/* a es positivo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_OC_positivo(struct MAP_S_OC_AUX *oc,
                      MAP_S_OC_DATO *a, MAP_S_OC_DATO *q);


/* a es negativo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_OC_negativo(struct MAP_S_OC_AUX *oc,
                      MAP_S_OC_DATO *a, MAP_S_OC_DATO *q);



/************* CONTROL DE FLUJO DE PROGRAMA **************/

/* Si q es uno copia a en b
*/
int MAP_S_OC_si_q_es_uno_copia(struct MAP_S_OC_AUX *oc,
                      MAP_S_OC_DATO *q, MAP_S_OC_DATO *a, MAP_S_OC_DATO *b);


/* Si q es cero copia a en b
*/
int MAP_S_OC_si_q_es_cero_copia(struct MAP_S_OC_AUX *oc,
                  MAP_S_OC_DATO *q, MAP_S_OC_DATO *a, MAP_S_OC_DATO *b);










/********************* ASIGNACIàN ***********************/

/* Copia a en r
*/
int MAP_S_OC_copia(struct MAP_S_OC_AUX *oc,
                   MAP_S_OC_DATO *a, MAP_S_OC_DATO *r);


/* Asigna entero de 32 bits
*/
int MAP_S_OC_asig_ent_32(struct MAP_S_OC_AUX *oc,
                         MAP_S_OC_DATO *a, int numero);


/* Asigna entero de 64 bits
*/
int MAP_S_OC_asig_ent_64(struct MAP_S_OC_AUX *oc,
                         MAP_S_OC_DATO *a, long long int numero);



/* Asigna entero de 64 bits
*/
int MAP_S_OC_asig_ent(struct MAP_S_OC_AUX *oc,
                      MAP_S_OC_DATO *a, long long int numero);


/* Asigna flotante de 128 bits
*/
int MAP_S_OC_asig_flot(struct MAP_S_OC_AUX *oc,
                       MAP_S_OC_DATO *a, long double numero);




/********************* PROCESO EN SERIE ***********************/

/* Asigna flotante de 128 bits, en serie.
  El ¡ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
*/
int MAP_S_OC_asig_flot_serie(struct MAP_S_OC_AUX *oc,
                             MAP_S_OC_DATO *a, long double numero, int indice);


/* Lee flotante de 128 bits, en serie.
  El ¡ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
*/
long double MAP_S_OC_lee_flot_serie(struct MAP_S_OC_AUX *oc,
                                    MAP_S_OC_DATO *a, int indice);



/**************************************************/

long double MAP_S_OC_comparacion_binaria_01(long double v1, long double v2);

long double MAP_S_OC_comparacion_binaria_02(long double v1, long double v2);

#ifdef __cplusplus
}
#endif

#endif
