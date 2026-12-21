/*
 * tools/demanda/costos.cpp — CARRIL EVOLUTIVO
 *
 * El costo de referencia de cada operacion aritmetica, por ancho: una llamada
 * de c = a OP b (o c = sqrt(a)) en una dimension recien creada, a coma 0. La
 * division corta, a la coma que se pida: su costo depende de cuantos bits del
 * cociente calcula.
 * Compilado con los ganchos de tools/demanda/ (tools/demanda/demanda.py), el
 * costo de cada llamada a la libreria queda en DEMANDA_OUT con su forma.
 *
 *   costos ANCHO... [corta D:COMA...]      D: bits declarados del divisor corto
 */
#include <cstring>
#include <vector>
extern "C" { extern int MAPK_divisor_corto_bits __attribute__((weak)); }
int main(int argc, char **argv)
{
   MAPS_inicializa_el_sistema(1 << 27);
   std::vector<int> anchos, cortos, comas; int modo = 0;
   for(int i = 1; i < argc; i++){ if(!strcmp(argv[i], "corta")){ modo = 1; continue; }
     if(modo){ int d = 0, k = 0; sscanf(argv[i], "%d:%d", &d, &k); cortos.push_back(d); comas.push_back(k); }
     else anchos.push_back(atoi(argv[i])); }
   for(int bits : anchos){
     MapsDv niv; MapsDimension dim;
     dim.cambiaNivelBasico(2); dim.cargaTamVar(bits); dim.creaBloque();
     niv = dim.devNivel(); int tv = dim.devTamVar();
     MapsVar a, b, c;
     a.creaFijo(niv, tv, 0); b.creaFijo(niv, tv, 0); c.creaFijo(niv, tv, 0);
     a = 49; b = 5;
     c = a + b; c = a - b; c = a * b; c = a / b; c = a.sqrt();
     for(size_t i = 0; i < cortos.size() && &MAPK_divisor_corto_bits; i++){
       MapsVar p, q, r;
       p.creaFijo(niv, tv, comas[i]); q.creaFijo(niv, tv, comas[i]); r.creaFijo(niv, tv, comas[i]);
       p = 49; q = 5;
       MAPK_divisor_corto_bits = cortos[i]; r = p / q; MAPK_divisor_corto_bits = 0;
     }
   }
   MAPS_finaliza_el_sistema();
   return 0;
}
