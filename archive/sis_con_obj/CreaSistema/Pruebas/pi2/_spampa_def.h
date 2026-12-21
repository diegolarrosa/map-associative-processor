/*****************************************************************************

        DEFINICIÓN DE ESTRUCTURAS

Autor: Diego Gerardo Larrosa
Fecha:  26-11-08
*****************************************************************************/
#ifndef   __SPAMPA_DEF_H__
#define   __SPAMPA_DEF_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef struct MAP {// estructura de datos
                    //"UNA POR CADA BLOQUE"
          int         t_b_2;  // tama¤o del bloque (t_p_2 * bloque)
          int         i_b_i;  // ¡ndice inferior del bloque
          int         i_b_s;  // ¡ndice soperior del bloque, menos 1
          int         i_b_s2; // ¡ndice soperior del bloque
          int         t_p_2;  // tama¤o del patr¢n (potencia de dos)
          int         m_p_2;  // m scara del patr¢n
          int         bloque; // cantidad de palabras
          int         patron; // tama¤o del patr¢n asignado
          struct MAP  *map;   // tipo pila
} MAP;

/* Estructura del formato de datos */
typedef struct MAP_FORMATO_DE_DATO {
          // Representaci¢n de n£meros enteros
          int tipo;
                  // 1: M¢dulo
                  // 2: Signo y m¢dulo
                  // 3: Complemento a uno
                  // 4: Complemento a dos
          // Para complemento a uno, indica si est  corregido una
          //representaci¢n del cero
          int correccion_del_cero;
          // Indica la utilizaci¢n por parte de las operaciones:
          int acceso;
                  // Banderas:
                  // 0: modificable (MAP_DATO_MODIFICABLE)
                  // 1: no modificable (MAP_DATO_NO_MODIFICABLE)
                  // 0: dato auxiliar (MAP_DATO_AUXILIAR)
                  // 2: dato (MAP_DATO)
                  // 4: resultado (MAP_DATO_RESULTADO)
          // Ubicaci¢n y tama¤o
          unsigned int dato_patron;
          unsigned int dir_patron;
          // Informaci¢n del n£mero
          int coma;                     // posici¢n de la coma
          int tam;                      // cantidad de bits
          // M scara de errores
          int error;                    // indicador de error

} MAP_FORMATO_DE_DATO;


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

/* Estructura para la definici¢n de variables */
typedef struct MAP_S_DEFINE_VARIABLE{
          // Elemento de procesamiento
          MAP_S_ELEMENTO_DE_PROCESAMIENTO ep;
          // Pila auxiliar de datos, para la definici¢n de variables
          struct MAP_PILA_DE_S_DATO psd;
          // sirve para definir la cantidad de msfo, si es cero msfo toma la cantidad de elementos
          int nivel_basico;

} MAP_S_DEFINE_VARIABLE;



typedef struct MAP_S_INDICES_ASOCIATIVOS{
     int ind_p;// ¡ndice de palabra
     int *ind_m;// indices multidimensional
     int n_ind_m;// numero de ¡ndices multidimensional
     struct MAP_S_INDICES_ASOCIATIVOS *sig;// siguiente elemento de la pila
     
} MAP_S_INDICES_ASOCIATIVOS;


/* Inicio de la pila de los resultados asociativos */
typedef struct MAP_S_ASOCIATIVO{
     struct MAP_S_INDICES_ASOCIATIVOS *primero;//apunta al primer elemento de la pila
     struct MAP_S_INDICES_ASOCIATIVOS *ultimo;//apunta al £ltimo
     int n_e;// n£mero de elementos
     struct MAP_S_INDICES_ASOCIATIVOS *actual;//apunta al elemento que se va extrayendo
     int caso;//indica el caso

} MAP_S_ASOCIATIVO;

#ifdef __cplusplus
}
#endif

#endif
