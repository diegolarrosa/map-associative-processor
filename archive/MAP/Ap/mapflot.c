/*
  FUNCIONES PARA LA LECTURA Y LA ESCRITURA EN
  COMA FLOTANTE Y EN SERIE.

  Autor: Diego Gerardo Larrosa
  Fecha: 30-06-2005
*/

/**************************************************************************
                            COMA FLOTANTE
**************************************************************************/

#include<map/map2.h>
#include "map/ap/mapflot.h"

//#include "map/ap/mapext.c"
//#include "map/ap/mapadm.c"
//#include "map/ap/mapfap.c"
//#include "map/ap/maputil.c"
//#include "map/ap/maptabla.c"
//#include "map/ap/mapasig.c"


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
 - Trasladar la mantisa y el exponente.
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
  que fueron normalizadas a la derecha. Si hay normalizaci¢n a la
  derecha, el resultado de la otra normalizaci¢n es cero.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Trasladar el resultado.

  PASOS EN LA MULTIPLICACIàN:
  --------------------------
 - Trasladar mantisas.
 - Multiplicar mantisas.
 - Normalizar resultado.
 - Trasladar exponentes.
 - Sumar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Trasladar el resultado.

  PASOS EN LA DIVISIàN:
  --------------------
 - Trasladar mantisas.
 - Dividir mantisas.
 - Normalizar resultado.
 - Trasladar exponentes.
 - Restar exponentes.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Calcular desbordamiento al cero y al infinito.
 - Trasladar el resultado.

  PASOS EN LA RAÖZ CUADRADA:
  -------------------------
 - Trasladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra¡z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Trasladar el resultado.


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


  CORRECCIàN DE ERRORES EN EL DESBORDAMIENTO DE LA SUMA DE MANTISAS:
  -----------------------------------------------------------------

  Ejemplo de sumas de dos bits:
 ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄÂÄÄÄ¿
 ³-Primer n£mero  ³ 00³ 01³ 10³ 11³ 00³ 01³ 10³ 11³ 00³ 01³ 10³ 11³ 00³ 01³ 10³ 11³
 ³                ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³
 ³-Segundo n£mero ³ 00³ 00³ 00³ 00³ 01³ 01³ 01³ 01³ 10³ 10³ 10³ 10³ 11³ 11³ 11³ 11³
 ³                ³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³
 ³-Resultado      ³ 00³ 01³ 10³ 11³ 01³ 10³ 11³ 00³ 10³ 11³ 00³ 01³ 11³ 00³ 01³ 10³
 ³-Bit indicador  ³ 0 ³ 0 ³ 0 ³ 0 ³ 0 ³ 0 ³ 0 ³ 1 ³ 0 ³ 0 ³ 1 ³ 1 ³ 0 ³ 1 ³ 1 ³ 1 ³
 ³de signo de     ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³
 ³desbordamiento  ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³   ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ Suma decimal   ³  0³  1³ -2³ -1³  0³  1³ -2³ -1³  0³  1³ -2³ -1³  0³  1³ -2³ -1³
 ³                ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³+  ³
 ³                ³  0³  0³  0³  0³  1³  1³  1³  1³ -2³ -2³ -2³ -2³ -1³ -1³ -1³ -1³
 ³                ³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³ --³
 ³                ³  0³  1³ -2³ -1³  1³  2³ -1³  0³ -2³ -1³ -4³ -3³ -1³  0³ -3³ -2³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ Desbordamiento ³   ³   ³   ³   ³   ³ X ³   ³   ³   ³   ³ X ³ X ³   ³   ³ X ³   ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄÅÄÄÄ´
 ³ Signo          ³ + ³ + ³ - ³ - ³ + ³ + ³ - ³ + ³ - ³ - ³ - ³ - ³ - ³ + ³ - ³ - ³
 ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÁÄÄÄÙ

    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
********************************************************************/

/*
  CONVERSIàN DE REPRESENTACIàN SESGADA A COMPLEMENTO A DOS
  --------------------------------------------------------

 ÚÄÄÄÄÄÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
 ³  BINARIO   ³ MàDULO  ³ COMPL. A 2  ³ R. SESGADA  ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0000      ³    0    ³       0     ³      -7     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0001      ³    1    ³       1     ³      -6     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0010      ³    2    ³       2     ³      -5     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0011      ³    3    ³       3     ³      -4     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0100      ³    4    ³       4     ³      -3     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0101      ³    5    ³       5     ³      -2     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0110      ³    6    ³       6     ³      -1     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  0111      ³    7    ³       7     ³      -0     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1000      ³    8    ³      -8     ³      +0     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1001      ³    9    ³      -7     ³       1     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1010      ³   10    ³      -6     ³       2     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1011      ³   11    ³      -5     ³       3     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1100      ³   12    ³      -4     ³       4     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1101      ³   13    ³      -3     ³       5     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1110      ³   14    ³      -2     ³       6     ³
 ÃÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³  1111      ³   15    ³      -1     ³       7     ³
 ÀÄÄÄÄÄÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÄÄÄÄÙ

      PASOS:
  1- Si el bit m s significativo es uno, entonces, cambiarlo a cero,
   si no pasar al 'paso 2'.
  2- El bit m s significativo es cero. Incrementar uno, e invertir el
   bit de signo.
 
*/

/*
   FORMATO FLOTANTE "DOUBLE"
   -------------------------
 ÚÄÄÄÄÄÂÄÄÄÄÄÄÄÄÄÄÄÄÂÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿
 ³1 BIT³ 11 BITS    ³             52 BITS                          ³
 ÃÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÅÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´
 ³SIGNO³ EXPONENTE  ³             MANTISA                          ³
 ³     ³ SESGADO    ³                                              ³
 ÀÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ
 - LA MANTISA REPRESENTA 53 BITS. EL PRIMER BIT NO SE GUARDA
*/

