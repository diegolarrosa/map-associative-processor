/*
 * tools/division/srt_raiz.cpp — CARRIL EVOLUTIVO
 *
 * Raiz cuadrada SRT de base 2 con el resto en carry-save, escrita solo con las
 * instrucciones de la celda de 2002 (como tools/division/srt_div.cpp, de donde
 * sale casi todo). x en [1/4, 1) con n bits fraccionarios; resultado
 * floor(sqrt(x) 2^n), exacto.
 *
 * Con el resto a la mitad (v = w/2), la recurrencia es la de una division cuyo
 * divisor es la raiz parcial S, que esta en [1/2, 1]:
 *     v0 = (x - 1)/2,  S0 = 1,  v <- 2v - S s - s^2 2^-(j+2)
 * y el digito s en {-1, 0, 1} se elige igual que en la division (4 bits altos de
 * cada mitad del resto). S y SM = S - 2^-j se llevan al dia a la vez
 * (conversion al vuelo): el sumando es ~(S | 2^-(j+2)) + 1 si s = 1 y
 * SM | 2^-(j+1) | 2^-(j+2) si s = -1. Al final, si el resto es negativo, el
 * resultado es SM. Sin ninguna resta.
 *
 * Una palabra de 4n celdas. Mitad baja: el resto, igual que en la division
 * (big-endian, la celda c pesa 2^(1-c); estimacion en las celdas 0 a 3).
 * Mitad alta: S y SM (el bit de peso 2^-p en la celda 2n + p + 2, alineado con
 * la celda p + 2 de la mitad baja, donde se suma). La mitad baja lee S y SM con
 * una busqueda con cascada de salto 2n (op2: lee celdas no seleccionadas).
 *
 * Construir:  NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/division/srt_raiz.cpp /tmp/sr
 * Uso:        sr BITS...      (16 raices por ancho, contra el anfitrion; sale con 1 si falla)
 *             SRT_PALABRAS=k, SRT_SEMILLA=s: mas casos
 * Salida:     "bits palabras ciclos_lazo ciclos_final total ok|MAL"
 */
#include <vector>
#include <cstdint>

extern "C" {
MAP *asignar_MAP(int bloque, int patron);
int  _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f);
}

// mitad baja
enum { V1=1, V2=2, W1=4, W2=8, BK=16, Y=32, POS=64, NEG=128 };
enum { BG=32, CORR=64 };
// mitad alta
enum { RS=1, RM=2 };

static MAP *blq; static int N, n, L, LW;
static void F(int op,int salto,int d,int m,int dto,int dir){ _F_MAP(blq,op,salto,d,m,dto,dir); }
#define PALABRA   (N-1),0
#define BAJA      (2*n-1),0
#define ALTA      (2*n-1),(2*n)
#define CELDA(c)  0,(c)
#define EST       3,0
#define PAR_FIN   1,(2*n-2)
#define NIVEL(k)  ((N-1)&~(1<<(k))),(1<<(k))

// Con cascadas simetricas (tools/simetrica/) un op2 u op3 que lee i + 2^k sobre un patron que contiene la
// fuente encadena. Se parte en las dos mitades del bit k (la fuente de cada una esta en la otra), con la
// busqueda repetida antes de cada mitad. En el prefijo G/K la segunda mitad lee la primera ya actualizada:
// el operador del acarreo es idempotente, asi que solapar tramos no cambia el resultado.
static void corre(int sd,int sm,int op,int k,int od,int om,int col,int dto,int dir){
   for(int v=0;v<2;v++){
     int hd=dto&~(1<<k), hr=dir|(v<<k);
     F(0,0,sd,sm,dto,dir);
     if(op==3) F(3,k,col,col,hd,hr);
     else    { F(2,k,od,om,hd,hr); F(1,0,col,col,hd,hr); }
   }
}
static int S, C, Sn, Cn;                          // las dos mitades del resto (alternadas)

static void difunde(int col){
   F(0,0,col,col,PALABRA);
   for(int k=0;k<LW;k++) F(7,k,col,col,NIVEL(k));
}

