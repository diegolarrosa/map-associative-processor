/*
 * src/l1/mapk_raiz_srt.c — CARRIL EVOLUTIVO
 *
 * La raiz cuadrada de punto fijo de la libreria con el nucleo SRT de base 2 y
 * el resto en carry-save (tools/division/srt_raiz.cpp, EXP-DIVISION-SRT.md §6).
 * Contrato de MAPOLUES_raiz_cuadrada: s = floor(sqrt(A 2^tam)), A >= 0 de tam
 * bits (la mitad alta del carril par, columna de a), s de doble longitud.
 * Se llama desde MAP_S_raiz_cuadrada_n (src/l1/patch.py); si no se aplica,
 * sigue la de 2004 (con las sumas de prefijos). Requiere mapk_division.c y
 * mapk_div_srt.c antes en el mismo build.
 *
 * PERFIL prefijos+csa+srt+raiz (MAPK_RAIZ_SRT = 1). Solo usa los auxiliares que
 * el formato de operacion reserva (PERFILES.md, regla 6):
 *   carril par:   x1, s, x3, x4, x5 -> S, C, Sn, Cn, Y (el resto, como la division)
 *   carril impar: x6 -> RS (la raiz parcial), x7 -> RM (RS - 2^-j), x2 -> ZR
 *                 (las banderas de la normalizacion y la del cero)
 * El nucleo es el del prototipo con la mitad baja en el carril par y la alta en
 * el impar, en las mismas posiciones: la par lee RS y RM de la impar de arriba
 * (una celda), y la impar lee POS y NEG de la par de abajo.
 *
 * Pasos:
 *   1. A a las posiciones 0 .. tam-1 de x1.
 *   2. Normalizar de a dos bits: para k = L-2 .. 0, si los 2^(k+1) bits altos son
 *      cero, A sube 2^(k+1) y la bandera k queda en ZR, posicion 2^k. Queda
 *      x = A'/2^tam en [1/4, 1) y A' = A 4^z; si A = 0, la bandera del cero en ZR(0).
 *   3. v0 = (x - 1)/2 en el formato del nucleo (de mas a menos significativo,
 *      la posicion c pesa 2^(1-c)); RS = 1, RM = 0.
 *   4. tam pasos SRT: R = floor(sqrt(x) 2^tam) en RS.
 *   5. Si el resto es negativo, R = RM.
 *   6. R al carril par, dado vuelta; s = R / 2^z (las banderas de ZR, de a una);
 *      s = 0 si A = 0.
 *
 * No cubre A < 0 (la de 2004 tampoco da la raiz). Pide tam >= 8.
 */

#ifndef MAPK_RAIZ_SRT
 #define MAPK_RAIZ_SRT 0     /* 1 en el perfil prefijos+csa+srt+raiz (src/l1/perfil.sh) */
#endif

/* el formato de datos de x esta en las celdas del registro de s, en el carril dado */
static int MAPK_rsrt_lugar(MAP_FORMATO_DE_DATO *x, MAP_FORMATO_DE_DATO *s, unsigned int carril)
{
   unsigned int dto=s->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   unsigned int rdir=(s->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)&~dto;
   return (x->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)==dto &&
          ((x->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)&~dto)==(rdir|carril);
}

