/*
  PRUEBA FUNCIONES DEL ARCHIVO " maputil.c"

  Funciones:


  FECHA: 04-12-2004
  CREADOR: DIEGO GERARDO LARROSA
*/

//#define _LEE_DATO_DISTRIBUIDO_ 0 // auxiliar hasta definir funci¢n


/**************************************************************************
                            MANEJO DE DATOS
**************************************************************************/

#define DEFINE_FUNCIONES_UTILES_DE_MANEJO_DE_DATOS_MAP
/*
int calcula_cantidad_de_bits_del_formato(struct MAP_FORMATO_DE_DATO *fd);
// Función de conversión de números en punto flotante a punto fijo
int convierte_punto_flotante_en_punto_fijo_64_bits(
      struct MAP_FORMATO_DE_DATO *fd,
      long double num);
// Función de conversión de números en punto fijo a punto flotante
long double convierte_punto_fijo_en_punto_flotante_64_bits(
              struct MAP_FORMATO_DE_DATO *fd);
int escribe_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                             struct MAP_FORMATO_DE_DATO *fd);
long double lee_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                                 struct MAP_FORMATO_DE_DATO *fd);
*/


//Cambia la configuraci¢n
//#include "cmap_01.h"
#include "cmap_02.h"

#include<map/map2.c>
#include "map/ap/mapext.c"

#include "map/ap/mapadm.c"
#include "map/ap/mapfap.c"
#include "map/ap/maputil.c"

#include "map/ap/maptabla.c"

long double  MAP_lee_flotante128_en_serie(MAP *map,   // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a);  // destino del n£mero

#include "f_pfsv.c"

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
   printf("N§ de inst:%6d",vg_numero_de_instruccion);

   if(v_g_controla_instruccion){
    let=muestra_valores_de_la_memoria_MAP();
    if(let==27) v_g_controla_instruccion=0;
   }
}




/***************************************************
          Desarrollo previo de "maputil.c"

          Funciones de utilidades de la memoria
          *************************************
*/

/* Escribe 'q', por medio del formato de dato, en serie */
int MAP_escribe_un_bit_en_serie(MAP *map, // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        unsigned int pos,        // selecciona la posici¢n del bit a escribir
        int q)                   // selecciona si se escribe uno o cero
{
   unsigned int dir;
   unsigned int inc_dir,i,j;

   MAP_incremento_de_dir(&inc_dir,a->dato_patron,pos);
   dir=a->dir_patron&(~a->dato_patron);
   dir=inc_dir|dir;

   i=indice*map->t_p_2*CANTIDAD_DE_BITS_MAP;
   j=spc_dir*CANTIDAD_DE_BITS_MAP;
   escribe_bit_MAP(map,i|j|dir,q);

   return 0;
}

/* Lee un bit en serie, por medio del formato de dato */
int MAP_lee_un_bit_en_serie(MAP *map, // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a leer
        unsigned int pos)        // selecciona la posici¢n del bit a leer
{
   unsigned int dir;
   unsigned int inc_dir,i,j;

   MAP_incremento_de_dir(&inc_dir,a->dato_patron,pos);
   dir=a->dir_patron&(~a->dato_patron);
   dir=inc_dir|dir;
   i=indice*map->t_p_2*CANTIDAD_DE_BITS_MAP;
   j=spc_dir*CANTIDAD_DE_BITS_MAP;
   
   return lee_bit_MAP(map,i|j|dir);
}

/* Funci¢n de conversi¢n de n£meros de punto flotante a punto fijo
fcopia: funci¢n copiada de:
   'MAP_convierte_punto_flotante_en_punto_fijo_de_128_bits'
*/
int MAP_convierte_punto_flotante_en_punto_fijo_de_128_bits_fcopia(
      long long int *signo,        // signo
      unsigned long long int *pe,  // parte entera
      unsigned long long int *pf,  // parte fraccionaria
      long double numero)          // n£mero en punto flotante
{
   long double x,parte_entera,parte_fraccionaria;

   if(numero>=0) {// N£mero positivo
    x=numero;
    *signo=0;
   }
   else {// N£mero negativo
    x=-numero;
    *signo=1;
   }
   *pe=x;
   parte_entera=*pe;
   parte_fraccionaria=x-parte_entera;
   *pf=(parte_fraccionaria*(long double)((unsigned long long int)(1LL)<<63))*
       (long double)2.0f;

   return 0;
}