/* Convierte flotante double en exponente y mantisa */
int MAP_convierte_flotante_d_en_exponente_y_mantisa(double numero,
                                                    double *e,
                                                    double *m,
                                                    int tmm)// tama¤o m ximo de mantisa
{
   long long int exp,mant,desp;
   union{
         double        d;// flotante
         long long int i;// entero
        } r;

   r.d=numero;
   exp=mant=r.i;

   mant&= 0x000fffffffffffffLL;
   mant|= 0x0010000000000000LL;
   if(exp&0x8000000000000000LL){
    mant=-mant;
   }
   exp&=0x7ff0000000000000LL;
   exp>>=52;
   //convierte de sesgado a c2
   if(exp&0x0000000000000400LL){// positivo
    exp&= 0xfffffffffffffBffLL;
   }
   else{// negativo
    exp++;
    if(exp&0x0000000000000400LL){// cero negativo
     exp&= 0xfffffffffffffBffLL;
    }
    else exp|=0xfffffffffffffC00LL;
   }
   if(tmm<64){
    if(tmm==32) desp=22;
    else if(tmm==16) desp=38;
    else if(tmm==8) desp=46;
    else desp=50;
   }
   else desp=0;

   mant>>=desp;
   exp-=(51-desp);
   
   *e=exp;
   *m=mant;

   return 0;
}

/* Convierte flotante double en exponente y mantisa
cc: con corrcci¢n del cero y de menor que dos
*/
int MAP_convierte_flotante_d_en_exponente_y_mantisa_cc(double numero,
                                                    double *e,
                                                    double *m,
                                                    int tmm)// tama¤o m ximo de mantisa
{
   long long int exp,mant,desp;
   int inc;
   union{
         double        d;// flotante
         long long int i;// entero
        } r;

   r.d=numero;
   exp=mant=r.i;

   if(numero==0.0){// correcci¢n del cero
    *e=-10000000000000000000000000000000000000000000000000.0;
    *m=0.0;
    return 0;
   }
   if((numero<2.0)&&(numero>-2.0)) inc=1;
   else                            inc=0;
   
   mant&=0x000fffffffffffffLL;
   mant|=0x0010000000000000LL;
   if(exp&0x8000000000000000LL){
    mant=-mant;
   }
   exp&=0x7ff0000000000000LL;
   exp>>=52;
   //convierte de sesgado a c2
   if(exp&0x0000000000000400LL){// positivo
    exp&= 0xfffffffffffffBffLL;
   }
   else{// negativo
    exp++;
    if(exp&0x0000000000000400LL){// cero negativo
     exp&= 0xfffffffffffffBffLL;
    }
    else exp|=0xfffffffffffffC00LL;
   }
   if(tmm<64){
    if(tmm==32) desp=22;
    else if(tmm==16) desp=38;
    else if(tmm==8) desp=46;
    else desp=50;
   }
   else desp=0;

   mant>>=desp+1;
   exp-=(50-desp+inc);
   
   *e=exp;
   *m=mant;

   return 0;
}


