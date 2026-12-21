int main(int argc,char**argv){
   MAPS_inicializa_el_sistema(1<<26);
   for(int i=1;i<argc;i++){
     int bits=atoi(argv[i]);
     MapsDv niv; MapsDimension dim;
     dim.cambiaNivelBasico(2); dim.cargaTamVar(bits); dim.creaBloque();
     niv=dim.devNivel(); int tv=dim.devTamVar();
     MapsVar a,b,c;
     a.creaFijo(niv,tv,0); b.creaFijo(niv,tv,0); c.creaFijo(niv,tv,0);
     a=7; b=5; c=0;
     int t0=map_g.clock_1; MAPTRACE_reset();
     c=a+b;
     int t1=map_g.clock_1;
     printf("=== %d bits, %d ciclos ===\n", bits, t1-t0);
     MAPTRACE_dump();
   }
   MAPS_finaliza_el_sistema(); return 0;
}
