/*
  PRUEBA FUNCIONES DEL ARCHIVO " mapfap.c"

  Funciones:
  ---------

- AritmÈtica:


- Funciones matem·ticas:


- Funciones para la comparaciÛn:


- Complemento:


- Incremento y decremento:


- ConversiÛn:


- ManipulaciÛn de bits:


- Operaciones booleanas:



  FECHA: 28-07-2004
  CREADOR: DIEGO GERARDO LARROSA
*/


/* Anula las funciones de manipulaciÛn de bits definidas en 'mapfap' */
#define DEFINE_FUNCIONES_DE_MANIPULACION_DE_BITS_MAP


//Cambia la configuraci¢n
//#include "cmap_01.h"
#include "cmap_01.h"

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

int _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f)
{
   F_MAP(map, a,b,c,d,e,f);
   cambia_instruccion(a,b,c,d,e,f);

   vg_numero_de_instruccion++;
   imprime_cadena("                                    ");
   printf("Nß de instr:%5d",vg_numero_de_instruccion);

   muestra_valores_de_la_memoria_MAP();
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

E:   Funciona s¢lo si los datos est†n ubicados en correspondencia con
  su tama§o

UBICACI‡N ESPECIAL:
             dato de 4 celdas, posici¢n = 4 x 2 = 8
                               dato de 4 celdas, posici¢n = 4 x 0 = 0
            <----->           <----->
 --------------------------------------
 | € € € €  ∞ ∞ ∞ ∞  € € € €  ∞ ∞ ∞ ∞ |
 |                                    |
 --------------------------------------
*/




// T3: con saltos potencia de dos
int _MAPLOUT3_incremento(MAP *map,     // puntero del bloque
        unsigned int spc_dato,        // dato de la distribuci¢n compleja
        unsigned int spc_dir,         // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,       // operando
        MAP_FORMATO_DE_DATO *x1)      // auxiliar 1
{
   int dto1,dir1,dto,dir,m1,m2,m3;
   int dto_izq1,dto_izq,dir_izq,dir_izq2;
   int dto_aux,dir_aux;
   int i,j;
   int aux,anterior,dif;
   int inc_dir;//variable de incremento de direcci¢n, de la selecci¢n por patr¢n
   int t_p_2,salto;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,x1)) return -1;

   if(MAP_controla_uniforme_formato_de_dato(a)) return -2;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=m1|m2;
   //desplaza un bit a la izquierda a la selecci¢n por patr¢n, sin
   //aumentar los bits de la izquierda. Pone cero el bit que posee uno
   //y que se encuentra a la derecha
   dto_izq1=dto1&(dto1<<1);
   dir_izq=dto1&(~dto_izq1);
   dto_izq=dto_izq1|spc_dato;
   
   dir_izq2=dir_izq<<1;

   t_p_2=a->tam;

   //borra auxiliar (con unos)
//   _F_MAP(map,0,0, 0,  0,dto,dir);
//   _F_MAP(map,1,0,m2, m2,dto,dir);

   //desplaza un bit a la izquierda en x1
   _F_MAP(map,0,0, m1, m1,dto_izq,dir);
   j=0;
