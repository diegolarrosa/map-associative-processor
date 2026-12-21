/*
 * tools/cuatro_bits/suma4.cpp — CARRIL EVOLUTIVO
 *
 * Una suma de n bits con celdas de 4 bits, la celda de la solicitud de 2002,
 * escrita SOLO con las instrucciones de la celda (busqueda, escritura donde
 * q = 1, busqueda y escritura con cascada). La libreria de 2004-2008 no suma
 * con celdas de menos de 8 bits (MAPOLUE_suma_con_dos_auxiliares_c2 empieza
 * con "#if CANTIDAD_DE_BITS_MAP < 8 return 1"); esto muestra que es una
 * decision de esa libreria, no un limite de la maquina.
 *
 * Dos celdas por bit. Bit j:
 *   celda 2j   (par):    A, B (operandos), G, K (el rango genera / anula acarreo)
 *   celda 2j+1 (impar):  R (resultado), T, C (acarreo que entra) y una libre
 *
 *   1. G = a.b, K = no a . no b (pares); R = a xor b (impares, cascada 1)
 *   2. el bit 0 es decisivo: sin acarreo de entrada
 *   3. prefijos (Kogge-Stone, G/K): nivel k combina el bit j con el j - 2^k,
 *      a 2^(k+1) celdas. Cada paso se parte en dos instrucciones (bit k del
 *      indice en 1 y en 0): ninguna lee lo que ella misma escribe
 *   4. el acarreo que entra al bit j es G del bit j-1: de la celda 2j-2 a la
 *      2j+1, en dos saltos (1 y 2: 3 no es potencia de dos)
 *   5. R = R xor C
 *
 * Una palabra por bloque: una fuente de cascada fuera del bloque da q = 0
 * (solicitud de 2002), asi que el bit 0 no recibe nada de afuera.
 *
 * Costo: 12*L + 22 instrucciones, L = log2(n).
 *
 * Construir:  NBITS=4 NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/cuatro_bits/suma4.cpp /tmp/s4
 * Uso:        s4 N [N ...]      (24 sumas por ancho contra el anfitrion; sale con 1 si alguna falla)
 */
#include <vector>
#include <cstdint>

extern "C" {
MAP *asignar_MAP(int bloque, int patron);
int  _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f);
}

enum { A = 1, B = 2, G = 4, K = 8 };     /* celdas pares */
enum { R = 1, T = 2, C = 4 };            /* celdas impares */

static MAP *blq; static int N, n;
static void F(int op, int salto, int d, int m, int dto, int dir){ _F_MAP(blq, op, salto, d, m, dto, dir); }
static int lg(int x){ int l = 0; while((1 << l) < x) l++; return l; }

/* patrones (dto = bits libres, dir = bits fijos), relativos a la palabra */
#define PARES            (N - 1) & ~1, 0
#define IMPARES          (N - 1) & ~1, 1
#define PAR_BIT(k, v)    (N - 1) & ~1 & ~(1 << ((k) + 1)), (v) << ((k) + 1)
#define IMPAR_BIT1(v)    (N - 1) & ~1 & ~2, 1 | ((v) << 1)
#define CELDA(c)         0, (c)

