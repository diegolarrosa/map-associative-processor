/*
 * tools/fastsim/fastsim.c — CARRIL EVOLUTIVO
 *
 * Simulador rapido de la celda de 2002: las mismas seis funciones que tocan
 * las celdas en archive/MAP (f_MAP, MAP_salida, lee_MAP, escribe_MAP,
 * lee_registro_MAP, escribe_registro_MAP), reescritas sobre vectores de bits:
 * cada columna de la celda y el registro q son un vector de bits sobre las
 * celdas, 64 por palabra de maquina. tools/fastsim/patch.sh renombra las
 * originales en la COPIA de las fuentes (*_original); archive/ no se toca.
 *
 * Tiene que dar exactamente lo mismo que f_MAP, instruccion por instruccion:
 * los mismos datos, los mismos q y los mismos contadores. Lo controla
 * tools/conformance/ (todas las cifras del proyecto, con los dos simuladores).
 *
 *   seleccion   el lazo de f_MAP (desde base + DIR, de a incremento_minimo,
 *               (DATO|DIR) == (DATO|i)) se recorre UNA vez por patron y queda
 *               como mascara de bits, en un cache.
 *   busqueda    q = AND de (columna == dato) sobre la mascara de columnas.
 *   escritura   donde q, las columnas de la mascara toman el dato.
 *   cascada     f_MAP recorre las celdas en orden creciente. Si lee i + s, la
 *               fuente todavia no se proceso: es un desplazamiento del q
 *               anterior. Si lee i - s y la fuente esta seleccionada, ya se
 *               proceso en esta misma instruccion y el resultado ENCADENA: q(i)
 *               es el AND de las coincidencias a lo largo de la cadena
 *               i, i - s, i - 2s ... hasta la primera celda cuya fuente no esta
 *               seleccionada (y el q anterior de esa fuente). Se calcula con
 *               saltos de puntero: log2(largo de la cadena) pasos.
 *   bloque      una fuente fuera del bloque da q = 0, como en f_MAP.
 *   simetrica   con FS_SIMETRICA (lo define tools/simetrica/parche.py, que tambien cambia f_MAP): las que
 *               leen i + s encadenan igual, hacia arriba, hasta la primera celda cuya fuente no esta
 *               seleccionada. Sin ciclo cerrado.
 */
#ifndef FS_SIMETRICA
 #define FS_SIMETRICA 0
#endif
#include <stdint.h>

typedef uint64_t FS_W;
#define FS_BITS 64

static FS_W *fs_col[32];      /* una por bit de celda */
static FS_W *fs_q;
static int   fs_palabras, fs_nb, fs_listo;

static void fs_inicia(void)
{
   int b;
   if(fs_listo) return;
   fs_nb=CANTIDAD_DE_BITS_MAP;
   fs_palabras=(map_g.tam+FS_BITS-1)/FS_BITS+2;
   for(b=0;b<fs_nb;b++) fs_col[b]=(FS_W*)calloc(fs_palabras,sizeof(FS_W));
   fs_q=(FS_W*)calloc(fs_palabras,sizeof(FS_W));
   fs_listo=1;
}

static int fs_bit(const FS_W *v, long i){ return (int)((v[i/FS_BITS]>>(i%FS_BITS))&1); }
static void fs_pon(FS_W *v, long i, int x){ if(x) v[i/FS_BITS]|=(FS_W)1<<(i%FS_BITS); else v[i/FS_BITS]&=~((FS_W)1<<(i%FS_BITS)); }

/* 64 bits de v desde el bit 'desde' (puede ser negativo o pasar el final),
   con ceros fuera de [lo, hi) */
static FS_W fs_lee64(const FS_W *v, long desde, long lo, long hi)
{
   FS_W r=0, m;
   if(desde>=lo && desde+FS_BITS<=hi && desde>=0){       /* camino rapido: dentro del bloque */
     long w=desde/FS_BITS; int o=(int)(desde%FS_BITS);
     return o ? (v[w]>>o)|(v[w+1]<<(FS_BITS-o)) : v[w];
   }
   long w=desde>=0? desde/FS_BITS : -((-desde+FS_BITS-1)/FS_BITS);
   int o=(int)(desde-w*FS_BITS);
   long tope=fs_palabras;
   if(w>=0 && w<tope) r=v[w]>>o;
   if(o && w+1>=0 && w+1<tope) r|=v[w+1]<<(FS_BITS-o);
   /* recorte a [lo, hi) */
   if(desde<lo){ long k=lo-desde; m=(k>=FS_BITS)?0:(~(FS_W)0<<k); r&=m; }
   if(desde+FS_BITS>hi){ long k=hi-desde; m=(k<=0)?0:(k>=FS_BITS?~(FS_W)0:(((FS_W)1<<k)-1)); r&=m; }
   return r;
}

