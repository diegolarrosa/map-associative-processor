/*
  PRUEBA FUNCIONES DEL ARCHIVO " mapfap.c"

  Funciones:
  ---------

- Aritmética:


- Funciones matemáticas:


- Funciones para la comparación:


- Complemento:


- Incremento y decremento:


- Conversión:


- Manipulación de bits:


- Operaciones booleanas:



  FECHA: 28-07-2004
  CREADOR: DIEGO GERARDO LARROSA
*/

#include "mapadm.c"
#include "mapfap.c"
#include "maputil.c"

#include "f_pfsv.c"


/***************************************************
          Desarrollo previo de "maputil.c"

          Funciones de utilidades de la memoria
          *************************************
*/


/**************************************************/


/***************************************************
          Desarrollo previo de "mapadm.c"

          Funciones de utilidades de la memoria
          *************************************
*/


/**************************************************/


/***************************************************
          Desarrollo previo de "mapfap.c"

          Funciones de utilidades de la memoria
          *************************************
*/


/**************************************************/



int imprime_cadena(const char *cad)
{
   gotoxy(1,5);
   printf("%s",cad);
}

int inicializa_datos(MAP_FORMATO_DE_DATO **fd)
{
   int i;

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]=calloc(1,sizeof(struct MAP_FORMATO_DE_DATO));
   }

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
    fd[i]->acceso=0;
    fd[i]->dato_patron=0;
    fd[i]->dir_patron=0;
    fd[i]->tam=8;
    fd[i]->coma=0;
    fd[i]->error=0;
    fd[i]->dato=0;
   }

   //--------------- INICIALIZA DATOS ------------------
   i=0;
   fd[i]->dato_patron=0x7c;
   fd[i]->dir_patron=0x0;
   fd[i]->coma=16;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=1;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x1;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=2;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x2;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   
   i=3;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x80;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=4;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x81;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=5;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x82;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);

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

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }

/*
   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]=calloc(1,sizeof(struct MAP_FORMATO_DE_DATO));
   }
*/
   inicializa_datos(fd);
/*
   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
    fd[i]->acceso=0;
    fd[i]->dato_patron=0;
    fd[i]->dir_patron=0;
    fd[i]->tam=8;
    fd[i]->coma=0;
    fd[i]->error=0;
    fd[i]->dato=0;
   }
*/

   inicializa_dc_MAP(&ep,4);
   elemento_1=crea_dc_MAP(&ep, 2);
   elemento_2=crea_dc_MAP(&ep, 16);
   elemento_3=crea_dc_MAP(&ep, 32);
   
   sp_dato=0;
   sp_dir=0;
   cambia_dc_MAP(&ep,elemento_1,MAP_SEL_DC,5);
   cambia_dc_ve_MAP(&ep,&sp_dato,&sp_dir,elemento_1,MAP_SEL_DC,5);
   cambia_dc_MAP(&ep,elemento_2,MAP_NO_SEL_DC,11);
   cambia_dc_ve_MAP(&ep,&sp_dato,&sp_dir,elemento_2,MAP_NO_SEL_DC,11);

//   cambia_dc_MAP(&ep,&sp_dato,&sp_dir,elemento_3,MAP_NO_SEL_DC,5);
   
   i=calcula_palabra_dc_MAP(&ep);
   clrscr();
   printf("\n DATOS: \nsp_dato:%d \nsp_dir: %d",ep.sp_dato,ep.sp_dir);
   printf("\n DATOS 2: \nsp_dato:%d \nsp_dir: %d",sp_dato,sp_dir);
   printf("\nt_ep_2:%d \npalabra:%d",ep.t_ep_2,i);
   getch();
   // Crea un bloque de 3 palabras
   map=asignar_MAP(3,i);
   if(map==NULL) {
    fprintf(stderr,"\nNo hay suficiente memoria asociativa");
    exit(1);
   }
//    sprintf(cad,"bits de celdas (i=2,q=%d)",j);
//    imprime_cadena(cad);

/*
   //--------------- INICIALIZA DATOS ------------------
   i=0;
   fd[i]->dato_patron=0x7c;
   fd[i]->dir_patron=0x0;
   fd[i]->coma=16;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=1;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x1;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=2;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x2;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   
   i=3;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x80;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=4;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x81;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=5;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x82;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
*/
   //--------------- PRUEBA FUNCIONES ------------------
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
   i=2;j=0;
   sp_dir=0;
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[i],-1011.222);
   escribe_dato_distribuido(map,j,sp_dir,fd[i]);
   imprime_cadena(" Hecho!");
   muestra_valores_de_la_memoria_MAP();

   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