/* Funci¢n de conversi¢n de n£meros de punto fijo a punto flotante
- los 128 bits son del punto fijo
*/
int MAP_convierte_punto_fijo_en_punto_flotante_de_128_bits(
      long long int signo,         // signo
      unsigned long long int pe,   // parte entera
      unsigned long long int pf,   // parte fraccionaria
      long double *numero)         // n£mero en punto flotante
{
   long double x;

   *numero=pe;
   x=((long double)((unsigned long long int)(1LL)<<63))*(long double)2.0f;
   x=(long double)pf/x;
   
   *numero+=x;
   if(signo) *numero=-(*numero);

   return 0;
}

/* Asigna un n£mero flotante de 128 bits en 'a', el cual que puede tener
cualquier tama¤o */
int MAP_asigna_flotante128_en_serie(MAP *map,   // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // destino del n£mero
        long double numero)      // entrada
{
   int tam,coma;
   long long int n,signo,i,j;
   unsigned long long int pe,pf;
   int q;

   tam=a->tam; coma=a->coma;

   MAP_convierte_punto_flotante_en_punto_fijo_de_128_bits_fcopia(
      &signo,&pe,&pf,numero);
   if(a->tipo==MAP_COMPLEMENTO_A_DOS){
    if(signo){//negativo
     pf=~pf; pe=~pe;
     if(pf==0xffffffffffffffffLL) pe++;
     pf++;
    }
   }
   else if(a->tipo==MAP_COMPLEMENTO_A_UNO){
    if(signo){//negativo
     pf=~pf; pe=~pe;
    }
   }

   for(i=coma-1,j=63;i>=0;i--,j--){//parte fraccionaria
    if(j>=0){
     if(pf&(1LL<<j)) q=1;
     else            q=0;
     MAP_escribe_un_bit_en_serie(map,indice,spc_dir,a,i,q);
    }
    else break;
   }
   for(i=0;i<(tam-coma);i++){//parte entera
    if(i<64){
     if(pe&(1LL<<i)) q=1;
     else            q=0;
     MAP_escribe_un_bit_en_serie(map,indice,spc_dir,a,i+coma,q);
    }
    else break;
   }

   return 0;
}

