/*
  **************COMA FLOTANTE****************

  PRUEBA FUNCIONES DEL ARCHIVO " mapfap.c"
  Funciones:
  ---------

- Aritm‚tica:

- Funciones matem ticas:

- Funciones para la comparaci¢n:

- Conversi¢n (coma fija y coma flotante):

  FECHA: 12-02-2005
  CREADOR: DIEGO GERARDO LARROSA
*/


/* Anula las funciones para coma flotante de normalizaci¢n
 definidas en 'mapfap' */
#define DEFINE_FUNCIONES_PARA_COMA_FLOTANTE_NORMALIZA_MAP


//Cambia la configuraci¢n
//#include "cmap_01.h"
//#include "cmap_02.h"
#include "cmap_03.h"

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
/*
int _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f)
{
   F_MAP(map, a,b,c,d,e,f);
   cambia_instruccion(a,b,c,d,e,f);

   vg_numero_de_instruccion++;
   imprime_cadena("                                    ");
   printf("N§ de instr:%5d",vg_numero_de_instruccion);

   muestra_valores_de_la_memoria_MAP();
}
*/

/**************************************************/


/***************************************************
          Desarrollo previo de "mapfap.c"

          Funciones de manipulaci¢n de bits
          *************************************
*/

















/* CONSTANTES PARA LA DETECCIàN DE ERRORES EN LAS FUNCIONES
*/
/* FORMATO DE DATO */
/*
#define MAP_ERR_FD_NO_LINEAL         1 // ocupa mas de una l¡nea
#define MAP_ERR_FD_DISTINTO          2 // formato distinto
#define MAP_ERR_FD_NO_UNIFORME       3 // dato no uniforme
#define MAP_ERR_FD_EN_REPRESENTACION 4 // incorrecta representaci¢n de enteros
#define MAP_ERR_FD_OTRO              5 // otro error en el formato
*/

/* SELECCIàN POR PATRàN */
/*
#define MAP_ERR_SP_UBICACION_E       8 // ubicaci¢n no especial
#define MAP_ERR_SP_UBICACION_I       9 // ubicaci¢n no especial inversa
#define MAP_ERR_SP_SIN_SEPARACION   10 // no posee separaci¢n
#define MAP_ERR_SP_S_DISTINTO       11 // separaci¢n distinta
#define MAP_ERR_SP_SUPERPOSICION    12 // los datos se superponen
#define MAP_ERR_SP_L_DISTINTO       13 // no est n en la misma l¡nea
#define MAP_ERR_SP_OTRO             14 // otro error en la selecci¢n
#define MAP_ERR_SP_DISTINTO         15 // selecci¢n por patr¢n distinta
*/

/* PARA LA FUNCIàN
*/
/*
#define MAP_ERR_BOOL                16 // error en funci¢n booleana
#define MAP_ERR_COMP                32 // error en funci¢n de comparaci¢n
#define MAP_ERR_CMPL                48 // error en funci¢n de complemento
#define MAP_ERR_CONV                64 // error en funci¢n de conversi¢n
#define MAP_ERR_DESP                80 // error en funci¢n de desplazamiento
#define MAP_ERR_INCR                96 // error en funci¢n de incremento y decremento
#define MAP_ERR_MBIT               112 // error en funci¢n de manipulaci¢n de bits
#define MAP_ERR_MULT               128 // error en la multiplicaci¢n
#define MAP_ERR_SUMA               144 // error en la suma
#define MAP_ERR_REST               160 // error en la resta
#define MAP_ERR_DIVI               176 // error en la divisi¢n
#define MAP_ERR_RAIZ               192 // error en la ra¡z cuadrada
#define MAP_ERR_PROC               208 // error en funci¢n de procesamiento
#define MAP_ERR_FLOT               224 // error en funci¢n de coma flotante
*/




