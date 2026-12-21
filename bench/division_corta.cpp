/*
 * bench/division_corta.cpp — CARRIL EVOLUTIVO
 *
 * c = a / b con b entero de pocos bits, por la libreria de 2004. El programa
 * declara la cota (MAPK_divisor_corto_bits = d); compilado con src/l1/ eso
 * activa la division corta, compilado con la libreria de 2004 no hace nada.
 * bench/compara_division_corta.sh compila las dos y compara: el resultado
 * tiene que ser el mismo.
 *
 *   division_corta D COMA_DESDE_ARRIBA CASOS ANCHOS...
 *     D: bits del divisor; la coma queda en ancho - COMA_DESDE_ARRIBA
 * Salida: "bits caso a b resultado ciclos digitos", una linea por division; digitos es
 * el valor completo (imprimeDcb), para comparar bit a bit y no solo el double.
 */
#include <cstdint>
#include <cmath>
#include <cstring>
#include <unistd.h>

extern "C" { extern int MAPK_divisor_corto_bits __attribute__((weak)); }
static void declara(int d){ if(&MAPK_divisor_corto_bits) MAPK_divisor_corto_bits=d; }

/* el valor completo de v, en decimal, sin espacios */
static void completo(MapsVar &v, char *out, size_t n)
{
   fflush(stdout);
   FILE *tmp=tmpfile(); int fd=dup(fileno(stdout)); dup2(fileno(tmp),fileno(stdout));
   v.imprimeDcb(); fflush(stdout); dup2(fd,fileno(stdout)); close(fd);
   rewind(tmp); size_t nb=fread(out,1,n-1,tmp); out[nb]=0; fclose(tmp);
   char *w=out; for(char *r=out;*r;r++) if(*r!=' '&&*r!='\n'&&*r!='\r') *w++=*r; *w=0;
}

static uint64_t rng=0x9E3779B97F4A7C15ULL;
static uint64_t rnd(){ rng^=rng<<13; rng^=rng>>7; rng^=rng<<17; return rng; }

static void prueba(int bits, int d, int desde_arriba, int casos)
{
   MapsDv niv; MapsDimension dim;
   dim.cambiaNivelBasico(2); dim.cargaTamVar(bits); dim.creaBloque();
   niv=dim.devNivel();
   int tv=dim.devTamVar(), coma=tv-desde_arriba;
   MapsVar a,b,c;
   a.creaFijo(niv,tv,coma); b.creaFijo(niv,tv,coma); c.creaFijo(niv,tv,coma);
   rng=0x9E3779B97F4A7C15ULL;
   for(int i=0;i<casos;i++){
     double va, vb;
     switch(i){
       case 0: va=1;           vb=1; break;
       case 1: va=0;           vb=3; break;
       case 2: va=1000.75;     vb=27; break;
       case 3: va=std::ldexp(1.0,20)-std::ldexp(1.0,-20); vb=(double)((1u<<d)-1); break;
       case 4: va=-1000.75;    vb=27; break;
       case 5: va=1000.75;     vb=-27; break;
       case 6: va=-1000.75;    vb=-27; break;
       case 7: va=-1;          vb=3; break;
       default:
         va=std::ldexp((double)(rnd()%1000000000ULL),-(int)(rnd()%20));
         vb=(double)(1+rnd()%((1u<<d)-1));
         if(rnd()&1) va=-va;
         if(rnd()&1) vb=-vb;
     }
     a=va; b=vb; c=0;
     declara(d);
     int t0=map_g.clock_1;
     c=a/b;
     int t1=map_g.clock_1;
     declara(0);
     static char dig[16384]; completo(c,dig,sizeof dig);
     printf("%d %d %.17g %.0f %.17g %d %s\n",bits,i,va,vb,(double)c.lee(0),t1-t0,dig);
   }
}

int main(int argc,char**argv)
{
   if(argc<5){ fprintf(stderr,"uso: %s D COMA_DESDE_ARRIBA CASOS ANCHOS...\n",argv[0]); return 1; }
   MAPS_inicializa_el_sistema(1<<26);
   int d=atoi(argv[1]), arriba=atoi(argv[2]), casos=atoi(argv[3]);
   for(int i=4;i<argc;i++) prueba(atoi(argv[i]),d,arriba,casos);
   MAPS_finaliza_el_sistema();
   return 0;
}
