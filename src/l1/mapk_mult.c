/*
 * src/l1/mapk_mult.c — CARRIL EVOLUTIVO
 *
 * El lazo de MAPOLUES_multiplicacion_c2 (archive/MAP/Ap/mapfap.c) con
 * acumulacion en carry-save: un sumador 3:2 por bit del multiplicador y una
 * sola suma con propagacion al final (MAPK_prefijos, mapk_suma.c), en lugar de
 * la suma segmentada de 4 bits por bit y una suma completa cada 4 bits. El
 * nucleo es el de tools/multiplicacion/csa_mult.cpp
 * (docs/history/es/EXP-MULTIPLICACION-CARRY-SAVE.md), adaptado al formato de la
 * libreria.
 *
 * Lo que la rutina de 2004 deja hecho antes del lazo, y se conserva: los dos
 * operandos en positivo en x1 (mitad baja: multiplicador; mitad alta:
 * multiplicando), los auxiliares borrados, y el multiplicador copiado en la
 * mitad baja de s. Lo que hace despues (el signo del producto) tambien queda.
 * src/l1/patch.py envuelve el lazo de 2004 en  if(!MAPK_mult_csa(...)){ ... }.
 *
 * Columnas, en las celdas de s (doble longitud):
 *   x1 (m4)        multiplicando, mitad alta, fijo
 *   s (m3), x3 (m6) suma parcial y registro de desplazamiento, alternadas
 *   x4 (m7), x5 (m8) acarreos guardados, alternados (solo mitad alta)
 *   x6 (m9)        el bit del multiplicador, difundido a la mitad alta
 * x4, x5 y x6 son de longitud simple y estan en la mitad alta: las busquedas
 * que las leen van con el patron de la mitad alta, y la mitad baja se desplaza
 * aparte.
 *
 * Paso (bit j del multiplicador en la celda 0 de S):
 *   borra Sn (doble), M y Tc (alta)                                     3
 *   q = 0 en la alta; q(0) = S(0); M(n) = q(0), salto de n bits          3
 *     (si la escalera no tiene ese salto: h saltos menores, h - 1 op6 de
 *     mascara vacia por celdas de la mitad baja, que solo mueven q: + h - 1)
 *   difusion de M en la alta, un op7 por nivel                           L
 *   Tc = mayoria(S, C, A.M) en la alta                                   6
 *   Sn = paridad(S, C, A.M) en la alta, sin desplazar                    8
 *   Sn = (S baja, Sn alta) desplazado un bit, en dos mitades (pares e
 *   impares) para que ninguna lea de una celda que ella misma cambia (con
 *   cascadas simetricas el op3 encadenaria): la paridad pasa a S alta (4),
 *   borra Sn alta, q = S en la baja, op3 en las pares, q = S en las pares,
 *   op3 en las impares, borra la celda de arriba                       11
 *   => 31 + L por bit (26 + L antes, con el op3 sobre la palabra doble, que
 *   solo valia porque en el simulador de 2004 el op3 no encadena)
 * Al final: q = 0 en la mitad baja (3), s alta + x4 alta con MAPK_prefijos
 * (resultado en x3) y copia a s (4).
 *
 * Solo instrucciones de la celda de 2002; ninguna lee una celda que ella misma
 * escribe (los op7 y op6 leen celdas no seleccionadas; cada op3 lee la otra
 * mitad). Si la
 * escalera no tiene los saltos 2^(f0+k) para k = 0 .. L-1, la siembra pide mas
 * de MAPK_SIEMBRA_MAX saltos, o la suma final no
 * aplica (ancho menor que 2^MAPK_L_MINIMO), devuelve 0 y corre el lazo de
 * 2004: mismo resultado, costo de antes.
 *
 * Es el perfil prefijos+csa (src/l1/perfil.sh, docs/history/es/PERFILES.md);
 * en el perfil prefijos esta apagado (MAPK_MULT_CSA = 0):
 *   PERFIL=prefijos+csa bash src/l1/build.sh prog.cpp /tmp/prog
 */

#ifndef MAPK_SIEMBRA_MAX
 #define MAPK_SIEMBRA_MAX 4   /* saltos de la siembra si a la escalera le falta el de n bits */
#endif
#ifndef MAPK_MULT_CSA
 #define MAPK_MULT_CSA 0      /* 1 en el perfil prefijos+csa (src/l1/perfil.sh) */
#endif