/*******************************************************************
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE

  Est  basado en el sistema de coma fija o punto fijo.

            CARACTERÖSTICAS:
            ---------------
 - Mantisa y exponente en complemento a dos
 - El m ximo tama¤o de la mantisa, es el m ximo tama¤o de un
  n£mero en punto fijo
 - El m ximo tama¤o del exponente, es la mitad del m ximo
  tama¤o de un n£mero en punto fijo
 - En la normalizaci¢n se dejan dos bits de signo, a la
  izquierda. De esta manera se evita el desbordamiento en la
  suma y la resta, y se simplifica la ra¡z cuadrada.
 - Al invertir la mantisa, no se incrementa.
 
  NORMALIZACIàN:
  -------------
  Se dejan dos bits de signo, a la izquierda. Permite la
 simplificaci¢n de algunos c lculos, pero se pierde un bit en la
 mantisa. De esta manera, una mantisa de 32 bits en realidad
 posee 31 bits £tiles.

  PASOS EN LA SUMA Y LA RESTA:
  ---------------------------
 - Transladar la mantisa y el exponente.
 - Comparar los exponentes.
 - Ordenar las mantisas y los exponentes, como resultado de la
  comparaci¢n. El mayor arriba.
 - Restar exponentes.
 - Ordenar la coma de la mantisa de abajo.
 - Sumar o restar mantisas.
 - Normalizar resultado a la derecha, para prevenir desbordamiento.
 - Normalizar resultado.
 - Agrupar las normalizaciones, por medio del decremento del
  exponente, resultado de la normalizaci¢n, para las mantisas
  que fueron normalizadas a la derecha.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Transladar el resultado.

  PASOS EN LA MULTIPLICACIàN:
  --------------------------
 - Transladar mantisas.
 - Multiplicar mantisas.
 - Normalizar resultado.
 - Transladar exponentes.
 - Sumar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Transladar el resultado.

  PASOS EN LA DIVISIàN:
  --------------------
 - Transladar mantisas.
 - Dividir mantisas.
 - Normalizar resultado.
 - Transladar exponentes.
 - Restar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Transladar el resultado.

  PASOS EN LA RAÖZ CUADRADA:
  -------------------------
 - Transladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra¡z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Transladar el resultado.


        REPRESENTACIàN DE NéMEROS CON DESBORDAMIENTO:
        --------------------------------------------
  Ejemplos:
  
 - Mantisa:............. 8 bits
 - Exponente:........... 4 bits
 
  CERO:
  ----
  1000 00000000
  
  + infinito:
  ----------
  0111 00111111

  - infinito:
  ----------
  0111 11000000

    
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
********************************************************************/


// PREVIO PREVIO PREVIO
#ifndef MAP_ERR_FLOT
 #define MAP_ERR_FLOT               0 // error en funci¢n de coma flotante
#endif



/*   NORMALIZACIàN:
     -------------
 EJEMPLO: (exponente 4 bits, mantisa 8 bits)

 No normalizado:
  0011 00010000 =  16 x 2^3 = 16 x 8 = 128

 Normalizado:
  0010 00100000 =  32 x 2^2 = 32 x 4 = 128

*/

/*
int MAPLUI_rellena_con_unos_ultimo_uno(MAP *map,  // puntero del bloque
        unsigned int spc_dato, // dato de la distribuci¢n compleja
        unsigned int dto1,     // dato
        unsigned int m,        // m scara
        unsigned int dir,      // direcci¢n
        int seleccion_de_proceso)

*/



/* Desplazamiento de bits a la izquierda condicionado.
 Con 'n_bits' potencia de dos.
 cond: condicionado
*/
int MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m scara del dato desplazado
        unsigned int m2,            // m scara del condicionador
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   int salto;
   unsigned int dir_aux,
                dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   primer_uno=MAPU_primer_uno_de_dato(dto);
   if(n_bits==1){// Menor desplazamiento
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;
    //primera parte de desplazamiento
    _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
    _F_MAP(map,1,0, 0,m1,dto_suma,dir);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,6,salto,m2,m2,dto_suma,dir);
    _F_MAP(map,1,0,m1,m1,dto_suma,dir);
    //borra primer bit
    _F_MAP(map,1,0,0,m1,spc_dato,dir);

    return 0;
   }

   if(n_bits==2){
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;

    for(i=0;i<2;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
     _F_MAP(map,1,0, 0,m1,dto_suma,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,dto_suma,primer_uno);
     _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir,dto_suma,primer_uno);
     _F_MAP(map,6,salto,m2,m2,dto_suma,dir);
     _F_MAP(map,1,0,m1,m1,dto_suma,dir);
     //borra primer bit
     _F_MAP(map,1,0, 0,m1,spc_dato,dir);
    }
    return 0;
   }
   
   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

