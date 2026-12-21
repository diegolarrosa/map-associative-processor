/*
  PRUEBA FUNCIONES DEL ARCHIVO " maputil.c"

  Funciones:


  FECHA: 04-12-2004
  CREADOR: DIEGO GERARDO LARROSA
*/

//#define _LEE_DATO_DISTRIBUIDO_ 0 // auxiliar hasta definir funci¢n

/**************************************************************************
                   Lectura y escritura aleatoria
**************************************************************************/

/* Anula las funciones de lectura y escritura en serie definidas
en 'maputil.c' */
#define DEFINE_FUNCIONES_UTILES_ALEATORIAS_MAP
/*
// Escritura de un bit del bloque
int escribe_bit_MAP(MAP *map, int i, int q);
// Lee un bit del bloque
int lee_bit_MAP(MAP *map, int i);
// Lee un registro de las celdas, en toda la memoria
BYTE lee_registro_MAP( int dir);
// Escribe un registro de las celdas, en toda la memoria
int escribe_registro_MAP( int dir, BYTE q);
// Lee en el bloque "map"
BYTE lee_registro_bloque_MAP( MAP *map, int dir );
// Escribe en el bloque "map"
int escribe_registro_bloque_MAP( MAP *map, int dir, BYTE q);
// Copia todas las celdas de la palabra del bloque 'map1', en la palabra
//del bloque 'map2'.
int copia_palabra_MAP(MAP *map1, MAP *map2, int i1, int i2);
*/


//Cambia la configuraci¢n
//#include "cmap_01.h"
#include "cmap_02.h"

#include<map/map2.c>
#include "map/ap/mapext.c"

#include "map/ap/mapadm.c"
#include "map/ap/mapfap.c"
#include "map/ap/mapasig.c"
#include "map/ap/maputil.c"

#include "map/ap/maptabla.c"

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
   printf("Nß de inst:%6d",vg_numero_de_instruccion);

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


#define MAXIMA_CANTIDAD_DE_DATOS 32

// Escritura de un bit del bloque
int escribe_bit_MAP(MAP *map, int i, int q)
{
   int j,k;
   CELDA cl;

   j = i/CANTIDAD_DE_BITS_MAP;
   k = i%CANTIDAD_DE_BITS_MAP;
   cl = lee_bloque_MAP(map,j);
   if(q) escribe_bloque_MAP(map, j, cl|(1<<k)); // escribe uno
   else  escribe_bloque_MAP(map, j, cl&(~(1<<k))); // escribe cero

   return 0;
}

// Lee un bit del bloque
int lee_bit_MAP(MAP *map, int i)
{
   int j,k;
   CELDA cl;

   j = i/CANTIDAD_DE_BITS_MAP;
   k = i%CANTIDAD_DE_BITS_MAP;
   cl = lee_bloque_MAP(map,j);
   if(cl&(1<<k)) return 1;
   else          return 0;
}

// Lee un registro de las celdas, en toda la memoria
BYTE lee_registro_MAP( int dir)
{
   if( (dir>=0)&&(dir<map_g.tam) )
     return map_g.p[dir].q;

   return 0;
}

// Escribe un registro de las celdas, en toda la memoria
int escribe_registro_MAP( int dir, BYTE q)
{
   if( (dir>=0)&&(dir<map_g.tam) )
     {
      map_g.p[dir].q=q;
      return 0;
     }
   return 1;
}

// Lee en el bloque "map"
BYTE lee_registro_bloque_MAP( MAP *map, int dir )
{
   int i;

   i=dir+map->i_b_i;
   if(i<map->i_b_s)  return lee_registro_MAP( i);

   return 0;
}

// Escribe en el bloque "map"
int escribe_registro_bloque_MAP( MAP *map, int dir, BYTE q)
{
   int i;

   map_g.clock_4++;
   i=dir+map->i_b_i;
   if(i<map->i_b_s)
     {
      if( escribe_registro_MAP( i, q)) return 1;
      return 0;
     }
   return 1;
}

