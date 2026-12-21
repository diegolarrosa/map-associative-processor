/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego G. Larrosa
  Fecha: 08-10-2008
*/
//#include "map/spampa/spampa.cpp"
#include "map/spampa/spampa.h"
using namespace std;
#include<iostream>


void funcion_de_prueba_multidimensional()
{
   MapsDimension dim;
   MapsDv niv;
   MapsVar a,b,c,q1,q2,q3,i,j,k,l,subQ,aux,c_m,c_e;
   MapsAsociativo asoc;
   char let;
   int num,tam_var=32,exponente,indice;
   int cant_de_pal=1,dimens1=4,dimens2=2,dimens_total;
   //int cant_de_pal=1,dimens1=1,dimens2=1,dimens_total;
   
   dimens_total=dimens1*dimens2;
   dim.cambiaNivelBasico(2);
   dim.cargaNumPal(cant_de_pal);
   dim.cargaTamVar(tam_var);
   dim.cargaSeparacion(2);
   if(dimens1>1) dim[dimens1];
   if(dimens2>1) dim[dimens2];
   dim.creaBloque();

   niv=dim.devNivel();


   a.creaFlot(niv);
   b.creaFlot(niv);
   c.creaFlot(niv);
   
   c_m.creaSubM(c);
   c_e.creaSubE(c);
     
   q1.creaFijoQ(niv);
   q2.creaFijoQ(niv);
   q3.creaFijoQ(niv);
   i.creaFijo(niv,tam_var,0);
   j.creaFijo(niv,tam_var,0);
   //i.creaFijo(niv,tam_var,10);
   //j.creaFijo(niv,tam_var,15);
   k.creaFijo(niv,tam_var,0);
   l.creaFijo(niv,2,0);
   subQ.creaSubQ(k,0);
  
   indice=6;
   a=10;
   b=2;
   i=10;
   j=2;

   a.cambiaNiv(0);
   b.cambiaNiv(0);
   i.cambiaNiv(0);
   j.cambiaNiv(0);
   //c.cambiaNiv(0);
   a.cambiaMInd(indice);
   b.cambiaMInd(indice);
   i.cambiaMInd(indice);
   j.cambiaMInd(indice);

   //c.cambiaMInd(1);
   c=3;
   c.cambiaMInd(indice);
   q1.cambiaMInd(indice);




   printf("Operaciones aritméticas\n");
   c=a+b;
   c.imprime();
   c=a-b;
   c.imprime();
   c=a*b;
   c.imprime();
   c=a/b;
   c.imprime();
   
   printf("Operaciones aritméticas coma fija\n");
   c=i+j;
   c.imprime();
   c=i-j;
   c.imprime();
   c=i*j;
   c.imprime();
   c=i/j;
   c.imprime();

   printf("Operaciones aritméticas coma flotante y fija\n");
   c=i+b;
   c.imprime();
   c=i-b;
   c.imprime();
   c=i*b;
   c.imprime();
   c=i/b;
   c.imprime();

   printf("\nPresione una tecla \n");
   getchar();
   
   printf("Operaciones de comparación:\n");
   q1=a==b;
   q1.imprime();
   q1=a<=b;
   q1.imprime();
   q1=a>=b;
   q1.imprime();
   q1=a<b;
   q1.imprime();
   q1=a>b;
   q1.imprime();

   printf("Operaciones de comparación de coma fija:\n");
   q1=i==j;
   q1.imprime();
   q1=i<=j;
   q1.imprime();
   q1=i>=j;
   q1.imprime();
   q1=i<j;
   q1.imprime();
   q1=i>j;
   q1.imprime();

   printf("Operaciones de comparación de coma fija y flotante:\n");
   q1=a==j;
   q1.imprime();
   q1=a<=j;
   q1.imprime();
   q1=a>=j;
   q1.imprime();
   q1=a<j;
   q1.imprime();
   q1=a>j;
   q1.imprime();
   
   printf("\nPresione una tecla \n");
   getchar();
   
   printf("Operaciones varias:\n");
   c=a.abs();
   c.imprime();   
   q1=a.isPositive();
   q1.imprime();
   q1=a.isNegative();
   q1.imprime();
   q1=a.isZero();
   q1.imprime();
   
   printf("Operaciones varias en coma fija:\n");
   c=i.abs();
   c.imprime();   
   q1=i.isPositive();
   q1.imprime();
   q1=i.isNegative();
   q1.imprime();
   q1=i.isZero();
   q1.imprime();
   

   printf("Operaciones matemáticas: [raiz cuadrada]\n");
   c=a.sqrt();
   c.imprime();   

   printf("\nPresione una tecla \n");
   getchar();   

   c=b.pow(a);
   c.imprime();
   printf("\nb.pow(a) :%f, ",c.lee(0));

   printf("\nPresione una tecla \n");
   getchar();   

   c=a.pow(b);
   c.imprime();
   printf("\na.pow(b) :%f, ",c.lee(0));

   printf("\nPresione una tecla \n");
   getchar();   

   c=a.log2();
   c.imprime();

   printf("\nPresione una tecla \n");
   getchar();   
   c=a.ln();
   c.imprime();

   printf("\nPresione una tecla \n");
   getchar();   

   c=a.logx(b);
   printf("\nlogx :%f, ",c.lee(0));
   c.imprime();

   printf("\nPresione una tecla \n");
   getchar();   

   c=a.pow2();
   c.imprime();
   printf("\nComienza pow...");
   c=b.pow(a);
   printf("\npow2 :%f, ",c.lee(0));
   c.imprime();

   printf("\nPresione una tecla \n");
   getchar();   

   c=a.pow10();
   printf("\npow10:%f, ",c.lee(0));
   c.imprime();

   printf("\nPresione una tecla \n");
   getchar();   

   c=i.logInt2();
   printf("\nlogInt2:%f, ",c.lee(0));
   c.imprime();

   printf("\nPresione una tecla \n");
   getchar();   

   c=a.powInt(j);
   printf("\npowInt:%f, ",c.lee(0));
   c.imprime();

   printf("\nPresione una tecla \n");
   getchar();   
   
   printf("Operaciones trigonométricas:\n");
   c=a.sin();
   printf("\nsin:%f, ",c.lee(0));
   c.imprime();

   c=a.cos();
   c.imprime();
   c=a.tan();
   c.imprime();

   printf("\nPresione una tecla \n");
   getchar();


}


main()
{
   MAPS_inicializa_el_sistema(1<<20);

   funcion_de_prueba_multidimensional();

   MAPS_finaliza_el_sistema();
   
   exit(0);
}