#if UN_SALTO_EN_CASCADA_MAP != 1   
   q=MAP_busca_salto_multiple_ascendente(primer_uno,dir_aux2);
   if(q==0){
    //Comprobaci¢n salto por salto
    q=1;
    dto_suma=spc_dato|dto_aux;
    for(i=0;i<=aux;i+=primer_uno){
     j=dir|i;
     if(i<=dto_resto) dir_suma=j|dir_aux2;
     else             dir_suma=j&(~dir_aux2);
     salto=MAP_busca_maximo_salto_en_cascada(&j,dir_suma,dto_suma);
     if(j!=dir_suma){//no contiene el salto requerido
      q=0;
      break;
     }
    }
   }
#else
   q=0;
#endif

   if(q==0){//el desplazamiento se divide en dos partes
    MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(
           map,spc_dato,dto,dir,m1,m2,dir_aux);
    MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(
           map,spc_dato,dto,dir,m1,m2,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
   _F_MAP(map,1,0, 0,m1,dto_suma,dir);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,6,salto,0,0,dto_suma,dir_suma);
   _F_MAP(map,6,salto,m2,m2,dto_suma,dir);
   _F_MAP(map,1,0,m1,m1,dto_suma,dir);
   //borra primer bit
   _F_MAP(map,1,0,0,m1,spc_dato|dto_resto,dir);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m1,dto_suma,dir_suma);
   _F_MAP(map,6,salto,0,0,dto_suma,dir);
   //no selecciona los primeros bits, no pueden tener uno
   _F_MAP(map,0,0,m1|m2,m1|m2,spc_dato|dto_resto,dir);

   _F_MAP(map,6,salto,m2,m2,dto_suma,dir_suma);
   _F_MAP(map,1,0,m1,m1,dto_suma,dir_suma);

   return 0;
}

/* Desplazamiento de bits a la derecha condicionado.
 Con 'n_bits' potencia de dos
 cond: condicionado
*/
int MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int dto,           // dato
        unsigned int dir,           // direcci¢n
        unsigned int m1,            // m scara del dato desplazado
        unsigned int m2,            // m scara del condicionador
        int n_bits)                 // cantidad de bits desplazados
{
   int i,j,q;
   int salto;
   unsigned int dir_aux,  // salto en cascada
                dto_aux,  // primera parte del dato
                dto_resto;// segunda parte del dato
   unsigned int aux,dir_aux2;
   unsigned int dir_suma,dto_suma;
   int indice;
   unsigned int primer_uno;

   primer_uno=MAPU_primer_uno_de_dato(dto);
   if(n_bits==1){// Menor desplazamiento
    dir_aux=primer_uno>>1;

    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;
    //primera parte de desplazamiento
    _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
    _F_MAP(map,1,0, 0,m1,dto_suma,dir);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir_suma,dir,dto_suma,primer_uno);
    _F_MAP(map,2,salto,m2,m2,dto_suma,dir);
    _F_MAP(map,1,0,m1,m1,dto_suma,dir);
    //borra £ltimo bit
    _F_MAP(map,1,0,0,m1,spc_dato,dir|dto);

    return 0;
   }

   if(n_bits==2){
    dir_aux=primer_uno>>1;
    dir_suma=dir|dir_aux;
    dto_suma=spc_dato|dto;

    for(i=0;i<2;i++){
     // Desplaza un bit a la vez
     _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
     _F_MAP(map,1,0, 0,m1,dto_suma,dir);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir,dir_suma,dto_suma,primer_uno);
     _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma,dir,dto_suma,primer_uno);
     _F_MAP(map,2,salto,m2,m2,dto_suma,dir);
     _F_MAP(map,1,0,m1,m1,dto_suma,dir);
     //borra £ltimo bit
     _F_MAP(map,1,0, 0,m1,spc_dato,dir|dto);
    }
    
    return 0;
   }

   // para n_bits >= 4
   dir_aux=n_bits>>1;//salto

   indice=indice_de_desplazamiento(n_bits);
   dto_aux=dto&(dto<<indice);//selecciona todas las partes
   dto_resto=dto&(~(dto<<(indice-1)));//selecciona los bits consecutivos a desplazar
   dir_aux2=dto&((~dto_aux)&(~dto_resto));
   aux=dto&(~(dto<<indice));//para comprobar salto por salto

