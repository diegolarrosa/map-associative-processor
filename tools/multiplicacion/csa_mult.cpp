/*
 * tools/multiplicacion/csa_mult.cpp — CARRIL EVOLUTIVO
 *
 * Multiplicacion sin signo de n x n bits -> 2n bits con acumulacion en
 * carry-save, escrita solo con las instrucciones de la celda de 2002: busqueda
 * (op0), escritura donde q (op1), escritura con cascada (op3 lee i+s, op7 lee
 * i-s). Una sola suma con propagacion de acarreo, al final (Kogge-Stone).
 *
 * Una palabra de 2n celdas, bit menos significativo en el desplazamiento 0.
 * Columnas (siete de las ocho; X6 guarda la paridad antes de desplazarla):
 *   A      multiplicando, en la mitad alta (celdas n .. 2n-1), fijo
 *   S1 S2  suma parcial: el registro de desplazamiento y suma. Empieza con el
 *          multiplicador en la mitad baja; cada paso entra un bit del producto
 *          por arriba de la mitad baja y sale un bit del multiplicador por la
 *          celda 0. Las dos columnas se alternan: la nueva se escribe ya
 *          desplazada.
 *   C1 C2  acarreos guardados (solo la mitad alta), tambien alternados
 *   M      el bit del multiplicador, difundido a la mitad alta
 *
 * Paso j (el bit j del multiplicador esta en S, celda 0):
 *   1. borra M, Tc (acarreo nuevo) y Sn (suma nueva)                         2
 *   2. q = 0; q(0) = S(0); M(n) = q(0) (salto n); S(0) = 0                    4
 *   3. difunde M en la mitad alta, nivel k = 0 .. L-1: celdas con el bit k en
 *      uno copian de i - 2^k. Despues de cada op7, q == M en todas las celdas,
 *      asi que no hace falta volver a buscar                                  L
 *   4. Tc = mayoria(S, C, A*M) en el lugar: el desplazamiento de S compensa
 *      el peso del acarreo                                                    6
 *   5. X6 = paridad(S, C, A*M) en el lugar, con Tc: (Tc=0, S=1), (Tc=0, C=1),
 *      (Tc=0, A=M=1), (Tc=1, S=C=A=M=1)                                       8
 *   6. Sn(i) = X6(i+1), en dos mitades (pares, impares): la fuente de cada una
 *      esta en la otra                                                        4
 *   => 24 + L por bit. Ninguna instruccion lee una celda que ella misma
 *      escribe (op7 de la difusion lee celdas no seleccionadas; cada op3, la
 *      otra mitad). Hasta el 1-dic-2026 la paridad se escribia ya desplazada
 *      con un op3 sobre la palabra entera (20 + L): solo valia porque en el
 *      simulador de 2004 el op3 no encadena; con cascadas simetricas
 *      (tools/simetrica/) encadena.
 * Al final: S + C, una suma Kogge-Stone de 2n bits: 14*(L+1) + 18.
 *
 * Construir:  NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/multiplicacion/csa_mult.cpp /tmp/cm
 * Uso:        cm BITS...     (verifica contra el anfitrion, 16 productos por ancho; sale con 1 si falla)
 * Salida:     "bits palabras ciclos_lazo ciclos_suma total ok|MAL"
 */
#include <vector>
#include <cstdint>

extern "C" {
MAP *asignar_MAP(int bloque, int patron);
int  _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f);
}

enum { A=1, S1=2, S2=4, C1=8, C2=16, M=32, X6=64, X7=128 };

static MAP *blq; static int N, n, L;           // N = 2n celdas por palabra, L = log2(n)
static void F(int op,int salto,int d,int m,int dto,int dir){ _F_MAP(blq,op,salto,d,m,dto,dir); }
#define TODAS_      (N-1),0
#define CELDA(c)    0,(c)
#define PARES_      ((N-1)&~1),0
#define IMPARES_    ((N-1)&~1),1
// mitad alta con el bit k en v
#define ALTA_BIT(k,v) ((N-1)&~(1<<k)&~(1<<L)), ((v<<k)|(1<<L))

