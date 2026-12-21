/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego Gerardo Larrosa
  Fecha: 24-08-2008
*/
#ifndef __MAP_S_SPAMPASR_H__
#define __MAP_S_SPAMPASR_H__

int MAP_S_activa_sr();
int MAP_S_activa_srb();

int MAP_S_log2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r);

int MAP_S_ln_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r);

int MAP_S_logx_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
                     
int MAP_S_pow_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r);
                     
int MAP_S_pow2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r);
                          
int MAP_S_pow10_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r);

int MAP_S_cos_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r);
                          
int MAP_S_sin_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r);
                          
int MAP_S_tan_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r);
                          
int MAP_S_acos_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r);
                          
int MAP_S_asin_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r);
                          
int MAP_S_atan_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r);

                          
#endif                          




