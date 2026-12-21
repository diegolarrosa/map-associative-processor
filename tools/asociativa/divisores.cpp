/*
 * tools/asociativa/divisores.cpp — CARRIL EVOLUTIVO
 *
 * Busqueda asociativa mas aritmetica: division de prueba en paralelo. Cada una
 * de las W palabras guarda un candidato d = 2 .. W+1; N es el mismo en todas.
 * Una sola operacion r = N mod d corre en todas las palabras a la vez, q = (r ==
 * 0) marca los divisores, y la busqueda libre (busqueda_libre.h) los encuentra:
 * k divisores, 2k - 1 salidas asociativas.
 *
 * El costo de la parte aritmetica no depende de W (la maquina es SIMD); el de
 * la busqueda depende de cuantos divisores hay, no de cuantos candidatos. Se
 * verifica contra el anfitrion.
 *
 * Construir:  NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/asociativa/divisores.cpp /tmp/dv
 * Uso:        dv W N [N ...]       (W potencia de dos; N < 2^53; variables de 64 bits)
 * Salida:     "W N instr_mod instr_cero salidas divisores ok|MAL"
 */
#include "map/spampa/spampap.h"
#include <vector>
#include <algorithm>
#include <cstdint>
#include "busqueda_libre.h"

int main(int argc, char **argv)
{
   MAPS_inicializa_el_sistema(1 << 23);
   int W = atoi(argv[1]);
   MapsDimension dim; dim.cambiaNivelBasico(2); dim.cargaNumPal(W); dim.cargaTamVar(64); dim.creaBloque();
   MapsDv niv = dim.devNivel();
   MapsVar n, d, r, q;
   n.creaFijo(niv, 64, 0); d.creaFijo(niv, 64, 0); r.creaFijo(niv, 64, 0); q.creaFijoQ(niv);
   for(int m = 0; m < W; m++) d.escribe(m, m + 2);
   for(int a = 2; a < argc; a++){
     uint64_t N = strtoull(argv[a], 0, 10);
     n = (double)N;
     int t0 = map_g.clock_1;
     r = n % d;
     int t1 = map_g.clock_1;
     q = r.isZero();
     int t2 = map_g.clock_1, s0 = map_g.clock_2;
     std::vector<int> palabras = buscaLibre(q, W);
     int t3 = map_g.clock_1, s1 = map_g.clock_2;
     std::vector<int> divs;
     for(int p : palabras) divs.push_back(p + 2);
     std::sort(divs.begin(), divs.end());
     std::vector<int> esperados;
     for(int c = 2; c <= W + 1; c++) if(N % (uint64_t)c == 0) esperados.push_back(c);
     int ok = (divs == esperados) && (t3 == t2) && (s1 - s0 == salidasLibre);
     printf("%d %llu %d %d %ld %d %s :", W, (unsigned long long)N, t1 - t0, t2 - t1, salidasLibre, (int)divs.size(), ok ? "ok" : "MAL");
     for(int x : divs) printf(" %d", x);
     printf("\n");
   }
   MAPS_finaliza_el_sistema();
   return 0;
}
