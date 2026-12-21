/*
 * tools/kogge_stone/ks_suma.cpp — CARRIL EVOLUTIVO
 *
 * Suma de prefijos Kogge-Stone (1973) escrita SOLO con las instrucciones que
 * la celda de 2002 ya tiene: busqueda (op0), escritura donde la marca esta en
 * uno (op1) y busqueda con cascada (op6, salto 2^k). Ningun cambio de hardware.
 *
 * El OR del operador de prefijos  G := G OR (P AND G')  no hace falta en la
 * celda: la escritura condicional (op1) escribe solo donde q=1 y deja el resto,
 * y escribir un 1 asi ES  G := G OR q.
 *
 * Una celda por bit, bit menos significativo en el desplazamiento 0 de la
 * palabra. Columnas (bits de la celda):
 *   A, B operandos   G generacion   P propagacion (exacta)
 *   Y marca auxiliar   S resultado (empieza como A xor B)
 * Seis de las ocho columnas: dos libres. (Hasta el 9-nov-2026 habia una
 * columna H = A xor B; ahora A xor B se escribe en S y la suma final se hace en
 * el lugar, con Y de marca, por el mismo costo.)
 *
 * Robustez frente al modelo de cascada: en f_MAP la cascada descendente
 * (op6) encadena si la celda fuente fue procesada antes en la MISMA
 * instruccion. Para que el resultado no dependa de eso, cada paso de nivel k
 * se parte en dos instrucciones, celdas con el bit k del desplazamiento en 1
 * y en 0: ninguna instruccion lee una celda que ella misma escribe. Medido:
 * profundidad de cadena 1 en todas las instrucciones (ver README).
 *
 * Borde de palabra: P se fuerza a 0 en el desplazamiento 0, asi ningun rango
 * que cruce el borde propaga; y G se borra en la celda de arriba antes de la
 * suma final, para que el desplazamiento 0 no reciba el acarreo de la palabra
 * anterior. Costo exacto: 14*L + 18 instrucciones, L = log2(bits).
 * (14*L + 16 en la v1, que tenia un error en el bit 0 de la primera palabra
 * del bloque: ver docs/history/es/EXP-SUMA-SIN-OR.md, fe de erratas.)
 *
 * Construir:  NSALTOS=13 ./tools/anomaly1024/build_conf.sh tools/kogge_stone/ks_suma.cpp /tmp/ks
 * Uso:  ks_suma ANCHO...     (verifica contra aritmetica del anfitrion,
 *                             muchas palabras a la vez, operandos aleatorios
 *                             y casos borde; sale con 1 si algo falla)
 */
#include <vector>
#include <cstdint>

extern "C" {
MAP *asignar_MAP(int bloque, int patron);
int  _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f);
}

enum { A=1, B=2, G=4, P=8, Y=32, S=64 };

static MAP *blq; static int N;                 // bloque y ancho en celdas
static void F(int op,int salto,int d,int m,int dto,int dir){ _F_MAP(blq,op,salto,d,m,dto,dir); }
static int TODAS()       { return N-1; }                           // patron: todas las celdas
static int BIT_DTO(int k){ return (N-1)&~(1<<k); }                 // bit k fijo...
static int BIT_DIR(int k,int v){ return v<<k; }                    // ...en v
#define TODAS_      TODAS(),0
#define BITK(k,v)   BIT_DTO(k),BIT_DIR(k,v)
#define DESPL0      0,0                                            // solo el desplazamiento 0
#define ARRIBA      0,N-1                                          // solo la celda de arriba