static void paso(int j){
   int a=L+1;                                     // codigo del salto de 2n celdas
   F(0,0,0,0,PALABRA); F(1,0,0,Sn|Cn|Y,BAJA); F(1,0,0,POS|NEG,PALABRA);
   // estimacion y decision (como la division)
   F(0,0,S,S|C,EST); F(1,0,Y,Y,EST);
   F(0,0,C,S|C,EST); F(1,0,Y,Y,EST);
   F(0,0,S|C,S|C,CELDA(1)); F(1,0,Sn,Sn,CELDA(1));
   F(0,0,S|C,S|C,CELDA(2)); F(2,0,Y,Y,CELDA(1)); F(1,0,Sn,Sn,CELDA(1));
   F(0,0,S|C,S|C,CELDA(3)); F(2,0,Y,Y,CELDA(2)); F(2,0,Y,Y,CELDA(1)); F(1,0,Sn,Sn,CELDA(1));
   F(0,0,0,Sn,CELDA(1));  F(2,0,Y,Y,CELDA(0)); F(1,0,NEG,NEG,CELDA(0));
   F(0,0,Sn,Sn,CELDA(1)); F(2,0,0,Y,CELDA(0)); F(1,0,NEG,NEG,CELDA(0));
   F(0,0,0,NEG,CELDA(0)); F(1,0,POS,POS,CELDA(0));
   F(0,0,Y,Y,CELDA(3)); F(2,0,Y,Y,CELDA(2)); F(2,0,Y,Y,CELDA(1)); F(2,0,Y,Y,CELDA(0)); F(1,0,0,POS|NEG,CELDA(0));
   F(0,0,0,0,BAJA); F(1,0,0,Y|Sn,BAJA);
   difunde(POS); difunde(NEG);
   // sumando: s = 1: ~(S | 2^-(j+2)); s = -1: SM | 2^-(j+1) | 2^-(j+2). S y SM se leen de la mitad alta.
   F(0,0,0,RS,ALTA);   F(2,a,POS,POS,BAJA); F(1,0,Y,Y,BAJA);
   F(0,0,POS,POS,CELDA(j+4)); F(1,0,0,Y,CELDA(j+4));
   F(0,0,RM,RM,ALTA);  F(2,a,NEG,NEG,BAJA); F(1,0,Y,Y,BAJA);
   F(0,0,NEG,NEG,CELDA(j+3)); F(1,0,Y,Y,CELDA(j+3));
   F(0,0,NEG,NEG,CELDA(j+4)); F(1,0,Y,Y,CELDA(j+4));
   // v <- 2v + Y en carry-save (como la division)
   corre(S|C,S|C,3,1,0,0,Cn,BAJA);
   corre(S|Y,S|Y,3,1,0,0,Cn,BAJA);
   corre(C|Y,C|Y,3,1,0,0,Cn,BAJA);
   corre(S,S|C|Y,3,0,0,0,Sn,BAJA);
   corre(C,S|C|Y,3,0,0,0,Sn,BAJA);
   corre(Y,S|C|Y,3,0,0,0,Sn,BAJA);
   corre(S|C|Y,S|C|Y,3,0,0,0,Sn,BAJA);
   F(0,0,0,0,PAR_FIN); F(1,0,0,Cn,PAR_FIN); F(1,0,0,Sn,CELDA(2*n-1));
   F(0,0,POS,POS,CELDA(2*n-1)); F(1,0,Sn|Cn,Sn|Cn,CELDA(2*n-1));
   // conversion al vuelo (mitad alta): bit b = 2^-(j+1) en la celda 2n + j + 3
   int b=2*n+j+3;
   F(0,0,POS|RS,POS|RS,ALTA); F(1,0,RM,RM,ALTA);            // s = 1: SM = S, S |= b
   F(0,0,POS,POS|RS,ALTA);    F(1,0,0,RM,ALTA);
   F(0,0,POS,POS,CELDA(b));   F(1,0,RS,RS,CELDA(b));
   F(0,0,0,POS|NEG,CELDA(b)); F(1,0,RM,RM,CELDA(b));        // s = 0: SM |= b
   F(0,0,NEG|RM,NEG|RM,ALTA); F(1,0,RS,RS,ALTA);            // s = -1: S = SM | b
   F(0,0,NEG,NEG|RM,ALTA);    F(1,0,0,RS,ALTA);
   F(0,0,NEG,NEG,CELDA(b));   F(1,0,RS,RS,CELDA(b));
   std::swap(S,Sn); std::swap(C,Cn);
}