/* Corrige el cero, escribiendo el mínimo valor en el exponente
 Si la mantisa es cero escribe en el exponente: 100000...
 Ubicación de de los datos:
 
linea 1:   XXXX(mantisa)XXXXXX  | XXXX(exponente)XXXXXX
linea 2:   XXXXX(aux_m)XXXXXXX  | XXXXXX(aux_e)XXXXXXXX
 
linea 2:   XXXXXXXXXXXXXXXXX(aux_td)XXXXXXXXXXXXXXXXXXX // aux_m, aux_e y aux_td están en la misma línea
*/
int MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *mantisa,     // mantisa
        MAP_FORMATO_DE_DATO *aux_m,       // auxiliar de la mantisa
        MAP_FORMATO_DE_DATO *exponente,   // exponente
        MAP_FORMATO_DE_DATO *aux_e,       // auxiliar para el exponente
        MAP_FORMATO_DE_DATO *aux_td)      // auxiliar de tamaño doble
{
   unsigned int dto_mant,dto_exp,dto_mant1,dto_exp1,dto_td,dto_td1;
   unsigned int dir,dir1,dir_mant,dir_mant1,dir_aux,dir_aux_ant;
   unsigned int m_mant,m_aux;
   unsigned int primer_uno,_primer_uno;
   int tam_m,tam_e,tam,salto;

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto_mant1=mantisa->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir_mant1=mantisa->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto_mant=dto_mant1|spc_dato;
   dir_mant=dir_mant1|spc_dir;

   dto_exp1=exponente->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto_exp=dto_exp1|spc_dato;
   dir1=exponente->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir=dir1|spc_dir;

   dto_td1=aux_td->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto_td=dto_td1|spc_dato;
   
   //vertical
   m_mant=1<<(exponente->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m_aux=1<<(aux_e->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

   // COMIENZO DE LA CORRECCIÓN

   _primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   primer_uno=MAPU_primer_uno_de_dato(dto_mant1);
   tam=aux_td->tam>>1;
   //borra aux_td
   _F_MAP(map,0,0, 0, 0,dto_td,dir);
   _F_MAP(map,1,0,0,m_aux,dto_td,dir);
   //copia la mantisa en aux_m
   _F_MAP(map,0,0,m_mant,m_mant,dto_mant,dir_mant);
   _F_MAP(map,1,0, m_aux, m_aux,dto_mant,dir_mant);
   //Si hay un uno en cualquier lugar de aux_m, escribe uno en el primer bit de aux_m
   //Empezando por el último bit va comprobando y escribiendo bit por bit
   MAPLUE_compara_todos_ceros_descendente(map,spc_dato,dto_mant1,m_aux,dir_mant,MAP_SEL_P_INICIO);

//   dir_aux=dto_mant1;
//   dir_aux_ant=dir_aux;
//   while(dir_aux_ant>0){
//    if(dir_aux_ant!=dir_aux){
//     _F_MAP(map,0,0,m_aux,m_aux,spc_dato,dir_mant|dir_aux_ant);
//     salto=MAP_recorrido_con_salto_descendente(
//                map,dir_mant|dir_aux_ant,dir_mant|dir_aux,spc_dato,_primer_uno);
//     _F_MAP(map,2,salto,0,0,spc_dato,dir_mant|dir_aux);    
//     _F_MAP(map,1,0,m_aux,m_aux,spc_dato,dir_mant|dir_aux);    
//    }
//      
//    dir_aux_ant=dir_aux;   
//    dir_aux-=primer_uno;   
//   }

   _F_MAP(map,0,0,m_aux,m_aux,spc_dato,dir_mant);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_mant,dir,spc_dato,_primer_uno);
   _F_MAP(map,2,salto,0,0,spc_dato,dir);    
   _F_MAP(map,1,0,m_aux,m_aux,spc_dato,dir);    
   //borra aux_e menos el primer bit
   _F_MAP(map,0,0, 0,    0, dto_exp,dir);
   _F_MAP(map,0,0, 0,m_aux,spc_dato,dir);//deselecciona el primer bit
   _F_MAP(map,1,0, 0,m_aux, dto_exp,dir);
   //si el primer bit de aux_e es uno, escribe uno en todo aux_e
   _F_MAP(map,0,0,m_aux,m_aux,spc_dato,dir);
   MAPUE_expansion(map,spc_dato,dto_exp1,dir);
   _F_MAP(map,1,0,m_aux,m_aux,dto_exp,dir);
   //si aux_e es cero, borra el exponente y escribe 1 en la ultima posicion
   _F_MAP(map,0,0,     0, m_aux, dto_exp,dir);
   _F_MAP(map,1,0,     0,m_mant, dto_exp,dir);
   _F_MAP(map,1,0,m_mant,m_mant,spc_dato,dir|dto_exp1);

   return 0;
}



#ifndef DEFINE_FUNCIONES_COMA_FLOTANTE_EN_SERIE_MAP

/* Convierte flotante de exponente y mantisa en double */
int MAP_convierte_exponente_y_mantisa_en_flotante_d(double e,
                                                    double m,
                                                    double *numero)
{
   *numero=m*(pow2(e));

   return 0;
}

/* Asigna un n£mero flotante en 'exp' y 'mant', el cual puede tener
cualquier tama¤o */
int MAP_flot_d_asigna_en_serie(MAP *map,// puntero del bloque
        unsigned int indice,      // ¡ndice de la palabra
        unsigned int spc_dir_e,   // direcci¢n de la distribuci¢n compleja
        unsigned int spc_dir_m,   // direcci¢n de la distribuci¢n compleja
        // destino del n£mero
        MAP_FORMATO_DE_DATO *exp, // exponente
        MAP_FORMATO_DE_DATO *mant,// mantisa
        double numero)            // entrada
{
   double e,m;

   MAP_convierte_flotante_d_en_exponente_y_mantisa_cc(numero,&e,&m,mant->tam);

   MAP_asigna_flotante128_en_serie(map,indice,spc_dir_e,exp,e);
   MAP_asigna_flotante128_en_serie(map,indice,spc_dir_m,mant,m);

   return 0;
}

/* Lee un n£mero flotante en 'exp' y 'mant', en serie, el cual puede tener
cualquier tama¤o */
double MAP_flot_d_lee_en_serie(MAP *map,// puntero del bloque
        unsigned int indice,      // ¡ndice de la palabra
        unsigned int spc_dir_e,   // direcci¢n de la distribuci¢n compleja
        unsigned int spc_dir_m,   // direcci¢n de la distribuci¢n compleja
        // destino del n£mero
        MAP_FORMATO_DE_DATO *exp, // exponente
        MAP_FORMATO_DE_DATO *mant)// mantisa
{
   double e,m,numero;

   e=MAP_lee_flotante128_en_serie(map,indice,spc_dir_e,exp);
   m=MAP_lee_flotante128_en_serie(map,indice,spc_dir_m,mant);

   MAP_convierte_exponente_y_mantisa_en_flotante_d(e,m,&numero);

   return numero;
}

#endif





#ifndef DEFINE_FUNCIONES_COMA_FLOTANTE_DE_ASIGNACION_MAP

/* Asigna un n£mero flotante en 'exp' y 'mant', el cual puede tener
cualquier tama¤o */
int MAP_flot_d_asigna(MAP *map,// puntero del bloque
        // dato de la distribuci¢n compleja
        unsigned int spc_dato_e,
        unsigned int spc_dato_m,
        // direcci¢n de la distribuci¢n compleja
        unsigned int spc_dir_e,
        unsigned int spc_dir_m,
        // destino del n£mero
        MAP_FORMATO_DE_DATO *exp, // exponente
        MAP_FORMATO_DE_DATO *mant,// mantisa
        double numero)            // entrada
{
   double e,m;

   MAP_convierte_flotante_d_en_exponente_y_mantisa_cc(numero,&e,&m,mant->tam);

   MAP_asigna_flotante128(map,spc_dato_e,spc_dir_e,exp,e);
   MAP_asigna_flotante128(map,spc_dato_m,spc_dir_m,mant,m);

   return 0;
}

#endif





#ifndef DEFINE_FUNCIONES_COMA_FLOTANTE_CONVERSION_MAP

/* Convierte punto fijo en punto flotante
*/
int MAPOLUSE_convierte_punto_fijo_en_punto_flotante(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja

        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2
        unsigned int dato_mantisa,  // dato de la mantisa
        unsigned int dato_exponente,// dato del exponente
        int tam_mant,               // tama¤o de la mantisa
        int coma)                   // coma del punto fijo
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6;
   unsigned int dato_mantisa1;  // dato de la mantisa
   unsigned int dato_exponente1,dto_e;// dato del exponente
   int salto,tam,cont,i;
   unsigned int dto_completo;
   unsigned int dir_m_ultimo,dir_m_penultimo;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;

#if CANTIDAD_DE_BITS_MAP < 4
   return 1;//Error de sistema
#endif
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dato_mantisa1=dato_mantisa>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dato_exponente1=dato_exponente>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dto_e=dato_exponente1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m3|m4;
   m6=m2|m4;
   primer_uno=MAPU_primer_uno_de_dato(dto1);
   dir_m_ultimo=dato_mantisa1;
   dir_m_penultimo=dir_m_ultimo-primer_uno;

   tam=a->tam;
   if(tam<=2) return 0;

   b->tipo=MAP_COMPLEMENTO_A_DOS;
   b->coma=0;
   MAP_asigna_entero32(map,spc_dato,spc_dir,b,-coma);

   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);
   //borra b (menos el exponente)
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,0,0, 0,m2,spc_dato|dato_exponente1,dir);// resta la parte de exponente
   _F_MAP(map,1,0, 0,m2,dto,dir);

   dto_completo=dto1|(primer_uno-1);
   // Si es negativo escribe 1 en el £ltimo uno de b
   _F_MAP(map,0,0,m1,m1,spc_dato,dir|dto1);
   _F_MAP(map,1,0,m2,m2,spc_dato,dir|dto1);

   // si es negativo escribe 1 en todos los bits de x1
   //  traslada el bit negativo a la £ltima celda, y lo expande en x1
   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dto1,dir|dto_completo,spc_dato,primer_uno);
   _F_MAP(map,6,salto,0,0,spc_dato,dir|dto_completo);
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   // si a es negativo, se invierte 'como en complemento a 1'
   _F_MAP(map,0,0,m1|m3,m1|m3,dto,dir);
   _F_MAP(map,1,0,m4,m4|m1,dto,dir);
   _F_MAP(map,0,0,m3,m4|m3,dto,dir);
   _F_MAP(map,1,0,m1,m1,dto,dir);

   i=tam+2;
   do{
    //borra auxiliares
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m5,dto,dir);
    //copia a en x1
    _F_MAP(map,0,0,m1,m1,dto,dir);
    _F_MAP(map,1,0,m3,m3,dto,dir);
    //borra la parte de la mantisa, menos los £ltimos 2 bits, de x1
    _F_MAP(map,0,0,0,0,spc_dato|dato_mantisa1,dir);
    _F_MAP(map,0,0,0,m3,spc_dato,dir|dir_m_ultimo);// deselecciona £ltimo
    _F_MAP(map,0,0,0,m3,spc_dato,dir|dir_m_penultimo);// deselecciona penultimo
    _F_MAP(map,1,0,0,m3,spc_dato|dato_mantisa1,dir);
    // si hay un '1', el primer bit cambia a '1'
    MAPLUE_compara_todos_ceros_descendente(map,spc_dato,dto1,m3,dir,7);
    _F_MAP(map,0,0,m3,m3,spc_dato,dir);
    MAPUE_expansion(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0,m3,m3,dto,dir);
    //copia a en x2
    _F_MAP(map,0,0,m1,m1,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    
    MAPLUSE_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto1,dir,m4,1);
    // borrado y copiado condicional
    _F_MAP(map,0,0,m3,m3,dto,dir);
    _F_MAP(map,1,0, 0,m1,dto,dir);
    _F_MAP(map,0,0,m3|m4,m3|m4,dto,dir);
    _F_MAP(map,1,0,m1,m1,dto,dir);
    //escribe 1 en x2
    _F_MAP(map,0,0, 0, 0,dto_e,dir);
    _F_MAP(map,1,0,m4,m4,dto_e,dir);
    MAPLOUET3_incremento_cdym(map,spc_dato,dato_exponente1,dir,m2,m4,2);
    _F_MAP(map,0,0, m3,m6|m3,dto_e,dir);
    _F_MAP(map,1,0, m6,   m6,dto_e,dir);
    _F_MAP(map,0,0, m3,m4|m3,dto_e,dir);
    _F_MAP(map,1,0, m4,   m6,dto_e,dir);
    i--;
   }while(i>tam_mant);

   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);
   // Si es negativo
   _F_MAP(map,0,0,m2,m2,spc_dato,dir|dto1);
   // si es negativo escribe 1 en todos los bits de x1
   //  traslada el bit negativo a la £ltima celda, y lo expande en x1
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dto1,dir|dto_completo,spc_dato,primer_uno);
   _F_MAP(map,6,salto,0,0,spc_dato,dir|dto_completo);
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   // si a es negativo, se invierte 'como en complemento a 1'
   _F_MAP(map,0,0,m1|m3,m1|m3,dto,dir);
   _F_MAP(map,1,0,m4,m4|m1,dto,dir);
   _F_MAP(map,0,0,m3,m4|m3,dto,dir);
   _F_MAP(map,1,0,m1,m1,dto,dir);

   return 0;
}







