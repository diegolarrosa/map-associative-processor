int mideSuma(int bits){
   MapsDv niv; MapsDimension dim;
   dim.cambiaNivelBasico(2); dim.cargaTamVar(bits); dim.creaBloque();
   niv=dim.devNivel();
   int tv=dim.devTamVar();
   MapsVar a,b,c;
   a.creaFijo(niv,tv,0); b.creaFijo(niv,tv,0); c.creaFijo(niv,tv,0);
   a=7; b=5; c=0;
   int t0=map_g.clock_1;
   c=a+b;
   int t1=map_g.clock_1;
   printf("%d %d %d %s\n", bits, tv, t1-t0, (c.lee(0)==12.0?"ok":"MAL"));
   return t1-t0;
}
int main(int argc,char**argv){
   MAPS_inicializa_el_sistema(1<<27);
   for(int i=1;i<argc;i++) mideSuma(atoi(argv[i]));
   MAPS_finaliza_el_sistema(); return 0;
}
