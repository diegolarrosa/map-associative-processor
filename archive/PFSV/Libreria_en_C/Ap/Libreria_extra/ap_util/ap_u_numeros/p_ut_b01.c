/*
  PRUEBA FUNCIONES DEL ARCHIVO " maputil.c"

  Funciones:


  FECHA: 04-12-2004
  CREADOR: DIEGO GERARDO LARROSA
*/

//#define _LEE_DATO_DISTRIBUIDO_ 0 // auxiliar hasta definir funci¢n


/**************************************************************************
                            MANEJO DE DATOS
**************************************************************************/

#define DEFINE_FUNCIONES_UTILES_DE_MANEJO_DE_DATOS_MAP
/*
int calcula_cantidad_de_bits_del_formato(struct MAP_FORMATO_DE_DATO *fd);
// Función de conversión de números en punto flotante a punto fijo
int convierte_punto_flotante_en_punto_fijo_64_bits(
      struct MAP_FORMATO_DE_DATO *fd,
      long double num);
// Función de conversión de números en punto fijo a punto flotante
long double convierte_punto_fijo_en_punto_flotante_64_bits(
              struct MAP_FORMATO_DE_DATO *fd);
int escribe_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                             struct MAP_FORMATO_DE_DATO *fd);
long double lee_dato_distribuido(MAP *map, int indice, unsigned int sp_dir,
                                 struct MAP_FORMATO_DE_DATO *fd);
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
   printf("N§ de inst:%6d",vg_numero_de_instruccion);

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

/* Escribe 'q', por medio del formato de dato, en serie */
int MAP_escribe_un_bit_en_serie(MAP *map, // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a escribir
        unsigned int pos,        // selecciona la posici¢n del bit a escribir
        int q)                   // selecciona si se escribe uno o cero
{
   unsigned int dir;
   unsigned int inc_dir,i;

   MAP_incremento_de_dir(&inc_dir,a->dato_patron,pos);
   dir=a->dir_patron&(~a->dato_patron);
   dir=inc_dir|dir;

   i=indice*map->t_p_2*CANTIDAD_DE_BITS_MAP;
   escribe_bit_MAP(map,i|dir,q);

   return 0;
}

/* Lee un bit en serie, por medio del formato de dato */
int MAP_lee_un_bit_en_serie(MAP *map, // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a leer
        unsigned int pos)        // selecciona la posici¢n del bit a leer
{
   unsigned int dir;
   unsigned int inc_dir,i;

   MAP_incremento_de_dir(&inc_dir,a->dato_patron,pos);
   dir=a->dir_patron&(~a->dato_patron);
   dir=inc_dir|dir;
   i=indice*map->t_p_2*CANTIDAD_DE_BITS_MAP;

   return lee_bit_MAP(map,i|dir);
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
   *pe=x;
   parte_entera=*pe;
   parte_fraccionaria=x-parte_entera;
   *pf=(parte_fraccionaria*(long double)((unsigned long long int)(1LL)<<63))*
       (long double)2.0f;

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
cualquier tama¤o */
int MAP_asigna_flotante128_en_serie(MAP *map,   // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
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
    else break;
   }

   return 0;
}

/* Lee un n£mero flotante de 128 bits de 'a' */
long double MAP_lee_flotante128_en_serie(MAP *map,   // puntero del bloque
        unsigned int indice,     // ¡ndice de la palabra
        unsigned int spc_dir,    // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a)  // destino del n£mero
{
   int tam,coma;
   long long int n,signo,i,j;
   unsigned long long int pe,pf;
   int q;
   long double numero;

   tam=a->tam; coma=a->coma;

   //lee el bit de signo (£ltimo bit)
   signo=MAP_lee_un_bit_en_serie(map,indice,spc_dir,a,tam-1);
   if(signo) pe=0xffffffffffffffffull;
   else      pe=0;
   pf=0;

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
     if(pf==0xffffffffffffffffLL) pe++;
     pf++;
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


/*

int calcula_cantidad_de_bits_del_formato(struct MAP_FORMATO_DE_DATO *fd)
{
   int i,cont;

   for(i=0,cont=0;i<32;i++) {
    if(fd->dato_patron&(1<<i)) cont++;
   }
   fd->tam=1<<cont;

   return fd->tam;
}
*/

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
   if(parte_fraccionaria>=1) fd->error |= MAP_ERROR_DE_CONVERSION;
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










/**************************************************/



/* Asigna un n£mero entero de 32 bits en 'a' que puede tener
cualquier tama¤o */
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
     if(numero==0x80000000) n=numero;//correcci¢n por diferencia m¡nima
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
cualquier tama¤o */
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
     if(numero==0x8000000000000000LL) n=numero;//correcci¢n por diferencia m¡nima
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
cualquier tama¤o */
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

   _MAP_convierte_punto_flotante_en_punto_fijo_de_128_bits(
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


int MAP_escribe_double(MAP *map,
                       unsigned int spc_dato,
                       unsigned int spc_dir,
                       MAP_FORMATO_DE_DATO *a,
                       double d)
{
   convierte_punto_flotante_en_punto_fijo_64_bits(a,d);
   escribe_dato_distribuido(map,spc_dato,spc_dir,a);
}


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
   
   // tama¤o del elemento de procesamiento
   tam_de_ep=256;
   tam_bit=32;

   inicializa_datos(fd);


   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++)
    fd[i]->tipo=MAP_COMPLEMENTO_A_DOS;
   // fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;

   dto1=0x38;
   dir=0;
   MAP_configura_dato_b(fd[0],dto1,dir|0x0,0);
   MAP_configura_dato_b(fd[1],dto1,dir|0x1,0);
   MAP_configura_dato_b(fd[2],dto1,dir|0x2,0);
   
   MAP_configura_dato_b(fd[3],dto1,dir|0x3,0);
   MAP_configura_dato_b(fd[4],dto1,dir|0x4,0);
   MAP_configura_dato_b(fd[5],dto1,dir|0x5,0);
   MAP_configura_dato_b(fd[6],dto1,dir|0x6,0);
   MAP_configura_dato_b(fd[7],dto1,dir|0x7,0);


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

