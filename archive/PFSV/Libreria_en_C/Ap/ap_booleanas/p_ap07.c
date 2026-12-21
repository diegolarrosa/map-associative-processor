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


/* Anula las funciones booleanas definidas en 'mapfap' */
#define DEFINE_FUNCIONES_BOOLEANAS_MAP


//Cambia la configuraci¢n
#include "cmap_01.h"

#include<map/map2.c>
#include "map/ap/mapext.c"

#include "map/ap/mapadm.c"
#include "map/ap/mapfap.c"
#include "map/ap/maputil.c"

#include "f_pfsv.c"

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
   muestra_valores_de_la_memoria_MAP();
}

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
/*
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
*/
/*
#define MAP_CONTROL_DE_FORMATO             1//Realiza la prueba de formato

int MAP_compara_formato_de_dato(MAP_FORMATO_DE_DATO *a,MAP_FORMATO_DE_DATO *b)
{
   if(a->dato_patron!=b->dato_patron) return 1;
   if((a->dir_patron&(~MASCARA_DATOS_CELDA_MAP))!=
       (b->dir_patron&(~MASCARA_DATOS_CELDA_MAP))) return 2;

   return 0;
}
*/
/*
MAP: funci¢n para la memoria asociativa
O;   funci¢n que posee un algoritmo que funciona s¢lo si los datos est n
 ordenados verticalmente

 ORDEN VERTICAL:
 -------------------
 | Û Û Û Û Û Û Û Û | --> dato 1, primera fila
 |                 |
 | Û Û Û Û Û Û Û Û | --> dato 2, segunda fila
 |                 |
 | Û Û Û Û Û Û Û Û | --> dato 3, tercera fila
 -------------------
*/


int MAPLO_and(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;
   //vertical
   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);
   
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m1|m2;
   //Comienzo de instrucciones -AND-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);
   _F_MAP(map, 0,0,m4,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

int MAPLO_or(MAP *map,              // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);
   
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m1|m2;
   //Comienzo de instrucciones -OR-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);
   _F_MAP(map, 0,0, 0,m4,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);

   return 0;
}

int MAPLO_xor(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);
   
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m1|m2;
   //Comienzo de instrucciones -XOR-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);
   _F_MAP(map, 0,0,m1,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);
   _F_MAP(map, 0,0,m2,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

int MAPLO_not(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   unsigned int dto,dir,m1,m2;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   if(m1==m2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

   //Comienzo de instrucciones -NOT-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m2,dto,dir);
   _F_MAP(map, 0,0, 0,m1,dto,dir);
   _F_MAP(map, 1,0,m2,m2,dto,dir);

   return 0;
}

int MAPLO_nand(MAP *map,            // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m1|m2;
   //Comienzo de instrucciones -NAND-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);
   _F_MAP(map, 0,0,m4,m4,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);

   return 0;
}

int MAPLO_nor(MAP *map,             // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m1|m2;
   //Comienzo de instrucciones -NOR-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);
   _F_MAP(map, 0,0, 0,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}

int MAPLO_xnor(MAP *map,            // puntero del bloque
        unsigned int spc_dato,      // dato de la distribución compleja
        unsigned int spc_dir,       // dirección de la distribución compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r)     // resultado
{
   unsigned int dto,dir,m1,m2,m3,m4;
   unsigned int m_suma1,m_suma2;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_BOOL|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_BOOL|MAP_ERR_FD_DISTINTO;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   dto=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto|=spc_dato;
   dir|=spc_dir;

   m1=1<<(a->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m2=1<<(b->dir_patron&MASCARA_DATOS_CELDA_MAP);
   m3=1<<(r->dir_patron&MASCARA_DATOS_CELDA_MAP);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_BOOL|MAP_ERR_SP_SUPERPOSICION;
#endif

   m4=m1|m2;
   //Comienzo de instrucciones -XNOR-
   _F_MAP(map, 0,0, 0, 0,dto,dir);
   _F_MAP(map, 1,0, 0,m3,dto,dir);
   _F_MAP(map, 0,0, 0,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);
   _F_MAP(map, 0,0,m4,m4,dto,dir);
   _F_MAP(map, 1,0,m3,m3,dto,dir);

   return 0;
}





/**************************************************/


/* Configura datos con par metros sencillos. Para datos que poseen solo un
bit por cada celda */
/*
int MAP_configura_dato(MAP_FORMATO_DE_DATO *fd,//puntero de la estructura
                       int tam,                //tama¤o en celdas del dato
                       int coma,               //posici¢n en bits de la coma
                       int ub_h,               //¡ndice de la ubicaci¢n horizontal
                       int ub_v                //¡ndice de la ubicaci¢n vertical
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
*/
/* Configura datos con par metros binarios. Para todo tipo de datos */
/*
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
*/

int imprime_cadena(const char *cad)
{
   gotoxy(1,5);
   printf("%s",cad);
}

/*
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

   return 0;
}
*/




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
   
   // tama¤o del elemento de procesamiento
   tam_de_ep=128;
   tam_bit=32;

   inicializa_datos(fd);
   MAP_configura_dato(fd[0],    //puntero de la estructura
                      tam_bit,  //tama¤o en celdas del dato
                      tam_bit/2,//posici¢n en bits de la coma
                      0,        //¡ndice de la ubicaci¢n horizontal
                      0         //¡ndice de la ubicaci¢n vertical
                      );
   MAP_configura_dato(fd[1],tam_bit,tam_bit/2,0,1);
   MAP_configura_dato(fd[2],tam_bit,tam_bit/2,0,3);
                      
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
//    sprintf(cad,"bits de celdas (i=2,q=%d)",j);
//    imprime_cadena(cad);


   //--------------- PRUEBA FUNCIONES ------------------
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
   
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-1011.222);
//   escribe_dato_distribuido(map,0,0,fd[0]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-1011.222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],-201.51222);
//   escribe_dato_distribuido(map,0,0,fd[1]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[1],-201.51222);
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[2],-6201.615);
//   escribe_dato_distribuido(map,0,0,fd[2]);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[2],-6201.615);
   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

   i=MAPLO_and(map,       // puntero del bloque
               0,         // dato de la distribución compleja
               0,         // dirección de la distribución compleja
               fd[0],     // operando 1
               fd[1],     // operando 2
               fd[2]);    // resultado
   imprime_cadena(" Ejecuta AND");
   printf(" (i: %d)",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   imprime_cadena(" Comienzo de OR    ");
   MAPLO_or(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Ejecuta OR        ");
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   imprime_cadena(" Comienzo de NAND  ");
   MAPLO_nand(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Ejecuta NAND      ");
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   imprime_cadena(" Comienzo de NOR   ");
   MAPLO_nor(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Ejecuta NOR       ");
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   imprime_cadena(" Comienzo de XOR   ");
   MAPLO_xor(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Ejecuta XOR       ");
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   imprime_cadena(" Comienzo de XNOR  ");
   MAPLO_xnor(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Ejecuta XNOR      ");
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   imprime_cadena(" Comienzo de NOT   ");
   MAPLO_not(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Ejecuta NOT       ");
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

