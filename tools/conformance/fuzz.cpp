/*
 * tools/conformance/fuzz.cpp — CARRIL EVOLUTIVO
 *
 * Conformidad instruccion por instruccion del simulador rapido (tools/fastsim/)
 * contra el de 2004. tools/fastsim/patch.sh deja las seis funciones originales
 * en el mismo binario con el sufijo _original, sobre su propia memoria
 * (map_g.p); el rapido tiene la suya (vectores de bits). Este programa carga
 * los mismos datos en las dos, ejecuta las mismas instrucciones al azar en las
 * dos y compara despues de cada una:
 *
 *   - el dato y el q de cada celda de la memoria (todos los bloques),
 *   - el incremento de clock_1 (f_MAP) y de clock_2 (MAP_salida),
 *   - el valor de retorno, y sa / sb de MAP_salida.
 *
 * Al azar: el codigo de operacion (0..7: busqueda, escritura, con y sin
 * cascada, hacia arriba y hacia abajo), el salto de la escalera, el dato, la
 * mascara de columnas y el patron (bits libres y fijos, incluso fuera del
 * bloque o negativo). Varios bloques de formas distintas, para los bordes; cada
 * tanto se liberan y se asignan otros, en otro orden, de modo que la misma
 * zona de memoria vuelva con otro largo de palabra (el patron se normaliza
 * segun el largo de palabra del bloque).
 *
 * Construir:  NSALTOS=13 bash tools/fastsim/build.sh tools/conformance/fuzz.cpp /tmp/fuzz
 * Uso:        fuzz [instrucciones [semilla [grande]]]   (sale con 1 en la primera diferencia)
 *             grande: bloques de 4.096 a 16.384 celdas (palabras de 64 a 16.384), 3 a la vez
 */
#include <cstdint>

extern "C" {
MAP *asignar_MAP(int bloque, int patron);
int  f_MAP_original(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto, CELDA d, CELDA m, int dato_patron, int dir_patron);
struct SALIDA_ASOCIATIVA MAP_salida_original(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto, CELDA d, CELDA m, int dato_patron, int dir_patron);
CELDA lee_MAP_original(int dir);
int  escribe_MAP_original(int dir, CELDA d);
BYTE lee_registro_MAP_original(int dir);
int  escribe_registro_MAP_original(int dir, BYTE q);
extern int fs_sin_aviso_memoria;   /* este programa usa map_g.p a proposito: el f_MAP de 2004 corre al lado */
}

static uint64_t rng = 88172645463325252ULL;
static uint64_t rnd(){ rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }
static int azar(int n){ return (int)(rnd() % (uint64_t)n); }

/* bloques: palabras x largo de palabra (se redondea a potencia de dos); varias formas del mismo tamano */
static const int FORMAS[][2] = { {1,2}, {3,4}, {8,8}, {5,16}, {4,32}, {2,64}, {6,128}, {1,256}, {3,512},
                                 {4,64}, {8,32}, {16,16}, {2,128}, {1,3}, {7,5}, {2,100} };
static const int GRANDES[][2] = { {1,16384}, {2,8192}, {4,4096}, {8,2048}, {16,1024}, {3,4096}, {1,10000},
                                  {32,512}, {2,5000}, {64,64} };
static const int (*formas)[2] = FORMAS;
static int nformas = sizeof FORMAS / sizeof FORMAS[0], NBLQ = 7;
static MAP *blq[7]; static int forma[7];
static int lo_mem, hi_mem;
static int rep_dto[64], rep_dir[64];

static int celdas_iguales(long n, int op, int salto, int d, int m, int dto, int dir, int b)
{
   for(int i = lo_mem; i < hi_mem; i++){
     CELDA a = lee_MAP_original(i), f = lee_MAP(i);
     BYTE  qa = lee_registro_MAP_original(i), qf = lee_registro_MAP(i);
     if(a != f || (qa != 0) != (qf != 0)){
       printf("DIFERENCIA en la instruccion %ld, celda %d: dato %#x / %#x, q %d / %d\n", n, i, a, f, qa, qf);
       printf("  bloque %d (%d x %d, celdas %d..%d)  op %d  salto %d  d %#x  m %#x  patron %#x / %#x\n",
              b, blq[b]->bloque, blq[b]->t_p_2, blq[b]->i_b_i, blq[b]->i_b_s2 - 1, op, salto, d, m, dto, dir);
       return 0;
     }
   }
   return 1;
}

static void carga_al_azar()
{
   int bits = (1 << CANTIDAD_DE_BITS_MAP) - 1;
   for(int i = lo_mem; i < hi_mem; i++){
     CELDA d = (CELDA)(rnd() & bits); BYTE q = (BYTE)(rnd() & 1);
     escribe_MAP_original(i, d); escribe_MAP(i, d);
     escribe_registro_MAP_original(i, q); escribe_registro_MAP(i, q);
   }
}

