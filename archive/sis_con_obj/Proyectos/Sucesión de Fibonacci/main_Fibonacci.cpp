/*
 .............................................................
 . PROGRAMA PARA EL CÁLCULO DE LA SUCESIÓN DE FIBONACCI      .
 .                                                           .
 .  Sucesion de Fibonacci:                                   .
 .   1,1,2,3,5,8,13,21,...                                   .
 .                                                           .
 .  Fórmula implícita                                        .
 .   f(0) = 0                                                .
 .   f(1) = 1                                                .
 .   f(n) = f(n-1) + f(n-2),  para n = 2,3,4,5,...           .
 .                                                           .
 .  Fórmula explícita:                                       .
 .   & = (1 + sqrt(5))/2                                     .
 .   f(n) = (&^n - (-&)^(-n))/sqrt(5)                        .
 .                                                           .
 .  Para mas informacion ver el sitio:                       .
 .   http://es.wikipedia.org/wiki/Sucesi%C3%B3n_de_Fibonacci .
 .                                                           .
 . Autor: Diego Gerardo Larrosa                              .
 . Fecha: 05-09-2008                                         .
 .............................................................  
*/
#include "map/spampa/spampa.h"

using namespace std;
#include <iostream>


void calcula_sucesion_de_fibonacci()
{
   MapsDimensionBin dim;
   MapsDv niv;
   MapsVarBin aureo,aureo_e,raizDe5,n,uno,n2,fibonacci;
   int elem=32,tamVar=32;

   dim.cambiaNivelBasico(2);
   dim.cargaTamVar(tamVar);
   dim.creaBloqueBinario(elem);
   niv=dim.devNivel();

   fibonacci.creaFlot(niv);   
   aureo.creaFlot(niv);
   raizDe5.creaFlot(niv);
   n.creaFijo(niv,tamVar,0);
   n2.creaFijo(niv,tamVar,0);
   uno.creaFlot(niv);   
   aureo_e.creaSubE(aureo);
   
   printf("Generando una sucesion en paralelo de %d elementos ...",elem);   
   // Copia en n una serie de indices (0,1,2,3,4,...)
   n.cargaIndices();
   ++n;
   uno.asignaUno();
   raizDe5=5.0;
   raizDe5=raizDe5.sqrt();
   aureo=uno+raizDe5;
   --aureo_e;//aureo/2
   // Aplicando fórmula explícita
   fibonacci=(aureo.powInt(n)-(-aureo).powInt(-n))/raizDe5;
   printf("\nSucesion de Fibonacci:\n");
   for(int i=0;i<elem;i++){
    fibonacci.cambiaMInd(i);
    printf("%7.0f ",fibonacci.lee(0));
   }
   getchar();
}

main()
{
   MAPS_inicializa_el_sistema(1<<20);

   calcula_sucesion_de_fibonacci();

   MAPS_finaliza_el_sistema();   
   exit(0);
}
