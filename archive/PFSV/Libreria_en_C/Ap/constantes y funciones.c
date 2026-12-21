/*****************************************************************************

                      CONSTANTES
                      DE LA
                      SIMULACIàN DE LA MEMORIA ASOCIATIVA

CREADOR: DIEGO GERARDO LARROSA
FECHA: 26-09-04
*****************************************************************************/


//DEFINE EL TIPO DE SISTEMA (5: PRIMER SISTEMA, 6: SEGUNDO SISTEMA)
#define CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP  6
//DEFINE LA CANTIDAD DE TIPOS DE SALTOS EN CASCADA
#define CANTIDAD_DE_SALTOS_MAP   1
//DEFINE LA CANTIDAD DE TIPOS DE SALTOS ADICIONALES
#define CANTIDAD_DE_SALTOS_ADICIONAL_MAP   0
//DEFINE HASTA 16 TIPOS DE SALTOS EN CASCADA
#define SALTO1_MAP                                                          1
#define SALTO2_MAP                                                          1
#define SALTO3_MAP                                                          1
#define SALTO4_MAP                                                          1
#define SALTO5_MAP                                                          1
#define SALTO6_MAP                                                          1
#define SALTO7_MAP                                                          1
#define SALTO8_MAP                                                          1
#define SALTO9_MAP                                                          1
#define SALTO10_MAP                                                         1
#define SALTO11_MAP                                                         1
#define SALTO12_MAP                                                         1
#define SALTO13_MAP                                                         1
#define SALTO14_MAP                                                         1
#define SALTO15_MAP                                                         1
#define SALTO16_MAP                                                         1
//DEFINE LA CANTIDAD DE BITS POR CELDA
#define CANTIDAD_DE_BITS_MAP   4//por defecto cada celda contiene cuatro bits
//NORMALIZACIàN
// Opciones de definici¢n:
//          NO_NORMALIZA_PATRON_MAP
//          NORMALIZA_PATRON_MAP
//          NORMALIZA_PATRON_MASCARA_MAP
#ifndef NORMALIZA_PATRON_MASCARA_MAP
 #ifndef NORMALIZA_PATRON_MAP
  #define NORMALIZA_PATRON_MAP//valor por defecto
 #endif
#endif

//CARGA LA MµSCARA PARA LA CANTIDAD DE BITS POR CELDA
#define MASCARA_DATOS_CELDA_MAP  0x1
typedef  unsigned char  BYTE;
typedef  unsigned char  CELDA;//hasta 8 bits
//MµSCARAS DE BITS, PARA EL CàDIGO DE OPERACIàN
#define  E_MAP  0x1//Escritura en paralelo
#define  H_MAP  0x2//Habilita cascada
#define  A_MAP  0x4//Cascada ascendente

#define  B_MAP  0x0//B£squeda en paralelo
#define  N_MAP  0x0//No habilita cascada
#define  D_MAP  0x0//Cascada descendente
struct UNIDAD_PALABRA {
          CELDA   d;
          BYTE    q;
};
typedef struct MAP {// estructura de datos
                    //"UNA POR CADA BLOQUE"
          int         t_b_2;  // tama¤o del bloque (t_p_2 * bloque)
          int         i_b_i;  // ¡ndice inferior del bloque
          int         i_b_s;  // ¡ndice soperior del bloque
          int         t_p_2;  // tama¤o del patr¢n (potencia de dos)
          int         m_p_2;  // m scara del patr¢n
          int         bloque; // cantidad de palabras
          int         patron; // tama¤o del patr¢n asignado
          struct MAP  *map;   // tipo pila
} MAP;
typedef struct MAP_GENERAL {//ESTRUCTURA DE DATOS
                            //"UNA POR CADA SISTEMA"
          struct UNIDAD_PALABRA *p; // arreglo de palabras
          int                  tam; // cantidad m xima de palabras
          struct MAP          *map; // pila ordenada, de estructuras MAP
          // tiempo de procesamiento
          int                clock_1; // f_MAP
          int                clock_2; // MAP_salida
          int                clock_3; // lee_bloque_MAP
          int                clock_4; // escribe_bloque_MAP
          int                clock_5; // lee_MAP
          int                clock_6; // escribe_MAP
          int                clock_7; // asignar_MAP
          int                clock_8; // libera_memoria_MAP
} MAP_GENERAL;
MAP_GENERAL  map_g; //variable global
typedef struct INSTRUCCION_MAP{//  Estructura de datos,
                                //para una instrucci¢n de la memoria MAP
          BYTE            codigo_de_operacion;//se usan los tres primeros bits
          int             codigo_de_salto;//¡ndice del tipo de salto
          CELDA           d;// dato
          CELDA           m;// dato de m scara
          int             dato_patron;// dato del sistema para la selecci¢n por patr¢n
          int             dir_patron;// direcci¢n del sistema para la selecci¢n por patr¢n

          char                   *nombre;//nombre de macro
          int                     n_i;// cantidad de sub-instrucciones
          struct INSTRUCCION_MAP *i;// si es distinto de NULL, los datos
                                    //de esta instrucci¢n no se tienen en cuenta

} INSTRUCCION_MAP;
struct SALIDA_ASOCIATIVA {
          int  sa; //suma l¢gica de direcciones
          int  sb; //suma l¢gica de direcciones negadas
};

