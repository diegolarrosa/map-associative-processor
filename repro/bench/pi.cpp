/*
 * pi.cpp — π by nested radicals on the MAP associative processor.
 *
 * Instrumented port of:
 *     archive/sis_con_obj/Proyectos/Cálculo del Pi/main_calcula_el_pi.cpp
 *     Diego Gerardo Larrosa, 22-09-2008
 *
 * Changes from the original, all additive:
 *   - digit count taken from argv instead of hard-coded
 *   - cycle counters reported on stderr, digits on stdout
 *   - getchar() / system("Pause") removed (Windows-only)
 * The algorithm is untouched.
 *
 * Build:  ./tools/build.sh bench/pi.cpp pi
 * Run:    ./pi 40 > digits.txt
 * Check:  ./tools/verify_pi.py digits.txt
 *
 * NOTE ON COST. This is a worst case for the machine, not a representative
 * benchmark. The nested-radical formula yields roughly one bit of π per
 * square root, so the digit count sets the number of roots directly. At
 * tamVar = 512 the loop performs 128 square roots for 28.9 M cycles, i.e.
 * about 226 000 cycles per 512-bit square root. The formula, not the adder,
 * dominates: a 512-bit addition is 296 cycles.
 */
#include <cstdio>
#include <cstdlib>
#include "map/spampa/spampa.h"
#include "map/spampa/spampap.h"

extern "C" { extern MAP_GENERAL map_g; }

static void pi_by_nested_radicals(int decimals)
{
   MapsVar pi, two, aux;
   MapsDv niv;
   MapsDimension dim;
   int tamVar, tamAproximado;

   /* log2(10) = 3.3219280 ; twice the bits actually needed */
   tamAproximado = (int)(decimals * 3.3219280 * 2.0);

   dim.cambiaNivelBasico(2);
   dim.cargaTamVar(tamAproximado);
   dim.creaBloque();
   niv    = dim.devNivel();
   tamVar = dim.devTamVar();

   pi .creaFijo(niv, tamVar >> 1, (tamVar >> 1) - 4);
   two.creaFijo(niv, tamVar,       tamVar - 4);
   aux.creaFijo(niv, tamVar,       tamVar - 4);

   int c0 = map_g.clock_1;

   two = 2;
   aux = 0;
   for (int i = 0; i < (tamVar >> 2); i++) {   /* one root per bit */
      aux |= two;
      aux  = aux.sqrt();
   }
   aux = two - aux;
   aux = aux.sqrt();
   aux.cambiaComa(tamVar - (tamVar >> 2) - 5);
   pi = aux;

   int c1 = map_g.clock_1;

   pi.imprimeDcb();
   fprintf(stderr,
           "\n[decimals=%d  tamVar=%d  roots=%d  clock_1=%d  clock_2=%d]\n",
           decimals, tamVar, tamVar >> 2, c1 - c0, map_g.clock_2);
}

int main(int argc, char **argv)
{
   int decimals = (argc > 1) ? atoi(argv[1]) : 10;

   MAPS_inicializa_el_sistema(1 << 24);
   pi_by_nested_radicals(decimals);
   MAPS_finaliza_el_sistema();
   return 0;
}