/* Copia todas las celdas de la palabra del bloque 'map1', en la palabra
del bloque 'map2'. */
int copia_palabra_MAP(MAP *map1, MAP *map2, int i1, int i2)
{
   int i;
   CELDA c;
   BYTE q;

   if(map1->patron!=map2->patron){
    //fprintf(stderr,"\nERROR: los bloques tienen distito formato");
    return 1;
   }
   if(i1>=map1->bloque){
    //fprintf(stderr,"\nERROR: desborde del Ìndice de map1");
    return 1;
   }
   if(i2>=map2->bloque){
    //fprintf(stderr,"\nERROR: desborde del Ìndice de map2");
    return 1;
   }

   for(i=0;i<map1->patron;i++){
    c=lee_bloque_MAP(map2,i2*map2->t_p_2+i);
    escribe_bloque_MAP(map1,i1*map1->t_p_2+i,c);
    q=lee_registro_bloque_MAP(map2,i2*map2->t_p_2+i);
    escribe_registro_bloque_MAP(map1,i1*map1->t_p_2+i,q);
   }

   return 0;
}









/**************************************************/



/* Asigna un n£mero entero de 32 bits en 'a' que puede tener
cualquier tama§o */
int _MAP_asigna_entero32(MAP *map,   // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // destino del n£mero
        int numero)              // entrada
{
   int tam;
   int n,signo,i;

   tam=a->tam;
   if(a->tipo==MAP_COMPLEMENTO_A_DOS){
    n=numero;
   }
   else if(a->tipo==MAP_COMPLEMENTO_A_UNO){
    if(numero<0){//pasaje de complemento a dos a complemento a uno
     if(numero==0x80000000) n=numero;//correcci¢n por diferencia m°nima
     else n=numero-1;
    }
   }

   if(0x80000000&n) signo=1;//negativo
   else             signo=0;//positivo
   MAP_escribe(map,spc_dato,spc_dir,a,signo);
   for(i=0;i<tam;i++){
    if(i<32) MAP_escribe_un_bit_ss(map,spc_dato,spc_dir,a,i,n&(1<<i));
    else break;
   }

   return 0;
}

/* Asigna un n£mero entero de 64 bits en 'a' que puede tener
cualquier tama§o */
int _MAP_asigna_entero64(MAP *map,   // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // destino del n£mero
        long long int numero)    // entrada
{
   int tam;
   long long int n,i;
   int q,signo;

   tam=a->tam;
   if(a->tipo==MAP_COMPLEMENTO_A_DOS){
    n=numero;
   }
   else if(a->tipo==MAP_COMPLEMENTO_A_UNO){
    if(numero<0LL){//pasaje de complemento a dos a complemento a uno
     if(numero==0x8000000000000000LL) n=numero;//correcci¢n por diferencia m°nima
     else n=numero-1LL;
    }
    else{
     n=numero;
    }
   }

   if(0x8000000000000000LL&n) signo=1;//negativo
   else                       signo=0;//positivo
   MAP_escribe(map,spc_dato,spc_dir,a,signo);
   for(i=0;i<tam;i++){
    if(i<64){
     if(n&(1LL<<i)) q=1;
     else           q=0;
     MAP_escribe_un_bit_ss(map,spc_dato,spc_dir,a,i,q);
    }
    else break;
   }

   return 0;
}

