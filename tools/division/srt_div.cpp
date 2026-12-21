/*
 * tools/division/srt_div.cpp — CARRIL EVOLUTIVO
 *
 * Division SRT de base 2 con el resto en carry-save, escrita solo con las
 * instrucciones de la celda de 2002: busqueda (op0), escritura donde q (op1),
 * busqueda con cascada desde i + s (op2) y escritura con cascada desde i + s
 * (op3) o desde i - s (op7). Cociente de n bits de x / d con d en [1/2, 1) y
 * 0 <= x < d (fracciones de n bits): Q = floor(x 2^n / d), exacto.
 *
 * Cada paso elige el digito q en {-1, 0, 1} mirando solo 4 bits altos de cada
 * mitad del resto (estimacion de 2w con un bit fraccionario):
 *     q = 1 si la estimacion >= 0;  q = 0 si vale -1/2;  q = -1 si no
 * y hace w <- 2w - q d en carry-save: ninguna suma con propagacion por paso.
 * Al final, una suma para el signo del resto (si es negativo, el cociente
 * baja 1) y una resta para el cociente (Q+ - Q- - correccion).
 *
 * Una palabra de 4n celdas. La mitad baja (2n celdas) es el resto, de mas a
 * menos significativo (big-endian): la celda 0 pesa 2 (signo, modulo 4), la 1
 * pesa 1, la 2 pesa 1/2 ... ; x y d ocupan n bits fraccionarios y el resto
 * del bloque son bits fraccionarios de mas, en cero: la negacion de d con
 * extension es exacta y nada se pierde al duplicar. La estimacion esta en las
 * celdas 0 a 3 y la decision se difunde desde la celda 0. La mitad alta
 * guarda los digitos del cociente (q_j en la celda 2n + j - 1).
 *
 * Columnas, mitad baja: S y C (alternadas con S' y C'), DP = d desplazado una
 * celda (d en la posicion del 2w), Y = -q d, POS y NEG (q = 1, q = -1).
 * Mitad alta: QP y QN (los digitos), y las de la resta final.
 *
 * Construir:  NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/division/srt_div.cpp /tmp/sd
 * Uso:        sd BITS...      (16 divisiones por ancho, contra el anfitrion; sale con 1 si falla)
 * Salida:     "bits palabras ciclos_lazo ciclos_final total ok|MAL"
 */
#include <vector>
#include <cstdint>

extern "C" {
MAP *asignar_MAP(int bloque, int patron);
int  _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f);
}

// columnas
enum { S1=1, S2=2, C1=4, C2=8, DP=16, Y=32, POS=64, NEG=128 };
// mitad alta (cociente y resta final)
enum { QP=1, QG=2, QN=4, QK=8, QH=16, QR=32, CORR=64 };
// mitad baja, al final (signo del resto)
enum { BG=32, BK=16 };

static MAP *blq; static int N, n, L, LW;        // N = 4n celdas, L = log2 n, LW = log2 N
static void F(int op,int salto,int d,int m,int dto,int dir){ _F_MAP(blq,op,salto,d,m,dto,dir); }
#define PALABRA   (N-1),0
#define BAJA      (2*n-1),0
#define ALTA      (n-1),(2*n)
#define CELDA(c)  0,(c)
#define EST       3,0                             // celdas 0 a 3
#define PAR_FIN   1,(2*n-2)                       // celdas 2n-2 y 2n-1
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
static int S, C, Sn, Cn;

static void difunde(int col){                     // la celda 0 tiene la marca; a toda la palabra
   F(0,0,col,col,PALABRA);                        // q = marca (solo la celda 0 puede tenerla)
   for(int k=0;k<LW;k++) F(7,k,col,col,NIVEL(k));
}

