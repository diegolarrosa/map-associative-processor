/*
 * tools/short_division/div_corta.cpp — CARRIL EVOLUTIVO
 *
 * Division corta: un entero de n bits por un entero c de a lo sumo d bits,
 * q = floor(a / c) y r = a mod c, escrita SOLO con las instrucciones de la
 * celda de 2002 (busqueda, escritura donde q = 1, busqueda con cascada).
 *
 * La division de la libreria de 2004 hace 2n pasos con una suma de doble
 * longitud en cada uno. Si el divisor es corto, en cada paso solo cambia una
 * ventana de W celdas (W potencia de dos, W >= d + 2): el resto nunca pasa de
 * 2c. Para que la ventana quede alineada y fija, se desplaza el registro y no
 * el divisor (division con restauracion clasica):
 *
 *   palabra de N = 2n celdas, una celda por bit
 *   [ cociente que entra abajo | dividendo que sube | ventana W: resto R ]
 *        c0 = N - W - n                                 N - W ... N - 1
 *
 *   por cada uno de los n bits:
 *     1. todo el registro sube una celda: el bit siguiente del dividendo entra
 *        en la ventana y R se duplica
 *     2. T = R - c, por prefijos (G/K), solo en la ventana
 *     3. el signo de T (celda de arriba de la ventana) se difunde a la ventana
 *     4. si T >= 0, R := T
 *     5. el bit del cociente baja con un salto de n celdas a c0, que el
 *        desplazamiento acaba de dejar libre
 *
 * Costo: n (15 log2 W + 51) instrucciones, exacto (medido con W = 4 a 64). Columnas: dos para el
 * registro (se alternan para no copiar), el divisor y cuatro auxiliares.
 *
 * Construir:  NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/short_division/div_corta.cpp /tmp/dc
 * Uso:        dc N D [N D ...]   (n bits de dividendo, d <= 62 bits de divisor; verifica
 *                                 contra el anfitrion, 48 palabras; sale con 1 si falla)
 */
#include <vector>
#include <cstdint>

extern "C" {
MAP *asignar_MAP(int bloque, int patron);
int  _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f);
}

enum { X0=1, X1=2, C=4, T=8, G=16, K=32, FL=64 };

static MAP *blq; static int N, W, n;
static void F(int op,int salto,int d,int m,int dto,int dir){ _F_MAP(blq,op,salto,d,m,dto,dir); }
static int lg(int x){ int l=0; while((1<<l)<x) l++; return l; }

/* patrones (relativos a la palabra) */
#define TODAS          N-1,0
#define CELDA(i)       0,(i)
#define VENT           W-1,N-W                          /* la ventana */
#define VENT_BIT(k,v)  (W-1)&~(1<<(k)),(N-W)|((v)<<(k)) /* ventana, bit k del desplazamiento en v */
#define BIT0(v)        (N-1)&~1,(v)

static int division_corta(){
   int LW=lg(W), c0=N-W-n, src=X0, dst=X1;
   int t0=map_g.clock_1;
   for(int j=0;j<n;j++){
     /* 1. dst = src desplazado una celda hacia arriba; la celda 0 queda en 0. 10 */
     F(0,0,0,0,TODAS); F(1,0,0,dst,TODAS);
     for(int v=1;v>=0;v--){ F(0,0,src,src,TODAS); F(6,0,0,0,BIT0(v)); F(1,0,dst,dst,BIT0(v)); }
     F(0,0,0,0,CELDA(0)); F(1,0,0,dst,CELDA(0));
     /* 2. T = R - c en la ventana: R + no c + 1, G genera y K anula. 12 LW + 30 */
     F(0,0,0,0,VENT);          F(1,0,0,T|G|K,VENT);
     F(0,0,dst,dst|C,VENT);    F(1,0,G,G,VENT);         /* G = r . no c */
     F(0,0,C,dst|C,VENT);      F(1,0,K,K,VENT);         /* K = no r . c */
     F(0,0,dst|C,dst|C,VENT);  F(1,0,T,T,VENT);         /* H = r xnor c */
     F(0,0,0,dst|C,VENT);      F(1,0,T,T,VENT);
     F(0,0,T,T,CELDA(N-W));    F(1,0,G,G,CELDA(N-W));   /* bit 0: acarreo inicial */
     for(int k=0;k<LW;k++){
       for(int v=1;v>=0;v--){ F(0,0,G,G,VENT); F(6,k,0,G|K,VENT_BIT(k,v)); F(1,0,G,G,VENT_BIT(k,v)); }
       if(k==LW-1) break;
       for(int v=1;v>=0;v--){ F(0,0,K,K,VENT); F(6,k,0,G|K,VENT_BIT(k,v)); F(1,0,K,K,VENT_BIT(k,v)); }
     }
     F(0,0,0,0,CELDA(N-1));    F(1,0,0,G,CELDA(N-1));   /* sin acarreo hacia la palabra siguiente */
     F(0,0,0,0,VENT);          F(1,0,0,K,VENT);
     for(int v=1;v>=0;v--){ F(0,0,G,G,VENT); F(6,0,T,T,VENT_BIT(0,v)); F(1,0,K,K,VENT_BIT(0,v)); }
     for(int v=1;v>=0;v--){ F(0,0,G,G,VENT); F(6,0,0,T,VENT_BIT(0,v)); F(1,0,T,T,VENT_BIT(0,v)); }
     F(0,0,K,K,VENT);          F(1,0,0,T,VENT);
     F(0,0,0,0,CELDA(N-W));    F(1,0,0,T,CELDA(N-W));   /* bit 0 con acarreo inicial: r0 xor c0 */
     F(0,0,dst,dst|C,CELDA(N-W)); F(1,0,T,T,CELDA(N-W));
     F(0,0,C,dst|C,CELDA(N-W));   F(1,0,T,T,CELDA(N-W));
     /* 3. FL = (T >= 0), difundido desde la celda de arriba a toda la ventana. 3 LW + 3 */
     F(0,0,0,0,VENT); F(1,0,0,FL,VENT);
     F(0,0,0,T,CELDA(N-1)); F(1,0,FL,FL,CELDA(N-1));
     for(int k=0;k<LW;k++){ F(0,0,FL,FL,VENT); F(2,k,0,0,VENT_BIT(k,0)); F(1,0,FL,FL,VENT_BIT(k,0)); }
     /* 4. donde FL: R := T. 4 */
     F(0,0,FL,FL,VENT); F(1,0,0,dst,VENT);
     F(0,0,FL|T,FL|T,VENT); F(1,0,dst,dst,VENT);
     /* 5. el bit del cociente baja n celdas, a c0. 3 */
     F(0,0,FL,FL,CELDA(N-W)); F(2,lg(n),0,0,CELDA(c0)); F(1,0,dst,dst,CELDA(c0));
     int t=src; src=dst; dst=t;
   }
   return map_g.clock_1-t0;
}

