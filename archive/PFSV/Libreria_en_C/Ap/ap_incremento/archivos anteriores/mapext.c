/*****************************************************************************
                   EXTENSIÓN DEL SISTEMA DE SIMULACIàN
                   DE LA MEMORIA ASOCIATIVA

CREADOR: DIEGO GERARDO LARROSA
FECHA: 18-10-04
*****************************************************************************/
#ifndef   __MAPEXT__
#define   __MAPEXT__


#if CANTIDAD_DE_BITS_MAP == 1
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   0
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO   0x0
#else
#if CANTIDAD_DE_BITS_MAP == 2
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   1
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO   0x1
#else
#if CANTIDAD_DE_BITS_MAP == 4
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   2
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO   0x3
#else
#if CANTIDAD_DE_BITS_MAP == 8
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   3
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO   0x7
#else
#if CANTIDAD_DE_BITS_MAP == 16
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   4
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO   0xf
#else
#if CANTIDAD_DE_BITS_MAP == 32
 #define MAP_CONSTANTE_DE_DESPLAZAMIENTO   5
 #define MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO  0x1f
#endif 
#endif
#endif
#endif
#endif
#endif


/*****************************************************************************
                         SALTOS EN CASCADA
*****************************************************************************/

/*
- LOS SALTOS NO ADICIONALES SE UTILIZAN PARA ENUMERAR LA SERIE, CON UN PATRàN
LàGICO, Y TIENEN QUE ESTAR ORDENADOS EN FORMA CRECIENTE.
EJEMPLO:
    1,2,4,8,16
    1,4,16,64
    1,8,64
- LOS SALTOS ADICIONALES ROMPEN EL PATRàN ANTERIOR, Y TAMBIN TIENEN QUE ESTAR
ORDENADOS EN FORMA CRECIENTE. NO ES NECESARIO QUE SEAN MAYORES QUE LOS SALTOS
ANTERIORES

*/

/* LOS SALTOS EN CASCADA SON "ASIMTRICOS" CUANDO LOS ASCENDENTES SON DISTINTOS
A LOS DESCENDENTES
*/

/*                          ASCENDENTES                                     */
/* INDICA LA CANTIDAD DE SALTOS EN CASCADA ASIMTRICOS Y ASCENDENTES */
#define CANTIDAD_DE_SALTOS_ASIMETRICOS_A_MAP                                 0

/* INDICA LA CANTIDAD DE SALTOS ADICIONALES EN CASCADA ASIMTRICOS Y
ASCENDENTES */
#define CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_A_MAP                       0

/* DEFINE EL PRIMER SALTO EN CASCADA ASIMTRICO ASCENDENTE */
#define SALTO1_AA_MAP                                                        1

/*                          DESCENDENTES                                    */
/* INDICA LA CANTIDAD DE SALTOS EN CASCADA ASIMTRICOS Y DESCENDENTES */
#define CANTIDAD_DE_SALTOS_ASIMETRICOS_D_MAP                                 0

/* INDICA LA CANTIDAD DE SALTOS ADICIONALES EN CASCADA ASIMTRICOS Y
DESCENDENTES */
#define CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_D_MAP                       0

/* DEFINE EL PRIMER SALTO EN CASCADA ASIMTRICO DESCENDENTE */
#define SALTO1_AD_MAP                                                        1


/********************* SALTOS POR UBICACIàN *********************************/

/* EN ESTE CASO LA CANTIDAD DE SALTOS EN CASCADA DEPENDE LE LA UBICACIàN DE LA
CELDA. ES DECIR QUE TODAS LAS CELDAS NO TIENEN LOS MISMOS SALTOS EN CASCADA
*/

/*
- SALTOS POR UBICACIàN UNO
*/

/* CANTIDAD DE SALTOS POR UBICACIàN UNO */
#define CANTIDAD_DE_SALTOS_POR_UBICACION_1_MAP                               0

/* VALOR DE LA POTENCIA DEL SALTO POR UBICACIàN UNO */
#define SALTOS_POR_UBICACION_1_VALOR_DE_LA_POTENCIA_MAP                      0

/* CON 1 HABILITA LOS SALTOS POR UBICACIàN ASCENDENTES */
#define HABILITA_SALTOS_POR_UBICACION_1_A_MAP                                0

/* CON 1 HABILITA LOS SALTOS POR UBICACIàN DESCENDENTES */
#define HABILITA_SALTOS_POR_UBICACION_1_D_MAP                                0

/*
- SALTOS POR UBICACIàN DOS
*/

/* CANTIDAD DE SALTOS POR UBICACIàN DOS */
#define CANTIDAD_DE_SALTOS_POR_UBICACION_2_MAP                               0

/* VALOR DE LA POTENCIA DEL SALTO POR UBICACIàN DOS */
#define SALTOS_POR_UBICACION_2_VALOR_DE_LA_POTENCIA_MAP                      0

/* CON 1 HABILITA LOS SALTOS POR UBICACIàN ASCENDENTES */
#define HABILITA_SALTOS_POR_UBICACION_2_A_MAP                                0

/* CON 1 HABILITA LOS SALTOS POR UBICACIàN DESCENDENTES */
#define HABILITA_SALTOS_POR_UBICACION_2_D_MAP                                0


/********** CONSTANTE QUE INDICA QUE HAY UN SÓLO SALTO EN CASCADA ***********/
//SALTOS SIMÉTRICOS
#if CANTIDAD_DE_SALTOS_MAP != 0
 //mas de un salto en cascada
 #define UN_SALTO_EN_CASCADA_MAP                                             0
#endif
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_ADICIONAL_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif

//SALTOS ASIMÉTRICOS
//ASCENDENTE
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_ASIMETRICOS_A_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_A_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif
//DESCENDENTE
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_ASIMETRICOS_D_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_D_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif

//SALTOS POR UBICACIÓN
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_POR_UBICACION_1_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif
#ifndef UN_SALTO_EN_CASCADA_MAP
 #if CANTIDAD_DE_SALTOS_POR_UBICACION_2_MAP != 0
  //mas de un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            0
 #endif
#endif

//FIN DE DEFINICIÓN
#ifndef UN_SALTO_EN_CASCADA_MAP
  //un salto en cascada
  #define UN_SALTO_EN_CASCADA_MAP                                            1
#endif


#ifndef DEFINE_FUNCIONES_DE_EXTENSION_DEL_SISTEMA_MAP

/* Busca en el sistema, el ¡ndice del mayor salto en cascada que
se inicia en 'desde', sin pasar a 'hasta' */
int MAP_busca_maximo_salto_en_cascada(
                 int *desde,// dirección por patrón de inicio
                 int hasta, // dirección por patrón final
                 int dto)   // dato de la selección por patrón, sirve para
                            //calcular salto en cascada por ubicación
{//Devuelve el ¡ndice del salto en cascada
   int i,j,salto,dif;
   int aux1,aux2,q;

   dif=hasta-(*desde);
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

   return salto;
}

#endif

#endif

