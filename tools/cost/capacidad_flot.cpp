/*
 * tools/cost/capacidad_flot.cpp — cuantas variables de punto flotante caben en
 * un bloque, y que todavia se pueda operar con ellas. Analogo a capacidad.cpp.
 *
 *   NBITS=16 bash tools/anomaly1024/build_conf.sh tools/cost/capacidad_flot.cpp /tmp/capf
 *   /tmp/capf 32 8 52      -> OK        (mantisa 32, exponente 8, 52 variables)
 *
 * Medido (docs/history/es/EXP-16-BITS-POR-CELDA.md): 20 con 8 bits por celda,
 * 52 con 16, igual a mantisa 32 y 64.
 */
int main(int argc,char**argv){
   if(argc<4){ printf("uso: %s <mantisa> <exponente> <cantidad>\n", argv[0]); return 1; }
   int mant=atoi(argv[1]), ex=atoi(argv[2]), N=atoi(argv[3]);
   MAPS_inicializa_el_sistema(1<<24);
   MapsDv niv; MapsDimension dim;
   dim.cambiaNivelBasico(2); dim.cargaTamVar(mant); dim.creaBloque();
   niv=dim.devNivel();
   MapsVar *v=new MapsVar[N];
   for(int i=0;i<N;i++) v[i].creaFlot(niv,mant,ex);
   for(int i=0;i<N;i++) v[i]=i+0.5;
   for(int i=0;i<N;i++) if(v[i].lee(0)!=i+0.5){ printf("MAL\n"); return 1; }
   MapsVar c; c.creaFlot(niv,mant,ex); c=v[0]*v[N-1];   // que una operacion todavia funcione
   printf("%d variables flotantes: %s\n",N, c.lee(0)==0.5*(N-0.5)?"OK":"MAL");
   return 0;
}