static void paso(int j){
   // borra
   F(0,0,0,0,PALABRA); F(1,0,0,Sn|Cn|Y,BAJA); F(1,0,0,POS|NEG,PALABRA);
   // estimacion, en las celdas 0..3: Y = propaga, Sn(1) = acarreo hacia la celda 0
   F(0,0,S,S|C,EST); F(1,0,Y,Y,EST);
   F(0,0,C,S|C,EST); F(1,0,Y,Y,EST);
   F(0,0,S|C,S|C,CELDA(1)); F(1,0,Sn,Sn,CELDA(1));
   F(0,0,S|C,S|C,CELDA(2)); F(2,0,Y,Y,CELDA(1)); F(1,0,Sn,Sn,CELDA(1));
   F(0,0,S|C,S|C,CELDA(3)); F(2,0,Y,Y,CELDA(2)); F(2,0,Y,Y,CELDA(1)); F(1,0,Sn,Sn,CELDA(1));
   // signo = propaga(0) xor acarreo: NEG
   F(0,0,0,Sn,CELDA(1));  F(2,0,Y,Y,CELDA(0)); F(1,0,NEG,NEG,CELDA(0));
   F(0,0,Sn,Sn,CELDA(1)); F(2,0,0,Y,CELDA(0)); F(1,0,NEG,NEG,CELDA(0));
   F(0,0,0,NEG,CELDA(0)); F(1,0,POS,POS,CELDA(0));
   // las cuatro propagan: q = 0
   F(0,0,Y,Y,CELDA(3)); F(2,0,Y,Y,CELDA(2)); F(2,0,Y,Y,CELDA(1)); F(2,0,Y,Y,CELDA(0)); F(1,0,0,POS|NEG,CELDA(0));
   F(0,0,0,0,BAJA); F(1,0,0,Y|Sn,BAJA);
   // difusion de la decision
   difunde(POS); difunde(NEG);
   // Y = -q d: ~d si q = 1 (con extension), d si q = -1
   F(0,0,POS,POS|DP,BAJA); F(1,0,Y,Y,BAJA);
   F(0,0,NEG|DP,NEG|DP,BAJA); F(1,0,Y,Y,BAJA);
   // w <- 2w + Y en carry-save: mayoria a dos celdas abajo, paridad a una
   corre(S|C,S|C,3,1,0,0,Cn,BAJA);
   corre(S|Y,S|Y,3,1,0,0,Cn,BAJA);
   corre(C|Y,C|Y,3,1,0,0,Cn,BAJA);
   corre(S,S|C|Y,3,0,0,0,Sn,BAJA);
   corre(C,S|C|Y,3,0,0,0,Sn,BAJA);
   corre(Y,S|C|Y,3,0,0,0,Sn,BAJA);
   corre(S|C|Y,S|C|Y,3,0,0,0,Sn,BAJA);
   // las dos ultimas celdas leyeron fuera del bloque: bit 0 de la suma = q==1 (~d tiene 1 abajo),
   // acarreo de entrada = q==1 (el +1 del complemento); nada mas
   F(0,0,0,0,PAR_FIN); F(1,0,0,Cn,PAR_FIN); F(1,0,0,Sn,CELDA(2*n-1));
   F(0,0,POS,POS,CELDA(2*n-1)); F(1,0,Sn|Cn,Sn|Cn,CELDA(2*n-1));
   // digito del cociente
   F(0,0,POS,POS,CELDA(2*n+j-1)); F(1,0,QP,QP,CELDA(2*n+j-1));
   F(0,0,NEG,NEG,CELDA(2*n+j-1)); F(1,0,QN,QN,CELDA(2*n+j-1));
   std::swap(S,Sn); std::swap(C,Cn);
}

// prefijo G/K de mas a menos significativo sobre un bloque de 2^m celdas (dto, dir):
// la celda i combina con la i + 2^k (op2: lee una celda todavia no procesada). La celda
// del final (la menos significativa) tiene que ser decisiva.
static void prefijo(int g,int k_,int dto,int dir,int m){
   for(int k=0;k<m;k++){
     corre(g,g,2,k,0,g|k_,g,dto,dir);
     if(k==m-1) break;
     corre(k_,k_,2,k,0,g|k_,k_,dto,dir);
   }
}

