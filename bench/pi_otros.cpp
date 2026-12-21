/*
 * bench/pi_otros.cpp — CARRIL EVOLUTIVO
 *
 * π por Borwein de orden 4 y por la serie de Chudnovsky, sobre la libreria de
 * 2004, con las mismas variables (MapsVar), el mismo ancho y la misma salida
 * que bench/pi_gl.cpp, para comparar los algoritmos en la misma maquina.
 *
 *   Borwein (1985), convergencia de orden 4:
 *     y0 = sqrt(2) - 1      a0 = 6 - 4 sqrt(2)
 *     r  = (1 - y^4)^(1/4)  y' = (1 - r) / (1 + r)
 *     a' = a (1 + y')^4 - 2^(2k+3) y' (1 + y' + y'^2)        π = 1 / a
 *   Por iteracion: dos raices, una division, siete multiplicaciones.
 *
 *   Chudnovsky (1988), ~14 decimales por termino:
 *     1/π = 12 Σ (-1)^k (6k)! (13591409 + 545140134 k) / ((3k)! (k!)^3 640320^(3k+3/2))
 *     M_k = M_(k-1) · (-24 (6k-5)(2k-1)(6k-1)) / (k^3 · 640320^3)
 *     π = 426880 sqrt(10005) / Σ M_k (13591409 + 545140134 k)
 *   Por termino: tres multiplicaciones y una division (por k^3). 1/640320^3
 *   se calcula una vez. Las variables llevan 64 bits de parte entera para
 *   que entren 640320^3 y 545140134 k. Version directa, sin division binaria.
 *
 * Las iteraciones (o terminos) se eligen con la regla de pi_gl.cpp: la menor
 * cantidad que da por lo menos decimales + 2 correctos, segun una tabla
 * calculada con precision arbitraria.
 *
 *   NSALTOS=13 bash tools/anomaly1024/build_conf.sh bench/pi_otros.cpp /tmp/pio      # 2004
 *   NSALTOS=13 bash src/l1/build.sh                  bench/pi_otros.cpp /tmp/pio_ks   # prefijos
 *   /tmp/pio borwein 40 > d.txt        /tmp/pio chudnovsky 40 > d.txt
 *   /tmp/pio chudnovsky 20 3           # tercer argumento: iteraciones (o terminos) fijas
 *   /tmp/pio chudnovsky 40 0 corta     # cuarto: division corta por k^3 (0 = iteraciones por regla)
 * Salida: los digitos por stdout (imprimeDcb) y, por stderr, los ciclos, las
 * iteraciones y cuantos decimales coinciden con π.
 */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
#include "map/spampa/spampa.h"
#include "map/spampa/spampap.h"

extern "C" { extern MAP_GENERAL map_g; }

/* Division corta (src/l1/mapk_division.c): el programa declara que el divisor
   es un entero de a lo sumo d bits. Con la libreria de 2004 no existe y no
   hace nada; con la de src/l1/, solo si se pide (argumento "corta"). */
extern "C" { extern int MAPK_divisor_corto_bits __attribute__((weak)); }
static int usar_corta=0;
static void divisor_corto(int d){ if(usar_corta && &MAPK_divisor_corto_bits) MAPK_divisor_corto_bits=d; }
static int bits_de(double x){ int b=0; while(x>=1){ x/=2; b++; } return b; }

static const char *PI300 =
 "3141592653589793238462643383279502884197169399375105820974944592307816406286"
 "2089986280348253421170679821480865132823066470938446095505822317253594081284"
 "8111745028410270193852110555964462294895493038196442881097566593344612847564"
 "8233786783165271201909145648566923460348610454326648213393607260249141273";

/* decimales correctos despues de k iteraciones (Borwein) o de k terminos
   (Chudnovsky), calculados con mpmath a 3000 digitos */
static const int BORWEIN[]    = {0, 8, 40, 170, 693, 2789};
static const int CHUDNOVSKY[] = {0, 13, 27, 41, 55, 70, 84, 98, 112, 127, 141, 155, 169, 183, 198, 212,
                                 226, 240, 254, 269, 283, 297, 311, 325, 340, 354, 368, 382, 396, 410, 425};

static int cantidad_para(const int *tabla, int n, int decimales)
{
   int k=1;
   while(k<n-1 && tabla[k]<decimales+2) k++;
   return k;
}

static void imprime(const char *alg, MapsVar &pi, int decimales, int tamVar, int iter, int ciclos)
{
   fflush(stdout);
   char buf[8192]; FILE *tmp=tmpfile(); int fd=dup(fileno(stdout)); dup2(fileno(tmp),fileno(stdout));
   pi.imprimeDcb(); fflush(stdout); dup2(fd,fileno(stdout)); close(fd);
   rewind(tmp); size_t nb=fread(buf,1,sizeof buf-1,tmp); buf[nb]=0; fclose(tmp);
   fputs(buf,stdout);
   int k=0,bien=0; for(char *c=buf;*c && PI300[k];c++) if(*c>='0'&&*c<='9'){ if(*c!=PI300[k]) break; k++; bien=k; }
   fprintf(stderr,"\n[algoritmo=%s  decimales=%d  tamVar=%d  iteraciones=%d  clock_1=%d  decimales_correctos=%d]\n",
           alg,decimales,tamVar,iter,ciclos,bien>0?bien-1:0);
}