// suma Kogge-Stone (la de tools/kogge_stone/ks_suma.cpp) sobre columnas dadas
static void suma_ks(int a,int b,int g,int p,int y,int s){
   int LL=L+1;                                     // 2n celdas
   auto BK=[&](int k,int v){ return std::make_pair((N-1)&~(1<<k), v<<k); };
   F(0,0,0,0,TODAS_); F(1,0,0,g|p|y|s,TODAS_);
   F(0,0,a|b,a|b,TODAS_); F(1,0,g,g,TODAS_);
   F(0,0,a,a|b,TODAS_);   F(1,0,s|p,s|p,TODAS_);
   F(0,0,b,a|b,TODAS_);   F(1,0,s|p,s|p,TODAS_);
   F(0,0,0,0,CELDA(0));   F(1,0,0,p,CELDA(0));
   for(int k=0;k<LL;k++){
     for(int v=1;v>=0;v--){ auto q=BK(k,v); F(0,0,g,g,TODAS_); F(6,k,p,p,q.first,q.second); F(1,0,g,g,q.first,q.second); }
     if(k==LL-1) break;
     for(int v=1;v>=0;v--){ auto q=BK(k,v); F(0,0,0,p,TODAS_); F(6,k,p,p,q.first,q.second); F(1,0,y,y,q.first,q.second); }
     F(0,0,y,y,TODAS_); F(1,0,0,p|y,TODAS_);
   }
   F(0,0,0,0,CELDA(N-1)); F(1,0,0,g,CELDA(N-1));
   for(int v=1;v>=0;v--){ auto q=BK(0,v); F(0,0,g,g,TODAS_); F(6,0,0,s,q.first,q.second); F(1,0,y,y,q.first,q.second); }
   for(int v=1;v>=0;v--){ auto q=BK(0,v); F(0,0,g,g,TODAS_); F(6,0,s,s,q.first,q.second); F(1,0,0,s,q.first,q.second); }
   F(0,0,y,y,TODAS_); F(1,0,s,s,TODAS_);
}

static int S, Sn, C, Tc;                           // papeles de las columnas alternadas

static void paso(){
   F(0,0,0,0,TODAS_); F(1,0,0,M|Tc|Sn|X6,TODAS_);              // 1. borra
   F(0,0,M,M,TODAS_);                                          // 2. q = 0 (M recien borrada)
   F(0,0,S,S,CELDA(0));                                        //    q(0) = S(0) = bit del multiplicador
   F(7,L,M,M,CELDA(n));                                        //    M(n) = q(0)
   F(1,0,0,S,CELDA(0));                                        //    S(0) = 0 (q(0) sigue siendo S(0))
   for(int k=0;k<L;k++) F(7,k,M,M,ALTA_BIT(k,1));              // 3. difusion
   F(0,0,S|C,S|C,TODAS_);     F(1,0,Tc,Tc,TODAS_);             // 4. mayoria
   F(0,0,S|A|M,S|A|M,TODAS_); F(1,0,Tc,Tc,TODAS_);
   F(0,0,C|A|M,C|A|M,TODAS_); F(1,0,Tc,Tc,TODAS_);
   F(0,0,S,Tc|S,TODAS_);      F(1,0,X6,X6,TODAS_);             // 5. paridad, en el lugar, en X6
   F(0,0,C,Tc|C,TODAS_);      F(1,0,X6,X6,TODAS_);
   F(0,0,A|M,Tc|A|M,TODAS_);  F(1,0,X6,X6,TODAS_);
   F(0,0,Tc|S|C|A|M,Tc|S|C|A|M,TODAS_); F(1,0,X6,X6,TODAS_);
   F(0,0,X6,X6,TODAS_);  F(3,0,Sn,Sn,PARES_);                   // 6. Sn(i) = X6(i+1), en dos mitades
   F(0,0,X6,X6,PARES_);  F(3,0,Sn,Sn,IMPARES_);                 //    (la fuente de cada una, en la otra)
   std::swap(S,Sn); std::swap(C,Tc);
}

