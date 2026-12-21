/*
 * tools/demanda/ganchos.c — CARRIL EVOLUTIVO
 *
 * Con -finstrument-functions sobre la libreria (unity.c), reparte clock_1 por
 * la llamada de la capa C++ a la libreria: la primera funcion en entrar, a
 * profundidad 0. tools/demanda/patch.py envuelve las MAP_S_*_n para que esa
 * llamada anote su forma (dem_forma: nombre y formatos de los operandos).
 *
 * DEMANDA_VENTANA="c0 c1": solo cuenta las llamadas que empiezan y terminan
 * dentro de [c0, c1] de clock_1 (el tramo que mide el programa).
 * Al salir escribe en DEMANDA_OUT una linea por (funcion, forma, costo):
 *     <direccion relativa a f_MAP> <ciclos de la llamada> <llamadas> <forma>
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define DEM_MAX 200000
static struct { intptr_t f; int c; long n; char *forma; } dem_t[DEM_MAX];
static int dem_n, dem_c0, dem_listo, dem_v0=-1, dem_v1;
int dem_prof;
static intptr_t dem_f0;
static char dem_forma[512]; static int dem_lf;

#define NI __attribute__((no_instrument_function))
extern int MAPK_divisor_corto_bits __attribute__((weak));   /* src/l1/mapk_division.c */
void dem_ini(const char *n) NI;
void dem_ini(const char *n)
{
   dem_lf=snprintf(dem_forma,sizeof dem_forma,"%s",n);
   if(&MAPK_divisor_corto_bits && MAPK_divisor_corto_bits)      /* division corta declarada */
     dem_lf+=snprintf(dem_forma+dem_lf,sizeof dem_forma-dem_lf," corta%d",MAPK_divisor_corto_bits);
}
void dem_txt(const char *t) NI;
void dem_txt(const char *t){ if(dem_lf<500) dem_lf+=snprintf(dem_forma+dem_lf,sizeof dem_forma-dem_lf," %s",t); }
void dem_int(long v) NI;
void dem_int(long v){ char b[32]; snprintf(b,sizeof b,"i%ld",v); dem_txt(b); }
void dem_dato(MAP_S_DATO *x) NI;
void dem_dato(MAP_S_DATO *x)
{
   char b[64];
   if(!x) snprintf(b,sizeof b,"-");
   else if((x->rr&MAP_S_PUNTO_FLOTANTE) && x->mantisa && x->exponente)
     snprintf(b,sizeof b,"f%d.%d",x->mantisa->tam,x->exponente->tam);
   else if(x->d) snprintf(b,sizeof b,"%d.%d",x->d->tam,x->d->coma);
   else snprintf(b,sizeof b,"?");
   dem_txt(b);
}

static void dem_vuelca(void) NI;
static void dem_vuelca(void)
{
   const char *p = getenv("DEMANDA_OUT"); FILE *o; int i;
   if(!p) return;
   o = fopen(p, "w"); if(!o) return;
   for(i=0;i<dem_n;i++) fprintf(o, "%ld %d %ld %s\n", (long)dem_t[i].f, dem_t[i].c, dem_t[i].n, dem_t[i].forma);
   fclose(o);
}

void __cyg_profile_func_enter(void *fn, void *sitio) NI;
void __cyg_profile_func_enter(void *fn, void *sitio)
{
   (void)sitio;
   if(!dem_listo){
     const char *v=getenv("DEMANDA_VENTANA");
     dem_listo=1; atexit(dem_vuelca);
     if(v) sscanf(v,"%d %d",&dem_v0,&dem_v1);
   }
   if(dem_prof++==0){
     dem_f0=(intptr_t)fn-(intptr_t)(void*)f_MAP; dem_c0=map_g.clock_1;
     dem_forma[0]=0; dem_lf=0;
   }
}

void __cyg_profile_func_exit(void *fn, void *sitio) NI;
void __cyg_profile_func_exit(void *fn, void *sitio)
{
   int i, c;
   (void)fn; (void)sitio;
   if(--dem_prof!=0) return;
   c=map_g.clock_1-dem_c0;
   if(c==0) return;
   if(dem_v0>=0 && (dem_c0<dem_v0 || map_g.clock_1>dem_v1)) return;
   for(i=0;i<dem_n;i++)
     if(dem_t[i].f==dem_f0 && dem_t[i].c==c && !strcmp(dem_t[i].forma,dem_forma)){ dem_t[i].n++; return; }
   if(dem_n<DEM_MAX){ dem_t[dem_n].f=dem_f0; dem_t[dem_n].c=c; dem_t[dem_n].n=1; dem_t[dem_n].forma=strdup(dem_forma); dem_n++; }
}