/* dim tiene que vivir mientras se usen las variables: al destruirse libera el bloque */
static int ancho(int decimales, MapsDimension &dim, MapsDv &niv)
{
   int tamAproximado=(int)(decimales*3.3219280*2.0);   /* el mismo ancho que pi.cpp y pi_gl.cpp */
   dim.cambiaNivelBasico(2); dim.cargaTamVar(tamAproximado); dim.creaBloque();
   niv=dim.devNivel();
   return dim.devTamVar();
}

static void pi_borwein(int decimales, int forzar)
{
   MapsDimension dim; MapsDv niv; int tamVar=ancho(decimales,dim,niv), coma=tamVar-8;   /* 6 no entra con 4 bits de parte entera */
   MapsVar a,y,r,u,v,uno,pi;
   a.creaFijo(niv,tamVar,coma); y.creaFijo(niv,tamVar,coma); r.creaFijo(niv,tamVar,coma);
   u.creaFijo(niv,tamVar,coma); v.creaFijo(niv,tamVar,coma); uno.creaFijo(niv,tamVar,coma);
   pi.creaFijo(niv,tamVar,coma);
   int iter=forzar>0?forzar:cantidad_para(BORWEIN,sizeof BORWEIN/sizeof *BORWEIN,decimales);

   int c0=map_g.clock_1;
   uno=1; r=2; r=r.sqrt();
   y=r-uno;                                   /* y0 = sqrt(2) - 1 */
   a=6; u=r; u<<=2; a=a-u;                    /* a0 = 6 - 4 sqrt(2) */
   for(int k=0;k<iter;k++){
     r=y*y; r=r*r;                            /* y^4 */
     r=uno-r; r=r.sqrt(); r=r.sqrt();         /* (1 - y^4)^(1/4) */
     u=uno-r; v=uno+r; y=u/v;                 /* y' */
     u=uno+y; u=u*u; u=u*u;                   /* (1 + y')^4 */
     a=a*u;
     v=y*y; v=v+y; v=v+uno; v=v*y;            /* y' (1 + y' + y'^2) */
     v<<=2*k+3;
     a=a-v;
   }
   pi=uno/a;
   int c1=map_g.clock_1;
   if(getenv("DEMANDA_OUT")) fprintf(stderr,"[ventana %d %d]\n",c0,c1);   // tools/demanda/
   imprime("borwein4",pi,decimales,tamVar,iter,c1-c0);
}

static void pi_chudnovsky(int decimales, int forzar)
{
   MapsDimension dim; MapsDv niv; int tamVar=ancho(decimales,dim,niv), coma=tamVar-64;
   MapsVar m,s,l,b,c,r,x,pi;
   m.creaFijo(niv,tamVar,coma); s.creaFijo(niv,tamVar,coma); l.creaFijo(niv,tamVar,coma);
   b.creaFijo(niv,tamVar,coma); c.creaFijo(niv,tamVar,coma); r.creaFijo(niv,tamVar,coma);
   x.creaFijo(niv,tamVar,coma); pi.creaFijo(niv,tamVar,coma);
   int terminos=forzar>0?forzar:cantidad_para(CHUDNOVSKY,sizeof CHUDNOVSKY/sizeof *CHUDNOVSKY,decimales);

   int c0=map_g.clock_1;
   m=1; r=262537412640768000.0;
   divisor_corto(58); r=m/r; divisor_corto(0);  /* 1 / 640320^3, una vez (58 bits) */
   l=13591409; b=545140134;
   s=l;                                       /* termino 0: M_0 = 1 */
   for(int k=1;k<terminos;k++){
     c=-24.0*(6*k-5)*(2*k-1)*(6*k-1);
     m=m*c; m=m*r;
     c=(double)k*k*k;
     divisor_corto(bits_de((double)k*k*k)); m=m/c; divisor_corto(0);   /* M_k: k^3, entero corto */
     l=l+b;                                   /* 13591409 + 545140134 k */
     x=m*l; s=s+x;
   }
   c=10005; c=c.sqrt(); x=426880; c=c*x;
   pi=c/s;
   int c1=map_g.clock_1;
   if(getenv("DEMANDA_OUT")) fprintf(stderr,"[ventana %d %d]\n",c0,c1);   // tools/demanda/
   imprime("chudnovsky",pi,decimales,tamVar,terminos,c1-c0);
}

int main(int argc,char **argv)
{
   if(argc<3){ fprintf(stderr,"uso: %s borwein|chudnovsky decimales [iteraciones] [corta]\n",argv[0]); return 1; }
   int decimales=atoi(argv[2]), forzar=(argc>3)?atoi(argv[3]):0;
   usar_corta=(argc>4 && !strcmp(argv[4],"corta"));
   MAPS_inicializa_el_sistema(1<<24);
   if(!strcmp(argv[1],"borwein")) pi_borwein(decimales,forzar); else pi_chudnovsky(decimales,forzar);
   MAPS_finaliza_el_sistema();
   return 0;
}
