/*
 * bench/precision.cpp — CARRIL EVOLUTIVO
 *
 * El defecto de precision que el autor anoto en 2008
 * (archive/sis_con_obj/Pruebas/Precision/de que se trata.txt): "algunas
 * operaciones no producen las cifras que deberian": la multiplicacion, la raiz
 * cuadrada, la raiz cerca de uno, y por ella la potencia y el logaritmo.
 *
 * Para separar el error de la operacion del error del formato, los operandos
 * no se cargan desde el anfitrion: los produce la libreria (raices, potencias
 * de dos, 1 +- 2^-k), y se imprimen sus BITS exactos junto con los del
 * resultado. Los operandos que se cargan desde un double llevan ademas el
 * valor pedido (VA, VB), para controlar la carga. bench/verifica_precision.py calcula en el anfitrion, con mpmath, el
 * resultado exacto de la operacion sobre esos operandos y el error en
 * unidades del ultimo bit (ulp) del resultado.
 *
 * Formatos: coma fija de W bits con la coma en W-8 (como pi_gl.cpp), y coma
 * flotante con mantisa de W bits y exponente de 32.
 *
 *   precision ANCHOS...          (p. ej. precision 64 128 256 512)
 * Salida, una linea por operacion:
 *   op W caso ciclos  A=F,signo,coma,hex  [B=...]  R=...  [VA=... VB=...]
 *                                                             coma fija: valor = signo * hex * 2^-coma
 *                                                             flotante:  X,signo,E,hex: valor = signo * hex * 2^E
 */
#include "map/spampa/spampap.h"
#include <string>

static std::string hexde(MapsSerieDeBits &s)
{
   static const char *H = "0123456789abcdef";
   int n = s.devNumBits();
   std::string r;
   int top = ((n + 3) / 4) * 4;
   for(int i = top - 4; i >= 0; i -= 4){
     int v = 0;
     for(int k = 3; k >= 0; k--) v = 2 * v + ((i + k < n) ? (s.lee(i + k) ? 1 : 0) : 0);
     r += H[v];
   }
   return r;
}

static void fijo(const char *et, MapsVar &v)
{
   MapsSerieDeBits s; s = v;
   printf(" %s=F,%d,%d,%s", et, v.lee(0) < 0 ? -1 : 1, s.devComaBits(), hexde(s).c_str());
}

static void flot(const char *et, MapsVar &v)
{
   MapsVar m, e; m.creaSubM(v); e.creaSubE(v);
   MapsSerieDeBits s; s = m;
   printf(" %s=X,%d,%d,%s", et, m.lee(0) < 0 ? -1 : 1, (int)e.lee(0), hexde(s).c_str());
}

static int t0;
static void abre(const char *op, int W, int caso){ printf("%s %d %d", op, W, caso); }
static void ciclos(){ printf(" %d", map_g.clock_1 - t0); }