static int suma_ks(){
   int L=0; while((1<<L)<N) L++;
   int t0=map_g.clock_1;
   // preparacion: 10
   F(0,0,0,0,TODAS_); F(1,0,0,G|P|Y|S,TODAS_);         // borra columnas de trabajo
   F(0,0,A|B,A|B,TODAS_); F(1,0,G,G,TODAS_);           // G = a AND b
   F(0,0,A,A|B,TODAS_);   F(1,0,S|P,S|P,TODAS_);       // S = P = a XOR b
   F(0,0,B,A|B,TODAS_);   F(1,0,S|P,S|P,TODAS_);
   F(0,0,0,0,DESPL0);     F(1,0,0,P,DESPL0);           // P = 0 en el borde
   // niveles: 6 para G, 8 para P (el ultimo no actualiza P)
   for(int k=0;k<L;k++){
     for(int v=1;v>=0;v--){                            // G |= P AND G[i-2^k]
       F(0,0,G,G,TODAS_); F(6,k,P,P,BITK(k,v)); F(1,0,G,G,BITK(k,v)); }
     if(k==L-1) break;
     for(int v=1;v>=0;v--){                            // Y = P AND NOT P[i-2^k]
       F(0,0,0,P,TODAS_); F(6,k,P,P,BITK(k,v)); F(1,0,Y,Y,BITK(k,v)); }
     F(0,0,Y,Y,TODAS_); F(1,0,0,P|Y,TODAS_);           // P &= P[i-2^k], y borra Y
   }
   // suma final: S = S XOR G[i-1], en el lugar, con Y de marca. 16
   // Solo se lee G de la vecina: fuera del bloque vale 0, que es "sin acarreo".
   // (La v1 leia NOT G en la segunda pasada, y el bit 0 de la primera palabra
   // del bloque recibia "con acarreo": salia mal si a xor b tenia ese bit en 1.)
   F(0,0,0,0,ARRIBA); F(1,0,0,G,ARRIBA);               // sin acarreo entre palabras
   for(int v=1;v>=0;v--){ F(0,0,G,G,TODAS_); F(6,0,0,S,BITK(0,v)); F(1,0,Y,Y,BITK(0,v)); }  // acarreo, S=0: marca
   for(int v=1;v>=0;v--){ F(0,0,G,G,TODAS_); F(6,0,S,S,BITK(0,v)); F(1,0,0,S,BITK(0,v)); }  // acarreo, S=1: 0
   F(0,0,Y,Y,TODAS_); F(1,0,S,S,TODAS_);               // marcadas: 1
   return map_g.clock_1-t0;
}

static uint64_t rng=88172645463325252ULL;
static uint64_t rnd(){ rng^=rng<<13; rng^=rng>>7; rng^=rng<<17; return rng; }

static int prueba(int bits,int palabras){
   int L=0; while((1<<L)<bits) L++;
   if(L-1>=CANTIDAD_DE_SALTOS_MAP){      // tipo_de_salto_MAP devolveria 1 en silencio
     printf("%6d  la escalera llega a %d celdas; hacen falta %d (NSALTOS>=%d)\n",
            bits,TIPO_DE_SALTO_MAP(CANTIDAD_DE_SALTOS_MAP-1),bits/2,L);
     return 1;
   }
   N=bits; blq=asignar_MAP(palabras,N);
   if(!blq){ printf("%6d  no se pudo asignar el bloque\n",bits); return 1; }
   int base=blq->i_b_i;
   std::vector<std::vector<int>> a(palabras,std::vector<int>(N)),b=a;
   for(int w=0;w<palabras;w++) for(int j=0;j<N;j++){
     int x,y;
     switch(w==0?0:(w%6==0?6:w%6)){
       case 0: x=(rnd()&1);  y=(j==0)?!x:(rnd()&1); break; // primera palabra: bit 0 de a xor b en 1
       case 6: x=1;          y=(j==0);     break;  // todos unos + 1: acarreo de punta a punta
       case 1: x=0;          y=0;          break;
       case 2: x=1;          y=1;          break;
       case 3: x=(j!=N-1);   y=(j==0);     break;  // 0111..1 + 1
       default: x=rnd()&1;   y=rnd()&1;
     }
     a[w][j]=x; b[w][j]=y;
     map_g.p[base+w*N+j].d=(x?A:0)|(y?B:0)|(rnd()&(G|P|Y|S));  // basura en las columnas de trabajo
   }
#ifdef MAP_TRAZA   /* compilado con tools/site_trace/build_sitio.sh: SITEOUT=prefijo */
   MAPTRACE_reset();
#endif
   int ciclos=suma_ks();
#ifdef MAP_TRAZA
   if(getenv("SITEOUT")){ static char pre[1024],fn[1100]; snprintf(pre,sizeof pre,"%s",getenv("SITEOUT"));
     snprintf(fn,sizeof fn,"%s_%d.txt",pre,bits); setenv("SITEOUT",fn,1); MAPTRACE_dump(); setenv("SITEOUT",pre,1); }
   else MAPTRACE_dump();
#endif
   int mal=0;
   for(int w=0;w<palabras;w++){ int c=0;
     for(int j=0;j<N;j++){ int s=a[w][j]^b[w][j]^c; c=(a[w][j]&b[w][j])|(c&(a[w][j]^b[w][j]));
       if(((map_g.p[base+w*N+j].d&S)!=0)!=s) mal++; } }
   printf("%6d %6d %8d   %s\n",bits,palabras,ciclos,mal?"MAL":"ok");
   return mal?1:0;
}

int main(int argc,char**argv){
   MAPS_inicializa_el_sistema(1<<24);
   printf("%6s %6s %8s\n","bits","palab","ciclos");
   int falla=0;
   for(int i=1;i<argc;i++) falla|=prueba(atoi(argv[i]),48);
   MAPS_finaliza_el_sistema();
   return falla;
}
