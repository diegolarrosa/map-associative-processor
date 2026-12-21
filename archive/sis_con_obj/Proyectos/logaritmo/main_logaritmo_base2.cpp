/* Logaritmo en base dos
*/
#include "map/spampa/spampa.h"

using namespace std;
#include <iostream>

void calcula_logaritmo_base2()
{
   MapsVar y,y2,yaux,x,x2,x3,b,signo;
   MapsVar y2_m,y2_e,y2_q,yaux_m,yaux_e,yaux_q,q,x2_q,x2rep_q,y2_e_q;
   MapsVar entrada;
   MapsDv niv;
   MapsDimension dim;
   int tamVar=32;
   int rep,repm,i;

   dim.cambiaNivelBasico(2);
   dim.cargaNumPal(2);
   dim.cargaTamVar(tamVar);
   dim[2];
   dim.creaBloque();
   niv=dim.devNivel();

   b.creaFlot(niv);
   entrada.creaFlot(niv);
   rep=b.devTamExp()-2;
   repm=b.devTamMant()-2;

   x.creaFijo(niv,tamVar,0);
   x2.creaFijo(niv,tamVar,0);
   x3.creaFijo(niv,tamVar,0);
   y.creaFlot(niv);
   y2.creaFlot(niv);
   yaux.creaFlot(niv);
   q.creaFijoQ(niv);
   signo.creaFijoQ(niv);
   y2_m.creaSubM(y2);
   y2_e.creaSubE(y2);   
   y2_q.creaSubQ(y2,0);
   y2_e_q.creaSubQE(y2,rep);   
   yaux_m.creaSubM(yaux);
   yaux_e.creaSubE(yaux);   
   yaux_q.creaSubQ(yaux,0);   
   x2_q.creaSubQ(x2,repm-1);   
   x2rep_q.creaSubQ(x2,rep);
   
   entrada=10;   
   b=entrada;

   y.asignaUno();   
   signo=b<y;
   b(signo,y/b);//si b es menor que uno: b=1/b
   
   y2_m=0;
   y2_q=1;
   y2_e=0;
   y2_e_q=1;//y2_e=1<<rep;
   x2=0;
   x2rep_q=1;//x2=1<<rep;
   x=0;
   yaux_m=0;
   yaux_q=1;
   yaux_e=0;
   for(i=rep;i>=0;i--){
    yaux_e+=y2_e;//yaux*=y2;
    q=yaux<=b;
    x(q,x+x2);
    y(q,y*y2);
    yaux(!q,y);
   
    y2_e>>=1;//y2=sqrt(y2);
    x2>>=1;
   }
   //parte fraccionaria
   x3=0;
   y2.asignaUno();//y2=1;
   ++y2_e;//y2=2;   
   y2=y2.sqrt();//y2=sqrt(2.0);
   x2=0;
   x2_q=1;//x2=1<<(repm-1);
   i=0;
   do{
    yaux*=y2;
    q=yaux<=b;
    x3(q,x3+x2);
    y(q,y*y2);
    yaux(!q,y);
    
    y2=y2.sqrt();
    x2>>=1;
    i++;
   }while(i<repm);
   yaux=x3;
   y2_e=repm;
   yaux_e-=y2_e;
   yaux=x+yaux;
   yaux(signo,-yaux);//si b es menor que uno, el logaritmo es negativo
   
   printf("\nEl logaritmo en base dos de: %f, es: %3.20f",entrada.lee(0),yaux.lee(1));
   getchar();
}

main()
{
   MAPS_inicializa_el_sistema(1<<20);

   calcula_logaritmo_base2();

   MAPS_finaliza_el_sistema();   
   exit(0);
}