// DECLARACIàN DE FUNCIONES

//inicializa y libera el sistema de memoria
int       inicializa_MAP(int tam);
int       libera_memoria_global_MAP();
int       inicia_clock();
//lee y escribe (en forma aleatoria)
CELDA     lee_MAP(int dir);//lectura simple
int       escribe_MAP(int dir, CELDA d);//escritura simple
CELDA     lee_bloque_MAP(MAP *map, int dir);//lectura por bloque
int       escribe_bloque_MAP(MAP *map, int dir, CELDA d);//escritura por bloque
//crea y libera bloques de memoria
MAP       *asignar_MAP(int bloque, int patron);//funci¢n principal

int       libera_memoria_MAP(MAP *map);//funci¢n principal

//ejecuta instrucciones
struct    SALIDA_ASOCIATIVA MAP_salida(MAP *map,
                    BYTE codigo_de_operacion, int codigo_de_salto,
                    CELDA d, CELDA m, int dato_patron, int dir_patron);
#define   s_MAP(a,b,c,d,e,f,g)    MAP_salida(a,b,c,d,e,f,g)
int       f_MAP(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,
                 CELDA d, CELDA m, int dato_patron, int dir_patron);

struct    SALIDA_ASOCIATIVA s2_MAP(MAP *map,
                    BYTE codigo_de_operacion, int codigo_de_salto,
                    CELDA d, CELDA m, int dato_patron, int dir_patron);
int       f2_MAP(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,
                 CELDA d, CELDA m,
                 int dato_patron, int dir_patron);
//de configuraci¢n del sistema
int       tipo_de_salto_MAP(int codigo_de_salto);
#ifndef USUARIO_TIPO_DE_SALTO_MAP
 #define  TIPO_DE_SALTO_MAP(s) tipo_de_salto_MAP(s)
#endif

//funciones auxiliares
int  normaliza_patron_MAP(MAP *map, int *dato_patron, int *dir_patron);
int  normaliza_patron_mascara_MAP(MAP *map,
                                  int *dato_patron, int *dir_patron);
int  busca_asignar_MAP_2(MAP *map, MAP *m_m, int tam, int cod_patron);
MAP  *busca_asignar_MAP(int tam, int cod_patron);
int  libera_memoria_MAP_2(MAP *map, MAP *m_m);



///// ADMINISTRACIÓN

/* Sistema de anidación para la distribución compleja */
typedef struct MAP_DISTRIBUCION_COMPLEJA {

       // Identificador de estructura
       int i;
       // Cantidad de elementos de esta estructura. Potencia de dos
       int n_2;
       // Máscara de bits. Los bits modificables por esta
       // estructura, contienen uno.
       unsigned int m;
       // Estructura siguiente. En orden ascendente
       struct MAP_DISTRIBUCION_COMPLEJA *p;

} MAP_DISTRIBUCION_COMPLEJA;

/* Estructura principal, que contiene información de la distribución
de la memoria en la palabra */
typedef struct MAP_ELEMENTO_DE_PROCESAMIENTO {

       // Tamaño en celdas del elemento de procesamiento. Potencia de dos
       int t_ep_2;
       // Contador de identificador de estructura
       int cont_i;
       // Selección por patrón
       unsigned int sp_dato;
       unsigned int sp_dir;
       // Comienzo de la distribución compleja
       struct MAP_DISTRIBUCION_COMPLEJA *p;

} MAP_ELEMENTO_DE_PROCESAMIENTO;