/* ---- cache de mascaras de seleccion ---------------------------------- */
typedef struct {
   int dato, dir, base, fin, tp2; /* clave: el patron SIN normalizar y el bloque */
   long lo, hi;                   /* palabras [lo, hi] */
   FS_W *m;                       /* bits de las celdas seleccionadas */
   signed char encadena[64];      /* por distancia de cascada hacia abajo (codigo): -1 sin calcular */
   int usado;
} FS_MASC;

#define FS_CACHE 8192
static FS_MASC fs_cache[FS_CACHE];

static unsigned fs_hash(int a,int b,int c,int d){ unsigned h=2166136261u;
   h=(h^(unsigned)a)*16777619u; h=(h^(unsigned)b)*16777619u; h=(h^(unsigned)c)*16777619u; h=(h^(unsigned)d)*16777619u; return h; }

static int fs_normaliza(MAP *map, int *DATO, int *DIR);
static FS_MASC *fs_mascara(MAP *map, int dato, int dir_p)
{
   int base=map->i_b_i, fin=map->i_b_s2, tp2=map->t_p_2, DATO=dato, DIR=dir_p;
   unsigned h=(fs_hash(dato,dir_p,base,fin)^(unsigned)tp2*2654435761u)%FS_CACHE, k;
   long i, inc=1, lo=-1, hi=-1;
   FS_MASC *e;
   for(k=0;k<FS_CACHE;k++){
     e=&fs_cache[(h+k)%FS_CACHE];
     if(!e->usado) break;
     if(e->dato==dato && e->dir==dir_p && e->base==base && e->fin==fin && e->tp2==tp2) return e;
   }
   if(k==FS_CACHE){ /* lleno: se vacia (correcto, solo mas lento) */
     for(k=0;k<FS_CACHE;k++){ free(fs_cache[k].m); fs_cache[k].m=NULL; fs_cache[k].usado=0; }
     e=&fs_cache[h];
   }
   fs_normaliza(map,&DATO,&DIR);
   /* el lazo de f_MAP, una vez */
   for(i=0;i<32;i++){ if((DATO&(1<<i))==0) inc=2L<<i; else break; }
   for(i=(long)base+DIR;i<fin;i+=inc){
     if(i>=map_g.tam) break;
     if((DATO|DIR)!=(DATO|(int)i)) continue;
     if(lo<0) lo=i;
     hi=i;
   }
   e->dato=dato; e->dir=dir_p; e->base=base; e->fin=fin; e->tp2=tp2; e->usado=1;
   memset(e->encadena,-1,sizeof e->encadena);
   if(lo<0){ e->lo=0; e->hi=-1; e->m=NULL; return e; }
   e->lo=lo/FS_BITS; e->hi=hi/FS_BITS;
   e->m=(FS_W*)calloc(e->hi-e->lo+1,sizeof(FS_W));
   for(i=(long)base+DIR;i<fin;i+=inc){
     if(i>=map_g.tam) break;
     if((DATO|DIR)!=(DATO|(int)i)) continue;
     e->m[i/FS_BITS-e->lo]|=(FS_W)1<<(i%FS_BITS);
   }
   return e;
}

/* la mascara en la palabra absoluta w (0 fuera del rango) */
static FS_W fs_m(const FS_MASC *e, long w){ return (w<e->lo||w>e->hi)?0:e->m[w-e->lo]; }

/* mascara desplazada: bits de S en i - s, palabra w */
static FS_W fs_m_desp(const FS_MASC *e, long w, long s)
{
   long d=w*FS_BITS-s, w0=d>=0? d/FS_BITS : -((-d+FS_BITS-1)/FS_BITS);
   int o=(int)(d-w0*FS_BITS);
   FS_W r=fs_m(e,w0)>>o;
   if(o) r|=fs_m(e,w0+1)<<(FS_BITS-o);
   return r;
}