#if UN_SALTO_EN_CASCADA_MAP == 1
   j++;
   while(dir_izq>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,0, m1, m3,dto_izq,dir|dir_izq);

   j++;
   while(dir_izq2>j){
    _F_MAP(map,6,0, 0, 0,dto_izq,dir|j);
    j++;
   }
   _F_MAP(map,7,0,  0, m2,dto_izq,dir|dir_izq2);
   //traslado de uno
   i=2;
   dir_aux=dir_izq2;
   while(t_p_2>=(1<<(i+1))){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    j++;
    while(dir_aux>j){
     _F_MAP(map,6,0, 0, 0,spc_dato|dto_aux,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    i++;
   }
   //borra el primer bit
   _F_MAP(map,0,0,  0,  0,spc_dato,dir);
   _F_MAP(map,1,0,  0, m2,spc_dato,dir);
   //traslado de uno, proceso inverso
   i--;
   while(i>=1){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir);
    j=0;
    dir_aux=dir_aux>>1;
    j++;
    while(dir_aux>j){
     _F_MAP(map,6,0, 0, 0,spc_dato|dto_aux,dir|j);
     j++;
    }
    _F_MAP(map,7,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    i--;
   }
#else
   //primer desplazamiento
   salto=MAP_recorrido_con_salto(map,j,dir_izq,dto_izq,dir);
   _F_MAP(map,7,salto,  0, m2,dto_izq,dir|dir_izq);
   _F_MAP(map,0,salto, m1, m3,dto_izq,dir|dir_izq);

   j=dir_izq;
   salto=MAP_recorrido_con_salto(map,j,dir_izq2,dto_izq,dir);
   _F_MAP(map,7,salto, 0, m2,dto_izq,dir|dir_izq2);
   //traslado de uno
   i=2;
   dir_aux=dir_izq2;
   while(t_p_2>=(1<<(i+1))){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    j=dir_aux;
    dir_aux=dir_aux<<1;
    salto=MAP_recorrido_con_salto(map,j,dir_aux,spc_dato|dto_aux,dir);
    _F_MAP(map,7,salto, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    i++;
   }
   //borra el primer bit
   _F_MAP(map,0,0,  0,  0,spc_dato,dir);
   _F_MAP(map,1,0,  0, m2,spc_dato,dir);
   //traslado de uno, proceso inverso
   i--;
   while(i>=1){
    dto_aux=dto1&(dto1<<i);
    _F_MAP(map,0,0, m2, m2,spc_dato|dto_aux,dir);
    j=0;
    dir_aux=dir_aux>>1;
    salto=MAP_recorrido_con_salto(map,j,dir_aux,spc_dato|dto_aux,dir);
    _F_MAP(map,7,salto, m2, m2,spc_dato|dto_aux,dir|dir_aux);
    i--;
   }
#endif

   //fin de proceso
   _F_MAP(map,0,0,  0, m3,dto,dir);
   _F_MAP(map,1,0, m3, m3,dto,dir);

   _F_MAP(map,0,0,  0, m2,dto,dir);
   _F_MAP(map,1,0, m2, m3,dto,dir);

   return 0;
}





/* Escribe 'q', por medio del formato de dato, para datos lineales */
int MAPL_escribe(MAP *map,       // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        int q)                   // selecciona si se escribe uno o cero
{
   unsigned int dto,dir,m;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;
   //vertical
   m=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   //borra auxiliar
   _F_MAP(map,0,0, 0, 0,dto,dir);
   if(q)
    _F_MAP(map,1,0, m, m,dto,dir);//escribe uno
   else
    _F_MAP(map,1,0, 0, m,dto,dir);//escribe cero

   return 0;
}

/* Escribe 'q', por medio del formato de dato */
int MAP_escribe(MAP *map,        // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        int q)                   // selecciona si se escribe uno o cero
{
   unsigned int dto,dir,m;
   unsigned int aux1,aux2;

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;
   //vertical
   aux1=a->dato_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO;
   aux2=a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO;
#if UTILIZA_TABLA_DE_FORMATO_DE_DATO == 1
   m=vg_tabla_formato_de_dato[aux1|(aux2<<MAP_CONSTANTE_DE_DESPLAZAMIENTO)];
#else
   m=calcula_seleccion_por_patron_int(aux1,aux2);
#endif

   //borra auxiliar
   _F_MAP(map,0,0,0,0,dto,dir);
   if(q)
    _F_MAP(map,1,0,m,m,dto,dir);//escribe uno
   else
    _F_MAP(map,1,0,0,m,dto,dir);//escribe cero

   return 0;
}

/* Escribe 'd' en los bits habilitados por m */
int MAP_escribe_con_dato_y_mascara(MAP *map, // puntero del bloque
        unsigned int dto,    // dato de la selecci¢n por patr¢n
        unsigned int dir,    // direcci¢n de la selecci¢n por patr¢n
        unsigned int d,      // dato a escribir
        unsigned int m)      // m†scara
{
   _F_MAP(map,0,0, 0, 0,dto,dir);//selecciona todo
   _F_MAP(map,1,0, d, m,dto,dir);//escribe uno

   return 0;
}

// Desplazamiento
int MAP_desplazamiento_a_la_izquierda(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,     // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad, // estructura de datos auxiliares
        int n_bits) // cantidad de bits desplazados
{

}

int MAP_desplazamiento_a_la_derecha(MAP *map,    // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,     // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad, // estructura de datos auxiliares
        int n_bits) // cantidad de bits desplazados
{

}

// DistribuciÛn
int MAP_distribucion(MAP *map,         // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuciÛn compleja
        unsigned int spc_dir,     // direcciÛn de la distribuciÛn compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r,     // resultado
        MAP_FORMATO_DE_OPERACION *ad ) // estructura de datos auxiliares
{

}

/* Expanci¢n */
int MAPUE_expansion(MAP *map,  // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto,      // dato
        unsigned int dir)      // direcci¢n
{
   int i,j;
   int dto_aux,dir_aux;
   int aux;
   int salto;

   dto_aux=~dto;
   aux=dto&dto_aux;
   dto_aux>>=1;
   dir_aux=dto&dto_aux;

   while(aux!=dto){//para datos con ubicaci¢n especial
    salto=MAP_recorrido_con_salto(map,0,dir_aux,spc_dato|aux,dir);
    _F_MAP(map,6,salto, 0, 0,spc_dato|aux,dir|dir_aux);

    aux=dto&dto_aux;
    dto_aux>>=1;
    dir_aux>>=1;
   }
   
   return 0;
}

int MAPU_expansion(MAP *map,   // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto,      // dato
        unsigned int dir)      // direcci¢n
{
   int i,j;
   int dto_aux,dir_aux;
   int aux;
   int salto;

   dto_aux=~dto;
   aux=dto&dto_aux;
   dto_aux>>=1;
   dir_aux=dto&dto_aux;

   while(dir_aux>=1){
    salto=MAP_recorrido_con_salto(map,0,dir_aux,spc_dato|aux,dir);
    _F_MAP(map,6,salto, 0, 0,spc_dato|aux,dir|dir_aux);

    aux=dto&dto_aux;
    dto_aux>>=1;
    dir_aux>>=1;
   }
   
   return 0;
}


/**************************************************/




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
    printf("%d",lee_bit_de_int(i,dato));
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

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   MAP_inicializa_tabla();
   
   // tama§o del elemento de procesamiento
   tam_de_ep=128;
   tam_bit=32;

   inicializa_datos(fd);
/*
   MAP_configura_dato_b(fd[0],0x7c,0x0,0);
   MAP_configura_dato_b(fd[1],0x7c,0x1,0);
   MAP_configura_dato_b(fd[2],0x7c,0x2,0);
*/

   MAP_configura_dato_b(fd[0],0x1c,0x0,0);
   MAP_configura_dato_b(fd[1],0x1c,0x1,0);
   MAP_configura_dato_b(fd[2],0x1c,0x2,0);

/*
  // incremento de dos bits
   MAP_configura_dato_b(fd[0],0x4,0x0,0);
   MAP_configura_dato_b(fd[1],0x4,0x1,0);
   MAP_configura_dato_b(fd[2],0x4,0x2,0);
*/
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
//    sprintf(cad,"bits de celdas (i=2,q=%d)",j);
//    imprime_cadena(cad);


   //--------------- PRUEBA FUNCIONES ------------------
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-1011.222);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],3);
   escribe_dato_distribuido(map,0,0,fd[0]);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],-201.51222);
   escribe_dato_distribuido(map,0,0,fd[1]);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[2],-6201.615);
   escribe_dato_distribuido(map,0,0,fd[2]);
   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

