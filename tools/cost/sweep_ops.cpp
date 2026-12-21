/*
 * tools/cost/sweep_ops.cpp — costo en ciclos de las cuatro operaciones de
 * punto fijo, por ancho de operando. Cierra el experimento 1 de la cola.
 *
 * Compilar con el build configurable del carril evolutivo, para poder variar
 * la escalera de saltos:
 *   NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/cost/sweep_ops.cpp /tmp/ops
 *   /tmp/ops 8 16 32 64 128 256 512 1024 2048
 *
 * Salida: "operacion bits ciclos ok|MAL", una linea por operacion y ancho.
 *
 * Operandos elegidos para que el resultado sea exacto en punto fijo a TODO
 * ancho, incluido 8 bits (complemento a uno, asi que el margen es chico):
 *   suma 35+5=40   resta 35-5=30   mult 7*5=35   div 35/5=7
 * El costo NO depende de los valores (medido); los operandos solo verifican.
 *
 * clock_1 se congela en una variable ANTES de formatear: lee() cuesta ciclos y
 * C++ no especifica el orden de evaluacion de los argumentos de una llamada.
 */
static void mide(int k, int bits)
{
   static const char *nombre[4]={"suma","resta","mult","div"};
   MapsDv niv; MapsDimension dim;
   dim.cambiaNivelBasico(2); dim.cargaTamVar(bits); dim.creaBloque();
   niv=dim.devNivel();
   int tv=dim.devTamVar();
   MapsVar a,b,c;
   a.creaFijo(niv,tv,0); b.creaFijo(niv,tv,0); c.creaFijo(niv,tv,0);
   double va = (k==2) ? 7 : 35, vb = 5;
   double esperado[4]={40,30,35,7};
   a=va; b=vb; c=0;
   int t0=map_g.clock_1;
   switch(k){ case 0: c=a+b; break; case 1: c=a-b; break;
              case 2: c=a*b; break; default: c=a/b; }
   int t1=map_g.clock_1;                      /* el reloj primero */
   int ciclos=t1-t0;
   printf("%s %d %d %s\n", nombre[k], bits, ciclos,
          c.lee(0)==esperado[k] ? "ok" : "MAL");
}
int main(int argc, char **argv)
{
   MAPS_inicializa_el_sistema(1<<27);
   for(int i=1;i<argc;i++)
     for(int k=0;k<4;k++) mide(k, atoi(argv[i]));
   MAPS_finaliza_el_sistema();
   return 0;
}
