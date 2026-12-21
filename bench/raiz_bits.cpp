/*
 * bench/raiz_bits.cpp — CARRIL EVOLUTIVO
 *
 * c = sqrt(a) por la libreria, con operandos de ancho COMPLETO: los bits de a
 * se escriben directamente en sus celdas (con el formato que guarda la
 * libreria: dato_patron, dir_patron, columna) y los de c se leen igual (como
 * bench/div_bits.cpp). a >= 0. bench/compara_raiz.sh lo compila con la raiz de
 * 2004 y con la de src/l1/ (perfil que se pida) y compara.
 *
 *   raiz_bits CASOS ANCHO...
 * Salida: "bits coma caso a 0 c ciclos", a y c en hexadecimal (n bits); el 0 deja
 * las columnas como las de div_bits.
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
     MapsVar a,b,c;                                         // b sin usar: la misma ubicacion que div_bits
     a.creaFijo(niv,tv,coma); b.creaFijo(niv,tv,coma); c.creaFijo(niv,tv,coma);
     for(int i=0;i<casos;i++){
       std::vector<int> x(tv,0);
       for(int k=0;k<tv-1;k++){
         switch(i){
           case 0: x[k]=(k!=tv-1); break;                         // maximo positivo
           case 1: x[k]=(k==0); break;                            // el bit de abajo
           case 2: x[k]=0; break;                                 // cero
           case 3: x[k]=(k==tv-2); break;                         // la potencia de 2 mas alta
           case 4: x[k]=(k<tv/2)?(rnd()&1):0; break;              // corto
           case 5: x[k]=(k<4)?(rnd()&1):0; break;                 // muy corto
           case 6: x[k]=(k==tv-3); break;                         // potencia de 4 o de 2
           default: x[k]=rnd()&1;
         }
       }
       a=0.0; c=0.0;
       pon(a,x);
       int t0=map_g.clock_1;
       c=a.sqrt();
       int t1=map_g.clock_1;
       printf("%d %d %d %s 0 %s %d\n",bits,coma,i,hex(x).c_str(),hex(saca(c)).c_str(),t1-t0);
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
