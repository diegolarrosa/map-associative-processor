/*
  FUNCIONES DE COMPLEMENTO DE LA LIBRERÖA "mapfap.c"
  SIRVE PARA ASIGNAR VALORES DIRECTOS
  

  Funciones:
  ---------
-  de asignaci¢n

  Autor: Diego Gerardo Larrosa
  Fecha: 02-12-2004
*/

#include "map/ap/mapfap.h"
#include "map/ap/mapasig.h"


#ifndef DEFINE_FUNCIONES_DE_ASIGNACION_MAP



/* Asigna un n£mero entero de 32 bits en 'a' que puede tener
cualquier tama¤o */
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
     if(numero==0x80000000) n=numero;//correcci¢n por diferencia m¡nima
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
cualquier tama¤o */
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
   *pe=(unsigned long long int)x;
   parte_entera=*pe;
   parte_fraccionaria=x-parte_entera;
   *pf=(unsigned long long int)((parte_fraccionaria*(long double)((unsigned long long int)(1LL)<<63))*
       (long double)2.0f);

   return 0;
}

/* Asigna un n£mero flotante de 64 bits en 'a' que puede tener
cualquier tama¤o */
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

#endif
