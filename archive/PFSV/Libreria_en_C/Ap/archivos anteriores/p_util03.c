/*
  PRUEBA FUNCIONES DEL ARCHIVO " maputil.c"

  Funciones:

  int escribe_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                             struct MAP_FORMATO_DE_DATO *fd)
  long double lee_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                             struct MAP_FORMATO_DE_DATO *fd);

  FECHA: 26-07-2004
  CREADOR: DIEGO GERARDO LARROSA
*/

//#define _LEE_DATO_DISTRIBUIDO_ 0 // auxiliar hasta definir funci¢n

#include "mapadm.c"
#include "mapfap.c"
#include "maputil.c"

#include "f_pfsv.c"


/***************************************************
          Desarrollo previo de "maputil.c"

          Funciones de utilidades de la memoria
          *************************************
*/


/**************************************************/


/***************************************************
          Desarrollo previo de "mapadm.c"

          Funciones de utilidades de la memoria
          *************************************
*/


/**************************************************/

int imprime_cadena(const char *cad)
{
   gotoxy(1,5);
   printf("%s",cad);
}

int main(int *argc, char **argv)
{
   int i,j;
   char let,cad[256];
   long double a,b;
   unsigned int sp_dir;
   MAP *map;
   MAP_FORMATO_DE_DATO *fd[MAXIMA_CANTIDAD_DE_DATOS];
   INSTRUCCION_MAP _instr={
                           0,0,0,0,0,0,//instrucci¢n
                           NULL,
                           0,
                           NULL
                          };

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]=calloc(1,sizeof(struct MAP_FORMATO_DE_DATO));
   }

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
    fd[i]->acceso=0;
    fd[i]->dato_patron=0;
    fd[i]->dir_patron=0;
    fd[i]->tam=8;
    fd[i]->coma=0;
    fd[i]->error=0;
    fd[i]->dato=0;
   }

   // Crea un bloque de 3 palabras
   map=asignar_MAP(3,18);
   if(map==NULL) {
    fprintf(stderr,"\nNo hay suficiente memoria asociativa");
    exit(1);
   }
/*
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
// Copia todas las celdas de la palabra del bloque 'map1', en la palabra
//del bloque 'map2'.
int copia_palabra_MAP(MAP *map1, MAP *map2, int i1, int i2);

// Manejo de datos
int calcula_cantidad_de_bits_del_formato(struct MAP_FORMATO_DE_DATO *fd);
// Función de conversión de números en punto flotante a punto fijo
int convierte_punto_flotante_en_punto_fijo_64_bits(
      struct MAP_FORMATO_DE_DATO *fd,
      long double num);
// Función de conversión de números en punto fijo a punto flotante
long double convierte_punto_fijo_en_punto_flotante_64_bits(
              struct MAP_FORMATO_DE_DATO *fd);

int escribe_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                             struct MAP_FORMATO_DE_DATO *fd)
long double lee_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                             struct MAP_FORMATO_DE_DATO *fd);
*/
//    sprintf(cad,"bits de celdas (i=2,q=%d)",j);
//    imprime_cadena(cad);
   //--------------- INICIALIZA DATOS ------------------
   i=0;
   fd[i]->dato_patron=0x7c;
   fd[i]->dir_patron=0x0;
   fd[i]->coma=16;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=1;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x1;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=2;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x2;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   
   i=3;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x80;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=4;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x81;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=5;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x82;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);

   //--------------- PRUEBA FUNCIONES ------------------
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
   i=2;j=0;
   sp_dir=0;
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[i],-1011.222);
   escribe_dato_distribuido(map,j,sp_dir,fd[i]);
   imprime_cadena(" Hecho!");
   muestra_valores_de_la_memoria_MAP();

   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