/* Convierte punto flotante en punto fijo
- Previamente se tine que realizar una resta entre la coma del punto fijo y
el exponente.
*/
int MAPOLUSE_convierte_punto_flotante_en_punto_fijo(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja

        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3
        unsigned int dato_exponente,// dato del exponente
        int tam_exp)                // tama¤o del exponente
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4,m5, m6,m7;
   unsigned int dato_exponente1;// dato del exponente
   unsigned int dir_aux,dir_aux_ant;
   int salto,tam,cont,desp,pos;
   unsigned int dto_completo,dto_e;
   unsigned int primer_uno,_primer_uno;
   unsigned int m_suma1,m_suma2;

   
#if CANTIDAD_DE_BITS_MAP < 4
   return 1;//Error de sistema
#endif
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x3)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dato_exponente1=dato_exponente>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x3->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m5;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   m6=m3|m4|m5;
   m7=m4|m5;
   primer_uno=MAPU_primer_uno_de_dato(dto1);
   dto_e=dato_exponente1|spc_dato;

   tam=a->tam;
   if(tam<=2) return 0;

   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m5,m6,dto,dir);

   dto_completo=dto1|(primer_uno-1);
   // Si el exponente es negativo
   _F_MAP(map,0,0,m2,m2,spc_dato,dir|dato_exponente1);

   // si es negativo escribe 1 en todos los bits de x1
   //  traslada el bit negativo a la £ltima celda, y lo expande en x1
   _primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dato_exponente1,dir|dto_completo,spc_dato,_primer_uno);
   _F_MAP(map,6,salto,0,0,spc_dato,dir|dto_completo);
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);

   // invierte
   _F_MAP(map,0,0, 0,m2,dto_e,dir);
   _F_MAP(map,1,0,m4,m4,dto_e,dir);
   MAPLOUET3_incremento_cdym(map,spc_dato,dato_exponente1,dir,
                             m4,m5,MAP_SEL_P_MEDIO);
   _F_MAP(map,0,0, 0,m7,dto_e,dir);
   _F_MAP(map,1,0,m7,m7,dto_e,dir);
   _F_MAP(map,0,0, 0,m5,dto_e,dir);
   _F_MAP(map,1,0,m5,m7,dto_e,dir);
   // si el exponente es negativo, se invierte
   _F_MAP(map,0,0,m3,m3,dto_e,dir);
   _F_MAP(map,1,0, 0,m2,dto_e,dir);
   _F_MAP(map,0,0,m4|m3,m4|m3,dto_e,dir);
   _F_MAP(map,1,0,m2,m2,dto_e,dir);

   desp=1;
   dir_aux=0;
   // desplazamiento a la derecha, exponente negativo
   while((desp<tam)&&(dato_exponente1>=dir_aux)){
    //borra auxiliares
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m7,dto,dir);
    //copia a en x2
    _F_MAP(map,0,0,m1,m1,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    MAPLUSE_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto1,dir,m4,desp);
    pos=tam-1-desp;
    if(pos>=0)
     MAPOLUE_expande_el_bit_de_signo_cdym(map,spc_dato,dto1,dir,m4,m5,pos);
    //borra x5
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m5,dto,dir);
    //compara bit por bit
    _F_MAP(map,0,0,m2,m2,spc_dato,dir|dir_aux);
    if(dir_aux){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_aux,dir,spc_dato,_primer_uno);
     _F_MAP(map,2,salto,0,0,spc_dato,dir);
    }
    MAPUE_expansion(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0,m5,m5,dto,dir);
    
    // si el exponente es negativo y x5 es 1, copia x2 en a
    _F_MAP(map,0,0,m3|m5,m3|m5,dto,dir);
    _F_MAP(map,1,0, 0,m1,dto,dir);
    _F_MAP(map,0,0,m4|m3|m5,m4|m3|m5,dto,dir);
    _F_MAP(map,1,0,m1,m1,dto,dir);
                                                  
    desp<<=1;
    dir_aux+=primer_uno;
   }
   //borra x2
   _F_MAP(map,0,0,0, 0,dto,dir);
   _F_MAP(map,1,0,0,m4,dto,dir);
   //copia el signo de a en todo x2
   _F_MAP(map,0,0,m1,m1,spc_dato,dir|dto1);
   salto=MAP_recorrido_con_salto_descendente(
                map,dir|dto1,dir,spc_dato,_primer_uno);
   _F_MAP(map,2,salto,0,0,spc_dato,dir);   
   MAPUE_expansion(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);

   //copia b en x3
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);
   _F_MAP(map,0,0,m2,m2,dto,dir);
   _F_MAP(map,1,0,m5,m5,dto,dir);
   dir_aux_ant=dir_aux;
   // cuando el desplazamiento es mayor que tam, escribe el signo en a
   while(dato_exponente1>=dir_aux){
    if(dir_aux_ant!=dir_aux){//transporta los unos al último lugar
     _F_MAP(map,0,0,m5,m5,spc_dato,dir|dir_aux_ant);
     salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux_ant,dir|dir_aux,spc_dato,_primer_uno);
     _F_MAP(map,6,salto,0,0,spc_dato,dir|dir_aux);
     _F_MAP(map,1,0,m5,m5,spc_dato,dir|dir_aux);    
    }
    if(dir_aux==dato_exponente1){//termina
     //borra x3 menos el último
     _F_MAP(map,0,0,0, 0,dto,dir);
     _F_MAP(map,0,0,0,m5,spc_dato,dir|dir_aux);
     _F_MAP(map,1,0,0,m5,dto,dir);
     //compara bit por bit
     _F_MAP(map,0,0,m5,m5,spc_dato,dir|dir_aux);
     if(dir_aux){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_aux,dir,spc_dato,_primer_uno);
      _F_MAP(map,2,salto,0,0,spc_dato,dir);
     }
     MAPUE_expansion(map,spc_dato,dto1,dir);
     _F_MAP(map,1,0,m5,m5,dto,dir);
     
     // si el exponente es negativo y x3 es 1, copia x2 en a
     _F_MAP(map,0,0,m3|m5,m3|m5,dto,dir);
     _F_MAP(map,1,0, 0,m1,dto,dir);
     _F_MAP(map,0,0,m4|m3|m5,m4|m3|m5,dto,dir);
     _F_MAP(map,1,0,m1,m1,dto,dir);    
    }
    dir_aux_ant=dir_aux;                                              
    dir_aux+=primer_uno;
   }

   desp=1;
   dir_aux=0;
   // desplazamiento a la izquierda, exponente positivo
   while(desp<tam){
    //borra auxiliares
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m7,dto,dir);
    //copia a en x2
    _F_MAP(map,0,0,m1,m1,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    MAPLUSE_desplazamiento_a_la_izquierda_pot2(map,spc_dato,dto1,dir,m4,desp);
    //compara bit por bit
    _F_MAP(map,0,0,m2,m2,spc_dato,dir|dir_aux);
    if(dir_aux){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_aux,dir,spc_dato,_primer_uno);
     _F_MAP(map,2,salto,0,0,spc_dato,dir);
    }
    MAPUE_expansion(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0,m5,m5,dto,dir);

   // si el exponente es positivo, copia x2 en a
   _F_MAP(map,0,0,m5,m3|m5,dto,dir);
   _F_MAP(map,1,0,0,m1,dto,dir);
   _F_MAP(map,0,0,m4|m5,m4|m3|m5,dto,dir);
   _F_MAP(map,1,0,m1,m1,dto,dir);
                                                  
    desp<<=1;
    dir_aux+=primer_uno;
   }
   