static void final_(){
   // signo del resto: S + C sobre la mitad baja. G = S.C, K = no S.no C; la celda 2n-1 decisiva.
   F(0,0,0,0,BAJA); F(1,0,0,BG|BK,BAJA);
   F(0,0,S|C,S|C,BAJA); F(1,0,BG,BG,BAJA);
   F(0,0,0,S|C,BAJA);   F(1,0,BK,BK,BAJA);
   F(0,0,S,S|C,CELDA(2*n-1)); F(1,0,BK,BK,CELDA(2*n-1));
   F(0,0,C,S|C,CELDA(2*n-1)); F(1,0,BK,BK,CELDA(2*n-1));
   prefijo(BG,BK,BAJA,L+1);
   // CORR(0) = propaga(0) xor G(1)
   F(0,0,0,0,PALABRA); F(1,0,0,CORR,PALABRA);
   F(0,0,0,BG,CELDA(1));  F(2,0,S,S|C,CELDA(0)); F(1,0,CORR,CORR,CELDA(0));
   F(0,0,0,BG,CELDA(1));  F(2,0,C,S|C,CELDA(0)); F(1,0,CORR,CORR,CELDA(0));
   F(0,0,BG,BG,CELDA(1)); F(2,0,S|C,S|C,CELDA(0)); F(1,0,CORR,CORR,CELDA(0));
   F(0,0,BG,BG,CELDA(1)); F(2,0,0,S|C,CELDA(0)); F(1,0,CORR,CORR,CELDA(0));
   difunde(CORR);
   // cociente = QP + not QN + (1 - CORR): G = QP.no QN, K = no QP.QN, H = QP xnor QN
   int lsb=3*n-1;
   F(0,0,0,0,ALTA); F(1,0,0,QG|QK|QH|QR,ALTA);
   F(0,0,QP,QP|QN,ALTA);    F(1,0,QG,QG,ALTA);
   F(0,0,QN,QP|QN,ALTA);    F(1,0,QK,QK,ALTA);
   F(0,0,QP|QN,QP|QN,ALTA); F(1,0,QH,QH,ALTA);
   F(0,0,0,QP|QN,ALTA);     F(1,0,QH,QH,ALTA);
   F(0,0,QH,QH|CORR,CELDA(lsb));        F(1,0,QG,QG,CELDA(lsb));     // acarreo de entrada 1
   F(0,0,QH|CORR,QH|CORR,CELDA(lsb));   F(1,0,QK,QK,CELDA(lsb));     // acarreo de entrada 0
   prefijo(QG,QK,ALTA,L);
   // R(i) = H(i) xor G(i+1); en la celda menos significativa, H xor (1 - CORR) = H xnor CORR
   corre(QG,QG,2,0,0,QH,QR,ALTA);
   corre(0,QG,2,0,QH,QH,QR,ALTA);
   F(0,0,0,0,CELDA(lsb)); F(1,0,0,QR,CELDA(lsb));
   F(0,0,QH|CORR,QH|CORR,CELDA(lsb)); F(1,0,QR,QR,CELDA(lsb));     // H xnor CORR
   F(0,0,0,QH|CORR,CELDA(lsb));       F(1,0,QR,QR,CELDA(lsb));
}

static uint64_t rng=0x9E3779B97F4A7C15ULL;
static uint64_t rnd(){ rng^=rng<<13; rng^=rng>>7; rng^=rng<<17; return rng; }

// enteros de n bits, el bit 0 primero
typedef std::vector<int> num;
static int menor(const num &a,const num &b){ for(int i=(int)a.size()-1;i>=0;i--) if(a[i]!=b[i]) return a[i]<b[i]; return 0; }
static num cociente(const num &x,const num &d){          // floor(x 2^n / d), division larga
   int m=(int)x.size(); num r(m+1,0), q(m,0);
   for(int i=0;i<m;i++) r[i]=x[i];
   num dd(m+1,0); for(int i=0;i<m;i++) dd[i]=d[i];
   for(int j=m-1;j>=0;j--){
     for(int i=m;i>0;i--) r[i]=r[i-1]; r[0]=0;           // r <- 2r
     if(!menor(r,dd)){ int b=0; for(int i=0;i<=m;i++){ int v=r[i]-dd[i]-b; b=v<0; r[i]=v&1; } q[j]=1; }
   }
   return q;
}

