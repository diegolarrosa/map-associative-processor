/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego G. Larrosa
  Fecha: 04-09-2008
*/
//#include "map/spampa/spampa.cpp"
#include "map/spampa/spampa.h"
using namespace std;
#include<iostream>


void funcion_de_prueba_multidimensional()
{
   MapsDimension dim;
   MapsDv niv,niv1,niv2;
   MapsVar a,b,c,q1,q2,q3,i,j,k,l,subQ,aux;
   MapsVar a_m,a_e,b_m,b_e,c_m,c_e;
   MapsAsociativo asoc;
   char let;
   int num,tam_var=32,exponente;
   int cant_de_pal=4,dimens1=4,dimens2=2,dimens_total;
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
   --niv;
   ++niv;
   //niv=0;
 
   exponente=tam_var/4;  

   a.creaFlot(niv);
   //a.creaFijo(niv);
   b.creaFlot(niv);
   //b.creaFijo(niv);
   c.creaFlot(niv);
   //c.creaFijo(niv);
    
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
  
   a_m.creaSubM(a);
   a_e.creaSubE(a);
   b_m.creaSubM(b);
   b_e.creaSubE(b);
   c_m.creaSubM(c);
   c_e.creaSubE(c);
     
   cout<<"Comienza la prueba de todos los métodos y las sobrecargas"<<endl;
   do{
    cout<<"1: Operaciones multidimensionales"<<endl;
    cout<<"2: Prueba tiempo de operaciones"<<endl;
    cin>>let;
    switch(let){
     case '1':
      a=-15.0; b=10.0;

      // manejo en serie y multidimensional
      cout<<" Manejo en serie y multidimensional"<<endl;
      getchar();
      for(int m=0;m<cant_de_pal;m++)
       for(int n=0;n<dimens_total;n++){
        a.cambiaMInd(n);
        a.escribe(m,n/10.0+m);
       }
      for(int m=0;m<cant_de_pal;m++)
       for(int n=0;n<dimens_total;n++){
        b.cambiaMInd(n);
        b.escribe(m,n*10+m/10.0);
        if(m==3) b.escribe(m,n*10+(m-1)/10.0);
       }
      a.imprime();  
      b.imprime();  
      getchar();

      a.cambiaNiv(0);
      b.cambiaNiv(0);
      //c.cambiaNiv(0);
      a.cambiaMInd(1);
      b.cambiaMInd(7);
      //c.cambiaMInd(1);
      c=3;
      c.cambiaMInd(1);
      c=a+b;
      cout<<"a+b, a posicion 1, b posicion 7"<<endl;   
      c.imprime();
      c.cambiaMInd(2);
      c=a-b;
      cout<<"a-b, a posicion 1, b posicion 7"<<endl;   
      c.imprime();
      c.cambiaMInd(3);
      c=a*b;
      cout<<"a*b, a posicion 1, b posicion 7"<<endl;   
      c.imprime();
      c.cambiaMInd(4);
      c=a/b;
      cout<<"a/b, a posicion 1, b posicion 7, c[0]:"<<c.lee(0)<<endl;   
      c.imprime();
      getchar();
      break;

     case '2':
      printf("\nComienzo de prueba: ...\n");
      a=1;
      b=2;
      q1=a<b;
      for(int m=0;m<20000;m++){
//       MapsVar aux;
       
//       aux.creaFlot(niv);
//       aux=123;
       q1=!q1;
       //aux=a+b+aux+a+a;
       //printf("%f,",aux.lee(0));
       printf("q1:%f,",q1.lee(0));
      }      
      printf("\nFinalizó la prueba ");
      break;

     default:;  
    }
    a.cambiaNiv(2);
    b.cambiaNiv(2);
   }while((let!='s')&&(let!='S'));
}


main()
{
   MAPS_inicializa_el_sistema(1<<20);

   funcion_de_prueba_multidimensional();

   MAPS_finaliza_el_sistema();
   
   exit(0);
}
