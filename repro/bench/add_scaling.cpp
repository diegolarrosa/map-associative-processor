/*
 * add_scaling.cpp - objective A4: cycle cost of fixed-point addition
 * as a function of operand width. Result verified (7+5==12) at every width.
 *
 * Build: ./tools/build.sh bench/add_scaling.cpp add_scaling
 */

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
   printf("%6d %8d %10d   %s\n", bits, tv, t1-t0, (c.lee(0)==12.0?"ok":"MAL"));
   return t1-t0;
}
int main(){
   MAPS_inicializa_el_sistema(1<<24);
   printf("%6s %8s %10s\n","pedido","tamVar","ciclos");
   int anchos[]={8,16,32,64,128,256,512,1024,2048,0};
   for(int i=0;anchos[i];i++) mideSuma(anchos[i]);
   MAPS_finaliza_el_sistema(); return 0;
}