#if UN_SALTO_EN_CASCADA_MAP != 1   
   q=MAP_busca_salto_multiple_descendente(primer_uno,dir_aux2);
   if(q==0){
    //Comprobaci¢n salto por salto
    q=1;
    dto_suma=spc_dato|dto_aux;
    for(i=0;i<=aux;i+=primer_uno){
     j=dir|i;
     if(i<=dto_resto) dir_suma=j|dir_aux2;
     else             dir_suma=j&(~dir_aux2);
     salto=MAP_busca_maximo_salto_en_cascada(&j,dir_suma,dto_suma);
     if(j!=dir_suma){//no contiene el salto requerido
      q=0;
      break;
     }
    }
   }
#else
   q=0;
#endif
   
   if(q==0){//el desplazamiento se divide en dos partes
    MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(
           map,spc_dato,dto,dir,m1,m2,dir_aux);
    MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(
           map,spc_dato,dto,dir,m1,m2,dir_aux);
    return 0;
   }
   
   dto_suma=spc_dato|dto_aux|dto_resto;
   dir_suma=dir|dir_aux2;
   //primera parte de desplazamiento
   _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m1,dto_suma,dir_suma);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_suma,dir,dto_suma,primer_uno);
   _F_MAP(map,2,salto,0,0,dto_suma,dir);
   
   _F_MAP(map,2,salto,m2,m2,dto_suma,dir_suma);
   _F_MAP(map,1,0,m1,m1,dto_suma,dir_suma);
   //borra £ltimo bit
   _F_MAP(map,1,0,0,m1,spc_dato|dto_resto,dir_suma|dto_aux);

   //segunda parte de desplazamiento
   _F_MAP(map,0,0,m1|m2,m1|m2,dto_suma,dir);
   _F_MAP(map,1,0, 0,m1,dto_suma,dir);
   _F_MAP(map,2,salto,0,0,dto_suma,dir_suma);
   //no selecciona los £ltimos bits, no pueden tener uno
   _F_MAP(map,0,0,m1|m2,m1|m2,spc_dato|dto_resto,dir_suma|dto_aux);

   _F_MAP(map,2,salto,m2,m2,dto_suma,dir);
   _F_MAP(map,1,0,m1,m1,dto_suma,dir);

   return 0;
}

/* Ordena la coma de 'a'.
 "el tama¤o de 'b' es menor o igual a 'a'"
*/
int MAPLUSE_ordena_la_coma(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato a normalizar
        MAP_FORMATO_DE_DATO *b,     // dato de la normalizaci¢n
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   int j,aux;
   unsigned int   m1,  m2,  m3;
   unsigned int dto1,dto2,dto3;
   unsigned int dir1,dir2,dir3;
   int salto;
   unsigned int dto,dir,dir_suma,dto_suma;
   unsigned int dir_aux,dto_aux;
   unsigned int primer_uno,mascara_primer_uno,ultimo_uno;
   unsigned int m_suma1,m_suma2;
   int n_desplazamiento;
   unsigned int spc_dir=_spc_dir;
   unsigned int dir_lee,dir_ant;// direcci¢n para saber si se realiza un desplazamiento.

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_UNIFORME;

   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto3=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir3=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto1);
   ultimo_uno=MAPU_ultimo_uno_de_dato(dto1);
   mascara_primer_uno=primer_uno-1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto1,spc_dir|dir1)) return MAP_ERR_FLOT|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto1&1) return MAP_ERR_FLOT|MAP_ERR_SP_SIN_SEPARACION;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_FLOT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto3)) return MAP_ERR_FLOT|MAP_ERR_SP_S_DISTINTO;
   
   if(dir1!=dir2) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
