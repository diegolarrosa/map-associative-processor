/*****************************************************************************

                     FUNCIONES ÈTILES
                      PARA LA
                     MEMORIA ASOCIATIVA


Autor: Diego Gerardo Larrosa
Fecha:  02-07-04
*****************************************************************************/

#include<map/map2.h>

#include "maputil.h"


/**************************************************************************
                   Lectura y escritura aleatoria
**************************************************************************/

#ifndef DEFINE_FUNCIONES_UTILES_ALEATORIAS_MAP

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

// Escritura de un bit del bloque
int escribe_bit_MAP2(MAP *map, int i, int k,int q)
{
   CELDA cl;

   cl = lee_bloque_MAP(map,i);
   if(q) escribe_bloque_MAP(map, i, cl|(1<<k)); // escribe uno
   else  escribe_bloque_MAP(map, i, cl&(~(1<<k))); // escribe cero

   return 0;
}

// Lee un bit del bloque
int lee_bit_MAP2(MAP *map, int i, int k)
{
   CELDA cl;

   cl = lee_bloque_MAP(map,i);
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
    fprintf(stderr,"\nERROR: los bloques tienen distito formato");
    return 1;
   }
   if(i1>=map1->bloque){
    fprintf(stderr,"\nERROR: desborde del Ìndice de map1");
    return 1;
   }
   if(i2>=map2->bloque){
    fprintf(stderr,"\nERROR: desborde del Ìndice de map2");
    return 1;
   }

   for(i=0;i<map1->patron;i++){
    c=lee_bloque_MAP(map2,i2*map2->t_p_2+i);
    escribe_bloque_MAP(map1,i1*map1->t_p_2+i,c);
    q=lee_registro_bloque_MAP(map2,i2*map2->t_p_2+i);
    escribe_registro_bloque_MAP(map1,i1*map1->t_p_2+i,q);
   }

   return 0; // copia exitosa
}

#endif














/**************************************************************************
                            MANEJO DE DATOS
**************************************************************************/

#ifndef DEFINE_FUNCIONES_UTILES_DE_MANEJO_DE_DATOS_MAP


/* Escribe 'q', por medio del formato de dato, en serie */
int MAP_escribe_un_bit_en_serie(MAP *map, // puntero del bloque
        unsigned int indice,     // °ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        unsigned int pos,        // selecciona la posici¢n del bit a escribir
        int q)                   // selecciona si se escribe uno o cero
{
   if(CANTIDAD_DE_BITS_MAP==8){
    unsigned int dir,inc_dir,i,j;
    MAPU_incremento_de_dir(&inc_dir,a->dato_patron,pos);
    dir=a->dir_patron&(~a->dato_patron);
    j=dir&0x7;
    dir=inc_dir|dir;
    dir>>=3;
    i=indice*map->t_p_2;
    escribe_bit_MAP2(map,i|spc_dir|dir,j,q);

    return 0;   
   }
   {
    unsigned int dir;
    unsigned int inc_dir,i,j;

    MAPU_incremento_de_dir(&inc_dir,a->dato_patron,pos);
    dir=a->dir_patron&(~a->dato_patron);
    dir=inc_dir|dir;

    i=indice*map->t_p_2*CANTIDAD_DE_BITS_MAP;
    j=spc_dir*CANTIDAD_DE_BITS_MAP;
    escribe_bit_MAP(map,i|j|dir,q);
   }
   return 0;
}

/* Lee un bit en serie, por medio del formato de dato */
int MAP_lee_un_bit_en_serie(MAP *map, // puntero del bloque
        unsigned int indice,     // °ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a leer
        unsigned int pos)        // selecciona la posici¢n del bit a leer
{
   if(CANTIDAD_DE_BITS_MAP==8){
    unsigned int dir,inc_dir,i,j;
    MAPU_incremento_de_dir(&inc_dir,a->dato_patron,pos);
    dir=a->dir_patron&(~a->dato_patron);
    j=dir&0x7;
    dir=inc_dir|dir;
    dir>>=3;
    i=indice*map->t_p_2;
   
    return lee_bit_MAP2(map,i|spc_dir|dir,j);
    return 0;
   }
   {
    unsigned int dir;
    unsigned int inc_dir,i,j;

    MAPU_incremento_de_dir(&inc_dir,a->dato_patron,pos);
    dir=a->dir_patron&(~a->dato_patron);
    dir=inc_dir|dir;
    i=indice*map->t_p_2*CANTIDAD_DE_BITS_MAP;
    j=spc_dir*CANTIDAD_DE_BITS_MAP;
   
    return lee_bit_MAP(map,i|j|dir);
   }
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
   *pe=(unsigned long long int)x;
   parte_entera=*pe;
   parte_fraccionaria=x-parte_entera;
   *pf=(unsigned long long int)((parte_fraccionaria*(long double)((unsigned long long int)(1LL)<<63))*
       (long double)2.0f);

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
cualquier tama§o */
int MAP_asigna_flotante128_en_serie(MAP *map,   // puntero del bloque
        unsigned int indice,     // °ndice de la palabra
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
    else{
     MAP_escribe_un_bit_en_serie(map,indice,spc_dir,a,i+coma,signo);
    }
   }

   return 0;
}

/* Lee un n£mero flotante de 128 bits de 'a' */
long double MAP_lee_flotante128_en_serie(MAP *map,   // puntero del bloque
        unsigned int indice,     // °ndice de la palabra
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

#endif


#ifndef DEFINE_FUNCIONES_UTILES_DE_MANEJO_DE_DATOS_Y_CONFIGURACION_MAP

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
                       int ub_v)               //°ndice de la ubicaci¢n vertical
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
                         int coma)            //posici¢n en bits de la coma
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
    fd[i]=(MAP_FORMATO_DE_DATO *)calloc(1,sizeof(struct MAP_FORMATO_DE_DATO));
   }

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
    fd[i]->acceso=0;
    fd[i]->dato_patron=0;
    fd[i]->dir_patron=0;
    fd[i]->tam=8;
    fd[i]->coma=0;
    fd[i]->error=0;
//    fd[i]->dato=0;
   }

   return 0;
}

#endif














/**************************************************************************
                            MANEJO DE BITS
**************************************************************************/
/*

#ifndef DEFINE_FUNCIONES_UTILES_DE_MANEJO_DE_BITS_MAP

int lee_bit_de_int(int i, int dato)
{
   int q;

   if(dato&(1<<i)) q=1;
   else q=0;
   
   return q;
}

int escribe_bit_de_int(int i, int *dato, int q)
{
   int q1;

   if(q) *dato|=1<<i;// escribe uno
   else  *dato&=~(1<<i);// escribe cero

   return 0;
}

int MAP_incremento_tipo_seleccion_por_patron(int *inc_dir, int dto)
{

}

// funci¢n que calcula la selecci¢n por patr¢n, con los bits de un 'int'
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

#endif
*/