// NO HACE FALTA CORREGIR EL EXPONENTE

//   //borra auxiliares x2 y x3
//   _F_MAP(map,0,0, 0, 0,dto,dir);
//   _F_MAP(map,1,0, 0,m7,dto,dir);
//   // invierte
//   _F_MAP(map,0,0, 0,m2,dto_e,dir);
//   _F_MAP(map,1,0,m4,m4,dto_e,dir);
//   MAPLOUET3_incremento_cdym(map,spc_dato,dato_exponente1,dir,
//                             m4,m5,MAP_SEL_P_MEDIO);
//   _F_MAP(map,0,0, 0,m7,dto_e,dir);
//   _F_MAP(map,1,0,m7,m7,dto_e,dir);
//   _F_MAP(map,0,0, 0,m5,dto_e,dir);
//   _F_MAP(map,1,0,m5,m7,dto_e,dir);
//   // si el exponente es negativo, se invierte
//   _F_MAP(map,0,0,m3,m3,dto_e,dir);
//   _F_MAP(map,1,0, 0,m2,dto_e,dir);
//   _F_MAP(map,0,0,m4|m3,m4|m3,dto_e,dir);
//   _F_MAP(map,1,0,m2,m2,dto_e,dir);

   return 0;
}







/* Transforma entre dos numeros flotantes
*/
int MAPOLUSE_transforma_punto_flotante(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja

        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2
        unsigned int dato_mantisa,  // dato de la mantisa
        unsigned int dato_exponente,// dato del exponente
        int tam_mant)               // tama¤o de la mantisa
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5,m6;
   unsigned int dato_mantisa1;  // dato de la mantisa
   unsigned int dato_exponente1,dto_e;// dato del exponente
   int salto,tam,cont,i;
   unsigned int dto_completo;
   unsigned int dir_m_ultimo,dir_m_penultimo;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;

