/*
  PROGRAMACIÓN DEL PROTOTIPO

  Prueba la librería: para 64 celdas

  Autor: Diego G. Larrosa
  Fecha: 03-04-2009
*/
//#include "map/spampa/spampa.cpp"
#include "map/spampa/spampa.h"

using namespace std;
#include<iostream>

void pruebaFunciones()
{
   MapsDimension dim;
   MapsDv niv;
   MapsVar a,b,c,d,q,q1,q2;   
   int tam_var=16;//cantidad de bits de las variables
   
   dim.cargaTamVar(tam_var);// 4 bits es el mínimo, el máximo es de 16 bits para una memoria de 64 celdas
   dim.creaBloque();
   niv=dim.devNivel();

   //fijo
   //a.creaFijo(niv,tam_var,tam_var>>1);
   //b.creaFijo(niv,tam_var,tam_var>>1);
   //c.creaFijo(niv,tam_var,tam_var>>1);
   //d.creaFijo(niv,tam_var,tam_var>>1);

   //flotante
   a.creaFlot(niv);
   b.creaFlot(niv);
   c.creaFlot(niv);
   d.creaFlot(niv);

   q.creaFijoQ(niv);
   q1.creaFijoQ(niv);
   q2.creaFijoQ(niv);

   a=300.5199;
   b=20;
   c=a+b;
   printf("a:%f + b:%f = c:%f\n",a.lee(0),b.lee(0),c.lee(0));
   c=a-b;
   printf("a:%f - b:%f = c:%f\n",a.lee(0),b.lee(0),c.lee(0));
   c=a*b;
   printf("a:%f * b:%f = c:%f\n",a.lee(0),b.lee(0),c.lee(0));
   c=a/b;
   printf("a:%f / b:%f = c:%f\n",a.lee(0),b.lee(0),c.lee(0));
   c=-a;
   printf("-a:%f = c:%f\n",a.lee(0),c.lee(0));
   
   printf("a:%f, b:%f\n",a.lee(0),b.lee(0));   
   q=a>b;   
   printf("q:%f (a>b?)\n",q.lee(0));
   q=a>=b;   
   printf("q:%f (a>=b?)\n",q.lee(0));
   q=a<b;   
   printf("q:%f (a<b?)\n",q.lee(0));
   q=a<=b;   
   printf("q:%f (a<=b?)\n",q.lee(0));
   q=a==b;   
   printf("q:%f (a==b?)\n",q.lee(0));
   q=a!=b;   
   printf("q:%f (a!=b?)\n",q.lee(0));
   
   if(a.esFlot()){
    a.creaFijo(niv,tam_var,0);
    b.creaFijo(niv,tam_var,0);
    c.creaFijo(niv,tam_var,0);
    d.creaFijo(niv,tam_var,0);
   }
   
   a=50;
   b=3000;

   printf("a:%f\n",a.lee(0));
   ++a;
   printf("++a:%f\n",a.lee(0));
   --a;
   printf("--a:%f\n",a.lee(0));   

   c=a|b;
   printf("a:%f | b:%f = c:%f\n",a.lee(0),b.lee(0),c.lee(0));
   c=a&b;
   printf("a:%f & b:%f = c:%f\n",a.lee(0),b.lee(0),c.lee(0));
   c=a^b;
   printf("a:%f ^ b:%f = c:%f\n",a.lee(0),b.lee(0),c.lee(0));
   c=~a;
   printf("~a:%f = c:%f\n",a.lee(0),c.lee(0));
   c=a<<1;
   printf("a:%f<<1 = c:%f\n",a.lee(0),c.lee(0));
   c=a>>1;
   printf("~a:%f>>1 = c:%f\n",a.lee(0),c.lee(0));
   
   q1=1;
   q2=0;
   q=q1&&q2;
   printf("q:%f = (1&&0)\n",q.lee(0));   
   q=q1||q2;
   printf("q:%f = (1||0)\n",q.lee(0));   
   
   c=0;
   c(q1,a);
   printf("c:%f = c(1,5), ",c.lee(0));
   c=0;
   c(q2,b);
   printf("c:%f = c(0,3)",c.lee(0));
   
   getchar();   
}


main()
{
   MAPS_inicializa_el_sistema(64);

   pruebaFunciones();

   MAPS_finaliza_el_sistema();
   
   exit(0);
}
