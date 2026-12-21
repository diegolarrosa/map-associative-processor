/*
 * tools/asociativa/busqueda_libre.h — CARRIL EVOLUTIVO
 *
 * La busqueda asociativa libre (ver tools/asociativa/libre.cpp): encuentra las
 * palabras de un bloque en las que una variable de un bit vale 1, con a lo
 * sumo 2k - 1 salidas asociativas para k coincidencias, sin importar cuantas
 * palabras haya. Restringe por sub-bloques alineados, como la libreria.
 *
 *   std::vector<int> p = buscaLibre(q, W);   // indices de palabra; salidas en salidasLibre
 */
#include <vector>

extern "C" {
struct SALIDA_ASOCIATIVA MAP_S_ba_c_2(MAP *map, MAP_S_DATO *a, int q);
}

static MAP_S_DATO *dato;
static MAP *bloque;
static int base, lt;                                   /* lt = log2(celdas por palabra) */
static std::vector<unsigned int> encontradas;
static long salidas;
static long salidasLibre;

/* palabras lo .. lo + n - 1, n potencia de dos, alineado */
static void busca(int lo, int n)
{
   MAP sub = *bloque;
   sub.bloque = n; sub.t_b_2 = n << lt;
   sub.i_b_i = base + (lo << lt); sub.i_b_s2 = sub.i_b_i + (n << lt); sub.i_b_s = sub.i_b_s2 - 1;
   struct SALIDA_ASOCIATIVA s = MAP_S_ba_c_2(&sub, dato, 1);
   salidas++;
   if(s.sa == 0 && s.sb == 0) return;                                  /* ninguna */
   unsigned int campo = (unsigned int)(n - 1) << lt;                    /* bits de indice de palabra del rango */
   unsigned int difieren = s.sa & s.sb & campo;
   if(difieren == 0){ encontradas.push_back(s.sa); return; }           /* una sola: su direccion */
   int b = 31; while(!(difieren >> b & 1)) b--;                       /* el bit mas alto en que difieren */
   int h = 1 << (b - lt);                                              /* mitad: palabras con ese bit en 0 y en 1 */
   int lo2 = ((int)(s.sa - base) >> lt) & ~(2 * h - 1);                /* bits por encima de b: los de sa */
   busca(lo2, h);
   busca(lo2 + h, h);
}

/* indices de las palabras donde q = 1; W palabras, potencia de dos, bloque alineado */
static std::vector<int> buscaLibre(MapsVar &q, int W)
{
   dato = q.devDato();
   bloque = dato->ep->map;
   base = bloque->i_b_i; int tpal = bloque->t_p_2; lt = 0; while((1 << lt) < tpal) lt++;
   encontradas.clear(); salidas = 0;
   std::vector<int> r;
   if(base % (W * tpal)){ printf("bloque no alineado: base %d\n", base); exit(1); }
   busca(0, W);
   salidasLibre = salidas;
   for(unsigned int d : encontradas) r.push_back(((int)d - base) >> lt);
   return r;
}