#if CANTIDAD_DE_BITS_MAP < 4
   return 1;//Error de sistema
#endif
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x2)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dato_mantisa1=dato_mantisa>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dato_exponente1=dato_exponente>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dto_e=dato_exponente1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m3|m4;
   m6=m2|m4;
   primer_uno=MAPU_primer_uno_de_dato(dto1);
   dir_m_ultimo=dato_mantisa1;
   dir_m_penultimo=dir_m_ultimo-primer_uno;

   tam=a->tam;
   if(tam<=2) return 0;

   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);
   //borra b (menos el exponente)
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,0,0, 0,m2,spc_dato|dato_exponente1,dir);// resta la parte de exponente
   _F_MAP(map,1,0, 0,m2,dto,dir);

   dto_completo=dto1|(primer_uno-1);
   // Si es negativo escribe 1 en el £ltimo uno de b
   _F_MAP(map,0,0,m1,m1,spc_dato,dir|dto1);
   _F_MAP(map,1,0,m2,m2,spc_dato,dir|dto1);

   // si es negativo escribe 1 en todos los bits de x1
   //  traslada el bit negativo a la £ltima celda, y lo expande en x1
   primer_uno=0;//MAP_primer_uno_de_dato(spc_dato);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dto1,dir|dto_completo,spc_dato,primer_uno);
   _F_MAP(map,6,salto,0,0,spc_dato,dir|dto_completo);
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   // si a es negativo, se invierte 'como en complemento a 1'
   _F_MAP(map,0,0,m1|m3,m1|m3,dto,dir);
   _F_MAP(map,1,0,m4,m4|m1,dto,dir);
   _F_MAP(map,0,0,m3,m4|m3,dto,dir);
   _F_MAP(map,1,0,m1,m1,dto,dir);

   i=tam+2;
   do{
    //borra auxiliares
    _F_MAP(map,0,0,0, 0,dto,dir);
    _F_MAP(map,1,0,0,m5,dto,dir);
    //copia a en x1
    _F_MAP(map,0,0,m1,m1,dto,dir);
    _F_MAP(map,1,0,m3,m3,dto,dir);
    //borra la parte de la mantisa, menos los £ltimos 2 bits, de x1
    _F_MAP(map,0,0,0,0,spc_dato|dato_mantisa1,dir);
    _F_MAP(map,0,0,0,m3,spc_dato,dir|dir_m_ultimo);// deselecciona £ltimo
    _F_MAP(map,0,0,0,m3,spc_dato,dir|dir_m_penultimo);// deselecciona penultimo
    _F_MAP(map,1,0,0,m3,spc_dato|dato_mantisa1,dir);
    // si hay un '1', el primer bit cambia a '1'
    MAPLUE_compara_todos_ceros_descendente(map,spc_dato,dto1,m3,dir,7);
    _F_MAP(map,0,0,m3,m3,spc_dato,dir);
    MAPUE_expansion(map,spc_dato,dto1,dir);
    _F_MAP(map,1,0,m3,m3,dto,dir);
    //copia a en x2
    _F_MAP(map,0,0,m1,m1,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    
    MAPLUSE_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto1,dir,m4,1);
    // borrado y copiado condicional
    _F_MAP(map,0,0,m3,m3,dto,dir);
    _F_MAP(map,1,0, 0,m1,dto,dir);
    _F_MAP(map,0,0,m3|m4,m3|m4,dto,dir);
    _F_MAP(map,1,0,m1,m1,dto,dir);
    //escribe 1 en x2
    _F_MAP(map,0,0, 0, 0,dto_e,dir);
    _F_MAP(map,1,0,m4,m4,dto_e,dir);
    MAPLOUET3_incremento_cdym(map,spc_dato,dato_exponente1,dir,m2,m4,2);
    _F_MAP(map,0,0, m3,m6|m3,dto_e,dir);
    _F_MAP(map,1,0, m6,   m6,dto_e,dir);
    _F_MAP(map,0,0, m3,m4|m3,dto_e,dir);
    _F_MAP(map,1,0, m4,   m6,dto_e,dir);
    i--;
   }while(i>tam_mant);

   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m5,dto,dir);
   // Si es negativo
   _F_MAP(map,0,0,m2,m2,spc_dato,dir|dto1);
   // si es negativo escribe 1 en todos los bits de x1
   //  traslada el bit negativo a la £ltima celda, y lo expande en x1
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir|dto1,dir|dto_completo,spc_dato,primer_uno);
   _F_MAP(map,6,salto,0,0,spc_dato,dir|dto_completo);
   MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m3,m3,dto,dir);
   // si a es negativo, se invierte 'como en complemento a 1'
   _F_MAP(map,0,0,m1|m3,m1|m3,dto,dir);
   _F_MAP(map,1,0,m4,m4|m1,dto,dir);
   _F_MAP(map,0,0,m3,m4|m3,dto,dir);
   _F_MAP(map,1,0,m1,m1,dto,dir);

   return 0;
}

#endif


#ifndef DEFINE_FUNCIONES_PARA_COMA_FLOTANTE_ORDENA_DATOS_MAP

