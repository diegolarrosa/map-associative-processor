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
#ifndef CANTIDAD_DE_SALTOS_ASIMETRICOS_A_MAP
 #define CANTIDAD_DE_SALTOS_ASIMETRICOS_A_MAP                                0
#endif

/* INDICA LA CANTIDAD DE SALTOS ADICIONALES EN CASCADA ASIMTRICOS Y
ASCENDENTES */
#ifndef CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_A_MAP
 #define CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_A_MAP                      0
#endif

/* DEFINE EL PRIMER SALTO EN CASCADA ASIMTRICO ASCENDENTE */
#ifndef SALTO1_AA_MAP
 #define SALTO1_AA_MAP                                                       1
#endif

/*                          DESCENDENTES                                    */
/* INDICA LA CANTIDAD DE SALTOS EN CASCADA ASIMTRICOS Y DESCENDENTES */
#ifndef CANTIDAD_DE_SALTOS_ASIMETRICOS_D_MAP
 #define CANTIDAD_DE_SALTOS_ASIMETRICOS_D_MAP                                0
#endif

/* INDICA LA CANTIDAD DE SALTOS ADICIONALES EN CASCADA ASIMTRICOS Y
DESCENDENTES */
#ifndef CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_D_MAP
 #define CANTIDAD_DE_SALTOS_ADICIONAL_ASIMETRICOS_D_MAP                      0
#endif

/* DEFINE EL PRIMER SALTO EN CASCADA ASIMTRICO DESCENDENTE */
#ifndef SALTO1_AD_MAP
 #define SALTO1_AD_MAP                                                       1
#endif


/********************* SALTOS POR UBICACIàN *********************************/

/* EN ESTE CASO LA CANTIDAD DE SALTOS EN CASCADA DEPENDE LE LA UBICACIàN DE LA
CELDA. ES DECIR QUE TODAS LAS CELDAS NO TIENEN LOS MISMOS SALTOS EN CASCADA
*/

/*
- SALTOS POR UBICACIàN UNO
*/

/* CANTIDAD DE SALTOS POR UBICACIàN UNO */
#ifndef CANTIDAD_DE_SALTOS_POR_UBICACION_1_MAP
 #define CANTIDAD_DE_SALTOS_POR_UBICACION_1_MAP                              0
#endif

/* VALOR DE LA POTENCIA DEL SALTO POR UBICACIàN UNO */
#ifndef SALTOS_POR_UBICACION_1_VALOR_DE_LA_POTENCIA_MAP
 #define SALTOS_POR_UBICACION_1_VALOR_DE_LA_POTENCIA_MAP                     0
#endif

/* CON 1 HABILITA LOS SALTOS POR UBICACIàN ASCENDENTES */
#ifndef HABILITA_SALTOS_POR_UBICACION_1_A_MAP
 #define HABILITA_SALTOS_POR_UBICACION_1_A_MAP                               0
#endif

/* CON 1 HABILITA LOS SALTOS POR UBICACIàN DESCENDENTES */
#ifndef HABILITA_SALTOS_POR_UBICACION_1_D_MAP
 #define HABILITA_SALTOS_POR_UBICACION_1_D_MAP                               0
#endif

/*
- SALTOS POR UBICACIàN DOS
*/

/* CANTIDAD DE SALTOS POR UBICACIàN DOS */
#ifndef CANTIDAD_DE_SALTOS_POR_UBICACION_2_MAP
 #define CANTIDAD_DE_SALTOS_POR_UBICACION_2_MAP                              0
#endif

/* VALOR DE LA POTENCIA DEL SALTO POR UBICACIàN DOS */
#ifndef SALTOS_POR_UBICACION_2_VALOR_DE_LA_POTENCIA_MAP
 #define SALTOS_POR_UBICACION_2_VALOR_DE_LA_POTENCIA_MAP                     0
#endif

/* CON 1 HABILITA LOS SALTOS POR UBICACIàN ASCENDENTES */
#ifndef HABILITA_SALTOS_POR_UBICACION_2_A_MAP
 #define HABILITA_SALTOS_POR_UBICACION_2_A_MAP                               0
#endif

/* CON 1 HABILITA LOS SALTOS POR UBICACIàN DESCENDENTES */
#ifndef HABILITA_SALTOS_POR_UBICACION_2_D_MAP
 #define HABILITA_SALTOS_POR_UBICACION_2_D_MAP                               0
#endif


/********** CONSTANTE QUE INDICA QUE HAY UN SÓLO SALTO EN CASCADA ***********/
//SALTOS SIMÉTRICOS

#if CANTIDAD_DE_SALTOS_MAP > 1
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


/* Encuentra y devuelve el primer uno de 'dto'
*/
int MAP_primer_uno_de_dato(int dto)
{
   int i;
   
   for(i=1;!(dto&i);i<<=1);

   return i;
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
                 int dto)   // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n
{//Devuelve el ¡ndice del salto en cascada
#if UN_SALTO_EN_CASCADA_MAP == 1
   int j,hasta_mas;

   if(desde>hasta) hasta_mas=hasta+MAP_primer_uno_de_dato(dto);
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

   if(desde>hasta) hasta_mas=hasta+MAP_primer_uno_de_dato(dto);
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
                 int dto)   // dato de la selecci¢n por patr¢n, sirve para
                            //calcular salto en cascada por ubicaci¢n
{//Devuelve el ¡ndice del salto en cascada
#if UN_SALTO_EN_CASCADA_MAP == 1
   int j;

   if(desde<hasta) j=desde+MAP_primer_uno_de_dato(dto);
   else j=desde;
   j--;
   while(hasta<j){
    _F_MAP(map,2,0, 0, 0,dto,j);
    j--;
   }

   return 0;
#else
   int j,salto;

   if(desde<hasta) j=desde+MAP_primer_uno_de_dato(dto);
   else j=desde;
   salto=MAP_busca_maximo_salto_en_cascada(&j,hasta,dto);
   while(hasta<j){
    _F_MAP(map,2,salto, 0, 0,dto,j);
    salto=MAP_busca_maximo_salto_en_cascada(&j,hasta,dto);
   }

   return salto;
#endif
}


#endif

#endif