/* 1 si alguna celda seleccionada lee (i - s) de otra seleccionada */
static int fs_encadena(FS_MASC *e, int codigo, long s)
{
   long w; int r=0, c=codigo+(s<0?32:0);            /* s < 0: lee i + |s| (solo con FS_SIMETRICA) */
   if(codigo>=0 && codigo<32 && e->encadena[c]>=0) return e->encadena[c];
   if(e->m) for(w=e->lo;w<=e->hi && !r;w++) if(fs_m(e,w)&fs_m_desp(e,w,s)) r=1;
   if(codigo>=0 && codigo<32) e->encadena[c]=(signed char)r;
   return r;
}

/* las columnas de la mascara y su valor, preparadas una vez por instruccion */
static int fs_nc; static FS_W *fs_cc[32]; static FS_W fs_pol[32];
static void fs_prepara(CELDA d, CELDA M)
{
   int b; fs_nc=0;
   for(b=0;b<fs_nb;b++) if(M&(1<<b)){ fs_cc[fs_nc]=fs_col[b]; fs_pol[fs_nc]=(d&(1<<b))?0:~(FS_W)0; fs_nc++; }
}
/* coincidencia sobre las columnas preparadas, palabra w */
static inline FS_W fs_coincide(long w)
{
   FS_W r=~(FS_W)0; int k;
   for(k=0;k<fs_nc;k++) r&=fs_cc[k][w]^fs_pol[k];
   return r;
}

static FS_W *fs_tmp[4]; static long fs_tmp_n;
static FS_W *fs_buf(int k, long n)
{
   if(n>fs_tmp_n){ int j; for(j=0;j<4;j++){ free(fs_tmp[j]); fs_tmp[j]=(FS_W*)calloc(n,sizeof(FS_W)); } fs_tmp_n=n; }
   return fs_tmp[k];
}

/* Calcula el q nuevo de las celdas seleccionadas en nq[0 .. hi-lo] (palabras
   del rango de la mascara). cascada: 0 = no; ac = distancia con signo.
   compara: 1 = busqueda (AND con la coincidencia), 0 = escritura en cascada. */
static void fs_q_nuevo(MAP *map, FS_MASC *e, FS_W *nq, int cascada, long ac, int codigo,
                       int compara, CELDA d, CELDA M)
{
   long w, n=e->hi-e->lo+1, blo=map->i_b_i, bhi=map->i_b_s2;
   if(!cascada){
     for(w=e->lo;w<=e->hi;w++) nq[w-e->lo]=fs_coincide(w);
     return;
   }
   if((ac>0 && !FS_SIMETRICA) || !fs_encadena(e,codigo,-ac)){
     /* la fuente tiene el q anterior (o esta fuera del bloque: 0) */
     for(w=e->lo;w<=e->hi;w++){
       FS_W src=fs_lee64(fs_q,w*FS_BITS+ac,blo,bhi);
       nq[w-e->lo]=(compara?fs_coincide(w):~(FS_W)0)&src;
     }
     return;
   }
   /* encadena: saltos de puntero sobre la cadena de paso s */
   {
     long s=-ac, dist, sg=ac<0?-1:1;                     /* la cadena va hacia la fuente: i + sg dist */
     FS_W *V=nq, *L=fs_buf(0,n), *V2=fs_buf(1,n), *L2=fs_buf(2,n);
     int quedan=0;
     for(w=e->lo;w<=e->hi;w++){
       FS_W S=fs_m(e,w), prev=fs_m_desp(e,w,s);           /* S(i - s) */
       FS_W cab=S&~prev;                                   /* cabeza: la fuente no esta seleccionada */
       FS_W semilla=fs_lee64(fs_q,w*FS_BITS-s,blo,bhi);    /* q anterior de la fuente */
       FS_W A=(compara?fs_coincide(w):~(FS_W)0)&S;
       V[w-e->lo]=A&(~cab|semilla);
       L[w-e->lo]=S&prev;
       if(L[w-e->lo]) quedan=1;
     }
     for(dist=(s<0?-s:s);quedan;dist<<=1){
       quedan=0;
       for(w=e->lo;w<=e->hi;w++){
         long i=w-e->lo;
         /* V y L en i - dist, dentro del rango */
         long d0=w*FS_BITS+sg*dist, rlo=e->lo*FS_BITS, rhi=(e->hi+1)*FS_BITS;
         FS_W v=0, l=0;
         {
           long ww=d0>=0? d0/FS_BITS : -((-d0+FS_BITS-1)/FS_BITS); int o=(int)(d0-ww*FS_BITS);
           FS_W a0=(ww>=e->lo&&ww<=e->hi)?V[ww-e->lo]:0, a1=(ww+1>=e->lo&&ww+1<=e->hi)?V[ww+1-e->lo]:0;
           FS_W b0=(ww>=e->lo&&ww<=e->hi)?L[ww-e->lo]:0, b1=(ww+1>=e->lo&&ww+1<=e->hi)?L[ww+1-e->lo]:0;
           v=a0>>o; l=b0>>o; if(o){ v|=a1<<(FS_BITS-o); l|=b1<<(FS_BITS-o); }
           (void)rlo; (void)rhi;
         }
         V2[i]=V[i]&(~L[i]|v);
         L2[i]=L[i]&l;
         if(L2[i]) quedan=1;
       }
       memcpy(V,V2,n*sizeof(FS_W)); memcpy(L,L2,n*sizeof(FS_W));
     }
   }
}

