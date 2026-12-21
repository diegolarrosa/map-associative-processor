/*
 * tools/cost/capacidad.cpp — cuantos operandos de n bits caben en un bloque.
 *
 *   bash tools/anomaly1024/build_conf.sh tools/cost/capacidad.cpp /tmp/cap
 *   /tmp/cap 64 42      -> OK
 *   /tmp/cap 64 43      -> "Error: al crear variable" (la libreria aborta)
 *
 * Medido: 42, igual a 8, 64 y 512 bits. El bloque es de 8n celdas de 8 bits de
 * datos, asi que 42 operandos de n bits son 42n/(64n) = 65,6 % de eficiencia.
 *
 * Se escribe y se relee cada variable: si dos se solaparan, el chequeo lo ve.
 */
int main(int argc, char **argv)
{
   if(argc<3){ printf("uso: %s <bits> <cantidad>\n", argv[0]); return 1; }
   int bits=atoi(argv[1]), N=atoi(argv[2]);
   MAPS_inicializa_el_sistema(1<<24);
   MapsDv niv; MapsDimension dim;
   dim.cambiaNivelBasico(2); dim.cargaTamVar(bits); dim.creaBloque();
   niv=dim.devNivel();
   int tv=dim.devTamVar();
   MapsVar *v=new MapsVar[N];
   for(int i=0;i<N;i++) v[i].creaFijo(niv,tv,0);
   for(int i=0;i<N;i++) v[i]=i+1;
   int ok=1;
   for(int i=0;i<N;i++) if(v[i].lee(0)!=(double)(i+1)) ok=0;
   printf("%d variables de %d bits: %s\n", N, tv, ok?"OK":"CORRUPTO");
   MAPS_finaliza_el_sistema();
   return ok?0:2;
}