static void prefijo(int g,int k_,int dto,int dir,int m){
   for(int k=0;k<m;k++){
     corre(g,g,2,k,0,g|k_,g,dto,dir);
     if(k==m-1) break;
     corre(k_,k_,2,k,0,g|k_,k_,dto,dir);
   }
}

static void final_(){
   // signo del resto (como la division)
   F(0,0,0,0,BAJA); F(1,0,0,BG|BK,BAJA);
   F(0,0,S|C,S|C,BAJA); F(1,0,BG,BG,BAJA);
   F(0,0,0,S|C,BAJA);   F(1,0,BK,BK,BAJA);
   F(0,0,S,S|C,CELDA(2*n-1)); F(1,0,BK,BK,CELDA(2*n-1));
   F(0,0,C,S|C,CELDA(2*n-1)); F(1,0,BK,BK,CELDA(2*n-1));
   prefijo(BG,BK,BAJA,L+1);
   F(0,0,0,0,PALABRA); F(1,0,0,CORR,PALABRA);
   F(0,0,0,BG,CELDA(1));  F(2,0,S,S|C,CELDA(0)); F(1,0,CORR,CORR,CELDA(0));
   F(0,0,0,BG,CELDA(1));  F(2,0,C,S|C,CELDA(0)); F(1,0,CORR,CORR,CELDA(0));
   F(0,0,BG,BG,CELDA(1)); F(2,0,S|C,S|C,CELDA(0)); F(1,0,CORR,CORR,CELDA(0));
   F(0,0,BG,BG,CELDA(1)); F(2,0,0,S|C,CELDA(0)); F(1,0,CORR,CORR,CELDA(0));
   difunde(CORR);
   // resto negativo: el resultado es SM
   F(0,0,CORR|RM,CORR|RM,ALTA); F(1,0,RS,RS,ALTA);
   F(0,0,CORR,CORR|RM,ALTA);    F(1,0,0,RS,ALTA);
}

static uint64_t rng=0x2545F4914F6CDD1DULL;
static uint64_t rnd(){ rng^=rng<<13; rng^=rng>>7; rng^=rng<<17; return rng; }

typedef std::vector<int> num;                     // el bit 0 primero
static num raiz_anfitrion(const num &x){          // floor(sqrt(x 2^n)): bit por bit, restauradora
   int m=(int)x.size(), t=2*m;                    // x 2^n tiene 2m bits
   num a(t,0); for(int i=0;i<m;i++) a[m+i]=x[i];
   num r(t+2,0), q(m,0);
   for(int i=m-1;i>=0;i--){
     // r = 4r + (dos bits de a)
     for(int k=t+1;k>=2;k--) r[k]=r[k-2];
     r[1]=a[2*i+1]; r[0]=a[2*i];
     // prueba = 4q + 1 (q tiene los bits ya decididos, de i+1 a m-1, alineados en 0)
     num pr(t+2,0); pr[0]=1;
     for(int k=i+1;k<m;k++) if(q[k]) pr[k-i+1]=1;
     int menor=0; for(int k=t+1;k>=0;k--) if(r[k]!=pr[k]){ menor=r[k]<pr[k]; break; }
     if(!menor){ int bo=0; for(int k=0;k<t+2;k++){ int v=r[k]-pr[k]-bo; bo=v<0; r[k]=v&1; } q[i]=1; }
   }
   return q;
}