static void fs_aplica_q(FS_MASC *e, const FS_W *nq)
{
   long w;
   for(w=e->lo;w<=e->hi;w++){ FS_W S=e->m[w-e->lo]; fs_q[w]=(fs_q[w]&~S)|(nq[w-e->lo]&S); }
}

static void fs_escribe(FS_MASC *e, CELDA d, CELDA M)
{
   long w; int b;
   for(w=e->lo;w<=e->hi;w++){
     FS_W T=e->m[w-e->lo]&fs_q[w];
     if(!T) continue;
     for(b=0;b<fs_nb;b++) if(M&(1<<b)){
       if(d&(1<<b)) fs_col[b][w]|=T; else fs_col[b][w]&=~T;
     }
   }
}

static int fs_normaliza(MAP *map, int *DATO, int *DIR)
{
#ifndef NO_NORMALIZA_PATRON_MAP
 #ifdef NORMALIZA_PATRON_MAP
   normaliza_patron_MAP(map,DATO,DIR);
 #else
  #ifdef NORMALIZA_PATRON_MASCARA_MAP
   normaliza_patron_mascara_MAP(map,DATO,DIR);
  #endif
 #endif
#endif
   return 0;
}

/* busqueda o escritura en cascada SIN encadenamiento, en el lugar: la fuente de
   la palabra w se lee antes de escribir w, y las palabras siguientes todavia no
   se tocaron (para ac > 0); para ac < 0 sin encadenamiento las fuentes no estan
   seleccionadas y no cambian. */
static void fs_cascada_directa(MAP *map, FS_MASC *e, long ac, int compara, int escribe)
{
   long w, blo=map->i_b_i, bhi=map->i_b_s2; int k;
   for(w=e->lo;w<=e->hi;w++){
     FS_W S=e->m[w-e->lo], nq;
     if(!S) continue;
     nq=fs_lee64(fs_q,w*FS_BITS+ac,blo,bhi);
     if(compara) nq&=fs_coincide(w);
     fs_q[w]=(fs_q[w]&~S)|(nq&S);
     if(escribe){ FS_W T=S&nq; if(T) for(k=0;k<fs_nc;k++){ if(fs_pol[k]) fs_cc[k][w]&=~T; else fs_cc[k][w]|=T; } }
   }
}

/* Aviso: el rapido guarda los datos en sus propios planos de bits y no usa map_g.p (que asignar_MAP crea con
   calloc, en cero). Un programa que escribe las celdas directamente (map_g.p[...]) en lugar de usar escribe_MAP
   y lee_MAP no ve sus datos aca, y sus resultados no valen. Si map_g.p deja de estar en cero, se avisa una vez.
   Se revisa en la primera instruccion y cada 4.096. tools/conformance/fuzz.cpp usa map_g.p a proposito (corre
   el f_MAP de 2004 al lado): pone fs_sin_aviso_memoria = 1. */
int fs_sin_aviso_memoria = 0;
static void fs_revisa_memoria(void)
{
   static long llamadas; static int avisado; long i;
   if(fs_sin_aviso_memoria || avisado || (llamadas++ & 4095) || !map_g.p) return;
   for(i=0;i<map_g.tam;i++) if(map_g.p[i].d || map_g.p[i].q){
     fprintf(stderr,"fastsim: AVISO: el programa escribio la celda %ld directamente (map_g.p); el simulador "
                    "rapido no lo ve y los resultados no valen. Usar escribe_MAP y lee_MAP, o el simulador de 2004.\n", i);
     avisado=1; return;
   }
}

