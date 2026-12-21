/*
 ................................................................
 .              DECIMAL CODIFICADO EN BINARIO                   .
 .                                                              .
 .  Es un sistema que permite calcular muchas cifras            . 
 .  decimales a partir de un número binario de muchas           .
 .  cifras.                                                     .
 .                                                              .
 . Ejemplo:                                                     .
 . 587 en decimal = 0101 1000 0111 en DCB                       .
 .                                                              .
 . De binario a decimal:                                        .
 . 00101011= 1*(2^0) + 1*(2^1) + 0*(2^2) + 1*(2^3) +            .
 .           0*(2^4) + 1*(2^5) + 0*(2^6) + 0*(2^7)              .
 .                                                              .
 . Proceso:                                                     .
 . Apartir de dos series de cifras en DCB hacer:                .
 .  1- Escribir uno                                             .
 .  2- Si el primer bit binario es uno, copiarlo al             .
 .     acumulador DCB.                                          .
 .  3- Multiplicar el primer DCB por 2.                         .
 .  4- Sumar al acumulador si el siguiente bit es uno.          .
 .  5- Repetir los pasos 3 y 4.                                 .
 .                                                              .    
 . Autor: Diego Gerardo Larrosa                                 .
 . Fecha: 07-09-2008                                            .
 ................................................................  
*/
#include "map/spampa/spampa.h"
#include "map/spampa/spampap.h"

using namespace std;
#include <iostream>
//#include <stdio.h>
/*
MapsSerieDeBits MapsSerieDeBits::dcb()
{
   MapsDimensionBin dim;
   MapsDv niv;
   MapsVarBin dcb1,dcb2,dcbAux1,dcbAux2,acumDcb1,acumDcb2,dies,cinco,uno,q,q2,q3,dcb1_q;
   MapsSerieDeBits serieDcb;
   int elem,niveles,tamVar=8,i,j,k,coma;

   elem=(int)((numBits/3.3219280)+3.0);
   dim.cambiaNivelBasico(2);
   dim.cargaTamVar(tamVar);
   dim.creaBloqueBinario(elem);   
   niv=dim.devNivel();
   niveles=dim.devNiveles();

   dcb1.creaFijo(niv,tamVar,0);
   dcb2.creaFijo(niv,tamVar,0);
   acumDcb1.creaFijo(niv,tamVar,0);
   acumDcb2.creaFijo(niv,tamVar,0);
   dcbAux1.creaFijo(niv,tamVar,0);
   dcbAux2.creaFijo(niv,tamVar,0);
   dies.creaFijo(niv,tamVar,0);
   cinco.creaFijo(niv,tamVar,0);
   uno.creaFijo(niv,tamVar,0);
   q.creaFijoQ(niv);
   q3.creaFijoQ(niv);
   q2.creaSubQ(acumDcb2,0);
   dcb1_q.creaSubQ(dcb1,0);
   
   coma=(int)((comaBits/3.3219280)+2.0);
   //coma+=dim.devElementos()-elem;
printf("pasa, coma:%d",coma);
   dies=10;
   cinco=5;
   uno=1;
   dcb1=0;
   dcb2=0;
   acumDcb1=0;
   acumDcb2=0;
   dcb1.cambiaNiv(0);
   dcb1.cambiaMInd(coma);
   dcb1=1;
   dcb1=niv;
   
   //parte entera
   for(i=comaBits,j=0,k=0;i<numBits;i++,j++){   
    if(this->lee(i)){
     //suma acum+=dcb
     acumDcb1+=dcb1;
     dcbAux1=acumDcb1-dies;
     acumDcb1(dcbAux1.isPositive(),dcbAux1);
     acumDcb2(dcbAux1.isPositive(),acumDcb2+uno);     
     acumDcb2+=dcb2;
     dcbAux1=acumDcb2-dies;
     acumDcb2(dcbAux1.isPositive(),dcbAux1);     
     k++;
     if(k>=3){
      //descarga acum2
      dcbAux1=acumDcb2.desplazaIzq();
      acumDcb2=0;
      acumDcb1+=dcbAux1;
      dcbAux1=acumDcb1-dies;
      acumDcb1(dcbAux1.isPositive(),dcbAux1);
      acumDcb2(dcbAux1.isPositive(),uno);     
      
      k=0;
     }
    }
    //multiplica dcb por dos   
    dcb1<<=1;
    dcb2<<=1;
    dcbAux1=dcb1-dies;
    dcb1(dcbAux1.isPositive(),dcbAux1);
    dcb2(dcbAux1.isPositive(),dcb2+uno);    
    if(j>=2){
     //descarga dcb2
     dcbAux1=dcb2.desplazaIzq();
     dcb2=0;
     dcb1+=dcbAux1;
     dcbAux1=dcb1-dies;
     dcb1(dcbAux1.isPositive(),dcbAux1);
     dcb2(dcbAux1.isPositive(),uno);     
    
     j=0;
    }
   }
   // deja un máximo de uno en acumDcb2
   dcbAux1=acumDcb2.desplazaIzq();
   acumDcb2=0;
   acumDcb1+=dcbAux1;
   dcbAux1=acumDcb1-dies;
   acumDcb1(dcbAux1.isPositive(),dcbAux1);
   acumDcb2(dcbAux1.isPositive(),uno);     

   if(coma){
    dcb1=0;
    //dcb2=0;//no se usa
    dcb1.cambiaNiv(0);
    dcb1.cambiaMInd(coma-1);
    dcb1=5;
    dcb1=niv;   
    //parte fraccionaria
    for(i=comaBits-1,j=0,k=0;i>=0;i--,j++){   
     if(this->lee(i)){
      //suma acum+=dcb
      acumDcb1+=dcb1;
      dcbAux1=acumDcb1-dies;
      acumDcb1(dcbAux1.isPositive(),dcbAux1);
      acumDcb2(dcbAux1.isPositive(),acumDcb2+uno);     
      //acumDcb2+=dcb2;
      //dcbAux1=acumDcb2-dies;
      //acumDcb2(dcbAux1.isPositive(),dcbAux1);     
      k++;
      if(k>=8){
       //descarga acum2
       dcbAux1=acumDcb2.desplazaIzq();
       acumDcb2=0;
       acumDcb1+=dcbAux1;
       dcbAux1=acumDcb1-dies;
       acumDcb1(dcbAux1.isPositive(),dcbAux1);
       acumDcb2(dcbAux1.isPositive(),uno);     
      
       k=0;
      }
     }
     //divide dcb por dos
     q=dcb1_q.desplazaDer();  
     dcb1>>=1;
     dcb1(q,dcb1+cinco);     
    }
   }
   // deja un máximo de uno en acumDcb2
   dcbAux1=acumDcb2.desplazaIzq();
   acumDcb2=0;
   acumDcb1+=dcbAux1;
   dcbAux1=acumDcb1-dies;
   acumDcb1(dcbAux1.isPositive(),dcbAux1);
   acumDcb2(dcbAux1.isPositive(),uno);     

   // Suma completa
   dcb1=acumDcb1;
   dcbAux1=9;
   dcb1-=dcbAux1;
   dcbAux1=0;
   q3=0;
   q=dcb1.isZero();
   dcb1=acumDcb1+uno;
   dcb1(q,dcbAux1);   
   niv=0;
   q2=niv;//desborde anterior
   q=niv;//desborde condicional
   q3=niv;//desborde efectivo
   i=0;
   q2.cambiaMInd(i);
   for(;i<(dim.devElementos()-1);i++){
    q.cambiaMInd(i+1);
    q3.copiaMInd(q);
    q3=q2;
    q2.copiaMInd(q);
    q2|=q3&q;
   }
   niv=niveles;//restaura
   q3=niv;
   acumDcb1(q3,dcb1);
   
   serieDcb.activaDcb();
   serieDcb=acumDcb1;
   serieDcb.cargaComaDcb(coma);
   serieDcb.cargaSigno(signo);

   serieDcb.activaAux();
   return serieDcb;
}
*/


