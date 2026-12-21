/*
 * tools/cost/sitio_ops.cpp — una multiplicacion o una division, con la traza de
 * sitio (tools/site_trace/build_sitio.sh): por cada instruccion, quien la
 * emite. tools/cost/sitios.py la reparte por linea del microcodigo.
 *
 *   NSALTOS=13 bash tools/site_trace/build_sitio.sh tools/cost/sitio_ops.cpp /tmp/so
 *   SITEOUT=/tmp/m512.txt /tmp/so mult 512
 *
 * Mismos operandos que tools/cost/sweep_ops.cpp (7*5, 35/5): el costo no
 * depende de los datos.
 */
#include <cstring>
int main(int argc, char **argv)
{
   MAPS_inicializa_el_sistema(1<<27);
   int k = !strcmp(argv[1], "mult") ? 2 : 3, bits = atoi(argv[2]);
   MapsDv niv; MapsDimension dim;
   dim.cambiaNivelBasico(2); dim.cargaTamVar(bits); dim.creaBloque();
   niv = dim.devNivel(); int tv = dim.devTamVar();
   MapsVar a, b, c;
   a.creaFijo(niv, tv, 0); b.creaFijo(niv, tv, 0); c.creaFijo(niv, tv, 0);
   a = (k == 2) ? 7 : 35; b = 5; c = 0;
   int t0 = map_g.clock_1; MAPTRACE_reset();
   if(k == 2) c = a * b; else c = a / b;
   int t1 = map_g.clock_1;
   MAPTRACE_dump();
   printf("%s %d %d %s\n", argv[1], bits, t1 - t0, c.lee(0) == (k == 2 ? 35 : 7) ? "ok" : "MAL");
   MAPS_finaliza_el_sistema();
   return 0;
}