#endif
   dto=spc_dato|dto1;
   dir=spc_dir|dir1;

   ///////////////////////////////////////////////////////////
   // COMIENZO
   ///////////////////////////////////////////////////////////
   //       a,   b,  x1
   //int   m1,  m2,  m3

   dir_aux=dto2;// el tama¤o de 'b' es menor o igual a 'a'
   aux=indice_de_desplazamiento(a->tam)-1;
   dir_lee=aux*primer_uno;
   dir_suma=dir|dto1;

   if(dir_aux>dir_lee){// busca desplazamiento completo
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,m3,m3,dto,dir);// borra x1
    _F_MAP(map,0,0,0,m2,spc_dato,dir|dir_aux);
    dir_ant=dir_aux;
    dir_aux-=primer_uno;
    while(dir_aux>dir_lee){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_ant,dir|dir_aux,spc_dato,0);
     _F_MAP(map,2,salto,0,m2,spc_dato,dir|dir_aux);
     dir_ant=dir_aux;
     dir_aux-=primer_uno;
    }
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_ant,dir,spc_dato,0);
    _F_MAP(map,2,salto,0,0,spc_dato,dir);
    MAPUE_expansion(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0,0,m3,dto,dir);
    // desplazamiento completo
    _F_MAP(map,0,0,m3,m1|m3,spc_dato,dir_suma);// positivo
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir_suma|mascara_primer_uno,spc_dato,0);
    _F_MAP(map,6,salto,0,0,spc_dato,dir_suma|mascara_primer_uno);
    MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0, 0,m1,dto,dir);
    _F_MAP(map,0,0,m1|m3,m1|m3,spc_dato,dir_suma);// negativo
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma,dir_suma|mascara_primer_uno,spc_dato,0);
    _F_MAP(map,6,salto,0,0,spc_dato,dir_suma|mascara_primer_uno);
    MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0,m1,m1,dto,dir);
   }

   n_desplazamiento=a->tam>>1;
   while(n_desplazamiento){
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m3,dto,dir);// borra x1
    _F_MAP(map,0,0,m2,m2,spc_dato,dir|dir_lee);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_lee,dir,spc_dato,0);
    _F_MAP(map,2,salto,0,0,spc_dato,dir);
    MAPUE_expansion(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0,m3,m3,dto,dir);
    MAPLUSE_desplazamiento_a_la_derecha_pot2_cond(
             map,spc_dato,dto1,dir,m1,m3,n_desplazamiento);
    // hay que expandir el signo
    ////////
//////////////////////////////////////


    dir_lee-=primer_uno;
    n_desplazamiento>>=1;
   }
   if(dir_lee==0){
    _F_MAP(map,0,0,m2,m2,spc_dato,dir);
    MAPUE_expansion(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0,m3,m3,dto,dir);
   }















/*
   n_desplazamiento=a->tam>>1;

   _F_MAP(map,0,0,0, 0,dto,dir);
   _F_MAP(map,1,0,0,m2,dto,dir);// borra r
   while(n_desplazamiento){
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m4,dto,dir);// borra x2
    _F_MAP(map,0,0,m3,m3,spc_dato,dir|dir_lee);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_lee,dir,spc_dato,0);
    _F_MAP(map,2,salto,0,0,spc_dato,dir);
    MAPUE_expansion(map,spc_dato,dto1,dir);
    // escribe dato
    _F_MAP(map,1,0,m2,m2,spc_dato,dir|dir_esc);
    // escribe auxiliar condicional
    _F_MAP(map,1,0,m4,m4,dto,dir);
    // desplazamientos a la izquerda, condicionados por x2
    MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(
             map,spc_dato,dto1,dir,m1,m4,n_desplazamiento);
    MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(
             map,spc_dato,dto1,dir,m3,m4,n_desplazamiento);

    dir_aux>>=1;
    dir_esc-=primer_uno;
    dir_lee|=dir_aux;
    n_desplazamiento>>=1;
    //dto_aux=dto1&(dto_aux<<1);
   }

   //  dir_suma=dir|dto1;
   // auxiliar indicador de desplazamiento
   // borra r,x1,x2
   _F_MAP(map,0,0,0,0,dto,dir);
   _F_MAP(map,1,0,0,m2|m3|m4,dto,dir);
   // lee el signo y expande
   _F_MAP(map,0,0,m1,m1,spc_dato,dir_suma);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir_suma,dir_suma|mascara_primer_uno,spc_dato,0);
   _F_MAP(map,6,salto,0,0,spc_dato,dir_suma|mascara_primer_uno);
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   // copia a en x1, invierte para los negativos
   _F_MAP(map,0,0,m1,m1|m4,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   _F_MAP(map,0,0,m4,m1|m4,dto,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);

   // intercambia datos con el auxiliar de ubicaci¢n inversa
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi1,r);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,xi1);
   // procesa
   MAPLUI_rellena_con_unos_ultimo_uno(
            map,spc_dato,dto1,m3,dir|mascara_primer_uno,7);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi1,x2);
   // recupera xi1
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,r,xi1);
   MAPLO_not(map,spc_dato,spc_dir,x2,x1);
   MAPLUSE_desplazamiento_a_la_izquierda(map,spc_dato,spc_dir,x1,2);

   ///////////////////////////////////////////////////////////
   // NORMALIZACIàN
   ///////////////////////////////////////////////////////////
   dir_aux=ultimo_uno;
   dir_lee=dir_aux;
   //dto_aux=dto1&(dto1<<1);
   aux=indice_de_desplazamiento(a->tam)-1;
   dir_esc=aux*primer_uno;
   n_desplazamiento=a->tam>>1;

   _F_MAP(map,0,0,0, 0,dto,dir);
   _F_MAP(map,1,0,0,m2,dto,dir);// borra r
   while(n_desplazamiento){
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m4,dto,dir);// borra x2
    _F_MAP(map,0,0,m3,m3,spc_dato,dir|dir_lee);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_lee,dir,spc_dato,0);
    _F_MAP(map,2,salto,0,0,spc_dato,dir);
    MAPUE_expansion(map,spc_dato,dto1,dir);
    // escribe dato
    _F_MAP(map,1,0,m2,m2,spc_dato,dir|dir_esc);
    // escribe auxiliar condicional
    _F_MAP(map,1,0,m4,m4,dto,dir);
    // desplazamientos a la izquerda, condicionados por x2
    MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(
             map,spc_dato,dto1,dir,m1,m4,n_desplazamiento);
    MAPLUSE_desplazamiento_a_la_izquierda_pot2_cond(
             map,spc_dato,dto1,dir,m3,m4,n_desplazamiento);

    dir_aux>>=1;
    dir_esc-=primer_uno;
    dir_lee|=dir_aux;
    n_desplazamiento>>=1;
    //dto_aux=dto1&(dto_aux<<1);
   }
*/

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
   int dto,dir;
   int primer_uno,m,aux1,aux2;
   int pos;

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   MAP_inicializa_tabla();
   
   // tama¤o del elemento de procesamiento
   tam_de_ep=128;
   tam_bit=32;

   inicializa_datos(fd);
