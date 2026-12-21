/*****************************************************************************

                     PRUEBA EL ALGORITMO DE DIVISI‡N

CREADOR: DIEGO GERARDO LARROSA
FECHA:  25-05-04
*****************************************************************************/
//#include<bios.h>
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

#define MAXIMO_RESULTADOS 400000

int  main( int argc, char **argv)
{
   int i;
   long long int i_op1,i_op2;
   double *a_op1;//arreglo de operando 1
   double *a_op2;//arreglo de operando 2
   double *a_cto;//arreglo de resultados correctos
   double *a_incto;//arreglo de resultados incorrectos
   char *a_indicadores;//arreglo de indicadores de correcto
                                         // o incorrecto.
   int i_a,cont;//°ndices de los arreglos
   double op1,op2;
   double resultado;
   double margen_de_error=0.000000001;
   int r;
   double aux;
   int n_celdas;
   int n_instr;
   MAP *map;
   struct FORMATO_DE_DATOS fd[MAXIMA_CANTIDAD_DE_DATOS];
   char c;
   int imprime_incorrecto,imprime_correcto,n_correctos,n_incorrectos;
   int x,y;

   //inicializa
   clrscr();

   a_op1=calloc(sizeof(double),MAXIMO_RESULTADOS);
   if(a_op1==NULL) exit(1);
   a_op2=calloc(sizeof(double),MAXIMO_RESULTADOS);
   if(a_op2==NULL) exit(1);
   a_cto=calloc(sizeof(double),MAXIMO_RESULTADOS);
   if(a_cto==NULL) exit(1);
   a_incto=calloc(sizeof(double),MAXIMO_RESULTADOS);
   if(a_incto==NULL) exit(1);
   a_indicadores=calloc(sizeof(char),MAXIMO_RESULTADOS);
   if(a_indicadores==NULL) exit(1);
   
   srandom(biostime(0,0));

   //ASIGNA
   // Crea una memoria de 1M de celdas
   if( inicializa_MAP( 1<<20)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   
   printf("\n PRUBA ALGORITMO DE DIVISI‡N\n");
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
   while(kbhit()) getch();

   do {
    i_a=0;
    cont=0;
    n_correctos=n_incorrectos=0;
    
    printf("\n Presione una tecla para parar... ");
    x=wherex();
    y=wherey();
    imprime_incorrecto=imprime_correcto=1;
    while(!kbhit()) {

     if(!(i_a%100)){
      gotoxy(x,y);
      printf("%6d",i_a);
     }
     i=random();
     if(random()&1) i_op1=i|0x80000000;
     else           i_op1=i;
     i=random();
     if(random()&1) i_op2=i|0x80000000;
     else           i_op2=i;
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
     /////////////////////////////////////////////////////////////
     //////// COMPARA LOS DOS PROCESOS
     if(op2!=0) aux=op1/op2;
     else       aux=0;//error

     a_op1[i_a]=op1;
     a_op2[i_a]=op2;
     a_cto[i_a]=aux;
     a_incto[i_a]=resultado;

     if((fabs(aux-resultado))<margen_de_error) {
      a_indicadores[i_a]=1;
      n_correctos++;
     }
     else {
      a_indicadores[i_a]=0;
      n_incorrectos++;
     }
     i_a++;
     if(i_a>=MAXIMO_RESULTADOS) break;
     ////////
     /////////////////////////////////////////////////////////////
    }

    printf("\n\nCORRECTOS:....... %d",n_correctos);
    printf("\nINCORRECTOS:..... %d\n",n_incorrectos);

    for(;(cont<MAXIMO_RESULTADOS)&&(cont<i_a);cont++){
     if(a_indicadores[cont]) {
      if(imprime_correcto) {
       printf("\nCORRECTO: %7.5f / %7.5f =",a_op1[cont],a_op2[cont]);
       printf("\n   cto: %10.15f\n incto: %10.15f",a_cto[cont],a_incto[cont]);
       c=getch();
       if(c==0) c=getch();
       if(c==27) imprime_correcto=0;
      }
     }
     else {
      if(imprime_incorrecto) {
       printf("\nINCORRECTO: %7.5f / %7.5f =",a_op1[cont],a_op2[cont]);
       printf("\n   cto: %10.15f\n incto: %10.15f",a_cto[cont],a_incto[cont]);
//       printf("\n cto: %7.5f incto: %7.5f",a_cto[cont],a_incto[cont]);
       c=getch();
       if(c==0) c=getch();
       if(c==27) imprime_incorrecto=0;
      }
     }
     if((!imprime_correcto)&&(!imprime_incorrecto)) break;//sale del for
    }
    
    if(i_a>=MAXIMO_RESULTADOS) break;
    
    printf("\nPRESIONE 'ESCAPE' PARA SALIR:\n");
    c=getch();
    if(c==0) c=getch();
    
   }while(c!=27);

   printf("\nF÷N DE PROCESO:\n");
   printf("\n\nCORRECTOS:....... %d",n_correctos);
   printf("\nINCORRECTOS:..... %d\n",n_incorrectos);
   c=getch();

   exit(0);
}