int MAPK_mult_csa(MAP *map, unsigned int spc_dato,
                  unsigned int dto1,    //patron de un operando (longitud simple)
                  unsigned int dto3,    //patron de s (longitud doble)
                  unsigned int dto7,    //patron de x4 (longitud simple, mitad alta)
                  unsigned int dir,     //direccion de s (dir4|spc_dir)
                  unsigned int dir7,    //direccion de x4: la mitad alta
                  unsigned int m3, unsigned int m4, unsigned int m6,
                  unsigned int m7, unsigned int m8, unsigned int m9)
{
   int f0,L,k,j,n,h,ms,hops;
   int salto[32];
   int fp,pasos,fsalto[MAPK_PASOS_MAX],fbit[MAPK_PASOS_MAX];
   unsigned int dD,dL,dT,rT,S,Sn,C,T,x,A=m4,M=m9;

   if(!MAPK_MULT_CSA || dto1==0) return 0;
   for(f0=0;!(dto1&(1u<<f0));f0++);
   for(L=0;dto1&(1u<<(f0+L));L++);
   if((dto1>>f0)!=(1u<<L)-1) return 0;
   if(dto3!=(dto1|(1u<<(f0+L)))) return 0;
   if(dto7!=dto1 || dir7!=(dir|(1u<<(f0+L)))) return 0;
   for(k=0;k<L;k++) if((salto[k]=MAPK_codigo_de_salto(1<<(f0+k)))<0) return 0;
   //la siembra (n bits hacia arriba) puede ir en varios saltos de 2^ms bits
   for(ms=L;ms>=0 && (salto[L]=MAPK_codigo_de_salto(1<<(f0+ms)))<0;ms--);
   if(ms<0) return 0;
   hops=1<<(L-ms);
   if(hops>MAPK_SIEMBRA_MAX) return 0;
   if(!MAPK_aplica(dto7,0,&fp,&pasos,fsalto,fbit)) return 0;

   n=1<<L;
   dir&=~(dto3|spc_dato);
   dD=dto3|spc_dato;                    //s entera
   dL=dto1|spc_dato;                    //mitad baja (dir)
   dT=dto7|spc_dato; rT=dir|dir7;       //mitad alta
#define CELDA0   spc_dato,dir
#define CELDAN   spc_dato,rT
#define ARRIBA   spc_dato,(dir|dto3)
#define ALTA     dT,rT
#define BAJA     dL,dir
#define DOBLE    dD,dir
#define NIVEL(k) (dT&~(1u<<(f0+(k)))),(rT|(1u<<(f0+(k))))
#define PARES    (dD&~(1u<<f0)),dir
#define IMPARES  (dD&~(1u<<f0)),(dir|(1u<<f0))

   S=m3; Sn=m6; C=m7; T=m8;
   for(j=0;j<n;j++){
     _F_MAP(map,0,0,0,0,DOBLE); _F_MAP(map,1,0,0,Sn,DOBLE); _F_MAP(map,1,0,0,M|T,ALTA);
     _F_MAP(map,0,0,M,M,ALTA);                         //q = 0 en la alta (M recien borrada)
     _F_MAP(map,0,0,S,S,CELDA0);                       //q(0) = bit j del multiplicador
     for(h=1;h<hops;h++)                               //q pasa por celdas de la baja, sin escribir
       _F_MAP(map,6,salto[L],0,0,spc_dato,dir|((unsigned)(h<<ms)<<f0));
     _F_MAP(map,7,salto[L],M,M,CELDAN);                //M(n) = q(0)
     for(k=0;k<L;k++) _F_MAP(map,7,salto[k],M,M,NIVEL(k));
     _F_MAP(map,0,0,S|C,S|C,ALTA);         _F_MAP(map,1,0,T,T,ALTA);
     _F_MAP(map,0,0,S|A|M,S|A|M,ALTA);     _F_MAP(map,1,0,T,T,ALTA);
     _F_MAP(map,0,0,C|A|M,C|A|M,ALTA);     _F_MAP(map,1,0,T,T,ALTA);
     _F_MAP(map,0,0,S,T|S,ALTA);           _F_MAP(map,1,0,Sn,Sn,ALTA);
     _F_MAP(map,0,0,C,T|C,ALTA);           _F_MAP(map,1,0,Sn,Sn,ALTA);
     _F_MAP(map,0,0,A|M,T|A|M,ALTA);       _F_MAP(map,1,0,Sn,Sn,ALTA);
     _F_MAP(map,0,0,T|S|C|A|M,T|S|C|A|M,ALTA); _F_MAP(map,1,0,Sn,Sn,ALTA);
     //el corrimiento, partido en pares e impares (cascadas simetricas: la fuente
     //de cada mitad esta en la otra). La paridad pasa a S alta, que ya no hace
     //falta: la fuente queda en S en las dos mitades y el destino en Sn.
     _F_MAP(map,0,0,0,0,ALTA);   _F_MAP(map,1,0,0,S,ALTA);    //borra S alta
     _F_MAP(map,0,0,Sn,Sn,ALTA); _F_MAP(map,1,0,S,S,ALTA);    //S alta = paridad (q = paridad)
     _F_MAP(map,1,0,0,Sn,ALTA);                        //borra Sn alta (q intacto)
     _F_MAP(map,0,0,S,S,BAJA);                         //q = S en la baja
     _F_MAP(map,3,salto[0],Sn,Sn,PARES);               //Sn(i) = q(i+1), i par
     _F_MAP(map,0,0,S,S,PARES);                        //el q de las pares, otra vez desde S
     _F_MAP(map,3,salto[0],Sn,Sn,IMPARES);             //Sn(i) = q(i+1), i impar
     _F_MAP(map,0,0,0,0,ARRIBA); _F_MAP(map,1,0,0,Sn,ARRIBA);
     x=S; S=Sn; Sn=x; x=C; C=T; T=x;
   }
   //n es par: S = s (m3), C = x4 (m7). Alta: x3 = s + x4, y a s.
   //La suma final lee, para el bit 0 de la alta, el q de la celda de abajo
   //(la ultima de la baja), que quedo del desplazamiento: q = 0 en la baja,
   //con x3 (auxiliar, ya sin uso en la baja) borrada.
   _F_MAP(map,0,0,0,0,BAJA); _F_MAP(map,1,0,0,m6,BAJA); _F_MAP(map,0,0,m6,m6,BAJA);
   MAPK_prefijos(map,dto7,dT,rT&~dT,fp,pasos,fsalto,fbit,S,C,m6,m8,m9,0);
   _F_MAP(map,0,0,0,0,ALTA);   _F_MAP(map,1,0,0,S,ALTA);
   _F_MAP(map,0,0,m6,m6,ALTA); _F_MAP(map,1,0,S,S,ALTA);
#undef CELDA0
#undef CELDAN
#undef ARRIBA
#undef ALTA
#undef BAJA
#undef DOBLE
#undef NIVEL
#undef PARES
#undef IMPARES
   return 1;
}
