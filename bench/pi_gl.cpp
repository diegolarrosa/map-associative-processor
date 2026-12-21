/*
 * bench/pi_gl.cpp — CARRIL EVOLUTIVO
 *
 * π por Gauss-Legendre (media aritmetico-geometrica, convergencia cuadratica)
 * sobre la libreria de 2004, con las mismas variables (MapsVar), el mismo ancho
 * y la misma salida decimal que repro/bench/pi.cpp, que queda congelado: ese es
 * el programa de 2008 (radicales anidados, una raiz por bit) y de el depende la
 * cita. Este muestra que la maquina corre otro algoritmo con la misma libreria.
 *
 *   a0 = 1   b0 = 1/sqrt(2)   t0 = 1/4   p0 = 1
 *   a' = (a + b)/2   b' = sqrt(a b)   t' = t - p (a - a')^2   p' = 2 p
 *   π ≈ (a + b)^2 / (4 t)
 *
 * Dividir por 2 y multiplicar por p = 2^n son desplazamientos (>>=, <<=): solo
 * cuestan sumas de traslado. Por iteracion: una raiz, dos multiplicaciones.
 * Al final: una multiplicacion y una division.
 *
 * Compilar con la aritmetica de 2004 o con la de src/l1/:
 *   NSALTOS=13 bash tools/anomaly1024/build_conf.sh bench/pi_gl.cpp /tmp/pigl
 *   NSALTOS=13 bash src/l1/build.sh                  bench/pi_gl.cpp /tmp/pigl_ks
 *   /tmp/pigl 40 > digitos.txt
 * Salida: los digitos por stdout (imprimeDcb, como pi.cpp) y, por stderr, los
 * ciclos, las iteraciones y cuantos decimales coinciden con π.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include "map/spampa/spampa.h"
#include "map/spampa/spampap.h"

extern "C" { extern MAP_GENERAL map_g; }

/* π a 300 decimales, para contar cuantos salen bien */
static const char *PI300 =
 "3141592653589793238462643383279502884197169399375105820974944592307816406286"
 "2089986280348253421170679821480865132823066470938446095505822317253594081284"
 "8111745028410270193852110555964462294895493038196442881097566593344612847564"
 "8233786783165271201909145648566923460348610454326648213393607260249141273";

/* decimales de Gauss-Legendre despues de k iteraciones: ~2^(k+1) - 2, aprox. */
static int iteraciones_para(int decimales)
{
   static const int correctos[]={0,3,8,19,41,84,171,345,694,1392,2788,5581};
   int k=1;
   while(k<11 && correctos[k]<decimales+2) k++;
   return k;
}

static void pi_gauss_legendre(int decimales)
{
   MapsVar a,b,t,an,d,pi;
   MapsDv niv; MapsDimension dim;
   /* el mismo ancho que repro/bench/pi.cpp */
   int tamAproximado=(int)(decimales*3.3219280*2.0);
   dim.cambiaNivelBasico(2); dim.cargaTamVar(tamAproximado); dim.creaBloque();
   niv=dim.devNivel();
   int tamVar=dim.devTamVar();
   int coma=tamVar-4;                         /* 4 bits de parte entera, como pi.cpp */
   a.creaFijo(niv,tamVar,coma);  b.creaFijo(niv,tamVar,coma);  t.creaFijo(niv,tamVar,coma);
   an.creaFijo(niv,tamVar,coma); d.creaFijo(niv,tamVar,coma);  pi.creaFijo(niv,tamVar,coma);
   int iter=iteraciones_para(decimales);

   int c0=map_g.clock_1;
   a=1; b=0.5; b=b.sqrt(); t=0.25;
   for(int n=0;n<iter;n++){
     an=a+b; an>>=1;                          /* a' = (a + b)/2 */
     b=a*b; b=b.sqrt();                       /* b' = sqrt(a b) */
     d=a-an; d=d*d; if(n) d<<=n;              /* p (a - a')^2, p = 2^n */
     t=t-d;
     a=an;
   }
   d=a+b; d=d*d; t<<=2; pi=d/t;              /* (a + b)^2 / (4 t) */
   int c1=map_g.clock_1;
   if(getenv("DEMANDA_OUT")) fprintf(stderr,"[ventana %d %d]\n",c0,c1);   // tools/demanda/

   /* digitos: imprimeDcb a stdout, y ademas se cuentan contra PI300 */
   fflush(stdout);
   char buf[4096]; FILE *tmp=tmpfile(); int fd=dup(fileno(stdout)); dup2(fileno(tmp),fileno(stdout));
   pi.imprimeDcb(); fflush(stdout); dup2(fd,fileno(stdout)); close(fd);
   rewind(tmp); size_t nb=fread(buf,1,sizeof buf-1,tmp); buf[nb]=0; fclose(tmp);
   fputs(buf,stdout);
   int k=0,bien=0; for(char *c=buf;*c && PI300[k];c++) if(*c>='0'&&*c<='9'){ if(*c!=PI300[k]) break; k++; bien=k; }
   fprintf(stderr,"\n[decimales=%d  tamVar=%d  iteraciones=%d  raices=%d  clock_1=%d  decimales_correctos=%d]\n",
           decimales,tamVar,iter,iter+1,c1-c0,bien>0?bien-1:0);
}

int main(int argc,char **argv)
{
   int decimales=(argc>1)?atoi(argv[1]):10;
   MAPS_inicializa_el_sistema(1<<24);
   pi_gauss_legendre(decimales);
   MAPS_finaliza_el_sistema();
   return 0;
}
