/*
 * src/l1/mapk_division.c — CARRIL EVOLUTIVO
 *
 * Division corta: el divisor es un entero de pocos bits. Contrato de
 * MAPOLUES_division_c2 (s = A·2^tam / B, en doble longitud), desviado desde
 * MAP_S_division_n por src/l1/patch.py. Requiere mapk_suma.c antes en el
 * mismo build (usa MAPK_prefijos y MAPK_codigo_de_salto).
 *
 * El programa declara que el divisor es un entero c con |c| < 2^d escribiendo
 * MAPK_divisor_corto_bits = d antes de dividir (y 0 despues). La maquina es
 * SIMD: no puede elegir el camino mirando el dato de cada palabra, asi que la
 * cota la promete el programa, como un tipo. Con MAPK_divisor_corto_bits = 0,
 * o si el formato no permite la division corta, se usa la rutina de 2004.
 *
 * Si B = c·2^t (t = coma del divisor), Q = floor(A·2^(tam-t) / c): una
 * division larga de n = 2 tam - t pasos con el resto en una ventana fija de
 * W celdas (W potencia de dos, W >= d + 2). Esquema y costo por paso en
 * tools/short_division/div_corta.cpp: 15 log2 W + 51, mas un salto por cada
 * bit en uno de n (el bit del cociente baja n posiciones).
 *
 * Disposicion (posiciones del registro de doble longitud, celdas pares):
 *   [ cociente que entra en t-W | dividendo que sube | ventana 2 tam - W .. 2 tam - 1 ]
 *
 * Columnas: x1 y x3 se alternan como registro, x4 = c, x5 = T, s = K; la
 * columna libre del par hace de G. Al final el cociente se baja t - W
 * posiciones a s.
 *
 * Con signo: |a| y |c| al entrar, y el cociente negado si sA xor sB
 * (division truncada hacia cero, como la de 2004).
 */

int MAPK_divisor_corto_bits = 0;

/* src/l1/mapk_div_srt.c (perfil prefijos+csa+srt): 1 si hizo la division */
int MAPK_div_srt(MAP *, unsigned int, unsigned int, MAP_FORMATO_DE_DATO *, MAP_FORMATO_DE_DATO *,
                 MAP_FORMATO_DE_DATO *, MAP_FORMATO_DE_DATO *, MAP_FORMATO_DE_DATO *,
                 MAP_FORMATO_DE_DATO *, MAP_FORMATO_DE_DATO *, MAP_FORMATO_DE_DATO *);

static int MAPK_lg(int x){ int l=0; while((1<<l)<x) l++; return l; }

/* contexto: registro de doble longitud. Posiciones p = 0 .. 2 tam - 1. */
typedef struct {
   MAP *map;
   unsigned int dto, dir;      /* todas las posiciones del registro (con la distribucion compleja) */
   unsigned int spc_dato;
   int f0, L2;                 /* paso de celda 2^f0; 2 tam = 2^L2 posiciones */
} MAPK_REG;

/* patron de las posiciones con los bits bajos (los de 'libres') libres y los
   altos fijos en 'fijo' (posiciones relativas al registro) */
static void MAPK_pat(const MAPK_REG *r, unsigned int libres, unsigned int fijo,
                     unsigned int *dto, unsigned int *dir)
{
   *dto = (libres<<r->f0) | r->spc_dato;
   *dir = (r->dir | (fijo<<r->f0)) & ~*dto;
}
#define POS_TODAS(r)   ((1u<<(r)->L2)-1),0u

static void MAPK_F(const MAPK_REG *r, int op, int salto, unsigned int d, unsigned int m,
                   unsigned int libres, unsigned int fijo)
{
   unsigned int dto, dir; MAPK_pat(r,libres,fijo,&dto,&dir);
   _F_MAP(r->map,op,salto,d,m,dto,dir);
}

