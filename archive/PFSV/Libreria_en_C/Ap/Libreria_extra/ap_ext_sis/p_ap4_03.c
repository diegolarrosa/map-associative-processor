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


/* Anula las funciones de extensión del sistema definidas en 'mapext' */
#define DEFINE_FUNCIONES_DE_EXTENSION_DEL_SISTEMA_MAP


//Cambia la configuraci¢n
//#include "cmap_01.h"
#include "cmap_04.h"

#include<map/map2.c>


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
   printf("N§ de instr:%5d",vg_numero_de_instruccion);

   muestra_valores_de_la_memoria_MAP();
}

/**************************************************/


/***************************************************
          Desarrollo previo de "mapext.c"

          Funciones de extensi¢n del sistema de la memoria
          ************************************************
*/

/*  Busca salto m£ltiple ascendente
*/
int MAP_busca_salto_multiple_ascendente(int primer_uno, int salto)
{
   //Completar

   return 0;// no posee salto m£ltiple
}

/*  Busca salto m£ltiple descendente
*/
int MAP_busca_salto_multiple_descendente(int primer_uno, int salto)
{
   //Completar

   return 0;// no posee salto m£ltiple
}


/* Busca en el sistema, el ¡ndice del mayor salto en cascada que
se inicia en 'desde', sin pasar a 'hasta' */
int MAP_busca_maximo_salto_en_cascada(
                 int *desde,// direcci¢n por patr¢n de inicio
                 int hasta, // direcci¢n por patr¢n final
                 int dto)   // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n
{//Devuelve el ¡ndice del salto en cascada
   int i,j,salto,dif;
   int aux1,aux2,q;

   dif=hasta-(*desde);
   if(dif>0){//salto ascendente
    aux1=aux2=0;
    //depende del orden ascendente de los saltos
    for(i=CANTIDAD_DE_SALTOS_MAP-1;i>=0;i--){
     aux1=TIPO_DE_SALTO_MAP(i);
     if(dif>=aux1) break;
    }
    q=0;
    //depende del orden ascendente de los saltos adicionales
    for(j=CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP-1;
        j>=CANTIDAD_DE_SALTOS_MAP;j--){
     aux2=TIPO_DE_SALTO_MAP(j);
     if(dif>=aux2){ q=1; break;}
    }
    if(aux2>aux1){
     if(q){
      salto=j;
      (*desde)+=aux2;
     }
     else{
      salto=i;
      (*desde)+=aux1;
     }
    }
    else{
     salto=i;
     (*desde)+=aux1;
    }
   }
   else{//saltos descendentes
    dif=-dif;// cambia a positivo
    // saltos sim‚tricos
    aux1=aux2=0;
    //depende del orden ascendente de los saltos
    for(i=CANTIDAD_DE_SALTOS_MAP-1;i>=0;i--){
     aux1=TIPO_DE_SALTO_MAP(i);
     if(dif>=aux1) break;
    }
    q=0;
    //depende del orden ascendente de los saltos adicionales
    for(j=CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP-1;
        j>=CANTIDAD_DE_SALTOS_MAP;j--){
     aux2=TIPO_DE_SALTO_MAP(j);
     if(dif>=aux2){ q=1; break;}
    }
    if(aux2>aux1){
     if(q){
      salto=j;
      (*desde)-=aux2;
     }
     else{
      salto=i;
      (*desde)-=aux1;
     }
    }
    else{
     salto=i;
     (*desde)-=aux1;
    }
   }
   
   return salto;
}


/* RECORRIDO CON SALTO
   -------------------

 FUNCIÓN QUE SIRVE PARA TRASLADAR INFORMACIàN DESDE UNA CELDA
A OTRA, CON LA MµSCARA SIEMPRE EN CERO
*/
// Ascendente
int MAP_recorrido_con_salto_ascendente(
                 MAP *map,
                 int desde, // direcci¢n por patr¢n de inicio
                 int hasta, // direcci¢n por patr¢n final
                 int dto,   // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n
                 int primer_uno)
{//Devuelve el ¡ndice del salto en cascada
#if UN_SALTO_EN_CASCADA_MAP == 1
   int j,hasta_mas;

   if(desde>hasta) hasta_mas=hasta+primer_uno;
   else hasta_mas=hasta;
   j=desde;
   j++;
   while(hasta_mas>j){
    _F_MAP(map,6,0, 0, 0,dto,j);
    j++;
   }

   return 0;
#else
   int j,salto,hasta_mas;

   if(desde>hasta) hasta_mas=hasta+primer_uno;
   else hasta_mas=hasta;
   j=desde;
   salto=MAP_busca_maximo_salto_en_cascada(&j,hasta_mas,dto);
   while(hasta_mas>j){
    _F_MAP(map,6,salto, 0, 0,dto,j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,hasta_mas,dto);
   }

   return salto;
#endif
}

