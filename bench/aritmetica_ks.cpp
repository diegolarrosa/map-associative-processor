/*
 * bench/aritmetica_ks.cpp — CARRIL EVOLUTIVO
 *
 * c = a OP b por la libreria de 2004, sobre muchos operandos. Se compila dos
 * veces —con la aritmetica de 2004 y con la de src/l1/— y se comparan las
 * salidas linea por linea (bench/compara_ks.sh): el resultado tiene que ser el
 * mismo en todos los casos, e igual a a OP b en el anfitrion.
 *
 * Casos por ancho: acarreos de punta a punta (-1+1, 2^k-1 + 1, cruces de
 * signo), ceros, el bit 0 de la primera instancia (fe de erratas de
 * EXP-SUMA-SIN-OR), y pseudoaleatorios con signo dentro de lo que un double
 * representa exacto. En la multiplicacion, operandos de la mitad de bits para
 * que el producto entre. En la division, a = b*q exacto (b distinto de cero),
 * para que el cociente se pueda comparar con el anfitrion sin depender de
 * como redondea la libreria.
 *
 * En la raiz, a = q*q con q >= 0, y se compara con q.
 *
 *   aritmetica_ks OP CASOS ANCHOS...      OP = suma | resta | mult | div | raiz
 * Salida: "op bits caso a b resultado ciclos", una linea por operacion.
 */
#include <cstdint>
#include <cmath>
#include <cstring>

static uint64_t rng=0x9E3779B97F4A7C15ULL;
static uint64_t rnd(){ rng^=rng<<13; rng^=rng>>7; rng^=rng<<17; return rng; }

static void prueba(int op, int bits, int casos)
{
   static const char *nom[5]={"suma","resta","mult","div","raiz"};
   MapsDv niv; MapsDimension dim;
   dim.cambiaNivelBasico(2); dim.cargaTamVar(bits); dim.creaBloque();
   niv=dim.devNivel();
   int tv=dim.devTamVar();
   MapsVar a,b,c;
   a.creaFijo(niv,tv,0); b.creaFijo(niv,tv,0); c.creaFijo(niv,tv,0);
   int e=(bits-2<50)?bits-2:50;                 // magnitud que el double representa exacto
   if(op>=2) e=(bits/2-2<25)?bits/2-2:25;       // producto (o a = b*q) dentro del ancho
   double M=std::ldexp(1.0,e);
   for(int i=0;i<casos;i++){
     double va,vb;
     switch(i){
       case 0: va=-1;  vb=1;  break;
       case 1: va=M-1; vb=1;  break;
       case 2: va=-M;  vb=M-1; break;
       case 3: va=0;   vb=0;  break;
       case 4: va=-1;  vb=-1; break;
       case 5: va=M/2; vb=-(M/2); break;
       case 6: va=1;   vb=0;  break;
       case 7: va=-M;  vb=1;  break;
       default:{
         double x=std::floor((double)(rnd()%(uint64_t)M)/2), y=std::floor((double)(rnd()%(uint64_t)M)/2);
         va=(rnd()&1)?-x:x; vb=(rnd()&1)?-y:y;
       }
     }
     if(op==4){ va=std::fabs(va); va=va*va; if(va>=std::ldexp(1.0,2*e)) va=4; vb=0; }   // a = q*q
     if(op==3){                                 // division exacta: a = b*q, b != 0
       if(vb==0) vb=(i&1)?-1:1;
       va=vb*std::floor(va/ (std::fabs(vb)>1?std::fabs(vb):1));
       if(std::fabs(va)>=std::ldexp(1.0,2*e)) va=vb;
     }
     a=va; b=vb; c=0;
     int t0=map_g.clock_1;
     switch(op){ case 0: c=a+b; break; case 1: c=a-b; break; case 2: c=a*b; break; case 3: c=a/b; break; default: c=a.sqrt(); }
     int t1=map_g.clock_1;
     printf("%s %d %d %.0f %.0f %.0f %d\n",nom[op],bits,i,va,vb,c.lee(0),t1-t0);
   }
}
int main(int argc,char**argv)
{
   MAPS_inicializa_el_sistema(1<<27);
   int op = !strcmp(argv[1],"suma")?0 : !strcmp(argv[1],"resta")?1 : !strcmp(argv[1],"mult")?2 : !strcmp(argv[1],"div")?3 : 4;
   int casos=atoi(argv[2]);
   for(int i=3;i<argc;i++) prueba(op,atoi(argv[i]),casos);
   MAPS_finaliza_el_sistema();
   return 0;
}
