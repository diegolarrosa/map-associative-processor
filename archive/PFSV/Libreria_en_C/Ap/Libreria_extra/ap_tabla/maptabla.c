/*****************************************************************************
         CREA TABLAS PRECALCULADAS,
         PARA ACELERAR LAS FUNCIONES
         DE SIMULACI‡N DE LA
         MEMORIA ASOCIATIVA


CREADOR: DIEGO GERARDO LARROSA
FECHA: 11-10-04
*****************************************************************************/
#ifndef   __MAPTABLA__
#define   __MAPTABLA__

#include<map/map2.c>
#include "map/ap/mapext.c"

#include "map/ap/mapfap.c"

#define UTILIZA_TABLA_DE_FORMATO_DE_DATO  1

/* variable global que contiene un arreglo de datos precalculados */
int *vg_tabla_formato_de_dato;

/* funci¢n que calcula la selecci¢n por patr¢n, con los bits de un 'int' */
/*
unsigned int calcula_seleccion_por_patron_int(int sp_dato, int _sp_dir)
{
   int i,j;
   int incremento_minimo;
   int sp_dir,t_p_2,salida;

   for(i=0,t_p_2=1;i<32;i++) if((sp_dato|_sp_dir)&(1<<i)) t_p_2=2<<i;

   incremento_minimo=1;
   for(i=0;i<32;i++){//busca el incremento m°nimo
    if(incremento_minimo>=t_p_2) break;
    if((sp_dato&(1<<i))==0) incremento_minimo=2<<i;
    else break;
   }

   sp_dir=_sp_dir;
   for(i=0;i<32;i++){//escribe 'cero' en sp_dir, en las posiciones de bits que posee
    //'uno' el sp_dato
    if((1<<i)<t_p_2){ if(sp_dato&(1<<i)) sp_dir&=~(1<<i);}
    else break;
   }

   salida=0;
   //recorre la palabra
   j=0;
   for(i=sp_dir;i<t_p_2;i+=incremento_minimo){
    if((sp_dato|sp_dir)!=(sp_dato|i)) continue;
    escribe_bit_de_int(i,&salida,1);
    j++;
   }

   return salida;
}
*/

int calcula_tam_de_dato(unsigned int dto, unsigned int dir)
{
   int i,t_p_2;
   
   for(i=0,t_p_2=1;i<32;i++) if((dto|dir)&(1<<i)) t_p_2=2<<i;

   return t_p_2;
}

int MAP_inicializa_tabla()
{
   int i,tam,primer_uno;
   int mascara,n_elem_tabla;
   int sp_dato,sp_dir;

   n_elem_tabla=CANTIDAD_DE_BITS_MAP*CANTIDAD_DE_BITS_MAP;
   vg_tabla_formato_de_dato=calloc(sizeof(int),n_elem_tabla+1);
   mascara=MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO|
           (MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO<<
            MAP_CONSTANTE_DE_DESPLAZAMIENTO);
   for(i=0;i<n_elem_tabla;i++){
    sp_dato=i&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO;
    sp_dir=(i>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)&
           MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO;
    tam=calcula_tam_de_dato(sp_dato,sp_dir);
    primer_uno=MAP_primer_uno_de_dato(sp_dato);
    vg_tabla_formato_de_dato[i]=
     MAP_calcula_seleccion_por_patron_int(sp_dato,sp_dir,tam,primer_uno);
   }

   return 0;
}

#define PRUEBA_FUNCION_calcula_seleccion_por_patron_int

/////////////////////////////////////////////////////////////////////////////
#ifdef PRUEBA_FUNCION_calcula_seleccion_por_patron_int

#include "map/ap/mapadm.c"
#include "map/ap/maputil.c"

#include "f_pfsv.c"

int escribe_bit_de_int(int i, int *dato, int q)
{
   int q1;

   if(q) *dato|=1<<i;// escribe uno
   else  *dato&=~(1<<i);// escribe cero

   return 0;
}

//cuenta instrucciones
int vg_numero_de_instruccion;

int imprime_cadena(const char *cad);

int cambia_instruccion(int a,int b,int c,int d,int e,int f)
{
   vg_instr->codigo_de_operacion=a;
   vg_instr->codigo_de_salto=b;
   vg_instr->d=c;
   vg_instr->m=d;
   vg_instr->dato_patron=e;
   vg_instr->dir_patron=f;
}

int v_g_controla_instruccion=1;

int _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f)
{
   char let;
   
   F_MAP(map, a,b,c,d,e,f);
   cambia_instruccion(a,b,c,d,e,f);

   vg_numero_de_instruccion++;
   //imprime_cadena("                                    ");
   gotoxy(47,5);
   printf("Nß de inst:%6d",vg_numero_de_instruccion);

   if(v_g_controla_instruccion){
    let=muestra_valores_de_la_memoria_MAP();
    if(let==27) v_g_controla_instruccion=0;
   }
}


#define NUMERO_HORIZONTAL  66

int imprime_cuadro()
{
   int i;

   for(i=0;i<32;i++){
    gotoxy(NUMERO_HORIZONTAL-i*2,2);
    if(i%4) cprintf("-");
    gotoxy(NUMERO_HORIZONTAL-i*2,4);
    if(i%4) cprintf("-");
   }
   
   return 0;
}

int imprime_int(unsigned int n)
{
   int i;

   for(i=0;i<32;i++){
    gotoxy(NUMERO_HORIZONTAL-i*2,3);
    if(n&(1<<i)) cprintf("€");
    else         cprintf("");
   }
   gotoxy(4,6);
   cprintf("N£mero = %d",n);
   
   return 0;
}

int main()
{
   int i,tam,primer_uno;
   unsigned int dto;
   int aux;
   char c;
   
   imprime_cuadro();
   c='0';
   dto=10;
   for(i=0;(i<32)&&(c!=27);i++){
    tam=calcula_tam_de_dato(dto,i);
    primer_uno=MAP_primer_uno_de_dato(dto);
    aux=MAP_calcula_seleccion_por_patron_int(dto,i,tam,primer_uno);
    clrscr();
    imprime_int(aux);
    c=getch();
   }

   return 0;
}
#endif

#endif