int f_MAP(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,
          CELDA d, CELDA m, int dato_patron, int dir_patron)
{
   long ac, w; CELDA M; FS_MASC *e; int k;
   fs_inicia();
   fs_revisa_memoria();
   M=m&MASCARA_DATOS_CELDA_MAP;
   if(dir_patron<0) return 1;
   map_g.clock_1++;
   e=fs_mascara(map,dato_patron,dir_patron);
   if(!e->m) return 0;
   fs_prepara(d,M);
   ac=TIPO_DE_SALTO_MAP(codigo_de_salto);
   if(codigo_de_operacion&0x4) ac=-ac;
   if(!(codigo_de_operacion&0x2)){
     if(codigo_de_operacion&0x1){                 /* escritura donde q */
       for(w=e->lo;w<=e->hi;w++){
         FS_W T=e->m[w-e->lo]&fs_q[w];
         if(T) for(k=0;k<fs_nc;k++){ if(fs_pol[k]) fs_cc[k][w]&=~T; else fs_cc[k][w]|=T; }
       }
     } else {                                     /* busqueda */
       for(w=e->lo;w<=e->hi;w++){
         FS_W S=e->m[w-e->lo];
         if(S) fs_q[w]=(fs_q[w]&~S)|(fs_coincide(w)&S);
       }
     }
     return 0;
   }
   /* con cascada */
   if((ac>0 && !FS_SIMETRICA) || !fs_encadena(e,codigo_de_salto,-ac)){
     fs_cascada_directa(map,e,ac,!(codigo_de_operacion&0x1),codigo_de_operacion&0x1);
     return 0;
   }
   {
     FS_W *nq=fs_buf(3,e->hi-e->lo+1);
     fs_q_nuevo(map,e,nq,1,ac,codigo_de_salto,!(codigo_de_operacion&0x1),d,M);
     fs_aplica_q(e,nq);
     if(codigo_de_operacion&0x1) fs_escribe(e,d,M);
   }
   return 0;
}

struct SALIDA_ASOCIATIVA MAP_salida(MAP *map, BYTE codigo_de_operacion,
               int codigo_de_salto, CELDA d, CELDA m,
               int dato_patron, int dir_patron)
{
   struct SALIDA_ASOCIATIVA s_a; long ac, w; CELDA M; FS_MASC *e;
   fs_inicia();
   fs_revisa_memoria();
   M=m&MASCARA_DATOS_CELDA_MAP;
   s_a.sa=0; s_a.sb=0;
   if((dir_patron<0)||(codigo_de_operacion&0x1)) return s_a;
   map_g.clock_2++;
   e=fs_mascara(map,dato_patron,dir_patron);
   if(!e->m) return s_a;
   fs_prepara(d,M);
   ac=TIPO_DE_SALTO_MAP(codigo_de_salto);
   if(codigo_de_operacion&0x4) ac=-ac;
   {
     FS_W *nq=fs_buf(3,e->hi-e->lo+1);
     fs_q_nuevo(map,e,nq,(codigo_de_operacion&0x2)!=0,ac,codigo_de_salto,1,d,M);
     fs_aplica_q(e,nq);
     for(w=e->lo;w<=e->hi;w++){
       FS_W x=nq[w-e->lo]&e->m[w-e->lo]; int b;
       for(b=0;x;b++,x>>=1) if(x&1){ int i=(int)(w*FS_BITS+b); s_a.sa|=i; s_a.sb|=~i; }
     }
   }
   return s_a;
}

CELDA lee_MAP(int dir)
{
   CELDA r=0; int b;
   fs_inicia();
   map_g.clock_5++;
   if((dir>=0)&&(dir<map_g.tam)){
     for(b=0;b<fs_nb;b++) if(fs_bit(fs_col[b],dir)) r|=(CELDA)(1<<b);
     return r;
   }
   return 0;
}

int escribe_MAP(int dir, CELDA d)
{
   int b;
   fs_inicia();
   map_g.clock_6++;
   if((dir>=0)&&(dir<map_g.tam)){
     d&=MASCARA_DATOS_CELDA_MAP;
     for(b=0;b<fs_nb;b++) fs_pon(fs_col[b],dir,(d>>b)&1);
     return 0;
   }
   return 1;
}

BYTE lee_registro_MAP(int dir)
{
   fs_inicia();
   if((dir>=0)&&(dir<map_g.tam)) return (BYTE)fs_bit(fs_q,dir);
   return 0;
}

int escribe_registro_MAP(int dir, BYTE q)
{
   fs_inicia();
   if((dir>=0)&&(dir<map_g.tam)){ fs_pon(fs_q,dir,q!=0); return 0; }
   return 1;
}