/* dst = src desplazado s posiciones (s > 0 hacia arriba, s < 0 hacia abajo),
   en pasos potencia de dos alternando src/dst. Lo que entra por el borde es 0.
   Devuelve la mascara de la columna donde quedo. */
static unsigned int MAPK_desplaza(const MAPK_REG *r, unsigned int src, unsigned int otra, int s)
{
   int k, arriba=(s>0), a=arriba?s:-s, v;
   unsigned int todas=(1u<<r->L2)-1;
   for(k=0;a;k++,a>>=1){
     if(!(a&1)) continue;
     int salto=MAPK_codigo_de_salto(1<<(r->f0+k));
     unsigned int lib=todas&~(1u<<k);
     MAPK_F(r,0,0,0,0,POS_TODAS(r)); MAPK_F(r,1,0,0,otra,POS_TODAS(r));
     for(v=1;v>=0;v--){
       MAPK_F(r,0,0,src,src,POS_TODAS(r));
       /* hacia arriba: la posicion i lee i - 2^k (op6); hacia abajo, i + 2^k (op2) */
       MAPK_F(r,arriba?6:2,salto,0,0,lib,(unsigned)v<<k);
       MAPK_F(r,1,0,otra,otra,lib,(unsigned)v<<k);
     }
     /* borde: las 2^k posiciones que leyeron fuera del registro */
     if(arriba){ MAPK_F(r,0,0,0,0,(1u<<k)-1,0);            MAPK_F(r,1,0,0,otra,(1u<<k)-1,0); }
     else      { MAPK_F(r,0,0,0,0,(1u<<k)-1,todas&~((1u<<k)-1)); MAPK_F(r,1,0,0,otra,(1u<<k)-1,todas&~((1u<<k)-1)); }
     { unsigned int t=src; src=otra; otra=t; }
   }
   return src;
}

/* el q de la posicion 'desde' viaja a 'hasta' por saltos potencia de dos (uno
   por bit de la distancia); las posiciones intermedias pierden su q. El
   llamador hace la busqueda en 'desde' y la escritura en 'hasta'. */
static void MAPK_lleva(const MAPK_REG *r, unsigned int desde, unsigned int hasta)
{
   unsigned int p=desde, dd=(hasta<desde)?desde-hasta:hasta-desde; int k;
   for(k=r->L2-1;k>=0;k--) if(dd&(1u<<k)){
     if(hasta<desde){ p-=1u<<k; MAPK_F(r,2,MAPK_codigo_de_salto(1<<(r->f0+k)),0,0,0,p); }
     else           { p+=1u<<k; MAPK_F(r,6,MAPK_codigo_de_salto(1<<(r->f0+k)),0,0,0,p); }
   }
}

/* region de 2^L posiciones (bits bajos libres, altos en 'fijo'): la columna
   col, que vale 1 solo en la posicion de arriba (o de abajo), pasa a valer
   eso en toda la region. L niveles, 3 instrucciones cada uno, profundidad 1. */
static void MAPK_difunde_abajo(const MAPK_REG *r, unsigned int col, int L, unsigned int fijo)
{
   unsigned int lib=(1u<<L)-1; int k;
   for(k=0;k<L;k++){
     MAPK_F(r,0,0,col,col,lib,fijo);
     MAPK_F(r,2,MAPK_codigo_de_salto(1<<(r->f0+k)),0,0,lib&~(1u<<k),fijo);
     MAPK_F(r,1,0,col,col,lib&~(1u<<k),fijo);
   }
}
static void MAPK_difunde_arriba(const MAPK_REG *r, unsigned int col, int L, unsigned int fijo)
{
   unsigned int lib=(1u<<L)-1; int k;
   for(k=0;k<L;k++){
     MAPK_F(r,0,0,col,col,lib,fijo);
     MAPK_F(r,6,MAPK_codigo_de_salto(1<<(r->f0+k)),0,0,lib&~(1u<<k),fijo|(1u<<k));
     MAPK_F(r,1,0,col,col,lib&~(1u<<k),fijo|(1u<<k));
   }
}

