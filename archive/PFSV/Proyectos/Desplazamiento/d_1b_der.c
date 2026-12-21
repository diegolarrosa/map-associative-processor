/*****************************************************************************

                     PRUEBA EL ALGORITMO DE DESPLAZAMIENTO
                            A LA DERECHA DE 1 BIT,
                            CON ESCRITURA DE CERO

CREADOR: DIEGO GERARDO LARROSA
FECHA:  27-04-04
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
   int i_op1;
   double op1;
   double resultado;
//   int r,o;
   char r,o;
   int aux;
   int n_celdas;
   int n_instr;
   MAP *map;
   struct FORMATO_DE_DATOS fd[MAXIMA_CANTIDAD_DE_DATOS];
   char c;
   int imprime_incorrecto,imprime_correcto,n_correctos,n_incorrectos;

   //inicializa
   clrscr();

   //ASIGNA
   // Crea una memoria de 1M de celdas
   if( inicializa_MAP( 1<<20)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   
   printf("\n PRUBA ALGORITMO DE DESPLAZAMIENTO DE 1 BIT A LA DERECHA \n");
   getch();
   
   n_celdas=prueba_operaciones_carga_instrucciones_MAP(argc,argv,fd,&n_instr);
   map=asignar_MAP(1,n_celdas);
   if(map==NULL) {
    fprintf(stderr,"\nNo hay suficiente memoria asociativa");
    exit(1);
   }
/*
   printf("\nfd[0].tam:%d, fd[1].tam:%d\n",fd[0].tam,fd[0].tam);
   getch();
*/
   imprime_incorrecto=imprime_correcto=1;
   n_correctos=n_incorrectos=0;
   for(i_op1=0;(i_op1<(1<<(fd[0].tam)))&&
               (i_op1<(1<<MAX_CANT_BITS_DATO));i_op1++){
     //carga datos
     fd[0].dato=i_op1;
     //borra todas las celdas
     for(i=0;i<n_celdas;i++) escribe_bloque_MAP(map,i,0);
     //copia los datos en las celdas
     escribe_dato_distribuido(map,&(fd[0]));
     //pasa los datos a real
     op1=cambia_de_binario_a_real(&(fd[0]));
     o=op1;
     //ejecuta instrucciones
     ejecuta_todas_las_instrucciones(map,n_instr);
     //obtiene los resultados
     resultado=lee_dato_distribuido(map,&(fd[0]));
     r=resultado;
     /////////////////////////////////////////////////////////////
     ////////
     o=o>>1;
     o&=0x7f;
     
     if(o==r) {
      #if IMPRIME_CORRECTO == 1
      if(imprime_correcto) {
       printf("\nCORRECTO: i:%3d (%d)",i_op1,o);
       c=getch();
       if(c==0) c=getch();
       if(c==27) imprime_correcto=0;
      }
      #endif
      n_correctos++;
     }
     else {
      if(imprime_incorrecto) {
       printf("\nINCORRECTO: i:%3d",i_op1);
       printf(" (%5d, error = %5d)",o,r);
       c=getch();
       if(c==0) c=getch();
       if(c==27) imprime_incorrecto=0;
      }
      n_incorrectos++;
     }
     ////////
     /////////////////////////////////////////////////////////////

   }

   printf("\n\n FIN DE PROCESO\n");
   printf("\nCORRECTOS:....... %d",n_correctos);
   printf("\nINCORRECTOS:..... %d\n",n_incorrectos);

   exit(0);
}
