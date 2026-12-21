/*
  HOLA MUNDO
  Sistema en c++ para el manejo de la librería "MAPS"


  Autor: Diego G. Larrosa
  Fecha: 04-09-2008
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
   
   dim.creaBloque();
   niv=dim.devNivel();
   var.creaFlot(niv);
   
   cout<<"Hola Mundo"<<endl;
    
   getchar();   
}


main()
{
   MAPS_inicializa_el_sistema(1<<20);

   holaMundo();

   MAPS_finaliza_el_sistema();
   
   exit(0);
}