static void prueba(int W)
{
   MapsDimension dim; dim.cambiaNivelBasico(2); dim.cargaTamVar(W); dim.creaBloque();
   MapsDv niv = dim.devNivel();
   int coma = W - 8;
   MapsVar a, b, c, x, t, uno;
   a.creaFijo(niv, W, coma); b.creaFijo(niv, W, coma); c.creaFijo(niv, W, coma);
   x.creaFijo(niv, W, coma); t.creaFijo(niv, W, coma); uno.creaFijo(niv, W, coma);
   uno = 1;
   MapsVar fa, fb, fc, fx, ft, funo;
   fa.creaFlot(niv, W, 32); fb.creaFlot(niv, W, 32); fc.creaFlot(niv, W, 32);
   fx.creaFlot(niv, W, 32); ft.creaFlot(niv, W, 32); funo.creaFlot(niv, W, 32);
   funo.asignaUno();

   /* operandos de precision completa, producidos por la libreria */
   x = 2; a = x.sqrt();
   x = 3; b = x.sqrt();
   int caso = 0;

   /* multiplicacion y division, coma fija */
   abre("mult", W, caso); t0 = map_g.clock_1; c = a * b; ciclos(); fijo("A", a); fijo("B", b); fijo("R", c); printf("\n");
   abre("mult", W, ++caso); t0 = map_g.clock_1; c = a * a; ciclos(); fijo("A", a); fijo("B", a); fijo("R", c); printf("\n");
   abre("div", W, ++caso); t0 = map_g.clock_1; c = a / b; ciclos(); fijo("A", a); fijo("B", b); fijo("R", c); printf("\n");
   abre("div", W, ++caso); t0 = map_g.clock_1; c = uno / b; ciclos(); fijo("A", uno); fijo("B", b); fijo("R", c); printf("\n");

   /* raiz, coma fija */
   double vs[] = { 2, 3, 10, 0.5, 100 };
   for(double v : vs){
     x = v;
     abre("raiz", W, ++caso); t0 = map_g.clock_1; c = x.sqrt(); ciclos(); fijo("A", x); fijo("R", c); printf(" VA=%.17g\n", v);
   }
   /* raiz cerca de uno: 1 + 2^-k y 1 - 2^-k */
   int ks[] = { 2, W / 8, W / 4, W / 2, coma - 2 };
   for(int k : ks){
     for(int sg = 1; sg >= -1; sg -= 2){
       t = uno; t >>= k;
       x = uno; if(sg > 0) x += t; else x -= t;
       abre(sg > 0 ? "raiz1+" : "raiz1-", W, ++caso); t0 = map_g.clock_1; c = x.sqrt(); ciclos();
       fijo("A", x); fijo("R", c); printf("\n");
     }
   }

   /* coma flotante: raiz cerca de uno, potencia y logaritmos */
   fx = 2; fa = fx.sqrt();                       /* sqrt(2) flotante */
   for(int k : ks){
     ft = funo;
     { MapsVar fte; fte.creaSubE(ft); for(int i = 0; i < k; i++) --fte; }   /* 2^-k: baja el exponente, exacto */
     fx = funo; fx += ft;
     abre("fraiz1+", W, ++caso); t0 = map_g.clock_1; fc = fx.sqrt(); ciclos(); flot("A", fx); flot("R", fc); printf("\n");
   }
   double bases[] = { 1.5, 3, 10 };
   double exps[] = { 2.5, 0.5, 10 };
   for(double bb : bases) for(double ee : exps){
     fx = bb; fb = ee;
     abre("pow", W, ++caso); t0 = map_g.clock_1; fc = fx.pow(fb); ciclos(); flot("A", fx); flot("B", fb); flot("R", fc);
     printf(" VA=%.17g VB=%.17g\n", bb, ee);
   }
   fx = 2;
   abre("pow", W, ++caso); t0 = map_g.clock_1; fc = fx.pow(fa); ciclos(); flot("A", fx); flot("B", fa); flot("R", fc); printf("\n");
   double ls[] = { 3, 10, 0.75 };
   for(double v : ls){
     fx = v;
     abre("log2", W, ++caso); t0 = map_g.clock_1; fc = fx.log2(); ciclos(); flot("A", fx); flot("R", fc); printf(" VA=%.17g\n", v);
     abre("ln", W, ++caso); t0 = map_g.clock_1; fc = fx.ln(); ciclos(); flot("A", fx); flot("R", fc); printf(" VA=%.17g\n", v);
   }
   for(int k : ks){
     ft = funo;
     { MapsVar fte; fte.creaSubE(ft); for(int i = 0; i < k; i++) --fte; }   /* 2^-k: baja el exponente, exacto */
     fx = funo; fx += ft;
     abre("ln1+", W, ++caso); t0 = map_g.clock_1; fc = fx.ln(); ciclos(); flot("A", fx); flot("R", fc); printf("\n");
   }
   fflush(stdout);
}

int main(int argc, char **argv)
{
   MAPS_inicializa_el_sistema(1 << 24);
   for(int i = 1; i < argc; i++) prueba(atoi(argv[i]));
   MAPS_finaliza_el_sistema();
   return 0;
}