static int suma4()
{
   int L = lg(n), t0 = map_g.clock_1;
   /* limpia */
   F(0, 0, 0, 0, PARES);    F(1, 0, 0, G | K, PARES);
   F(0, 0, 0, 0, IMPARES);  F(1, 0, 0, R | T | C, IMPARES);
   /* 1. G, K y R = a xor b */
   F(0, 0, A | B, A | B, PARES);  F(1, 0, G, G, PARES);
   F(0, 0, 0, A | B, PARES);      F(1, 0, K, K, PARES);
   F(0, 0, A, A | B, PARES);      F(7, 0, R, R, IMPARES);    /* donde a=1,b=0: R=1 en la impar de al lado */
   F(0, 0, B, A | B, PARES);      F(7, 0, R, R, IMPARES);    /* donde a=0,b=1 */
   /* 2. bit 0 decisivo */
   F(0, 0, 0, G | K, CELDA(0));   F(1, 0, K, K, CELDA(0));
   /* 3. prefijos */
   for(int k = 0; k < L; k++){
     for(int v = 1; v >= 0; v--){ F(0, 0, G, G, PARES); F(6, k + 1, 0, G | K, PAR_BIT(k, v)); F(1, 0, G, G, PAR_BIT(k, v)); }
     if(k == L - 1) break;
     for(int v = 1; v >= 0; v--){ F(0, 0, K, K, PARES); F(6, k + 1, 0, G | K, PAR_BIT(k, v)); F(1, 0, K, K, PAR_BIT(k, v)); }
   }
   /* 4. acarreo: G del bit j-1 (celda 2j-2) a C del bit j (celda 2j+1) */
   F(0, 0, G, G, PARES);          F(7, 0, T, T, IMPARES);    /* a la impar del mismo bit */
   for(int v = 1; v >= 0; v--){ F(0, 0, T, T, IMPARES); F(7, 1, C, C, IMPAR_BIT1(v)); }   /* a la impar del bit siguiente */
   /* 5. R = R xor C, con T de marca */
   F(0, 0, 0, 0, IMPARES);        F(1, 0, 0, T, IMPARES);
   F(0, 0, R | C, R | C, IMPARES); F(1, 0, T, T, IMPARES);
   F(0, 0, C, R | C, IMPARES);    F(1, 0, R, R, IMPARES);
   F(0, 0, T, T, IMPARES);        F(1, 0, 0, R, IMPARES);
   return map_g.clock_1 - t0;
}

static uint64_t rng = 88172645463325252ULL;
static uint64_t rnd(){ rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }

static int prueba(int bits)
{
   n = bits; N = 2 * n;
   if(lg(n) + 1 > CANTIDAD_DE_SALTOS_MAP){ printf("%6d  hace falta NSALTOS >= %d\n", n, lg(n) + 1); return 1; }
   int casos = 24, mal = 0, ciclos = 0;
   for(int c = 0; c < casos; c++){
     blq = asignar_MAP(1, N);
     if(!blq){ printf("%6d  no se pudo asignar el bloque\n", n); return 1; }
     int base = blq->i_b_i;
     std::vector<int> a(n), b(n);
     for(int j = 0; j < n; j++){
       switch(c){
         case 0: a[j] = 1; b[j] = (j == 0); break;          /* todos unos + 1: acarreo de punta a punta */
         case 1: a[j] = 0; b[j] = 0; break;
         case 2: a[j] = 1; b[j] = 1; break;
         case 3: a[j] = (j % 2); b[j] = !(j % 2); break;     /* propaga en todos */
         default: a[j] = rnd() & 1; b[j] = rnd() & 1;
       }
       map_g.p[base + 2 * j].d = (a[j] ? A : 0) | (b[j] ? B : 0);
       map_g.p[base + 2 * j + 1].d = 0;
     }
     ciclos = suma4();
     int acarreo = 0;
     for(int j = 0; j < n; j++){
       int s = a[j] ^ b[j] ^ acarreo; acarreo = (a[j] + b[j] + acarreo) >= 2;
       if(((map_g.p[base + 2 * j + 1].d & R) != 0) != s){ mal++; break; }
     }
     libera_memoria_MAP(blq);
   }
   printf("%6d %4d %8d   %s\n", n, lg(n), ciclos, mal ? "MAL" : "ok");
   return mal ? 1 : 0;
}

int main(int argc, char **argv)
{
   MAPS_inicializa_el_sistema(1 << 20);
   printf("CANTIDAD_DE_BITS_MAP = %d\n%6s %4s %8s\n", CANTIDAD_DE_BITS_MAP, "n", "L", "ciclos");
   int falla = 0;
   for(int i = 1; i < argc; i++) falla |= prueba(atoi(argv[i]));
   MAPS_finaliza_el_sistema();
   return falla;
}