static uint64_t rng=88172645463325252ULL;
static uint64_t rnd(){ rng^=rng<<13; rng^=rng>>7; rng^=rng<<17; return rng; }

static int prueba(int bits,int palabras){
   n=bits; N=2*n; L=0; while((1<<L)<n) L++;
   if(L>=CANTIDAD_DE_SALTOS_MAP){ printf("%6d  la escalera no llega a %d celdas\n",bits,n); return 1; }
   blq=asignar_MAP(palabras,N);
   if(!blq){ printf("%6d  no se pudo asignar el bloque\n",bits); return 1; }
   int base=blq->i_b_i;
   S=S1; Sn=S2; C=C1; Tc=C2;
   std::vector<std::vector<int>> a(palabras,std::vector<int>(n)), b=a;
   for(int w=0;w<palabras;w++) for(int j=0;j<n;j++){
     int x,y;
     switch(w%8){
       case 0: x=1; y=1; break;                                  // todos unos por todos unos
       case 1: x=0; y=rnd()&1; break;
       case 2: x=1; y=(j==0); break;                             // (2^n - 1) * 1
       case 3: x=(j==n-1); y=(j==n-1); break;                    // 2^(n-1) * 2^(n-1)
       default: x=rnd()&1; y=rnd()&1;
     }
     a[w][j]=x; b[w][j]=y;
   }
   for(int w=0;w<palabras;w++) for(int i=0;i<N;i++){
     int d=rnd()&(M|X6|X7|S2|C2);                                 // basura en lo que se borra
     d&=~(X6|X7);
     if(i<n){ if(b[w][i]) d|=S1; }
     else   { if(a[w][i-n]) d|=A; }
     map_g.p[base+w*N+i].d=d;
   }
#ifdef MAP_TRAZA   /* compilado con tools/site_trace/build_sitio.sh: SITEOUT=prefijo */
   MAPTRACE_reset();
#endif
   int t0=map_g.clock_1;
   for(int j=0;j<n;j++) paso();
   int t1=map_g.clock_1;
   // producto = S + C: columnas libres para la suma: las otras dos y M, X6, X7
   int g=Sn, p=Tc, y=M, s=X6;
   suma_ks(S,C,g,p,y,s);
   int t2=map_g.clock_1;
#ifdef MAP_TRAZA
   if(getenv("SITEOUT")){ static char pre[1024],fn[1100]; snprintf(pre,sizeof pre,"%s",getenv("SITEOUT"));
     snprintf(fn,sizeof fn,"%s_%d.txt",pre,bits); setenv("SITEOUT",fn,1); MAPTRACE_dump(); setenv("SITEOUT",pre,1); }
   else MAPTRACE_dump();
#endif
   int mal=0;
   for(int w=0;w<palabras;w++){
     std::vector<int> pr(N+1,0);
     for(int i=0;i<n;i++) if(a[w][i]) for(int j=0;j<n;j++) if(b[w][j]){
       int k=i+j; while(pr[k]){ pr[k]=0; k++; } pr[k]=1; }
     for(int i=0;i<N;i++) if(((map_g.p[base+w*N+i].d&s)!=0)!=pr[i]){ mal++; break; }
   }
   printf("%6d %4d %8d %6d %8d   %s\n",bits,palabras,t1-t0,t2-t1,t2-t0,mal?"MAL":"ok");
   return mal?1:0;
}

int main(int argc,char**argv){
   MAPS_inicializa_el_sistema(1<<25);
   printf("%6s %4s %8s %6s %8s\n","bits","pal","lazo","suma","total");
   int falla=0;
   for(int i=1;i<argc;i++) falla|=prueba(atoi(argv[i]),16);
   MAPS_finaliza_el_sistema();
   return falla;
}
