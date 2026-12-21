/*****************************************************************************


  Autor: Diego Gerardo Larrosa
  Fecha:  27-04-04
*****************************************************************************/
#include<stdio.h>

#include "map/pfsv/prueba_pfsv.c"

#define MAX_CANT_BITS_DATO 8

#define IMPRIME_CORRECTO   1//1:imprime, 0:no imprime

//int  prueba_operaciones_carga_instrucciones_MAP( int argc, char **argv,
//                              struct FORMATO_DE_DATOS *_fd,
//                              int *n_instrucciones)

int ejecuta_todas_las_instrucciones(MAP *map, int n_instr)
{
   int i;

   for(i=0;i<n_instr;i++) ejecuta_instruccion(map,&(instr[i]));

   return 0;
}

int  main( int argc, char **argv)
{
   int i;
   int i_op1,i_op2;
   double op1,op2,resultado,
          aux;
   int n_celdas;
   int n_instr;
   MAP *map;
   struct FORMATO_DE_DATOS fd[MAXIMA_CANTIDAD_DE_DATOS];
   char c;

   //inicializa
   clrscr();

   //ASIGNA
   // Crea una memoria de 1M de celdas
   if( inicializa_MAP( 1<<20)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   
   printf("\n Diego");
   getch();
   
   n_celdas=prueba_operaciones_carga_instrucciones_MAP(argc,argv,fd,&n_instr);
   map=asignar_MAP(1,n_celdas);
   if(map==NULL) {
    fprintf(stderr,"\nNo hay suficiente memoria asociativa");
    exit(1);
   }

   for(i_op1=0;(i_op1<(1<<(fd[0].tam)))&&
               (i_op1<(1<<MAX_CANT_BITS_DATO));i_op1++){
    for(i_op2=0;(i_op2<((1<<fd[1].tam)))&&
                (i_op2<(1<<MAX_CANT_BITS_DATO));i_op2++){
     //carga datos
     fd[0].dato=i_op1;
     fd[1].dato=i_op2;
     //borra todas las celdas
     for(i=0;i<n_celdas;i++) escribe_bloque_MAP(map,i,0);
     //copia los datos en las celdas
     escribe_dato_distribuido(map,&(fd[0]));
     escribe_dato_distribuido(map,&(fd[1]));
     //pasa los datos a real
     op1=cambia_de_binario_a_real(&(fd[0]));
     op2=cambia_de_binario_a_real(&(fd[1]));
     
     //ejecuta instrucciones
     ejecuta_todas_las_instrucciones(map,n_instr);
     resultado=lee_dato_distribuido(map,&(fd[2]));
     /////////////////////////////////////////////////////////////
     //////// COMPARA LOS DOS PROCESOS
     aux=op1*op2;
     if(aux==resultado) {
      #if IMPRIME_CORRECTO == 1
      printf("\nCORRECTO: (%d, %d)",i_op1,i_op2);
      #endif
     }
     else {
      printf("\nINCORRECTO:\n");
      printf(" %5.5f + %5.5f = %5.5f, error = %5.5f",op1,op2,aux,resultado);
      c=getch();
      if(c==0) c=getch();
      if(c==27) exit(1);
     }
     ////////
     /////////////////////////////////////////////////////////////
    }
   }

   exit(0);
}
