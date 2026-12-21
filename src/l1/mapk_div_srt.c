/*
 * src/l1/mapk_div_srt.c — CARRIL EVOLUTIVO
 *
 * La division de punto fijo de la libreria con el nucleo SRT de base 2 y el
 * resto en carry-save (tools/division/srt_div.cpp, docs/history/es/EXP-DIVISION-SRT.md).
 * Contrato de MAPOLUES_division_c2: s = trunc(A 2^tam / B) en doble longitud,
 * complemento a dos (MAP_S_division_n saca despues los bits segun la coma).
 * Se llama desde MAPK_division_c2 (mapk_division.c) cuando la division corta
 * no se aplica. Requiere mapk_suma.c y mapk_division.c antes en el mismo build.
 *
 * PERFIL prefijos+csa+srt (MAPK_DIV_SRT = 1). Solo usa los auxiliares que el
 * formato de operacion reserva: x1, s, x3, x4, x5 en el carril par (S, C, Sn,
 * Cn, Y) y x2, la columna de a y b, y x7 en el impar (QP con el signo del
 * cociente arriba, DP, QN). x7 solo existe en el formato de todas las
 * operaciones (MAP_SC_TODO); MAP_S_division_n lo pasa en MAPK_div_x7
 * (src/l1/patch.py). Sin x7, la division de 2004.
 *
 * Las filas 7 y 8 de las celdas (columnas 64 y 128) NO estan libres: el
 * asignador pone ahi variables del usuario. Una primera version las usaba y
 * pisaba variables vivas (Borwein y Chudnovsky sin division corta daban 0
 * decimales). Usarlas solo vale como demostracion o como aplicacion final de
 * 8 bits; con la regla de la celda de 16 bits se simulan dejando un espacio
 * de patron vacio, a costa de eficiencia. Esta version no usa columnas fijas:
 * sirve con 8 y con 16 bits por celda (EXP-DIVISION-SRT-LIBRERIA.md).
 *
 * Pasos:
 *   1. |a| y |b| en el carril par, posiciones 0 .. tam-1; el signo del cociente
 *      se guarda en x2, carril impar, posicion de arriba.
 *   2. Normalizar: para k = L-1 .. 0, si los 2^k bits altos de |b| son cero, |b|
 *      y |a| suben 2^k. Queda D = |b| 2^z con el bit tam-1 en uno, y A' = |a| 2^z.
 *      Entonces trunc(A 2^tam / B) en magnitud = floor(x' 2^m / d), con
 *      x' = A'/2^(2 tam - 1), d = D/2^tam y m = 2 tam - 1 pasos.
 *   3. Dar vuelta el orden de las posiciones (el nucleo es de mas a menos
 *      significativo) y ubicar x' y d como en el prototipo.
 *   4. m pasos SRT en el carril par; Y = +-DP se arma leyendo DP del carril
 *      impar. Los digitos van al carril impar, ya en la posicion del
 *      cociente: q_j en la posicion m - j.
 *   5. Signo del resto (si es negativo, el cociente baja 1), Q = Q+ - Q- - corr,
 *      el signo, y a s.
 *
 * No cubre: B = 0, B = -2^(tam-1) (no hay bit libre para normalizar) y
 * A = -2^(tam-1) con |B| = 1 (el cociente no entra en la magnitud). En esos
 * casos el resultado no es el de 2004.
 */

#ifndef MAPK_DIV_SRT
 #define MAPK_DIV_SRT 0      /* 1 en el perfil prefijos+csa+srt (src/l1/perfil.sh) */
#endif

/* registro del carril impar a partir del par */
static MAPK_REG MAPK_impar(const MAPK_REG *r)
{
   MAPK_REG o=*r; o.dir|=1u<<(r->f0-1); return o;
}

/* difusion desde la posicion 0 a todo el registro: q == col despues de cada op7 */
static void MAPK_srt_difunde(const MAPK_REG *r, unsigned int col)
{
   int k; unsigned int todas=(1u<<r->L2)-1;
   MAPK_F(r,0,0,col,col,POS_TODAS(r));
   for(k=0;k<r->L2;k++) MAPK_F(r,7,MAPK_codigo_de_salto(1<<(r->f0+k)),col,col,todas&~(1u<<k),1u<<k);
}

