/*****************************************************************************

             VERIFICA QUE NO HALLA NINGÈN TIPO DE CONFIGURACI‡N
                      PREVIA DEL SISTEMA DE SIMULACI‡N

  Autor: Diego Gerardo Larrosa
  Fecha: 18-03-04
*****************************************************************************/
#ifndef   __NCMAP__
#define   __NCMAP__

//NO PERMITE OTRO TIPO DE CONFIGURACI‡N
#ifdef _CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP
 #error Previa definici¢n de  _CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP
#endif
#ifdef _CANTIDAD_DE_SALTOS_MAP
 #error Previa definici¢n de _CANTIDAD_DE_SALTOS_MAP
#endif
#ifdef _CANTIDAD_DE_SALTOS_ADICIONAL_MAP
 #error Previa definici¢n de _CANTIDAD_DE_SALTOS_ADICIONAL_MAP
#endif
#ifdef _SALTO1_MAP
 #error Previa definici¢n de _SALTO1_MAP
#endif
#ifdef _CANTIDAD_DE_BITS_MAP
 #error Previa definici¢n de _CANTIDAD_DE_BITS_MAP
#endif
#ifdef NORMALIZA_PATRON_MAP
 #error Previa definici¢n de NORMALIZA_PATRON_MAP
#endif
#ifdef NO_NORMALIZA_PATRON_MAP
 #error Previa definici¢n de NO_NORMALIZA_PATRON_MAP
#endif
#ifdef NORMALIZA_PATRON_MASCARA_MAP
 #error Previa definici¢n de NORMALIZA_PATRON_MASCARA_MAP
#endif
#ifdef USUARIO_TIPO_DE_SALTO_MAP
 #error Previa definici¢n de USUARIO_TIPO_DE_SALTO_MAP
#endif

#endif

