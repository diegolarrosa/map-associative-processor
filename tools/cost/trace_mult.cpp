/*
 * tools/cost/trace_mult.cpp — histograma de (codigo de operacion, indice de
 * salto) de una multiplicacion. Es de donde sale el alcance 2n: a 64 bits
 * aparece el indice s7 = 128 celdas, uno mas que el s6 = 64 de la suma.
 *
 *   bash tools/anomaly1024/build_trace.sh tools/cost/trace_mult.cpp /tmp/trm
 *   /tmp/trm 8 16 32 64
 *
 * El total tabulado coincide con clock_1 al ciclo: es una particion completa.
 */
int main(int argc, char **argv)
{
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
     c=a*b;
     int t1=map_g.clock_1;                     /* el reloj primero */
     printf("=== MULT %d bits, %d ciclos ===\n", bits, t1-t0);
     MAPTRACE_dump();
   }
   MAPS_finaliza_el_sistema();
   return 0;
}
