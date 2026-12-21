/*
 * tools/asociativa/busqueda.cpp — CARRIL EVOLUTIVO
 *
 * Cuanto cuesta la busqueda asociativa de la libreria (archive/MAP/Ap/mapsaso.c,
 * 2007; clase MapsAsociativo de 2008): dadas W palabras y un predicado que
 * cumplen k de ellas, encontrar cuales son.
 *
 * La busqueda de la libreria trabaja sobre una dimension con subdivisiones
 * (MapsDimension: dim[D]); con una dimension basica la mascara de la
 * subdivision (ep->m) vale 0 y la busqueda no encuentra nada, sin avisar
 * (docs/history/es/EXP-BUSQUEDA-ASOCIATIVA.md). Aca: W palabras por D
 * elementos. Cada elemento guarda x = una permutacion al azar de 0..W*D-1; el
 * predicado es x < k, asi que lo cumplen exactamente k elementos, en lugares
 * al azar. Se mide por separado:
 *   - el predicado (una comparacion en todas las palabras a la vez),
 *   - la busqueda (asoc = q): clock_1 (instrucciones) y clock_2 (salidas
 *     asociativas), y se verifica que los k elementos encontrados son los de
 *     x < k (leyendo x en cada resultado).
 *
 * Construir:  NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/asociativa/busqueda.cpp /tmp/bu
 * Uso:        bu W D k [k ...]      (W palabras de D elementos de 32 bits, D >= 2)
 * Salida:     "W D k predicado busqueda salidas encontradas ok|MAL"
 */
#include "map/spampa/spampap.h"
#include <vector>
#include <algorithm>
#include <cstdint>

static uint64_t rng = 88172645463325252ULL;
static uint64_t rnd(){ rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }

int main(int argc, char **argv)
{
   MAPS_inicializa_el_sistema(1 << 22);
   int W = atoi(argv[1]), D = atoi(argv[2]), E = W * D;
   MapsDimension dim; dim.cambiaNivelBasico(2); dim.cargaNumPal(W); dim.cargaTamVar(32);
   dim[D]; dim.creaBloque();
   MapsDv niv = dim.devNivel();
   MapsVar x, c, q;
   x.creaFijo(niv, 32, 0); c.creaFijo(niv, 32, 0); q.creaFijoQ(niv);
   std::vector<int> perm(E);
   for(int i = 0; i < E; i++) perm[i] = i;
   for(int i = E - 1; i > 0; i--) std::swap(perm[i], perm[rnd() % (i + 1)]);
   for(int n = 0; n < D; n++){ x.cambiaMInd(n); for(int m = 0; m < W; m++) x.escribe(m, perm[n * W + m]); }
   for(int a = 3; a < argc; a++){
     int k = atoi(argv[a]);
     c = k;
     int p0 = map_g.clock_1;
     q = x < c;
     int p1 = map_g.clock_1;
     MapsAsociativo asoc; asoc.cargaMax(E + 1);
     int t0 = map_g.clock_1, s0 = map_g.clock_2;
     asoc = q;
     int t1 = map_g.clock_1, s1 = map_g.clock_2;
     int n = asoc.devCantResult();
     std::vector<int> vistos;
     for(int i = 0; i < n; i++, ++asoc) vistos.push_back((int)asoc.lee(x));
     std::sort(vistos.begin(), vistos.end());
     int ok = (n == k);
     for(int i = 0; ok && i < n; i++) ok = (vistos[i] == i);
     printf("%d %d %d %d %d %d %d %s\n", W, D, k, p1 - p0, t1 - t0, s1 - s0, n, ok ? "ok" : "MAL");
   }
   MAPS_finaliza_el_sistema();
   return 0;
}
