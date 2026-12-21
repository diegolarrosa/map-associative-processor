/*

      PROGRAMA PARA PROBAR FUNCIONES PARA APLICACIONES

FECHA: 13-07-2004
CREADOR: DIEGO GERARDO LARROSA
*/

#define _LEE_DATO_DISTRIBUIDO_ 0 // auxiliar hasta definir funci¢n

#include "mapadm.c"
#include "mapfap.c"
#include "maputil.c"

#include "f_pfsv.c"

int main(int *argc, char **argv)
{
   int i;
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
    fd[i]->tipo=1;
    fd[i]->acceso=0;
    fd[i]->dato_patron=0;
    fd[i]->dir_patron=0;
    fd[i]->tam=8;
    fd[i]->coma=0;
    fd[i]->error=0;
    fd[i]->dato=0;
   }

   // Crea un bloque de 1 palabra
   map=asignar_MAP(3,16);
   if(map==NULL) {
    fprintf(stderr,"\nNo hay suficiente memoria asociativa");
    exit(1);
   }
   muestra_valores_de_la_memoria_MAP(map,&_instr,fd);

   exit(0);
}

