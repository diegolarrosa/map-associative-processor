/*
 * tools/anomaly1024/demanda.cpp — CARRIL EVOLUTIVO
 *
 * La demanda de recorridos de la suma de la libreria: que distancias pide
 * c = a + b, por separado de la escalera que las sirve. Se compila con
 * PATCH=tools/anomaly1024/recorridos_patch.sh, que escribe en stderr una linea
 * "REC <a|d> <distancia> <instrucciones>" por recorrido mientras REC_activo.
 * En stdout, como sweep_suma: "<bits> <tamVar> <ciclos> ok|MAL".
 *
 *   PATCH=tools/anomaly1024/recorridos_patch.sh NSALTOS=16 \
 *     bash tools/anomaly1024/build_conf.sh tools/anomaly1024/demanda.cpp /tmp/de
 *   /tmp/de 512 2> rec_512.txt
 *
 * Lo usa tools/anomaly1024/escalera.py (EXP-ANOMALIA-1024.md §7.3).
 */
extern "C" int REC_activo;
int mideSuma(int bits){
   MapsDv niv; MapsDimension dim;
   dim.cambiaNivelBasico(2); dim.cargaTamVar(bits); dim.creaBloque();
   niv=dim.devNivel();
   int tv=dim.devTamVar();
   MapsVar a,b,c;
   a.creaFijo(niv,tv,0); b.creaFijo(niv,tv,0); c.creaFijo(niv,tv,0);
   a=7; b=5; c=0;
   fprintf(stderr,"BITS %d\n",bits);
   int t0=map_g.clock_1;
   REC_activo=1; c=a+b; REC_activo=0;
   int t1=map_g.clock_1;
   printf("%d %d %d %s\n", bits, tv, t1-t0, (c.lee(0)==12.0?"ok":"MAL"));
   return t1-t0;
}
int main(int argc,char**argv){
   MAPS_inicializa_el_sistema(1<<27);
   for(int i=1;i<argc;i++) mideSuma(atoi(argv[i]));
   MAPS_finaliza_el_sistema(); return 0;
}
