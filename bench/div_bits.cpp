/*
 * bench/div_bits.cpp — CARRIL EVOLUTIVO
 *
 * c = a / b por la libreria, con operandos de ancho COMPLETO: los bits de a y b
 * se escriben directamente en sus celdas (con el formato que guarda la
 * libreria: dato_patron, dir_patron, columna) y los de c se leen igual. Asi se
 * prueban los bits altos del producto, que bench/aritmetica_ks.cpp (operandos
 * dentro de un double) no toca. bench/compara_div.sh lo compila con la
 * division de 2004 y con la de src/l1/ (perfil que se pida) y compara.
 *
 *   mult_bits CASOS ANCHO...
 * Salida: "bits coma caso a b c ciclos", a, b y c en hexadecimal (n bits, complemento a dos).
 */
#include <cstdint>
#include <vector>
#include <string>

static uint64_t rng=0x2545F4914F6CDD1DULL;
static uint64_t rnd(){ rng^=rng<<13; rng^=rng>>7; rng^=rng<<17; return rng; }

static std::vector<long> celdas(MapsVar &v, unsigned *col){
   MAP_S_DATO *d=v.devDato(); MAP_FORMATO_DE_DATO *f=d->d;
   unsigned dto=f->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   unsigned dir=f->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   *col=1u<<(f->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   int f0=0; while(!(dto&(1u<<f0))) f0++;
   long base=d->ep->map->i_b_i;
   std::vector<long> c(f->tam);
   for(int k=0;k<f->tam;k++) c[k]=base+(long)((dir&~dto)|((unsigned)k<<f0));
   return c;
}
static void pon(MapsVar &v, const std::vector<int> &bits){
   unsigned col; std::vector<long> c=celdas(v,&col);
   for(size_t k=0;k<c.size();k++){ if(bits[k]) map_g.p[c[k]].d|=col; else map_g.p[c[k]].d&=~col; }
}
static std::string hex(const std::vector<int> &b){
   std::string s; for(int i=((int)b.size()+3)/4*4-4;i>=0;i-=4){ int x=0; for(int j=3;j>=0;j--) x=2*x+((i+j)<(int)b.size()?b[i+j]:0); s+="0123456789abcdef"[x]; } return s;
}
static std::vector<int> saca(MapsVar &v){
   unsigned col; std::vector<long> c=celdas(v,&col); std::vector<int> b(c.size());
   for(size_t k=0;k<c.size();k++) b[k]=(map_g.p[c[k]].d&col)!=0; return b;
}

static void prueba(int bits, int casos){
   int comas[3]={0,bits/2,bits-2};
   for(int ic=0;ic<3;ic++){
     int coma=comas[ic];
     MapsDv niv; MapsDimension dim;
     dim.cambiaNivelBasico(2); dim.cargaTamVar(bits); dim.creaBloque();
     niv=dim.devNivel();
     int tv=dim.devTamVar();
     MapsVar a,b,c;
     a.creaFijo(niv,tv,coma); b.creaFijo(niv,tv,coma); c.creaFijo(niv,tv,coma);
     for(int i=0;i<casos;i++){
       std::vector<int> x(tv),y(tv);
       for(int k=0;k<tv;k++){
         switch(i){
           case 0: x[k]=1; y[k]=1; break;                          // -1 / -1 (en la escala de la coma)
           case 1: x[k]=(k!=tv-1); y[k]=(k==0); break;            // maximo positivo / 1
           case 2: x[k]=(k!=tv-1); y[k]=(k!=tv-1); break;         // maximo / maximo
           case 3: x[k]=rnd()&1; y[k]=(k<3)||(k==tv-1); break;    // al azar / -8 + 7
           case 4: x[k]=0; y[k]=rnd()&1; break;
           case 5: x[k]=rnd()&1; y[k]=(k<tv/2)?(rnd()&1):(k==tv-1?y[tv-2]:0); break;  // divisor corto
           default: x[k]=rnd()&1; y[k]=rnd()&1;
         }
       }
       { int cero=1; for(int k=0;k<tv;k++) if(y[k]) cero=0; if(cero) y[0]=1; }   // b != 0
       a=0.0; b=0.0; c=0.0;
       pon(a,x); pon(b,y);
       int t0=map_g.clock_1;
       c=a/b;
       int t1=map_g.clock_1;
       printf("%d %d %d %s %s %s %d\n",bits,coma,i,hex(x).c_str(),hex(y).c_str(),hex(saca(c)).c_str(),t1-t0);
     }
   }
}
int main(int argc,char**argv){
   MAPS_inicializa_el_sistema(1<<27);
   int casos=atoi(argv[1]);
   for(int i=2;i<argc;i++) prueba(atoi(argv[i]),casos);
   MAPS_finaliza_el_sistema();
   return 0;
}