/* Ordena los datos
*/
int MAPOLUE_ordena_flotante(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato 1
        MAP_FORMATO_DE_DATO *b,     // dato 2
        MAP_FORMATO_DE_DATO *s1,    // mayor
        MAP_FORMATO_DE_DATO *s2,    // menor
        MAP_FORMATO_DE_DATO *x1)    // auxiliar que contiene la informaci{on en el primer bit
{
   unsigned int   m1,m2,m3,m4,m5, m6;
   unsigned int dto1;
   unsigned int dir1;
   unsigned int dto,dir,dir_suma,dto_suma;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;
   unsigned int spc_dir=_spc_dir;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_UNIFORME;

   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,s1)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,s2)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto1);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto1,spc_dir|dir1)) return MAP_ERR_FLOT|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(s1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(s2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m5;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
#endif
   dto=spc_dato|dto1;
   dir=spc_dir|dir1;

   m6=m3|m4;
   
   // borra x1 menos el primer bit
   _F_MAP(map,0,0,0, 0,dto,dir);
   _F_MAP(map,0,0,0,m5,spc_dato,dir);// deselecciona si el primer bit es '1'
   _F_MAP(map,1,0,0,m5,dto,dir);
   // borra s1 y s2
   _F_MAP(map,0,0,0, 0,dto,dir);
   _F_MAP(map,1,0,0,m6,dto,dir);
   // expande el primer bit de x1 en x1
   _F_MAP(map,0,0,m5,m5,spc_dato,dir);
   MAPUE_expansion(map,spc_dato,dto1,dir);
   _F_MAP(map,1,0,m5,m5,dto,dir);

   // si x1 es '1', copia a en s1 y b en s2
   _F_MAP(map,0,0,m1|m5,m1|m5,dto,dir);
   _F_MAP(map,1,0,   m3,   m3,dto,dir);
   _F_MAP(map,0,0,m2|m5,m2|m5,dto,dir);
   _F_MAP(map,1,0,   m4,   m4,dto,dir);
   // si x1 es '0', copia a en s2 y b en s1
   _F_MAP(map,0,0,m1,m1|m5,dto,dir);
   _F_MAP(map,1,0,m4,   m4,dto,dir);
   _F_MAP(map,0,0,m2,m2|m5,dto,dir);
   _F_MAP(map,1,0,m3,   m3,dto,dir);

   return 0;
}

/* Copia 'a' o 'b' en s
- si x1 es '1' copia a, si es '0' copia b
*/
int MAPOLUE_ordena_flotante2(MAP *map, // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // dato 1
        MAP_FORMATO_DE_DATO *b,     // dato 2
        MAP_FORMATO_DE_DATO *s,     // salida
        MAP_FORMATO_DE_DATO *x1)    // auxiliar que contiene la informaci{on en el primer bit
{
   unsigned int   m1,m2,m3,m4;
   unsigned int dto1;
   unsigned int dir1;
   unsigned int dto,dir,dir_suma,dto_suma;
   unsigned int primer_uno;
   unsigned int m_suma1,m_suma2;
   unsigned int spc_dir=_spc_dir;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_FLOT|MAP_ERR_FD_NO_UNIFORME;

   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,s)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_FLOT|MAP_ERR_FD_DISTINTO;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto1);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto1,spc_dir|dir1)) return MAP_ERR_FLOT|MAP_ERR_SP_UBICACION_E;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(s->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_FLOT|MAP_ERR_SP_SUPERPOSICION;
#endif
   dto=spc_dato|dto1;
   dir=spc_dir|dir1;

   // borra s
   _F_MAP(map,0,0,0, 0,dto,dir);
   _F_MAP(map,1,0,0,m3,dto,dir);

   // si x1 es '1', copia a en s
   _F_MAP(map,0,0,m1|m4,m1|m4,dto,dir);
   _F_MAP(map,1,0,   m3,   m3,dto,dir);
   // si x1 es '0', copia b en s
   _F_MAP(map,0,0,m2,m2|m4,dto,dir);
   _F_MAP(map,1,0,m3,   m3,dto,dir);

   return 0;
}


#endif



#ifndef DEFINE_FUNCIONES_FLOTANTE_ERROR_DE_SUMA_MAP

/* Detecta error en la suma
- En el £ltimo bit de x1, queda el signo del desbordamiento (si hay)
- En el pen£ltimo bit de x1, queda el indicador de desbordamiento
   1: desbordamiento
   0: no hay desbordamiento
*/
int MAPOLUE_flot_detecta_error_en_la_suma(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        // datos de la suma
        MAP_FORMATO_DE_DATO *a,     // operando 1
        MAP_FORMATO_DE_DATO *b,     // operando 2
        MAP_FORMATO_DE_DATO *r,     // resultado
        // salida
        MAP_FORMATO_DE_DATO *x1)    // auxiliar 1
{
   unsigned int dto1,dir1,dto,dir,m1,m2,m3,m4, m5;
   unsigned int dir_penultimo;
   int salto;
   unsigned int dto_completo,dir_suma;
   unsigned int primer_uno,ultimo_uno;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(a,b)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;//O
   if(MAP_compara_formato_de_dato(a,r)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(a,x1)) return MAP_ERR_SUMA|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dto=dto1|spc_dato;
   dir=dir1|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dto1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(r->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   m_suma1=m_suma2=m1;
   m_suma2|=m2;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m3;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   m5=m1|m2|m3;
   dir_penultimo=dto1&(dto1<<1);
   dir_suma=dir|dir_penultimo;
   //borra el pen£ltimo bit de x1
   _F_MAP(map,0,0, 0, 0,spc_dato,dir_suma);
   _F_MAP(map,1,0, 0,m4,spc_dato,dir_suma);
   // Si los operandos son positivos y el resultado es negativo
   _F_MAP(map,0,0,m3,m5,spc_dato,dir|dto1);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dto1,dir_suma,spc_dato,0);
   _F_MAP(map,3,salto,m4,m4,spc_dato,dir_suma);// Escribe uno en el pen£ltimo bit de x1
   // Si los operandos son negativos y el resultado es positivo
   _F_MAP(map,0,0,m1|m2,m5,spc_dato,dir|dto1);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dto1,dir_suma,spc_dato,0);
   _F_MAP(map,3,salto,m4,m4,spc_dato,dir_suma);// Escribe uno en el pen£ltimo bit de x1

   return 0;
}

#endif



#ifndef DEFINE_FUNCIONES_FLOT_REDONDEO_MAP

