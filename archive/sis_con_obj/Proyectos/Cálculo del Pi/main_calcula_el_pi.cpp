/*
 ................................................................
 .              DECIMAL CODIFICADO EN BINARIO                   .
 .                                                              .
 .  Calcula el número PI, con la fórmula de raíces              .    
 .                                                              .
 .                                                              .    
 . Autor: Diego Gerardo Larrosa                                 .
 . Fecha: 22-09-2008                                            .
 ................................................................  
*/
#include "map/spampa/spampa.h"
#include "map/spampa/spampap.h"

using namespace std;
#include <iostream>

void calculo_del_pi_con_raices(int decimales)
{
   MapsVar pi,dos,aux;
   MapsDv niv;
   MapsDimension dim;
   int tamVar,tamAproximado;

   tamAproximado=(int)(decimales*3.3219280*2.0);
   dim.cambiaNivelBasico(2);
   dim.cargaTamVar(tamAproximado);
   dim.creaBloque();
   niv=dim.devNivel();
   tamVar=dim.devTamVar();

   pi.creaFijo(niv,tamVar>>1,(tamVar>>1)-4);
   dos.creaFijo(niv,tamVar,tamVar-4);
   aux.creaFijo(niv,tamVar,tamVar-4);
   dos=2;
   aux=0;
   for(int i=0;i<(tamVar>>2);i++){
    aux|=dos;
    aux=aux.sqrt();
   }
   aux=dos-aux;
   aux=aux.sqrt();
   aux.cambiaComa(tamVar-(tamVar>>2)-5);
   pi=aux;
   pi.imprimeDcb();
   getchar();
}


main()
{
   MAPS_inicializa_el_sistema(1<<20);

   calculo_del_pi_con_raices(10);   
   
   MAPS_finaliza_el_sistema();   
   exit(0);
}
