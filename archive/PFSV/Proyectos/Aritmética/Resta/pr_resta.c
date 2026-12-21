/*****************************************************************************

                     PRUEBA EL ALGORITMO DE RESTA

CREADOR: DIEGO GERARDO LARROSA
FECHA:  07-05-04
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
   double resultado;
   int r;
   char aux;
   int n_celdas;
   int n_instr;
//   int n_r;
   MAP *map;
   struct FORMATO_DE_DATOS fd[MAXIMA_CANTIDAD_DE_DATOS];
   char c;
   int imprime_incorrecto,imprime_correcto,imprime_corregido,
       imprime_corregido_correcto,
       n_correctos,n_incorrectos,n_corregidos,n_corregidos_correctos;

   //inicializa
   clrscr();

   //ASIGNA
   // Crea una memoria de 1M de celdas
   if( inicializa_MAP( 1<<20)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   
   printf("\n PRUBA ALGORITMO DE RESTA\n");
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
   imprime_incorrecto=imprime_correcto=imprime_corregido=
   imprime_corregido_correcto=1;
   n_correctos=n_incorrectos=n_corregidos=n_corregidos_correctos=0;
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
     resultado=lee_dato_distribuido(map,&(fd[2]));
//     r=resultado;
     /////////////////////////////////////////////////////////////
     //////// COMPARA LOS DOS PROCESOS
     aux=op1-op2;
     if(((op1<0)&&(op2>0)&&(aux>0))||((op1>0)&&(op2<0)&&(aux<0))) r=1;
     else r=0;

     if(aux==resultado) {
      if(r) {
       if(imprime_corregido_correcto) {
        printf("\nCORREGIDO CORRECTO:");
        printf(" %5.5f - %5.5f = %5d",op1,op2,aux);
        c=getch();
        if(c==0) c=getch();
        if(c==27) imprime_corregido_correcto=0;
       }
       n_corregidos_correctos++;
      }
      else {
       #if IMPRIME_CORRECTO == 1
       if(imprime_correcto) {
        printf("\nCORRECTO: (%3d, %3d)",i_op1,i_op2);
        printf(" %5.5f - %5.5f = %5d",op1,op2,aux);
        c=getch();
        if(c==0) c=getch();
        if(c==27) imprime_correcto=0;
       }
       #endif
       n_correctos++;
      }
     }
     else {
      if(r) {
       if(imprime_corregido) {
        printf("\nCORREGIDO:");
        printf(" %5.5f - %5.5f  (%5d, error = %5.5f)",op1,op2,aux,resultado);
        c=getch();
        if(c==0) c=getch();
        if(c==27) imprime_corregido=0;
       }
       n_corregidos++;
      }
      else {
       if(imprime_incorrecto) {
        printf("\nINCORRECTO:");
        printf(" %5.5f - %5.5f  (%5d, error = %5.5f)",op1,op2,aux,resultado);
        c=getch();
        if(c==0) c=getch();
        if(c==27) imprime_incorrecto=0;
       }
       n_incorrectos++;
      }
     }
     ////////
     /////////////////////////////////////////////////////////////
    }
   }

   printf("\n\n FIN DE PROCESO\n");
   printf("\nCORRECTOS:................. %d",n_correctos);
   printf("\nINCORRECTOS:............... %d",n_incorrectos);
   printf("\nCORREGIDOS:................ %d\n",n_corregidos);
   printf("\nCORREGIDOS CORRECTOS:...... %d\n",n_corregidos_correctos);
   printf("\nCORRECTOS + CORREGIDOS:.... %d\n",n_corregidos+n_correctos);

   exit(0);
}
