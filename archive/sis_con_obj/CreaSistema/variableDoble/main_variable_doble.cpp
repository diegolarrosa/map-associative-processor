/*
  Variable de doble precisión
  Sirve para hacer cálculos intermedios

  FECHA: 04-09-2008
  CREADOR: DIEGO GERARDO LARROSA
*/
//#include "map/spampa/spampa.cpp"
#include "map/spampa/spampa.h"
#include "map/spampa/spampap.h"
#include<iostream.h>





MapsVarDoble::MapsVarDoble()
{
}

MapsVarDoble::~MapsVarDoble()
{
}

MapsVarDoble::MapsVarDoble(const MapsVarDoble &vd)
{
   a=vd.a;
   b=vd.b;
}

MapsVar MapsVarDoble::suma()
{
   MapsVar aux;
   
   aux=a+b;
   
   aux.activaAux();
   return aux;
}

void MapsVarDoble::clear()
{
   a.recet();
   b.recet();
}

void MapsVarDoble::operator=(const MapsVarDoble &vd)
{
   a=vd.a;
   b=vd.b;
}

void MapsVarDoble::operator+=(const MapsVarDoble &vd)
{
   *this=*this+vd;
}

void MapsVarDoble::operator-=(const MapsVarDoble &vd)
{
   *this=*this-vd;
}

void MapsVarDoble::operator*=(const MapsVarDoble &vd)
{
   *this=*this*vd;
}

MapsVarDoble MapsVarDoble::operator+(const MapsVarDoble &vd)
{
   MapsVarDoble aux;
   
   aux=a+vd.a;
   aux.b=aux.b+b+vd.b;
   
   return aux;   
}

MapsVarDoble MapsVarDoble::operator-(const MapsVarDoble &vd)
{
   MapsVarDoble aux;
   
   aux=a-vd.a;
   aux.b+=b-vd.b;
   
   return aux;   
}

MapsVarDoble MapsVarDoble::operator*(const MapsVarDoble &vd)
{
   MapsVarDoble aux1,aux2;
   
   aux1=a*vd.a;
   aux2=a*vd.b;
   aux1+=aux2;
   aux2=b*vd.a;
   aux1+=aux2;
   aux2.b=b*vd.b;
   aux1.b+=aux2.b;
   
   return aux1;
}
   
MapsVarDoble MapsVarDoble::operator-()
{
   a=-a;
   b=-b;
}


void MapsVarDoble::operator=(const MapsVar &var)
{
   MapsVar a_m,b_m,a_e,b_e,aux,signo,q;
   
   a.copiaFormatoFlot(var);
   b.copiaFormatoFlot(var);
   a_m.creaSubM(a);
   a_e.creaSubE(a);
   b_m.creaSubM(b);
   b_e.creaSubE(b);
   aux.copiaFormato(a_m);   
   q.creaSubQ(aux,(a.devTamMant()>>1)+2);
   
   a=var;
   b=0;
   a+=b;
   signo=a.isNegative();
   aux=0;
   q=1;
   --aux;
   b_m=a_m&aux;
   a_m&=~aux;
   b_m<<=(a.devTamMant()>>1)-6;
   b_e=-(a.devTamMant()>>1)+6;
   b_e+=a_e;
}       

/* #MapsVar
*/
void MapsVar::operator=(MapsVarDoble &vd)
{
   *this=vd.suma();
}








void funcion_de_prueba()
{
   MapsDimension dim;
   MapsDv niv,niv1,niv2;
   MapsVar a,b,c,d,q1,q2,q3,i,j,k,l,subQ,aux,n1,auxM,auxE;
   MapsVar a_m,a_e,b_m,b_e,c_m,c_e,d_m;
   MapsVarDoble vd1,vd2/*,vd3*/;
   int num,tam_var=64,exponente;
   int cant_de_pal=1,dimens_total;
   
   dim.cambiaNivelBasico(2);
   dim.cargaNumPal(cant_de_pal);
   dim.cargaTamVar(tam_var);
   dim.creaBloque();
   niv=dim.devNivel();

   a.creaFlot(niv,tam_var,tam_var>>1);
   b.creaFlot(niv,tam_var,tam_var>>1);
   c.creaFlot(niv,tam_var,tam_var>>1);
   d.creaFlot(niv,tam_var,tam_var>>1);
   n1.creaFijo(niv);
   a_m.creaSubM(a);
   b_m.creaSubM(b);
   c_m.creaSubM(c);
   d_m.creaSubM(d);
   
   a=2;
   c=1;
   a=a.sqrt();
   
   c=1;
   b=10000000;
//   b=b*b*b*b;
//   b*=c;
   vd1=a;
   vd2=b;   
   vd1+=vd2;
   vd1-=vd2;

   c=vd1;
   vd1.clear();
   vd2.clear();
   c_m.imprimeInt();
   a_m.imprimeInt();
   printf("\nc:%4.20f ",c.lee(0));

   getchar();

}

main()
{
   MAPS_inicializa_el_sistema(1<<20);

   funcion_de_prueba();

   MAPS_finaliza_el_sistema();
   
   exit(0);
}
