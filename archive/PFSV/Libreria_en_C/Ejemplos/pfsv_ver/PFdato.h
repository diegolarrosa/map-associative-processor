/*
                              dato.h

                      DEFINE EL TIPO DE DATO

                            PUNTO FIJO
*/
#ifndef   __PFDATO__
#define   __PFDATO__

//#include "map.c"

typedef unsigned long long int  ull_int;// 64 bits

struct FORMATO_DE_DATOS {
          int  tipo_de_formato;
               // 0: formato com£n: con salto, inicial y tam.
               // 1: formato B: con dato_patron y dir_patron.
          //tipo_de_formato=0
          int  salto;//cantidad de bits que salta, para formar un n£mero
          int  inicial;//posici¢n del bit inicial
          int  tam;//cantidad de bits del n£mero
          //tipo_de_formato=1
          int  dato_patron;
          int  dir_patron;

          //com£n a los dos formatos
          ull_int  dato;//n£mero
          int  tipo;
               // 1: M¢dulo
               // 2: Signo y m¢dulo
               // 3: Complemento a uno
               // 4: Complemento a dos
          int  coma;//posici¢n de la coma
          int  error;//indica alg£n error
} FORMATO_DE_DATOS;


ull_int convierte_a_exadecimal(char *cad);
int cambia_de_real_a_binario(struct FORMATO_DE_DATOS *fd, long double num);
long double cambia_de_binario_a_real(struct FORMATO_DE_DATOS *fd);
int escribe_bit_MAP(MAP *map, int i, int q);
int lee_bit_MAP(MAP *map, int i);
int escribe_dato_distribuido(MAP *map, struct FORMATO_DE_DATOS *fd);
long double lee_dato_distribuido(MAP *map, struct FORMATO_DE_DATOS *fd);
int calcula_cantidad_de_bits_del_formato_b(struct FORMATO_DE_DATOS *fd);

INSTRUCCION_MAP *busca_ultima_instruccion(INSTRUCCION_MAP *_instr);
int cuenta_instrucciones(int _cont, INSTRUCCION_MAP *_instr);
BYTE lee_registro_MAP( int dir);// lee en toda la memoria
int escribe_registro_MAP( int dir, BYTE q);// escribe en toda la memoria
BYTE lee_registro_bloque_MAP( MAP *map, int dir );
int escribe_registro_bloque_MAP( MAP *map, int dir, BYTE q);
int copia_palabra_MAP(MAP *map1, MAP *map2, int i1, int i2);
//int ejecuta_instruccion(MAP *map, INSTRUCCION_MAP *_instr);
int ejecuta_instrucciones(MAP *map, MAP *map_retroceder,
                          int cantidad_de_instrucciones,
                          INSTRUCCION_MAP *_instr,int cont);
int si_es_numero(const char *cad, int exadecimal);

#endif
