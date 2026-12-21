/*****************************************************************************

                     PRUEBA EL ALGORITMO DE MENOR O IGUAL

CREADOR: DIEGO GERARDO LARROSA
FECHA:  28-04-04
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
   double op1,op2;
   double resultado1,resultado2;
   int r1,r2;
   int aux1,aux2;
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
   
   printf("\n PRUBA ALGORITMO DE MENOR O IGUAL\n");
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
     //obtiene los resultados
     resultado1=lee_dato_distribuido(map,&(fd[2]));
     resultado2=lee_dato_distribuido(map,&(fd[3]));
     r1=resultado1;
     r2=resultado2;
     /////////////////////////////////////////////////////////////
     //////// COMPARA LOS DOS PROCESOS
     if(op1<=op2) aux2=0;
     else aux2=1;
     if(op1==op2) aux1=0;
     else aux1=1;
     
     if((aux2==r2)&&(aux1||(aux1==r1))) {
      #if IMPRIME_CORRECTO == 1
      if(imprime_correcto) {
       printf("\nCORRECTO: (%d, %d)",i_op1,i_op2);
       c=getch();
       if(c==0) c=getch();
       if(c==27) imprime_correcto=0;
      }
      #endif
      n_correctos++;
     }
     else {
      if(imprime_incorrecto) {
       printf("\nINCORRECTO:");
       printf(" %5.5f = %5.5f  (%5d, error = %5d)",op1,op2,aux2,r2);
       c=getch();
       if(c==0) c=getch();
       if(c==27) imprime_incorrecto=0;
      }
      n_incorrectos++;
     }
     ////////
     /////////////////////////////////////////////////////////////
    }
   }

   printf("\n\n FIN DE PROCESO\n");
   printf("\nCORRECTOS:....... %d",n_correctos);
   printf("\nINCORRECTOS:..... %d\n",n_incorrectos);

   exit(0);
}
