/*
  PRUEBA FUNCIONES DEL ARCHIVO " maputil.c"

  Funciones:


  FECHA: 04-12-2004
  CREADOR: DIEGO GERARDO LARROSA
*/

//#define _LEE_DATO_DISTRIBUIDO_ 0 // auxiliar hasta definir funci¢n

#define DEFINE_FUNCIONES_UTILES_DE_MANEJO_DE_DATOS_Y_CONFIGURACION_MAP
/*
// Configura datos con par†metros sencillos. Para datos que poseen solo un
//bit por cada celda
int MAP_configura_dato(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                       int tam,                //tama§o en celdas del dato
                       int coma,               //posici¢n en bits de la coma
                       int ub_h,               //°ndice de la ubicaci¢n horizontal
                       int ub_v                //°ndice de la ubicaci¢n vertical
                      );
// Configura datos con par†metros binarios. Para todo tipo de datos
int MAP_configura_dato_b(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                         int dto,             //dato de la selecci¢n por patr¢n
                         int dir,             //direcci¢n de la selecci¢n por patr¢n
                         int coma             //posici¢n en bits de la coma
                        );
int inicializa_datos(MAP_FORMATO_DE_DATO **fd);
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

int calcula_cantidad_de_bits_del_formato(struct MAP_FORMATO_DE_DATO *fd)
{
   int i,cont;

   for(i=0,cont=0;i<32;i++) {
    if(fd->dato_patron&(1<<i)) cont++;
   }
   fd->tam=1<<cont;

   return fd->tam;
}

/* Configura datos con par†metros sencillos. Para datos que poseen solo un
bit por cada celda */
int MAP_configura_dato(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                       int tam,                //tama§o en celdas del dato
                       int coma,               //posici¢n en bits de la coma
                       int ub_h,               //°ndice de la ubicaci¢n horizontal
                       int ub_v                //°ndice de la ubicaci¢n vertical
                      )
{
   int aux;

   aux=calcula_valor_minimo_potencia_de_dos(tam);
   if((coma>=0)&&(coma<aux)) fd->coma=coma;
   else {
    fd->coma=0;
    fd->error|=MAP_ERROR_COMA;
   }
   fd->dato_patron=(aux-1)<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   fd->dir_patron=(aux<<MAP_CONSTANTE_DE_DESPLAZAMIENTO)*ub_h+ub_v;
   calcula_cantidad_de_bits_del_formato(fd);

   return 0;
}

/* Configura datos con par†metros binarios. Para todo tipo de datos */
int MAP_configura_dato_b(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                         int dto,             //dato de la selecci¢n por patr¢n
                         int dir,             //direcci¢n de la selecci¢n por patr¢n
                         int coma             //posici¢n en bits de la coma
                        )
{
   fd->dato_patron=dto;
   fd->dir_patron=dir;
   calcula_cantidad_de_bits_del_formato(fd);

   if((coma>=0)&&(coma<fd->tam)) fd->coma=coma;
   else {
    fd->coma=0;
    fd->error|=MAP_ERROR_COMA;
   }

   return 0;
}

int inicializa_datos(MAP_FORMATO_DE_DATO **fd)
{
   int i;

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]=calloc(1,sizeof(struct MAP_FORMATO_DE_DATO));
   }

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
    fd[i]->acceso=0;
    fd[i]->dato_patron=0;
    fd[i]->dir_patron=0;
    fd[i]->tam=8;
    fd[i]->coma=0;
    fd[i]->error=0;
    //fd[i]->dato=0;
   }

   return 0;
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
   i=2;j=0;
   sp_dir=0;
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[i],-1011.222);
//   escribe_dato_distribuido(map,j,sp_dir,fd[i]);
   imprime_cadena(" Hecho!");
   muestra_valores_de_la_memoria_MAP();

   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

