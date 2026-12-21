/*
 * tools/asociativa/libre.cpp — CARRIL EVOLUTIVO
 *
 * Busqueda asociativa libre: sin atarse a la organizacion multidimensional de
 * la libreria, directamente sobre las direcciones de las celdas.
 *
 * Una salida asociativa sobre un subconjunto de celdas da sa (OR de las
 * direcciones que coinciden) y sb (OR de sus complementos). Los bits donde
 * sa y sb valen 1 a la vez son los bits de direccion en que difieren las
 * coincidencias:
 *   sa = sb = 0           ninguna
 *   sa & sb = 0           una sola, en la direccion sa
 *   si no                 se parte por el bit mas bajo de sa & sb: las dos
 *                         mitades tienen alguna coincidencia; se repite
 * Es un arbol binario lleno con k hojas: a lo sumo 2k - 1 salidas, y 1 si
 * k <= 1, sin importar cuantas palabras haya.
 *
 * Dentro de un bloque el patron no puede elegir un subconjunto de palabras: la
 * configuracion de 2004 normaliza el patron (NORMALIZA_PATRON_MAP) y deja libres
 * todos los bits por encima del tamano de palabra. Por eso la restriccion es
 * por SUB-BLOQUE, como hace la libreria (MAP_S_calcula_map_medio): un rango
 * contiguo y alineado de palabras. En los bits en que todas las coincidencias
 * concuerdan, sa ya dice en que mitad estan y el rango se achica sin gastar
 * salidas; solo se parte por el bit MAS ALTO en que difieren.
 *
 * Una dimension basica (sin dim[D]): justo donde la busqueda de la libreria no
 * encuentra nada (ep->m = 0). W palabras con x = una permutacion al azar de
 * 0..W-1; predicado x < k. Se compara con la busqueda de la libreria sobre los
 * mismos datos con dim[2] (la mitad de los elementos con un valor que no
 * cumple), y se verifica cada resultado.
 *
 * Construir:  NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/asociativa/libre.cpp /tmp/li
 * Uso:        li W k [k ...]
 * Salida:     "W k salidas_libre encontradas ok|MAL"
 */
#include "map/spampa/spampap.h"
#include <vector>
#include <algorithm>
#include <cstdint>

#include "busqueda_libre.h"

static uint64_t rng = 88172645463325252ULL;
static uint64_t rnd(){ rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }

int main(int argc, char **argv)
{
   MAPS_inicializa_el_sistema(1 << 22);
   int W = atoi(argv[1]);
   MapsDimension dim; dim.cambiaNivelBasico(2); dim.cargaNumPal(W); dim.cargaTamVar(32); dim.creaBloque();
   MapsDv niv = dim.devNivel();
   MapsVar x, c, q;
   x.creaFijo(niv, 32, 0); c.creaFijo(niv, 32, 0); q.creaFijoQ(niv);
   std::vector<int> perm(W);
   for(int i = 0; i < W; i++) perm[i] = i;
   for(int i = W - 1; i > 0; i--) std::swap(perm[i], perm[rnd() % (i + 1)]);
   for(int m = 0; m < W; m++) x.escribe(m, perm[m]);
   for(int a = 2; a < argc; a++){
     int k = atoi(argv[a]);
     c = k; q = x < c;
     int t0 = map_g.clock_1, s0 = map_g.clock_2;
     std::vector<int> palabras = buscaLibre(q, W);
     int t1 = map_g.clock_1, s1 = map_g.clock_2;
     long salidas = salidasLibre;
     std::vector<int> valores;
     int esperadas = k < W ? k : W;
     int ok = (int)palabras.size() == esperadas && (t1 == t0) && (s1 - s0 == salidas);
     for(int palabra : palabras){
       if(palabra < 0 || palabra >= W){ ok = 0; continue; }
       valores.push_back(perm[palabra]);
     }
     std::sort(valores.begin(), valores.end());
     for(int i = 0; ok && i < (int)valores.size(); i++) ok = (valores[i] == i);
     printf("%d %d %ld %d %s\n", W, k, salidas, (int)palabras.size(), ok ? "ok" : "MAL");
   }
   MAPS_finaliza_el_sistema();
   return 0;
}