/* x := -x donde F, en una region de 2^L posiciones: x := (x xor F) + f, con f
   el valor de F en la posicion de abajo. Una suma por prefijos, sin columna de
   ceros. mX entra y sale; mU y mV quedan con (x xor F) y f; mG y mK son
   auxiliares (mF puede ser una de ellas: se lee antes). Cinco columnas distintas. */
static void MAPK_niega_si(const MAPK_REG *r, int L, unsigned int fijo, unsigned int mX, unsigned int mF,
                          unsigned int mU, unsigned int mV, unsigned int mG, unsigned int mK)
{
   unsigned int lib=(1u<<L)-1, dto, dir; int k, salto[32], bit[32];
   for(k=0;k<L;k++){ salto[k]=MAPK_codigo_de_salto(1<<(r->f0+k)); bit[k]=k; }
   MAPK_F(r,0,0,0,0,lib,fijo);      MAPK_F(r,1,0,0,mU|mV,lib,fijo);
   MAPK_F(r,0,0,mX,mX|mF,lib,fijo); MAPK_F(r,1,0,mU,mU,lib,fijo);    /* x = 1, F = 0 */
   MAPK_F(r,0,0,mF,mX|mF,lib,fijo); MAPK_F(r,1,0,mU,mU,lib,fijo);    /* x = 0, F = 1 */
   MAPK_F(r,0,0,mF,mF,0,fijo);      MAPK_F(r,1,0,mV,mV,0,fijo);      /* f */
   MAPK_pat(r,lib,fijo,&dto,&dir);
   MAPK_prefijos(r->map,lib<<r->f0,dto,dir,r->f0,L,salto,bit,mU,mV,mX,mG,mK,0);
   /* bit 0: MAPK_prefijos lee el acarreo de la celda de abajo, que fuera de la
      region tiene un q de otra instruccion. Sin acarreo inicial: x0 = u0 xor v0 */
   MAPK_F(r,0,0,0,0,0,fijo);        MAPK_F(r,1,0,0,mX,0,fijo);
   MAPK_F(r,0,0,mU,mU|mV,0,fijo);   MAPK_F(r,1,0,mX,mX,0,fijo);
   MAPK_F(r,0,0,mV,mU|mV,0,fijo);   MAPK_F(r,1,0,mX,mX,0,fijo);
}

/* borra columnas en una region */
static void MAPK_borra(const MAPK_REG *r, unsigned int cols, unsigned int lib, unsigned int fijo)
{
   MAPK_F(r,0,0,0,0,lib,fijo); MAPK_F(r,1,0,0,cols,lib,fijo);
}

#ifdef MAPK_DEPURA
/* imprime las posiciones [desde, desde+cuantas) de una columna, palabra 0 */
static void MAPK_vuelca(const MAPK_REG *r, const char *que, unsigned int col, int desde, int cuantas)
{
   int p; fprintf(stderr,"%-28s",que);
   for(p=desde+cuantas-1;p>=desde;p--) fputc((map_g.p[r->map->i_b_i+(p<<r->f0)].d&col)?'1':'0',stderr);
   fputc('\n',stderr);
}
#else
#define MAPK_vuelca(r,que,col,desde,cuantas)
#endif