static int prueba(int bits,int palabras){
   n=bits; N=4*n; L=0; while((1<<L)<n) L++; LW=L+2;
   if((1<<L)!=n || n<4){ printf("%6d  el ancho tiene que ser potencia de dos, desde 4\n",bits); return 1; }
   if(LW-1>=CANTIDAD_DE_SALTOS_MAP){ printf("%6d  la escalera no llega a %d celdas\n",bits,2*n); return 1; }
   blq=asignar_MAP(palabras,N);
   if(!blq){ printf("%6d  no se pudo asignar el bloque\n",bits); return 1; }
   int base=blq->i_b_i, B=2*n, Fb=B-2;            // Fb bits fraccionarios en el formato del resto
   S=V1; Sn=V2; C=W1; Cn=W2;
   std::vector<num> X(palabras,num(n));
   for(int w=0;w<palabras;w++){
     num &x=X[w];
     do { for(int i=0;i<n;i++) x[i]=rnd()&1; } while(!x[n-1] && !x[n-2]);   // x >= 1/4
     switch(w%6){
       case 0: for(int i=0;i<n;i++) x[i]=(i==n-2); break;                 // x = 1/4
       case 1: for(int i=0;i<n;i++) x[i]=1; break;                         // x = 1 - 2^-n
       case 2: for(int i=0;i<n;i++) x[i]=(i>=n/2);  break;                 // cerca de 1
       default: break;
     }
     // v0 = (x - 1)/2 en complemento a dos, modulo 4, Fb bits fraccionarios: bits del entero
     // (x 2^(Fb-n) - 2^Fb) / 2, con x 2^(Fb-n) < 2^Fb
     num v(B,0);
     {   // t = x << (Fb - n - 1)  (la mitad), menos 2^(Fb-1), modulo 2^B
       num t(B,0); for(int i=0;i<n;i++) t[i+Fb-n-1]=x[i];
       int bo=0; for(int k=0;k<B;k++){ int s=t[k]-(k==Fb-1)-bo; bo=s<0; v[k]=s&1; }
     }
     for(int c=0;c<N;c++) map_g.p[base+w*N+c].d=(int)(rnd()&0xFF);
     for(int c=0;c<B;c++) map_g.p[base+w*N+c].d=v[B-1-c]?V1:0;
     for(int c=B;c<N;c++) map_g.p[base+w*N+c].d=(c==2*n+2)?RS:0;          // S = 1, SM = 0
   }
#ifdef MAP_TRAZA
   MAPTRACE_reset();
#endif
   int t0=map_g.clock_1;
   for(int j=0;j<n;j++) paso(j);
   int t1=map_g.clock_1;
   final_();
   int t2=map_g.clock_1;
#ifdef MAP_TRAZA
   if(getenv("SITEOUT")){ static char pre[1024],fn[1100]; snprintf(pre,sizeof pre,"%s",getenv("SITEOUT"));
     snprintf(fn,sizeof fn,"%s_%d.txt",pre,bits); setenv("SITEOUT",fn,1); MAPTRACE_dump(); setenv("SITEOUT",pre,1); }
   else MAPTRACE_dump();
#endif
   int mal=0;
   for(int w=0;w<palabras;w++){
     num q=raiz_anfitrion(X[w]);
     for(int p=1;p<=n;p++){                       // bit de peso 2^-p: bit n - p del resultado
       int r=(map_g.p[base+w*N+2*n+p+2].d&RS)!=0;
       if(r!=q[n-p]){ mal++; break; }
     }
     if(map_g.p[base+w*N+2*n+2].d&RS) mal++;      // el resultado es menor que 1
   }
   printf("%6d %4d %8d %6d %8d   %s\n",bits,palabras,t1-t0,t2-t1,t2-t0,mal?"MAL":"ok");
   return mal?1:0;
}

int main(int argc,char**argv){
   MAPS_inicializa_el_sistema(1<<25);
   printf("%6s %4s %8s %6s %8s\n","bits","pal","lazo","final","total");
   int falla=0;
   int pal=getenv("SRT_PALABRAS")?atoi(getenv("SRT_PALABRAS")):16;
   if(getenv("SRT_SEMILLA")) rng^=strtoull(getenv("SRT_SEMILLA"),0,10)*0x9E3779B97F4A7C15ULL;
   for(int i=1;i<argc;i++) falla|=prueba(atoi(argv[i]),pal);
   MAPS_finaliza_el_sistema();
   return falla;
}