/* libera los bloques y asigna otros NBLQ, de formas y en orden al azar */
static int reasigna()
{
   for(int b = 0; b < NBLQ; b++) if(blq[b]){ libera_memoria_MAP(blq[b]); blq[b] = NULL; }
   lo_mem = 1 << 30; hi_mem = 0;
   for(int b = 0; b < NBLQ; b++){
     forma[b] = azar(nformas);
     blq[b] = asignar_MAP(formas[forma[b]][0], formas[forma[b]][1]);
     if(!blq[b]){ printf("no se pudo asignar el bloque %d\n", b); return 0; }
     if(blq[b]->i_b_i < lo_mem) lo_mem = blq[b]->i_b_i;
     if(blq[b]->i_b_s2 > hi_mem) hi_mem = blq[b]->i_b_s2;
   }
   lo_mem = lo_mem > 64 ? lo_mem - 64 : 0; hi_mem += 64;
   if(hi_mem > map_g.tam) hi_mem = map_g.tam;
   carga_al_azar();
   return 1;
}

int main(int argc, char **argv)
{
   long n = argc > 1 ? atol(argv[1]) : 1000000;
   if(argc > 2) rng = strtoull(argv[2], 0, 10) * 2654435761ULL + 1;
   fs_sin_aviso_memoria = 1;
   int grande = argc > 3 && !strcmp(argv[3], "grande");
   if(grande){ formas = GRANDES; nformas = sizeof GRANDES / sizeof GRANDES[0]; NBLQ = 3; }
   MAPS_inicializa_el_sistema(grande ? 1 << 18 : 1 << 16);
   if(!reasigna()) return 1;
   long rondas = 1, celdas = 0;

   int bits = (1 << CANTIDAD_DE_BITS_MAP) - 1;
   long por_op[8] = {0}, salidas = 0;
   for(long k = 0; k < n; k++){
     if(k % 20000 == 19999){ if(!reasigna()) return 1; rondas++; }
     else if(k % 5000 == 4999) carga_al_azar();    /* que no se apague todo el q */
     celdas += hi_mem - lo_mem;
     int b = azar(NBLQ), op = azar(8), salto = azar(CANTIDAD_DE_SALTOS_MAP);
     int tam = blq[b]->i_b_s2 - blq[b]->i_b_i, lt = 0; while((1 << lt) < tam) lt++;
     int d = (int)(rnd() & bits), m = (int)(rnd() & bits);
     if(azar(4) == 0) m = 1 << azar(CANTIDAD_DE_BITS_MAP);   /* una sola columna, como la libreria */
     int dto = (int)(rnd() & ((1 << (lt + 1)) - 1)), dir;
     switch(azar(8)){
       case 0:  dir = -1 - azar(3); break;                     /* patron que no corresponde */
       case 1:  dir = azar(2 * tam + 2); break;                /* puede salir del bloque */
       case 2:  dto = 0; dir = azar(tam); break;               /* una celda */
       case 3:  dto = (1 << lt) - 1; dir = 0; break;           /* todo el bloque */
       default: dir = (int)(rnd() & ((1 << lt) - 1)) & ~dto;
     }
     /* los programas repiten patrones: la mitad sale de un repertorio que sobrevive a las reasignaciones */
     if(azar(2)){ int j = azar(64); dto = rep_dto[j]; dir = rep_dir[j]; }
     else { int j = azar(64); rep_dto[j] = dto; rep_dir[j] = dir; }
     if(azar(3) == 0){                              /* salida asociativa */
       long c2 = map_g.clock_2;
       struct SALIDA_ASOCIATIVA sa = MAP_salida_original(blq[b], op, salto, d, m, dto, dir);
       long da = map_g.clock_2 - c2; c2 = map_g.clock_2;
       struct SALIDA_ASOCIATIVA sf = MAP_salida(blq[b], op, salto, d, m, dto, dir);
       long df = map_g.clock_2 - c2;
       if(sa.sa != sf.sa || sa.sb != sf.sb || da != df){
         printf("DIFERENCIA en MAP_salida, instruccion %ld: sa %#x / %#x, sb %#x / %#x, clock_2 +%ld / +%ld\n",
                k, sa.sa, sf.sa, sa.sb, sf.sb, da, df);
         return 1;
       }
       salidas++;
     } else {
       long c1 = map_g.clock_1;
       int ra = f_MAP_original(blq[b], op, salto, d, m, dto, dir);
       long da = map_g.clock_1 - c1; c1 = map_g.clock_1;
       int rf = f_MAP(blq[b], op, salto, d, m, dto, dir);
       long df = map_g.clock_1 - c1;
       if(ra != rf || da != df){
         printf("DIFERENCIA en f_MAP, instruccion %ld: retorno %d / %d, clock_1 +%ld / +%ld\n", k, ra, rf, da, df);
         return 1;
       }
       por_op[op]++;
     }
     if(!celdas_iguales(k, op, salto, d, m, dto, dir, b)) return 1;
   }
   printf("%ld instrucciones (%ld salidas asociativas), %ld asignaciones de %d bloques, %.0f celdas comparadas"
          " en promedio despues de cada una: 0 diferencias\n", n, salidas, rondas, NBLQ, (double)celdas / n);
   printf("f_MAP por codigo de operacion:");
   for(int o = 0; o < 8; o++) printf(" %d:%ld", o, por_op[o]);
   printf("\n");
   MAPS_finaliza_el_sistema();
   return 0;
}