/* 1 si la division corta se puede hacer con este formato */
static int MAPK_division_corta_aplica(MAP_FORMATO_DE_DATO *s, MAP_FORMATO_DE_DATO *a,
                                      MAP_FORMATO_DE_DATO *b, int t, unsigned int spc_dir,
                                      MAPK_REG *r, int *W)
{
   int d=MAPK_divisor_corto_bits, f0, L;
   unsigned int dto1=s->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO, k;
   if(d<=0) return 0;
   for(*W=1;*W<d+2;*W<<=1);
   if(dto1==0) return 0;
   for(f0=0;!(dto1&(1u<<f0));f0++);
   for(L=0;dto1&(1u<<(f0+L));L++);
   if((dto1>>f0)!=(1u<<L)-1) return 0;
   if((1<<L)!=2*b->tam) return 0;              /* registro de doble longitud */
   if(t<*W || t+d>b->tam-1) return 0;          /* el cociente entra abajo; c entra en el formato */
   for(k=0;k<(unsigned)L;k++) if(MAPK_codigo_de_salto(1<<(f0+k))<0) return 0;
   if(f0<1 || MAPK_codigo_de_salto(1)<0) return 0;
   /* la disposicion de MAP_S_division_n: a y b en el carril impar de las mismas
      celdas, a en la mitad baja y b en la alta (ver EXP-DIVISION-CORTA §2) */
   {
     unsigned int rdir=(s->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)&~(dto1);
     unsigned int adto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO, adir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
     unsigned int bdto=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO, bdir=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
     unsigned int mitad=((1u<<(L-1))-1)<<f0, carril=1u<<(f0-1);
     if(adto!=mitad || bdto!=mitad || a->tam!=b->tam) return 0;
     if(adir!=(rdir|carril) || bdir!=(rdir|carril|(1u<<(f0+L-1)))) return 0;
     (void)spc_dir;
   }
   r->f0=f0; r->L2=L;
   return 1;
}

