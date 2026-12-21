/*****************************************************************************

                 VERIFICA LA CONFIGURACI‡N DE : "cmap.h"

           SIRVE PARA VERIFICAR LA COMPATIBILIDAD DEL SISTEMA
                    EN VARIOS ARCHIVOS DE LIBRER÷A

CREADOR: DIEGO GERARDO LARROSA
FECHA: 03-03-04
*****************************************************************************/

#if CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP  !=  6
 #error CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP  !=  6, incompatible
#endif

#if CANTIDAD_DE_SALTOS_MAP  <  1
 #error CANTIDAD_DE_SALTOS_MAP  <  1, incompatible
#endif
/*
#if CANTIDAD_DE_SALTOS_ADICIONAL_MAP  <  0
 #error CANTIDAD_DE_SALTOS_ADICIONAL_MAP  <  0, incompatible
#endif
*/
#if SALTO1_MAP  !=  1
 #error SALTO1_MAP  !=  1, incompatible
#endif

#if CANTIDAD_DE_BITS_MAP  !=  4
 #error CANTIDAD_DE_BITS_MAP  !=  4, incompatible
#endif

#ifdef USUARIO_TIPO_DE_SALTO_MAP
 #error USUARIO_TIPO_DE_SALTO_MAP definido
#endif