/* PRUEBA DESPLAZAMIENTO */
/*
   clrscr();
   i=7;
   i<<=7;
   imprime_int(i,1,2);
   getch();
   j=~i;
   imprime_int(j,1,4);
    getch();
   j>>=3;
   imprime_int(j,1,6);
    getch();
   j>>=2;
   imprime_int(j,1,8);
   getch();
   
   exit(0);
*/
/*****************************/


   vg_numero_de_instruccion=0;
   imprime_cadena(" ESCRITURA L                  ");
   i=MAPL_escribe(map,0,0,fd[0],0);
   imprime_cadena(" Fin de ESCRITURA L           ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" ESCRITURA                    ");
   i=MAP_escribe(map,0,0,fd[0],1);
   imprime_cadena(" Fin de ESCRITURA             ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" ESCRITURA CON DATO Y MµSCARA        ");
   //        unsigned int dto,    // dato de la selecci¢n por patr¢n
   //        unsigned int dir,    // direcci¢n de la selecci¢n por patr¢n
   //        unsigned int d,      // dato a escribir
   //        unsigned int m)      // m†scara
   i=MAP_escribe_con_dato_y_mascara(map, 0x7,0, 0x6,0x7);
   imprime_cadena(" Fin de ESCRITURA CON DATO Y MµSCARA ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" EXPANSI‡N UE                 ");
   //        unsigned int spc_dato, // dato de la distribuci¢n compleja
   //        unsigned int dto,      // dato
   //        unsigned int dir)      // direcci¢n
   i=MAPUE_expansion(map,0, 0x7,0);
   imprime_cadena(" Fin de EXPANSI‡N UE          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" EXPANSI‡N U                  ");
   //        unsigned int spc_dato, // dato de la distribuci¢n compleja
   //        unsigned int dto,      // dato
   //        unsigned int dir)      // direcci¢n
   i=MAPU_expansion(map,0, 0x7,0);
   imprime_cadena(" Fin de EXPANSI‡N U           ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/
   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

