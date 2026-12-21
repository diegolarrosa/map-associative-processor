/*****************************************************************************

                     PROTOTIPOS DE FUNCIONES ÚTILES
                      PARA LA
                     MEMORIA ASOCIATIVA


Autor: Diego Gerardo Larrosa
Fecha:  02-07-04
Fecha:  02-02-07
*****************************************************************************/
#ifndef   __MAPUTIL_H__
#define   __MAPUTIL_H__

#ifdef __cplusplus
extern "C" {
#endif

#define MAXIMA_CANTIDAD_DE_DATOS 32

/* Lectura y escritura aleatoria */

// Escritura de un bit del bloque
int escribe_bit_MAP(MAP *map, int i, int q);
// Lee un bit del bloque
int lee_bit_MAP(MAP *map, int i);
// Lee un registro de las celdas, en toda la memoria
BYTE lee_registro_MAP( int dir);
// Escribe un registro de las celdas, en toda la memoria
int escribe_registro_MAP( int dir, BYTE q);
// Lee en el bloque "map"
BYTE lee_registro_bloque_MAP( MAP *map, int dir );
// Escribe en el bloque "map"
int escribe_registro_bloque_MAP( MAP *map, int dir, BYTE q);
/* Copia todas las celdas de la palabra del bloque 'map1', en la palabra
del bloque 'map2'. */
int copia_palabra_MAP(MAP *map1, MAP *map2, int i1, int i2);

/* Manejo de datos */

/* Escribe 'q', por medio del formato de dato, en serie */
int MAP_escribe_un_bit_en_serie(MAP *map, // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        unsigned int pos,        // selecciona la posici¢n del bit a escribir
        int q);                  // selecciona si se escribe uno o cero
/* Lee un bit en serie, por medio del formato de dato */
int MAP_lee_un_bit_en_serie(MAP *map, // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a leer
        unsigned int pos);       // selecciona la posici¢n del bit a leer
/* Funci¢n de conversi¢n de n£meros de punto fijo a punto flotante
- los 128 bits son del punto fijo
*/
int MAP_convierte_punto_fijo_en_punto_flotante_de_128_bits(
      long long int signo,         // signo
      unsigned long long int pe,   // parte entera
      unsigned long long int pf,   // parte fraccionaria
      long double *numero);        // n£mero en punto flotante
/* Asigna un n£mero flotante de 128 bits en 'a', el cual que puede tener
cualquier tama¤o */
int MAP_asigna_flotante128_en_serie(MAP *map,   // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // destino del n£mero
        long double numero);     // entrada
/* Lee un n£mero flotante de 128 bits de 'a' */
long double MAP_lee_flotante128_en_serie(MAP *map,   // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a); // destino del n£mero


int calcula_cantidad_de_bits_del_formato(struct MAP_FORMATO_DE_DATO *fd);
/* Configura datos con par metros sencillos. Para datos que poseen solo un
bit por cada celda */
int MAP_configura_dato(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                       int tam,                //tama¤o en celdas del dato
                       int coma,               //posici¢n en bits de la coma
                       int ub_h,               //¡ndice de la ubicaci¢n horizontal
                       int ub_v);               //¡ndice de la ubicaci¢n vertical
/* Configura datos con par metros binarios. Para todo tipo de datos */
int MAP_configura_dato_b(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                         int dto,             //dato de la selecci¢n por patr¢n
                         int dir,             //direcci¢n de la selecci¢n por patr¢n
                         int coma);           //posici¢n en bits de la coma
int inicializa_datos(MAP_FORMATO_DE_DATO **fd);
                       

/* Función de conversión de números en punto flotante a punto fijo */
int convierte_punto_flotante_en_punto_fijo_64_bits(
      struct MAP_FORMATO_DE_DATO *fd,
      long double num);
/* Función de conversión de números en punto fijo a punto flotante */
long double convierte_punto_fijo_en_punto_flotante_64_bits(
              struct MAP_FORMATO_DE_DATO *fd);

int escribe_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                             struct MAP_FORMATO_DE_DATO *fd);
long double lee_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                             struct MAP_FORMATO_DE_DATO *fd);

#ifdef __cplusplus
}
#endif

#endif