/* dst = src con las posiciones dadas vuelta (p -> 2^L2 - 1 - p). Usa src, otra y dst
   alternadas; devuelve la columna donde quedo. */
static unsigned int MAPK_srt_vuelta(const MAPK_REG *r, unsigned int src, unsigned int otra)
{
   int k; unsigned int todas=(1u<<r->L2)-1;
   for(k=0;k<r->L2;k++){
     int salto=MAPK_codigo_de_salto(1<<(r->f0+k));
     MAPK_borra(r,otra,POS_TODAS(r));
     MAPK_F(r,0,0,src,src,POS_TODAS(r)); MAPK_F(r,2,salto,0,0,todas&~(1u<<k),0);      MAPK_F(r,1,0,otra,otra,todas&~(1u<<k),0);
     MAPK_F(r,0,0,src,src,POS_TODAS(r)); MAPK_F(r,6,salto,0,0,todas&~(1u<<k),1u<<k); MAPK_F(r,1,0,otra,otra,todas&~(1u<<k),1u<<k);
     { unsigned int t=src; src=otra; otra=t; }
   }
   return src;
}

/* Con cascadas simetricas (tools/simetrica/), un op2 u op3 que lee p + 2^b
   sobre todo el registro encadena: la fuente esta en el patron. Se parte en
   las dos mitades del bit b (la fuente de cada una esta en la otra), con la
   busqueda repetida antes de cada mitad. Vale igual en el simulador de 2004. */
#define MAPK_MITAD(r,b,v) (((1u<<(r)->L2)-1)&~(1u<<(b))),((unsigned)(v)<<(b))

/* col(p) |= [d en m](p + 2^b), en todo el registro: 4 instrucciones (2 antes) */
static void MAPK_srt_baja3(const MAPK_REG *r, unsigned int d, unsigned int m, int b, int salto, unsigned int col)
{
   int v;
   for(v=0;v<2;v++){ MAPK_F(r,0,0,d,m,POS_TODAS(r)); MAPK_F(r,3,salto,col,col,MAPK_MITAD(r,b,v)); }
}

/* un nivel de G/K de mas a menos significativo: col(p) = 1 donde col(p + 2^b)
   y Sn(p) = Cn(p) = 0. La segunda mitad lee la primera ya actualizada: el
   operador del acarreo es idempotente, asi que solapar tramos no cambia el
   resultado. 6 instrucciones (3 antes) */
static void MAPK_srt_nivel(const MAPK_REG *r, int b, int salto, unsigned int col, unsigned int SnCn)
{
   int v;
   for(v=0;v<2;v++){
     MAPK_F(r,0,0,col,col,POS_TODAS(r)); MAPK_F(r,2,salto,0,SnCn,MAPK_MITAD(r,b,v)); MAPK_F(r,1,0,col,col,MAPK_MITAD(r,b,v));
   }
}

/* S, C := el carry-save de S + C + Y, con la mayoria corrida dos posiciones y la paridad una (2v + Y).
   Primero las dos sin correr, en Cn y Sn (que entran en cero), con escrituras comunes; despues, ya sin
   uso S y C, se borran y reciben los dos corrimientos partidos. Las mismas cinco columnas que antes y
   24 instrucciones (28 corriendo cada termino por separado). El resultado queda en S y C, sin cambiar
   de nombre las columnas. */
static void MAPK_srt_csa(const MAPK_REG *r, unsigned int S, unsigned int C, unsigned int Y,
                         unsigned int Sn, unsigned int Cn, int u1, int u2)
{
   MAPK_F(r,0,0,S|C,S|C,POS_TODAS(r)); MAPK_F(r,1,0,Cn,Cn,POS_TODAS(r));        /* mayoria */
   MAPK_F(r,0,0,S|Y,S|Y,POS_TODAS(r)); MAPK_F(r,1,0,Cn,Cn,POS_TODAS(r));
   MAPK_F(r,0,0,C|Y,C|Y,POS_TODAS(r)); MAPK_F(r,1,0,Cn,Cn,POS_TODAS(r));
   MAPK_F(r,0,0,S,S|C|Y,POS_TODAS(r));     MAPK_F(r,1,0,Sn,Sn,POS_TODAS(r));    /* paridad */
   MAPK_F(r,0,0,C,S|C|Y,POS_TODAS(r));     MAPK_F(r,1,0,Sn,Sn,POS_TODAS(r));
   MAPK_F(r,0,0,Y,S|C|Y,POS_TODAS(r));     MAPK_F(r,1,0,Sn,Sn,POS_TODAS(r));
   MAPK_F(r,0,0,S|C|Y,S|C|Y,POS_TODAS(r)); MAPK_F(r,1,0,Sn,Sn,POS_TODAS(r));
   MAPK_F(r,0,0,0,0,POS_TODAS(r)); MAPK_F(r,1,0,0,S|C,POS_TODAS(r));
   MAPK_srt_baja3(r,Cn,Cn,1,u2,C);
   MAPK_srt_baja3(r,Sn,Sn,0,u1,S);
}

