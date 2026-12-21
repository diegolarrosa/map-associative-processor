/*
 * bench/flotante_ks.cpp — CARRIL EVOLUTIVO
 *
 * c = a OP b en punto flotante (MapsVar::creaFlot) por la libreria de 2004.
 * Se compila con la aritmetica de 2004 y con la de src/l1/, y se comparan las
 * salidas (bench/compara_flot.sh): el resultado tiene que ser el mismo, bit a
 * bit en lo que imprime, y cerca de a OP b en el anfitrion.
 *
 * Casos: signos cruzados, exponentes muy distintos (la alineacion corre
 * mucho), cancelacion casi total (la normalizacion corre mucho), y
 * pseudoaleatorios de magnitudes entre 2^-20 y 2^20.
 *
 *   flotante_ks OP CASOS EXPONENTE MANTISAS...     OP = suma | resta | mult | div
 * Salida: "op mantisa caso a b resultado ciclos", una linea por operacion.
 */
#include <cstdint>
#include <cmath>
#include <cstring>

static uint64_t rng=0x9E3779B97F4A7C15ULL;
static uint64_t rnd(){ rng^=rng<<13; rng^=rng>>7; rng^=rng<<17; return rng; }

static void prueba(int op, int mant, int ex, int casos)
{
   static const char *nom[4]={"suma","resta","mult","div"};
   MapsDv niv; MapsDimension dim;
   dim.cambiaNivelBasico(2); dim.cargaTamVar(mant); dim.creaBloque();
   niv=dim.devNivel();
   MapsVar a,b,c;
   rng=0x9E3779B97F4A7C15ULL;                   // mismos casos a todo ancho
   a.creaFlot(niv,mant,ex); b.creaFlot(niv,mant,ex); c.creaFlot(niv,mant,ex);
   for(int i=0;i<casos;i++){
     double va,vb;
     switch(i){
       case 0: va=1.5;        vb=-0.25;        break;
       case 1: va=1000.125;   vb=0.0009765625; break;   // exponentes muy distintos
       case 2: va=1.0000305;  vb=-1.0;         break;   // cancelacion
       case 3: va=-3.75;      vb=-7.5;         break;
       case 4: va=0.5;        vb=0.5;          break;
       case 5: va=12345.678;  vb=-12345.677;   break;
       default:{
         va=std::ldexp((double)(rnd()%1000000)/1000000.0+0.5,(int)(rnd()%41)-20);
         vb=std::ldexp((double)(rnd()%1000000)/1000000.0+0.5,(int)(rnd()%41)-20);
         if(rnd()&1) va=-va;
         if(rnd()&1) vb=-vb;
       }
     }
     a=va; b=vb; c=0;
     int t0=map_g.clock_1;
     switch(op){ case 0: c=a+b; break; case 1: c=a-b; break; case 2: c=a*b; break; default: c=a/b; }
     int t1=map_g.clock_1;
     printf("%s %d %d %.17g %.17g %.17g %d\n",nom[op],mant,i,va,vb,(double)c.lee(0),t1-t0);
   }
}
int main(int argc,char**argv)
{
   MAPS_inicializa_el_sistema(1<<24);
   int op = !strcmp(argv[1],"suma")?0 : !strcmp(argv[1],"resta")?1 : !strcmp(argv[1],"mult")?2 : 3;
   int casos=atoi(argv[2]), ex=atoi(argv[3]);
   for(int i=4;i<argc;i++) prueba(op,atoi(argv[i]),ex,casos);
   MAPS_finaliza_el_sistema();
   return 0;
}