int MAPK_raiz_srt(MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                  MAP_FORMATO_DE_DATO *a, MAP_FORMATO_DE_DATO *s,
                  MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
                  MAP_FORMATO_DE_DATO *x3, MAP_FORMATO_DE_DATO *x4,
                  MAP_FORMATO_DE_DATO *x5, MAP_FORMATO_DE_DATO *x6,
                  MAP_FORMATO_DE_DATO *x7)
{
   MAPK_REG r, o; int tam=a->tam, L, L2, k, j, f0;
   unsigned int dto1, rdir, carril, todas, c, R, otra, t;
   unsigned int ma=MAPK_MASCARA(a), mS=MAPK_MASCARA(s), m1=MAPK_MASCARA(x1), m2=MAPK_MASCARA(x2);
   unsigned int m3=MAPK_MASCARA(x3), m4=MAPK_MASCARA(x4), m5=MAPK_MASCARA(x5);
   unsigned int m6=MAPK_MASCARA(x6), m7=MAPK_MASCARA(x7);
   unsigned int S, C, Sn, Cn, Y, RS=m6, RM=m7, ZR=m2;
   int u1, u2, cel1, sal[32];

   if(!MAPK_RAIZ_SRT) return 0;
   dto1=s->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   if(!dto1) return 0;
   for(f0=0;!(dto1&(1u<<f0));f0++);
   for(L2=0;dto1&(1u<<(f0+L2));L2++);
   if((dto1>>f0)!=(1u<<L2)-1 || (1<<L2)!=2*tam || tam<8 || f0<1 || L2>31) return 0;
   L=L2-1; todas=(1u<<L2)-1;
   rdir=(s->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)&~dto1; carril=1u<<(f0-1);
   if(rdir&carril) return 0;
   /* x1..x5 en el carril par del registro; x2, x6, x7 en el impar; a en la mitad alta del par */
   if(!MAPK_rsrt_lugar(x1,s,0) || !MAPK_rsrt_lugar(x3,s,0) || !MAPK_rsrt_lugar(x4,s,0) ||
      !MAPK_rsrt_lugar(x5,s,0) || !MAPK_rsrt_lugar(x2,s,carril) || !MAPK_rsrt_lugar(x6,s,carril) ||
      !MAPK_rsrt_lugar(x7,s,carril)) return 0;
   if((a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)!=(((1u<<L)-1)<<f0) ||
      ((a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)&~(((1u<<L)-1)<<f0))!=(rdir|(1u<<(f0+L)))) return 0;
   if((m1|mS|m3|m4|m5|ma)!=(m1^mS^m3^m4^m5^ma) || (m2|m6|m7)!=(m2^m6^m7)) return 0;
   for(k=0;k<L2;k++) if((sal[k]=MAPK_codigo_de_salto(1<<(f0+k)))<0) return 0;
   if((cel1=MAPK_codigo_de_salto(1))<0) return 0;
   u1=sal[0]; u2=sal[1];
   r.map=map; r.spc_dato=spc_dato; r.f0=f0; r.L2=L2; r.dto=0;
   r.dir=((s->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)|spc_dir)&~(dto1|spc_dato);
   o=MAPK_impar(&r);

#define P(c)   0,(unsigned)(c)
#define TODO   POS_TODAS(&r)
#define EST4   3,0
   /* ---- 1. A a x1, posiciones 0 .. tam-1: la posicion p lee la p + tam ---- */
   MAPK_borra(&r,m1|mS|m3|m4|m5,TODO);
   MAPK_borra(&o,m2|m6|m7,TODO);
   MAPK_F(&r,0,0,ma,ma,tam-1,tam); MAPK_F(&r,2,sal[L],0,0,tam-1,0); MAPK_F(&r,1,0,m1,m1,tam-1,0);

   /* ---- 2. normalizar de a dos bits: A = m1, O = m3, Z = m5, T = mS ---- */
   for(k=L-2;k>=0;k--){
     unsigned int w=2u<<k, abajo=tam-w, lib=w-1; int jj;
     MAPK_borra(&r,m3|m5,TODO);
     MAPK_F(&r,0,0,m1,m1,lib,abajo); MAPK_F(&r,1,0,m3,m3,lib,abajo);
     for(jj=0;jj<=k;jj++){      /* O |= O[p + 2^jj] en arbol (los destinos con los jj+1 bits bajos en cero) */
       unsigned int d=lib&~((2u<<jj)-1);
       MAPK_F(&r,0,0,m3,m3,TODO); MAPK_F(&r,2,sal[jj],0,0,d,abajo); MAPK_F(&r,1,0,m3,m3,d,abajo);
     }
     MAPK_F(&r,0,0,0,m3,0,abajo); MAPK_lleva(&r,abajo,0); MAPK_F(&r,1,0,m5,m5,0,0);
     MAPK_srt_difunde(&r,m5);
     /* la bandera k a ZR, posicion 2^k: la impar lee la par de abajo */
     MAPK_F(&r,0,0,m5,m5,P(1u<<k)); MAPK_F(&o,6,cel1,0,0,P(1u<<k)); MAPK_F(&o,1,0,ZR,ZR,P(1u<<k));
     t=MAPK_desplaza(&r,m1,mS,(int)w);
     MAPK_F(&r,0,0,m5|t,m5|t,TODO); MAPK_F(&r,1,0,m1,m1,TODO);
     MAPK_F(&r,0,0,m5,m5|t,TODO);   MAPK_F(&r,1,0,0,m1,TODO);
   }
   /* A = 0: los dos bits de arriba en cero despues de normalizar; la bandera a ZR(0) */
   MAPK_borra(&r,m3|m5,TODO);
   MAPK_F(&r,0,0,m1,m1,1,tam-2); MAPK_F(&r,1,0,m3,m3,1,tam-2);
   MAPK_F(&r,0,0,m3,m3,TODO); MAPK_F(&r,2,u1,0,0,P(tam-2)); MAPK_F(&r,1,0,m3,m3,P(tam-2));
   MAPK_F(&r,0,0,0,m3,P(tam-2)); MAPK_lleva(&r,tam-2,0); MAPK_F(&r,1,0,m5,m5,P(0));
   MAPK_F(&r,0,0,m5,m5,P(0)); MAPK_F(&o,6,cel1,0,0,P(0)); MAPK_F(&o,1,0,ZR,ZR,P(0));

   /* ---- 3. v0 = (x - 1)/2: x' dado vuelta en tam + 2 - i, y unos en 0, 1 y 2; RS = 1 ---- */
   c=MAPK_srt_vuelta(&r,m1,m3);
   c=MAPK_desplaza(&r,c,(c==m1)?m3:m1,-(tam-3));
   if(c!=m1) MAPK_srt_copia(&r,c,m1);
   S=m1; C=mS; Sn=m3; Cn=m4; Y=m5;
   MAPK_borra(&r,C|Sn|Cn|Y,TODO);
   MAPK_F(&r,0,0,0,0,TODO); MAPK_F(&r,1,0,S,S,1,0); MAPK_F(&r,1,0,S,S,P(2));
   MAPK_F(&o,0,0,0,0,P(2)); MAPK_F(&o,1,0,RS,RS,P(2));

   /* ---- 4. tam pasos ---- */
   for(j=0;j<tam;j++){
     unsigned int p3=(unsigned)j+3, p4=(unsigned)j+4;
     MAPK_F(&r,0,0,0,0,TODO); MAPK_F(&r,1,0,0,Sn|Cn|Y,TODO);
     /* estimacion (como la division): POS en Sn(0), NEG en Cn(0) */
     MAPK_F(&r,0,0,S,S|C,EST4); MAPK_F(&r,1,0,Y,Y,EST4);
     MAPK_F(&r,0,0,C,S|C,EST4); MAPK_F(&r,1,0,Y,Y,EST4);
     MAPK_F(&r,0,0,S|C,S|C,P(1)); MAPK_F(&r,1,0,Sn,Sn,P(1));
     MAPK_F(&r,0,0,S|C,S|C,P(2)); MAPK_F(&r,2,u1,Y,Y,P(1)); MAPK_F(&r,1,0,Sn,Sn,P(1));
     MAPK_F(&r,0,0,S|C,S|C,P(3)); MAPK_F(&r,2,u1,Y,Y,P(2)); MAPK_F(&r,2,u1,Y,Y,P(1)); MAPK_F(&r,1,0,Sn,Sn,P(1));
     MAPK_F(&r,0,0,0,Sn,P(1));  MAPK_F(&r,2,u1,Y,Y,P(0)); MAPK_F(&r,1,0,Cn,Cn,P(0));
     MAPK_F(&r,0,0,Sn,Sn,P(1)); MAPK_F(&r,2,u1,0,Y,P(0)); MAPK_F(&r,1,0,Cn,Cn,P(0));
     MAPK_F(&r,0,0,0,Cn,P(0)); MAPK_F(&r,1,0,Sn,Sn,P(0));
     MAPK_F(&r,0,0,Y,Y,P(3)); MAPK_F(&r,2,u1,Y,Y,P(2)); MAPK_F(&r,2,u1,Y,Y,P(1)); MAPK_F(&r,2,u1,Y,Y,P(0)); MAPK_F(&r,1,0,0,Sn|Cn,P(0));
     MAPK_F(&r,0,0,0,0,P(1)); MAPK_F(&r,1,0,0,Sn,P(1));
     MAPK_srt_difunde(&r,Sn);                                       /* POS en todo el registro */
     MAPK_srt_difunde(&r,Cn);                                       /* NEG */
     /* sumando: s = 1: ~(RS | 2^-(j+2)); s = -1: RM | 2^-(j+1) | 2^-(j+2) */
     MAPK_F(&r,0,0,0,0,TODO); MAPK_F(&r,1,0,0,Y,TODO);
     MAPK_F(&o,0,0,0,RS,TODO); MAPK_F(&r,2,cel1,Sn,Sn,TODO); MAPK_F(&r,1,0,Y,Y,TODO);
     MAPK_F(&r,0,0,Sn,Sn,P(p4)); MAPK_F(&r,1,0,0,Y,P(p4));
     MAPK_F(&o,0,0,RM,RM,TODO); MAPK_F(&r,2,cel1,Cn,Cn,TODO); MAPK_F(&r,1,0,Y,Y,TODO);
     MAPK_F(&r,0,0,Cn,Cn,P(p3)); MAPK_F(&r,1,0,Y,Y,P(p3));
     MAPK_F(&r,0,0,Cn,Cn,P(p4)); MAPK_F(&r,1,0,Y,Y,P(p4));
     /* conversion al vuelo (carril impar; el bit 2^-(j+1) en la posicion j + 3):
        la impar lee POS o NEG de la par de abajo */
     MAPK_F(&r,0,0,Sn,Sn,TODO);  MAPK_F(&o,6,cel1,RS,RS,TODO); MAPK_F(&o,1,0,RM,RM,TODO);   /* s = 1: RM = RS */
     MAPK_F(&r,0,0,Sn,Sn,TODO);  MAPK_F(&o,6,cel1,0,RS,TODO);  MAPK_F(&o,1,0,0,RM,TODO);
     MAPK_F(&r,0,0,Sn,Sn,P(p3)); MAPK_F(&o,6,cel1,0,0,P(p3));  MAPK_F(&o,1,0,RS,RS,P(p3)); /* RS |= b */
     MAPK_F(&r,0,0,0,Sn|Cn,P(p3)); MAPK_F(&o,6,cel1,0,0,P(p3)); MAPK_F(&o,1,0,RM,RM,P(p3)); /* s = 0: RM |= b */
     MAPK_F(&r,0,0,Cn,Cn,TODO);  MAPK_F(&o,6,cel1,RM,RM,TODO); MAPK_F(&o,1,0,RS,RS,TODO);   /* s = -1: RS = RM | b */
     MAPK_F(&r,0,0,Cn,Cn,TODO);  MAPK_F(&o,6,cel1,0,RM,TODO);  MAPK_F(&o,1,0,0,RS,TODO);
     MAPK_F(&r,0,0,Cn,Cn,P(p3)); MAPK_F(&o,6,cel1,0,0,P(p3));  MAPK_F(&o,1,0,RS,RS,P(p3));
     MAPK_F(&r,0,0,0,0,TODO); MAPK_F(&r,1,0,0,Sn|Cn,TODO);
     /* carry-save: mayoria dos posiciones abajo, paridad una; queda en S y C */
     MAPK_srt_csa(&r,S,C,Y,Sn,Cn,u1,u2);
     /* las dos ultimas posiciones leyeron fuera del registro: Y(ultima) = (s == 1) */
     MAPK_F(&r,0,0,0,0,1,todas-1); MAPK_F(&r,1,0,0,C,1,todas-1); MAPK_F(&r,1,0,0,S,P(todas));
     MAPK_F(&r,0,0,Y,Y,P(todas)); MAPK_F(&r,1,0,S|C,S|C,P(todas));
   }

   /* ---- 5. signo del resto en Y(0) (como la division); si es negativo, RS = RM ---- */
   MAPK_F(&r,0,0,0,0,TODO); MAPK_F(&r,1,0,0,Sn|Cn|Y,TODO);
   MAPK_F(&r,0,0,S|C,S|C,TODO); MAPK_F(&r,1,0,Sn,Sn,TODO);
   MAPK_F(&r,0,0,0,S|C,TODO);   MAPK_F(&r,1,0,Cn,Cn,TODO);
   MAPK_F(&r,0,0,S,S|C,P(todas)); MAPK_F(&r,1,0,Cn,Cn,P(todas));
   MAPK_F(&r,0,0,C,S|C,P(todas)); MAPK_F(&r,1,0,Cn,Cn,P(todas));
   for(k=0;k<L2;k++){
     MAPK_srt_nivel(&r,k,sal[k],Sn,Sn|Cn);
     if(k==L2-1) break;
     MAPK_srt_nivel(&r,k,sal[k],Cn,Sn|Cn);
   }
   MAPK_F(&r,0,0,0,Sn,P(1));  MAPK_F(&r,2,u1,S,S|C,P(0));   MAPK_F(&r,1,0,Y,Y,P(0));
   MAPK_F(&r,0,0,0,Sn,P(1));  MAPK_F(&r,2,u1,C,S|C,P(0));   MAPK_F(&r,1,0,Y,Y,P(0));
   MAPK_F(&r,0,0,Sn,Sn,P(1)); MAPK_F(&r,2,u1,S|C,S|C,P(0)); MAPK_F(&r,1,0,Y,Y,P(0));
   MAPK_F(&r,0,0,Sn,Sn,P(1)); MAPK_F(&r,2,u1,0,S|C,P(0));   MAPK_F(&r,1,0,Y,Y,P(0));
   MAPK_srt_difunde(&r,Y);
   MAPK_F(&r,0,0,Y,Y,TODO); MAPK_F(&o,6,cel1,RM,RM,TODO); MAPK_F(&o,1,0,RS,RS,TODO);
   MAPK_F(&r,0,0,Y,Y,TODO); MAPK_F(&o,6,cel1,0,RM,TODO);  MAPK_F(&o,1,0,0,RS,TODO);

   /* ---- 6. R (RS: el bit i en tam + 2 - i) al carril par, dado vuelta: el bit i en i ---- */
   MAPK_borra(&r,m1|mS|m3|m4|m5,TODO);
   MAPK_F(&o,0,0,RS,RS,TODO); MAPK_F(&r,2,cel1,0,0,TODO); MAPK_F(&r,1,0,m1,m1,TODO);
   c=MAPK_srt_vuelta(&r,m1,m3);
   c=MAPK_desplaza(&r,c,(c==m1)?m3:m1,-(tam-3));
   R=c; otra=(c==m1)?m3:m1;
   MAPK_borra(&r,R,tam-1,tam);                                      /* la parte entera, afuera */
   /* s = R / 2^z: la bandera k (ZR, posicion 2^k) a la posicion 0 del par, difundida */
   for(k=0;k<=L-2;k++){
     MAPK_borra(&r,m5,TODO);
     MAPK_F(&o,0,0,ZR,ZR,TODO); MAPK_F(&r,2,cel1,0,0,TODO);
     MAPK_F(&r,2,sal[k],0,0,P(0)); MAPK_F(&r,1,0,m5,m5,P(0));
     MAPK_srt_difunde(&r,m5);
     t=MAPK_desplaza(&r,R,otra,-(1<<k));
     MAPK_F(&r,0,0,m5|t,m5|t,TODO); MAPK_F(&r,1,0,R,R,TODO);
     MAPK_F(&r,0,0,m5,m5|t,TODO);   MAPK_F(&r,1,0,0,R,TODO);
   }
   /* A = 0: s = 0 */
   MAPK_borra(&r,m5,TODO);
   MAPK_F(&o,0,0,ZR,ZR,P(0)); MAPK_F(&r,2,cel1,0,0,P(0)); MAPK_F(&r,1,0,m5,m5,P(0));
   MAPK_srt_difunde(&r,m5);
   MAPK_F(&r,0,0,m5,m5,TODO); MAPK_F(&r,1,0,0,R,TODO);
   /* a s; los auxiliares del carril impar quedan en cero */
   MAPK_srt_copia(&r,R,mS);
   MAPK_borra(&o,m2|m6|m7,TODO);
#undef P
#undef TODO
#undef EST4
   return 1;
}