static uint64_t rng=88172645463325252ULL;
static uint64_t rnd(){ rng^=rng<<13; rng^=rng>>7; rng^=rng<<17; return rng; }

/* a y c como vectores de bits (n hasta lo que se quiera); el anfitrion divide por bit */
static int prueba(int nbits,int dbits,int palabras){
   n=nbits; N=2*n; W=1; while(W<dbits+2) W<<=1;
   if(W>n){ printf("%6d %3d  la ventana (%d) no entra\n",nbits,dbits,W); return 1; }
   if(lg(n)>=CANTIDAD_DE_SALTOS_MAP){ printf("%6d %3d  hace falta un salto de %d celdas (NSALTOS>=%d)\n",nbits,dbits,n,lg(n)+1); return 1; }
   blq=asignar_MAP(palabras,N);
   if(!blq){ printf("%6d %3d  no se pudo asignar el bloque\n",nbits,dbits); return 1; }
   int base=blq->i_b_i, c0=N-W-n;
   std::vector<std::vector<int>> a(palabras,std::vector<int>(n));
   std::vector<uint64_t> cv(palabras);
   for(int w=0;w<palabras;w++){
     uint64_t c;
     switch(w%8){
       case 0: c=1; break;
       case 1: c=(1ULL<<dbits)-1; break;                /* el mayor divisor */
       case 2: c=1ULL<<(dbits-1); break;
       default: do c=rnd()&((1ULL<<dbits)-1); while(!c);
     }
     cv[w]=c;
     for(int j=0;j<n;j++){
       int x = (w%8==3)?1 : (w%8==4)?0 : (int)(rnd()&1);   /* todos unos, todos ceros, aleatorio */
       a[w][j]=x;
     }
     for(int i=0;i<N;i++) map_g.p[base+w*N+i].d=0;
     for(int j=0;j<n;j++) if(a[w][j]) map_g.p[base+w*N+c0+j].d|=X0;
     for(int j=0;j<dbits;j++) if(c>>j&1) map_g.p[base+w*N+N-W+j].d|=C;
   }
#ifdef MAP_TRAZA   /* compilado con tools/site_trace/build_sitio.sh: SITEOUT=archivo */
   MAPTRACE_reset();
#endif
   int ciclos=division_corta();
#ifdef MAP_TRAZA
   MAPTRACE_dump();
#endif
   int fin=(n%2)?X1:X0, mal=0;      /* columna donde termino el registro */
   for(int w=0;w<palabras;w++){
     /* division larga en el anfitrion, bit a bit desde arriba */
     uint64_t r=0; std::vector<int> q(n);
     for(int j=n-1;j>=0;j--){ r=2*r+a[w][j]; if(r>=cv[w]){ r-=cv[w]; q[j]=1; } }
     for(int j=0;j<n;j++) if(((map_g.p[base+w*N+c0+j].d&fin)!=0)!=q[j]) mal++;
     uint64_t rm=0; for(int j=W-1;j>=0;j--) rm=2*rm+((map_g.p[base+w*N+N-W+j].d&fin)!=0);
     if(rm!=r) mal++;
   }
   printf("%6d %3d %4d %8d %8.1f   %s\n",nbits,dbits,W,ciclos,(double)ciclos/n,mal?"MAL":"ok");
   return mal?1:0;
}

int main(int argc,char**argv){
   MAPS_inicializa_el_sistema(1<<24);
   printf("%6s %3s %4s %8s %8s\n","n","d","W","ciclos","por bit");
   int falla=0;
   for(int i=1;i+1<argc;i+=2) falla|=prueba(atoi(argv[i]),atoi(argv[i+1]),48);
   MAPS_finaliza_el_sistema();
   return falla;
}