/* Lee un n£mero flotante de 128 bits de 'a' */
long double MAP_lee_flotante128_en_serie(MAP *map,   // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a)  // destino del n£mero
{
   int tam,coma;
   long long int n,signo,i,j;
   unsigned long long int pe,pf,masc,aux;
   int q;
   long double numero;

   tam=a->tam; coma=a->coma;

   //lee el bit de signo (£ltimo bit)
   signo=MAP_lee_un_bit_en_serie(map,indice,spc_dir,a,tam-1);
   if(signo){
    pe=pf=0xffffffffffffffffLL;
   }
   else{
    pe=pf=0;
   }

   for(i=coma-1,j=63;i>=0;i--,j--){//parte fraccionaria
    if(j>=0){
     q=MAP_lee_un_bit_en_serie(map,indice,spc_dir,a,i);
     if(q) pf|=1LL<<j;   //escribe uno
     else  pf&=~(1LL<<j);//escribe cero
    }
    else break;
   }
   for(i=0;i<(tam-coma);i++){//parte entera
    if(i<64){
     q=MAP_lee_un_bit_en_serie(map,indice,spc_dir,a,i+coma);
     if(q) pe|=1LL<<i;   //escribe uno
     else  pe&=~(1LL<<i);//escribe cero
    }
    else break;
   }

   if(a->tipo==MAP_COMPLEMENTO_A_DOS){
    if(signo){//negativo
     pf=~pf; pe=~pe;
     if(coma==0){
      pe++;
     }
     else{
      if((64-coma)>=0){
       aux=1LL<<(64-coma);// incremento
       masc=aux-1;
       if((pf|masc)==0xffffffffffffffffLL) pe++;
       pf+=aux;
      }
     }
    }
   }
   else if(a->tipo==MAP_COMPLEMENTO_A_UNO){
    if(signo){//negativo
     pf=~pf; pe=~pe;
    }
   }
   MAP_convierte_punto_fijo_en_punto_flotante_de_128_bits(
      signo,pe,pf,&numero);

   return numero;
}




/**************************************************/



/**************************************************/

/*
int MAP_escribe_double(MAP *map,
                       unsigned int spc_dato,
                       unsigned int spc_dir,
                       MAP_FORMATO_DE_DATO *a,
                       double d)
{
   convierte_punto_flotante_en_punto_fijo_64_bits(a,d);
   escribe_dato_distribuido(map,spc_dato,spc_dir,a);
}
*/

int imprime_cadena(const char *cad)
{
   gotoxy(1,5);
   printf("%s",cad);
}

int imprime_int(int dato, int x, int y)
{
   int i;

   for(i=0;i<32;i++){
    gotoxy(32+x-i,y);
    printf("%d",MAP_lee_bit_de_int(i,dato));
   }
   
   return 0;
}



int main(int *argc, char **argv)
{
   int i,j;
   char let,cad[256];
   long double a,b;
   unsigned int sp_dato,sp_dir;
   MAP *map;
   MAP_FORMATO_DE_DATO *fd[MAXIMA_CANTIDAD_DE_DATOS];
   INSTRUCCION_MAP _instr={
                           0,0,0,0,0,0,//instrucci¢n
                           NULL,
                           0,
                           NULL
                          };
   MAP_ELEMENTO_DE_PROCESAMIENTO ep;
   int elemento_1,elemento_2,elemento_3;
   int tam_de_ep,tam_bit;
   int dto,dir,dto1,dto2,dir1,dir_mitad;
   int activa_proceso,tam;
   int coma;
   unsigned long long int signo,pe,pf;
   long double numero;

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   MAP_inicializa_tabla();
   
   // tama¤o del elemento de procesamiento
   tam_de_ep=512;
   tam_bit=32;

   inicializa_datos(fd);


   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++)
    fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   // fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;

   dto1=0x3f;//  64 bits
   dto1=0x7f;// 128 bits
   coma=(dto1>>1)+1;
   dto1<<=MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=0;
   MAP_configura_dato_b(fd[0],dto1,dir|0x0,coma);
   MAP_configura_dato_b(fd[1],dto1,dir|0x1,0);
   MAP_configura_dato_b(fd[2],dto1,dir|0x2,0);
   
   MAP_configura_dato_b(fd[3],dto1,dir|0x3,0);
   MAP_configura_dato_b(fd[4],dto1,dir|0x4,0);
   MAP_configura_dato_b(fd[5],dto1,dir|0x5,0);
   MAP_configura_dato_b(fd[6],dto1,dir|0x6,0);
   MAP_configura_dato_b(fd[7],dto1,dir|0x7,0);


   //--------- SIN - DISTRIBUCIàN COMPLEJA --------------
   inicializa_dc_MAP(&ep,tam_de_ep);

   i=calcula_palabra_dc_MAP(&ep);

   clrscr();
   printf  (" DATOS DE MEMORIA:");
   printf("\n ----------------\n");
   printf("\n Cantidad de bits por celda: %d",CANTIDAD_DE_BITS_MAP);
   printf("\n Memoria disponible: %d",map_g.tam);
   getch();
   // Crea un bloque de 3 palabras
   map=asignar_MAP(3,i);
   if(map==NULL) {
    fprintf(stderr,"\nNo hay suficiente memoria asociativa");
    exit(1);
   }


   clrscr();
//   numero=10003330044855.0011;
   numero=10003330044.0011;
   MAP_convierte_punto_flotante_en_punto_fijo_de_128_bits_fcopia(
       &signo,&pe,&pf,numero);
   MAP_convierte_punto_fijo_en_punto_flotante_de_128_bits(
      signo,pe,pf,&numero);
   printf("\nnumero:%f",(double) numero);
   printf("\ncoma:%d",coma);
   getch();

   //--------------- PRUEBA FUNCIONES ------------------
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
   i=0;
   j=0;
   sp_dir=0;
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[i],-1011.222);
//   escribe_dato_distribuido(map,j,sp_dir,fd[i]);
   MAP_asigna_flotante128_en_serie(map,j,sp_dir,fd[0],
         10003330011.0011221);
   imprime_cadena(" Hecho!");
   muestra_valores_de_la_memoria_MAP();

   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