/*
   MAP_configura_dato_b(fd[0],0x7c,0x0,0);
   MAP_configura_dato_b(fd[1],0x7c,0x1,0);
   MAP_configura_dato_b(fd[2],0x7c,0x2,0);
*/

   MAP_configura_dato_b(fd[0],0xf0,0x0,0);
   MAP_configura_dato_b(fd[1],0xf0,0x1,0);
   MAP_configura_dato_b(fd[2],0xf0,0x2,0);
   MAP_configura_dato_b(fd[3],0xf0,0x3,0);
   MAP_configura_dato_b(fd[4],0xf0,0x4,0);

/*
  // incremento de dos bits
   MAP_configura_dato_b(fd[0],0x4,0x0,0);
   MAP_configura_dato_b(fd[1],0x4,0x1,0);
   MAP_configura_dato_b(fd[2],0x4,0x2,0);
*/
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
   aux1=0xe;
   aux2=0x1;
   primer_uno=MAP_primer_uno_de_dato(aux1);
   m=MAP_calcula_seleccion_por_patron_int(
          aux1,aux2,MASCARA_DATOS_CELDA_MAP+1,primer_uno);
   clrscr();
   printf("dto:%d, dir:%d,....... m:%d",aux1,aux2,m);
   imprime_int(m,1,3);
   getch();
//   exit(0);

///////////
////////////
//////////////
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
   MAP_asigna_flotante128_en_serie(map,0,0,fd[0],-7);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[1],21.5);
   MAP_asigna_flotante128_en_serie(map,0,0,fd[2],5);

   imprime_cadena(" Escribe celdas");
   muestra_valores_de_la_memoria_MAP();

/*****************************/


   vg_numero_de_instruccion=0;
   imprime_cadena(" MAPLUSE_normaliza_2bs        ");
   //int MAPLUSE_normaliza_2bs(MAP *map, // puntero del bloque
   //        unsigned int spc_dato,      // dato de la distribuci¢n compleja
   //        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
   //        MAP_FORMATO_DE_DATO *a,     // dato a normalizar
   //        MAP_FORMATO_DE_DATO *r,     // dato de la normalizaci¢n
   //        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
   //        MAP_FORMATO_DE_DATO *x2)    // auxiliar 2
   i=MAPLUSE_normaliza_2bs(map,0,0,fd[0],fd[1],fd[2],fd[3]);
   imprime_cadena(" Fin de MAPLUSE_normaliza_2bs ");
   printf(" s:%d",i);
   if(muestra_valores_de_la_memoria_MAP()==27) exit(0);
   v_g_controla_instruccion=1;

   ////////////////////////////////////////////
   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

