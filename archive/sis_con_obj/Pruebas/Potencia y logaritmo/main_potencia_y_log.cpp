/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego G. Larrosa
  Fecha: 04-09-2008
*/
//#include<stdio.h> 
//#include "map/spampa/spampa.cpp"
#include "map/spampa/spampa.h"
#include "map/spampa/spampap.h"
using namespace std;
#include<iostream>

/* potencia x a la y
*/
/*
MapsVar MapsVar::_pow(MapsVar var)
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(&var,this,1);
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
 
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_pow_n(d->devEp(min),a,var.a,aux.a);
    aux.cambiaNiv(min);

    if(var.esFlot()) this->borraAux();
    else             var.borraAux();     
    if(!var.esAux)   var.activaAux();   
    return aux;
   }
   MapsVar x,y,x_m,x_e,n1,uno,aux,aux1,acum,q,aux1_e,q1;
   MapsVarDoble vd1,vd2,vd3;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),tamVar=d->cache->devTamVar();
   int rep,i;
   
   rep=tamVar-3;   
   if(niv1<niv2) min=niv1; else min=niv2; 
   x.copiaFormatoFlot(*this);
   y.copiaFormatoFlot(*this);
   aux.copiaFormatoFlot(*this);
   aux1.copiaFormatoFlot(*this);
   uno.copiaFormatoFlot(*this);
   acum.copiaFormatoFlot(*this);
   n1.creaFijo(*d,tamVar,tamVar-2);
   q1.creaFijoQ(*d);
   q.creaSubQ(n1,tamVar-2);
   aux1_e.creaSubE(aux1);

   x=*this;
   y=var;
   x_m.creaSubM(x);
   x_e.creaSubE(x);
   
   uno.asignaUno();

   aux=(y-uno)*x_m.logInt2()+x_e*y;
   x_e=aux;   
   aux1=aux-x_e;


//   vd1=y-uno;
//   vd2=x_m.logInt2();
//   vd1*=vd2;
//   vd2=x_e;
//   vd3=y;
//   vd2*=vd3;
//   vd3.clear();
//   vd1+=vd2;
//   x_e=vd1;
//   vd2=x_e;
//   vd1-=vd2;
//   aux1=vd1;
//   vd1.clear();
//   vd2.clear();
   
   q1=aux1.isNegative();
   aux1=aux1.abs();
   n1=aux1;
   acum=1;
   aux1.asignaUno();
   ++aux1_e;
   i=0;
   do{
    aux1=aux1.sqrt();
    n1<<=1;
    acum(q,acum*aux1);
    i++;   
   }while(i<rep);
   acum(q1,uno/acum);   
   aux=x*acum;
   aux.cambiaNiv(min);
   
   var.activaAux();
   aux.activaAux();
   return aux;
}
*/


void funcion_de_prueba()
{
   MapsDimension dim;
   MapsDv niv,niv1,niv2;
   MapsVar a,b,c,d,q1,q2,q3,i,j,k,l,subQ,aux,n1,auxM,auxE;
   MapsVar a_m,a_e,b_m,b_e,c_m,c_e;
   MapsSerieDeBits serieBits,serieDcb;
   char let;
   int num,tam_var=64,exponente;
   int cant_de_pal=1,dimens_total;
   
   dim.cambiaNivelBasico(4);
   dim.cargaNumPal(cant_de_pal);
   dim.cargaTamVar(tam_var);
   dim.creaBloque();
   niv=dim.devNivel();

   a.creaFlot(niv,tam_var,tam_var>>1);
   b.creaFlot(niv,tam_var,tam_var>>1);
   c.creaFlot(niv,tam_var,tam_var>>1);
   d.creaFlot(niv,tam_var,tam_var>>1);
   n1.creaFijo(niv);
   c_m.creaSubM(c);
   
   a=12;
   b=10;
   c=b.pow(a);
   c_m.imprimeInt();
   c.imprimeDcb();
   getchar();
   
   c=348921400;
   d=1000000000;
   c=c*d*d*d;
   c_m.imprimeInt();
   c.imprimeDcb();
   
   c=b.pow(c);
   c=a*c;
   c.imprimeDcb();

   getchar();

}

main()
{
   MAPS_inicializa_el_sistema(1<<20);

   funcion_de_prueba();

   MAPS_finaliza_el_sistema();
   
//   exit(0);
}