void decimal_codificado_en_binario()
{
   MapsSerieDeBits serieBits,serieDcb;
   MapsVar var,var2;
   MapsDv niv;
   MapsDimension dim;
   int tamVar=128;

   dim.cambiaNivelBasico(2);
   dim.cargaTamVar(tamVar);
   dim.creaBloque();
   niv=dim.devNivel();

   var.creaFijo(niv);
   var2.creaFijo(niv);

   serieBits=152.2111111111111;
   serieDcb=serieBits.dcb();   
   printf("\nDouble ");
   serieDcb.imprime();
   serieBits.imprime();
   getchar();

   var=-1516;
   var2=1000;
   var/=var2;
   var.imprimeInt();
   serieBits=var;
   serieDcb=serieBits.dcb();   
   printf("\nMaps ");
   serieDcb.imprime();
   getchar();
}

void decimal_codificado_en_binario2()
{
   MapsSerieDeBits serieBitsE,serieDcbE,serieBitsM,serieDcbM;
   MapsVar var,var2,auxE,auxM,ent;
   MapsDv niv;
   MapsDimension dim;
   int tamVar=64;

   dim.cambiaNivelBasico(2);
   dim.cargaTamVar(tamVar);
   dim.creaBloque();
   niv=dim.devNivel();

   var.creaFlot(niv);
   var2.creaFlot(niv);
   ent.creaFijo(niv,tamVar,0);


   var= -371516841.25894;
   var2=1;
   var/=var2;

   var.devMantYExpDcb(&auxM,&auxE);
   
   printf("\nauxM, auxE ");
   auxM.imprimeInt();
   auxE.imprimeInt();
   auxM.imprime();
   auxE.imprime();
   
   serieBitsE=auxE;
   serieDcbE=serieBitsE.dcb();   
   printf("\nExponente ");
   serieDcbE.imprime();

   serieBitsM=auxM;
   serieDcbM=serieBitsM.dcb();   
   printf("\nMantisa\n");
   serieDcbM.imprime();
   getchar();
}


main()
{
   MAPS_inicializa_el_sistema(1<<20);

   decimal_codificado_en_binario();   
   decimal_codificado_en_binario2();   
   
   MAPS_finaliza_el_sistema();   
//   exit(0);
}
