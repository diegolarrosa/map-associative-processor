/*****************************************************************************

                     FUNCIONES ÚTILES
                      PARA LA
                     MEMORIA ASOCIATIVA


CREADOR: DIEGO GERARDO LARROSA
FECHA:  02-07-04
*****************************************************************************/

#include<map/map2.c>

#include "maputil.h"

/* Lectura y escritura aleatoria */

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
    fprintf(stderr,"\nERROR: los bloques tienen distito formato");
    return 1;
   }
   if(i1>=map1->bloque){
    fprintf(stderr,"\nERROR: desborde del índice de map1");
    return 1;
   }
   if(i2>=map2->bloque){
    fprintf(stderr,"\nERROR: desborde del índice de map2");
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


/* Manejo de datos */

int calcula_cantidad_de_bits_del_formato(struct MAP_FORMATO_DE_DATO *fd)
{
   int i,cont;

   for(i=0,cont=0;i<32;i++) {
    if(fd->dato_patron&(1<<i)) cont++;
   }
   fd->tam=1<<cont;

   return fd->tam;
}

/* Función de conversión de números en punto flotante a punto fijo */
int convierte_punto_flotante_en_punto_fijo_64_bits(
      struct MAP_FORMATO_DE_DATO *fd,
      long double num)
{
   long double aux;
   long double x,parte_entera,parte_fraccionaria;
   unsigned long long int signo,numero,pe,pf,n1,n2;

   // Inicia sin error
   fd->error = MAP_SIN_ERROR;
   if(fd->tam>64) {// Error de desbordamiento
    fd->error |= MAP_ERROR_DESBORDE;
    return 1;
   }
   if(fd->coma>fd->tam) {// Error de la coma
    fd->error |= MAP_ERROR_COMA;
    return 1;
   }
   
   if(num>=0) {// Número positivo
    x = num;
    signo = 0;
   }
   else {// Número negativo
    x = -num;
    signo = 1;
   }
   pe = x;
   parte_entera = pe;
   parte_fraccionaria = x - parte_entera;
   if(parte_fraccionaria>=1)
    fd->error |= MAP_ERROR_DE_CONVERSION;
   n1 = 1;
   pf = (parte_fraccionaria * (long double)(n1<<63)) * (long double)2.0f;
   // Convierte
   numero = pe;
   if(fd->coma>0) {
    numero = numero<<fd->coma;
    numero |= pf>>(64-fd->coma);
   }
   if(fd->tam<64) {
    n1=0;
    numero &= ~((~n1)<<fd->tam);
   }

   if(fd->tipo==MAP_MODULO){//módulo
    fd->dato = numero;
   }
   else if(fd->tipo==MAP_SIGNO_Y_MODULO){//signo y módulo
    fd->dato = numero | (signo<<(fd->tam-1));
   }
   else if(fd->tipo==MAP_COMPLEMENTO_A_UNO){//complemento a uno
    if(signo==0) {//positivo
     fd->dato = numero;
    }
    else {//negativo
     fd->dato = ~numero;
    }
   }
   else if(fd->tipo==MAP_COMPLEMENTO_A_DOS){//complemento a dos
    if(signo==0) {//positivo
     fd->dato = numero;
    }
    else {//negativo
     fd->dato = (~numero)+1;
    }
   }
   else fd->dato=0;

   return 0;
}

/* Función de conversión de números en punto fijo a punto flotante */
long double convierte_punto_fijo_en_punto_flotante_64_bits(
              struct MAP_FORMATO_DE_DATO *fd)
{
   long double aux,n1,n2;
   unsigned long long int i0=0,i1=1,i2,i3,mascara;
   int signo,i;

   if(fd->tam<64) mascara = ~((~i0)<<fd->tam);
   else{
    mascara=~i0;
   }

   if(fd->tipo==1){//módulo
    n1 = fd->dato;
    n2 = i1<<fd->coma;
    aux = n1/n2;
   }
   else if(fd->tipo==2){//signo y módulo
    i2 = fd->dato;
    if(i2&(i1<<(fd->tam-1))) signo=1;//negativo
    else                     signo=0;//positivo
    i3 = ~(i1<<(fd->tam-1));
    i2 &= i3;//elimina el bit de signo

    n1 = i2;
    n2 = i1<<fd->coma;
    if(signo) aux = -n1/n2;//negativo
    else      aux = n1/n2;//positivo
   }
   else if(fd->tipo==3){//complemento a uno
    i2 = fd->dato;
    if(i2&(i1<<(fd->tam-1))) signo=1;//negativo
    else                     signo=0;//positivo
    if(signo==0) {//positivo
     n1 = i2;
     n2 = i1<<fd->coma;
     aux = n1/n2;
    }
    else {//negativo
     n1 = (~i2)&mascara;
     n2 = i1<<fd->coma;
     aux = -n1/n2;
    }
   }
   else if(fd->tipo==4){//complemento a dos
    i2 = fd->dato;
    if(i2&(i1<<(fd->tam-1))) signo=1;//negativo
    else                     signo=0;//positivo
    if(signo==0) {//positivo
     n1 = i2;
     n2 = i1<<fd->coma;
     aux = n1/n2;
    }
    else {//negativo
     i3 = i2-i1;
     if(!(i3&(i1<<(fd->tam-1))))
      fd->error |= MAP_ERROR_DE_CONVERSION;// Cambia de signo
     i3 = (~i3)&mascara;
     n1 = i3;
     n2 = i1<<fd->coma;
     aux = -n1/n2;
    }
   }
   else aux = 0.0f;

   return aux;
}


int escribe_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                             struct MAP_FORMATO_DE_DATO *fd)
{
   int i;
   long long int j,i1;
   int incremento_minimo;
   int DATO_PATRON, DIR_PATRON;
   int base;
   int q;
   const long long int uno=1;
   int t_p_2=map->t_p_2*CANTIDAD_DE_BITS_MAP;

   if(indice>=map->bloque) {// Escribe fuera del bloque
    return 1;
   }
   incremento_minimo=1;
   for(i=0;i<32;i++)
      {//busca el incremento mínimo
       if(incremento_minimo>=t_p_2) break;
       if((fd->dato_patron&(1<<i))==0) incremento_minimo=2<<i;
       else break;
      }
   q=0;
   DATO_PATRON=fd->dato_patron;
   DIR_PATRON=fd->dir_patron|sp_dir;
   for(i=0;i<32;i++)
      {
       //encuentra el primer uno y activa
       if(t_p_2&(1<<i)) q=1;
       //si está activado, rellena con unos y ceros respectivamente
       if(q){ DATO_PATRON|=1<<i; DIR_PATRON&=~(1<<i);}
      }
   for(i=0;i<32;i++)
      {//escribe 'cero' en DIR_PATRON, en las posiciones de bits que posee
       //'uno' el DATO_PATRON
       if((1<<i)<t_p_2){
        if(DATO_PATRON&(1<<i)) DIR_PATRON&=~(1<<i);
       }
       else break;
      }

   base=map->i_b_i+(indice*t_p_2);
   //recorre la palabra
   j=0;
   for(i=base+DIR_PATRON;(i<(t_p_2+base))&&
                         (j<fd->tam);i+=incremento_minimo)
      {
       if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
       i1=uno<<j;
       if(fd->dato&i1) q=1; else q=0;
       escribe_bit_MAP(map,i,q);
       j++;
      }

   return 0;
}