/* copia una columna en otra (todas las posiciones) */
static void MAPK_srt_copia(const MAPK_REG *r, unsigned int de, unsigned int a)
{
   if(de==a) return;
   MAPK_borra(r,a,POS_TODAS(r));
   MAPK_F(r,0,0,de,de,POS_TODAS(r)); MAPK_F(r,1,0,a,a,POS_TODAS(r));
}

/* x7 del formato de operacion, o NULL: lo pone MAP_S_division_n (src/l1/patch.py) */
MAP_FORMATO_DE_DATO *MAPK_div_x7 = NULL;

int MAPK_div_srt(MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                 MAP_FORMATO_DE_DATO *a, MAP_FORMATO_DE_DATO *b,
                 MAP_FORMATO_DE_DATO *s,
                 MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
                 MAP_FORMATO_DE_DATO *x3, MAP_FORMATO_DE_DATO *x4,
                 MAP_FORMATO_DE_DATO *x5)
{
   MAPK_REG r, o; int tam=b->tam, L, L2, k, j, m, fp, pasos, fsalto[MAPK_PASOS_MAX], fbit[MAPK_PASOS_MAX];
   unsigned int mA=MAPK_MASCARA(a), mS=MAPK_MASCARA(s), m1=MAPK_MASCARA(x1), m2=MAPK_MASCARA(x2);
   unsigned int m3=MAPK_MASCARA(x3), m4=MAPK_MASCARA(x4), m5=MAPK_MASCARA(x5), m7, todas, dto1, dtoR, dirR;
   unsigned int S, C, Sn, Cn, Y, DP, QP, QN;
   int u1, u2, cel1;                                   /* codigos de salto: 1 y 2 posiciones, 1 celda */
   int W=0;

   if(!MAPK_DIV_SRT) return 0;
   /* x7: auxiliar del carril impar que el formato de todas las operaciones
      reserva y la division de 2004 no usa. Sin el (formato solo de division), 2004. */
   if(MAPK_div_x7==NULL || MAPK_div_x7->dato_patron!=x2->dato_patron ||
      (MAPK_div_x7->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)!=(x2->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)) return 0;
   m7=MAPK_MASCARA(MAPK_div_x7);
   if((m2|mA|m7)!=(m2^mA^m7) || ((m1|mS|m3|m4|m5)!=(m1^mS^m3^m4^m5))) return 0;
   QP=m2; QN=m7; DP=mA;                                   /* el signo del cociente, arriba en x2 */
   /* el formato: el de la division corta (registro de doble longitud, a y b en el carril impar) */
   { int d=MAPK_divisor_corto_bits; MAPK_divisor_corto_bits=1;
     k=MAPK_division_corta_aplica(s,a,b,tam/2,spc_dir,&r,&W);
     MAPK_divisor_corto_bits=d; if(!k) return 0; }
   L2=r.L2; L=L2-1; todas=(1u<<L2)-1;
   for(k=0;k<L2;k++) if(MAPK_codigo_de_salto(1<<(r.f0+k))<0) return 0;
   if(MAPK_codigo_de_salto(1)<0) return 0;
   dto1=todas<<r.f0;
   if(!MAPK_aplica(dto1,0,&fp,&pasos,fsalto,fbit)) return 0;
   r.map=map; r.spc_dato=spc_dato;
   r.dir=((s->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)|spc_dir)&~((s->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)|spc_dato);
   o=MAPK_impar(&r);
   u1=MAPK_codigo_de_salto(1<<r.f0); u2=MAPK_codigo_de_salto(2<<r.f0); cel1=MAPK_codigo_de_salto(1);
   MAPK_pat(&r,todas,0,&dtoR,&dirR);
   m=2*tam-1;

   /* ---- 1. |a| (x1) y |b| (x4) en las posiciones 0 .. tam-1 del carril par ---- */
   MAPK_borra(&r,m1|mS|m3|m4|m5,POS_TODAS(&r));
   MAPK_borra(&o,m2|m7,POS_TODAS(&o));
   {
     unsigned int adto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO, adir=(a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)|spc_dir;
     unsigned int bdto=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO, bdir=(b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)|spc_dir;
     unsigned int baja=(1u<<L)-1, alta=1u<<L, c;
     /* a: la posicion par p lee la impar p+1 (una celda) */
     _F_MAP(map,0,0,mA,mA,adto|spc_dato,adir&~(adto|spc_dato));
     MAPK_F(&r,2,cel1,0,0,baja,0); MAPK_F(&r,1,0,m1,m1,baja,0);
     MAPK_F(&r,0,0,m1,m1,0,tam-1);  MAPK_F(&r,1,0,m3,m3,0,tam-1);
     MAPK_difunde_abajo(&r,m3,L,0);
     MAPK_niega_si(&r,L,0,m1,m3,m5,mS,m3,m4);                 /* sA queda en s, posicion 0 */
     MAPK_borra(&r,m3|m4|m5,POS_TODAS(&r));
     /* sA a x2 (impar, arriba): la impar de arriba lee ... se lleva por el carril par */
     MAPK_F(&r,0,0,mS,mS,0,0); MAPK_lleva(&r,0,todas); MAPK_F(&r,1,0,m3,m3,0,todas);
     MAPK_borra(&r,mS,POS_TODAS(&r));
     /* b: mitad alta, posiciones tam .. 2 tam - 1 */
     _F_MAP(map,0,0,mA,mA,bdto|spc_dato,bdir&~(bdto|spc_dato));
     MAPK_F(&r,2,cel1,0,0,baja,alta); MAPK_F(&r,1,0,m4,m4,baja,alta);
     MAPK_F(&r,0,0,m4,m4,0,todas);  MAPK_F(&r,1,0,mS,mS,0,todas);    /* sB en s, arriba */
     /* sQ = sA xor sB en m5 (posicion de arriba, carril par; m5 esta en cero) */
     MAPK_F(&r,0,0,mS,mS|m3,0,todas); MAPK_F(&r,1,0,m5,m5,0,todas);
     MAPK_F(&r,0,0,m3,mS|m3,0,todas); MAPK_F(&r,1,0,m5,m5,0,todas);
     /* sQ al carril impar, arriba (x2): la impar lee la par de abajo (una celda) */
     MAPK_F(&r,0,0,m5,m5,0,todas); MAPK_F(&o,6,cel1,0,0,0,todas); MAPK_F(&o,1,0,m2,m2,0,todas);
     MAPK_borra(&r,m3|m5,0,todas);
     /* |b| en la mitad alta: sB (en s, arriba) se difunde en la mitad alta */
     MAPK_difunde_abajo(&r,mS,L,alta);
     MAPK_niega_si(&r,L,alta,m4,mS,m5,m3,mS,m1);        /* m1 (|a|) solo abajo: arriba es auxiliar */
     MAPK_borra(&r,m1,(1u<<L)-1,alta);
     MAPK_borra(&r,m3|m5|mS,POS_TODAS(&r));
     /* baja tam posiciones */
     c=MAPK_desplaza(&r,m4,m3,-tam);
     if(c!=m4) MAPK_srt_copia(&r,c,m4);
     MAPK_borra(&r,m3,POS_TODAS(&r));
   }

   /* ---- 2. normalizar: XA = m1, XB = m4, O = m3, Z = m5, T = mS ---- */
   for(k=L-1;k>=0;k--){
     unsigned int abajo=tam-(1u<<k), lib=(1u<<k)-1, t; int jj;
     MAPK_borra(&r,m3|m5,POS_TODAS(&r));
     MAPK_F(&r,0,0,m4,m4,lib,abajo); MAPK_F(&r,1,0,m3,m3,lib,abajo);
     for(jj=0;jj<k;jj++){       /* O |= O[p + 2^jj] en arbol: los destinos tienen los jj+1 bits bajos en cero
                                   y la fuente queda fuera del patron (cascadas simetricas); la de abajo junta el rango */
       MAPK_F(&r,0,0,m3,m3,POS_TODAS(&r));
       MAPK_F(&r,2,MAPK_codigo_de_salto(1<<(r.f0+jj)),0,0,lib&~((2u<<jj)-1),abajo);
       MAPK_F(&r,1,0,m3,m3,lib&~((2u<<jj)-1),abajo);
     }
     MAPK_F(&r,0,0,0,m3,0,abajo); MAPK_lleva(&r,abajo,0); MAPK_F(&r,1,0,m5,m5,0,0);
     MAPK_srt_difunde(&r,m5);
     /* XB y XA suben 2^k donde Z */
     t=MAPK_desplaza(&r,m4,mS,1<<k);                        /* t = mS */
     MAPK_F(&r,0,0,m5|t,m5|t,POS_TODAS(&r)); MAPK_F(&r,1,0,m4,m4,POS_TODAS(&r));
     MAPK_F(&r,0,0,m5,m5|t,POS_TODAS(&r));   MAPK_F(&r,1,0,0,m4,POS_TODAS(&r));
     t=MAPK_desplaza(&r,m1,mS,1<<k);
     MAPK_F(&r,0,0,m5|t,m5|t,POS_TODAS(&r)); MAPK_F(&r,1,0,m1,m1,POS_TODAS(&r));
     MAPK_F(&r,0,0,m5,m5|t,POS_TODAS(&r));   MAPK_F(&r,1,0,0,m1,POS_TODAS(&r));
   }
   MAPK_borra(&r,m3|m5|mS,POS_TODAS(&r));
   MAPK_vuelca(&r,"D normalizado",m4,0,24);
   MAPK_vuelca(&r,"A' normalizado",m1,0,24);

   /* ---- 3. formato del nucleo: x' (posicion 2 tam - i) en S = x1, d corrido (tam + 2 - i) en DP,
          que va al carril impar (columna de a y b, ya leidos) ---- */
   S=m1; C=mS; Sn=m3; Cn=m4; Y=m5;
   {
     unsigned int c=MAPK_srt_vuelta(&r,m1,m3);                 /* A' dado vuelta: 2 tam - 1 - i */
     c=MAPK_desplaza(&r,c,(c==m1)?m3:m1,1);                  /* +1 */
     if(c!=S) MAPK_srt_copia(&r,c,S);
     c=MAPK_srt_vuelta(&r,m4,m5);                             /* D dado vuelta */
     c=MAPK_desplaza(&r,c,(c==m4)?m5:m4,-(tam-3));
     MAPK_borra(&o,DP,POS_TODAS(&o));
     MAPK_F(&r,0,0,c,c,POS_TODAS(&r)); MAPK_F(&o,6,cel1,0,0,POS_TODAS(&o)); MAPK_F(&o,1,0,DP,DP,POS_TODAS(&o));
     MAPK_borra(&r,C|Sn|Cn|Y,POS_TODAS(&r));
   }

   /* ---- 4. m pasos ---- */
#define P(c)   0,(unsigned)(c)
#define TODO   POS_TODAS(&r)
#define EST4   3,0
   for(j=1;j<=m;j++){
     unsigned int qpos=(unsigned)(m-j);
     MAPK_F(&r,0,0,0,0,TODO); MAPK_F(&r,1,0,0,Sn|Cn|Y,TODO);
     /* estimacion (posiciones 0..3): Y = propaga, Sn(1) = acarreo; POS en Sn(0), NEG en Cn(0) */
     MAPK_F(&r,0,0,S,S|C,EST4); MAPK_F(&r,1,0,Y,Y,EST4);
     MAPK_F(&r,0,0,C,S|C,EST4); MAPK_F(&r,1,0,Y,Y,EST4);
     MAPK_F(&r,0,0,S|C,S|C,P(1)); MAPK_F(&r,1,0,Sn,Sn,P(1));
     MAPK_F(&r,0,0,S|C,S|C,P(2)); MAPK_F(&r,2,u1,Y,Y,P(1)); MAPK_F(&r,1,0,Sn,Sn,P(1));
     MAPK_F(&r,0,0,S|C,S|C,P(3)); MAPK_F(&r,2,u1,Y,Y,P(2)); MAPK_F(&r,2,u1,Y,Y,P(1)); MAPK_F(&r,1,0,Sn,Sn,P(1));
     MAPK_F(&r,0,0,0,Sn,P(1));  MAPK_F(&r,2,u1,Y,Y,P(0)); MAPK_F(&r,1,0,Cn,Cn,P(0));
     MAPK_F(&r,0,0,Sn,Sn,P(1)); MAPK_F(&r,2,u1,0,Y,P(0)); MAPK_F(&r,1,0,Cn,Cn,P(0));
     MAPK_F(&r,0,0,0,Cn,P(0)); MAPK_F(&r,1,0,Sn,Sn,P(0));
     MAPK_F(&r,0,0,Y,Y,P(3)); MAPK_F(&r,2,u1,Y,Y,P(2)); MAPK_F(&r,2,u1,Y,Y,P(1)); MAPK_F(&r,2,u1,Y,Y,P(0)); MAPK_F(&r,1,0,0,Sn|Cn,P(0));
     /* q = 1: Sn difundido (sin el acarreo de la posicion 1); el digito a QP; Y = ~DP
        (DP en el carril impar: la par lee la impar de arriba, una celda) */
     MAPK_F(&r,0,0,0,0,P(1)); MAPK_F(&r,1,0,0,Sn,P(1));
     MAPK_srt_difunde(&r,Sn);
     MAPK_F(&r,0,0,Sn,Sn,P(qpos)); MAPK_F(&o,6,cel1,0,0,P(qpos)); MAPK_F(&o,1,0,QP,QP,P(qpos));
     MAPK_F(&r,0,0,0,0,TODO); MAPK_F(&r,1,0,0,Y,TODO);
     MAPK_F(&o,0,0,0,DP,TODO); MAPK_F(&r,2,cel1,Sn,Sn,TODO); MAPK_F(&r,1,0,Y,Y,TODO);
     /* q = -1: Cn difundido; el digito a QN; Y |= DP */
     MAPK_srt_difunde(&r,Cn);
     MAPK_F(&r,0,0,Cn,Cn,P(qpos)); MAPK_F(&o,6,cel1,0,0,P(qpos)); MAPK_F(&o,1,0,QN,QN,P(qpos));
     MAPK_F(&o,0,0,DP,DP,TODO); MAPK_F(&r,2,cel1,Cn,Cn,TODO); MAPK_F(&r,1,0,Y,Y,TODO);
     MAPK_F(&r,0,0,0,0,TODO); MAPK_F(&r,1,0,0,Sn|Cn,TODO);
     /* carry-save: mayoria dos posiciones abajo, paridad una; queda en S y C */
     MAPK_srt_csa(&r,S,C,Y,Sn,Cn,u1,u2);
     /* las dos ultimas posiciones leyeron fuera del registro: Y(ultima) = (q == 1) */
     MAPK_F(&r,0,0,0,0,1,todas-1); MAPK_F(&r,1,0,0,C,1,todas-1); MAPK_F(&r,1,0,0,S,P(todas));
     MAPK_F(&r,0,0,Y,Y,P(todas)); MAPK_F(&r,1,0,S|C,S|C,P(todas));
   }

   /* ---- 5. signo del resto en Y(0); G/K en Sn/Cn (de mas a menos significativo) ---- */
   MAPK_F(&r,0,0,0,0,TODO); MAPK_F(&r,1,0,0,Sn|Cn|Y,TODO);
   MAPK_F(&r,0,0,S|C,S|C,TODO); MAPK_F(&r,1,0,Sn,Sn,TODO);
   MAPK_F(&r,0,0,0,S|C,TODO);   MAPK_F(&r,1,0,Cn,Cn,TODO);
   MAPK_F(&r,0,0,S,S|C,P(todas)); MAPK_F(&r,1,0,Cn,Cn,P(todas));
   MAPK_F(&r,0,0,C,S|C,P(todas)); MAPK_F(&r,1,0,Cn,Cn,P(todas));
   for(k=0;k<L2;k++){
     int sk=MAPK_codigo_de_salto(1<<(r.f0+k));
     MAPK_srt_nivel(&r,k,sk,Sn,Sn|Cn);
     if(k==L2-1) break;
     MAPK_srt_nivel(&r,k,sk,Cn,Sn|Cn);
   }
   MAPK_F(&r,0,0,0,Sn,P(1));  MAPK_F(&r,2,u1,S,S|C,P(0));   MAPK_F(&r,1,0,Y,Y,P(0));
   MAPK_F(&r,0,0,0,Sn,P(1));  MAPK_F(&r,2,u1,C,S|C,P(0));   MAPK_F(&r,1,0,Y,Y,P(0));
   MAPK_F(&r,0,0,Sn,Sn,P(1)); MAPK_F(&r,2,u1,S|C,S|C,P(0)); MAPK_F(&r,1,0,Y,Y,P(0));
   MAPK_F(&r,0,0,Sn,Sn,P(1)); MAPK_F(&r,2,u1,0,S|C,P(0));   MAPK_F(&r,1,0,Y,Y,P(0));

   /* ---- 6. Q = QP - QN - corr, el signo, a s (de menos a mas significativo) ---- */
   {
     unsigned int R1=Sn, G=Cn, K=S, Qa=C, Qb=Y, R2;
     /* corr (Y, posicion 0) espera en el carril impar (DP ya no hace falta) */
     MAPK_borra(&o,DP,TODO);
     MAPK_F(&r,0,0,Y,Y,P(0)); MAPK_F(&o,6,cel1,0,0,P(0)); MAPK_F(&o,1,0,DP,DP,P(0));
     /* QP y QN del carril impar al par: la par lee la impar de arriba (una celda) */
     MAPK_borra(&r,Qa|Qb,TODO);
     MAPK_F(&o,0,0,QP,QP,TODO); MAPK_F(&r,2,cel1,0,0,TODO); MAPK_F(&r,1,0,Qa,Qa,TODO);
     MAPK_F(&r,0,0,0,0,P(todas)); MAPK_F(&r,1,0,0,Qa,P(todas));       /* arriba de QP esta el signo */
     MAPK_F(&o,0,0,QN,QN,TODO); MAPK_F(&r,2,cel1,0,0,TODO); MAPK_F(&r,1,0,Qb,Qb,TODO);
     MAPK_prefijos(map,dto1,dtoR,dirR,fp,pasos,fsalto,fbit,Qa,Qb,R1,G,K,1);   /* R1 = QP - QN */
     /* corr a Qb y a todo el registro; R2 = R1 + (corr ? -1 : 0) */
     MAPK_borra(&r,Qb,TODO);
     MAPK_F(&o,0,0,DP,DP,P(0)); MAPK_F(&r,2,cel1,0,0,P(0)); MAPK_F(&r,1,0,Qb,Qb,P(0));
     MAPK_srt_difunde(&r,Qb);
     R2=Qa;
     MAPK_prefijos(map,dto1,dtoR,dirR,fp,pasos,fsalto,fbit,R1,Qb,R2,G,K,0);
     MAPK_F(&r,0,0,0,0,P(0)); MAPK_F(&r,1,0,0,R2,P(0));     /* bit 0 sin acarreo de afuera */
     MAPK_F(&r,0,0,R1,R1|Qb,P(0)); MAPK_F(&r,1,0,R2,R2,P(0));
     MAPK_F(&r,0,0,Qb,R1|Qb,P(0)); MAPK_F(&r,1,0,R2,R2,P(0));
     /* el signo: sQ (x2, impar, arriba) al par, arriba; difundido hacia abajo */
     MAPK_borra(&r,Qb|K,TODO);
     MAPK_F(&o,0,0,m2,m2,P(todas)); MAPK_F(&r,2,cel1,0,0,P(todas)); MAPK_F(&r,1,0,Qb,Qb,P(todas));
     MAPK_difunde_abajo(&r,Qb,L2,0);
     MAPK_niega_si(&r,L2,0,R2,Qb,R1,K,Qb,G);
     /* a s; los auxiliares del carril impar quedan en cero */
     MAPK_srt_copia(&r,R2,mS);
     MAPK_borra(&o,m2|mA|m7,TODO);
   }
#undef P
#undef TODO
#undef EST4
   return 1;
}
