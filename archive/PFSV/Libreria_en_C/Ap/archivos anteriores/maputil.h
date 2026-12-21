/*****************************************************************************

                     PROTOTIPOS DE FUNCIONES ÚTILES
                      PARA LA
                     MEMORIA ASOCIATIVA


CREADOR: DIEGO GERARDO LARROSA
FECHA:  02-07-04
*****************************************************************************/
#ifndef   __MAPUTIL_H__
#define   __MAPUTIL_H__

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

int calcula_cantidad_de_bits_del_formato(struct MAP_FORMATO_DE_DATO *fd);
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

#endif