long double lee_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                                 struct MAP_FORMATO_DE_DATO *fd)
{
   int i;
   long long int j,i1,n;
   int incremento_minimo;
   int DATO_PATRON, DIR_PATRON;
   int base;
   int q;
   const long long int uno=1;
   long double aux;
   int t_p_2=map->t_p_2*CANTIDAD_DE_BITS_MAP;

   if(indice>=map->bloque) {// Lee fuera del bloque
    return 1;
   }
   incremento_minimo=1;
   for(i=0;i<32;i++)
      {//busca el incremento mínimo
       if(incremento_minimo>=t_p_2) break;
       if((fd->dato_patron&(1<<i))==0) incremento_minimo=2<<i;
       else break;
      }
   q=0;
   DATO_PATRON=fd->dato_patron;
   DIR_PATRON=fd->dir_patron|sp_dir;
   for(i=0;i<32;i++)
      {
       //encuentra el primer uno y activa
       if(t_p_2&(1<<i)) q=1;
       //si est  activado, rellena con unos y ceros respectivamente
       if(q){ DATO_PATRON|=1<<i; DIR_PATRON&=~(1<<i);}
      }
   for(i=0;i<32;i++)
      {//escribe 'cero' en DIR_PATRON, en las posiciones de bits que posee
       //'uno' el DATO_PATRON
       if((1<<i)<t_p_2){
        if(DATO_PATRON&(uno<<i)) DIR_PATRON&=~(1<<i);
       }
       else break;
      }

   base=map->i_b_i+(indice*t_p_2);
   //recorre la palabra
   j=0;
   n=0;
   for(i=base+DIR_PATRON;(i<(t_p_2+base))&&
                         (j<fd->tam);i+=incremento_minimo)
      {
       if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
       q=lee_bit_MAP(map,i);
       if(q) n|=uno<<j;
       j++;
      }
   fd->dato=n;
   aux=convierte_punto_fijo_en_punto_flotante_64_bits(fd);

   return aux;
}


