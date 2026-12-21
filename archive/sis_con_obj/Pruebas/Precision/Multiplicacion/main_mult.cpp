/*
 ................................................................
 .              Prueba las cifras de operaciones                .
 .                                                              .
 .                                                              .    
 . Autor: Diego Gerardo Larrosa                                 .
 . Fecha: 07-09-2008                                            .
 ................................................................  
*/
#include "map/spampa/spampa.h"
#include "map/spampa/spampap.h"

using namespace std;
#include<iostream>

void decimal_codificado_en_binario()
{
   MapsSerieDeBits serieBits,serieDcb;
   MapsVar a,b,c,n1,n2,n3,n4,q,uno,dos,dos_e,auxM,auxE,a_m,a_e,aux,aux2;
   MapsDv niv;
   MapsDimension dim;
   int tamVar=256;

   dim.cambiaNivelBasico(2);
   dim.cargaTamVar(tamVar);
   dim.creaBloque();
   niv=dim.devNivel();

   uno.creaFlot(niv,tamVar/4,32);
   dos.creaFlot(niv,tamVar/4,32);
   n1.creaFijo(niv,tamVar/4,tamVar/8);
   n2.creaFijo(niv,tamVar/4,tamVar/8);
   n3.creaFijo(niv);
   n4.creaFijo(niv,tamVar/4,tamVar/8);
   a.creaFlot(niv,tamVar/4,32);
   b.creaFlot(niv,tamVar/4,32);
   c.creaFlot(niv,tamVar/4,32);
   q.creaFijoQ(niv);
   dos_e.creaSubE(dos);
   a_m.creaSubM(a);
   a_e.creaSubE(a);

   serieBits=152.2111111111111;
   serieDcb=serieBits.dcb();   
   printf("\nDouble ");
   serieDcb.imprime();

   uno.asignaUno();
   dos.asignaUno();   
   ++dos_e;
   n1=-1516;
   n2=1000;
   n1/=n2;
   n3=357;
   n1/=n3;
   
   n1.imprimeInt();   

   
   n3=n1/(uno/n2);
   serieBits=n3;
   serieDcb=serieBits.dcb();   
   printf("\nMultiplicacion con divisiones: ");
   serieDcb.imprime();

   n3=n1*n2;
   serieBits=n3;
   serieDcb=serieBits.dcb();   
   printf("\nMultiplicacion ");
   serieDcb.imprime();

   n4=2;
   n4=n4.sqrt();
   n3=n4;
   serieBits=n3;
   serieDcb=serieBits.dcb();   
   printf("\nRaiz cuadrada fija ");
   serieDcb.imprime();

   n3=n4*n4;
   serieBits=n3;
   serieDcb=serieBits.dcb();   
   printf("\nArregla Raiz cuadrada fija ");
   serieDcb.imprime();
   
   a=dos.sqrt();
   n3=a;
   serieBits=n3;
   serieDcb=serieBits.dcb();   
   printf("\nRaiz cuadrada flotante ");
   serieDcb.imprime();

   a=a*a;
   n3=a;
   serieBits=n3;
   serieDcb=serieBits.dcb();   
   printf("\nArregla Raiz cuadrada flotante ");
   serieDcb.imprime();
   
   c=dos.sqrt();
   //c*=n2*n2*n2*n2;
   for(int i=0;i<4;i++) c*=n2;
   b=n1/(uno/n2);
   a=c.pow(b);
   n3=a;
   serieBits=n3;
   serieDcb=serieBits.dcb();   
   printf("\nPotencia 2^x ");
   serieDcb.imprime();

   n3=a.logx(c);
   serieBits=n3;
   serieDcb=serieBits.dcb();   
   printf("\nLogaritmo de x en base 2 ");
   serieDcb.imprime();

   b=n1/(uno/n2);
   a=b;//(b*n2)*n2;
   //a=-a;
   for(int i=0;i<200;i++) a*=n2;

   a.devMantYExpDcb(&auxM,&auxE);
   
   serieBits=auxM;
   serieDcb=serieBits.dcb();   
   printf("\nDCB Flotante mantisa");
   serieDcb.imprime();

   serieBits=auxE;
   serieDcb=serieBits.dcb();   
   printf("\nDCB Flotante exponente");
   serieDcb.imprime();

   getchar();
}


main()
{
   MAPS_inicializa_el_sistema(1<<20);

   decimal_codificado_en_binario();   
   
   MAPS_finaliza_el_sistema();   
   exit(0);
}