/* Funci¢n de conversi¢n de n£meros de punto flotante a punto fijo */
int _MAP_convierte_punto_flotante_en_punto_fijo_de_128_bits(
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

/* Asigna un n£mero flotante de 64 bits en 'a' que puede tener
cualquier tama§o */
int _MAP_asigna_flotante128(MAP *map,   // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // destino del n£mero
        long double numero)      // entrada
{
   int tam,coma;
   long long int n,signo,i,j;
   unsigned long long int pe,pf;
   int q;

   tam=a->tam; coma=a->coma;

   MAP_convierte_punto_flotante_en_punto_fijo_de_128_bits(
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

   MAP_escribe(map,spc_dato,spc_dir,a,signo);
   for(i=coma-1,j=63;i>=0;i--,j--){//parte fraccionaria
    if(j>=0){
     if(pf&(1LL<<j)) q=1;
     else            q=0;
     MAP_escribe_un_bit_ss(map,spc_dato,spc_dir,a,i,q);
    }
    else break;
   }
   for(i=0;i<(tam-coma);i++){//parte entera
    if(i<64){
     if(pe&(1LL<<i)) q=1;
     else            q=0;
     MAP_escribe_un_bit_ss(map,spc_dato,spc_dir,a,i+coma,q);
    }
    else break;
   }

   return 0;
}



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

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   MAP_inicializa_tabla();
   
   // tama§o del elemento de procesamiento
   tam_de_ep=256;
   tam_bit=32;
//   tam_de_ep=8192;
//   tam_bit=32;

   inicializa_datos(fd);

   //configuraci¢n para la multiplicaci¢n de 4 bits
   dto2=0x3;
   //configuraci¢n para la multiplicaci¢n de 8 bits
   dto2=0x7;
   //configuraci¢n para la multiplicaci¢n de 16 bits
   dto2=0xf;
   //configuraci¢n para la multiplicaci¢n de 32 bits
//   dto2=0x1f;
   //configuraci¢n para la multiplicaci¢n de 64 bits
//   dto2=0x3f;

//   dto2=0x3ff;

   tam=dto2+1;
   dto2<<=MAP_CONSTANTE_DE_DESPLAZAMIENTO+1;
   dto1=dto2|(dto2<<1);
   dir=0x0;// E
   dir1=CANTIDAD_DE_BITS_MAP;
   dir_mitad=dto1&(~(dto1>>1));

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++)
    fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   // fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;

   i=dir|dir1|dir_mitad|0;
   MAP_configura_dato_b(fd[0],dto2,0,/*tam>>1*/4);//a
   i=dir|dir_mitad|dir1|6;
   MAP_configura_dato_b(fd[1],dto2,i,0);//b

//   MAP_configura_dato_b(fd[0],dto2,dir|dir1,0);//a
//   MAP_configura_dato_b(fd[1],dto2,dir|dir_mitad|dir1,0);//b
//   MAP_configura_dato_b(fd[2],dto1,dir|0x1,(tam>>1)+(tam>>2));//s
   MAP_configura_dato_b(fd[2],dto1,dir|0x1,tam);//s
   
   MAP_configura_dato_b(fd[3],dto1,dir|0x0,0);//x1
   MAP_configura_dato_b(fd[4],dto1,dir|dir1|0x1,0);//x2
   MAP_configura_dato_b(fd[5],dto1,dir|0x2,0);//x3
   MAP_configura_dato_b(fd[6],dto1,dir|0x3,0);//x4
   MAP_configura_dato_b(fd[7],dto1,dir|0x4,0);//x5

   MAP_configura_dato_b(fd[8],dto1,dir|dir1|0x2,0);//x6
   MAP_configura_dato_b(fd[9],dto1,dir|dir1|0x3,0);//x7


   //--------- SIN - DISTRIBUCI‡N COMPLEJA --------------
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

   //--------------- PRUEBA FUNCIONES ------------------
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();

   for(i=0;i<10;i++){
    escribe_bit_MAP(map,i,1);
    let=muestra_valores_de_la_memoria_MAP();
    if(let==27) break;
    escribe_bit_MAP(map,i,0);
    let=muestra_valores_de_la_memoria_MAP();
    if(let==27) break;
    imprime_cadena(" Hecho!");
   }

   for(i=0;i<10;i++){
    escribe_registro_MAP(i,1);
    let=muestra_valores_de_la_memoria_MAP();
    if(let==27) break;
    escribe_registro_MAP(i,0);
    let=muestra_valores_de_la_memoria_MAP();
    if(let==27) break;
    imprime_cadena(" Hecho!");
   }

   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

