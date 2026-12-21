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

/*
RESTRICCIONES:
  - el tama¤o de los operandos tiene que ser potencia de dos
  - los operandos y el resultado tienen que tener el mismo tama¤o
  - los bits de los opernados y el resultado tienen que estar alineados
*/

#if CANTIDAD_DE_BITS_MAP == 1
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   0
#else
#if CANTIDAD_DE_BITS_MAP == 2
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   1
#else
#if CANTIDAD_DE_BITS_MAP == 4
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   2
#else
#if CANTIDAD_DE_BITS_MAP == 8
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   3
#else
#if CANTIDAD_DE_BITS_MAP == 16
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   4
#else
#if CANTIDAD_DE_BITS_MAP == 32
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   5
#endif 
#endif
#endif
#endif
#endif
#endif

#define MAP_CONTROL_DE_FORMATO             1//Realiza la prueba de formato
/*
#define MAP_CAMBIA_SELECCION_POR_PATRON    1//Realiza el cambio de selecci¢n
//por patr¢n, en la misma funci¢n
*/
int MAP_compara_formato_de_dato(MAP_FORMATO_DE_DATO *a,MAP_FORMATO_DE_DATO *b)
{
   if(a->dato_patron!=b->dato_patron) return 1;
   if(a->dir_patron!=b->dir_patron) return 1;

   return 0;
}

int MAP_and(MAP *map,               // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO == 1
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=a->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m2=b->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m3=r->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m4=m1|m2;

   //Comienzo de instrucciones -AND-
   F_MAP(map, 0,0, 0, 0,dto,dir);
   F_MAP(map, 1,0, 0,m3,dto,dir);
   F_MAP(map, 0,0,m4,m4,dto,dir);
   F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

int MAP_or(MAP *map,                // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO == 1
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=a->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m2=b->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m3=r->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m4=m1|m2;

   //Comienzo de instrucciones -OR-
   F_MAP(map, 0,0, 0, 0,dto,dir);
   F_MAP(map, 1,0,m3,m3,dto,dir);
   F_MAP(map, 0,0, 0,m4,dto,dir);
   F_MAP(map, 1,0, 0,m3,dto,dir);

   return 0;
}

int MAP_xor(MAP *map,               // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO == 1
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=a->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m2=b->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m3=r->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m4=m1|m2;

   //Comienzo de instrucciones -XOR-
   F_MAP(map, 0,0, 0, 0,dto,dir);
   F_MAP(map, 1,0, 0,m3,dto,dir);
   F_MAP(map, 0,0,m1,m4,dto,dir);
   F_MAP(map, 1,0,m3,m3,dto,dir);
   F_MAP(map, 0,0,m2,m4,dto,dir);
   F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

int MAP_not(MAP *map,               // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2;

#if MAP_CONTROL_DE_FORMATO == 1
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=a->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m2=r->dir_patron&MASCARA_DATOS_CELDA_MAP;

   //Comienzo de instrucciones -NOT-
   F_MAP(map, 0,0, 0, 0,dto,dir);
   F_MAP(map, 1,0, 0,m2,dto,dir);
   F_MAP(map, 0,0, 0,m1,dto,dir);
   F_MAP(map, 1,0,m2,m2,dto,dir);

   return 0;
}

int MAP_nand(MAP *map,              // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO == 1
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=a->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m2=b->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m3=r->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m4=m1|m2;

   //Comienzo de instrucciones -NAND-
   F_MAP(map, 0,0, 0, 0,dto,dir);
   F_MAP(map, 1,0,m3,m3,dto,dir);
   F_MAP(map, 0,0,m4,m4,dto,dir);
   F_MAP(map, 1,0, 0,m3,dto,dir);

   return 0;
}

int MAP_nor(MAP *map,               // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO == 1
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=a->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m2=b->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m3=r->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m4=m1|m2;

   //Comienzo de instrucciones -NOR-
   F_MAP(map, 0,0, 0, 0,dto,dir);
   F_MAP(map, 1,0, 0,m3,dto,dir);
   F_MAP(map, 0,0, 0,m4,dto,dir);
   F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

int MAP_xnor(MAP *map,              // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   int dto,dir,m1,m2,m3,m4;

#if MAP_CONTROL_DE_FORMATO == 1
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return -1;
   if(MAP_compara_formato_de_dato(a,r)) return -1;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=a->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m2=b->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m3=r->dir_patron&MASCARA_DATOS_CELDA_MAP;
   m4=m1|m2;

   //Comienzo de instrucciones -XNOR-
   F_MAP(map, 0,0, 0, 0,dto,dir);
   F_MAP(map, 1,0, 0,m3,dto,dir);
   F_MAP(map, 0,0, 0,m4,dto,dir);
   F_MAP(map, 1,0,m3,m3,dto,dir);
   F_MAP(map, 0,0,m4,m4,dto,dir);
   F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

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
    fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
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
   int tam_de_ep;

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   
   // tama¤o del elemento de procesamiento
   tam_de_ep=128;

   inicializa_datos(fd);
   //--------- SIN - DISTRIBUCIàN COMPLEJA --------------
   inicializa_dc_MAP(&ep,tam_de_ep);
/*
   elemento_1=crea_dc_MAP(&ep, 2);
   elemento_2=crea_dc_MAP(&ep, 16);
   elemento_3=crea_dc_MAP(&ep, 32);
   
   sp_dato=0;
   sp_dir=0;
   cambia_dc_ve_MAP(&ep,&sp_dato,&sp_dir,elemento_1,MAP_SEL_DC,1);
   cambia_dc_ve_MAP(&ep,&sp_dato,&sp_dir,elemento_2,MAP_NO_SEL_DC,11);
*/
   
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

