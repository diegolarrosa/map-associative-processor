/* Factorial
  0 -> 1
  1 -> 1
  2 -> 2
  3 -> 6
  4 -> 24
*/
#include "map/spampa/spampa.h"
using namespace std;
#include <iostream>

void calcula_factorial()
{
   MapsVar factorial,cont,entrada,acum;
   MapsDv niv;
   MapsDimension dim;
   int rep=50,i;

   dim.cambiaNivelBasico(2);
   dim.cargaNumPal(2);
   dim.cargaTamVar(32);
   dim[2];
   dim.creaBloque();
   niv=dim.devNivel();

   entrada.creaFijo(niv,32,0);
   cont.creaFijo(niv,32,0);
   factorial.creaFlot(niv);
   acum.creaFlot(niv);
   
   entrada=15;
   cont=1;
   factorial.asignaUno();
   acum.asignaUno();
   for(int i=0;i<rep;i++){
    acum*=cont;
    factorial(cont<=entrada,acum);
    ++cont;
   }
   printf("\nEl factorial de: %f, es: %f",entrada.lee(0),factorial.lee(0));
   getchar();
}

main()
{
   MAPS_inicializa_el_sistema(1<<20);

   calcula_factorial();

   MAPS_finaliza_el_sistema();   
   exit(0);
}