/* Redondeo al cero, al menos infinito y al mas infinito
*/
int MAPLUE_flot_redondeo(MAP *map,// puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *m,     // mantisa
        MAP_FORMATO_DE_DATO *e,     // exponente
        MAP_FORMATO_DE_DATO *d,     // dato para el redondeo (los dos £ltimos bits)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, de tama¤o doble
        int seleccion_de_proceso)
{
   unsigned int dtom,dirm,dtoe,dire,dtod,dird,dtox1,dirx1;
   unsigned int dto_m,dir_m,dto_e,dir_e,dto_d,dir_d;
   unsigned int dto,dir;
   unsigned int mm,me,md,mx1;
   unsigned int dir_ultimo_d,dir_penultimo_d;// de dato
   unsigned int dir_ultimo_m,dir_penultimo_m;// de mantisa
   unsigned int dir_ultimo_e;// de exponente
   int salto;
   unsigned int dto_completo,dir_suma;
   unsigned int primer_uno,ultimo_uno;
   unsigned int m_suma1,m_suma2;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(m)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_alineacion_formato_de_dato(m)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_alineacion_formato_de_dato(d)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_LINEAL;//L

   if(MAP_controla_uniforme_formato_de_dato(m)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U
   if(MAP_controla_uniforme_formato_de_dato(e)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U
   if(MAP_controla_uniforme_formato_de_dato(d)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U
   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_SUMA|MAP_ERR_FD_NO_UNIFORME;//U

#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dtom=m->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dirm=m->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dtoe=e->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dire=e->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dtod=d->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dird=d->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dtox1=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dirx1=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto=dtox1|spc_dato;
   dir=dirx1|spc_dir;
   dto_m=dtom|spc_dato;
   dir_m=dirm|spc_dir;
   dto_e=dtoe|spc_dato;
   dir_e=dire|spc_dir;
   dto_d=dtod|spc_dato;
   dir_d=dird|spc_dir;
#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   dir&=~dto;  //pone cero en los bits que dto posee uno
   dir_m&=~dto_m;  //pone cero en los bits que dto posee uno
   dir_e&=~dto_e;  //pone cero en los bits que dto posee uno
   dir_d&=~dto_d;  //pone cero en los bits que dto posee uno
   if(MAP_controla_ubicacion_de_seleccion_por_patron(dtox1,dir)) return MAP_ERR_SUMA|MAP_ERR_SP_UBICACION_E;//E
#endif
   //vertical
   mm=1<<(m->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   me=1<<(e->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   md=1<<(d->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   mx1=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   if(mm!=me) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;// Tiene que superponerse
   //superposici¢n
   m_suma1=m_suma2=mm;
   m_suma2|=mx1;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
   
   m_suma1=m_suma2=md;
   m_suma2|=mx1;
   if(m_suma1==m_suma2) return MAP_ERR_SUMA|MAP_ERR_SP_SUPERPOSICION;
#endif

   primer_uno=MAPU_primer_uno_de_dato(dtox1);

   dir_ultimo_d=dtod;dir_penultimo_d=dtod&(dtod<<1);// de dato
   dir_ultimo_m=dtom;dir_penultimo_m=dtom&(dtom<<1);// de mantisa
   dir_ultimo_e=dtoe;// de exponente

   // Redondeo al cero
   if(seleccion_de_proceso&MAP_FLOTANTE_REDONDEO_AL_CERO){
   //si el dato es (11.........), escribe cero
   _F_MAP(map,0,0,md,md,spc_dato,dir_d|dir_ultimo_d);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_d|dir_ultimo_d,dir_d|dir_penultimo_d,spc_dato,0);
   _F_MAP(map,2,salto,md,md,spc_dato,dir_d|dir_penultimo_d);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_d|dir_penultimo_d,dir,spc_dato,0);
   _F_MAP(map,2,salto,0,0,spc_dato,dir);
   MAPUE_expansion(map,spc_dato,dtox1,dir);
   _F_MAP(map,1,0,0,mm,dto,dir);
   _F_MAP(map,1,0,mm,mm,spc_dato,dir_e|dir_ultimo_e);
   }
   
   // Redondeo al mas infinito
   if(seleccion_de_proceso&MAP_FLOTANTE_REDONDEO_AL_INFINITO){
   //borra x1
   _F_MAP(map,0,0, 0,  0,dto,dir);
   _F_MAP(map,1,0, 0,mx1,dto,dir);
   //si el dato es (01.........), escribe cero
   _F_MAP(map,0,0,0,md,spc_dato,dir_d|dir_ultimo_d);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_d|dir_ultimo_d,dir_d|dir_penultimo_d,spc_dato,0);
   _F_MAP(map,2,salto,md,md,spc_dato,dir_d|dir_penultimo_d);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_d|dir_penultimo_d,dir,spc_dato,0);
   _F_MAP(map,2,salto,0,0,spc_dato,dir);
   MAPUE_expansion(map,spc_dato,dtox1,dir);
   _F_MAP(map,1,0,mx1,mx1,dto,dir);
   _F_MAP(map,0,0,mm,mm,spc_dato,dir_m|dir_ultimo_m);// deselecciona ultimo bit de mantisa
   _F_MAP(map,0,0,mm,mm,spc_dato,dir_m|dir_penultimo_m);// deselecciona penultimo bit de mantisa
   _F_MAP(map,1,0,mm,mm,dto_m,dir_m);
   _F_MAP(map,1,0,me,me,dto_e,dir_e);
   _F_MAP(map,1,0, 0,me,spc_dato,dir_e|dir_ultimo_m);// escribe '1' en el £ltimo bit del exponente
   // copia el signo inverso de la mantisa en el resto de los bits (menos el £ltimo y el pen£ltimo)
   _F_MAP(map,0,0,mm|mx1,mm|mx1,spc_dato,dir_m|dir_ultimo_m);
   salto=MAP_recorrido_con_salto_descendente(
              map,dir_m|dir_ultimo_m,dir_m,spc_dato,0);
   _F_MAP(map,2,salto,0,0,spc_dato,dir_m);
   MAPUE_expansion(map,spc_dato,dtom,dir_m);
   _F_MAP(map,0,0,0,mm,spc_dato,dir_m|dir_ultimo_m);// deselecciona ultimo bit de mantisa
   _F_MAP(map,0,0,0,mm,spc_dato,dir_m|dir_penultimo_m);// deselecciona penultimo bit de mantisa
   _F_MAP(map,1,0,0,mm,dto_m,dir_m);
   }

   return 0;
}

#endif