// Descendente
int MAP_recorrido_con_salto_descendente(
                 MAP *map,
                 int desde, // direcci¢n por patr¢n de inicio
                 int hasta, // direcci¢n por patr¢n final
                 int dto,   // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n
                 int primer_uno)
{//Devuelve el ¡ndice del salto en cascada
#if UN_SALTO_EN_CASCADA_MAP == 1
   int j;

   if(desde<hasta) j=desde+primer_uno;
   else j=desde;
   j--;
   while(hasta<j){
    _F_MAP(map,2,0, 0, 0,dto,j);
    j--;
   }

   return 0;
#else
   int j,salto;

   if(desde<hasta) j=desde+primer_uno;
   else j=desde;
   salto=MAP_busca_maximo_salto_en_cascada(&j,hasta,dto);
   while(hasta<j){
    _F_MAP(map,2,salto, 0, 0,dto,j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,hasta,dto);
   }

   return salto;
#endif
}



/**************************************************/









int imprime_cadena(const char *cad)
{
   gotoxy(1,5);
   printf("%s",cad);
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
   
   // tama¤o del elemento de procesamiento
   tam_de_ep=128;
   tam_bit=32;

   inicializa_datos(fd);
/*
   MAP_configura_dato_b(fd[0],0x7c,0x0,0);
   MAP_configura_dato_b(fd[1],0x7c,0x1,0);
   MAP_configura_dato_b(fd[2],0x7c,0x2,0);
*/
/*
   MAP_configura_dato_b(fd[0],0x1c,0x0,0);
   MAP_configura_dato_b(fd[1],0x1c,0x1,0);
   MAP_configura_dato_b(fd[2],0x1c,0x2,0);
*/

  // incremento de dos bits
   MAP_configura_dato_b(fd[0],0x4,0x0,0);
   MAP_configura_dato_b(fd[1],0x4,0x1,0);
   MAP_configura_dato_b(fd[2],0x4,0x2,0);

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
/*
//   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],-1011.222);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[0],3);
   escribe_dato_distribuido(map,0,0,fd[0]);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[1],-201.51222);
   escribe_dato_distribuido(map,0,0,fd[1]);
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[2],-6201.615);
   escribe_dato_distribuido(map,0,0,fd[2]);
   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();
*/


/*
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO b LOT1 (+)        ");
   i=MAPLOT1_incremento_y_borrado(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de INCREMENTO  LOT1      ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO b LOT1 (-)        ");
   i=MAPLOT1_decremento_y_borrado(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de DECREMENTO  LOT1      ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO b LOUT2 (+)       ");
   i=MAPLOUT2_incremento_y_borrado(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de INCREMENTO  LOUT2     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO b LOUT2 (-)       ");
   i=MAPLOUT2_decremento_y_borrado(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de DECREMENTO  LOUT2     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO b LOUT3 (+)       ");
   i=MAPLOUT3_incremento_y_borrado(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de INCREMENTO  LOUT3     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO b LOUT3 (-)       ");
   i=MAPLOUT3_decremento_y_borrado(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de DECREMENTO  LOUT3     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO   LOT4 (+)       ");
   i=MAPLOT4_incremento(map,0,0,fd[0],fd[1],7);
   imprime_cadena(" Fin de INCREMENTO  LOT4     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO   LOT4 (-)       ");
   i=MAPLOT4_decremento(map,0,0,fd[0],fd[1],7);
   imprime_cadena(" Fin de DECREMENTO  LOT4     ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);


/*
///////////////////////////////
   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO LOUT3 (+)       ");
   i=MAPLOUT3_incremento(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de INCREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
///////////////////////////////
   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO LOUT3 (-)       ");
   i=MAPLOUT3_decremento(map,0,0,fd[0],fd[1]);
   imprime_cadena(" Fin de DECREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" INCREMENTO LOUT2 (+)       ");
   i=MAPLOUT2_incremento(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de INCREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);

   vg_numero_de_instruccion=0;
   imprime_cadena(" DECREMENTO LOUT2 (-)       ");
   i=MAPLOUT2_decremento(map,0,0,fd[0],fd[1],fd[2]);
   imprime_cadena(" Fin de DECREMENTO          ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
*/

   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