int MAPK_division_c2(MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                     MAP_FORMATO_DE_DATO *a, MAP_FORMATO_DE_DATO *b,
                     MAP_FORMATO_DE_DATO *s,
                     MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
                     MAP_FORMATO_DE_DATO *x3, MAP_FORMATO_DE_DATO *x4,
                     MAP_FORMATO_DE_DATO *x5, int t)
{
   MAPK_REG r; int W, tam=b->tam, n, LW, j, k, v, salto_w[32], bit_w[32];
   unsigned int mA=MAPK_MASCARA(a), mB=MAPK_MASCARA(b), mS=MAPK_MASCARA(s);
   unsigned int m1=MAPK_MASCARA(x1), m3=MAPK_MASCARA(x3), mC=MAPK_MASCARA(x4), mT=MAPK_MASCARA(x5), mK=mS;
   unsigned int X, Y, todas, dto, dir;
   if(!MAPK_division_corta_aplica(s,a,b,t,spc_dir,&r,&W)){
     if(MAPK_div_srt(map,spc_dato,spc_dir,a,b,s,x1,x2,x3,x4,x5)) return 0;     /* SRT, si el perfil la pide */
     return MAPOLUES_division_c2(map,spc_dato,spc_dir,a,b,s,x1,x2,x3,x4,x5);
   }
   r.map=map; r.spc_dato=spc_dato;
   r.dir=((s->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)|spc_dir)&~((s->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)|spc_dato);
   todas=(1u<<r.L2)-1; LW=MAPK_lg(W); n=2*tam-t;
   for(k=0;k<LW;k++){ salto_w[k]=MAPK_codigo_de_salto(1<<(r.f0+k)); bit_w[k]=k; }

   /* 0. borra el registro, c, T y K */
   MAPK_borra(&r,m1|m3|mC|mT|mK,POS_TODAS(&r));
   {
     unsigned int adto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO, adir=(a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)|spc_dir;
     unsigned int bdto=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO, bdir=(b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)|spc_dir;
     unsigned int baja=(1u<<(r.L2-1))-1, alta=1u<<(r.L2-1), arriba=todas, c;

     /* 1. a (celdas impares, mitad baja) -> x1, posiciones 0 .. tam-1
           (la celda par p lee la impar p+1: op2, salto de una celda) */
     _F_MAP(map,0,0,mA,mA,adto|spc_dato,adir&~(adto|spc_dato));
     MAPK_F(&r,2,MAPK_codigo_de_salto(1),0,0,baja,0);
     MAPK_F(&r,1,0,m1,m1,baja,0);
     /* |a|: el signo (posicion tam-1) se difunde en x3 a la mitad baja, y a := (a xor F) + f.
        Queda sA = f en s, posicion 0, y pasa a x5 */
     MAPK_F(&r,0,0,m1,m1,0,tam-1);  MAPK_F(&r,1,0,m3,m3,0,tam-1);
     MAPK_difunde_abajo(&r,m3,r.L2-1,0);
     MAPK_niega_si(&r,r.L2-1,0,m1,m3,mT,mS,m3,mC);
     MAPK_borra(&r,m3|mC|mT,baja,0);
     MAPK_F(&r,0,0,mS,mS,0,0); MAPK_F(&r,1,0,mT,mT,0,0);
     MAPK_borra(&r,mS,baja,0);
     MAPK_vuelca(&r,"a tras |a|",m1,0,24);
     /* sube tam - W */
     X=MAPK_desplaza(&r,m1,m3,tam-W);
     Y=(X==m1)?m3:m1;

     /* 2. b (impares, mitad alta) -> x4, posiciones tam .. 2 tam - 1 */
     _F_MAP(map,0,0,mB,mB,bdto|spc_dato,bdir&~(bdto|spc_dato));
     MAPK_F(&r,2,MAPK_codigo_de_salto(1),0,0,baja,alta);
     MAPK_F(&r,1,0,mC,mC,baja,alta);
     MAPK_vuelca(&r,"b cargado (alto)",mC,tam+t,24);
     /* sB (posicion de arriba): una copia en s, arriba; y sQ = sA xor sB en x5, posicion 0 */
     MAPK_F(&r,0,0,mC,mC,0,arriba); MAPK_F(&r,1,0,mS,mS,0,arriba);
     MAPK_borra(&r,Y,0,0);
     MAPK_F(&r,0,0,mC,mC,0,arriba); MAPK_lleva(&r,arriba,0); MAPK_F(&r,1,0,Y,Y,0,0);
     MAPK_F(&r,0,0,Y|mT,Y|mT,0,0);  MAPK_F(&r,1,0,0,Y|mT,0,0);       /* los dos: 0 */
     MAPK_F(&r,0,0,Y,Y,0,0);        MAPK_F(&r,1,0,mT,mT,0,0);        /* solo sB: 1 */
     MAPK_borra(&r,Y,0,0);
     /* c = b / 2^t sube a la ventana: tam + t -> 2 tam - W */
     c=MAPK_desplaza(&r,mC,Y,tam-W-t);
     if(c!=mC){ MAPK_borra(&r,mC,POS_TODAS(&r)); MAPK_F(&r,0,0,c,c,POS_TODAS(&r)); MAPK_F(&r,1,0,mC,mC,POS_TODAS(&r)); }
     MAPK_vuelca(&r,"c desplazado (ventana)",mC,2*tam-W,W);
     /* c solo en la ventana: borra las posiciones < 2 tam - W */
     { int kk; for(kk=r.L2-1;kk>=LW;kk--) MAPK_borra(&r,mC,(1u<<kk)-1,todas&~((1u<<(kk+1))-1)); }
     /* |c|: sB (en s, arriba de la ventana) se difunde a la ventana, y c := (c xor F) + f */
     MAPK_difunde_abajo(&r,mS,LW,todas&~(W-1));
     MAPK_niega_si(&r,LW,todas&~(W-1),mC,mS,Y,mT,mS,X);
     MAPK_borra(&r,Y|mT|mS|X,W-1,todas&~(W-1));
     MAPK_vuelca(&r,"c tras |c|",mC,2*tam-W,W);
     MAPK_vuelca(&r,"sQ (x5, pos 0)",mT,0,1);
   }

   /* 2. n pasos */
   {
     unsigned int win_lib=W-1, win_fijo=todas&~(W-1);
     unsigned int c0=t-W, abajo=2*tam-W;
     MAPK_pat(&r,win_lib,win_fijo,&dto,&dir);
     for(j=0;j<n;j++){
       /* 2.1 Y = X desplazado una posicion hacia arriba */
       MAPK_F(&r,0,0,0,0,POS_TODAS(&r)); MAPK_F(&r,1,0,0,Y,POS_TODAS(&r));
       for(v=1;v>=0;v--){
         MAPK_F(&r,0,0,X,X,POS_TODAS(&r));
         MAPK_F(&r,6,salto_w[0],0,0,todas&~1u,(unsigned)v);
         MAPK_F(&r,1,0,Y,Y,todas&~1u,(unsigned)v);
       }
       MAPK_F(&r,0,0,0,0,0,0); MAPK_F(&r,1,0,0,Y,0,0);
       /* 2.2 T = R - c en la ventana (X queda libre: hace de G) */
       MAPK_prefijos(map,((unsigned)W-1u)<<r.f0,dto,dir,r.f0,LW,salto_w,bit_w,Y,mC,mT,X,mK,1);
       /* 2.3 K = (T >= 0), difundido desde la celda de arriba */
       MAPK_F(&r,0,0,0,0,win_lib,win_fijo); MAPK_F(&r,1,0,0,mK,win_lib,win_fijo);
       MAPK_F(&r,0,0,0,mT,0,todas); MAPK_F(&r,1,0,mK,mK,0,todas);
       for(k=0;k<LW;k++){
         MAPK_F(&r,0,0,mK,mK,win_lib,win_fijo);
         MAPK_F(&r,2,salto_w[k],0,0,win_lib&~(1u<<k),win_fijo);
         MAPK_F(&r,1,0,mK,mK,win_lib&~(1u<<k),win_fijo);
       }
       /* 2.4 donde K: R := T */
       MAPK_F(&r,0,0,mK,mK,win_lib,win_fijo); MAPK_F(&r,1,0,0,Y,win_lib,win_fijo);
       MAPK_F(&r,0,0,mK|mT,mK|mT,win_lib,win_fijo); MAPK_F(&r,1,0,Y,Y,win_lib,win_fijo);
       /* 2.5 el bit del cociente baja n posiciones, hasta c0, un salto por bit de n */
       MAPK_F(&r,0,0,mK,mK,0,abajo);
       { unsigned int p=abajo; int nn=n;
         for(k=r.L2;k>=0;k--) if(nn&(1<<k)){
           p-=1u<<k; MAPK_F(&r,2,MAPK_codigo_de_salto(1<<(r.f0+k)),0,0,0,p);
         }
       }
       MAPK_F(&r,1,0,Y,Y,0,c0);
       { unsigned int tt=X; X=Y; Y=tt; }
     }
   }

   /* 3. borra la ventana (el resto) y baja el cociente t - W posiciones a s */
   MAPK_borra(&r,X,W-1,todas&~(W-1));
   {
     unsigned int q=MAPK_desplaza(&r,X,Y,-(int)(t-W)), libre=(q==m1)?m3:m1;
     MAPK_borra(&r,mS,POS_TODAS(&r));
     MAPK_F(&r,0,0,q,q,POS_TODAS(&r)); MAPK_F(&r,1,0,mS,mS,POS_TODAS(&r));
     /* 4. signo: sQ (x5, posicion 0) se difunde en x4 a todo el registro, y s := (s xor F) + f */
     MAPK_borra(&r,mC,POS_TODAS(&r));
     MAPK_F(&r,0,0,mT,mT,0,0); MAPK_F(&r,1,0,mC,mC,0,0);
     MAPK_difunde_arriba(&r,mC,r.L2,0);
     MAPK_niega_si(&r,r.L2,0,mS,mC,q,libre,mC,mT);
   }
   return 0;
}
