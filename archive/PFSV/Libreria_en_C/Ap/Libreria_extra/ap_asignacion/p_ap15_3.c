
/*
  PRUEBA FUNCIONES DEL ARCHIVO " mapasig.c"

  Funciones:
  ---------
-  de asignaci¢n


  FECHA: 02-12-2004
  CREADOR: DIEGO GERARDO LARROSA
*/


/*******************************************************************************
                         AritmÇtica
*******************************************************************************/

/* Anula las funciones de asignaci¢n de n£meros definidas en 'mapasig.c' */
#define DEFINE_FUNCIONES_DE_ASIGNACION_MAP



//Cambia la configuraci¢n
//#include "cmap_01.h"
#include "cmap_02.h"

#include<map/map2.c>
#include "map/ap/mapext.c"

#include "map/ap/mapadm.c"
#include "map/ap/mapfap.c"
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


/**************************************************/


/***************************************************
          Desarrollo previo de "mapfap.c"

          Funciones de manipulaci¢n de bits
          *************************************
*/



/* Incremento y decremento */

/*
MAP: funci¢n para la memoria asociativa

O;   funci¢n que posee un algoritmo que funciona s¢lo si los datos est†n
  ordenados verticalmente

 ORDEN VERTICAL:
 -------------------
 | € € € € € € € € | --> dato 1, primera fila
 |                 |
 | € € € € € € € € | --> dato 2, segunda fila
 |                 |
 | € € € € € € € € | --> dato 3, tercera fila
 -------------------
 
-----------------------------------------------------------------------

L:   Funciona s¢lo si los datos est†n alineados, no tienen m†s de un
  bit por celda
                                  ⁄--> celda 2
                                  ≥ ⁄--> celda 1
 --------------------------------------
 | € € € ∞  € € € ∞  € € € ∞  € € € ∞ | ---> primer bit de cada celda
 |                                    |
 | € € € €  € € € €  € € € €  € € € € |
 |                                    |
 | € € € €  € € € €  € € € €  € € € € |
 |                                    |
 | € € € €  € € € €  € € € €  € € € € |
 --------------------------------------

-----------------------------------------------------------------------

U:   Funciona s¢lo si los datos est†n separados uniformemente

SEPARACI‡N UNIFORME:
                              4 celdas
          <------> <------> <------>
 --------------------------------------
 | € € € ∞  € € € ∞  € € € ∞  € € € ∞ |
 |                                    |
 --------------------------------------

SEPARACI‡N NO UNIFORME:
                              3 celdas
                            <----> ⁄--> 1 celda
 --------------------------------------
 | € € ∞ ∞  € € ∞ ∞  € € ∞ ∞  € € ∞ ∞ |
 |                                    |
 --------------------------------------
 
-----------------------------------------------------------------------

E:   Funciona s¢lo si los datos est†n ubicados en la primer celda

UBICACI‡N ESPECIAL:
                   posici¢n = 4 x 2 = 8
                  ≥                  posici¢n = 4 x 0 = 0
                                   
 --------------------------------------
 | € € € ∞  € € € ∞  € € € ∞  € € € ∞ |
 |                                    |
 --------------------------------------

UBICACI‡N NO ESPECIAL:
                 posici¢n = 4 x 2 + 1 = 9
                ≥                  posici¢n = 4 x 0 + 1 = 1
                                 
 --------------------------------------
 | € € ∞ €  € € ∞ €  € € ∞ €  € € ∞ € |
 |                                    |
 --------------------------------------

-----------------------------------------------------------------------

I:   Funciona s¢lo si los datos est†n ubicados en la £ltima celda

UBICACI‡N ESPECIAL INVERSA:
             posici¢n = 4 x 2 + 3 = 11
            ≥                  posici¢n = 4 x 0 + 3 = 3
                             
 --------------------------------------
 | ∞ € € €  ∞ € € €  ∞ € € €  ∞ € € € |
 |                                    |
 --------------------------------------

UBICACI‡N NO ESPECIAL INVERSA:
                 posici¢n = 4 x 2 + 1 = 9
                ≥                  posici¢n = 4 x 0 + 1 = 1
                                 
 --------------------------------------
 | € € ∞ €  € € ∞ €  € € ∞ €  € € ∞ € |
 |                                    |
 --------------------------------------


-----------------------------------------------------------------------

S:   Funciona s¢lo si los datos est†n separados por m†s de una celda

SEPARACI‡N DE DOS CELDAS:
                               2 celdas
      <-> <-> <-> <-> <-> <-> <->
 -----------------------------------
 | € ∞ € ∞ € ∞ € ∞ € ∞ € ∞ € ∞ € ∞ |
 |                                 |
 -----------------------------------

SEPARACI‡N DE CUATRO CELDAS:
                               4 celdas
          <-----> <-----> <----->
 -----------------------------------
 | € € € ∞ € € € ∞ € € € ∞ € € € ∞ |
 |                                 |
 -----------------------------------
*/