static int prueba(int bits,int palabras){
   n=bits; N=4*n; L=0; while((1<<L)<n) L++; LW=L+2;
   if((1<<L)!=n || n<4){ printf("%6d  el ancho tiene que ser potencia de dos, desde 4\n",bits); return 1; }
   if(LW-1>=CANTIDAD_DE_SALTOS_MAP){ printf("%6d  la escalera no llega a %d celdas\n",bits,2*n); return 1; }
   blq=asignar_MAP(palabras,N);
   if(!blq){ printf("%6d  no se pudo asignar el bloque\n",bits); return 1; }
   int base=blq->i_b_i, B=2*n, e=B-2-n;
   S=S1; Sn=S2; C=C1; Cn=C2;
   std::vector<num> X(palabras,num(n)), D=X;
   for(int w=0;w<palabras;w++){
     num &x=X[w], &d=D[w];
     for(int i=0;i<n;i++) d[i]=rnd()&1;
     d[n-1]=1;                                            // d en [1/2, 1)
     switch(w%6){
       case 0: for(int i=0;i<n;i++) d[i]=(i==n-1); break; // d = 1/2
       case 1: for(int i=0;i<n;i++) d[i]=1; break;        // d = 1 - 2^-n
       default: break;
     }
     // x < d
     do { for(int i=0;i<n;i++) x[i]=rnd()&1; } while(!menor(x,d));
     if(w%6==2){ x=d; int i=0; while(!x[i]){ x[i]=1; i++; } x[i]=0; }   // x = d - 2^-n
     if(w%6==3) for(int i=0;i<n;i++) x[i]=0;
     for(int c=0;c<N;c++) map_g.p[base+w*N+c].d=(int)(rnd()&0xFF);     // basura
     for(int c=0;c<B;c++){
       int k=B-1-c, s=0, dp=0;                            // bit k del formato del bloque
       if(k>=e && k-e<n) s=x[k-e];
       int kd=B-c;                                        // DP: d en la posicion del 2w
       if(kd>=e && kd-e<n) dp=d[kd-e];
       map_g.p[base+w*N+c].d=(s?S1:0)|(dp?DP:0);
     }
     for(int c=B;c<N;c++) map_g.p[base+w*N+c].d=0;
   }
#ifdef MAP_TRAZA
   MAPTRACE_reset();
#endif
   int t0=map_g.clock_1;
   const char *dbg=getenv("SRT_DEBUG");
   if(dbg){ printf("x="); for(int i=n-1;i>=0;i--) printf("%d",X[0][i]); printf(" d="); for(int i=n-1;i>=0;i--) printf("%d",D[0][i]); printf("\n"); }
   for(int j=1;j<=n;j++){
     paso(j);
     if(dbg){
       printf("paso %d q=%d S=",j,(map_g.p[base+2*n+j-1].d&QP)?1:((map_g.p[base+2*n+j-1].d&QN)?-1:0));
       for(int c=0;c<B;c++) printf("%d",(map_g.p[base+c].d&S)!=0);
       printf(" C="); for(int c=0;c<B;c++) printf("%d",(map_g.p[base+c].d&C)!=0);
       printf("\n");
     }
   }
   int t1=map_g.clock_1;
   final_();
   int t2=map_g.clock_1;
   if(dbg){
     printf("CORR(0)=%d BG:",(map_g.p[base].d&CORR)!=0);
     for(int c=0;c<B;c++) printf("%d",(map_g.p[base+c].d&BG)!=0);
     printf(" BK:"); for(int c=0;c<B;c++) printf("%d",(map_g.p[base+c].d&BK)!=0);
     printf("\nQP:"); for(int t=0;t<n;t++) printf("%d",(map_g.p[base+2*n+t].d&QP)!=0);
     printf(" QN:"); for(int t=0;t<n;t++) printf("%d",(map_g.p[base+2*n+t].d&QN)!=0);
     printf(" QG:"); for(int t=0;t<n;t++) printf("%d",(map_g.p[base+2*n+t].d&QG)!=0);
     printf(" QK:"); for(int t=0;t<n;t++) printf("%d",(map_g.p[base+2*n+t].d&QK)!=0);
     printf(" QH:"); for(int t=0;t<n;t++) printf("%d",(map_g.p[base+2*n+t].d&QH)!=0);
     printf(" QR:"); for(int t=0;t<n;t++) printf("%d",(map_g.p[base+2*n+t].d&QR)!=0);
     printf(" CORR alta:"); for(int t=0;t<n;t++) printf("%d",(map_g.p[base+2*n+t].d&CORR)!=0);
     printf("\n");
   }
#ifdef MAP_TRAZA
   if(getenv("SITEOUT")){ static char pre[1024],fn[1100]; snprintf(pre,sizeof pre,"%s",getenv("SITEOUT"));
     snprintf(fn,sizeof fn,"%s_%d.txt",pre,bits); setenv("SITEOUT",fn,1); MAPTRACE_dump(); setenv("SITEOUT",pre,1); }
   else MAPTRACE_dump();
#endif
   int mal=0;
   for(int w=0;w<palabras;w++){
     num q=cociente(X[w],D[w]);
     for(int t=0;t<n;t++){                                // bit n-1-t en la celda 2n + t
       int r=(map_g.p[base+w*N+2*n+t].d&QR)!=0;
       if(r!=q[n-1-t]){ mal++; break; }
     }
   }
   printf("%6d %4d %8d %6d %8d   %s\n",bits,palabras,t1-t0,t2-t1,t2-t0,mal?"MAL":"ok");
   return mal?1:0;
}

int main(int argc,char**argv){
   MAPS_inicializa_el_sistema(1<<25);
   printf("%6s %4s %8s %6s %8s\n","bits","pal","lazo","final","total");
   int falla=0;
   int pal=getenv("SRT_PALABRAS")?atoi(getenv("SRT_PALABRAS")):16;   // divisiones por ancho
   if(getenv("SRT_SEMILLA")) rng^=strtoull(getenv("SRT_SEMILLA"),0,10)*0x9E3779B97F4A7C15ULL;
   for(int i=1;i<argc;i++) falla|=prueba(atoi(argv[i]),pal);
   MAPS_finaliza_el_sistema();
   return falla;
}
