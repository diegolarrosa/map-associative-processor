/*
  PROGRAMACIÓN DEL PROTOTIPO

  HOLA MUNDO

  Autor: Diego G. Larrosa
  Fecha: 28-02-2009
*/
//#include "map/spampa/spampa.cpp"
#include "map/spampa/spampa.h"

using namespace std;
#include<iostream>

void holaMundo()
{
   MapsDimension dim;
   MapsDv niv;
   MapsVar var;
   
   dim.cargaTamVar(4);// 4 bits es el mínimo, el máximo es de 16 bits para una memoria de 64 celdas
   dim.creaBloque();
   niv=dim.devNivel();
   //var.creaFlot(niv);
   var.creaFijo(niv,4,0);

   //var=3;
   //var.imprimeInt();
   //getchar();   
   cout<<"Hola Mundo"<<endl;
    
   getchar();   
}


main()
{
   MAPS_inicializa_el_sistema(16);

   holaMundo();

   MAPS_finaliza_el_sistema();
   
   exit(0);
}