/* Prototipo de funciones */


/* Inicializa valores de destribución compleja */
int inicializa_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep, int t_ep);

/* crea un elemento de distribuci¢n compleja */
int crea_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep, int n);


#define MAP_NO_SEL_DC  0
#define MAP_SEL_DC     1// Selecciona todo el elemento de
                        // distribuci¢n compleja

/* cambia valores de distribuci¢n compleja */
int cambia_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
                  int indice,// indice de la estructura a procesar
                  int sel_dato,// (MAP_NO_SEL_DC, MAP_SEL_DC)
                  int sel_dir);// ¡ndice del arreglo

/* cambia valores de distribuci¢n compleja, con variables externas */
int cambia_dc_ve_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
                  unsigned int *sp_dato,
                  unsigned int *sp_dir,
                  int indice,// indice de la estructura a procesar
                  int sel_dato,// (MAP_NO_SEL_DC, MAP_SEL_DC)
                  int sel_dir);// ¡ndice del arreglo

/* calcula el tama¤o de la palabra, a partir de la distribuci¢n compleja */
int calcula_palabra_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep);


// APLICACIONES


#if CANTIDAD_DE_BITS_MAP == 1
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   0
#else
#if CANTIDAD_DE_BITS_MAP == 2
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   1
#else
#if CANTIDAD_DE_BITS_MAP == 4
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   2
#else
#if CANTIDAD_DE_BITS_MAP == 8
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   3
#else
#if CANTIDAD_DE_BITS_MAP == 16
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   4
#else
#if CANTIDAD_DE_BITS_MAP == 32
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   5
#endif 
#endif
#endif
#endif
#endif
#endif

/* Banderas para la detección de errores en el manejo de datos */
#define MAP_SIN_ERROR                        0
#define MAP_ERROR_DESBORDE                   1
#define MAP_ERROR_COMA                       2
#define MAP_ERROR_DE_CONVERSION              4
//#define MAP_ERROR_                           1

/* Banderas para el acceso a los datos */
#define MAP_DATO_MODIFICABLE                 0
#define MAP_DATO_NO_MODIFICABLE              1
#define MAP_DATO_AUXILIAR                    0
#define MAP_DATO                             2
#define MAP_DATO_RESULTADO                   4

/* Banderas para la representación de números enteros */
#define MAP_MODULO                           1
#define MAP_SIGNO_Y_MODULO                   2
#define MAP_COMPLEMENTO_A_UNO                3
#define MAP_COMPLEMENTO_A_DOS                4

/* Estructura del formato de datos */
typedef struct MAP_FORMATO_DE_DATO {
          // Representación de números enteros
          int tipo;
                  // 1: M¢dulo
                  // 2: Signo y m¢dulo
                  // 3: Complemento a uno
                  // 4: Complemento a dos
          // Indica la utilización por parte de las operaciones:
          int acceso;
                  // Banderas:
                  // 0: modificable (MAP_DATO_MODIFICABLE)
                  // 1: no modificable (MAP_DATO_NO_MODIFICABLE)
                  // 0: dato auxiliar (MAP_DATO_AUXILIAR)
                  // 2: dato (MAP_DATO)
                  // 4: resultado (MAP_DATO_RESULTADO)
          // Ubicación y tamaño
          unsigned int dato_patron;
          unsigned int dir_patron;
          // Información del número
          unsigned long long int dato;  // número
          int coma;                     // posición de la coma
          int tam;                      // cantidad de bits
          // Máscara de errores
          int error;                    // indicador de error

} MAP_FORMATO_DE_DATO;

/*  Limita la cantidad de bits que se utiliza en
   todas las operaciones, y contiene un arreglo de
   información de datos.

   Las operaciones son las siguientes:

   -suma
   -resta
   -multiplicación
   -división
   -booleanas
   -de manejo de bits
*/
/* Estructura del formato de operación */
typedef struct MAP_FORMATO_DE_OPERACION {
          // tamaño de la oprración, potencia de dos
          int t_2;
          // datos, auxiliares y resultado
          int n; // número de datos
          MAP_FORMATO_DE_DATO *fd; // arreglo de datos          

} MAP_FORMATO_DE_OPERACION;

#define MAP_CONTROL_DE_FORMATO             1//Realiza la prueba de formato