//DE COMPLEMENTO A UNO A COMPLEMENTO A DOS
int _MAPOLUE_de_complemento_a_1_a_complemento_a_2(MAP *map,// puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcciÛn de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // operando en complemento a uno
        MAP_FORMATO_DE_DATO *r,  // resultado en complemento a dos
        MAP_FORMATO_DE_DATO *x1, // auxiliar 1
        MAP_FORMATO_DE_DATO *x2, // auxiliar 2
        int seleccion_de_proceso)
{
   int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6,m7;
   int i,j;
   int salto;
   int ultimo_bit,dto_completo;
   int primer_uno;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return -1;
   if(MAP_compara_formato_de_dato(a,x1)) return -1;
   if(MAP_compara_formato_de_dato(a,x2)) return -1;

   if(MAP_controla_uniforme_formato_de_dato(a)) return -2;

   if(a->tipo!=MAP_COMPLEMENTO_A_UNO) return -3;
   if(r->tipo!=MAP_COMPLEMENTO_A_DOS) return -3;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return -4;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=m2|m4;
   m6=m3|m4;
   m7=m2|m3|m4;

   ultimo_bit=dto1&(~(dto1>>1));
   dto_completo=(ultimo_bit<<1)-1;

   if(seleccion_de_proceso&MAP_SEL_P_INICIO){
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m7,dto,dir);
   }

   if(seleccion_de_proceso&MAP_SEL_P_MEDIO){
   //compara el £ltimo bit de 'a'
   _F_MAP(map,0,0,m1,m1,spc_dato,dir|dto1);
   if(dto_completo>dto1){
    //traslada la comparaci¢n al £ltimo bit de la palabra
    primer_uno=MAP_primer_uno_de_dato(spc_dato);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dto1,dir|dto_completo,spc_dato,primer_uno);
    _F_MAP(map,6,salto, 0,  0,spc_dato,dir|dto_completo);
   }
   //expansi¢n del £ltimo bit
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   //escribe
   _F_MAP(map,1,0,m6,m6,dto,dir);
   //copia 'a' en 'r'
   _F_MAP(map,0,0,m1,m1,dto,dir);
   _F_MAP(map,1,0,m2,m2,dto,dir);
   //incremento con saltos potencia de dos
   MAPLOUET3_incremento(map,spc_dato,spc_dir,r,x2,MAP_SEL_P_MEDIO);
   }

   if(seleccion_de_proceso&MAP_SEL_P_FIN){
   //fin de proceso
   _F_MAP(map,0,0,m3,m7,dto,dir);
   _F_MAP(map,1,0,m5,m5,dto,dir);

   _F_MAP(map,0,0,m3,m6,dto,dir);
   _F_MAP(map,1,0,m4,m5,dto,dir);
   }

   return 0;
}













/* Asigna un n£mero entero de 32 bits en 'a' que puede tener
cualquier tama§o */
int MAP_asigna_entero32(MAP *map,   // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // destino del n£mero
        int numero)              // entrada
{
   int tam,coma;
   int n,signo,i;

   tam=a->tam;
   coma=a->coma;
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
   for(i=0;i<(tam-coma);i++){//parte entera
    if(i<32) MAP_escribe_un_bit_ss(map,spc_dato,spc_dir,a,i+coma,n&(1<<i));
    else break;
   }

   return 0;
}

/* Asigna un n£mero entero de 64 bits en 'a' que puede tener
cualquier tama§o */
int MAP_asigna_entero64(MAP *map,   // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // destino del n£mero
        long long int numero)    // entrada
{
   int tam,coma;
   long long int n,i;
   int q,signo;

   tam=a->tam;
   coma=a->coma;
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
   for(i=0;i<(tam-coma);i++){//parte entera
    if(i<64){
     if(n&(1LL<<i)) q=1;
     else           q=0;
     MAP_escribe_un_bit_ss(map,spc_dato,spc_dir,a,i+coma,q);
    }
    else break;
   }

   return 0;
}

/* Funci¢n de conversi¢n de n£meros de punto flotante a punto fijo */
int MAP_convierte_punto_flotante_en_punto_fijo_de_128_bits(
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
int MAP_asigna_flotante128(MAP *map,   // puntero del bloque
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
   MAP_asigna_flotante128_en_serie(map,j,sp_dir,a,
         10003330011.0011221);
//   convierte_punto_flotante_en_punto_fijo_64_bits(a,d);
//   escribe_dato_distribuido(map,spc_dato,spc_dir,a);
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

   
//   MAP_escribe_double(map,0,0,fd[0],14589.3336);//a
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],1489.3336);
//   MAP_escribe_double(map,0,0,fd[1],-1000);//b
   MAP_asigna_flotante128_en_serie(map,0,0,fd[1],-1000);

   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

/*****************************/

   /*********************************************/
   activa_proceso=MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN;
   /*********************************************/

/*
   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   vg_numero_de_instruccion=0;
   imprime_cadena(" MAP_asigna_entero32        ");
   //MAP_asigna_entero32(MAP *map,   // puntero del bloque
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // destino del n£mero
   //     int numero)
   i=MAP_asigna_entero32(map,0,0,fd[0],100155);
   imprime_cadena(" Fin de MAP_asigna_entero32  ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

//   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   v_g_controla_instruccion=1;
   imprime_cadena(" MAP_asigna_entero64        ");
   //MAP_asigna_entero64(MAP *map,   // puntero del bloque
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // destino del n£mero
   //     int numero)
   i=MAP_asigna_entero64(map,0,0,fd[0],1000100000203);
   imprime_cadena(" Fin de MAP_asigna_entero64  ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/


//   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++) fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
   vg_numero_de_instruccion=0;
   v_g_controla_instruccion=1;
   imprime_cadena(" MAP_asigna_flotante128        ");
   //MAP_asigna_flotante128(MAP *map,   // puntero del bloque
   //     unsigned int spc_dato,   // dato de la distribuci¢n compleja
   //     unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
   //     MAP_FORMATO_DE_DATO *a,  // destino del n£mero
   //     int numero)
   i=MAP_asigna_flotante128(map,0,0,fd[0],-1011.12);
   imprime_cadena(" Fin de MAP_asigna_flotante128  ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

