/*****************************************************************************

        FUNCIONES PARA LA SIMPLIFICACI‡N DE "mapfap"

  Autor: Diego Gerardo Larrosa
  Fecha: 22-12-04
*****************************************************************************/

#include "map/map2.h"
#include "map/ap/mapsfap.h"
#include "map/laux/f_ma.c"

//#define MAP_S_PRUEBA_CON_MSFO_GRANDE


int vg_activa_prueba=0;

int MAP_S_activa_prueba(int activa)
{
   vg_activa_prueba=activa;
}


int MAP_S_prueba_activada()
{
   return vg_activa_prueba;
}
/*
int MAP_imprime_int(unsigned int num)
{                              
   printf("\n");
   for(int i=0;i<32;i++) 
    if(num&1LL<<i) printf("1");
    else           printf("0");
   printf(" "); 
}
*/




/*******************************************************************************
                         Variables
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_SIMPLIFICADO_DE_VARIABLES_MAP



/* Configuraciones de ejemplo */
/* Sucesi¢n generada: TODO, MUEV, MUEV, MUEV, MUEV, ... */
unsigned int c_map_sc_ej1[]={
                             MAP_SC_REPITE_ULTIMO,// mÇtodo de repetici¢n
                             MAP_SC_TODO,
                             MAP_SC_MUEV,
                             MAP_SC_FIN// Fin del arreglo
                            };
/* Sucesi¢n generada: TODO, MUEV, TODO, MUEV, TODO, ... */
unsigned int c_map_sc_ej2[]={
                             MAP_SC_REPITE_TODO,// mÇtodo de repetici¢n
                             MAP_SC_TODO,
                             MAP_SC_MUEV,
                             MAP_SC_FIN// Fin del arreglo
                            };


int MAP_S_imprime_pila_msfo(struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p)
{
   for(int i=0;i<p->i_aux_der;i++) imprime_formato_de_dato(p->aux_der[i]);
   for(int i=0;i<p->i_aux_izq;i++) imprime_formato_de_dato(p->aux_izq[i]);
   for(int i=0;i<p->i_aux_td;i++)  imprime_formato_de_dato(p->aux_td[i]);
   for(int i=0;i<p->i_aux_tv;i++)  imprime_formato_de_dato(p->aux_tv[i]);

   return 0;
}

int MAP_S_imprime_msfo(MAP_S_FORMATO_DE_OPERACION *msfo)
{
   MAP_S_imprime_pila_msfo(&(msfo->p_ue));
   MAP_S_imprime_pila_msfo(&(msfo->p_ui));
   MAP_S_imprime_pila_msfo(&(msfo->p_un));
   MAP_S_imprime_pila_msfo(&(msfo->p_au));
   getchar();

   return 0;
}


int MAP_S_inicializa_dir_pila_msfo(struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p)
{
   if(p->i_aux_der){
    p->dir_aux_der=(unsigned int *)calloc(p->i_aux_der,sizeof(unsigned int));
   }
   if(p->i_aux_izq){
    p->dir_aux_izq=(unsigned int *)calloc(p->i_aux_izq,sizeof(unsigned int));
   }
   if(p->i_aux_td){
    p->dir_aux_td=(unsigned int *)calloc(p->i_aux_td,sizeof(unsigned int));
   }
   if(p->i_aux_tv){
    p->dir_aux_tv=(unsigned int *)calloc(p->i_aux_tv,sizeof(unsigned int));
   }
   for(int i=0;i<p->i_aux_der;i++) p->dir_aux_der[i]=p->aux_der[i]->dir_patron;
   for(int i=0;i<p->i_aux_izq;i++) p->dir_aux_izq[i]=p->aux_izq[i]->dir_patron;
   for(int i=0;i<p->i_aux_td;i++)  p->dir_aux_td[i] =p->aux_td[i]->dir_patron;
   for(int i=0;i<p->i_aux_tv;i++)  p->dir_aux_tv[i] =p->aux_tv[i]->dir_patron;
}


int MAP_S_inicializa_dir_msfo(MAP_S_FORMATO_DE_OPERACION *msfo)
{
   msfo->spc_dir=0;
   MAP_S_inicializa_dir_pila_msfo(&(msfo->p_ue));
   MAP_S_inicializa_dir_pila_msfo(&(msfo->p_ui));
   MAP_S_inicializa_dir_pila_msfo(&(msfo->p_un));
   MAP_S_inicializa_dir_pila_msfo(&(msfo->p_au));   
   
   return 0;
}

int MAP_S_calcula_pila_msfo(struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p, unsigned int spc_dir)
{
   for(int i=0;i<p->i_aux_der;i++) p->aux_der[i]->dir_patron=p->dir_aux_der[i]|spc_dir;
   for(int i=0;i<p->i_aux_izq;i++) p->aux_izq[i]->dir_patron=p->dir_aux_izq[i]|spc_dir;
   for(int i=0;i<p->i_aux_td;i++)  p->aux_td[i]->dir_patron =p->dir_aux_td[i]|spc_dir;
   for(int i=0;i<p->i_aux_tv;i++)  p->aux_tv[i]->dir_patron =p->dir_aux_tv[i]|spc_dir;

   return 0;
}

int MAP_S_calcula_msfo(MAP_S_FORMATO_DE_OPERACION *msfo, unsigned int _spc_dir)
{
#ifndef MAP_S_PRUEBA_CON_MSFO_GRANDE
   unsigned int spc_dir=_spc_dir<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   if(msfo->spc_dir==spc_dir) return 0;// ya fuÈ calculado con este valor
   msfo->spc_dir=spc_dir;
   MAP_S_calcula_pila_msfo(&(msfo->p_ue),spc_dir);
   MAP_S_calcula_pila_msfo(&(msfo->p_ui),spc_dir);
   MAP_S_calcula_pila_msfo(&(msfo->p_un),spc_dir);
   MAP_S_calcula_pila_msfo(&(msfo->p_au),spc_dir);
#endif
   //if(MAP_S_prueba_activada()) MAP_S_imprime_msfo(msfo);   

   return 0;
}

int MAP_S_inicializa_msfo_var(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal, int ind)
{
   if(ind>=ep_principal->i_msfo_var){
    for(int i=ep_principal->i_msfo_var;i<=ind;i++){
     ep_principal->msfo_var[i].ant=NULL;
     ep_principal->msfo_var[i].sig=NULL;   
    }
    ep_principal->i_msfo_var=ind+1;
   }
}


/* Inicializa pila de formatos de datos */
int MAP_S_inicializa_pila_de_formato_de_dato(MAP_S_FORMATO_DE_OPERACION *msfo)
{
   msfo->ant=NULL;
   msfo->sig=NULL;

   msfo->ant_r=NULL;
   msfo->sig_r=NULL;
}

/* Carga un elemento a la pila de formatos de datos */
int MAP_S_carga_pila_de_formato_de_dato(MAP_S_FORMATO_DE_OPERACION *msfo)
{
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *aux;
   // crea un elemento
   aux=(struct MAP_S_PILA_DE_FORMATO_DE_DATO *)calloc(1,sizeof(struct MAP_S_PILA_DE_FORMATO_DE_DATO));
   if(aux==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   // incrementa uno al contador de datos
   (msfo->n_datos)++;
   // pone toda la pila dentro del elemento creado
   aux->sig=NULL;// £ltimo elemento
   if(msfo->ant==NULL) msfo->sig=aux;// primer elemento
   else                msfo->ant->sig=aux;
   aux->ant=msfo->ant;
   msfo->ant=aux;
  
   return 0;
}

/* Quita y elimina un elemento, del primero al £ltimo */
int MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato(
           MAP_S_FORMATO_DE_OPERACION *msfo)
{
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *aux;

   if(msfo->sig==NULL) return 0;// no tiene elementos
   aux=msfo->sig;
   msfo->sig=aux->sig;
   free(aux);
   if(msfo->sig==NULL) msfo->ant=NULL;

   return 0;
}

int MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato_2(
                      MAP_S_FORMATO_DE_OPERACION *msfo,
                      struct MAP_S_PILA_DE_FORMATO_DE_DATO *aux)
{    
   if(aux->sig==NULL){//ultimo elemento
    msfo->ant=aux->ant;
    if(aux->ant==NULL) msfo->sig=NULL;// primer elemento
    else               aux->ant->sig=NULL;    
   }
   else{
    if(aux->ant!=NULL) aux->ant->sig=aux->sig;
    else msfo->sig=aux->sig;//primer elemento
    aux->sig->ant=aux->ant;
   }
   //free(aux);

   return 0;
}

/* Inicializa pila de formatos de datos */
int MAP_S_inicializa_pila_de_formato_de_dato_var(MAP_S_FORMATO_DE_OPERACION_VAR *msfo)
{
   msfo->ant=NULL;
   msfo->sig=NULL;
}

/* Carga un elemento a la pila de formatos de datos */
int MAP_S_carga_pila_de_formato_de_dato_var(MAP_S_FORMATO_DE_OPERACION_VAR *msfo)
{
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *aux;
   // crea un elemento
   aux=(struct MAP_S_PILA_DE_FORMATO_DE_DATO *)calloc(1,sizeof(struct MAP_S_PILA_DE_FORMATO_DE_DATO));
   if(aux==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   // incrementa uno al contador de datos
   (msfo->n_datos)++;
   // pone toda la pila dentro del elemento creado
   aux->sig=NULL;// £ltimo elemento
   if(msfo->ant==NULL) msfo->sig=aux;// primer elemento
   else                msfo->ant->sig=aux;
   aux->ant=msfo->ant;
   msfo->ant=aux;
  
   return 0;
}

/* Quita y elimina un elemento, del primero al £ltimo */
int MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato_var(
           MAP_S_FORMATO_DE_OPERACION_VAR *msfo)
{
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *aux;

   if(msfo->sig==NULL) return 0;// no tiene elementos
   aux=msfo->sig;
   msfo->sig=aux->sig;
   free(aux);
   if(msfo->sig==NULL) msfo->ant=NULL;

   return 0;
}

int MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato_2_var(
                      MAP_S_FORMATO_DE_OPERACION_VAR *msfo,
                      struct MAP_S_PILA_DE_FORMATO_DE_DATO *aux)
{    
   if(aux->sig==NULL){//ultimo elemento
    msfo->ant=aux->ant;
    if(aux->ant==NULL) msfo->sig=NULL;// primer elemento
    else               aux->ant->sig=NULL;    
   }
   else{
    if(aux->ant!=NULL) aux->ant->sig=aux->sig;
    else msfo->sig=aux->sig;//primer elemento
    aux->sig->ant=aux->ant;
   }
   //free(aux);

   return 0;
}


int MAP_S_carga_nivel_basico(MAP_S_DEFINE_VARIABLE *dv,int nivel_basico)
{
   dv->nivel_basico=nivel_basico;

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Comienzo para la definici¢n de variables
*/
int MAP_S_comienzo_define_var(MAP_S_DEFINE_VARIABLE *dv)
{
   dv->psd.ant=NULL;
   dv->psd.sig=NULL;
   dv->nivel_basico=0;

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Se tiene que utilizar al principio, evita errores de memoria
*/
int MAP_S_inicializa(MAP_S_DEFINE_VARIABLE *dv)
{
   dv->ep.n_msfo=0;
   dv->ep.msfo=NULL;
   dv->ep.ep_sup=NULL;
   dv->ep.ep_a=NULL;
   dv->ep.map=NULL;
   MAP_S_comienzo_define_var(dv);

   return 0;
}

/* funci¢n copia de "mapadm" */
int MAP_S_calcula_valor_minimo_potencia_de_dos(int n)
{
   int i,aux;

   for(i=0;i<32;i++) if((1<<i)>=n) break;
   aux=1<<i;

   return aux;
}

/* funci¢n copia de "mapadm" */
long long int MAP_S_calcula_valor_minimo_potencia_de_dos64(long long int n)
{
   int i;
   long long int aux;

   for(i=0;i<64;i++) if((1LL<<i)>=n) break;
   aux=1LL<<i;

   return aux;
}

/* Elimina una variable */
int MAP_S_free_var(MAP_S_DATO *d)
{
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *aux,*sig;

   if(d->rr&MAP_S_PUNTO_FIJO){
    aux=d->p_d;
    MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato_2_var(d->msfo,aux);
    free(aux);
    free(d->a_i_sel);
    free(d->pos_ind_extra);
    free(d->ind_extra);    
    d->p_d=NULL;
    d->d=NULL;
   }

   if(d->rr&MAP_S_PUNTO_FLOTANTE){   
    aux=d->p_mantisa;
    MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato_2_var(d->msfo,aux);
    free(aux);
    d->p_mantisa=NULL;
    d->mantisa=NULL;

    aux=d->p_exponente;
    MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato_2_var(d->msfo,aux);
    free(aux);
    free(d->a_i_sel);
    free(d->pos_ind_extra);
    free(d->ind_extra);    
    d->p_exponente=NULL;
    d->exponente=NULL;
   }
   d->rr=0;

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Definici¢n de variables en punto fijo
*/
int MAP_S_define_var_fijo(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam,      // tama§o en bits de la variable
                  int coma,     // posici¢n de la coma
                  int tipo)     // tipo de dato
{
   struct MAP_PILA_DE_S_DATO *aux;

   // crea un elemento
   aux=(struct MAP_PILA_DE_S_DATO *)calloc(1,sizeof(struct MAP_PILA_DE_S_DATO));
   if(aux==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   // para punto fijo
   aux->rr=MAP_S_PUNTO_FIJO;
   aux->tam=MAP_S_calcula_valor_minimo_potencia_de_dos(tam);
   if((coma>=aux->tam)||(coma<0)) aux->coma=0;
   else                           aux->coma=coma;
   aux->tipo=tipo;
   aux->d=d;
   // pone toda la pila dentro del elemento creado
   aux->sig=NULL;// £ltimo elemento
   if(dv->psd.ant==NULL) dv->psd.sig=aux;// primer elemento
   else                dv->psd.ant->sig=aux;
   aux->ant=dv->psd.ant;
   dv->psd.ant=aux;
  
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Definici¢n de variables en coma flotante
*/
int MAP_S_define_var_flot(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam_m,    // tama§o en bits de la mantisa
                  int tam_e)    // tama§o en bits del exponente
{
   struct MAP_PILA_DE_S_DATO *aux;

   // crea un elemento
   aux=(struct MAP_PILA_DE_S_DATO *)calloc(1,sizeof(struct MAP_PILA_DE_S_DATO));
   if(aux==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   // para punto fijo
   aux->rr=MAP_S_PUNTO_FLOTANTE;
   aux->tam=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_m);
   aux->tam_e=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_e);
   aux->coma=0;
   aux->tipo=MAP_COMPLEMENTO_A_DOS;
   aux->d=d;
   // pone toda la pila dentro del elemento creado
   aux->sig=NULL;// £ltimo elemento
   if(dv->psd.ant==NULL) dv->psd.sig=aux;// primer elemento
   else                  dv->psd.ant->sig=aux;
   aux->ant=dv->psd.ant;
   dv->psd.ant=aux;
  
   return 0;
}

/* Compara dos datos
- 1: no hay intersecci¢n
- 0: el dato se intersecta
*/
int MAP_S_compara_formato_de_dato(unsigned int dto1,// dato 1
                                  unsigned int dir1,
                                  unsigned int dto2,// dato 2
                                  unsigned int dir2)
{
   unsigned int m;// m†scara para comparar dos datos

   m=~dto1;
   m&=~dto2;
   if((dir2&m)==(dir1&m)) return 0;// intersecci¢n

   return 1;
}

/* Compara los datos de la pila con el dato
- 1: no hay intersecci¢n
- 0: el dato se intersecta con alguno de la pila
*/
int MAP_S_compara_formato_de_dato_con_la_pila(
           MAP_S_FORMATO_DE_OPERACION *msfo,// contiene la pila de datos
           MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,// contiene la pila de datos de variables
           unsigned int dto,// dato
           unsigned int dir,
           unsigned int dir_msfo)// direcciÛn del formato de operaciÛn, para agregar a msfo
{
   unsigned int m;// m†scara para comparar dos datos
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

   sig=msfo->sig;
   while(sig!=NULL){
    m=~(sig->fd.dato_patron);
    m&=~dto;
    if((dir&m)==(((sig->fd.dir_patron)|dir_msfo)&m)) return 0;// intersecci¢n
    sig=sig->sig;
   }
   sig=msfo_var->sig;
   while(sig!=NULL){
    m=~(sig->fd.dato_patron);
    m&=~dto;
    if((dir&m)==((sig->fd.dir_patron)&m)) return 0;// intersecci¢n
    sig=sig->sig;
   }

   return 1;
}

/* Obtiene el °ndice del £ltimo elemento */
int MAP_S_obtiene_el_indice_de_ultimo_de_cfn(int *cfn)
{
   int i,j;

   j=cfn[0];
   i=j*CANTIDAD_DE_BITS_MAP+1;
   if(cfn[i]==MAP_SC_N_FIN) return i;
   for(i=0;
       (cfn[i]!=MAP_SC_N_FIN)&&(i<MAP_SC_MAXIMA_CANTIDAD_DE_ELEMENTOS);i++);
   if(i==0) return 0;
   else     return i-1;
}

#ifndef MAP_NO_ASIGNA_VARIABLES_POR_NIVEL
/* Busca nivel */
int MAP_S_busca_nivel_en_configuracion(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  int indice, int *ind)
{
   int i,i_ultimo,n1,n2,aux,escala;

   if(ep->cfn==NULL) return 1;// nivel 1
   i_ultimo=MAP_S_obtiene_el_indice_de_ultimo_de_cfn(ep->cfn);
   n1=ep->cfn[0];// cantidad de datos horizontales de la configuraci¢n
   n2=ep->primer_uno*2;// cantidad de datos horizontales a comparar
   if(n1<=n2){
    escala=n2/n1;
    aux=(indice>>MAP_CONSTANTE_DE_DESPLAZAMIENTO)/escala;
    aux=n1-aux-1;
    i=aux|((indice&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO)*n1);
    if((i+1)>i_ultimo) return 1;
    *ind=i+1;
    return ep->cfn[i+1];
   }
   else{
    escala=n1/n2;
    aux=(indice>>MAP_CONSTANTE_DE_DESPLAZAMIENTO);
    aux*=escala;
    aux=n1-aux-1;
    i=aux|((indice&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO)*n1);  
    if((i+1)>i_ultimo) return 1;
    *ind=i+1;
    return ep->cfn[i+1];
   }

   return 1;
}
#endif

/* Busca la ubicaci¢n del dato */
int MAP_S_busca_ubicacion_de_dato(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           MAP_S_FORMATO_DE_OPERACION *msfo,// formato de operaci¢n
           MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,// formato de operaci¢n
           unsigned int dir,                // direcci¢n del formato
           int tam,                         // tama§o de dato
           unsigned int dto_aux,            // dato
           unsigned int *dir_aux,           // direcci¢n a buscar
           int *dir_niv)           
{
   int i,j1,j2,j3,q,j3_aux;
   int tam_dato_bit,tam_op_bit,tam_op_mitad_bit;
   int primer_uno_bit;
   int n;

   primer_uno_bit=ep->primer_uno*CANTIDAD_DE_BITS_MAP;
   tam_dato_bit=tam*primer_uno_bit;
   tam_op_bit=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   tam_op_mitad_bit=tam_op_bit>>1;
   q=0;
   // Recorre todo el formato de operaci¢n, en busca de una ubicaci¢n.
   // El recorrido est† dise§ado para optimizar el espacio de memoria en el
   //formato de operaci¢n
   for(j1=CANTIDAD_DE_BITS_MAP-1;j1>=0;j1--){
    // movimiento vertical
    for(j2=0;j2<primer_uno_bit;j2+=CANTIDAD_DE_BITS_MAP){
     // primer movimiento horizontal
     for(j3=0;j3<tam_op_bit;j3+=tam_dato_bit){
      // segundo movimiento horizontal
      i=j3|j2|j1|dir;
      //j3_aux=(j3/ep->tam_dato)&(~(primer_uno_bit-1));
      j3_aux=(j3&tam_op_mitad_bit)/ep->tam_dato;
#ifndef MAP_NO_ASIGNA_VARIABLES_POR_NIVEL
      n=MAP_S_busca_nivel_en_configuracion(ep,j3_aux|j2|j1,dir_niv);
      //n=MAP_S_busca_nivel_en_configuracion(ep,j3_aux|j2|j1,dir_niv);
      if((n!=ep->nivel)&&n) continue;
#endif
      q=MAP_S_compara_formato_de_dato_con_la_pila(msfo,msfo_var,dto_aux,i,dir);
      if(q) break;
     }
     if(q) break;
    }
    if(q) break;
   }
   if(j1<0) return 1;// no se encontr¢ una ubicaci¢n
   *dir_aux=i;

   return 0;
}

/* Busca la ubicaci¢n de la mantisa y el exponente, para punto flotante */
int MAP_S_busca_ubicacion_de_mantisa_y_exponente(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           MAP_S_FORMATO_DE_OPERACION *msfo,// formato de operaci¢n
           MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,// formato de operaci¢n
           unsigned int dir,                // direcci¢n del formato
           // mantisa
           int tam,                         // tama§o de dato
           unsigned int dto_aux,            // dato
           unsigned int *dir_aux,           // direcci¢n a buscar
           // exponente
           int tam_e,                       // tama§o de dato
           unsigned int dto_aux_e,          // dato
           unsigned int *dir_aux_e,         // direcci¢n a buscar
           int *dir_niv_m,
           int *dir_niv_e)
{
   int i,i2, j1,j2,j3, q,q1, j3_aux;
   int tam_dato_bit,tam_dato_exp_bit,tam_op_bit,tam_op_mitad_bit;
   int primer_uno_bit;
   int n;

   primer_uno_bit=ep->primer_uno*CANTIDAD_DE_BITS_MAP;
   tam_dato_bit=tam*primer_uno_bit;
   tam_dato_exp_bit=tam_e*primer_uno_bit;
   tam_op_bit=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   tam_op_mitad_bit=tam_op_bit>>1;
   q=0;
   // Recorre todo el formato de operaci¢n, en busca de una ubicaci¢n.
   // El recorrido est† dise§ado para optimizar el espacio de memoria en el
   //formato de operaci¢n
   for(j1=CANTIDAD_DE_BITS_MAP-1;j1>=0;j1--){
    // movimiento vertical
    for(j2=0;j2<primer_uno_bit;j2+=CANTIDAD_DE_BITS_MAP){
     // primer movimiento horizontal
     
     // mantisa
     q1=0;
     for(j3=tam_op_mitad_bit;j3<tam_op_bit;j3+=tam_dato_bit){
      // segundo movimiento horizontal
      i=j3|j2|j1|dir;
      //j3_aux=(j3/ep->tam_dato)&(~(primer_uno_bit-1));
      j3_aux=(j3&tam_op_mitad_bit)/ep->tam_dato;
#ifndef MAP_NO_ASIGNA_VARIABLES_POR_NIVEL
      n=MAP_S_busca_nivel_en_configuracion(ep,j3_aux|j2|j1,dir_niv_m);
      if((n!=ep->nivel)&&n) continue;
#endif
      q1=MAP_S_compara_formato_de_dato_con_la_pila(msfo,msfo_var,dto_aux,i,dir);
      if(q1) break;
     }
     // exponente
     if(q1){
      for(j3=0;j3<tam_op_mitad_bit;j3+=tam_dato_exp_bit){
       // segundo movimiento horizontal
       i2=j3|j2|j1|dir;
       //j3_aux=(j3/ep->tam_dato)&(~(primer_uno_bit-1));
       j3_aux=(j3&tam_op_mitad_bit)/ep->tam_dato;
#ifndef MAP_NO_ASIGNA_VARIABLES_POR_NIVEL
       n=MAP_S_busca_nivel_en_configuracion(ep,j3_aux|j2|j1,dir_niv_e);
       if((n!=ep->nivel)&&n) continue;
#endif
       q=MAP_S_compara_formato_de_dato_con_la_pila(msfo,msfo_var,dto_aux_e,i2,dir);
       if(MAP_S_compara_formato_de_dato(dto_aux,i,dto_aux_e,i2)==0) q=0;// si se crusa con la mantisa
       if(q) break;
      }
     }
     if(q) break;
    }
    if(q) break;
   }
   if(j1<0) return 1;// no se encontr¢ una ubicaci¢n
   *dir_aux=i;
   *dir_aux_e=i2;

   return 0;
}

/**/
int MAP_S_busca_define_var_ad_fijo(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  MAP_S_FORMATO_DE_OPERACION *msfo,
                  MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,
                  MAP_S_DATO *d,        // variable a definir
                  int tam,              // tama§o en bits de la variable
                  int coma,             // posici¢n de la coma
                  unsigned int dto_aux, // dato
                  unsigned int dir_bit) // direcci¢n inicial por bit
{
   unsigned int dir_aux;
   int dir_niv;

   MAP_S_calcula_msfo(msfo,0);
   if(MAP_S_busca_ubicacion_de_dato(
             ep,msfo,msfo_var,dir_bit,tam,dto_aux,&dir_aux,&dir_niv)) return 0;// no tiene lugar
    
   if(MAP_S_carga_pila_de_formato_de_dato_var(msfo_var)) return 0;//return MAP_S_ERROR_SIN_MEMORIA;
   MAP_configura_dato_b(&(msfo_var->ant->fd),dto_aux,dir_aux,coma);
   msfo_var->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
   msfo_var->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
   msfo_var->cont_bits_datos_asignables-=msfo_var->ant->fd.tam;
   d->d=&(msfo_var->ant->fd);
//   d->rr|=MAP_S_PUNTO_FIJO;
   d->rr=MAP_S_PUNTO_FIJO;
   d->msfo=msfo_var;
   d->p_d=msfo_var->ant;
   d->dir_niv=dir_niv;

#if MAP_S_DETECTA_ERROR_DE_OPERACION == 1
//   // desborde
//   if(MAP_S_busca_ubicacion_de_dato(
//             ep,msfo,msfo_var,dir_bit,1,0,&dir_aux)==0){
//    if(MAP_S_carga_pila_de_formato_de_dato(msfo_var)==0){
//     MAP_configura_dato_b(&(msfo_var->ant->fd),0,dir_aux,0);
//     msfo_var->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
//     msfo_var->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
//     msfo_var->cont_bits_datos_asignables-=msfo_var->ant->fd.tam;
//     d->desborde=&(msfo_var->ant->fd);
//     d->desborde->tipo=MAP_COMPLEMENTO_A_DOS;
//    }
//   }
#endif

   return 1;// variable definida
}

/**/
int MAP_S_busca_define_var_ad_flot(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  MAP_S_FORMATO_DE_OPERACION *msfo,
                  MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,
                  MAP_S_DATO *d,          // variable a definir
                  int tam_m,              // tama§o en bits de la mantisa
                  unsigned int dto_aux_m, // dato mantisa
                  int tam_e,              // tama§o en bits del exponente
                  unsigned int dto_aux_e, // dato exponente
                  unsigned int dir_bit)   // direcci¢n inicial por bit
{
   unsigned int dir_aux_m,dir_aux_e,dir_aux;
   int dir_niv_m,dir_niv_e;

   MAP_S_calcula_msfo(msfo,0);
   if(MAP_S_busca_ubicacion_de_mantisa_y_exponente(
             ep,msfo,msfo_var,dir_bit,tam_m,dto_aux_m,&dir_aux_m,
             tam_e,dto_aux_e,&dir_aux_e,&dir_niv_m,&dir_niv_e)) return 0;// no tiene lugar
   // mantisa
   if(MAP_S_carga_pila_de_formato_de_dato_var(msfo_var)) return 0;//return MAP_S_ERROR_SIN_MEMORIA;
   MAP_configura_dato_b(&(msfo_var->ant->fd),dto_aux_m,dir_aux_m,0);
   msfo_var->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
   msfo_var->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
   msfo_var->cont_bits_datos_asignables-=msfo_var->ant->fd.tam;
   d->mantisa=&(msfo_var->ant->fd);
   d->p_mantisa=msfo_var->ant;
   d->dir_niv_m=dir_niv_m;
   // exponente
   if(MAP_S_carga_pila_de_formato_de_dato_var(msfo_var)) return 0;//return MAP_S_ERROR_SIN_MEMORIA;
   MAP_configura_dato_b(&(msfo_var->ant->fd),dto_aux_e,dir_aux_e,0);
   msfo_var->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
   msfo_var->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
   msfo_var->cont_bits_datos_asignables-=msfo_var->ant->fd.tam;
   d->exponente=&(msfo_var->ant->fd);
   d->rr=MAP_S_PUNTO_FLOTANTE;
   d->p_exponente=msfo_var->ant;
   d->msfo=msfo_var;
   d->dir_niv_e=dir_niv_e;

#if MAP_S_DETECTA_ERROR_DE_OPERACION == 1
//   // f_error
//   if(MAP_S_busca_ubicacion_de_dato(
//             ep,msfo,msfo_var,dir_bit,1,0,&dir_aux)==0){
//    if(MAP_S_carga_pila_de_formato_de_dato_var(msfo_var)==0){
//     MAP_configura_dato_b(&(msfo_var->ant->fd),0,dir_aux,0);
//     msfo_var->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
//     msfo_var->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
//     msfo_var->cont_bits_datos_asignables-=msfo_var->ant->fd.tam;
//     d->f_error=&(msfo_var->ant->fd);
//     d->f_error->tipo=MAP_COMPLEMENTO_A_DOS;
//    }
//   }
#endif

   return 1;// variable definida
}

/**/
int MAP_S_busca_define_var_ad_flot_b(
                  MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                  MAP_S_FORMATO_DE_OPERACION *msfo,
                  MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,
                  MAP_S_DATO *d,          // variable a definir
                  int tam_m,              // tama§o en bits de la mantisa
                  unsigned int dto_aux_m, // dato mantisa
                  int tam_e,              // tama§o en bits del exponente
                  unsigned int dto_aux_e, // dato exponente
                  unsigned int dir_bit)   // direcci¢n inicial por bit
{
   unsigned int dir_aux_m,dir_aux_e,dir_aux;
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *ant;
   int dir_niv_m,dir_niv_e;

   MAP_S_calcula_msfo(msfo,0);
   if(MAP_S_busca_ubicacion_de_dato(
             ep,msfo,msfo_var,dir_bit,tam_m,dto_aux_m,&dir_aux_m,&dir_niv_m)) return 0;// no tiene lugar
   ant=msfo->ant;
   //mantisa
   if(MAP_S_carga_pila_de_formato_de_dato_var(msfo_var)) return 0;//return MAP_S_ERROR_SIN_MEMORIA;
   MAP_configura_dato_b(&(msfo_var->ant->fd),dto_aux_m,dir_aux_m,0);
   msfo_var->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
   msfo_var->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
   msfo_var->cont_bits_datos_asignables-=msfo_var->ant->fd.tam;
   d->mantisa=&(msfo_var->ant->fd);

   if(MAP_S_busca_ubicacion_de_dato(
             ep,msfo,msfo_var,dir_bit,tam_e,dto_aux_e,&dir_aux_e,&dir_niv_e)){
    msfo_var->cont_bits_datos_asignables+=msfo_var->ant->fd.tam;
    d->mantisa=NULL;
    MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato_2_var(msfo_var,msfo_var->ant);
    return 0;// no tiene lugar
   }
   d->p_mantisa=msfo_var->ant;

   // exponente
   if(MAP_S_carga_pila_de_formato_de_dato_var(msfo_var)) return 0;//return MAP_S_ERROR_SIN_MEMORIA;
   MAP_configura_dato_b(&(msfo_var->ant->fd),dto_aux_e,dir_aux_e,0);
   msfo_var->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
   msfo_var->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
   msfo_var->cont_bits_datos_asignables-=msfo_var->ant->fd.tam;
   d->exponente=&(msfo_var->ant->fd);
   d->rr=MAP_S_PUNTO_FLOTANTE;
   d->p_exponente=msfo_var->ant;
   d->msfo=msfo_var;
   d->dir_niv_m=dir_niv_m;
   d->dir_niv_e=dir_niv_e;

#if MAP_S_DETECTA_ERROR_DE_OPERACION == 1
//   // f_error
//   if(MAP_S_busca_ubicacion_de_dato(
//             ep,msfo,msfo_var,dir_bit,1,0,&dir_aux)==0){
//    if(MAP_S_carga_pila_de_formato_de_dato_var(msfo_var)==0){
//     MAP_configura_dato_b(&(msfo_var->ant->fd),0,dir_aux,0);
//     msfo_var->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
//     msfo_var->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
//     msfo_var->cont_bits_datos_asignables-=msfo_var->ant->fd.tam;
//     d->f_error=&(msfo_var->ant->fd);
//     d->f_error->tipo=MAP_COMPLEMENTO_A_DOS;
//    }
//   }
#endif

   return 1;// variable definida
}

/**/
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_busca_elemento_de_procesamiento_principal(
                                        MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *aux;

   aux=ep;
   while(aux->ep_sup!=NULL){
    aux=aux->ep_sup;
   }

   return aux;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Definici¢n de variables en punto fijo, la agrega al elemento de
 procesamiento ya definido.
  Hace una b£zqueda de ubicaci¢n, del primero al £ltimo, de los formatos
 de operaci¢n

ad: adicional
*/
int MAP_S_define_var_ad_fijo(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam,      // tama§o en bits de la variable
                  int coma,     // posici¢n de la coma
                  int tipo)     // tipo de dato
{
   int i,aux;
   int tam2;
   unsigned int dir_bit,dto_aux,masc;
   int cantidad_de_formatos_de_operacion;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_principal;// puntero del elemento de procesamiento

   ep=&(dv->ep);

   d->rr=0;
   d->d=NULL;
   d->exponente=NULL;
   d->mantisa=NULL;
   d->ep=ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   masc=ep_principal->n_msfo-1;
   if(ep->msfo==NULL) return 1;
   tam2=MAP_S_calcula_valor_minimo_potencia_de_dos(tam);
   if(tam2>ep->tam_dato) return 2;
   d->a_i_sel=(int *)calloc(ep->nivel,sizeof(int));
   for(i=0;i<ep->nivel;i++) d->a_i_sel[i]=0;
   d->pos_ind_extra=(int *)calloc(1,sizeof(int));
   d->ind_extra=(long long int *)calloc(1,sizeof(long long int));
   d->pos_ind_extra[0]=-1;
   d->ind_extra[0]=0;

   dto_aux=(tam2-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   aux=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   cantidad_de_formatos_de_operacion=ep->tam_elemento_de_procesamiento>>
                                     ep->desp_tam_operacion;
   if(cantidad_de_formatos_de_operacion>ep_principal->n_msfo_var) return 3;
   for(i=0;i<cantidad_de_formatos_de_operacion;i++){
    dir_bit=aux*i;
    MAP_S_inicializa_msfo_var(ep_principal,i);
    if(MAP_S_busca_define_var_ad_fijo(ep,
              &(ep_principal->msfo[i&masc]),&(ep_principal->msfo_var[i]),d,tam2,coma,dto_aux,dir_bit)) break;
   }
   if(i>=cantidad_de_formatos_de_operacion) return 4;
   d->d->tipo=tipo;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Definici¢n de variables en punto fijo, la agrega al elemento de
 procesamiento ya definido.
  Hace una b£zqueda de ubicaci¢n, del primero al £ltimo, de los formatos
 de operaci¢n

ad: adicional

2: previamente se tiene que hacer una definici¢n como punto flotante
*/
int MAP_S_define_var_ad_fijo2(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam,      // tama§o en bits de la variable
                  int coma,     // posici¢n de la coma
                  int tipo)     // tipo de dato
{
   int i,aux;
   int tam2;
   unsigned int dir_bit,dto_aux,masc;
   int cantidad_de_formatos_de_operacion;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_principal;// puntero del elemento de procesamiento

   ep=&(dv->ep);

   d->d=NULL;
   d->ep=ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   masc=ep_principal->n_msfo-1;
   if(ep->msfo==NULL) return 1;
   tam2=MAP_S_calcula_valor_minimo_potencia_de_dos(tam);
   if(tam2>ep->tam_dato) return 2;
   d->a_i_sel=(int *)calloc(ep->nivel,sizeof(int));
   for(i=0;i<ep->nivel;i++) d->a_i_sel[i]=0;
   d->pos_ind_extra=(int *)calloc(1,sizeof(int));
   d->ind_extra=(long long int *)calloc(1,sizeof(long long int));
   d->pos_ind_extra[0]=-1;
   d->ind_extra[0]=0;

   dto_aux=(tam2-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   aux=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   cantidad_de_formatos_de_operacion=ep->tam_elemento_de_procesamiento>>
                                     ep->desp_tam_operacion;
   if(cantidad_de_formatos_de_operacion>ep_principal->n_msfo_var) return 3;
   for(i=0;i<cantidad_de_formatos_de_operacion;i++){
    dir_bit=aux*i;
    MAP_S_inicializa_msfo_var(ep_principal,i);
    if(MAP_S_busca_define_var_ad_fijo(ep,
              &(ep_principal->msfo[i&masc]),&(ep_principal->msfo_var[i]),d,tam2,coma,dto_aux,dir_bit)) break;
   }
   if(i>=cantidad_de_formatos_de_operacion) return 4;
   d->d->tipo=tipo;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Definici¢n de variables en coma flotante, la agrega al elemento de
 procesamiento ya definido.
  Hace una b£zqueda de ubicaci¢n, del primero al £ltimo, de los formatos
 de operaci¢n

ad: adicional
*/
int MAP_S_define_var_ad_flot(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam_m,    // tama§o en bits de la mantisa
                  int tam_e)    // tama§o en bits del exponente
{
   int i,j,aux;
   int tam2_m,tam2_e;
   unsigned int dir_bit,dto_aux_m,dto_aux_e,masc;
   int cantidad_de_formatos_de_operacion;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_principal;// puntero del elemento de procesamiento

   ep=&(dv->ep);

   d->rr=0;
   d->d=NULL;
   d->exponente=NULL;
   d->mantisa=NULL;
   d->ep=ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   masc=ep_principal->n_msfo-1;
   if(ep->msfo==NULL) return 1;
   tam2_m=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_m);
   if(tam2_m>ep->tam_dato) return 2;
   tam2_e=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_e);
   if(tam2_e>(ep->tam_dato>>1)) return 2;
   d->a_i_sel=(int *)calloc(ep->nivel,sizeof(int));
   for(i=0;i<ep->nivel;i++) d->a_i_sel[i]=0;
   d->pos_ind_extra=(int *)calloc(1,sizeof(int));
   d->ind_extra=(long long int *)calloc(1,sizeof(long long int));
   d->pos_ind_extra[0]=-1;
   d->ind_extra[0]=0;

   dto_aux_m=(tam2_m-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   dto_aux_e=(tam2_e-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   aux=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   cantidad_de_formatos_de_operacion=ep->tam_elemento_de_procesamiento>>
                                     ep->desp_tam_operacion;
   if(cantidad_de_formatos_de_operacion>ep_principal->n_msfo_var) return 3;
   for(i=0;i<cantidad_de_formatos_de_operacion;i++){
    dir_bit=aux*i;
    MAP_S_inicializa_msfo_var(ep_principal,i);
    if(MAP_S_busca_define_var_ad_flot(ep,
     &(ep_principal->msfo[i&masc]),&(ep_principal->msfo_var[i]),d,tam2_m,dto_aux_m,tam2_e,dto_aux_e,dir_bit)) break;    
   }
   if(i>=cantidad_de_formatos_de_operacion){
    for(i=0;i<cantidad_de_formatos_de_operacion;i++){
     dir_bit=aux*i;
     MAP_S_inicializa_msfo_var(ep_principal,i);
     if(MAP_S_busca_define_var_ad_flot_b(ep,
      &(ep_principal->msfo[i&masc]),&(ep_principal->msfo_var[i]),d,tam2_m,dto_aux_m,tam2_e,dto_aux_e,dir_bit)) break;
    }
   }
   if(i>=cantidad_de_formatos_de_operacion) return 4;
   d->exponente->tipo=MAP_COMPLEMENTO_A_DOS;
   d->mantisa->tipo=MAP_COMPLEMENTO_A_DOS;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Definici¢n de variables en coma flotante, la agrega al elemento de
 procesamiento ya definido.
  Hace una b£zqueda de ubicaci¢n, del primero al £ltimo, de los formatos
 de operaci¢n

ad: adicional

2: previamente se tiene que hacer una definici¢n como punto fijo
*/
int MAP_S_define_var_ad_flot2(
                  MAP_S_DEFINE_VARIABLE *dv,
                  MAP_S_DATO *d,// variable a definir
                  int tam_m,    // tama§o en bits de la mantisa
                  int tam_e)    // tama§o en bits del exponente
{
   int i,aux;
   int tam2_m,tam2_e;
   unsigned int dir_bit,dto_aux_m,dto_aux_e,masc;
   int cantidad_de_formatos_de_operacion;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_principal;// puntero del elemento de procesamiento

   ep=&(dv->ep);

   d->exponente=NULL;
   d->mantisa=NULL;
   d->ep=ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   masc=ep_principal->n_msfo-1;
   if(ep->msfo==NULL) return 1;
   tam2_m=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_m);
   if(tam2_m>ep->tam_dato) return 2;
   tam2_e=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_e);
   if(tam2_e>(ep->tam_dato>>1)) return 2;
   d->a_i_sel=(int *)calloc(ep->nivel,sizeof(int));
   for(i=0;i<ep->nivel;i++) d->a_i_sel[i]=0;
   d->pos_ind_extra=(int *)calloc(1,sizeof(int));
   d->ind_extra=(long long int *)calloc(1,sizeof(long long int));
   d->pos_ind_extra[0]=-1;
   d->ind_extra[0]=0;

   dto_aux_m=(tam2_m-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   dto_aux_e=(tam2_e-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   aux=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   cantidad_de_formatos_de_operacion=ep->tam_elemento_de_procesamiento>>
                                     ep->desp_tam_operacion;
   if(cantidad_de_formatos_de_operacion>ep_principal->n_msfo_var) return 3;
   for(i=0;i<cantidad_de_formatos_de_operacion;i++){
    dir_bit=aux*i;
    MAP_S_inicializa_msfo_var(ep_principal,i);
    if(MAP_S_busca_define_var_ad_flot(ep,
     &(ep_principal->msfo[i&masc]),&(ep_principal->msfo_var[i]),d,tam2_m,dto_aux_m,tam2_e,dto_aux_e,dir_bit)) break;
   }
   if(i>=cantidad_de_formatos_de_operacion){
    for(i=0;i<cantidad_de_formatos_de_operacion;i++){
     dir_bit=aux*i;
     MAP_S_inicializa_msfo_var(ep_principal,i);
     if(MAP_S_busca_define_var_ad_flot_b(ep,
      &(ep_principal->msfo[i&masc]),&(ep_principal->msfo_var[i]),d,tam2_m,dto_aux_m,tam2_e,dto_aux_e,dir_bit)) break;
    }
   }
   if(i>=cantidad_de_formatos_de_operacion) return 4;
   d->exponente->tipo=MAP_COMPLEMENTO_A_DOS;
   d->mantisa->tipo=MAP_COMPLEMENTO_A_DOS;
   
   return 0;
}

/* Definici¢n de sub variables booleanas (1 bit)
- para punto flotante, usa la mantisa
*/
int MAP_S_define_sub_var_q(MAP_S_DATO *d, MAP_S_DATO *q, int pos)
{
   int i,j,sale;
   MAP_FORMATO_DE_DATO aux;
   
   q->d=NULL;
   q->exponente=NULL;
   q->mantisa=NULL;
   q->ep=d->ep;
   q->a_i_sel=d->a_i_sel;
   q->pos_ind_extra=d->pos_ind_extra;
   q->ind_extra=d->ind_extra;

   q->rr=MAP_S_PUNTO_FIJO;
   if(d->rr==MAP_S_PUNTO_FIJO){
    MAP_S_crea_sub_formato_de_dato(d->d,&aux,0,1,pos);
    q->d=(MAP_FORMATO_DE_DATO *)calloc(1,sizeof(MAP_FORMATO_DE_DATO));
    *(q->d)=aux;
    q->d->tipo=MAP_COMPLEMENTO_A_DOS;
    q->d->coma=0;
   }
   else{
    MAP_S_crea_sub_formato_de_dato(d->mantisa,&aux,0,1,pos);
    q->d=(MAP_FORMATO_DE_DATO *)calloc(1,sizeof(MAP_FORMATO_DE_DATO));
    *(q->d)=aux;
    q->d->tipo=MAP_COMPLEMENTO_A_DOS;
    q->d->coma=0;
   }

   return 0;
}

/* Definici¢n de sub variables, mantisa
*/
int MAP_S_define_sub_var_m(MAP_S_DATO *d, MAP_S_DATO *m)
{
   int i,j,sale;
   MAP_FORMATO_DE_DATO aux;
   
   m->d=NULL;
   m->exponente=NULL;
   m->mantisa=NULL;
   m->ep=d->ep;
   m->a_i_sel=d->a_i_sel;
   m->pos_ind_extra=d->pos_ind_extra;
   m->ind_extra=d->ind_extra;

   m->rr=MAP_S_PUNTO_FIJO;
   if(d->rr==MAP_S_PUNTO_FIJO){
    MAP_S_crea_sub_formato_de_dato(d->d,&aux,d->d->dato_patron,d->d->tam,0);
    m->d=(MAP_FORMATO_DE_DATO *)calloc(1,sizeof(MAP_FORMATO_DE_DATO));
    *(m->d)=aux;
    m->d->tipo=MAP_COMPLEMENTO_A_DOS;
    m->d->coma=0;
   }
   else{
    MAP_S_crea_sub_formato_de_dato(d->mantisa,&aux,d->mantisa->dato_patron,d->mantisa->tam,0);
    m->d=(MAP_FORMATO_DE_DATO *)calloc(1,sizeof(MAP_FORMATO_DE_DATO));
    *(m->d)=aux;
    m->d->tipo=MAP_COMPLEMENTO_A_DOS;
    m->d->coma=0;
   }

   return 0;
}

/* Definici¢n de sub variables, exponente
*/
int MAP_S_define_sub_var_e(MAP_S_DATO *d, MAP_S_DATO *e)
{
   int i,j,sale;
   MAP_FORMATO_DE_DATO aux;
   
   e->d=NULL;
   e->exponente=NULL;
   e->mantisa=NULL;
   e->ep=d->ep;
   e->a_i_sel=d->a_i_sel;
   e->pos_ind_extra=d->pos_ind_extra;
   e->ind_extra=d->ind_extra;

   e->rr=MAP_S_PUNTO_FIJO;
   if(d->rr==MAP_S_PUNTO_FIJO){
    MAP_S_crea_sub_formato_de_dato(d->d,&aux,d->d->dato_patron,d->d->tam,0);
    e->d=(MAP_FORMATO_DE_DATO *)calloc(1,sizeof(MAP_FORMATO_DE_DATO));
    *(e->d)=aux;
    e->d->tipo=MAP_COMPLEMENTO_A_DOS;
    e->d->coma=0;
   }
   else{
    MAP_S_crea_sub_formato_de_dato(d->exponente,&aux,d->exponente->dato_patron,d->exponente->tam,0);
    e->d=(MAP_FORMATO_DE_DATO *)calloc(1,sizeof(MAP_FORMATO_DE_DATO));
    *(e->d)=aux;
    e->d->tipo=MAP_COMPLEMENTO_A_DOS;
    e->d->coma=0;
   }

   return 0;
}

/* Definici¢n de sub variables booleanas (1 bit)
- para punto flotante, usa el exponente
*/
int MAP_S_define_sub_var_q_e(MAP_S_DATO *d, MAP_S_DATO *q, int pos)
{
   int i,j,sale;
   MAP_FORMATO_DE_DATO aux;
   
   q->d=NULL;
   q->exponente=NULL;
   q->mantisa=NULL;
   q->ep=d->ep;
   q->a_i_sel=d->a_i_sel;
   q->pos_ind_extra=d->pos_ind_extra;
   q->ind_extra=d->ind_extra;

   q->rr=MAP_S_PUNTO_FIJO;
   if(d->rr==MAP_S_PUNTO_FIJO){
    MAP_S_crea_sub_formato_de_dato(d->d,&aux,0,1,pos);
    q->d=(MAP_FORMATO_DE_DATO *)calloc(1,sizeof(MAP_FORMATO_DE_DATO));
    *(q->d)=aux;
    q->d->tipo=MAP_COMPLEMENTO_A_DOS;
    q->d->coma=0;
   }
   else{
    MAP_S_crea_sub_formato_de_dato(d->exponente,&aux,0,1,pos);
    q->d=(MAP_FORMATO_DE_DATO *)calloc(1,sizeof(MAP_FORMATO_DE_DATO));
    *(q->d)=aux;
    q->d->tipo=MAP_COMPLEMENTO_A_DOS;
    q->d->coma=0;
   }

   return 0;
}


/* Quita y elimina un elemento, del primero al £ltimo */
int MAP_S_quita_un_elemento_de_la_pila_de_s_dato(
           struct MAP_PILA_DE_S_DATO *pila)
{
   struct MAP_PILA_DE_S_DATO *aux;

   if(pila->sig==NULL) return 0;// no tiene elementos
   aux=pila->sig;
   pila->sig=aux->sig;
   free(aux);
   if(pila->sig==NULL) pila->ant=NULL;

   return 0;
}

/* Busca m†ximo tama§o de dato en la pila */
int MAP_S_busca_maximo_tam_de_dato_en_la_pila(struct MAP_PILA_DE_S_DATO *pila)
{
   int i,tam;
   struct MAP_PILA_DE_S_DATO *p_aux;

   tam=0;//inicial
   p_aux=pila->ant;
   while(p_aux!=NULL){
    if(p_aux->tam>tam) tam=p_aux->tam;
    p_aux=p_aux->ant;
   }

   return tam;
}

/* Devuelve 1 si la pila no est† vac°a */
int MAP_S_pila_no_vacia(struct MAP_PILA_DE_S_DATO *pila)
{
   if(pila->sig!=NULL) return 1;// pila no vac°a
   else                return 0;
}

/* Devuelve 1 si el formato de operaci¢n no est† lleno */
int MAP_S_formato_de_operacion_no_lleno(
           MAP_S_FORMATO_DE_OPERACION *msfo, int n)
{
   if(msfo->cont_bits_datos_asignables>=n) return 1;// no lleno
   else                                    return 0;
}

/* Obtiene el °ndice del £ltimo elemento */
int MAP_S_obtiene_el_indice_de_ultimo(unsigned int *cfo)
{
   int i;

   for(i=0;(cfo[i]!=MAP_SC_FIN)&&(i<MAP_SC_MAXIMA_CANTIDAD_DE_ELEMENTOS);i++);
   if(i==0) return 0;
   else     return i-1;
}

/* Seg£n el °ndice, determina la clase de operaci¢n */
int MAP_S_obtiene_clase_de_operacion(
                    unsigned int *cfo,// Arreglo de clases de operaciones
                    unsigned int masc,// M†scara de bits, para la repetici¢n
                    int i_ultimo,     // ÷ndice de £ltimo elemento
                    int indice)       // ÷ndice
{
   int i;
   unsigned int aux;

   if(cfo[0]==MAP_SC_FIN){// Conjunto vac°o
    return MAP_SC_FIN;
   }
   else if(cfo[0]==MAP_SC_REPITE_ULTIMO){
    if((indice+1)<i_ultimo) return cfo[indice+1];
    else                    return cfo[i_ultimo];
   }
   else if(cfo[0]==MAP_SC_REPITE_TODO){
    aux=indice&masc;
    if((aux+1)<i_ultimo) return cfo[aux+1];
    else                 return cfo[i_ultimo];
   }

   return MAP_SC_FIN;// error
}

/* Inicializa */
int MAP_S_inicializa_pila_de_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p_fo)
{
   p_fo->ant=NULL;
   p_fo->sig=NULL;
}

/* Carga un elemento a la pila */
int MAP_S_carga_pila_de_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p_fo)
{
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *aux;
   // crea un elemento
   aux=(struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *)calloc(1,sizeof(struct MAP_PILA_DE_S_FORMATO_DE_OPERACION));
   if(aux==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   // pone toda la pila dentro del elemento creado
   aux->sig=NULL;// £ltimo elemento
   if(p_fo->ant==NULL) p_fo->sig=aux;// primer elemento
   else                p_fo->ant->sig=aux;
   aux->ant=p_fo->ant;
   p_fo->ant=aux;
  
   return 0;
}

/* Quita y elimina un elemento, del primero al £ltimo */
int MAP_S_quita_un_elemento_de_la_pila_de_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *pila)
{
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *aux;

   if(pila->sig==NULL) return 0;// no tiene elementos
   aux=pila->sig;
   pila->sig=aux->sig;
   free(aux);
   if(pila->sig==NULL) pila->ant=NULL;

   return 0;
}

/* Inicializa punteros a datos auxiliares */
int MAP_S_inicializa_punteros_a_datos_auxiliares(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p)
{
   p->n_aux_izq=MAP_S_TAM_AUX;
   p->i_aux_izq=0;
   p->aux_izq=(MAP_FORMATO_DE_DATO **)calloc(MAP_S_TAM_AUX,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux_izq==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   p->n_aux_der=MAP_S_TAM_AUX;
   p->i_aux_der=0;
   p->aux_der=(MAP_FORMATO_DE_DATO **)calloc(MAP_S_TAM_AUX,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux_der==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   p->n_aux_td=MAP_S_TAM_AUX;
   p->i_aux_td=0;
   p->aux_td=(MAP_FORMATO_DE_DATO **)calloc(MAP_S_TAM_AUX,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux_td==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   p->n_aux_tv=MAP_S_TAM_AUX;
   p->i_aux_tv=0;
   p->aux_tv=(MAP_FORMATO_DE_DATO **)calloc(MAP_S_TAM_AUX,sizeof(MAP_FORMATO_DE_DATO *));
   if(p->aux_tv==NULL) return MAP_S_ERROR_SIN_MEMORIA;

   return 0;
}

/* carga un puntero, de auxiliares de tama§o normal a la izquierda */
int MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd)
{
   int i;

   i=p->i_aux_izq;
   if(i>=p->n_aux_izq) return 1;// desborde
   p->aux_izq[i]=fd;
   (p->i_aux_izq)++;

   return 0;
}

/* carga un puntero, de auxiliares de tama§o normal a la derecha */
int MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd)
{
   int i;

   i=p->i_aux_der;
   if(i>=p->n_aux_der) return 1;// desborde
   p->aux_der[i]=fd;
   (p->i_aux_der)++;

   return 0;
}

/* carga un puntero, de auxiliares de tama§o doble */
int MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd)
{
   int i;

   i=p->i_aux_td;
   if(i>=p->n_aux_td) return 1;// desborde
   p->aux_td[i]=fd;
   (p->i_aux_td)++;

   return 0;
}

/* carga un puntero, de auxiliares de tama§o variable */
int MAP_S_carga_puntero_a_datos_auxiliares_tam_variable(
           struct MAP_S_PUNTEROS_A_DATOS_AUXILIARES *p,
           MAP_FORMATO_DE_DATO *fd)
{
   int i;

   i=p->i_aux_tv;
   if(i>=p->n_aux_tv) return 1;// desborde
   p->aux_tv[i]=fd;
   (p->i_aux_tv)++;

   return 0;
}


/* Carga un elemento en la pila, al cual lo inicializa y le ingresa los datos
*/
int MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p_fo,// pila a cargar
           unsigned int cl_op,// clase de operaci¢n a crear
           MAP_S_DEFINE_VARIABLE *dv,// puntero para la definici¢n de variables
           int indice,// °ndice del formato de operaci¢n
           int *cfn)// configura los niveles de asignaci¢n
{
   unsigned int dir,       // para ubicaci¢n especial
                dir_x2,    // para 'x2'
                dir_ultimo,// para ubicaci¢n especial inversa
                dir_mitad; // para datos de tama§o normal
   // Direcciones para los datos
   unsigned int dir_bit,
                dir_bit_x2,
                dir_bit_ultimo,
                dir_bit_mitad,
                dir_bit_mitad_ultimo;
                
   unsigned int dir_bit_desbordamiento;
   unsigned int dto,dto_doble;
   unsigned int ultimo_uno;
   int j,i,_variable_aux1,_variable_aux2;
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,msfo_var_aux;
   unsigned int dir_aux,dto_aux,dir_aux_e,dto_aux_e;
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;
   struct MAP_PILA_DE_S_DATO *pila;// datos a ordenar
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del elemento de procesamiento
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *ant;

   ep=&(dv->ep);
   pila=&(dv->psd);

   dir=ep->tam_operacion*indice;// direcci¢n en celdas
   dir_bit=dir*CANTIDAD_DE_BITS_MAP;
   dir_x2=(ep->primer_uno)>>1;
   dir_bit_x2=(dir_x2|dir)*CANTIDAD_DE_BITS_MAP;// para 'x2'
   dir_ultimo=(ep->primer_uno)-1;
   dir_bit_ultimo=(dir_ultimo|dir)*CANTIDAD_DE_BITS_MAP;
   
   dir_mitad=(ep->tam_operacion)>>1;
   dir_bit_mitad=(dir_mitad|dir)*CANTIDAD_DE_BITS_MAP;
   dir_bit_mitad_ultimo=(dir_mitad|dir_ultimo|dir)*CANTIDAD_DE_BITS_MAP;
   dto=ep->dto;
   ultimo_uno=MAPU_ultimo_uno_de_dato(dto);
   dto_doble=dto|(ultimo_uno<<1);
   
   if(MAP_S_carga_pila_de_formato_de_operacion(p_fo))
      return MAP_S_ERROR_SIN_MEMORIA;
   msfo=&(p_fo->ant->msfo);
      
   msfo->clases_de_op=cl_op;
   msfo->cont_bits_datos_asignables=ep->n_bits_datos_asignables;
   msfo->n_datos=0;
   msfo->ant=NULL;
   msfo->sig=NULL;
   MAP_S_inicializa_punteros_a_datos_auxiliares(&(msfo->p_ue));
   MAP_S_inicializa_punteros_a_datos_auxiliares(&(msfo->p_ui));
   MAP_S_inicializa_punteros_a_datos_auxiliares(&(msfo->p_un));
   MAP_S_inicializa_punteros_a_datos_auxiliares(&(msfo->p_au));

   MAP_S_inicializa_pila_de_formato_de_dato(msfo);
   msfo_var=&msfo_var_aux;
   MAP_S_inicializa_pila_de_formato_de_dato_var(msfo_var);

   if(MAP_SC_TODO==(MAP_SC_TODO&cl_op)){// Se pueden realizar todas las operaciones
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ * ≥ x8≥ * ≥ x8≥ * ≥   ≥ * ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    //    MAP_configura_dato_b(fd,dto,dir_bit,coma);
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_x2|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_un),&(msfo->ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // x7
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // derecha
    // x6der a
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // x6izq b
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // para la multiplicaci¢n       
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|5,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    
   }
   else if(MAP_SC_DIVI==(MAP_SC_DIVI&cl_op)){
   //   ORDEN DE DATOS PARA LA DIVISI‡N
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥  b≥ x3≥  b≥ x3≥  a≥ x3≥  a≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x4≥   ≥ x4≥   ≥ x4≥   ≥ x4≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x5≥   ≥ x5≥   ≥ x5≥   ≥ x5≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // b y a: (es 'x6' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_x2|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_un),&(msfo->ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // derecha
    // x6der a
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // x6izq b
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // para la multiplicaci¢n       
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_MULT==(MAP_SC_MULT&cl_op)){
   //   ORDEN DE DATOS PARA LA MULTIPLICACI‡N
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥  b≥ x3≥  b≥ x3≥  a≥ x3≥  a≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ y4≥   ≥ y4≥   ≥   ≥   ≥   ≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ y5≥   ≥ y5≥   ≥   ≥   ≥   ≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ y6≥   ≥ y6≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // b y a: (es 'x6' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_x2|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_un),&(msfo->ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // derecha
    // x6der a
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // x6izq b
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|2,0);
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ui),&(msfo->ant->fd));
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // para la multiplicaci¢n       
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|5,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_RAIZ==(MAP_SC_RAIZ&cl_op)){
   //   ORDEN DE DATOS PARA LA RA÷Z CUADRADA
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ * ≥  a≥ * ≥  a≥ * ≥   ≥ * ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // a: (es 'x8' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_x2|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_un),&(msfo->ant->fd));
    // x6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // x7
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit_ultimo|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ui),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // para la multiplicaci¢n       
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y6
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|5,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_SUMA==(MAP_SC_SUMA&cl_op)){
   //   ORDEN DE DATOS PARA LA SUMA DE 2 AUXILIARES
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x3≥   ≥ x3≥   ≥ x3≥   ≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x4≥   ≥ x4≥   ≥ x4≥   ≥ x4≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x5≥   ≥ x5≥   ≥ x5≥   ≥ x5≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // x2: (es 's' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_SIZQ==(MAP_SC_SIZQ&cl_op)){
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_SDER==(MAP_SC_SDER&cl_op)){
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_OPBI==(MAP_SC_OPBI&cl_op)){
   //   ORDEN DE DATOS PARA LAS OPERACIONES BINARIAS
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x3≥   ≥ x3≥   ≥ x3≥   ≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x4≥   ≥ x4≥   ≥ x4≥   ≥ x4≥ 4
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // x2: (es 's' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
   
   }
   else if(MAP_SC_BDER==(MAP_SC_BDER&cl_op)){
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_BIZQ==(MAP_SC_BIZQ&cl_op)){
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|3,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_OPUN==(MAP_SC_OPUN&cl_op)){
   //   ORDEN DE DATOS PARA LAS OPERACIONES UNARIAS
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x3≥   ≥ x3≥   ≥ x3≥   ≥ x3≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // x2: (es 's' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_UDER==(MAP_SC_UDER&cl_op)){
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_UIZQ==(MAP_SC_UIZQ&cl_op)){
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|2,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else if(MAP_SC_MUEV==(MAP_SC_MUEV&cl_op)){
   //   ORDEN DE DATOS PARA EL MOVIMIENTO DE DATOS
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // x2: (es 's' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }
   else{// por defecto
    msfo->clases_de_op=MAP_SC_MUEV;
   //   ORDEN DE DATOS PARA EL MOVIMIENTO DE DATOS
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥ x1≥   ≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ x2≥   ≥ x2≥   ≥ x2≥   ≥ x2≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // x2: (es 's' de MAP_SC_TODO)
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // s
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto_doble,dir_bit|1,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_doble(
           &(msfo->p_ue),&(msfo->ant->fd));
    // derecha
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_ue),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|0,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|1,0);
    //msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_ue),&(msfo->ant->fd));

   }

   if(cl_op&MAP_SC_EFLO_){
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥ e ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // e: auxiliar para contener el exponente, para variables en punto
   // flotante. Tiene la mitad de tama§o que las variables.
    // e
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto&(dto>>1),dir_bit_mitad|6,0);
    msfo->cont_bits_datos_asignables-=(msfo->ant->fd.tam>>1);
    MAP_S_carga_puntero_a_datos_auxiliares_tam_variable(
           &(msfo->p_ue),&(msfo->ant->fd));
   }

   if(cl_op&MAP_SC_EDES_){
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥ d ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   // d: auxiliar para contener el desbordamiento. Tiene un bit.
    // d
    dir_bit_desbordamiento=
          (((ep->tam_dato-1)*ep->primer_uno)|dir_mitad|dir)*CANTIDAD_DE_BITS_MAP;
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),0,dir_bit_desbordamiento|6,0);
    msfo->cont_bits_datos_asignables-=1;
    MAP_S_carga_puntero_a_datos_auxiliares_tam_variable(
           &(msfo->p_ue),&(msfo->ant->fd));
   }

   // AUXILIAREES AGREGADOS:
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥ A4≥   ≥ A4≥   ≥ A4≥   ≥ A4≥   ≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ A4≥   ≥ A4≥   ≥ A4≥   ≥ A4≥   ≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ A2≥   ≥ A2≥   ≥ A2≥ A8≥ A2≥ A8≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ A8≥   ≥ A8≥   ≥ A8≥ A8≥ A8≥ A8≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ A8≥ A8≥ A8≥ A8≥ A8≥ A8≥ A8≥ A8≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ

   if(cl_op&MAP_SC_2AUX_){// Se agregan auxiliares
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ A2≥   ≥ A2≥   ≥ A2≥   ≥ A2≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
    // derecha
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|5,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_au),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|5,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_au),&(msfo->ant->fd));
   }

   if(cl_op&MAP_SC_4AUX_){// Se agregan auxiliares
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //    8   7   6   5   4   3   2   1
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥ A4≥   ≥ A4≥   ≥ A4≥   ≥ A4≥   ≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ A4≥   ≥ A4≥   ≥ A4≥   ≥ A4≥   ≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
    // derecha
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_au),&(msfo->ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_au),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|0,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_au),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|4,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_au),&(msfo->ant->fd));
   }

   if(cl_op&MAP_SC_8AUX_){// Se agregan auxiliares
   //   ORDEN DE DATOS PARA TODAS LAS OPERACIONES
   //  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 1 bit
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 2
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 3
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 4
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 5
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥   ≥   ≥   ≥   ≥   ≥ A8≥   ≥ A8≥ 6
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ A8≥   ≥ A8≥   ≥ A8≥ A8≥ A8≥ A8≥ 7
   //  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
   //  ≥ A8≥ A8≥ A8≥ A8≥ A8≥ A8≥ A8≥ A8≥ 8
   //  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   //    8   7   6   5   4   3   2   1
    // derecha
    // x1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|5,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_au),&(msfo->ant->fd));
    // x2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|6,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_au),&(msfo->ant->fd));
    // x3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit|7,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_au),&(msfo->ant->fd));
    // x4
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|6,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_au),&(msfo->ant->fd));
    // x5
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_ultimo|7,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_derecha(
           &(msfo->p_au),&(msfo->ant->fd));
    // izquierda
    // y1
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad|7,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_au),&(msfo->ant->fd));
    // y2
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|6,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_au),&(msfo->ant->fd));
    // y3
    if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
    MAP_configura_dato_b(&(msfo->ant->fd),dto,dir_bit_mitad_ultimo|7,0);
    msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
    MAP_S_carga_puntero_a_datos_auxiliares_izquierda(
           &(msfo->p_au),&(msfo->ant->fd));
   }

   // Configura todos los datos como modificables y auxiliares
   sig=msfo->sig;
   while(sig!=NULL){
    sig->fd.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;
    sig=sig->sig;
   }

   if(MAP_S_pila_no_vacia(pila)==0) return 0;// pila vac°a
   
   do{
    pila->sig->d->rr=0;
    pila->sig->d->d=NULL;
    pila->sig->d->exponente=NULL;
    pila->sig->d->mantisa=NULL;
    pila->sig->d->ep=ep;
    pila->sig->d->a_i_sel=(int *)calloc(ep->nivel,sizeof(int));
    pila->sig->d->pos_ind_extra=(int *)calloc(1,sizeof(int));
    pila->sig->d->ind_extra=(long long int *)calloc(1,sizeof(long long int));
    if((pila->sig->rr)&MAP_S_PUNTO_FIJO){
    
     dto_aux=((pila->sig->tam)-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
     if(MAP_S_busca_ubicacion_de_dato(ep,
      msfo,msfo_var,dir_bit,pila->sig->tam,dto_aux,&dir_aux,&_variable_aux1)) break;
     if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
     MAP_configura_dato_b(&(msfo->ant->fd),dto_aux,dir_aux,pila->sig->coma);
     msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
     msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
     msfo->ant->fd.tipo=pila->sig->tipo;
     msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
     pila->sig->d->d=&(msfo->ant->fd);
     pila->sig->d->rr|=MAP_S_PUNTO_FIJO;
#if MAP_S_DETECTA_ERROR_DE_OPERACION == 1
     // desborde
     if(MAP_S_busca_ubicacion_de_dato(
               ep,msfo,msfo_var,dir_bit,1,0,&dir_aux,&_variable_aux1)==0){
      if(MAP_S_carga_pila_de_formato_de_dato(msfo)==0){
       MAP_configura_dato_b(&(msfo->ant->fd),0,dir_aux,0);
       msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
       msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
       msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
       pila->sig->d->desborde=&(msfo->ant->fd);
       pila->sig->d->desborde->tipo=MAP_COMPLEMENTO_A_DOS;
      }
     }
#endif
    }
    if((pila->sig->rr)&MAP_S_PUNTO_FLOTANTE){
     ////////////////////////////////
     dto_aux=((pila->sig->tam)-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
     dto_aux_e=((pila->sig->tam_e)-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
     if(MAP_S_busca_ubicacion_de_mantisa_y_exponente(ep,msfo,msfo_var,dir_bit,
               pila->sig->tam,dto_aux,&dir_aux,
               pila->sig->tam_e,dto_aux_e,&dir_aux_e,&_variable_aux1,&_variable_aux2)==0){ // tiene lugar
      // mantisa
      if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
      MAP_configura_dato_b(&(msfo->ant->fd),dto_aux,dir_aux,0);
      msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
      msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
      msfo->ant->fd.tipo=MAP_COMPLEMENTO_A_DOS;
      msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
      pila->sig->d->mantisa=&(msfo->ant->fd);
      pila->sig->d->rr=MAP_S_PUNTO_FLOTANTE;
      // exponente
      if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
      MAP_configura_dato_b(&(msfo->ant->fd),dto_aux_e,dir_aux_e,0);
      msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
      msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
      msfo->ant->fd.tipo=MAP_COMPLEMENTO_A_DOS;
      msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
      pila->sig->d->exponente=&(msfo->ant->fd);
      pila->sig->d->rr=MAP_S_PUNTO_FLOTANTE;
     }
     else{
      if(MAP_S_busca_ubicacion_de_dato(
                ep,msfo,msfo_var,dir_bit,pila->sig->tam,dto_aux,&dir_aux,&_variable_aux1)) return 0;// no tiene lugar
      ant=msfo->ant;
      //mantisa
      if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
      MAP_configura_dato_b(&(msfo->ant->fd),dto_aux,dir_aux,0);
      msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
      msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
      msfo->ant->fd.tipo=MAP_COMPLEMENTO_A_DOS;
      msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
      pila->sig->d->mantisa=&(msfo->ant->fd);
      pila->sig->d->rr=MAP_S_PUNTO_FLOTANTE;

      if(MAP_S_busca_ubicacion_de_dato(
                ep,msfo,msfo_var,dir_bit,pila->sig->tam_e,dto_aux_e,&dir_aux_e,&_variable_aux1)){
       msfo->cont_bits_datos_asignables+=msfo->ant->fd.tam;
       pila->sig->d->mantisa=NULL;
       free(msfo->ant);
       msfo->ant=ant;
       return 0;// no tiene lugar
      }
      // exponente
      if(MAP_S_carga_pila_de_formato_de_dato(msfo)) return MAP_S_ERROR_SIN_MEMORIA;
      MAP_configura_dato_b(&(msfo->ant->fd),dto_aux_e,dir_aux_e,0);
      msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
      msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
      msfo->ant->fd.tipo=MAP_COMPLEMENTO_A_DOS;
      msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
      pila->sig->d->exponente=&(msfo->ant->fd);
      pila->sig->d->rr=MAP_S_PUNTO_FLOTANTE;
     }
#if MAP_S_DETECTA_ERROR_DE_OPERACION
     // f_error
     if(MAP_S_busca_ubicacion_de_dato(
               ep,msfo,msfo_var,dir_bit,1,0,&dir_aux,&_variable_aux1)==0){
      if(MAP_S_carga_pila_de_formato_de_dato(msfo)==0){
       MAP_configura_dato_b(&(msfo->ant->fd),0,dir_aux,0);
       msfo->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
       msfo->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
       msfo->cont_bits_datos_asignables-=msfo->ant->fd.tam;
       pila->sig->d->f_error=&(msfo->ant->fd);
       pila->sig->d->f_error->tipo=MAP_COMPLEMENTO_A_DOS;
      }
     }
#endif
     ///////////////////////////////////////////
    }

    MAP_S_quita_un_elemento_de_la_pila_de_s_dato(pila);
   }while(MAP_S_pila_no_vacia(pila));

   return 0;
}



/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 F°n de la definici¢n de variables

 PROCESO:
 - Determina el tama§o del formato de operaci¢n, a partir de la variable
 de mayor tama§o.
 - Ordena las variables definidas, en el patr¢n de formatos de operaci¢n
*/
int MAP_S_fin_define_var(MAP_S_DEFINE_VARIABLE *dv,
                         int separacion1,// n£mero de celdas de separaci¢n entre cada bit
                                        //de todos los datos (primer_uno), generalmente '2'
                         unsigned int *cfo1,// configura el arreglo de formato de operaci¢n
                         int *cfn1)// configura los niveles de asignaci¢n
{
   int i,j,tam_max;
   unsigned int dto,dto_aux;
   unsigned int cl_op,masc;
   int i_ultimo;//°ndice de £ltimo elemento de configuraci¢n
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION p_fo,*sig;
   int n_msfo;
   int separacion;
   struct MAP_PILA_DE_S_DATO *pila;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del elemento de procesamiento
   unsigned int *cfo;
   // Sucesi¢n generada: TODO, MUEV, MUEV, MUEV, MUEV, ...
   unsigned int cfo_def[]={
                           MAP_SC_REPITE_ULTIMO,// mÇtodo de repetici¢n
                           MAP_SC_TODO,
                           MAP_SC_MUEV,
                           MAP_SC_FIN// Fin del arreglo
                          };
   int *cfn;
   int cfn_def[]={
                  4,// cantidad de datos por linea
                  0,0,0,0,
                  0,0,0,0,
                  0,0,0,0,
                  3,3,3,3,
                  2,2,2,2,
                  1,1,1,1,
                  1,1,1,1,
                  1,1,1,1,
                  MAP_SC_N_FIN// Fin del arreglo bidimensional
                 };

   ep=&(dv->ep);
   pila=&(dv->psd);
   if(cfo1==NULL) cfo=cfo_def;
   else           cfo=cfo1;
   if(cfn1==NULL) cfn=cfn_def;
   else           cfn=cfn1;
   tam_max=MAP_S_busca_maximo_tam_de_dato_en_la_pila(pila);
   if(tam_max<4) return 0;
   MAP_S_inicializa_pila_de_formato_de_operacion(&p_fo);
   separacion=MAP_S_calcula_valor_minimo_potencia_de_dos(separacion1);
   if(separacion<MAP_S_SEPARACION_MINIMA) separacion=MAP_S_SEPARACION_MINIMA;

   dto=(tam_max-1)*separacion*CANTIDAD_DE_BITS_MAP;// uniforme

   ep->tam_operacion=tam_max*separacion*2;// cantidad de celdas de la operaci¢n
   ep->desp_tam_operacion=indice_de_desplazamiento(ep->tam_operacion);
   ep->n_bits_datos_asignables=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   ep->tam_dato=tam_max;
   ep->dto=dto;
   ep->primer_uno=separacion;
   // Primer nivel
   ep->ep_sup=NULL;
   ep->nivel=1;
   ep->cfn=cfn;
   
   ep->sci=MAP_S_SCI_V;// por variable, por defecto
   ep->n_2=0;
   ep->m=0;
   ep->dc_sel=MAP_SEL_DC;// Selecciona todo el elemento de procesamiento
   ep->i_sel=0;
   ep->ep_a=NULL;
   ep->map=NULL;

   i_ultimo=MAP_S_obtiene_el_indice_de_ultimo(cfo);
   masc=MAP_S_calcula_valor_minimo_potencia_de_dos(i_ultimo)-1;
   i=0;
   while(MAP_S_pila_no_vacia(pila)){
    cl_op=MAP_S_obtiene_clase_de_operacion(cfo,masc,i_ultimo,i);
    MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           &p_fo,cl_op,dv,i,cfn);
    i++;
   }
   n_msfo=MAP_S_calcula_valor_minimo_potencia_de_dos(i);
   for(;i<n_msfo;i++){
    cl_op=MAP_S_obtiene_clase_de_operacion(cfo,masc,i_ultimo,i);
    MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           &p_fo,cl_op,dv,i,cfn);
   }
   ep->tam_elemento_de_procesamiento=ep->tam_operacion*n_msfo;
   ep->desp_tam_elemento_de_procesamiento=
        indice_de_desplazamiento(ep->tam_elemento_de_procesamiento);
   // m†scara 2
   ep->m2=(ep->tam_elemento_de_procesamiento-1)&(~(ep->tam_operacion-1));
   // Formato de dato para el movimiento
   dto_aux=ep->tam_elemento_de_procesamiento/separacion;
   dto_aux=(dto_aux-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   MAP_configura_dato_b(&(ep->fd_mov1),dto_aux,0,0);
   ep->fd_mov1.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;
   MAP_configura_dato_b(&(ep->fd_mov2),dto_aux,1,0);
   ep->fd_mov2.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;

   ep->msfo=(MAP_S_FORMATO_DE_OPERACION *)calloc(n_msfo,sizeof(MAP_S_FORMATO_DE_OPERACION));
   if(ep->msfo==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   ep->n_msfo=n_msfo;

   sig=p_fo.sig;
   for(j=0;(j<n_msfo)&&(sig!=NULL);j++){
    ep->msfo[j]=sig->msfo;
    MAP_S_quita_un_elemento_de_la_pila_de_formato_de_operacion(&p_fo);
    sig=p_fo.sig;
   }

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Crea un elemento de procesamiento
 - El tama§o del elemento de procesamiento es fijo
 - Reemplaza a la funci¢n 'MAP_S_fin_define_var'
 - Crea un elemento en el primer nivel
*/
int MAP_S_crea_elemento_de_procesamiento(
           MAP_S_DEFINE_VARIABLE *dv,
           long long int numero_de_formatos_operacion,// cantidad de formatos de operaci¢n
           int tam_de_formatos_de_operacion,// tama§o de formatos de operaci¢n
           int separacion1,// n£mero de celdas de separaci¢n entre cada bit
                           //de todos los datos (primer_uno), generalmente '2'
           unsigned int *cfo1,// configura el arreglo de formato de operaci¢n
           int *cfn1)// configura la asignaci¢n de niveles
{
   int i,j,tam_dato;
   unsigned int dto,dto_aux;
   unsigned int cl_op,masc;
   int i_ultimo;//°ndice de £ltimo elemento de configuraci¢n
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION p_fo,*sig;
   int n_msfo,tam_ep_basico;
   long long int aux;
   int separacion;
   struct MAP_PILA_DE_S_DATO *pila;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del elemento de procesamiento
   unsigned int *cfo;
   // Sucesi¢n generada: TODO, MUEV, MUEV, MUEV, MUEV, ...
   unsigned int cfo_def[]={
                           MAP_SC_REPITE_ULTIMO,// mÇtodo de repetici¢n
                           MAP_SC_TODO,
                           MAP_SC_MUEV,
                           MAP_SC_FIN// Fin del arreglo
                          };
   int *cfn;
   int cfn_def[]={
                  4,// cantidad de datos por linea
                  0,0,0,0,
                  0,0,0,0,
                  0,0,0,0,
                  3,3,3,3,
                  2,2,2,2,
                  1,1,1,1,
                  1,1,1,1,
                  1,1,1,1,
                  MAP_SC_N_FIN// Fin del arreglo bidimensional
                 };

   ep=&(dv->ep);
   pila=&(dv->psd);
   if(cfo1==NULL) cfo=cfo_def;
   else           cfo=cfo1;
   if(cfn1==NULL) cfn=cfn_def;
   else           cfn=cfn1;

   MAP_S_inicializa_pila_de_formato_de_operacion(&p_fo);
   separacion=MAP_S_calcula_valor_minimo_potencia_de_dos(separacion1);
   if(separacion<MAP_S_SEPARACION_MINIMA) separacion=MAP_S_SEPARACION_MINIMA;

   tam_dato=MAP_S_calcula_valor_minimo_potencia_de_dos(
                 tam_de_formatos_de_operacion);
   tam_dato>>=1;//dividido dos
   tam_dato/=separacion;
   if(tam_dato<4) return 0;
   dto=(tam_dato-1)*separacion*CANTIDAD_DE_BITS_MAP;// uniforme

   ep->tam_operacion=tam_dato*separacion*2;// cantidad de celdas de la operaci¢n
   ep->desp_tam_operacion=indice_de_desplazamiento(ep->tam_operacion);
   ep->n_bits_datos_asignables=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   ep->tam_dato=tam_dato;
   ep->dto=dto;
   ep->primer_uno=separacion;
   // Primer nivel
   ep->ep_sup=NULL;
   ep->nivel=1;
   ep->cfn=cfn;
   
   ep->sci=MAP_S_SCI_V;// por variable, por defecto
   ep->n_2=0;
   ep->m=0;
   ep->dc_sel=MAP_SEL_DC;// Selecciona todo el elemento de procesamiento
   ep->i_sel=0;
   ep->ep_a=NULL;
   ep->map=NULL;

   i_ultimo=MAP_S_obtiene_el_indice_de_ultimo(cfo);
   masc=MAP_S_calcula_valor_minimo_potencia_de_dos(i_ultimo)-1;
   aux=MAP_S_calcula_valor_minimo_potencia_de_dos64(
                 numero_de_formatos_operacion);

   ep->tam_elemento_de_procesamiento=ep->tam_operacion*aux;
   ep->desp_tam_elemento_de_procesamiento=
        indice_de_desplazamiento64(ep->tam_elemento_de_procesamiento);
   // calcula m†scara 2
   ep->m2=(ep->tam_elemento_de_procesamiento-1)&(~(ep->tam_operacion-1));
   // Formato de dato para el movimiento
   dto_aux=ep->tam_elemento_de_procesamiento/separacion;
   dto_aux=(dto_aux-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   MAP_configura_dato_b(&(ep->fd_mov1),dto_aux,0,0);
   ep->fd_mov1.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;
   MAP_configura_dato_b(&(ep->fd_mov2),dto_aux,1,0);
   ep->fd_mov2.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;

   ep->msfo_var=(MAP_S_FORMATO_DE_OPERACION_VAR *)calloc(aux,sizeof(MAP_S_FORMATO_DE_OPERACION_VAR));
   if(ep->msfo_var==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   ep->n_msfo_var=aux;
   tam_ep_basico=ep->tam_operacion*dv->nivel_basico;
   ep->desp_ep_basico=indice_de_desplazamiento(tam_ep_basico);

   n_msfo=aux;
#ifndef MAP_S_PRUEBA_CON_MSFO_GRANDE
   //cambia el n_msfo, para que solo abarque el ep b·sico
   if(dv->nivel_basico) n_msfo=dv->nivel_basico;
#endif   
   for(i=0;i<n_msfo;i++){// inicializa sola mente la parte de nivel b·sico
    ep->msfo_var[i].ant=NULL;
    ep->msfo_var[i].sig=NULL;
   }
   ep->i_msfo_var=n_msfo;
   ep->msfo=(MAP_S_FORMATO_DE_OPERACION *)calloc(n_msfo,sizeof(MAP_S_FORMATO_DE_OPERACION));
   if(ep->msfo==NULL) return MAP_S_ERROR_SIN_MEMORIA;
   ep->n_msfo=n_msfo;
   for(i=0;i<n_msfo;i++){
    cl_op=MAP_S_obtiene_clase_de_operacion(cfo,masc,i_ultimo,i);
    MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion(
           &p_fo,cl_op,dv,i,cfn);
    ep->msfo[i]=p_fo.sig->msfo;
    MAP_S_quita_un_elemento_de_la_pila_de_formato_de_operacion(&p_fo);
    MAP_S_inicializa_dir_msfo(&(ep->msfo[i]));
   }

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Crea un arreglo de elementos de procesamiento, y lo ubica
en la memoria asociativa.
*/
int MAP_S_crea_arreglo_de_ep(MAP_S_DEFINE_VARIABLE *dv,long long int cantidad_de_ep)
{
   int tam_ep;// tama§o del elemento de procesamiento
   MAP *map;

   if(dv->ep.ep_a==NULL){
    tam_ep=dv->ep.tam_elemento_de_procesamiento;
   }
   else{
    tam_ep=calcula_palabra_dc_MAP(dv->ep.ep_a);
   }
   // Crea un bloque
   map=asignar_MAP(cantidad_de_ep,tam_ep);
   if(map==NULL) return MAP_S_ERROR_SIN_MEMORIA_ASOCIATIVA;
   dv->ep.map=map;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
 Libera la memoria asignada al elemento de procesamiento
*/
int MAP_S_libera_define_var(MAP_S_DEFINE_VARIABLE *dv)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;
   int i;

   ep=&(dv->ep);
   ep=MAP_S_busca_elemento_de_procesamiento_principal(ep);

   for(i=0;i<ep->n_msfo;i++){
    while(ep->msfo[i].sig!=NULL){
     MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato(&(ep->msfo[i]));
    }
    free(ep->msfo[i].p_ue.aux_der);
    free(ep->msfo[i].p_ue.aux_izq);
    free(ep->msfo[i].p_ue.aux_td);
    free(ep->msfo[i].p_ue.aux_tv);

    free(ep->msfo[i].p_ui.aux_der);
    free(ep->msfo[i].p_ui.aux_izq);
    free(ep->msfo[i].p_ui.aux_td);
    free(ep->msfo[i].p_ui.aux_tv);

    free(ep->msfo[i].p_un.aux_der);
    free(ep->msfo[i].p_un.aux_izq);
    free(ep->msfo[i].p_un.aux_td);
    free(ep->msfo[i].p_un.aux_tv);

    free(ep->msfo[i].p_au.aux_der);
    free(ep->msfo[i].p_au.aux_izq);
    free(ep->msfo[i].p_au.aux_td);
    free(ep->msfo[i].p_au.aux_tv);
   }
   free(ep->msfo);
   ep->msfo=NULL;
   ep->n_msfo=0;

   for(i=0;i<ep->n_msfo_var;i++){
    while(ep->msfo_var[i].sig!=NULL){
     MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato_var(&(ep->msfo_var[i]));
    }
   }
   free(ep->msfo_var);
   ep->msfo_var=NULL;
   ep->n_msfo_var=0;
   
   return 0;
}

/*******************************************************************
 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
 
 Nivel 1                ---------> nivel mayor
        
        Nivel 2
              
              Nivel 3   ---------> nivel menor
 
        SISTEMA MULTIDIMENSIONAL (POR NIVELES):
        --------------------------------------
  Cada nivel se representa por una estructura de elemento de
 procesamiento, y no hay l°mite en la cantidad de niveles.
  En el primer nivel se guardan todas las variables, de los
 diferentes niveles. Cada nivel posee un espacio de memoria, en el
 cual puede acumular variables. El espacio de memoria para cada
 nivel, se puede modificar.
  El primer nivel es el de mayor cantidad de celdas, y en los
 siguientes niveles va disminuyendo.

 DEFINICI‡N DE NIVELES:
 ---------------------
  Se tiene que definir el primer nivel, el cual sirve de base
 para el siguiente, de esa manera se forman todos los niveles.

 DEFINICI‡N DE VARIABLES POR NIVELES:
 -----------------------------------
  Se tiene que indicar el nivel y los datos de la variable.

 CONFIGURACI‡N DE NIVELES:
 ------------------------
  Consiste en seleccionar dos cosas:
 - Selecciona todo el nivel
 - Selecciona un elemento del nivel, y se tiene que indicar el
 °ndice del elemento.

 OPERACIONES CON VARIABLES:
 -------------------------
  No se puede seleccionar todo, en los niveles comprendidos entre el
 nivel en el que se realiza la operaci¢n, y el nivel menor, indicado
 por una variable.

 1- VARIABLES DE UN MISMO NIVEL, QUE SE PROCESAN EN EL MISMO NIVEL:
   No es necesaria la configuraci¢n de niveles.
   
 2- VARIABLES DE UN MISMO NIVEL, QUE SE PROCESAN EN UN NIVEL MAYOR:
   Se tiene que seleccionar un °ndice por cada nivel, hasta llegar al
  nivel de las variables.
   
 3- VARIABLES DE DISTINTOS NIVELES, QUE SE PROCESAN EN EL NIVEL
    MAYOR, INDICADO POR UNA VARIABLE:
   Se tiene que seleccionar un °ndice por cada nivel, desde el mayor
  hasta llegar al menor.
    
 4- VARIABLES DE DISTINTOS NIVELES, QUE SE PROCESAN EN UN NIVEL
    MAYOR, A LAS VARIABLES:
   Se tiene que seleccionar un °ndice por cada nivel, hasta llegar al
  menor nivel de las variables.

 ERRORES:
 -------
 - No se pueden definir dos niveles que descienden de un mismo nivel
 - No se puede definir un vivel que no descienda del £ltimo
 definido anteriormente.
 - Se puede generar un error si la configuraci¢n de clases de
 formatos de operaci¢n, no se repite con relaci¢n al menor nivel.
 - No se puede procesar una variable en un nivel inferior al que
 pertenece.

 VENTAJAS DE LA PROGRAMACI‡N MULTIDIMENSIONAL:
 --------------------------------------------
 - A mayor nivel, mayor es la cantidad de variables que se pueden
 definir
 - A menor nivel, mayor es la capacidad de procesamiento en
 paralelo
  Conbinando estas caracter°sticas se pueden crear programas de un
 buÇn rendimiento.
 

 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
 MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL MULTIDIMENSIONAL
********************************************************************/

/**/
int MAP_S_carga_variables(
           MAP_S_DEFINE_VARIABLE *dv,
           MAP_S_FORMATO_DE_OPERACION *msfo,
           MAP_S_FORMATO_DE_OPERACION_VAR *msfo_var,
           int indice)
{
   int i,_variable_aux1;
   unsigned int dir_aux,dto_aux;
   unsigned int dir,dir_bit;
   struct MAP_PILA_DE_S_DATO *pila;// datos a ordenar
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// puntero del elemento de procesamiento

   ep=&(dv->ep);
   pila=&(dv->psd);

   dir=ep->tam_operacion*indice;// direcci¢n en celdas
   dir_bit=dir*CANTIDAD_DE_BITS_MAP;

   if(MAP_S_pila_no_vacia(pila)==0) return 0;// pila vac°a
   
   do{
    dto_aux=((pila->sig->tam)-1)*ep->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
    if(MAP_S_busca_ubicacion_de_dato(ep,
     msfo,msfo_var,dir_bit,pila->sig->tam,dto_aux,&dir_aux,&_variable_aux1)) break;
    if(MAP_S_carga_pila_de_formato_de_dato_var(msfo_var)) return MAP_S_ERROR_SIN_MEMORIA;
    pila->sig->d->rr=0;
    pila->sig->d->d=NULL;
    pila->sig->d->exponente=NULL;
    pila->sig->d->mantisa=NULL;
    pila->sig->d->ep=ep;
    pila->sig->d->a_i_sel=(int *)calloc(ep->nivel,sizeof(int));
    pila->sig->d->pos_ind_extra=(int *)calloc(1,sizeof(int));
    pila->sig->d->ind_extra=(long long int *)calloc(1,sizeof(long long int));
    for(i=0;i<ep->nivel;i++) pila->sig->d->a_i_sel[i]=0;
    pila->sig->d->pos_ind_extra[0]=-1;
    pila->sig->d->ind_extra[0]=0;
    if((pila->sig->rr)&MAP_S_PUNTO_FIJO){
     MAP_configura_dato_b(&(msfo_var->ant->fd),dto_aux,dir_aux,pila->sig->coma);
     msfo_var->ant->fd.acceso=MAP_DATO_NO_MODIFICABLE;
     msfo_var->ant->fd.correccion_del_cero=MAP_CERO_NO_TRANSFORMADO;
     msfo_var->cont_bits_datos_asignables-=msfo_var->ant->fd.tam;
     pila->sig->d->d=&(msfo_var->ant->fd);
     pila->sig->d->rr|=MAP_S_PUNTO_FIJO;
    }
    if((pila->sig->rr)&MAP_S_PUNTO_FLOTANTE){
     // --- NO DEFINIDO -------
    }

    MAP_S_quita_un_elemento_de_la_pila_de_s_dato(pila);
   }while(MAP_S_pila_no_vacia(pila));

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Crea un sub elemento de procesamiento
 - El tama§o del elemento de procesamiento es fijo
 - Reemplaza a la funci¢n 'MAP_S_fin_define_var'
 - Crea un elemento en otro nivel
*/
int MAP_S_crea_sub_elemento_de_procesamiento(
           MAP_S_DEFINE_VARIABLE *dv,
           MAP_S_DEFINE_VARIABLE *dv_sub,
           long long int numero_de_partes)// cantidad de elementos en que se divide
{
   int i;
   long long int n_msfo;
   unsigned int m1,m2;
   unsigned int dto_aux;
   struct MAP_PILA_DE_S_DATO *pila;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_sub;// puntero del elemento de procesamiento
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;

   ep=&(dv->ep);
   ep_sub=&(dv_sub->ep);
   pila=&(dv->psd);

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   dv_sub->ep=dv->ep;
   n_msfo=MAP_S_calcula_valor_minimo_potencia_de_dos64(numero_de_partes);
   ep_sub->n_msfo=n_msfo;
   ep_sub->tam_elemento_de_procesamiento=
    ep->tam_elemento_de_procesamiento/n_msfo;
   ep_sub->desp_tam_elemento_de_procesamiento=
        indice_de_desplazamiento64(ep_sub->tam_elemento_de_procesamiento);
   // Formato de dato para el movimiento
   dto_aux=ep_sub->tam_elemento_de_procesamiento/ep_sub->primer_uno;
   dto_aux=(dto_aux-1)*ep_sub->primer_uno*CANTIDAD_DE_BITS_MAP;// uniforme
   MAP_configura_dato_b(&(ep_sub->fd_mov1),dto_aux,0,0);
   ep_sub->fd_mov1.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;
   MAP_configura_dato_b(&(ep_sub->fd_mov2),dto_aux,1,0);
   ep_sub->fd_mov2.acceso=MAP_DATO_MODIFICABLE|MAP_DATO_AUXILIAR;

   ep_sub->ep_sup=ep;
   ep_sub->nivel=ep->nivel+1;
   ep_sub->n_2=n_msfo;
   ep_sub->n_2_desp=indice_de_desplazamiento64(n_msfo);
   // Calcula m†scara
   m1=ep->tam_elemento_de_procesamiento-1;
   m2=ep_sub->tam_elemento_de_procesamiento-1;
   ep_sub->m=m1&(~m2);
   ep_sub->m2=m2&(~(ep_sub->tam_operacion-1));

   for(i=0;i<n_msfo;i++){
    MAP_S_carga_variables(dv_sub,ep_principal->msfo,ep_principal->msfo_var,i);
   }

   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia el control del °ndice de la distribuci¢n compleja, para
  un elemento de procesamiento.
*/
int MAP_S_cambia_dc_ci(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
           int control)// configuraci¢n de control de °ndice
                       // MAP_S_SCI_E //por elemento de procesamiento
                       // MAP_S_SCI_V //por variable
{
   ep->sci=control;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---

  niv: con selecci¢n de nivel
*/
int MAP_S_cambia_dc_ci_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// nivel inferior
           int nivel,// nivel en el que se realiza el cambio
           int control)// configuraci¢n de control de °ndice
                       // MAP_S_SCI_E //por elemento de procesamiento
                       // MAP_S_SCI_V //por variable
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   ep_aux=ep;
   if((nivel>ep_aux->nivel)||(nivel<1)) return 1;
   while(ep_aux!=NULL){
    if(ep_aux->nivel==nivel){
     ep_aux->sci=control;
     break;
    }
    ep_aux=ep_aux->ep_sup;
   }
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia la forma de selecci¢n y el °ndice de la distribuci¢n compleja,
  para un elemento de procesamiento.
*/
int MAP_S_cambia_dc_fsi(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int dc_sel,                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno
           int i_sel)                 // configuraci¢n de °ndice
{
   ep->dc_sel=dc_sel;
   ep->i_sel=i_sel;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO --- */
int MAP_S_cambia_dc_fsi_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int nivel,
           int dc_sel,                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno
           int i_sel)                 // configuraci¢n de °ndice
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   ep_aux=ep;
   if((nivel>ep_aux->nivel)||(nivel<1)) return 1;
   while(ep_aux!=NULL){
    if(ep_aux->nivel==nivel){
     ep->dc_sel=dc_sel;
     ep->i_sel=i_sel;
     break;
    }
    ep_aux=ep_aux->ep_sup;
   }
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia la forma de selecci¢n de la distribuci¢n compleja,
  para un elemento de procesamiento.
*/
int MAP_S_cambia_dc_fs(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int dc_sel)                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno
{
   ep->dc_sel=dc_sel;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO --- */
int MAP_S_cambia_dc_fs_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int nivel,
           int dc_sel)                // configuraci¢n de forma de selecci¢n
                                      //MAP_SEL_DC// selecciona todo
                                      //MAP_NO_SEL_DC// selecciona uno
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   ep_aux=ep;
   if((nivel>ep_aux->nivel)||(nivel<1)) return 1;
   while(ep_aux!=NULL){
    if(ep_aux->nivel==nivel){
     ep->dc_sel=dc_sel;
     break;
    }
    ep_aux=ep_aux->ep_sup;
   }
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia el °ndice de la distribuci¢n compleja,
  para un elemento de procesamiento.
*/
int MAP_S_cambia_dc_fi(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int i_sel)                 // configuraci¢n de °ndice
{
   ep->i_sel=i_sel;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO --- */
int MAP_S_cambia_dc_fi_niv(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep, // elemento de procesamiento
           int nivel,
           int i_sel)                 // configuraci¢n de °ndice
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   ep_aux=ep;
   if((nivel>ep_aux->nivel)||(nivel<1)) return 1;
   while(ep_aux!=NULL){
    if(ep_aux->nivel==nivel){
     ep->i_sel=i_sel;
     break;
    }
    ep_aux=ep_aux->ep_sup;
   }
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia el °ndice de la distribuci¢n compleja,
  para una variable.
*/
int MAP_S_cambia_indice_de_variable(
                          int nivel,
                          MAP_S_DATO *d,// variable a configurar
                          int i_sel)    // configuraci¢n de °ndice
{
   int i;

   if(d->ep==NULL) return 1;
   if(nivel>d->ep->nivel) return 1;
   i=nivel-1;
   if(i<=0) return 1;
   d->a_i_sel[i]=i_sel;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Cambia el °ndice de la distribuci¢n compleja,
  para una variable.
*/
int MAP_S_cambia_indice_de_variable64(
                          int nivel,
                          MAP_S_DATO *d,// variable a configurar
                          long long int i_sel)    // configuraci¢n de °ndice
{
   int i;

   if(d->ep==NULL) return 1;
   if(nivel>d->ep->nivel) return 1;
   i=nivel-1;
   if(i<=0) return 1;
   if(i==d->pos_ind_extra[0]) d->ind_extra[0]=i_sel;
   else                    d->a_i_sel[i]=i_sel;
   
   return 0;
}

/* --- FUNCI‡N UTILIZADA POR EL USUARIO ---
  Busca el elemento de procesamiento que posee el mismo nivel
*/
MAP_S_ELEMENTO_DE_PROCESAMIENTO *MAP_S_busca_nivel(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_inf,// nivel inferior
           int nivel)// nivel
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   ep_aux=ep_inf;
   if((nivel>ep_aux->nivel)||(nivel<1)) return ep_inf;// error
   while(ep_aux!=NULL){
    if(ep_aux->nivel==nivel){
     return ep_aux;
    }
    ep_aux=ep_aux->ep_sup;
   }
   
   return ep_inf;// no se encontr¢ el nivel
}

#endif



/*******************************************************************************
                         Operaciones
*******************************************************************************/

#ifndef DEFINE_FUNCIONES_SIMPLIFICADO_DE_OPERACIONES_MAP



/*******************************************************************
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE

  Est† basado en el sistema de coma fija o punto fijo.

            CARACTER÷STICAS:
            ---------------
 - Mantisa y exponente en complemento a dos
 - El m†ximo tama§o de la mantisa, es el m†ximo tama§o de un
  n£mero en punto fijo
 - El m†ximo tama§o del exponente, es la mitad del m†ximo
  tama§o de un n£mero en punto fijo
 - En la normalizaci¢n se dejan dos bits de signo, a la
  izquierda. De esta manera se evita el desbordamiento en la
  suma y la resta, y se simplifica la ra°z cuadrada.
 - Al invertir la mantisa, no se incrementa.
 
  NORMALIZACI‡N:
  -------------
  Se dejan dos bits de signo, a la izquierda. Permite la
 simplificaci¢n de algunos c†lculos, pero se pierde un bit en la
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

  PASOS EN LA MULTIPLICACI‡N:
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

  PASOS EN LA DIVISI‡N:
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

  PASOS EN LA RA÷Z CUADRADA:
  -------------------------
 - Transladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra°z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Transladar el resultado.


        REPRESENTACI‡N DE NÈMEROS CON DESBORDAMIENTO:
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


  CORRECCI‡N DE ERRORES EN EL DESBORDAMIENTO DE LA SUMA DE MANTISAS:
  -----------------------------------------------------------------

  Ejemplo de sumas de dos bits:
 ⁄ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
 ≥-Primer n£mero  ≥ 00≥ 01≥ 10≥ 11≥ 00≥ 01≥ 10≥ 11≥ 00≥ 01≥ 10≥ 11≥ 00≥ 01≥ 10≥ 11≥
 ≥                ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥
 ≥-Segundo n£mero ≥ 00≥ 00≥ 00≥ 00≥ 01≥ 01≥ 01≥ 01≥ 10≥ 10≥ 10≥ 10≥ 11≥ 11≥ 11≥ 11≥
 ≥                ≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥
 ≥-Resultado      ≥ 00≥ 01≥ 10≥ 11≥ 01≥ 10≥ 11≥ 00≥ 10≥ 11≥ 00≥ 01≥ 11≥ 00≥ 01≥ 10≥
 ≥-Bit indicador  ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 0 ≥ 1 ≥ 0 ≥ 0 ≥ 1 ≥ 1 ≥ 0 ≥ 1 ≥ 1 ≥ 1 ≥
 ≥de signo de     ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥
 ≥desbordamiento  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥
 √ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ Suma decimal   ≥  0≥  1≥ -2≥ -1≥  0≥  1≥ -2≥ -1≥  0≥  1≥ -2≥ -1≥  0≥  1≥ -2≥ -1≥
 ≥                ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥+  ≥
 ≥                ≥  0≥  0≥  0≥  0≥  1≥  1≥  1≥  1≥ -2≥ -2≥ -2≥ -2≥ -1≥ -1≥ -1≥ -1≥
 ≥                ≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥ --≥
 ≥                ≥  0≥  1≥ -2≥ -1≥  1≥  2≥ -1≥  0≥ -2≥ -1≥ -4≥ -3≥ -1≥  0≥ -3≥ -2≥
 √ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ Desbordamiento ≥   ≥   ≥   ≥   ≥   ≥ X ≥   ≥   ≥   ≥   ≥ X ≥ X ≥   ≥   ≥ X ≥   ≥
 √ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ Signo          ≥ + ≥ + ≥ - ≥ - ≥ + ≥ + ≥ - ≥ + ≥ - ≥ - ≥ - ≥ - ≥ - ≥ + ≥ - ≥ - ≥
 ¿ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ

    COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE  COMA FLOTANTE
********************************************************************/





/* Calcula la distribuci¢n compleja, a partir del elemento de procesamiento */
int MAP_S_calcula_distribucion_compleja(
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal,// elemento de procesamiento principal
              unsigned int *spc_dato,             // dato de la distribuci¢n compleja
              unsigned int *spc_dir)              // direcci¢n de la distribuci¢n compleja
{
   unsigned int dir_aux,dato_aux,ind_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   dato_aux=dir_aux=0;
   if(ep_principal->ep_a!=NULL){
    dato_aux=ep_principal->ep_a->sp_dato;
    dir_aux=ep_principal->ep_a->sp_dir;
   }
   ep_aux=ep;
   while(ep_aux!=ep_principal){
    if(ep_aux->dc_sel==MAP_SEL_DC){// selecciona todo
     dato_aux|=ep_aux->m;
    }
    else{// if(p_aux->dc_sel==MAP_NO_SEL_DC){// selecciona uno
     ind_aux=ep_aux->i_sel<<ep_aux->desp_tam_elemento_de_procesamiento;
     dir_aux|=ep_aux->m&ind_aux;
    }
    ep_aux=ep_aux->ep_sup;
   }
   *spc_dato=dato_aux;
   *spc_dir=dir_aux;

   return 0;
}

/* Calcula la direcciÛn de la posiciÛn, para que msfo contenga pocos formatos
*/
int MAP_S_calcula_distribucion_compleja_pos_y_dir(
                    MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,
                    int *pos, unsigned int *spc_dir)
{
   *spc_dir=0;   
#ifndef MAP_S_PRUEBA_CON_MSFO_GRANDE
   *spc_dir=(*pos)>>indice_de_desplazamiento(ep->n_msfo);
   (*spc_dir)<<=ep->desp_ep_basico;
   (*pos)&=ep->n_msfo-1;
#endif   
   return 0;
}

/* Calcula dir de la distribuci¢n compleja, a partir del elemento de procesamiento */
int MAP_S_calcula_dir_de_distribucion_compleja(
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
              MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal,// elemento de procesamiento principal
              unsigned int *spc_dir)              // direcci¢n de la distribuci¢n compleja
{
   unsigned int dir_aux,ind_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux;

   dir_aux=0;
   if(ep_principal->ep_a!=NULL){
    dir_aux=ep_principal->ep_a->sp_dir;
   }
   ep_aux=ep;
   while(ep_aux!=ep_principal){
    ind_aux=ep_aux->i_sel<<ep_aux->desp_tam_elemento_de_procesamiento;
    dir_aux|=ep_aux->m&ind_aux;
    ep_aux=ep_aux->ep_sup;
   }
   *spc_dir=dir_aux;

   return 0;
}

/* Calcula la direcci¢n de la distribuci¢n compleja, de una variable */
int MAP_S_calcula_dir_distribucion_compleja_de_var(
              MAP_S_DATO *var,
              unsigned int *spc_dir)              // direcci¢n de la distribuci¢n compleja
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   ep=var->ep;
   *spc_dir=ep->m2&(var->d->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO);

   return 0;
}

/* Transforma 'a' al tipo de dato indicado por 't_d_d_convertido' */
int MAP_S_transforma_tipo_de_dato(
                    MAP *map,
                    unsigned int spc_dato,  // dato de la distribuci¢n compleja
                    unsigned int spc_dir,   // direcci¢n de la distribuci¢n compleja
                    int t_d_d_inicial,      // tipo de dato inicial
                    int t_d_d_convertido,   // tipo de dato convertido
                    MAP_FORMATO_DE_DATO *a, // dato
                    MAP_FORMATO_DE_DATO *x1,// auxiliar 1
                    MAP_FORMATO_DE_DATO *x2,// auxiliar 2
                    MAP_FORMATO_DE_DATO *desborde)// auxiliar 2
{
   MAP_FORMATO_DE_DATO x_aux;

   if(t_d_d_inicial==t_d_d_convertido) return 0;// no hace falta una conversi¢n
   if(t_d_d_inicial==MAP_COMPLEMENTO_A_UNO){
    if(t_d_d_convertido==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_de_complemento_a_1_a_complemento_a_2_b(
                 map,spc_dato,spc_dir,a,x1,x2,
                 MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN);
     a->tipo=MAP_COMPLEMENTO_A_DOS;
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
   }
   else if(t_d_d_inicial==MAP_COMPLEMENTO_A_DOS){
    if(t_d_d_convertido==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_de_complemento_a_2_a_complemento_a_1_b(
                 map,spc_dato,spc_dir,a,x1,x2,
                 MAP_SEL_P_INICIO|MAP_SEL_P_MEDIO|MAP_SEL_P_FIN);
     if(desborde!=NULL){
      MAPOLUE_detecta_error_en_complemento_c2(map,spc_dato,spc_dir,a,x1);
      MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,a->tam-1);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,desborde,0);
     }
     a->tipo=MAP_COMPLEMENTO_A_UNO;
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
   }
   else{
    return MAP_S_ERROR_SIN_T;
   }

   return 0;
}

/* Desplaza 'a', hasta que coincida con la coma */
int MAP_S_ordena_la_coma(
                    MAP *map,
                    unsigned int spc_dato,  // dato de la distribuci¢n compleja
                    unsigned int spc_dir,   // direcci¢n de la distribuci¢n compleja
                    MAP_FORMATO_DE_DATO *a, // dato
                    MAP_FORMATO_DE_DATO *x1,// auxiliar 1
                    int coma)               // posici¢n final de la coma
{
   int dif_coma;// diferencia de coma

   dif_coma=coma-a->coma;
   if(dif_coma>=0){// desplazamiento a la izquierda
    MAPLUSE_desplazamiento_a_la_izquierda(map,spc_dato,spc_dir,a,dif_coma);
   }
   else{// desplazamiento a la derecha y mantenimiento del signo
    dif_coma=-dif_coma;// m¢dulo de dif_coma
    MAPLUSE_desplazamiento_a_la_derecha_cmds(map,spc_dato,spc_dir,a,x1,dif_coma);
   }

   return 0;
}

/* Crea un sub formato de dato */
int MAP_S_crea_sub_formato_de_dato(
                  MAP_FORMATO_DE_DATO *fd_i,// inicial
                  MAP_FORMATO_DE_DATO *fd_s,// sub formato de dato
                  unsigned int dto,         // dato del sub formato de dato
                  int tam,                  // tama§o del sub formato de dato
                  int pos)                  // posici¢n del sub formato de dato
{
   unsigned int primer_uno,dir_ad;

   *fd_s=*fd_i;
   fd_s->dato_patron=dto;
   fd_s->tam=tam;
   primer_uno=MAPU_primer_uno_de_dato(fd_i->dato_patron);
   dir_ad=(pos*CANTIDAD_DE_BITS_MAP)*(primer_uno>>MAP_CONSTANTE_DE_DESPLAZAMIENTO);
   fd_s->dir_patron|=dir_ad;

   return 0;
}

/* Controla la relaci¢n de tres variables */
int MAP_S_controla_relacion_de_variables_3(
           MAP_S_DATO *v1, MAP_S_DATO *v2, MAP_S_DATO *v3)
{
   int i;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   if(v1->ep->nivel<=v2->ep->nivel){
    if(v1->ep->nivel<=v3->ep->nivel){// caso 1: v1<=v2 y v1<=v3
     ep=v2->ep;
     for(i=v2->ep->nivel;i>v1->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v1->ep) return 1;
     ep=v3->ep;
     for(i=v3->ep->nivel;i>v1->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v1->ep) return 1;
    }
    else{// caso 2: v3<v1<=v2
     ep=v2->ep;
     for(i=v2->ep->nivel;i>v3->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v3->ep) return 1;
     ep=v1->ep;
     for(i=v1->ep->nivel;i>v3->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v3->ep) return 1;
    }
   }
   else{
    if(v2->ep->nivel<=v3->ep->nivel){// caso 2: v2<v1 y v2<=v3
     ep=v1->ep;
     for(i=v1->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v2->ep) return 1;
     ep=v3->ep;
     for(i=v3->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v2->ep) return 1;
    }
    else{// caso 2: v3<v2<v1
     ep=v2->ep;
     for(i=v2->ep->nivel;i>v3->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v3->ep) return 1;
     ep=v1->ep;
     for(i=v1->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
     if(ep!=v2->ep) return 1;
    }
   }

   return 0;
}

/* Controla la relaci¢n de dos variables */
int MAP_S_controla_relacion_de_variables_2(
           MAP_S_DATO *v1, MAP_S_DATO *v2)
{
   int i;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   if(v1->ep->nivel<=v2->ep->nivel){
    ep=v2->ep;
    for(i=v2->ep->nivel;i>v1->ep->nivel;i--) ep=ep->ep_sup;
    if(ep!=v1->ep) return 1;
   }
   else{
    ep=v1->ep;
    for(i=v1->ep->nivel;i>v2->ep->nivel;i--) ep=ep->ep_sup;
    if(ep!=v2->ep) return 1;
   }

   return 0;
}

/* Calcula el formato de dato */
int MAP_S_calcula_formato_de_dato(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_ini,           // formato inicial
           MAP_FORMATO_DE_DATO *fd_des)           // formato destino
{
   unsigned int dir_aux,ind_aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   dir_aux=0;
   ep=a->ep;
   while(ep!=ep_p){
    if(ep->sci==MAP_S_SCI_E){// control por elemento de procesamiento
     ind_aux=ep->i_sel<<ep->desp_tam_elemento_de_procesamiento;
    }
    else{// control por variable
     if(ep->dc_sel==MAP_SEL_DC){// selecciona todo
      // s¢lo de puede seleccionar por variable si el elemento de
      //procesamiento se encuentra configurado con: 'MAP_SEL_DC'
      ind_aux=a->a_i_sel[ep->nivel-1]<<ep->desp_tam_elemento_de_procesamiento;
     }
     else{// if(ep->dc_sel==MAP_NO_SEL_DC){// selecciona uno
      ind_aux=ep->i_sel<<ep->desp_tam_elemento_de_procesamiento;
     }
    }
    dir_aux|=ep->m&ind_aux;
    ep=ep->ep_sup;
   }
   *fd_des=*fd_ini;
   dir_aux<<=MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   fd_des->dir_patron|=dir_aux;

   return 0;
}


//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
/* Para operaciones de tama§o normal */
int MAP_S_busca_ubicacion_de_formato_de_operacion_01(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                     // tipo de operaci¢n izquierda
          MAP_FORMATO_DE_DATO *fd1)              // formato de dato 1
{
   int i_asc,// °ndice ascendente, suma 1
       i_des;// °ndice descendente, resta 1
   int inicial;// posici¢n del dato 1
   int n_msfo;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   n_msfo=ep_principal->n_msfo;
   // primer °ndice
   inicial=fd1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   inicial>>=ep_p->desp_tam_operacion;
   //if((inicial<0)||(inicial>=n_msfo)) return 1;
   // busca el primero
   if((ep_principal->msfo[inicial&(n_msfo-1)].clases_de_op&t_op)==t_op){
    *pos=inicial;
    //printf("%d,",*pos);    
    return 0;
   }
   // b˙squeda radial - reemplazado por busqueda del menor (i_des) -
   //para evitar que se salga de los lÌmites del nivel
   for(i_des=inicial-1;i_des>=0;i_des--){
    if((ep_principal->msfo[i_des&(n_msfo-1)].clases_de_op&t_op)==t_op){
     *pos=i_des;
     //printf("%d,",*pos);    
     return 0;
    }
   }
   
   return 1;
}
//#endif

/* Cambia el algoritmo para buscar la ubicaci¢n del formato de operaci¢n */
#ifndef MAP_S_CONTROL_DE_UFOM
 #define MAP_S_CONTROL_DE_UFOM  MAP_S_ALGORITMO_POR_PRIMER_FD
#endif


/* Cambia el algoritmo para buscar la ubicaci¢n del formato de operaci¢n */
#ifndef MAP_S_CONTROL_DE_UFO3
 #define MAP_S_CONTROL_DE_UFO3  MAP_S_ALGORITMO_POR_FD_MEDIO
#endif
#ifndef MAP_S_CONTROL_DE_UFO2
 #define MAP_S_CONTROL_DE_UFO2  MAP_S_ALGORITMO_POR_PRIMER_FD
#endif

/* Funci¢n que sirve para buscar una ubicaci¢n para realizar las distintas
 operaciones de tama§o normal, para tres */
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
int MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                     // tipo de operaci¢n
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2,              // formato de dato 2
          MAP_FORMATO_DE_DATO *fd3)              // formato de dato 3
{
#if MAP_S_CONTROL_DE_UFO3 == MAP_S_ALGORITMO_POR_PRIMER_FD
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd1)) return 1;
#endif
#if MAP_S_CONTROL_DE_UFO3 == MAP_S_ALGORITMO_POR_FD_MEDIO
   if(fd1->dir_patron>fd2->dir_patron){//fd1>fd2
    if(fd2->dir_patron>fd3->dir_patron){//fd1>fd2>fd3
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd2)) return 1;
    }else{//fd2<=fd3
     if(fd1->dir_patron>fd3->dir_patron){//fd1>fd3>=fd2
      if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd3)) return 1;
     }else{//fd3>=fd1>fd2
      if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd1)) return 1;
     }
    }   
   }else{//fd1<=fd2
    if(fd3->dir_patron>fd2->dir_patron){//fd3>fd2>=fd1
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd2)) return 1;
    }else{//fd2>=fd3>=fd1
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd3)) return 1;
    }   
   }
#endif

   return 0;
}
//#endif

//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
int MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                     // tipo de operaci¢n
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2)              // formato de dato 2
{
#if MAP_S_CONTROL_DE_UFO2 == MAP_S_ALGORITMO_POR_PRIMER_FD
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd1)) return 1;
#endif

   return 0;
}
//#endif

/* Cambia el algoritmo para buscar el tipo de dato */
#ifndef MAP_S_CONTROL_DE_TD
 #define MAP_S_CONTROL_DE_TD  MAP_S_ALGORITMO_POR_ULTIMO_D
#endif

/* Busca el tipo de dato que se utilizar† para realizar la operaci¢n,
 para tres datos */
int MAP_S_busca_tipo_de_dato_3(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
#if MAP_S_CONTROL_DE_TD == MAP_S_ALGORITMO_POR_PRIMER_D
   return a->d->tipo;
#endif
#if MAP_S_CONTROL_DE_TD == MAP_S_ALGORITMO_POR_ULTIMO_D
   return r->d->tipo;
#endif

   return MAP_COMPLEMENTO_A_DOS;// valor por defecto
}

/* Determina si se procesa en punto fijo o punto flotante */
int MAP_S_punto_fijo_o_punto_flotante_3(
           MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return r->rr;
}

int MAP_S_punto_fijo_o_punto_flotante_2(
           MAP_S_DATO *a, MAP_S_DATO *r)
{
   return r->rr;
}

/* Para la comparaci¢n */
int MAP_S_calcula_datos_inversos(unsigned int primer_uno,
                                 MAP_FORMATO_DE_DATO *x1,
                                 MAP_FORMATO_DE_DATO *x2,
                                 MAP_FORMATO_DE_DATO *x3,
                                 MAP_FORMATO_DE_DATO *x4,

                                 MAP_FORMATO_DE_DATO *xi1,
                                 MAP_FORMATO_DE_DATO *xi2,
                                 MAP_FORMATO_DE_DATO *xi3,
                                 MAP_FORMATO_DE_DATO *xi4)
{
   unsigned int dir_ad;// direcci¢n adicional

   dir_ad=CANTIDAD_DE_BITS_MAP*(primer_uno-1);
   *xi1=*x1; xi1->dir_patron|=dir_ad;
   *xi2=*x2; xi2->dir_patron|=dir_ad;
   *xi3=*x3; xi3->dir_patron|=dir_ad;
   *xi4=*x4; xi4->dir_patron|=dir_ad;

   return 0;
}

/*
    Datos guardados:
 xi1  ------  en  ------>  x1
 xi2  ------  en  ------>  x2
 xi3  ------  en  ------>  x3
 xi4  ------  en  ------>  x4

 x1   ------  en  ------>  xi3
 x2   ------  en  ------>  xi4

    Datos perdidos:
 x3
 x4
*/
int MAP_S_carga_datos_inversos(MAP *map,
                               unsigned int spc_dato,
                               unsigned int spc_dir,
                               MAP_FORMATO_DE_DATO *x1,
                               MAP_FORMATO_DE_DATO *x2,
                               MAP_FORMATO_DE_DATO *x3,
                               MAP_FORMATO_DE_DATO *x4,

                               MAP_FORMATO_DE_DATO *xi1,
                               MAP_FORMATO_DE_DATO *xi2,
                               MAP_FORMATO_DE_DATO *xi3,
                               MAP_FORMATO_DE_DATO *xi4)
{
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi3,x3);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi4,x4);

   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,xi3);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x2,xi4);

   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi1,x1);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi2,x2);

   return 0;
}

/*
    Datos guardados:
 x1   ------  en  ------>  xi1
 x2   ------  en  ------>  xi2
 x3   ------  en  ------>  xi3
 x4   ------  en  ------>  xi4

 xi1  ------  en  ------>  x3
 xi2  ------  en  ------>  x4

    Datos perdidos:
 xi3
 xi4
*/
int MAP_S_descarga_datos_inversos(MAP *map,
                                  unsigned int spc_dato,
                                  unsigned int spc_dir,
                                  MAP_FORMATO_DE_DATO *x1,
                                  MAP_FORMATO_DE_DATO *x2,
                                  MAP_FORMATO_DE_DATO *x3,
                                  MAP_FORMATO_DE_DATO *x4,

                                  MAP_FORMATO_DE_DATO *xi1,
                                  MAP_FORMATO_DE_DATO *xi2,
                                  MAP_FORMATO_DE_DATO *xi3,
                                  MAP_FORMATO_DE_DATO *xi4)
{
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x3,xi3);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x4,xi4);

   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi1,x3);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,xi2,x4);

   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,xi1);
   MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x2,xi2);

   return 0;
}



/*************************************************************/
/*************** EXTENSI‡N A COMA FLOTANTE *******************/

int MAP_S_max_tam_3(int tam1, int tam2, int tam3)
{
   if((tam1>=tam2)&&(tam1>=tam3)) return tam1;
   if(tam2>=tam3)                 return tam2;
   else                           return tam3;
}

unsigned int MAP_S_max_u_tam_3(unsigned int tam1, unsigned int tam2, unsigned int tam3)
{
   if((tam1>=tam2)&&(tam1>=tam3)) return tam1;
   if(tam2>=tam3)                 return tam2;
   else                           return tam3;
}

int MAP_S_max_tam_2(int tam1, int tam2)
{
   if(tam1>=tam2)                 return tam1;
   else                           return tam2;
}

unsigned int MAP_S_max_u_tam_2(unsigned int tam1, unsigned int tam2)
{
   if(tam1>=tam2)                 return tam1;
   else                           return tam2;
}

/* escala auxiliares */
int MAP_S_escala_auxiliares_5(int tam, unsigned int dto,
           MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
           MAP_FORMATO_DE_DATO *x3,
           MAP_FORMATO_DE_DATO *x4, MAP_FORMATO_DE_DATO *x5)// auxiliares del exponente
{
   x1->tam=tam; x1->dato_patron=dto;
   x2->tam=tam; x2->dato_patron=dto;
   x3->tam=tam; x3->dato_patron=dto;
   x4->tam=tam; x4->dato_patron=dto;
   x5->tam=tam; x5->dato_patron=dto;

   return 0;
}

/* escala auxiliares */
int MAP_S_escala_auxiliares_4(int tam, unsigned int dto,
           MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
           MAP_FORMATO_DE_DATO *x3,
           MAP_FORMATO_DE_DATO *x4)// auxiliares del exponente
{
   x1->tam=tam; x1->dato_patron=dto;
   x2->tam=tam; x2->dato_patron=dto;
   x3->tam=tam; x3->dato_patron=dto;
   x4->tam=tam; x4->dato_patron=dto;

   return 0;
}

/* escala auxiliares */
int MAP_S_escala_auxiliares_3(int tam, unsigned int dto,
           MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
           MAP_FORMATO_DE_DATO *x3)// auxiliares del exponente
{
   x1->tam=tam; x1->dato_patron=dto;
   x2->tam=tam; x2->dato_patron=dto;
   x3->tam=tam; x3->dato_patron=dto;

   return 0;
}

/* escala auxiliares */
int MAP_S_escala_auxiliares_2(int tam, unsigned int dto,
           MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2)// auxiliares del exponente
{
   x1->tam=tam; x1->dato_patron=dto;
   x2->tam=tam; x2->dato_patron=dto;

   return 0;
}

/* escala auxiliares */
int MAP_S_escala_auxiliares_1(int tam, unsigned int dto,
                              MAP_FORMATO_DE_DATO *x1)// auxiliares del exponente
{
   x1->tam=tam; x1->dato_patron=dto;

   return 0;
}

/* Copia fd_2 en fd_1 y le agrega un valor de direcciÛn */
int MAP_S_copia_formato_y_agrega_dir(unsigned int spc_dir_aux, 
                                     MAP_FORMATO_DE_DATO *fd_1, 
                                     MAP_FORMATO_DE_DATO *fd_2)
{
    *fd_1=*fd_2;
    fd_1->dir_patron|=spc_dir_aux<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;
}


/* Traslada y escala dato*/
int MAP_S_traslada_y_escala(
                MAP *map, unsigned int spc_dato, unsigned int spc_dir, 
                unsigned int spc_dir_ant, unsigned int spc_dir_aux,
                MAP_FORMATO_DE_DATO *fd_salida,
                MAP_FORMATO_DE_DATO *fd_destino,
                MAP_FORMATO_DE_DATO *x,
                MAP_FORMATO_DE_DATO *fd_mov)
{
   MAP_FORMATO_DE_DATO x_aux,x_aux2;

   // borra fd_destino
   MAPL_escribe(map,spc_dato,spc_dir,fd_destino,0);
   if(fd_salida->tam<fd_destino->tam){
    // escala tama§o del auxiliar, para contener a 'fd_destino'
    x_aux=*fd_destino;
    x_aux.dato_patron=fd_salida->dato_patron;
    x_aux.dir_patron|=spc_dir_aux<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;
    x_aux.tam=fd_salida->tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir_ant,fd_salida,&x_aux,fd_mov);
    // expande el bit de signo
    MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,fd_destino,x,x_aux.tam-1);
   }
   else if(fd_salida->tam>fd_destino->tam){//Es poco frecuente o nulo
    // escala tama§o del auxiliar, para contener a 'fd_destino'
    x_aux2=*fd_salida;
    x_aux2.dato_patron=fd_destino->dato_patron;
    x_aux2.tam=fd_destino->tam;
    // 
    x_aux=*fd_destino;
    x_aux.dir_patron|=spc_dir_aux<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir_ant,&x_aux2,&x_aux,fd_mov);
   }
   else{
    // 
    x_aux=*fd_destino;
    x_aux.dir_patron|=spc_dir_aux<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;
    MAPLUSE_mueve(map,spc_dato,spc_dir_ant,fd_salida,&x_aux,fd_mov);
   }

   return 0;
}

/* Escala y traslada dato*/
int MAP_S_escala_y_traslada(
                MAP *map, unsigned int spc_dato, unsigned int spc_dir, 
                unsigned int spc_dir_ant, unsigned int spc_dir_aux,
                MAP_FORMATO_DE_DATO *fd_salida,
                MAP_FORMATO_DE_DATO *fd_destino,
                MAP_FORMATO_DE_DATO *x,
                MAP_FORMATO_DE_DATO *fd_mov)
{
   MAP_FORMATO_DE_DATO x_aux,x_aux2,x_aux3;

   // borra fd_destino
   MAPL_escribe(map,spc_dato,spc_dir,fd_destino,0);
   if(fd_salida->tam<fd_destino->tam){// Poco frecuente
    // escala
    x_aux=*fd_salida;
    x_aux.dato_patron=fd_destino->dato_patron;
    x_aux.tam=fd_destino->tam;
    // expande el bit de signo
    MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,&x_aux,x,fd_salida->tam-1);
    x_aux.dir_patron|=spc_dir_aux<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir_ant,&x_aux,fd_destino,fd_mov);
   }
   else if(fd_salida->tam>fd_destino->tam){
    // escala tama§o del auxiliar, para contener a 'fd_destino'
    x_aux=*fd_salida;
    x_aux.dato_patron=fd_destino->dato_patron;
    x_aux.dir_patron|=spc_dir_aux<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;
    x_aux.tam=fd_destino->tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir_ant,&x_aux,fd_destino,fd_mov);
   }
   else{
    x_aux=*fd_salida;
    x_aux.dir_patron|=spc_dir_aux<<MAP_CONSTANTE_DE_DESPLAZAMIENTO;
    MAPLUSE_mueve(map,spc_dato,spc_dir_ant,&x_aux,fd_destino,fd_mov);
   }

   return 0;
}




/* Cambia de punto flotante a punto fijo
 caa: con auxiliares adicionales
*/
int MAP_S_cambia_de_punto_flotante_a_punto_fijo_caa(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_des,           // formato destino
           int coma,                              // coma del punto fijo
           int ind_x)                             // °ndice del auxiliar adicional
{
   int izq_o_der,// indicador de izquierda o derecha
       pos;// posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_m,fd_e;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,  *x2,  *x3,  *x4,  *x5,  // tama§o normal
                       *u,                           // adicionales
                       *x_desborde;                  // de un bit
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   //int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e;
   int tam_m,tam_e;// tama§o m†ximo de la mantisa y el exponente

   MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_m);
   MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_e);
   
   izq_o_der=MAP_S_FO_DERECHA;
   pos=0;
   if(a->rr&MAP_S_PUNTO_FIJO){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
     ep_p,&pos,MAP_SC_SUMA,&fd_m)) return MAP_S_ERROR_DE_EO;
#endif
   }
   else{
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
        ep_p,&pos,MAP_SC_SUMA,&fd_m)) return MAP_S_ERROR_DE_EO;
#endif
   }
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
    x3=msfo->p_ue.aux_der[2];
    x4=msfo->p_ue.aux_der[3];
    x5=msfo->p_ue.aux_der[4];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
    x3=msfo->p_ue.aux_izq[2];
    x4=msfo->p_ue.aux_izq[3];
    x5=msfo->p_ue.aux_izq[4];
   }
   if(!(a->rr&MAP_S_PUNTO_FIJO)){
    // auxiliares adicionales
    u=msfo->p_au.aux_izq[ind_x];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_e,x1,x4,&(ep_p->fd_mov2));
   x3->tipo=MAP_COMPLEMENTO_A_DOS;
   x3->coma=0;
   MAP_asigna_entero32(map,spc_dato,spc_dir,x3,-coma);
   MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);

   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_m,x1,x4,&(ep_p->fd_mov2));
   MAPOLUSE_convierte_punto_flotante_en_punto_fijo(
              map,spc_dato,spc_dir,x1,x2,x3,x4,x5,fd_e.dato_patron,fd_e.tam);
   // fin de proceso
   if(a->rr&MAP_S_PUNTO_FIJO){
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x1,a->d,x4,&(ep_p->fd_mov2));
    *fd_des=*(a->d);
   }
   else{
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x1,u,x4,&(ep_p->fd_mov2));
    *fd_des=*u;
   }
   fd_des->coma=coma;

   return 0;
}

/* REDONDEO PARA CONVERTIR DE FLOTANTE A FIJO

 Positivo:
    000100111.10001 = 000100111.1 -> 000101000
 Negativo: igual que el positivo

 MÈtodo:
  - Incrementar uno a la coma, antes de la suma
  - Incrementar uno el resultado de la conversiÛn
  - Desplazar un bit a la derecha, para arreglar el incremento de la coma
   
*/
/* Cambia de punto flotante a punto fijo
- psr: para la suma y la resta
- Los auxiliares los guarda a la izquierda
*/
int MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_des,           // formato destino
           int coma,                              // coma del punto fijo
           int ind_x,                             // °ndice del auxiliar
           int *limita)                           // limita la b£squeda a la izquierda
{
   int pos;// posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_m,fd_e;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd,
                       *y,                           // tama§o normal
                       *x1,  *x2,  *x3,  *x4,  *x5,  // tama§o normal
                       *x_desborde;                  // de un bit
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   //int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e;
   int tam_m,tam_e;// tama§o m†ximo de la mantisa y el exponente

   MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_m);
   MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_e);
   
   pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
                   ep_p,&pos,MAP_SC_SUMA,&fd_m)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(msfo->p_ue.i_aux_td<1) return MAP_S_ERROR_SIN_D;
   xtd=msfo->p_ue.aux_td[!ind_x];
   if(msfo->p_ue.i_aux_izq<1) return MAP_S_ERROR_SIN_D;
   y=msfo->p_ue.aux_izq[ind_x];
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   x1=msfo->p_ue.aux_der[1];
   x2=msfo->p_ue.aux_der[2];
   x3=msfo->p_ue.aux_der[3];
   x4=msfo->p_ue.aux_der[4];
   x5=msfo->p_ue.aux_der[0];

   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_e,x1,x4,&(ep_p->fd_mov1));
   x3->tipo=MAP_COMPLEMENTO_A_DOS;
   x3->coma=0;
   MAP_asigna_entero32(map,spc_dato,spc_dir,x3,coma+1);// +1, es para el redondeo
   MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);

   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_m,x1,x4,&(ep_p->fd_mov1));
   MAPOLUSE_convierte_punto_flotante_en_punto_fijo(
              map,spc_dato,spc_dir,x1,x2,x3,x4,x5,fd_e.dato_patron,fd_e.tam);
   MAPLOUET3_incremento(map,spc_dato,spc_dir,x1,x4,7);//redondeo
   MAPLUSE_desplazamiento_a_la_derecha_cmds(map,spc_dato,spc_dir,x1,x4,1);//para restaurar el incremento de la coma, por el redondeo              
   // fin de proceso
   if(a->rr&MAP_S_PUNTO_FIJO){
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x1,a->d,x4,&(ep_p->fd_mov1));
    *fd_des=*(a->d);
   }
   else{
    MAPL_escribe(map,spc_dato,spc_dir,y,0);
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y,xtd);
    *fd_des=*y;
    *limita=1;
   }
   fd_des->coma=coma;
   fd_des->tipo=MAP_COMPLEMENTO_A_DOS;

   return 0;
}


/* Cambia de punto fijo a punto flotante, a la derecha
- psr: para la suma y la resta
- Los auxiliares los guarda a la izquierda
*/
int MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_des_m,         // formato destino mantisa
           MAP_FORMATO_DE_DATO *fd_des_e,         // formato destino exponente
           unsigned int dato_mantisa,             // dato de la mantisa
           unsigned int dato_exponente,           // dato del exponente
           int tam_mant,                          // tama§o de la mantisa
           int tam_exp,                           // tama§o del exponente
           int ind_xm,                            // °ndice del auxiliar 1 mantisa
           int ind_xe)                            // °ndice del auxiliar 1 exponente
{
   int pos;// posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_d;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd,*xtdx,*x1x,*x2x,
                       *y_1,*y_2,*y_3,*y_4,*y_5,
                       *x_ext,// para la suma de dos auxiliares
                       *y1,  *y2,  *y3,  *y4,  *y5,  // tama§o normal
                       *x1,  *x2,  *x3,  *x4,  *x5,  // tama§o normal
                       *x_desborde;                  // de un bit
   MAP_FORMATO_DE_DATO x_aux;
   //int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam_m,tam_e,tam_ant;// tama§o m†ximo de la mantisa y el exponente
   int coma;                              // coma del punto fijo
   int extension;// mejora el rendimiento de la suma
   //int i;
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_d);

   pos=0;
   
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
       ep_p,&pos,MAP_SC_SUMA,&fd_d)) return MAP_S_ERROR_DE_EO;
#endif

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_izq<=ind_xm) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_izq<=ind_xe) return MAP_S_ERROR_SIN_D;
   // tama§o doble
   xtd=msfo->p_ue.aux_td[0];
   // tama§o normal a la derecha
   x1=msfo->p_ue.aux_der[1];
   x2=msfo->p_ue.aux_der[2];
   x3=msfo->p_ue.aux_der[3];
   x4=msfo->p_ue.aux_der[4];
   x5=msfo->p_ue.aux_der[0];
   // tama§o normal a la izquierda
   y1=msfo->p_ue.aux_izq[ind_xm];
   y2=msfo->p_ue.aux_izq[ind_xe];
   //no se usan, es para escalar
   y_1=msfo->p_ue.aux_izq[0];
   y_2=msfo->p_ue.aux_izq[1];
   y_3=msfo->p_ue.aux_izq[2];
   y_4=msfo->p_ue.aux_izq[3];
   y_5=msfo->p_ue.aux_izq[4];
   // extensi¢n
   extension=0;
   if(msfo->p_ui.i_aux_der>=1){
    x_ext=msfo->p_ui.aux_der[0];
    extension=1;
   }
   //para la correccion del cero
   xtdx=msfo->p_ue.aux_td[ind_xe];
   x1x=msfo->p_ue.aux_der[ind_xm];
   x2x=msfo->p_ue.aux_der[ind_xe];

   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   dto_ant=x1->dato_patron;
   tam_ant=x1->tam;
   MAP_S_escala_auxiliares_1(tam_mant,dato_mantisa,y1);// aux de la mantisa
   MAP_S_escala_auxiliares_1(tam_exp,dato_exponente,y2);// aux del exponente

   coma=fd_d.coma;
   fd_d.coma=0;
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_d,x1,x4,&(ep_p->fd_mov1));
   // Transforma tipo de dato
   MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                            fd_d.tipo,MAP_COMPLEMENTO_A_DOS,x1,x2,x3,NULL);
   MAPOLUSE_convierte_punto_fijo_en_punto_flotante(map,spc_dato,spc_dir,
      x1,x2,x3,x4,dato_mantisa,dato_exponente,tam_mant,coma);

   MAP_S_escala_auxiliares_5(tam_mant,dato_mantisa,x1,x2,x3,x4,x5);// aux de la mantisa
   if(extension) MAP_S_escala_auxiliares_1(tam_mant,dato_mantisa,x_ext);

   // Normaliza
   MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x5,x3,x4);

   MAP_S_escala_auxiliares_4(tam_exp,dato_exponente,x2,x3,x4,x5);// aux de la mantisa
   if(extension){
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,x_ext);
    MAP_S_escala_auxiliares_1(tam_exp,dato_exponente,x1);// aux de la mantisa
    // agrupa la normalizaci¢n
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x5,x3,x4,7);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x2,x3,x5,x4,x1);
    MAPOL_copia(map,spc_dato,spc_dir,x5,x2);
   
    MAP_S_escala_auxiliares_1(tam_mant,dato_mantisa,x1);// aux de la mantisa
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x_ext,x1);
   }
   else{
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x5,x3,x4,7);
    MAPOLUE_suma_con_un_auxiliar_c2(map,spc_dato,spc_dir,x2,x3,x5,x4);
    MAPOL_copia(map,spc_dato,spc_dir,x5,x2);
   }
   MAP_S_escala_auxiliares_2(tam_mant,dato_mantisa,x3,x4);// aux del exponente

   // fin de proceso
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x1,a->mantisa,x4,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x2,x3,x4,&(ep_p->fd_mov1));
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x3,a->exponente,x4,&(ep_p->fd_mov1));
    *fd_des_m=*(a->mantisa);
    *fd_des_e=*(a->exponente);
   }
   else{
    MAPL_escribe(map,spc_dato,spc_dir,y1,0);
    MAPL_escribe(map,spc_dato,spc_dir,y2,0);
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y1,xtd);
    MAPLUSE_mueve(map,spc_dato,spc_dir,x2,y2,xtd);
    *fd_des_m=*y1;
    
    //correccion del cero
    MAP_S_escala_auxiliares_5(tam_exp,dato_exponente,x1,x2,x3,x4,x5);
    MAPL_escribe(map,spc_dato,spc_dir,x1x,0);
    MAPLUSE_mueve(map,spc_dato,spc_dir,y2,x1x,xtd);
    MAP_S_escala_auxiliares_1(tam_mant,dato_mantisa,y2);
    //corrige el cero
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y1,y2,x1x,x2x,xtdx);   
    MAP_S_escala_auxiliares_1(tam_exp,dato_exponente,y2);
    MAPL_escribe(map,spc_dato,spc_dir,y2,0);
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1x,y2,xtd);
    
    *fd_des_e=*y2;
   }
   // restaura escalado
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,y_1,y_2,y_3,y_4,y_5);// aux de la mantisa
   if(extension) MAP_S_escala_auxiliares_1(tam_ant,dto_ant,x_ext);

   return 0;
}

/* Cambia de punto fijo a punto flotante, a la izquierda
- pm: para la multiplicaci¢n
- Los auxiliares los guarda a la derecha
*/
int MAP_S_cambia_de_punto_fijo_a_punto_flotante_pm(
           MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de proc principal
           MAP_S_DATO *a,                         // variable
           MAP_FORMATO_DE_DATO *fd_des_m,         // formato destino mantisa
           MAP_FORMATO_DE_DATO *fd_des_e,         // formato destino exponente
           unsigned int dato_mantisa,             // dato de la mantisa
           unsigned int dato_exponente,           // dato del exponente
           int tam_mant,                          // tama§o de la mantisa
           int tam_exp,                           // tama§o del exponente
           int ind_xm,                           // °ndice del auxiliar 1 mantisa
           int ind_xe)                           // °ndice del auxiliar 1 exponente
{
   int pos;// posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_d;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd,
                       *x_ext,// para la suma de dos auxiliares
                       *y1,  *y2,  *y3,  *y4,  *y5,  // tama§o normal
                       *x1,  *x2,  *x3,  *x4,  *x5,  // tama§o normal
                       *x_desborde;                  // de un bit
   MAP_FORMATO_DE_DATO x_aux;
   //int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam_m,tam_e,tam_ant;// tama§o m†ximo de la mantisa y el exponente
   int coma;                              // coma del punto fijo
   int extension;// mejora el rendimiento de la suma

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_d);

   pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
       ep_p,&pos,MAP_SC_SUMA,&fd_d)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_der<=ind_xm) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_der<=ind_xe) return MAP_S_ERROR_SIN_D;
   // tama§o doble
   xtd=msfo->p_ue.aux_td[0];
   // tama§o normal a la izquierda
   x1=msfo->p_ue.aux_izq[1];
   x2=msfo->p_ue.aux_izq[2];
   x3=msfo->p_ue.aux_izq[3];
   x4=msfo->p_ue.aux_izq[4];
   x5=msfo->p_ue.aux_izq[0];
   // tama§o normal a la derecha
   y1=msfo->p_ue.aux_der[ind_xm];
   y2=msfo->p_ue.aux_der[ind_xe];
   // extensi¢n
   extension=0;
   if(msfo->p_ui.i_aux_izq>=1){
    x_ext=msfo->p_ui.aux_izq[0];
    extension=1;
   }

   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   dto_ant=x1->dato_patron;
   tam_ant=x1->tam;
   MAP_S_escala_auxiliares_1(tam_mant,dato_mantisa,y1);// aux de la mantisa
   MAP_S_escala_auxiliares_1(tam_exp,dato_exponente,y2);// aux del exponente

   coma=fd_d.coma;
   fd_d.coma=0;
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_d,x1,x4,&(ep_p->fd_mov1));

   // Transforma tipo de dato
   MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                            fd_d.tipo,MAP_COMPLEMENTO_A_DOS,x1,x2,x3,NULL);
   MAPOLUSE_convierte_punto_fijo_en_punto_flotante(map,spc_dato,spc_dir,
      x1,x2,x3,x4,dato_mantisa,dato_exponente,tam_mant,coma);

   MAP_S_escala_auxiliares_5(tam_mant,dato_mantisa,x1,x2,x3,x4,x5);// aux de la mantisa
   if(extension) MAP_S_escala_auxiliares_1(tam_mant,dato_mantisa,x_ext);

   // Normaliza
   MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x5,x3,x4);

   MAP_S_escala_auxiliares_4(tam_exp,dato_exponente,x2,x3,x4,x5);// aux de la mantisa
   if(extension){
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,x_ext);
    MAP_S_escala_auxiliares_1(tam_exp,dato_exponente,x1);// aux de la mantisa
    // agrupa la normalizaci¢n
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x5,x3,x4,7);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x2,x3,x5,x4,x1);
    MAPOL_copia(map,spc_dato,spc_dir,x5,x2);
   
    MAP_S_escala_auxiliares_1(tam_mant,dato_mantisa,x1);// aux de la mantisa
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x_ext,x1);
   }
   else{
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x5,x3,x4,7);
    MAPOLUE_suma_con_un_auxiliar_c2(map,spc_dato,spc_dir,x2,x3,x5,x4);
    MAPOL_copia(map,spc_dato,spc_dir,x5,x2);
   }
   MAP_S_escala_auxiliares_2(tam_mant,dato_mantisa,x3,x4);// aux del exponente

   // fin de proceso
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x1,a->mantisa,x4,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x2,x3,x4,&(ep_p->fd_mov1));
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x3,a->exponente,x4,&(ep_p->fd_mov1));
    *fd_des_m=*(a->mantisa);
    *fd_des_e=*(a->exponente);
   }
   else{
    MAPL_escribe(map,spc_dato,spc_dir,y1,0);
    MAPL_escribe(map,spc_dato,spc_dir,y2,0);
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y1,xtd);
    MAPLUSE_mueve(map,spc_dato,spc_dir,x2,y2,xtd);
    *fd_des_m=*y1;
    *fd_des_e=*y2;
   }
   // restaura escalado
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
   MAP_S_escala_auxiliares_2(tam_ant,dto_ant,y1,y2);// aux de la mantisa
   if(extension) MAP_S_escala_auxiliares_1(tam_ant,dto_ant,x_ext);

   return 0;
}

   

#ifndef MAP_S_SR_SUMA_Y_RESTA// suma y resta definida sin SR
/*
  PASOS EN LA SUMA Y LA RESTA:
  ---------------------------
 - Trasladar la mantisa y el exponente.
 - Comparar los exponentes.
 - Ordenar las mantisas y los exponentes, como resultado de la
  comparaci¢n. El mayor arriba.
 - Restar exponentes.
 - Ordenar la coma de la mantisa de abajo.
 - Sumar o restar mantisas. 
 - Normalizar resultado a la derecha, para prevenir desbordamiento.
 - Normalizar resultado.
 - Agrupar las normalizaciones, por medio del decremento del
  exponente, resultado de la normalizaci¢n, para las mantisas
  que fueron normalizadas a la derecha. Si hay normalizaci¢n a la
  derecha, el resultado de la otra normalizaci¢n es cero.
 - Restar el exponente resultado de la normalizaci¢n, al exponente
  principal.
 - Trasladar el resultado.
*/

int MAP_S_suma_o_resta_flotante(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r,
                                int seleccion_de_proceso)
{
   // Psici¢n y tama§o de operaciones
   int pos;// posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd1,*xtd2,*xtd3,*xtd4,*xtd5,// auxiliares de tama§o doble
                       *x1,  *x2,  *x3,  *x4,  *x5,  // tama§o normal
                       *y1,  *y2,  *y3,  *y4,  *y5,
                       *x_desborde;                  // de un bit
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4,_xi5,*xi1,*xi2,*xi3,*xi4,*xi5;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam_m,tam_e,tam_ant,i;// tama§o m†ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   xi1=&_xi1; xi2=&_xi2; xi3=&_xi3; xi4=&_xi4; xi5=&_xi5;

   MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
   if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
   } else{// Punto fijo
    MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
         fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,1,2);
   }
   if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
   } else{// Punto fijo
    MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,b,&fd_bm,&fd_be,
         fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,3,4);
   }

   pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
       ep_p,&pos,MAP_SC_SUMA,&fd_am,&fd_bm,&fd_rm)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
   // tama§o doble
   xtd1=msfo->p_ue.aux_td[1];
   xtd2=msfo->p_ue.aux_td[2];
   xtd3=msfo->p_ue.aux_td[3];
   xtd4=msfo->p_ue.aux_td[4];
   xtd5=msfo->p_ue.aux_td[0];
   // tama§o normal a la derecha
   x1=msfo->p_ue.aux_der[1];
   x2=msfo->p_ue.aux_der[2];
   x3=msfo->p_ue.aux_der[3];
   x4=msfo->p_ue.aux_der[4];
   x5=msfo->p_ue.aux_der[0];
   // tama§o normal a la izquierda
   y1=msfo->p_ue.aux_izq[1];
   y2=msfo->p_ue.aux_izq[2];
   y3=msfo->p_ue.aux_izq[3];
   y4=msfo->p_ue.aux_izq[4];
   y5=msfo->p_ue.aux_izq[0];

   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   // desbordamiento
   if(msfo->clases_de_op&MAP_SC_EDES_){
//    if(r->desborde!=NULL){
//     if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//     else x_desborde=msfo->p_ue.aux_tv[0];
//     // inicializa la detecci¢n de desbordamiento
//     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//    } else x_desborde=NULL;
    x_desborde=NULL;
   }
   else{
//    if(r->desborde!=NULL){
//     MAP_S_calcula_formato_de_dato(ep_p,r,
//                         //////////// desborde, es error en coma flotante
//                          r->f_error,
//                         ////////////////////////////////////////////////
//                          &fd_desborde);
//     x_desborde=&fd_desborde;
//    } else x_desborde=NULL;
    x_desborde=NULL;
   }

   // obtiene el m†ximo tama§o de la mantisa y el exponente
   tam_m=MAP_S_max_tam_3(fd_am.tam,fd_bm.tam,fd_rm.tam);
   tam_e=MAP_S_max_tam_3(fd_ae.tam,fd_be.tam,fd_re.tam);
   // obtiene el m†ximo dto de la mantisa y el exponente
   dto_m=MAP_S_max_u_tam_3(fd_am.dato_patron,fd_bm.dato_patron,fd_rm.dato_patron);
   dto_e=MAP_S_max_u_tam_3(fd_ae.dato_patron,fd_be.dato_patron,fd_re.dato_patron);

   dto_ant=x1->dato_patron;
   tam_ant=x1->tam;
   // escala auxiliares
   MAP_S_escala_auxiliares_5(tam_m,dto_m,y1,y2,y3,y4,y5);// aux de la mantisa
   MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente

   if(fd_am.dir_patron==y1->dir_patron){// la mantisa de a ya esta copiada en y1
    if(fd_am.dato_patron!=y1->dato_patron){
     MAPOL_copia(map,spc_dato,spc_dir,y1,y5);
     MAPL_escribe(map,spc_dato,spc_dir,y1,0);
     x_aux=*y1;
     x_aux2=*y5;
     MAP_S_escala_auxiliares_2(fd_am.tam,fd_am.dato_patron,&x_aux,&x_aux2);// aux del exponente
     MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y1,y5,fd_am.tam-1);
    }
   }
   else{
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,y1,y5,&(ep_p->fd_mov1));
   }
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x1,x5,&(ep_p->fd_mov1));
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,y2,y5,&(ep_p->fd_mov1));
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x2,x5,&(ep_p->fd_mov1));

   //corrige el cero, escribiendo el mÌnimo valor en el exponente
   //corrige el cero de a
   MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y1,y5,x1,x5,xtd5);
   //corrige el cero de b
   MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y2,y5,x2,x5,xtd5);

   if(seleccion_de_proceso==MAP_S_SELECCIONA_RESTA_FLOTANTE){
   //---------------- RESTA DE MANTISAS ---------------
   MAPOLUE_complemento_c2(map,spc_dato,spc_dir,y2,y3,y4,7);
   MAPOL_copia(map,spc_dato,spc_dir,y3,y2);
   }

   // guarda b en x4
   MAPOL_copia(map,spc_dato,spc_dir,xtd2,xtd4);
   // .............. Ubicaci¢n de operandos ...................
   // --------------   a:...... x1     -----------
   // --------------   b:...... x2     -----------
   // comparaci¢n
   // Calcula datos inversos, a partir de datos con orden especial
   MAP_S_calcula_datos_inversos(
                    ep_principal->primer_uno,x1,x2,x3,x5,xi1,xi2,xi3,xi5);
   MAP_S_carga_datos_inversos(
                    map,spc_dato,spc_dir,x1,x2,x3,x5,xi1,xi2,xi3,xi5);
   // .............. Ubicaci¢n de operandos ...................
   // --------------   a:...... xi3     -----------
   // --------------   b:...... xi5     -----------
   // Mayor
   MAPOLUI_mayor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi5,xi1,xi2);
   // guarda a en xtd3
   MAPOL_copia(map,spc_dato,spc_dir,xi3,xi1);
   MAPOL_copia(map,spc_dato,spc_dir,y1,y3);
   // Regresa al orden anterior
   MAP_S_descarga_datos_inversos(
                    map,spc_dato,spc_dir,x1,x2,x3,x5,xi1,xi2,xi3,xi5);
   // .............. Ubicaci¢n de operandos ...................
   // --------------   a:...... xtd3     -----------
   // --------------   b:...... xtd4     -----------
   // el primer bit de x5 contiene el resultado:
   // 0 ... mayor o igual, 1: menor

   // ordena la mantisa y el exponente, el mayor arriba
   MAPOLUE_ordena_flotante(map,spc_dato,spc_dir,xtd3,xtd4,xtd2,xtd1,xtd5);
   // .............. Ubicaci¢n de operandos ...................
   // --------------   mayor:...... x1, y1    -----------
   // --------------   menor:...... x2  y2   -----------

   // resta exponentes
   // el resultado queda en x2, y se lo toma como entero positivo, a pesar
   //de tener el sigmo negativo. Al estar ordendados, no generan error.
   MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
   MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);

   // traslada x2, para ordenar la coma
   x_aux=*y3;
   x_aux.dato_patron=x2->dato_patron;
   x_aux.tam=x2->tam;
   MAPL_escribe(map,spc_dato,spc_dir,&x_aux,0);
   MAPLUSE_mueve(map,spc_dato,spc_dir,x2,&x_aux,xtd5);
   // ordena la coma de y2
   MAPLUSE_flot_ordena_la_coma(map,spc_dato,spc_dir,y2,&x_aux,y4);

   //---------------- SUMA DE MANTISAS ----------------
   MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,y1,y2,y3,y4,y5);
   
   MAPLUSE_normaliza_a_la_derecha_2bs(map,spc_dato,spc_dir,y3,y5);
   MAPL_escribe(map,spc_dato,spc_dir,y4,0);
   // normaliza
   x_aux=*y4;
   x_aux.dato_patron=x2->dato_patron;
   x_aux.tam=x2->tam;
   MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,y3,y4,y1,y2);

   // agrupa normalizaciones
   MAPLO_or(map,spc_dato,spc_dir,y4,y5,y1);// copia los unos de y5 en y4, sin borrar
   MAPOL_copia(map,spc_dato,spc_dir,y1,y4);
   // traslada la parte de y4 que contiene al exponente, para restar
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,x2,xtd5);
   // resta exponentes
   // el resultado queda en x3.
   // no se genera error en el complemento.
   MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x4,x5,7);
   MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x4,x3,x2,x5);

   // erroes y redondeo
   // detecci¢n de desbordamiento en la suma
   MAPOLUE_flot_detecta_error_en_la_suma(map,spc_dato,spc_dir,x1,x4,x3,x2);
   // redondeo al cero, al mas infinito y al menos infinito
   MAPLUE_flot_redondeo(map,spc_dato,spc_dir,y3,x3,x2,xtd4,3);
   // detecci¢n y correcci¢n del cero de la mantisa
   //MAPLUE_flot_correccion_del_cero(map,spc_dato,spc_dir,y3,x3);
   // traslada resultado
   //MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,y3,&fd_rm,y4,&(ep_p->fd_mov1));
   //MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x3,&fd_re,x4,&(ep_p->fd_mov1));

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir3,&fd_rm,0);// borra resultado
   MAPL_escribe(map,spc_dato,spc_dir3,&fd_re,0);// borra resultado
   if(tam_m==fd_rm.tam){
    MAP_S_copia_formato_y_agrega_dir(spc_dir2,&x_aux,y3);    
    MAPLUSE_mueve(map,spc_dato,spc_dir3,&x_aux,&fd_rm,&(ep_p->fd_mov1));
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x3,&fd_re,x4,&(ep_p->fd_mov1));
   } else{// (tam_m>fd_rm.tam)
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x3,y2,y1,xtd5);

    MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,y3,y2,y1,y4,
             fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam);
    y3->tam=fd_rm.tam; y3->dato_patron=fd_rm.dato_patron;
    MAP_S_copia_formato_y_agrega_dir(spc_dir2,&x_aux,y3);    
    MAPLUSE_mueve(map,spc_dato,spc_dir3,&x_aux,&fd_rm,&(ep_p->fd_mov1));
    MAP_S_escala_auxiliares_2(tam_e,dto_e,y2,y3);// aux del exponente
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,y2,&fd_re,y4,&(ep_p->fd_mov1));
   }
   // restaura escalado
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,y1,y2,y3,y4,y5);// aux de la mantisa

   return 0;
}


/*************** EXTENSI‡N A COMA FLOTANTE *******************/
/*************************************************************/





/********************* ARITMêTICA ***********************/

/* Suma_n a y b, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int MAP_S_suma_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                 MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,   // limita a la izquierda
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x5,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_r.coma,3,&limita);
    }
    if(b->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,b,&fd_b,fd_r.coma,4,&limita);
    }

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
    if(limita){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
         ep_p,&pos,MAP_SC_SUMA,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
    }
    else{   
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
         ep_p,&pos,MAP_SC_SUMA,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
    }
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[4];
     x4=msfo->p_ue.aux_der[0];
     x5=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[4];
     x4=msfo->p_ue.aux_izq[0];
     x5=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(r->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(r->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }   else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma, con relaci¢n al resultado
     x1->coma=fd_a.coma;
    if(fd_a.coma!=fd_r.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_r.coma);
    }
     x2->coma=fd_b.coma;
    if(fd_b.coma!=fd_r.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_r.coma);
    }

    // Transforma tipo de dato
    tipo_de_dato=MAP_S_busca_tipo_de_dato_3(a,b,r);

    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_a.tipo,tipo_de_dato,x1,x3,x4,x_desborde);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);
                                  
    // Suma
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     //x3->tipo=MAP_COMPLEMENTO_A_UNO;
     MAPOLUE_suma_con_dos_auxiliares_c1(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     //x3->tipo=MAP_COMPLEMENTO_A_DOS;
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Detecci¢n de errores
    if(x_desborde!=NULL){
     MAPOLUE_detecta_error_en_la_suma(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAP_S_crea_sub_formato_de_dato(x4,&x_aux,0,1,tam-1);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
//     if(a->desborde!=NULL){
//      if(a->desborde!=r->desborde)
//       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,a->desborde,r->desborde,0);
//     }
//     if(b->desborde!=NULL){
//      if(b->desborde!=r->desborde)
//       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,b->desborde,r->desborde,0);
//     }
    }
    // Transformaci¢n del resultado
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  tipo_de_dato,fd_r.tipo,x3,x1,x2,x_desborde);
    // Traslaci¢n del resultado
    // borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);
    if(fd_r.tam<tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*x3;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x4,fd_r.tam-1);
      //x1->tipo=MAP_COMPLEMENTO_A_DOS;
      //x3->tipo=MAP_COMPLEMENTO_A_DOS;
      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x3,x4);
      MAP_S_crea_sub_formato_de_dato(x4,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_suma_o_resta_flotante(n_ep,a,b,r,MAP_S_SELECCIONA_SUMA_FLOTANTE);
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Suma a y b, el resultado lo escribe en r

 PUNTO FIJO:
 ----------

    CARACTER÷STICAS DE "a, b y r":
    
 - Pueden pertenecer a cualquier parte del arreglo multidimensional
 - Pueden pertenecer a distintas partes del arreglo multidimensional
 - Pueden tener cualquier tama§o
 - Pueden tener tama§os distintos
 - Pueden tener posiciones de coma distintas

    CARACTER÷STICAS DE LA SUMA:

 - Calcula el desbordamiento
 - No calcula el posible desbordamiento producido al unificar las comas
*/
int MAP_S_suma(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_suma_n(a->ep,a,b,r);
}

/* Resta a y b, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int MAP_S_resta_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,   // limita a la izquierda
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x5,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_r.coma,3,&limita);
    }
    if(b->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,b,&fd_b,fd_r.coma,4,&limita);
    }

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
    if(limita){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
         ep_p,&pos,MAP_SC_SUMA,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
    }
    else{
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
         ep_p,&pos,MAP_SC_SUMA,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
    }
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[4];
     x4=msfo->p_ue.aux_der[0];
     x5=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[4];
     x4=msfo->p_ue.aux_izq[0];
     x5=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(r->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(r->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma, con relaci¢n al resultado
    if(fd_a.coma!=fd_r.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_r.coma);
    }
    if(fd_b.coma!=fd_r.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_r.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=MAP_S_busca_tipo_de_dato_3(a,b,r);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_a.tipo,tipo_de_dato,x1,x3,x4,x_desborde);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);
    // Resta
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     //x3->tipo=MAP_COMPLEMENTO_A_UNO;
     MAPOL_complemento_c1(map,spc_dato,spc_dir,x2,x3);
     MAPOL_copia(map,spc_dato,spc_dir,x3,x2);
     MAPOLUE_suma_con_dos_auxiliares_c1(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     //x3->tipo=MAP_COMPLEMENTO_A_DOS;
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOL_copia(map,spc_dato,spc_dir,x3,x2);
     if(x_desborde!=NULL){
      MAPOLUE_detecta_error_en_complemento_c2(map,spc_dato,spc_dir,x2,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux,0,1,tam-1);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
     }
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Detecci¢n de errores
    if(x_desborde!=NULL){
     MAPOLUE_detecta_error_en_la_suma(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAP_S_crea_sub_formato_de_dato(x4,&x_aux,0,1,tam-1);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
//     if(a->desborde!=NULL){
//      if(a->desborde!=r->desborde)
//       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,a->desborde,r->desborde,0);
//     }
//     if(b->desborde!=NULL){
//      if(b->desborde!=r->desborde)
//       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,b->desborde,r->desborde,0);
//     }
    }
    // Transformaci¢n del resultado
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  tipo_de_dato,fd_r.tipo,x3,x1,x2,x_desborde);
    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
    if(fd_r.tam<tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*x3;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x4,fd_r.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x3,x4);
      MAP_S_crea_sub_formato_de_dato(x4,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_suma_o_resta_flotante(n_ep,a,b,r,MAP_S_SELECCIONA_RESTA_FLOTANTE);
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Resta a y b, el resultado lo escribe en r
*/
int MAP_S_resta(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_resta_n(a->ep,a,b,r);
}
#endif


#ifndef MAP_S_SR_MULTIPLICACION// multiplicacion definida sin SR

/*
  PASOS EN LA MULTIPLICACI‡N:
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
                                celda
    8   7   6   5   4   3   2   1
  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
  ≥  b≥ x1≥  b≥ x1≥  a≥ x1≥  a≥ x1≥ 1 bit
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x3≥   ≥ x3≥   ≥ x3≥   ≥ x3≥ 3
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x4≥   ≥ x4≥   ≥   ≥   ≥   ≥ 4
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x5≥   ≥ x5≥   ≥   ≥   ≥   ≥ 5
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x6≥   ≥ x6≥   ≥   ≥   ≥   ≥ 6
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
  b: multiplicando
  a: multiplicador
  s: producto
  x1,x2,x3,x4,x5,x6: auxiliares
*/

/* Multiplica a y b, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int MAP_S_multiplicacion_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                           MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int pos;      // posici¢n del formato de operaci¢n
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *_a,*_b,*s,*x1,*x2,*x3,*x4,*x5,*x6,*x_desborde;//,*xad;
   MAP_FORMATO_DE_DATO *x1der,*sder,*x3der,*x4der,*x1izq,*x3izq,*ab;
   MAP_FORMATO_DE_DATO y1,y2,y3,y4,y5;
   MAP_FORMATO_DE_DATO x_aux,x_aux2,x_mant,x_exp;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_e;
   int tam,tam_e,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    //limita=0;// no se usa
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_r.coma,3,&limita);
    }
    if(b->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,b,&fd_b,fd_r.coma,4,&limita);
    }
    
    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          ep_p,&pos,MAP_SC_MULT_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    // carga auxiliares
    // tama§o doble
    if(msfo->p_ue.i_aux_td<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // contiene a 'a' y a 'b'
    if(msfo->p_ui.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    ab=msfo->p_ui.aux_td[0];
    // tama§o normal derecha
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    sder=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    // tama§o normal izquierda
    if(msfo->p_ue.i_aux_izq<6) return MAP_S_ERROR_SIN_D;
    x1izq=msfo->p_ue.aux_izq[0];
    x3izq=msfo->p_ue.aux_izq[2];
    x4=msfo->p_ue.aux_izq[3];
    x5=msfo->p_ue.aux_izq[4];
    x6=msfo->p_ue.aux_izq[5];
    // a y b
    if(msfo->p_ui.i_aux_der<1) return MAP_S_ERROR_SIN_D;
    _a=msfo->p_ui.aux_der[0];
    if(msfo->p_ui.i_aux_izq<1) return MAP_S_ERROR_SIN_D;
    _b=msfo->p_ui.aux_izq[0];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(r->desborde!=NULL){
//      if(msfo->p_ue.i_aux_tv<1) return MAP_S_ERROR_SIN_D;
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(r->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1, de izquierda y derecha
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener 'a'
     x_aux=*x1der;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1der,x3der,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1der,&(ep_p->fd_mov2));
    }
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener 'b'
     x_aux=*x1izq;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1izq,x3izq,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x1izq,&(ep_p->fd_mov2));
    }
    // Transforma tipo de dato
    tipo_de_dato=MAP_S_busca_tipo_de_dato_3(a,b,r);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_a.tipo,tipo_de_dato,x1der,sder,x3der,x_desborde);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_b.tipo,tipo_de_dato,x1izq,x4,x3izq,x_desborde);
    // copia x1 en ab
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,ab);

    // Multiplica
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUES_multiplicacion_c1(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5,x6);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUES_multiplicacion_c2(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5,x6);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Transforma el resultado
    s->tipo=tipo_de_dato;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_r.tipo,tipo_de_dato,s,x1,x3,x_desborde);
    // Ordena la coma del resultado
    s->coma=fd_a.coma+fd_b.coma;// posici¢n inicial de la coma
    if(s->coma!=fd_r.coma){
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,s,x3,fd_r.coma);
     s->coma=fd_r.coma;
    }
    // Traslaci¢n del resultado
    // borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);
    if(fd_r.tam<s->tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*s;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,fd_r.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,s,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,s,&fd_r,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    } else{// Punto fijo
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,4,2);// 0: se descarta 3,0 /2
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    } else{// Punto fijo
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,b,&fd_bm,&fd_be,
          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,4,2);// 2: se descarta
    }

    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          ep_p,&pos,MAP_SC_MULT_,&fd_am,&fd_bm,&fd_rm)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    // carga auxiliares
    // tama§o doble
    if(msfo->p_ue.i_aux_td<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // contiene a 'a' y a 'b'
    if(msfo->p_ui.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    ab=msfo->p_ui.aux_td[0];
    // tama§o normal derecha
    if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    sder=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    x4der=msfo->p_ue.aux_der[3];
    // tama§o normal izquierda
    if(msfo->p_ue.i_aux_izq<6) return MAP_S_ERROR_SIN_D;
    x1izq=msfo->p_ue.aux_izq[0];
    x3izq=msfo->p_ue.aux_izq[2];
    x4=msfo->p_ue.aux_izq[3];
    x5=msfo->p_ue.aux_izq[4];
    x6=msfo->p_ue.aux_izq[5];
    // a y b
    if(msfo->p_ui.i_aux_der<1) return MAP_S_ERROR_SIN_D;
    _a=msfo->p_ui.aux_der[0];
    if(msfo->p_ui.i_aux_izq<1) return MAP_S_ERROR_SIN_D;
    _b=msfo->p_ui.aux_izq[0];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(r->f_error!=NULL){
//      if(msfo->p_ue.i_aux_tv<1) return MAP_S_ERROR_SIN_D;
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->f_error,&fd_desborde);
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(r->f_error!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->f_error,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // Traslada exponente
    if(a->rr&MAP_S_PUNTO_FIJO){
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x4der,x1der,&(ep_p->fd_mov1));
     fd_ae=*x4der;     
     fd_ae.dato_patron=fd_re.dato_patron;
     fd_ae.tam=fd_re.tam;
    }
    if(b->rr&MAP_S_PUNTO_FIJO){
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x4der,x1der,&(ep_p->fd_mov1));     
     fd_be=*x4der;     
     fd_be.dato_patron=fd_re.dato_patron;
     fd_be.tam=fd_re.tam;
    }
    // borra x1, de izquierda y derecha
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_am.tam<tam){
     // escala tama§o del auxiliar, para contener 'a'
     x_aux=*x1der;
     x_aux.dato_patron=fd_am.dato_patron;
     x_aux.tam=fd_am.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_am,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1der,x3der,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_am,x1der,&(ep_p->fd_mov2));
    }
    if(fd_bm.tam<tam){
     // escala tama§o del auxiliar, para contener 'b'
     x_aux=*x1izq;
     x_aux.dato_patron=fd_bm.dato_patron;
     x_aux.tam=fd_bm.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_bm,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1izq,x3izq,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_bm,x1izq,&(ep_p->fd_mov2));
    }

    // copia x1 en ab
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,ab);
    // Multiplica
    MAPOLUES_multiplicacion_c2(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5,x6);
    x_aux=*x4;
    x_aux.dato_patron=s->dato_patron;
    x_aux.tam=s->tam;
    x_aux.dir_patron&=~s->dato_patron;
    // copia x_aux en x2
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,&x_aux,x2);

    MAPL_escribe(map,spc_dato,spc_dir,x3,0);
    MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,s,x3,x1,&x_aux,
             fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam);
    // recupera x_aux de x2
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x2,&x_aux);
    x_mant=*s;
    x_exp=*x3;
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_mant);
    MAP_S_escala_auxiliares_1(fd_re.tam,fd_re.dato_patron,&x_exp);

    // ---------------SUMA DE EXPONENTES---------------------------

    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
//     MAP_S_cambia_de_punto_fijo_a_punto_flotante_pm(ep_p,a,&fd_am,&fd_ae,
//          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,0,4);// 0: se descarta  //0,3
    }
    if(b->rr&rr){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto flotante
//     MAP_S_cambia_de_punto_fijo_a_punto_flotante_pm(ep_p,b,&fd_bm,&fd_be,
//          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,0,4);// 0: se descarta
    }

    // obtiene el m†ximo tama§o del exponente
    tam_e=MAP_S_max_tam_3(fd_ae.tam,fd_be.tam,fd_re.tam);
    // obtiene el m†ximo dto del exponente
    dto_e=MAP_S_max_u_tam_3(fd_ae.dato_patron,fd_be.dato_patron,fd_re.dato_patron);

    y1=*x1izq; y2=*x3izq; y3=*x4; y4=*x5; y5=*x6;
    MAP_S_escala_auxiliares_5(tam_e,dto_e,&y1,&y2,&y3,&y4,&y5);// aux del exponente

    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,&y2,&y5,&(ep_p->fd_mov1));
    MAPOL_copia(map,spc_dato,spc_dir,&y2,&y3);
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,&y2,&y5,&(ep_p->fd_mov1));
    MAPOL_copia(map,spc_dato,spc_dir,&y3,&y1);

    // Suma exponentes
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y1,&y2,&y3,&y4,&y5);
    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&y4,&y5,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&y4,&y5,x1);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y3,&y4,&y2,&y1,&y5);

    // copia x_aux en x2
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,&x_aux,x2);
    x_aux2=*x1;
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_aux2);
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_aux);
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_exp);
    //normaliza
    MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,&x_mant,&x_exp,&x_aux2,&x_aux);
    MAP_S_escala_auxiliares_1(fd_re.tam,fd_re.dato_patron,&x_exp);
    // recupera x_aux de x2
    MAP_S_escala_auxiliares_1(s->tam,s->dato_patron,&x_aux);
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x2,&x_aux);

    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&y3,&y5,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&y3,&y5,x1);
    // no se genera error en el complemento.
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,&y3,&y4,&y5,7);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y2,&y4,&y3,&y1,&y5);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_rm,0);// borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_re,0);// borra resultado
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_mant,&fd_rm,&(ep_p->fd_mov1));
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&y3,&fd_re,&y4,&(ep_p->fd_mov1));

    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Multiplica a y b, el resultado lo escribe en r
*/
int MAP_S_multiplicacion(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_multiplicacion_n(a->ep,a,b,r);
}
#endif

#ifndef MAP_S_SR_DIVISION// division definida sin SR
/*
  PASOS EN LA DIVISI‡N:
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
                                celda
    8   7   6   5   4   3   2   1
  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
  ≥  b≥ x1≥  b≥ x1≥  a≥ x1≥  a≥ x1≥ 1 bit
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x3≥   ≥ x3≥   ≥ x3≥   ≥ x3≥ 3
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x4≥   ≥ x4≥   ≥ x4≥   ≥ x4≥ 4
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥ x5≥   ≥ x5≥   ≥ x5≥   ≥ x5≥ 5
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 6
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
  b: divisor
  a: dividendo
  s: cociente
  x1,x2,x3,x4,x5: auxiliares
*/

/* Divide a y b, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int MAP_S_division_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int pos;      // posici¢n del formato de operaci¢n
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *_a,*_b,*s,*x1,*x2,*x3,*x4,*x5,*x_desborde;
   MAP_FORMATO_DE_DATO *x1der,*sder,*x3der,*x1izq,*sizq,*x3izq,*ab,
                       *x4izq,*x5izq;
   MAP_FORMATO_DE_DATO x_aux,x_aux2,x_mant,x_exp;
   MAP_FORMATO_DE_DATO y1,y2,y3,y4,y5;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_e;
   int tam,tam_e,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(a,b,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_r.coma,3,&limita);
    }
    if(b->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,b,&fd_b,fd_r.coma,4,&limita);
    }
    
    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          ep_p,&pos,MAP_SC_DIVI_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    // carga auxiliares
    // tama§o doble
    if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    x4=msfo->p_ue.aux_td[3];
    x5=msfo->p_ue.aux_td[4];
    // x2
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // contiene a 'a' y a 'b'
    if(msfo->p_ui.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    ab=msfo->p_ui.aux_td[0];
    // a y b
    if(msfo->p_ui.i_aux_der<1) return MAP_S_ERROR_SIN_D;
    _a=msfo->p_ui.aux_der[0];
    if(msfo->p_ui.i_aux_izq<1) return MAP_S_ERROR_SIN_D;
    _b=msfo->p_ui.aux_izq[0];
    // tama§o normal derecha
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    sder=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    // tama§o normal izquierda
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1izq=msfo->p_ue.aux_izq[0];
    sizq=msfo->p_ue.aux_izq[1];
    x3izq=msfo->p_ue.aux_izq[2];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(r->desborde!=NULL){
//      if(msfo->p_ue.i_aux_tv<1) return MAP_S_ERROR_SIN_D;
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(r->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1, de izquierda y derecha
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener 'a'
     x_aux=*x1der;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1der,x3der,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1der,&(ep_p->fd_mov2));
    }
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener 'b'
     x_aux=*x1izq;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1izq,x3izq,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x1izq,&(ep_p->fd_mov2));
    }
    // Transforma tipo de dato
    tipo_de_dato=MAP_S_busca_tipo_de_dato_3(a,b,r);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_a.tipo,tipo_de_dato,x1der,sder,x3der,x_desborde);
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_b.tipo,tipo_de_dato,x1izq,sizq,x3izq,x_desborde);
    // copia x1 en ab
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,ab);

    // Divide
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     //x3->tipo=MAP_COMPLEMENTO_A_UNO;
     MAPOLUES_division_c1(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     //x3->tipo=MAP_COMPLEMENTO_A_DOS;
     MAPOLUES_division_c2(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Transforma el resultado
    s->tipo=tipo_de_dato;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                         fd_r.tipo,tipo_de_dato,s,x1,x3,x_desborde);
    // Ordena la coma del resultado
    s->coma=fd_a.coma+(tam-fd_b.coma);// posici¢n inicial de la coma
    if(s->coma!=fd_r.coma){
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,s,x3,fd_r.coma);
     s->coma=fd_r.coma;
    }
    // Traslaci¢n del resultado
    // borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);
    if(fd_r.tam<s->tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*s;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,fd_r.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,s,x4);
      MAP_S_crea_sub_formato_de_dato(x4,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,s,&fd_r,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    } else{// Punto fijo
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,3,0);// 0: se descarta
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    } else{// Punto fijo
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,b,&fd_bm,&fd_be,
          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,4,2);// 2: se descarta
    }

    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          ep_p,&pos,MAP_SC_MULT_,&fd_am,&fd_bm,&fd_rm)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    // carga auxiliares
    // tama§o doble
    if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    x4=msfo->p_ue.aux_td[3];
    x5=msfo->p_ue.aux_td[4];
    // x2
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // contiene a 'a' y a 'b'
    if(msfo->p_ui.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    ab=msfo->p_ui.aux_td[0];
    // a y b
    if(msfo->p_ui.i_aux_der<1) return MAP_S_ERROR_SIN_D;
    _a=msfo->p_ui.aux_der[0];
    if(msfo->p_ui.i_aux_izq<1) return MAP_S_ERROR_SIN_D;
    _b=msfo->p_ui.aux_izq[0];
    // tama§o normal derecha
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    sder=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    // tama§o normal izquierda
    if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
    x1izq=msfo->p_ue.aux_izq[0];
    sizq=msfo->p_ue.aux_izq[1];
    x3izq=msfo->p_ue.aux_izq[2];
    x4izq=msfo->p_ue.aux_izq[3];
    x5izq=msfo->p_ue.aux_izq[4];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(r->f_error!=NULL){
//      if(msfo->p_ue.i_aux_tv<1) return MAP_S_ERROR_SIN_D;
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->f_error,&fd_desborde);
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(r->f_error!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->f_error,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1, de izquierda y derecha
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_am.tam<tam){
     // escala tama§o del auxiliar, para contener 'a'
     x_aux=*x1der;
     x_aux.dato_patron=fd_am.dato_patron;
     x_aux.tam=fd_am.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_am,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1der,x3der,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_am,x1der,&(ep_p->fd_mov2));
    }
    if(fd_bm.tam<tam){
     // escala tama§o del auxiliar, para contener 'b'
     x_aux=*x1izq;
     x_aux.dato_patron=fd_bm.dato_patron;
     x_aux.tam=fd_bm.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_bm,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1izq,x3izq,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_bm,x1izq,&(ep_p->fd_mov2));
    }
    
    // copia x1 en ab
    MAPLUS_copia_en_diagonal(map,spc_dato,spc_dir,x1,ab);

    MAPOLUES_division_c2(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5);

    MAPL_escribe(map,spc_dato,spc_dir,x3,0);
    MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,s,x3,x1,x4,
             fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam);
    x_mant=*s;
    x_exp=*x3;
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_mant);
    MAP_S_escala_auxiliares_1(fd_re.tam,fd_re.dato_patron,&x_exp);

    // ---------------SUMA DE EXPONENTES---------------------------

    if(a->rr&rr){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_pm(ep_p,a,&fd_am,&fd_ae,
          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,0,3);// 0: se descarta
    }
    if(b->rr&rr){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_pm(ep_p,b,&fd_bm,&fd_be,
          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,0,4);// 0: se descarta
    }

    // obtiene el m†ximo tama§o del exponente
    tam_e=MAP_S_max_tam_3(fd_ae.tam,fd_be.tam,fd_re.tam);
    // obtiene el m†ximo dto del exponente
    dto_e=MAP_S_max_u_tam_3(fd_ae.dato_patron,fd_be.dato_patron,fd_re.dato_patron);

    y1=*x1izq; y2=*x3izq; y3=*x4izq; y4=*x5izq; y5=*sizq;
    MAP_S_escala_auxiliares_5(tam_e,dto_e,&y1,&y2,&y3,&y4,&y5);// aux del exponente

    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,&y2,&y5,&(ep_p->fd_mov1));
    MAPOL_copia(map,spc_dato,spc_dir,&y2,&y3);
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,&y2,&y5,&(ep_p->fd_mov1));
    MAPOL_copia(map,spc_dato,spc_dir,&y3,&y1);

    // Resta exponentes
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,&y2,&y3,&y4,7);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y1,&y3,&y4,&y2,&y5);

    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&y3,&y5,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&y3,&y5,x1);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y3,&y4,&y2,&y1,&y5);

    x_aux2=*x1;
    x_aux=*x4;
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_aux2);
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_aux);
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_exp);
    //normaliza
    MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,&x_mant,&x_exp,&x_aux2,&x_aux);
    MAP_S_escala_auxiliares_1(fd_re.tam,fd_re.dato_patron,&x_exp);

    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&y3,&y5,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&y3,&y5,x1);
    // no se genera error en el complemento.
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,&y3,&y4,&y5,7);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y2,&y4,&y3,&y1,&y5);

    y4.tipo=MAP_COMPLEMENTO_A_DOS;
    y4.coma=0;
    MAP_asigna_entero32(map,spc_dato,spc_dir,&y4,-tam);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y3,&y4,&y2,&y1,&y5);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_rm,0);// borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_re,0);// borra resultado
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_mant,&fd_rm,&(ep_p->fd_mov1));
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&y2,&fd_re,&y4,&(ep_p->fd_mov1));

    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}


/* Divide a y b, el resultado lo escribe en r
*/
int MAP_S_division(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_division_n(a->ep,a,b,r);
}
#endif

/********************* MATEMµTICA ***********************/


#ifndef MAP_S_SR_RAIZ_CUADRADA// raiz cuadrada definida sin SR
/*
  PASOS EN LA RA÷Z CUADRADA:
  -------------------------
 - Trasladar la mantisa y el exponente.
 - Si el primer bit del exponente contiene uno, es impar,
  desplazar un bit a la mantisa, a la izquierda.
 - Desplazar un bit al exponente, a la derecha.
 - Guardar exponente.
 - Calcular la ra°z cuadrada de la mantisa.
 - Normalizar el resultado.
 - Restar el exponente normalizado, al exponente principal.
 - Trasladar el resultado.
                                celda
    8   7   6   5   4   3   2   1
  ⁄ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
  ≥  a≥ x1≥  a≥ x1≥   ≥ x1≥   ≥ x1≥ 1 bit
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ x2≥  s≥ 2
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ x6≥ x3≥ 3
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ x7≥ x4≥ 4
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ * ≥ x5≥ 5
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥ * ≥   ≥ * ≥   ≥ * ≥   ≥ * ≥   ≥ 6
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 7
  √ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
  ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥   ≥ 8
  ¿ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
  b: radicando
  s: cociente
  x1,x2,x3,x4,x5,x6,x7: auxiliares
  *: bits utilizados pero no modificados
*/

/* Obtiene la ra°z cuadrada de a, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int MAP_S_raiz_cuadrada_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int pos;      // posici¢n del formato de operaci¢n
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_am,fd_rm,fd_ae,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *_a,*s,*x1,*x2,*x3,*x4,*x5, *x6,*x7,*x_desborde;
   MAP_FORMATO_DE_DATO *x_flot;
   MAP_FORMATO_DE_DATO *x1izq,*x3izq,*x4izq,*x5izq;
   MAP_FORMATO_DE_DATO *x1der,*x2der,*x3der,*x4der;
   MAP_FORMATO_DE_DATO _x1der,_x2der,_x3der,_x4der;
   MAP_FORMATO_DE_DATO _x1izq,_x2izq,_x3izq,_x4izq,_x5izq;
   MAP_FORMATO_DE_DATO x_aux,x_aux2,y1,y2,y3,x_mant,x_exp;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam,rr;
   int j;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_r.coma,3,&limita);
    }

    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_RAIZ_,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    // carga auxiliares
    // tama§o doble
    if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    x4=msfo->p_ue.aux_td[3];
    x5=msfo->p_ue.aux_td[4];
    // x6 y x7
    if(msfo->p_ui.i_aux_td<2) return MAP_S_ERROR_SIN_D;
    x6=msfo->p_ui.aux_td[0];
    x7=msfo->p_ui.aux_td[1];
    // x2
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // a
    if(msfo->p_ue.i_aux_izq<6) return MAP_S_ERROR_SIN_D;
    _a=msfo->p_ue.aux_izq[5];
    x1izq=msfo->p_ue.aux_izq[0];
    x3izq=msfo->p_ue.aux_izq[2];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(r->desborde!=NULL){
//      if(msfo->p_ue.i_aux_tv<1) return MAP_S_ERROR_SIN_D;
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(r->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra _a, izquierda
    MAPL_escribe(map,spc_dato,spc_dir,_a,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener 'a'
     x_aux=*_a;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,_a,x3izq,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,_a,&(ep_p->fd_mov2));
    }
    // Transforma el cero negativo
    if(fd_a.tipo==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,_a,x3izq);
    }
    // Detecta error; s¢lo puede ser positivo
    if(x_desborde!=NULL){
     MAP_S_crea_sub_formato_de_dato(_a,&x_aux,0,1,tam-1);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
    }
    // Ordena la coma de _a. Tiene que ser par
    _a->coma=fd_a.coma;// posici¢n inicial de la coma
    if(fd_a.coma&1){// coma impar
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,_a,x3izq,fd_a.coma&(~1));
    }

    // Ra°z cuadrada
    MAPOLUES_raiz_cuadrada(map,spc_dato,spc_dir,_a,s,x1,x2,x3,x4,x5,x6,x7);
    
    // Ordena la coma del resultado
    //s->coma=(tam>>1)+(tam>>2)+(fd_a.coma>>1);// posici¢n inicial de la coma
    s->coma=(tam>>1)+(fd_a.coma>>1);// posici¢n inicial de la coma
    if(s->coma!=fd_r.coma){
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,s,x3,fd_r.coma);
     s->coma=fd_r.coma;
    }
    // Traslaci¢n del resultado
    // borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);

    if(fd_r.tam<s->tam){
     // escala tama§o del auxiliar, para contener a 'r'
     x_aux=*s;
     x_aux.dato_patron=fd_r.dato_patron;
     x_aux.tam=fd_r.tam;
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_r.dato_patron;
      x_aux2.tam=fd_r.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,fd_r.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,s,x4);
      MAP_S_crea_sub_formato_de_dato(x4,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,s,&fd_r,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------

    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,3,4);// 0: se descarta
    }

    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_RAIZ_|MAP_SC_EFLO_,&fd_am,&fd_rm)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    // carga auxiliares
    // tama§o doble
    if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    x4=msfo->p_ue.aux_td[3];
    x5=msfo->p_ue.aux_td[4];
    // x6 y x7
    if(msfo->p_ui.i_aux_td<2) return MAP_S_ERROR_SIN_D;
    x6=msfo->p_ui.aux_td[0];
    x7=msfo->p_ui.aux_td[1];
    // x2
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // a
    if(msfo->p_ue.i_aux_izq<6) return MAP_S_ERROR_SIN_D;
    _a=msfo->p_ue.aux_izq[5];
    x1izq=msfo->p_ue.aux_izq[0];
    x3izq=msfo->p_ue.aux_izq[2];
    x4izq=msfo->p_ue.aux_izq[3];
    x5izq=msfo->p_ue.aux_izq[4];
    if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    x2der=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    x4der=msfo->p_ue.aux_der[3];
    if(msfo->p_ue.i_aux_tv<1) return MAP_S_ERROR_SIN_D;
    x_flot=msfo->p_ue.aux_tv[0];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(r->f_error!=NULL){
//      if(msfo->p_ue.i_aux_tv<1) return MAP_S_ERROR_SIN_D;
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(r->f_error!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,r,r->f_error,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,_a,x1izq,&(ep_p->fd_mov2));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x3izq,x1izq,&(ep_p->fd_mov2));

    // Detecta error; s¢lo puede ser positivo
    if(x_desborde!=NULL){
     MAP_S_crea_sub_formato_de_dato(_a,&x_aux,0,1,tam-1);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
    }
    
    // si el exponente es impar, desplaza la mantisa a la izquierda
    MAPOL_copia(map,spc_dato,spc_dir,_a,x4izq);
    MAPL_escribe(map,spc_dato,spc_dir,x5izq,0);
    MAP_S_crea_sub_formato_de_dato(x3izq,&x_aux,0,1,0);
    MAP_S_crea_sub_formato_de_dato(x5izq,&x_aux2,0,1,0);
    MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
    MAPUE_expansion_con_escritura2(map,spc_dato,spc_dir,x5izq);
    MAPLUSE_desplazamiento_a_la_izquierda(map,spc_dato,spc_dir,x4izq,1);
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,x5izq,x4izq,_a);

    // desplaza el exponente un bit a la derecha
    MAPLUSE_desplazamiento_a_la_derecha_cmds(map,spc_dato,spc_dir,x3izq,x1izq,1);
    // copia el exponente en el auxiliar 'x_flot'
    MAP_S_crea_sub_formato_de_dato(x3izq,&x_aux,x_flot->dato_patron,x_flot->tam,0);
    MAPL_escribe(map,spc_dato,spc_dir,x_flot,0);
    //MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,x_flot,&(ep_p->fd_mov1));
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,x_flot,x1);

    // Ra°z cuadrada
    MAPOLUES_raiz_cuadrada(map,spc_dato,spc_dir,_a,s,x1,x2,x3,x4,x5,x6,x7);

    MAPL_escribe(map,spc_dato,spc_dir,x3,0);
    MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,s,x3,x1,x4,
             fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam);
    x_mant=*s;
    x_exp=*x3;
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_mant);
    MAP_S_escala_auxiliares_1(fd_re.tam,fd_re.dato_patron,&x_exp);

    // escala auxiliares para la suma de exponentes
    _x1izq=*x1izq;_x2izq=*_a;_x3izq=*x3izq;_x4izq=*x4izq;_x5izq=*x5izq;
    MAP_S_escala_auxiliares_5(fd_re.tam,fd_re.dato_patron,
                              &_x1izq,&_x2izq,&_x3izq,&_x4izq,&_x5izq);
    x_aux=*x_flot;
    MAP_S_escala_auxiliares_1(fd_re.tam,fd_re.dato_patron,&x_aux);
    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_aux,&_x3izq,&_x1izq,&(ep_p->fd_mov1));
    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&_x4izq,&_x1izq,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_aux,&_x3izq,&_x1izq,x1);
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&_x4izq,&_x1izq,x1);

    // Suma exponentes
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,
                                     &_x3izq,&_x4izq,&_x2izq,&_x1izq,&_x5izq);

    // escala auxiliares para la normalizaci¢n
    _x1der=*x1der;_x2der=*x2der;_x3der=*x3der;_x4der=*x4der;
    MAP_S_escala_auxiliares_4(fd_rm.tam,fd_rm.dato_patron,
                              &_x1der,&_x2der,&_x3der,&_x4der);
    //normaliza
    MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,&x_mant,&_x3der,&_x1der,&_x4der);

    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&_x4izq,&_x1izq,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&x_exp,&_x4izq,&_x1izq,x1);

    // Suma exponentes
    // no se genera error en el complemento.
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,&_x4izq,&_x1izq,&_x5izq,7);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,
                                     &_x1izq,&_x2izq,&_x3izq,&_x4izq,&_x5izq);

    _x1izq.tipo=MAP_COMPLEMENTO_A_DOS;
    _x1izq.coma=0;
    //MAP_asigna_entero32(map,spc_dato,spc_dir,&_x1izq,-((tam>>1)+(tam>>2)));
    MAP_asigna_entero32(map,spc_dato,spc_dir,&_x1izq,-(tam/2));
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,
                                &_x3izq,&_x1izq,&_x2izq,&_x4izq,&_x5izq);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_rm,0);// borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_re,0);// borra resultado
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_mant,&fd_rm,&(ep_p->fd_mov1));
    MAPLUSE_mueve(map,spc_dato,spc_dir,&_x2izq,&fd_re,&(ep_p->fd_mov1));

    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->f_error,0);
    }
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Obtiene la ra°z cuadrada de a, el resultado lo escribe en r
*/
int MAP_S_raiz_cuadrada(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_raiz_cuadrada_n(a->ep,a,r);
}
#endif



/********************* BOOLEANAS ***********************/

#ifndef MAP_S_SR_OR// or definida sin SR
/* Obtiene una or
 - n: con selecci¢n de nivel
*/
int MAP_S_or_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
               MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
       ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   // desbordamiento
//   if(msfo->clases_de_op&MAP_SC_EDES_){
//    if(r->desborde!=NULL){
//     if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//     else x_desborde=msfo->p_ue.aux_tv[0];
//     // inicializa la detecci¢n de desbordamiento
//     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//    }
//    else x_desborde=NULL;
//   }
//   else{
//    if(r->desborde!=NULL){
//     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//     x_desborde=&fd_desborde;
//    }  else x_desborde=NULL;
//   }
   x_desborde=NULL;

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // Or
   MAPLO_or(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una or */
int MAP_S_or(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_or_n(a->ep,a,b,r);
}
#endif

#ifndef MAP_S_SR_AND// and definida sin SR
/* Obtiene una and
 - n: con selecci¢n de nivel
*/
int MAP_S_and_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
       ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   // desbordamiento
//   if(msfo->clases_de_op&MAP_SC_EDES_){
//    if(r->desborde!=NULL){
//     if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//     else x_desborde=msfo->p_ue.aux_tv[0];
//     // inicializa la detecci¢n de desbordamiento
//     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//    }
//    else x_desborde=NULL;
//   }
//   else{
//    if(r->desborde!=NULL){
//     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//     x_desborde=&fd_desborde;
//    }  else x_desborde=NULL;
//   }
   x_desborde=NULL;

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // And
   MAPLO_and(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una and */
int MAP_S_and(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_and_n(a->ep,a,b,r);
}
#endif

#ifndef MAP_S_SR_XOR// xor definida sin SR
/* Obtiene una xor
 - n: con selecci¢n de nivel
*/
int MAP_S_xor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
       ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   // desbordamiento
//   if(msfo->clases_de_op&MAP_SC_EDES_){
//    if(r->desborde!=NULL){
//     if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//     else x_desborde=msfo->p_ue.aux_tv[0];
//     // inicializa la detecci¢n de desbordamiento
//     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//    }
//    else x_desborde=NULL;
//   }
//   else{
//    if(r->desborde!=NULL){
//     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//     x_desborde=&fd_desborde;
//    }  else x_desborde=NULL;
//   }
   x_desborde=NULL;

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // Xor
   MAPLO_xor(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una xor */
int MAP_S_xor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_xor_n(a->ep,a,b,r);
}
#endif

#ifndef MAP_S_SR_NAND// nand definida sin SR
/* Obtiene una nand
 - n: con selecci¢n de nivel
*/
int MAP_S_nand_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                 MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
       ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   // desbordamiento
//   if(msfo->clases_de_op&MAP_SC_EDES_){
//    if(r->desborde!=NULL){
//     if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//     else x_desborde=msfo->p_ue.aux_tv[0];
//     // inicializa la detecci¢n de desbordamiento
//     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//    }
//    else x_desborde=NULL;
//   }
//   else{
//    if(r->desborde!=NULL){
//     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//     x_desborde=&fd_desborde;
//    }  else x_desborde=NULL;
//   }
   x_desborde=NULL;

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // Nand
   MAPLO_nand(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una nand */
int MAP_S_nand(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_nand_n(a->ep,a,b,r);
}
#endif

#ifndef MAP_S_SR_NOR// nor definida sin SR
/* Obtiene una nor
 - n: con selecci¢n de nivel
*/
int MAP_S_nor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
       ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   // desbordamiento
//   if(msfo->clases_de_op&MAP_SC_EDES_){
//    if(r->desborde!=NULL){
//     if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//     else x_desborde=msfo->p_ue.aux_tv[0];
//     // inicializa la detecci¢n de desbordamiento
//     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//    }
//    else x_desborde=NULL;
//   }
//   else{
//    if(r->desborde!=NULL){
//     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//     x_desborde=&fd_desborde;
//    }  else x_desborde=NULL;
//   }
   x_desborde=NULL;

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // Nor
   MAPLO_nor(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una nor */
int MAP_S_nor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_nor_n(a->ep,a,b,r);
}
#endif

#ifndef MAP_S_SR_XNOR// xnor definida sin SR
/* Obtiene una xnor
 - n: con selecci¢n de nivel
*/
int MAP_S_xnor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                 MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
    else ep_p1=r->ep;
   }
   else{
    if(b->ep->nivel<=r->ep->nivel) ep_p1=b->ep;
    else ep_p1=r->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
       ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[0];
    x3=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[2];
    x2=msfo->p_ue.aux_izq[0];
    x3=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   // desbordamiento
//   if(msfo->clases_de_op&MAP_SC_EDES_){
//    if(r->desborde!=NULL){
//     if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//     else x_desborde=msfo->p_ue.aux_tv[0];
//     // inicializa la detecci¢n de desbordamiento
//     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//    }
//    else x_desborde=NULL;
//   }
//   else{
//    if(r->desborde!=NULL){
//     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//     x_desborde=&fd_desborde;
//    }  else x_desborde=NULL;
//   }
   x_desborde=NULL;

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
   }
   // borra x2
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   if(fd_b.tam<tam){
    // escala tama§o del auxiliar, para contener a 'b'
    x_aux=*x2;
    x_aux.dato_patron=fd_b.dato_patron;
    x_aux.tam=fd_b.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov2));
   }
   
   // Xnor
   MAPLO_xnor(map,spc_dato,spc_dir,x1,x2,x3);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x3;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x3,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una xnor */
int MAP_S_xnor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return MAP_S_xnor_n(a->ep,a,b,r);
}
#endif

#ifndef MAP_S_SR_NOT// not definida sin SR
/* Obtiene una not
 - n: con selecci¢n de nivel
*/
int MAP_S_not_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                MAP_S_DATO *a, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
       ep_p,&pos,MAP_SC_MUEV,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   // desbordamiento
//   if(msfo->clases_de_op&MAP_SC_EDES_){
//    if(r->desborde!=NULL){
//     if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//     else x_desborde=msfo->p_ue.aux_tv[0];
//     // inicializa la detecci¢n de desbordamiento
//     MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//    }
//    else x_desborde=NULL;
//   }
//   else{
//    if(r->desborde!=NULL){
//     MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//     x_desborde=&fd_desborde;
//    }  else x_desborde=NULL;
//   }
   x_desborde=NULL;

   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
   }
   
   // Not
   MAPLO_not(map,spc_dato,spc_dir,x1,x2);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
   if(fd_r.tam<tam){
    // escala tama§o del auxiliar, para contener a 'r'
    x_aux=*x2;
    x_aux.dato_patron=fd_r.dato_patron;
    x_aux.tam=fd_r.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x2,&fd_r,&(ep_p->fd_mov1));
   }

   return 0;
}

/* Obtiene una not */
int MAP_S_not(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_not_n(a->ep,a,r);
}
#endif


/**************** MANIPULACI‡N DE BITS ******************/

#ifndef MAP_S_SR_INCREMENTO// incremento definida sin SR
/* Suma uno.
 Procesa los n£meros como enteros sin signo.
 - n: con selecci¢n de nivel
*/
int MAP_S_incremento_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   

   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
       ep_p,&pos,MAP_SC_MUEV,&fd_a)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
   }
   // Incremento
   MAPLOUET3_incremento(map,spc_dato,spc_dir,x1,x2,7);
   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
   if(fd_a.tam<tam){
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
   }

   return 0;
}

/* Suma uno.
 Procesa los n£meros como enteros sin signo.
*/
int MAP_S_incremento(MAP_S_DATO *a)
{
   return MAP_S_incremento_n(a->ep,a);
}
#endif

#ifndef MAP_S_SR_DECREMENTO// decremento definida sin SR
/* Resta uno.
 Procesa los n£meros como enteros sin signo.
 - n: con selecci¢n de nivel
*/
int MAP_S_decremento_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
       ep_p,&pos,MAP_SC_MUEV,&fd_a)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
   }
   // Decremento
   MAPLOUET3_decremento(map,spc_dato,spc_dir,x1,x2,7);
   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
   if(fd_a.tam<tam){
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
   }

   return 0;
}

/* Resta uno.
 Procesa los n£meros como enteros sin signo.
*/
int MAP_S_decremento(MAP_S_DATO *a)
{
   return MAP_S_decremento_n(a->ep,a);
}
#endif

#ifndef MAP_S_SR_DESPLAZAMIENTO_D// desplazamiento a la derecha definida sin SR
/* Desplazamiento de n bits a la derecha
 - n: con selecci¢n de nivel
*/
int MAP_S_desplazamiento_d_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                             MAP_S_DATO *a, int n_bits)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
       ep_p,&pos,MAP_SC_MUEV,&fd_a)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
   }
   // Desplazamiento a la derecha com mantenimiento del signo
   MAPLUSE_desplazamiento_a_la_derecha_cmds(map,spc_dato,spc_dir,x1,x2,n_bits);
   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
   if(fd_a.tam<tam){
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
   }

   return 0;
}

/* Desplazamiento de n bits a la derecha */
int MAP_S_desplazamiento_d(MAP_S_DATO *a, int n_bits)
{
   return MAP_S_desplazamiento_d_n(a->ep,a,n_bits);
}
#endif

#ifndef MAP_S_SR_DESPLAZAMIENTO_I// desplazamiento a la izquierda definida sin SR
/* Desplazamiento de n bits a la izquierda
 - n: con selecci¢n de nivel
*/
int MAP_S_desplazamiento_i_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                             MAP_S_DATO *a, int n_bits)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   // OPERACI‡N S‡LO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
       ep_p,&pos,MAP_SC_MUEV,&fd_a)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[0];
    x2=msfo->p_ue.aux_der[1];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[0];
    x2=msfo->p_ue.aux_izq[1];
   }
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   // Traslaci¢n de operandos
   tam=ep_p->tam_dato;
   // borra x1
   MAPL_escribe(map,spc_dato,spc_dir,x1,0);
   if(fd_a.tam<tam){
    // escala tama§o del auxiliar, para contener a 'a'
    x_aux=*x1;
    x_aux.dato_patron=fd_a.dato_patron;
    x_aux.tam=fd_a.tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
   }
   // Desplazamiento a la izquierda
   MAPLUSE_desplazamiento_a_la_izquierda(map,spc_dato,spc_dir,x1,n_bits);
   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
   if(fd_a.tam<tam){
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
   }
   else{
    MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
   }

   return 0;
}

/* Desplazamiento de n bits a la izquierda */
int MAP_S_desplazamiento_i(MAP_S_DATO *a, int n_bits)
{
   return MAP_S_desplazamiento_i_n(a->ep,a,n_bits);
}
#endif


/********************* CONVERSI‡N ***********************/

#ifndef MAP_S_SR_CONVIERTE_DE_C1_A_C2// convierte de c1 a c2 definida sin SR
/* Convierte de complemento a uno a complemento a dos
 - n: con selecci¢n de nivel
*/
int MAP_S_convierte_de_c1_a_c2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                 MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato,rr;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->d->tipo==MAP_COMPLEMENTO_A_DOS) return 0;// operaci¢n realizada
   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p=a->ep;

   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
        ep_p,&pos,MAP_SC_UDER_,&fd_a)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
     x3=msfo->p_ue.aux_der[2];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
     x3=msfo->p_ue.aux_izq[2];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(a->desborde!=NULL){
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(a->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
   
    tipo_de_dato=a->d->tipo;
    // Convierte de complemento a uno, a complemento a dos
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_de_complemento_a_1_a_complemento_a_2_b(
                                     map,spc_dato,spc_dir,x1,x2,x3,7);
     a->d->tipo=MAP_COMPLEMENTO_A_DOS;
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    
    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
    if(fd_a.tam<tam){
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x2,0);// borra auxiliar
      x_aux2=*x2;
      x_aux2.dato_patron=fd_a.dato_patron;
      x_aux2.tam=fd_a.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,fd_a.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x2,x1,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
    }
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,a->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   return 0;
}

/* Convierte de complemento a uno a complemento a dos
*/
int MAP_S_convierte_de_c1_a_c2(MAP_S_DATO *a)
{
   return MAP_S_convierte_de_c1_a_c2_n(a->ep,a);
}
#endif

#ifndef MAP_S_SR_CONVIERTE_DE_C2_A_C1// convierte de c2 a c1 definida sin SR
/* Convierte de complemento a dos a complemento a uno
 - n: con selecci¢n de nivel
*/
int MAP_S_convierte_de_c2_a_c1_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                 MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato,rr;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam;

   if(a->d->tipo==MAP_COMPLEMENTO_A_UNO) return 0;// operaci¢n realizada
   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
        ep_p,&pos,MAP_SC_UDER_,&fd_a)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
     x3=msfo->p_ue.aux_der[2];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
     x3=msfo->p_ue.aux_izq[2];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(a->desborde!=NULL){
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(a->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
   
    tipo_de_dato=a->d->tipo;
    // Convierte de complemento a dos, a complemento a uno
    if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_de_complemento_a_2_a_complemento_a_1_b(
                                     map,spc_dato,spc_dir,x1,x2,x3,7);
     if(x_desborde!=NULL){
      MAPOLUE_detecta_error_en_complemento_c2(map,spc_dato,spc_dir,x1,x2);
      MAP_S_crea_sub_formato_de_dato(x2,&x_aux2,0,1,tam-1);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     a->d->tipo=MAP_COMPLEMENTO_A_UNO;
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
    if(fd_a.tam<tam){
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x2,0);// borra auxiliar
      x_aux2=*x2;
      x_aux2.dato_patron=fd_a.dato_patron;
      x_aux2.tam=fd_a.tam;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,fd_a.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x2,x1,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov2));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_a,&(ep_p->fd_mov2));
    }
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,a->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   return 0;
}

/* Convierte de complemento a dos a complemento a uno
*/
int MAP_S_convierte_de_c2_a_c1(MAP_S_DATO *a)
{
   return MAP_S_convierte_de_c2_a_c1_n(a->ep,a);
}
#endif



/********************* COMPLEMENTO **********************/


#ifndef MAP_S_SR_INVIERTE// invierte definida sin SR
/* Invierte los n£meros
 - n: con selecci¢n de nivel
*/
int MAP_S_invierte_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato,rr;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_ant,dto_m;
   int tam,tam_ant,tam_m;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
        ep_p,&pos,MAP_SC_UDER_,&fd_a)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
     x3=msfo->p_ue.aux_der[2];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
     x3=msfo->p_ue.aux_izq[2];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(a->desborde!=NULL){
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(a->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
    
    // Transforma tipo de dato
    tipo_de_dato=a->d->tipo;
    // Invierte
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOL_complemento_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x1,x2,x3,7);
     if(x_desborde!=NULL){
      MAPOLUE_detecta_error_en_complemento_c2(map,spc_dato,spc_dir,x2,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux,0,1,tam-1);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,x_desborde,0);
     }
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x2;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // detecci¢n de error por falta de bits en la salida
     if(x_desborde!=NULL){
      MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
      x_aux2=*x1;
      x_aux2.dato_patron=fd_a.dato_patron;
      x_aux2.tam=fd_a.tam;
      x_aux=*x2;
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,fd_a.tam-1);

      MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x2,x3);
      MAP_S_crea_sub_formato_de_dato(x3,&x_aux2,0,1,0);
      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
     }
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_a,&(ep_p->fd_mov1));
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,x2,&fd_a,&(ep_p->fd_mov1));
    }
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,a->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_a);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
        ep_p,&pos,MAP_SC_UDER_,&fd_a)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
     x3=msfo->p_ue.aux_der[2];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
     x3=msfo->p_ue.aux_izq[2];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    tam_m=fd_a.tam;
    dto_m=fd_a.dato_patron;
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_3(tam_m,dto_m,x1,x2,x3);

    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    
    //MAPOL_complemento_c1(map,spc_dato,spc_dir,x1,x2);
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x1,x2,x3,7);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
    MAPLUSE_mueve(map,spc_dato,spc_dir,x2,&fd_a,&(ep_p->fd_mov1));
    // restaura auxiliares
    MAP_S_escala_auxiliares_3(tam_ant,dto_ant,x1,x2,x3);
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Invierte los n£meros
*/
int MAP_S_invierte(MAP_S_DATO *a)
{
   return MAP_S_invierte_n(a->ep,a);
}
#endif


/********************* COMPARACI‡N **********************/


#ifndef MAP_S_SR_IGUAL// igual definida sin SR
/* a igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_igual_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_ae,fd_be;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd,*xtd1,*xtd3,
                       *y1,*y2,*y3,*y4,*y5,
                       *x1,*x2,*x3,*x4,*x5,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_m,tam_e,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=b->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_b.coma,3,&limita);
     fd_a.tipo=fd_b.tipo;
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
    if(limita){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
    }
    else{
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
    }
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[0];
     x4=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[0];
     x4=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(q->desborde!=NULL){
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(q->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,q,q->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma
    if(fd_a.coma>fd_b.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_b.coma);
    }
    else if(fd_a.coma<fd_b.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_a.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=fd_a.tipo;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);

    // Igual
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_igual_c1(map,spc_dato,spc_dir,x1,x2,x3,3);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x2,x3);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x3,x2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    // Finaliza desbordamiento
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,q->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo, queda a la izquierda (y)
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_bm.dato_patron,fd_be.dato_patron,fd_bm.tam,fd_be.tam,2,3);
    }
    
    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_SUMA,&fd_am,&fd_bm)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[3];
    x3=msfo->p_ue.aux_der[4];
    x4=msfo->p_ue.aux_der[1];
    x5=msfo->p_ue.aux_der[0];

    if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
    y1=msfo->p_ue.aux_izq[2];
    y2=msfo->p_ue.aux_izq[3];
    y3=msfo->p_ue.aux_izq[4];
    y4=msfo->p_ue.aux_izq[1];
    y5=msfo->p_ue.aux_izq[0];
    if(msfo->p_ue.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    // tama§o doble
    xtd=msfo->p_ue.aux_td[0];
    xtd1=msfo->p_ue.aux_td[2];
    xtd3=msfo->p_ue.aux_td[4];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=MAP_S_max_tam_2(fd_am.tam,fd_bm.tam);
    tam_e=MAP_S_max_tam_2(fd_ae.tam,fd_be.tam);
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=MAP_S_max_u_tam_2(fd_am.dato_patron,fd_bm.dato_patron);
    dto_e=MAP_S_max_u_tam_2(fd_ae.dato_patron,fd_be.dato_patron);
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux de la mantisa
    MAP_S_escala_auxiliares_3(tam_m,dto_m,y1,y3,y5);// aux de la mantisa
    MAP_S_escala_auxiliares_2(tam_e,dto_e,y2,y4);

    if(a->rr&MAP_S_PUNTO_FLOTANTE){// no hay conversi¢n
     //fd_am->y1,fd_ae->y2,fd_bm->y3,fd_be->y4
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y1,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y1,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
     
     //corrige el cero de a
     MAPOL_copia(map,spc_dato,spc_dir,x2,x1);
     MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y1,y5,x1,x5,xtd);
     
     MAPL_escribe(map,spc_dato,spc_dir,y2,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y2,xtd);

     // dato2 (b)
     MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);

     //corrige el cero de b
     MAPOL_copia(map,spc_dato,spc_dir,x2,x3);
     MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y3,y5,x3,x5,xtd);

     MAPL_escribe(map,spc_dato,spc_dir,y4,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x3,y4,xtd);
    }
    else{
     if(fd_am.dato_patron!=y1->dato_patron){
      // escala 'a'
      MAPOL_copia(map,spc_dato,spc_dir,y1,y5);
      MAPL_escribe(map,spc_dato,spc_dir,y1,0);
      x_aux=*y1;
      x_aux2=*y5;
      MAP_S_escala_auxiliares_2(fd_am.tam,fd_am.dato_patron,&x_aux,&x_aux2);// aux del exponente
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y1,y5,fd_am.tam-1);
     }
     if(fd_ae.dato_patron!=y2->dato_patron){
      // escala 'a'
      MAP_S_escala_auxiliares_1(tam_e,dto_e,y5);
      MAPOL_copia(map,spc_dato,spc_dir,y2,y5);
      MAPL_escribe(map,spc_dato,spc_dir,y2,0);
      x_aux=*y2;
      x_aux2=*y5;
      MAP_S_escala_auxiliares_2(fd_ae.tam,fd_ae.dato_patron,&x_aux,&x_aux2);// aux del exponente
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y2,y5,fd_ae.tam-1);
      MAP_S_escala_auxiliares_1(tam_m,dto_m,y5);
     }
     // dato2 (b)
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);

     //corrige el cero de b
     MAPOL_copia(map,spc_dato,spc_dir,x2,x3);
     MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y3,y5,x3,x5,xtd);

     MAPL_escribe(map,spc_dato,spc_dir,y4,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x3,y4,xtd);
    }
    MAPOLUE_igual_c2(map,spc_dato,spc_dir,y1,y3,y5);// de mantisa
    MAP_S_escala_auxiliares_1(tam_e,dto_e,y3);
    MAPOLUE_igual_c2(map,spc_dato,spc_dir,y2,y4,y3);// de exponente

    MAP_S_escala_auxiliares_1(tam_e,dto_e,y5);
    // Produce resultado de un bit
    MAPLO_nor(map,spc_dato,spc_dir,y3,y5,y2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(y2,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    // restaura escalado
    MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
    MAP_S_escala_auxiliares_5(tam_ant,dto_ant,y1,y2,y3,y4,y5);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return MAP_S_igual_n(a->ep,a,b,q);
}
#endif

#ifndef MAP_S_SR_MENOR// menor definida sin SR
/* MENOR FLOTANTE:

   TABLA DE LA VERDAD:
   ------------------

   ei: bit indicador de igualdad de la comparaci¢n del exponente
   er: bit resultado de la comparaci¢n del exponente
   mr: bit resultado de la comparaci¢n de la mantisa
   
   ms: bit indicador del signo de 'a'
   md: bit indicador de que los signos de las mantisas son distintos

   algoritmo:
   s=er
   si (ei==1){ s=0 y s=mr}
   si (md==1){ s=0 y s=ms}
 ⁄ƒƒ¬ƒƒ¬ƒƒ¬ƒƒ¬ƒƒ¬ƒƒƒ¬ƒƒƒ¬ƒƒƒø
 ≥md≥ms≥ei≥er≥mr≥   ≥ s ≥dec≥
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 0≥ 0≥ 0≥ 0≥   ≥ 0 ≥ 0 ≥  er
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 0≥ 0≥ 0≥ 1≥   ≥ 0 ≥ 1 ≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 0≥ 0≥ 1≥ 0≥   ≥ 1 ≥ 2 ≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 0≥ 0≥ 1≥ 1≥   ≥ 1 ≥ 3 ≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 0≥ 1≥ 0≥ 0≥   ≥ 0 ≥ 4 ≥  mr
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 0≥ 1≥ 0≥ 1≥   ≥ 1 ≥ 5 ≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 0≥ 1≥ 1≥ 0≥   ≥ 0 ≥ 6 ≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 0≥ 1≥ 1≥ 1≥   ≥ 1 ≥ 7 ≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 1≥ 0≥ 0≥ 0≥   ≥ 0 ≥ 8 ≥  er
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 1≥ 0≥ 0≥ 1≥   ≥ 0 ≥ 9 ≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 1≥ 0≥ 1≥ 0≥   ≥ 1 ≥ 10≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 1≥ 0≥ 1≥ 1≥   ≥ 1 ≥ 11≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 1≥ 1≥ 0≥ 0≥   ≥ 0 ≥ 12≥  mr
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 1≥ 1≥ 0≥ 1≥   ≥ 1 ≥ 13≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 1≥ 1≥ 1≥ 0≥   ≥ 0 ≥ 14≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 0≥ 1≥ 1≥ 1≥ 1≥   ≥ 1 ≥ 15≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 0≥ 0≥ 0≥ 0≥   ≥ 0 ≥ 16≥  ms
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 0≥ 0≥ 0≥ 1≥   ≥ 0 ≥ 17≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 0≥ 0≥ 1≥ 0≥   ≥ 0 ≥ 18≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 0≥ 0≥ 1≥ 1≥   ≥ 0 ≥ 19≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 0≥ 1≥ 0≥ 0≥   ≥ 0 ≥ 20≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 0≥ 1≥ 0≥ 1≥   ≥ 0 ≥ 21≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 0≥ 1≥ 1≥ 0≥   ≥ 0 ≥ 22≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 0≥ 1≥ 1≥ 1≥   ≥ 0 ≥ 23≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 1≥ 0≥ 0≥ 0≥   ≥ 1 ≥ 24≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 1≥ 0≥ 0≥ 1≥   ≥ 1 ≥ 25≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 1≥ 0≥ 1≥ 0≥   ≥ 1 ≥ 26≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 1≥ 0≥ 1≥ 1≥   ≥ 1 ≥ 27≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 1≥ 1≥ 0≥ 0≥   ≥ 1 ≥ 28≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 1≥ 1≥ 0≥ 1≥   ≥ 1 ≥ 29≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 1≥ 1≥ 1≥ 0≥   ≥ 1 ≥ 30≥  "
 √ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒ≈ƒƒƒ≈ƒƒƒ≈ƒƒƒ¥
 ≥ 1≥ 1≥ 1≥ 1≥ 1≥   ≥ 1 ≥ 31≥  "
 ¿ƒƒ¡ƒƒ¡ƒƒ¡ƒƒ¡ƒƒ¡ƒƒƒ¡ƒƒƒ¡ƒƒƒŸ
   

*/

/* a menor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_menor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_am,fd_bm,fd_ae,fd_be,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd,
                       *y1,*y2,*y3,*y4,*y5,
                       *x1,*x2,*x3,*x4,*x5,
                       *xi1,*xi2,*xi3,*xi4,*x_desborde;
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   MAP_FORMATO_DE_DATO x_aux_ei, x_aux_er, x_aux_mr, x_aux_ms, x_aux_md,
                       x_aux_ei1,x_aux_er1,x_aux_mr1,x_aux_ms1,x_aux_md1,
                       x_aux_ms2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_m,tam_e,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   xi1=&_xi1; xi2=&_xi2; xi3=&_xi3; xi4=&_xi4;
   
   rr=b->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_b.coma,3,&limita);
     fd_a.tipo=fd_b.tipo;
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
    if(limita){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
    }
    else{
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
    }
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[0];
     x4=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[0];
     x4=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(q->desborde!=NULL){
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(q->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,q,q->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma
    if(fd_a.coma>fd_b.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_b.coma);
    }
    else if(fd_a.coma<fd_b.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_a.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=fd_a.tipo;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);

    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Menor
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUI_menor_o_igual_c1(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2,3);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUI_menor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x1);
    MAPLO_and(map,spc_dato,spc_dir,x3,x1,x2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }

    // Finaliza desbordamiento
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,q->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo, queda a la izquierda (y)
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_bm.dato_patron,fd_be.dato_patron,fd_bm.tam,fd_be.tam,2,3);
    }
    
    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_SUMA,&fd_am,&fd_bm)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[3];
    x3=msfo->p_ue.aux_der[4];
    x4=msfo->p_ue.aux_der[1];
    x5=msfo->p_ue.aux_der[0];

    if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
    y1=msfo->p_ue.aux_izq[2];
    y2=msfo->p_ue.aux_izq[3];
    y3=msfo->p_ue.aux_izq[4];
    y4=msfo->p_ue.aux_izq[1];
    y5=msfo->p_ue.aux_izq[0];
    
    if(msfo->p_ue.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    // tama§o doble
    xtd=msfo->p_ue.aux_td[0];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;

    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=MAP_S_max_tam_2(fd_am.tam,fd_bm.tam);
    tam_e=MAP_S_max_tam_2(fd_ae.tam,fd_be.tam);
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=MAP_S_max_u_tam_2(fd_am.dato_patron,fd_bm.dato_patron);
    dto_e=MAP_S_max_u_tam_2(fd_ae.dato_patron,fd_be.dato_patron);
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux de la mantisa
    MAP_S_escala_auxiliares_4(tam_m,dto_m,y1,y3,y4,y5);// aux de la mantisa
    MAP_S_escala_auxiliares_1(tam_e,dto_e,y2);

    if(a->rr&MAP_S_PUNTO_FLOTANTE){// no hay conversi¢n
     //fd_am->y1,fd_ae->y2,fd_bm->y3,fd_be->y4
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y1,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y1,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);

     MAPL_escribe(map,spc_dato,spc_dir,y2,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x2,y2,xtd);

     // dato2 (b)
     MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
    }
    else{
     if(fd_am.dato_patron!=y1->dato_patron){
      // escala 'a'
      MAPOL_copia(map,spc_dato,spc_dir,y1,y5);
      MAPL_escribe(map,spc_dato,spc_dir,y1,0);
      x_aux=*y1;
      x_aux2=*y5;
      MAP_S_escala_auxiliares_2(fd_am.tam,fd_am.dato_patron,&x_aux,&x_aux2);// aux del exponente
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y1,y5,fd_am.tam-1);
     }
     if(fd_ae.dato_patron!=y2->dato_patron){
      // escala 'a'
      MAP_S_escala_auxiliares_1(tam_e,dto_e,y5);
      MAPOL_copia(map,spc_dato,spc_dir,y2,y5);
      MAPL_escribe(map,spc_dato,spc_dir,y2,0);
      x_aux=*y2;
      x_aux2=*y5;
      MAP_S_escala_auxiliares_2(fd_ae.tam,fd_ae.dato_patron,&x_aux,&x_aux2);// aux del exponente
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y2,y5,fd_ae.tam-1);
      MAP_S_escala_auxiliares_1(tam_m,dto_m,y5);
     }
     // dato2 (b)
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
    }
    
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    MAPLUSE_mueve(map,spc_dato,spc_dir,y2,x1,xtd);
    MAP_S_escala_auxiliares_1(tam_m,dto_m,y2);// aux de la mantisa
    MAPOL_copia(map,spc_dato,spc_dir,y3,y2);
    //fd_ae->x1,fd_be->x2
    //fd_am->y1,fd_bm->y2

    //corrige el cero, escribiendo el mÌnimo valor en el exponente
    //corrige el cero de a
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y1,y5,x1,x5,xtd);
    //corrige el cero de b
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y2,y5,x2,x5,xtd);

    // COMPARACI‡N DE SIGNOS
    MAPLO_xor(map,spc_dato,spc_dir,y1,y2,y5);
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_md1,0,1,tam_m-1);// signo de mant
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_ms1,0,1,tam_m-2);//
    MAP_S_crea_sub_formato_de_dato(y1,&x_aux,0,1,tam_m-1);
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms1,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux_ms1,0);
    MAP_S_crea_sub_formato_de_dato(y2,&x_aux_mr,0,1,0);
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux_er1,0,1,0);
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux_ei1,0,1,0);

    MAP_S_crea_sub_formato_de_dato(y3,&x_aux_er,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y1,&x_aux_ei,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y4,&x_aux_ms,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_md,0,1,0);
    
    // MANTISA
    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    // Menor
    MAPOLUI_menor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,y4,y1);
    MAPLO_and(map,spc_dato,spc_dir,y3,y1,y2);

    // EXPONENTE
    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    // Menor
    MAPOLUI_menor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x1);
    MAPLO_and(map,spc_dato,spc_dir,x3,x1,x2);
    MAPLO_nor(map,spc_dato,spc_dir,x3,x4,x1);// igualdad exponente (ei)
    // invierte el resultado de los exponentes, para los negativos
    MAP_S_crea_sub_formato_de_dato(x3,&x_aux_ms2,0,1,0);//
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms2,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ms1,&x_aux_ms2,0);
    MAPLO_not(map,spc_dato,spc_dir,x2,x4);
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,x3,x4,x2);

    // procesa todos los resultados
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_er,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ei,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_md,0);// borra
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er1,&x_aux_er,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ei1,&x_aux_ei,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ms1,&x_aux_ms,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_md1,&x_aux_md,0);

    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,&x_aux_ei,&x_aux_mr,&x_aux_er);
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,&x_aux_md,&x_aux_ms,&x_aux_er);
    // Resultado: 'x_aux_er'

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er,&x_aux2,0);
    }
    // restaura escalado
    MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
    MAP_S_escala_auxiliares_5(tam_ant,dto_ant,y1,y2,y3,y4,y5);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a menor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_menor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return MAP_S_menor_n(a->ep,a,b,q);
}
#endif

#ifndef MAP_S_SR_MAYOR// mayor definida sin SR
/* a mayor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_mayor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_am,fd_bm,fd_ae,fd_be,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd,
                       *y1,*y2,*y3,*y4,*y5,
                       *x1,*x2,*x3,*x4,*x5,
                       *xi1,*xi2,*xi3,*xi4,*x_desborde;
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   MAP_FORMATO_DE_DATO x_aux_ei, x_aux_er, x_aux_mr, x_aux_ms, x_aux_md,
                       x_aux_ei1,x_aux_er1,x_aux_mr1,x_aux_ms1,x_aux_md1,
                       x_aux_ms2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_m,tam_e,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   xi1=&_xi1; xi2=&_xi2; xi3=&_xi3; xi4=&_xi4;
   
   rr=b->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_b.coma,3,&limita);
     fd_a.tipo=fd_b.tipo;
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
    if(limita){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
    }
    else{
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
    }
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[0];
     x4=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[0];
     x4=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(q->desborde!=NULL){
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(q->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,q,q->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma
    if(fd_a.coma>fd_b.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_b.coma);
    }
    else if(fd_a.coma<fd_b.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_a.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=fd_a.tipo;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);

    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Mayor
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUI_mayor_o_igual_c1(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2,3);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUI_mayor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x1);
    MAPLO_and(map,spc_dato,spc_dir,x3,x1,x2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }

    // Finaliza desbordamiento
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,q->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo, queda a la izquierda (y)
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_bm.dato_patron,fd_be.dato_patron,fd_bm.tam,fd_be.tam,2,3);
    }
    
    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_SUMA,&fd_am,&fd_bm)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[3];
    x3=msfo->p_ue.aux_der[4];
    x4=msfo->p_ue.aux_der[1];
    x5=msfo->p_ue.aux_der[0];

    if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
    y1=msfo->p_ue.aux_izq[2];
    y2=msfo->p_ue.aux_izq[3];
    y3=msfo->p_ue.aux_izq[4];
    y4=msfo->p_ue.aux_izq[1];
    y5=msfo->p_ue.aux_izq[0];
    
    if(msfo->p_ue.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    // tama§o doble
    xtd=msfo->p_ue.aux_td[0];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;

    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=MAP_S_max_tam_2(fd_am.tam,fd_bm.tam);
    tam_e=MAP_S_max_tam_2(fd_ae.tam,fd_be.tam);
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=MAP_S_max_u_tam_2(fd_am.dato_patron,fd_bm.dato_patron);
    dto_e=MAP_S_max_u_tam_2(fd_ae.dato_patron,fd_be.dato_patron);
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux de la mantisa
    MAP_S_escala_auxiliares_4(tam_m,dto_m,y1,y3,y4,y5);// aux de la mantisa
    MAP_S_escala_auxiliares_1(tam_e,dto_e,y2);

    if(a->rr&MAP_S_PUNTO_FLOTANTE){// no hay conversi¢n
     //fd_am->y1,fd_ae->y2,fd_bm->y3,fd_be->y4
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y1,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y1,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
     MAPL_escribe(map,spc_dato,spc_dir,y2,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x2,y2,xtd);

     // dato2 (b)
     MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
    }
    else{
     if(fd_am.dato_patron!=y1->dato_patron){
      // escala 'a'
      MAPOL_copia(map,spc_dato,spc_dir,y1,y5);
      MAPL_escribe(map,spc_dato,spc_dir,y1,0);
      x_aux=*y1;
      x_aux2=*y5;
      MAP_S_escala_auxiliares_2(fd_am.tam,fd_am.dato_patron,&x_aux,&x_aux2);// aux del exponente
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y1,y5,fd_am.tam-1);
     }
     if(fd_ae.dato_patron!=y2->dato_patron){
      // escala 'a'
      MAP_S_escala_auxiliares_1(tam_e,dto_e,y5);
      MAPOL_copia(map,spc_dato,spc_dir,y2,y5);
      MAPL_escribe(map,spc_dato,spc_dir,y2,0);
      x_aux=*y2;
      x_aux2=*y5;
      MAP_S_escala_auxiliares_2(fd_ae.tam,fd_ae.dato_patron,&x_aux,&x_aux2);// aux del exponente
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y2,y5,fd_ae.tam-1);
      MAP_S_escala_auxiliares_1(tam_m,dto_m,y5);
     }
     // dato2 (b)
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
    }
    
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    MAPLUSE_mueve(map,spc_dato,spc_dir,y2,x1,xtd);
    MAP_S_escala_auxiliares_1(tam_m,dto_m,y2);// aux de la mantisa
    MAPOL_copia(map,spc_dato,spc_dir,y3,y2);
    //fd_ae->x1,fd_be->x2
    //fd_am->y1,fd_bm->y2

    //corrige el cero, escribiendo el mÌnimo valor en el exponente
    //corrige el cero de a
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y1,y5,x1,x5,xtd);
    //corrige el cero de b
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y2,y5,x2,x5,xtd);

    // COMPARACI‡N DE SIGNOS
    MAPLO_xor(map,spc_dato,spc_dir,y1,y2,y5);
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_md1,0,1,tam_m-1);// signo de mant
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_ms1,0,1,tam_m-2);//
    MAP_S_crea_sub_formato_de_dato(y2,&x_aux,0,1,tam_m-1);// signo de b
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms1,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux_ms1,0);
    MAP_S_crea_sub_formato_de_dato(y2,&x_aux_mr,0,1,0);
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux_er1,0,1,0);
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux_ei1,0,1,0);

    MAP_S_crea_sub_formato_de_dato(y3,&x_aux_er,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y1,&x_aux_ei,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y4,&x_aux_ms,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_md,0,1,0);
    
    // MANTISA
    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    // Mayor
    MAPOLUI_mayor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,y4,y1);
    MAPLO_and(map,spc_dato,spc_dir,y3,y1,y2);

    // EXPONENTE
    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    // Mayor
    MAPOLUI_mayor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x1);
    MAPLO_and(map,spc_dato,spc_dir,x3,x1,x2);
    MAPLO_nor(map,spc_dato,spc_dir,x3,x4,x1);// igualdad exponente (ei)
    // invierte el resultado de los exponentes, para los negativos
    MAP_S_crea_sub_formato_de_dato(x3,&x_aux_ms2,0,1,0);//
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms2,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ms1,&x_aux_ms2,0);
    MAPLO_not(map,spc_dato,spc_dir,x2,x4);
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,x3,x4,x2);

    // procesa todos los resultados
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_er,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ei,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_md,0);// borra
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er1,&x_aux_er,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ei1,&x_aux_ei,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ms1,&x_aux_ms,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_md1,&x_aux_md,0);

    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,&x_aux_ei,&x_aux_mr,&x_aux_er);
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,&x_aux_md,&x_aux_ms,&x_aux_er);
    // Resultado: 'x_aux_er'

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er,&x_aux2,0);
    }
    // restaura escalado
    MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
    MAP_S_escala_auxiliares_5(tam_ant,dto_ant,y1,y2,y3,y4,y5);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a mayor que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_mayor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return MAP_S_mayor_n(a->ep,a,b,q);
}
#endif

#ifndef MAP_S_SR_MENOR_O_IGUAL// menor o igual definida sin SR
/* a menor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_menor_o_igual_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_am,fd_bm,fd_ae,fd_be,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd,
                       *y1,*y2,*y3,*y4,*y5,
                       *x1,*x2,*x3,*x4,*x5,
                       *xi1,*xi2,*xi3,*xi4,*x_desborde;
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   MAP_FORMATO_DE_DATO x_aux_ei, x_aux_er, x_aux_mr, x_aux_ms, x_aux_md,
                       x_aux_ei1,x_aux_er1,x_aux_mr1,x_aux_ms1,x_aux_md1,
                       x_aux_ms2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_m,tam_e,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   xi1=&_xi1; xi2=&_xi2; xi3=&_xi3; xi4=&_xi4;
   
   rr=b->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_b.coma,3,&limita);
     fd_a.tipo=fd_b.tipo;
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
    if(limita){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
    }
    else{
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
    }
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[0];
     x4=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[0];
     x4=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(q->desborde!=NULL){
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(q->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,q,q->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma
    if(fd_a.coma>fd_b.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_b.coma);
    }
    else if(fd_a.coma<fd_b.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_a.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=fd_a.tipo;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);

    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Menor o igual
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUI_menor_o_igual_c1(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2,3);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUI_menor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x1);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }

    // Finaliza desbordamiento
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,q->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo, queda a la izquierda (y)
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_bm.dato_patron,fd_be.dato_patron,fd_bm.tam,fd_be.tam,2,3);
    }
    
    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_SUMA,&fd_am,&fd_bm)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[3];
    x3=msfo->p_ue.aux_der[4];
    x4=msfo->p_ue.aux_der[1];
    x5=msfo->p_ue.aux_der[0];

    if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
    y1=msfo->p_ue.aux_izq[2];
    y2=msfo->p_ue.aux_izq[3];
    y3=msfo->p_ue.aux_izq[4];
    y4=msfo->p_ue.aux_izq[1];
    y5=msfo->p_ue.aux_izq[0];
    
    if(msfo->p_ue.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    // tama§o doble
    xtd=msfo->p_ue.aux_td[0];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=MAP_S_max_tam_2(fd_am.tam,fd_bm.tam);
    tam_e=MAP_S_max_tam_2(fd_ae.tam,fd_be.tam);
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=MAP_S_max_u_tam_2(fd_am.dato_patron,fd_bm.dato_patron);
    dto_e=MAP_S_max_u_tam_2(fd_ae.dato_patron,fd_be.dato_patron);
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux de la mantisa
    MAP_S_escala_auxiliares_4(tam_m,dto_m,y1,y3,y4,y5);// aux de la mantisa
    MAP_S_escala_auxiliares_1(tam_e,dto_e,y2);

    if(a->rr&MAP_S_PUNTO_FLOTANTE){// no hay conversi¢n
     //fd_am->y1,fd_ae->y2,fd_bm->y3,fd_be->y4
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y1,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y1,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
     MAPL_escribe(map,spc_dato,spc_dir,y2,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x2,y2,xtd);

     // dato2 (b)
     MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
    }
    else{
     if(fd_am.dato_patron!=y1->dato_patron){
      // escala 'a'
      MAPOL_copia(map,spc_dato,spc_dir,y1,y5);
      MAPL_escribe(map,spc_dato,spc_dir,y1,0);
      x_aux=*y1;
      x_aux2=*y5;
      MAP_S_escala_auxiliares_2(fd_am.tam,fd_am.dato_patron,&x_aux,&x_aux2);// aux del exponente
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y1,y5,fd_am.tam-1);
     }
     if(fd_ae.dato_patron!=y2->dato_patron){
      // escala 'a'
      MAP_S_escala_auxiliares_1(tam_e,dto_e,y5);
      MAPOL_copia(map,spc_dato,spc_dir,y2,y5);
      MAPL_escribe(map,spc_dato,spc_dir,y2,0);
      x_aux=*y2;
      x_aux2=*y5;
      MAP_S_escala_auxiliares_2(fd_ae.tam,fd_ae.dato_patron,&x_aux,&x_aux2);// aux del exponente
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y2,y5,fd_ae.tam-1);
      MAP_S_escala_auxiliares_1(tam_m,dto_m,y5);
     }
     // dato2 (b)
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
    }
    
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    MAPLUSE_mueve(map,spc_dato,spc_dir,y2,x1,xtd);
    MAP_S_escala_auxiliares_1(tam_m,dto_m,y2);// aux de la mantisa
    MAPOL_copia(map,spc_dato,spc_dir,y3,y2);
    //fd_ae->x1,fd_be->x2
    //fd_am->y1,fd_bm->y2

    //corrige el cero, escribiendo el mÌnimo valor en el exponente
    //corrige el cero de a
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y1,y5,x1,x5,xtd);
    //corrige el cero de b
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y2,y5,x2,x5,xtd);

    // COMPARACI‡N DE SIGNOS
    MAPLO_xor(map,spc_dato,spc_dir,y1,y2,y5);
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_md1,0,1,tam_m-1);// signo de mant
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_ms1,0,1,tam_m-2);//
    MAP_S_crea_sub_formato_de_dato(y1,&x_aux,0,1,tam_m-1);
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms1,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux_ms1,0);
    MAP_S_crea_sub_formato_de_dato(y2,&x_aux_mr,0,1,0);
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux_er1,0,1,0);
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux_ei1,0,1,0);

    MAP_S_crea_sub_formato_de_dato(y3,&x_aux_er,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y1,&x_aux_ei,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y4,&x_aux_ms,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_md,0,1,0);
    
    // MANTISA
    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    // Menor
    MAPOLUI_menor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,y4,y2);

    // EXPONENTE
    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    // Menor
    MAPOLUI_menor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x2);
    MAPLO_nor(map,spc_dato,spc_dir,x3,x4,x1);// igualdad exponente (ei)
    // invierte el resultado de los exponentes, para los negativos
    MAP_S_crea_sub_formato_de_dato(x3,&x_aux_ms2,0,1,0);//
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms2,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ms1,&x_aux_ms2,0);
    MAPLO_not(map,spc_dato,spc_dir,x2,x4);
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,x3,x4,x2);

    // procesa todos los resultados
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_er,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ei,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_md,0);// borra
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er1,&x_aux_er,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ei1,&x_aux_ei,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ms1,&x_aux_ms,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_md1,&x_aux_md,0);

    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,&x_aux_ei,&x_aux_mr,&x_aux_er);
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,&x_aux_md,&x_aux_ms,&x_aux_er);
    // Resultado: 'x_aux_er'

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er,&x_aux2,0);
    }
    // restaura escalado
    MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
    MAP_S_escala_auxiliares_5(tam_ant,dto_ant,y1,y2,y3,y4,y5);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a menor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_menor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return MAP_S_menor_o_igual_n(a->ep,a,b,q);
}
#endif

#ifndef MAP_S_SR_MAYOR_O_IGUAL// mayor o igual definida sin SR
/* a mayor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_mayor_o_igual_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_am,fd_bm,fd_ae,fd_be,fd_q,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd,
                       *y1,*y2,*y3,*y4,*y5,
                       *x1,*x2,*x3,*x4,*x5,
                       *xi1,*xi2,*xi3,*xi4,*x_desborde;
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   MAP_FORMATO_DE_DATO x_aux_ei, x_aux_er, x_aux_mr, x_aux_ms, x_aux_md,
                       x_aux_ei1,x_aux_er1,x_aux_mr1,x_aux_ms1,x_aux_md1,
                       x_aux_ms2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_m,tam_e,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   xi1=&_xi1; xi2=&_xi2; xi3=&_xi3; xi4=&_xi4;
   
   rr=b->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_b.coma,3,&limita);
     fd_a.tipo=fd_b.tipo;
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
    if(limita){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
    }
    else{
    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
    }
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;
 
    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[0];
     x4=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[0];
     x4=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    // desbordamiento
//    if(msfo->clases_de_op&MAP_SC_EDES_){
//     if(q->desborde!=NULL){
//      if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//      else x_desborde=msfo->p_ue.aux_tv[0];
//      // inicializa la detecci¢n de desbordamiento
//      MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//     }
//     else x_desborde=NULL;
//    }
//    else{
//     if(q->desborde!=NULL){
//      MAP_S_calcula_formato_de_dato(ep_p,q,q->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }  else x_desborde=NULL;
//    }
    x_desborde=NULL;

    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
    }
    // borra x2
    MAPL_escribe(map,spc_dato,spc_dir,x2,0);
    if(fd_b.tam<tam){
     // escala tama§o del auxiliar, para contener a 'b'
     x_aux=*x2;
     x_aux.dato_patron=fd_b.dato_patron;
     x_aux.tam=fd_b.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,&x_aux,&(ep_p->fd_mov1));
     // expande el bit de signo, para n£meros negativos
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x2,x3,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_b,x2,&(ep_p->fd_mov1));
    }
    // Ordena la coma
    if(fd_a.coma>fd_b.coma){
     x1->coma=fd_a.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_b.coma);
    }
    else if(fd_a.coma<fd_b.coma){
     x2->coma=fd_b.coma;
     MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x2,x3,fd_a.coma);
    }
    // Transforma tipo de dato
    tipo_de_dato=fd_a.tipo;
    MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_b.tipo,tipo_de_dato,x2,x3,x4,x_desborde);

    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Mayor o igual
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUI_mayor_o_igual_c1(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2,3);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUI_mayor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x1);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,0);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }

    // Finaliza desbordamiento
    if(x_desborde!=NULL){
//     if((&fd_desborde)!=x_desborde)
//      MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,q->desborde,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo, queda a la izquierda (y)
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_bm.dato_patron,fd_be.dato_patron,fd_bm.tam,fd_be.tam,2,3);
    }
    
    pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_SUMA,&fd_am,&fd_bm)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[2];
    x2=msfo->p_ue.aux_der[3];
    x3=msfo->p_ue.aux_der[4];
    x4=msfo->p_ue.aux_der[1];
    x5=msfo->p_ue.aux_der[0];

    if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
    y1=msfo->p_ue.aux_izq[2];
    y2=msfo->p_ue.aux_izq[3];
    y3=msfo->p_ue.aux_izq[4];
    y4=msfo->p_ue.aux_izq[1];
    y5=msfo->p_ue.aux_izq[0];
    
    if(msfo->p_ue.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    // tama§o doble
    xtd=msfo->p_ue.aux_td[0];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=MAP_S_max_tam_2(fd_am.tam,fd_bm.tam);
    tam_e=MAP_S_max_tam_2(fd_ae.tam,fd_be.tam);
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=MAP_S_max_u_tam_2(fd_am.dato_patron,fd_bm.dato_patron);
    dto_e=MAP_S_max_u_tam_2(fd_ae.dato_patron,fd_be.dato_patron);
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux de la mantisa
    MAP_S_escala_auxiliares_4(tam_m,dto_m,y1,y3,y4,y5);// aux de la mantisa
    MAP_S_escala_auxiliares_1(tam_e,dto_e,y2);

    if(a->rr&MAP_S_PUNTO_FLOTANTE){// no hay conversi¢n
     //fd_am->y1,fd_ae->y2,fd_bm->y3,fd_be->y4
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y1,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y1,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
     MAPL_escribe(map,spc_dato,spc_dir,y2,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x2,y2,xtd);

     // dato2 (b)
     MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
    }
    else{
     if(fd_am.dato_patron!=y1->dato_patron){
      // escala 'a'
      MAPOL_copia(map,spc_dato,spc_dir,y1,y5);
      MAPL_escribe(map,spc_dato,spc_dir,y1,0);
      x_aux=*y1;
      x_aux2=*y5;
      MAP_S_escala_auxiliares_2(fd_am.tam,fd_am.dato_patron,&x_aux,&x_aux2);// aux del exponente
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y1,y5,fd_am.tam-1);
     }
     if(fd_ae.dato_patron!=y2->dato_patron){
      // escala 'a'
      MAP_S_escala_auxiliares_1(tam_e,dto_e,y5);
      MAPOL_copia(map,spc_dato,spc_dir,y2,y5);
      MAPL_escribe(map,spc_dato,spc_dir,y2,0);
      x_aux=*y2;
      x_aux2=*y5;
      MAP_S_escala_auxiliares_2(fd_ae.tam,fd_ae.dato_patron,&x_aux,&x_aux2);// aux del exponente
      MAPOL_copia(map,spc_dato,spc_dir,&x_aux2,&x_aux);
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,y2,y5,fd_ae.tam-1);
      MAP_S_escala_auxiliares_1(tam_m,dto_m,y5);
     }
     // dato2 (b)
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_be,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
    }
    
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    MAPLUSE_mueve(map,spc_dato,spc_dir,y2,x1,xtd);
    MAP_S_escala_auxiliares_1(tam_m,dto_m,y2);// aux de la mantisa
    MAPOL_copia(map,spc_dato,spc_dir,y3,y2);
    //fd_ae->x1,fd_be->x2
    //fd_am->y1,fd_bm->y2

    //corrige el cero, escribiendo el mÌnimo valor en el exponente
    //corrige el cero de a
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y1,y5,x1,x5,xtd);
    //corrige el cero de b
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y2,y5,x2,x5,xtd);

    // COMPARACI‡N DE SIGNOS
    MAPLO_xor(map,spc_dato,spc_dir,y1,y2,y5);
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_md1,0,1,tam_m-1);// signo de mant
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_ms1,0,1,tam_m-2);//
    MAP_S_crea_sub_formato_de_dato(y2,&x_aux,0,1,tam_m-1);// signo de b
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms1,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux_ms1,0);
    MAP_S_crea_sub_formato_de_dato(y2,&x_aux_mr,0,1,0);
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux_er1,0,1,0);
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux_ei1,0,1,0);

    MAP_S_crea_sub_formato_de_dato(y3,&x_aux_er,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y1,&x_aux_ei,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y4,&x_aux_ms,0,1,0);
    MAP_S_crea_sub_formato_de_dato(y5,&x_aux_md,0,1,0);
    
    // MANTISA
    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    // Mayor
    MAPOLUI_mayor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,y1,y2,y3,y4,xi1,xi2,xi3,xi4);
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,y4,y2);

    // EXPONENTE
    // Calcula datos inversos, a partir de datos con orden especial
    MAP_S_calcula_datos_inversos(
                     ep_principal->primer_uno,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    MAP_S_carga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    // Mayor
    MAPOLUI_mayor_o_igual_c2(map,spc_dato,spc_dir,xi3,xi4,xi1,xi2);
    // Regresa al orden anterior
    MAP_S_descarga_datos_inversos(
                     map,spc_dato,spc_dir,x1,x2,x3,x4,xi1,xi2,xi3,xi4);
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x4,x2);
    MAPLO_nor(map,spc_dato,spc_dir,x3,x4,x1);// igualdad exponente (ei)
    // invierte el resultado de los exponentes, para los negativos
    MAP_S_crea_sub_formato_de_dato(x3,&x_aux_ms2,0,1,0);//
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms2,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ms1,&x_aux_ms2,0);
    MAPLO_not(map,spc_dato,spc_dir,x2,x4);
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,x3,x4,x2);

    // procesa todos los resultados
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_er,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ei,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_ms,0);// borra
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux_md,0);// borra
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er1,&x_aux_er,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ei1,&x_aux_ei,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_ms1,&x_aux_ms,0);
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_md1,&x_aux_md,0);

    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,&x_aux_ei,&x_aux_mr,&x_aux_er);
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,&x_aux_md,&x_aux_ms,&x_aux_er);
    // Resultado: 'x_aux_er'

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux_er,&x_aux2,0);
    }
    // restaura escalado
    MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
    MAP_S_escala_auxiliares_5(tam_ant,dto_ant,y1,y2,y3,y4,y5);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a mayor o igual que b
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_mayor_o_igual(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return MAP_S_mayor_o_igual_n(a->ep,a,b,q);
}
#endif

#ifndef MAP_S_SR_MAYOR_O_IGUAL_QUE_CERO// mayor o igual que cero definida sin SR
/*
  Ejemplos:
 - Mantisa:............. 8 bits
 - Exponente:........... 4 bits
 
  CERO:        1000 00000000
  + infinito:  0111 00111111
  - infinito:  0111 11000000
int MAPOLUE_si_el_exponente_indica_cero(MAP *map,   // puntero del bloque
        unsigned int spc_dato,      // dato de la distribuci¢n compleja
        unsigned int spc_dir,       // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando
        MAP_FORMATO_DE_DATO *r)     // resultado
- el primer bit de r queda en cero
*/


/* a es positivo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_mayor_o_igual_que_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *a, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_m,tam_e,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
   else ep_p1=q->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_MUEV,&fd_a,&fd_q)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
    // Tipo de dato
    tipo_de_dato=fd_a.tipo;

    // Comparaci¢n
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x1,x2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,tam-1);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    
    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
        ep_p,&pos,MAP_SC_UDER,&fd_am)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[1];
     x2=msfo->p_ue.aux_der[2];
     x3=msfo->p_ue.aux_der[0];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[1];
     x2=msfo->p_ue.aux_izq[2];
     x3=msfo->p_ue.aux_izq[0];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;

    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=fd_am.tam;
    tam_e=fd_ae.tam;
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=fd_am.dato_patron;
    dto_e=fd_ae.dato_patron;
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_3(tam_m,dto_m,x1,x2,x3);// aux de la mantisa

    //fd_am->x1,fd_ae->x2
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x3,&(ep_p->fd_mov1));
    MAP_S_escala_auxiliares_2(tam_e,dto_e,x2,x3);// aux del exponente
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x2,x3,&(ep_p->fd_mov1));

    MAPOLUE_si_el_exponente_indica_cero(map,spc_dato,spc_dir,x2,x3);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x3,x2);
    MAP_S_escala_auxiliares_1(tam_m,dto_m,x3);// aux del exponente
    MAPLO_not(map,spc_dato,spc_dir,x1,x3);
    MAP_S_crea_sub_formato_de_dato(x3,&x_aux2,0,1,tam_m-1);// signo de a
    MAP_S_crea_sub_formato_de_dato(x3,&x_aux,0,1,0);
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,&x_aux,0);
    MAP_S_escala_auxiliares_3(1,0,x1,x2,x3);
    MAPLO_or(map,spc_dato,spc_dir,x3,x2,x1);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x1,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x1,&x_aux2,0);
    }
    // restaura escalado
    MAP_S_escala_auxiliares_3(tam_ant,dto_ant,x1,x2,x3);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a es positivo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_mayor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q)
{
   return MAP_S_mayor_o_igual_que_cero_n(a->ep,a,q);
}
#endif

#ifndef MAP_S_SR_MENOR_O_IGUAL_QUE_CERO// menor o igual que cero definida sin SR
/* a es negativo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_menor_o_igual_que_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *a, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_m,tam_e,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
   else ep_p1=q->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_MUEV,&fd_a,&fd_q)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
    // Tipo de dato
    tipo_de_dato=fd_a.tipo;

    // Comparaci¢n
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     // no genera un n£mero. S¢lo sirve para la comparaci¢n
     MAPOLUE_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,tam-1);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    
    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
        ep_p,&pos,MAP_SC_UDER,&fd_am)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[1];
     x2=msfo->p_ue.aux_der[2];
     x3=msfo->p_ue.aux_der[0];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[1];
     x2=msfo->p_ue.aux_izq[2];
     x3=msfo->p_ue.aux_izq[0];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=fd_am.tam;
    tam_e=fd_ae.tam;
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=fd_am.dato_patron;
    dto_e=fd_ae.dato_patron;
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_3(tam_m,dto_m,x1,x2,x3);// aux de la mantisa

    //fd_am->x1,fd_ae->x2
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x3,&(ep_p->fd_mov1));
    MAP_S_escala_auxiliares_2(tam_e,dto_e,x2,x3);// aux del exponente
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x2,x3,&(ep_p->fd_mov1));

    MAPOLUE_si_el_exponente_indica_cero(map,spc_dato,spc_dir,x2,x3);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x3,x2);
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux2,0,1,tam_m-1);// signo de a
    MAP_S_crea_sub_formato_de_dato(x3,&x_aux,0,1,0);
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,&x_aux,0);
    MAP_S_escala_auxiliares_3(1,0,x1,x2,x3);
    MAPLO_or(map,spc_dato,spc_dir,x3,x2,x1);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x1,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x1,&x_aux2,0);
    }
    // restaura escalado
    MAP_S_escala_auxiliares_3(tam_ant,dto_ant,x1,x2,x3);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a es negativo o cero
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_menor_o_igual_que_cero(MAP_S_DATO *a, MAP_S_DATO *q)
{
   return MAP_S_menor_o_igual_que_cero_n(a->ep,a,q);
}
#endif

#ifndef MAP_S_SR_POSITIVO// positivo definida sin SR
/* a es positivo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_positivo_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_m,tam_e,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p=a->ep;
   else ep_p=q->ep;
   
   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_MUEV,&fd_a,&fd_q)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;
 
    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
    // Tipo de dato
    tipo_de_dato=fd_a.tipo;

    // Comparaci¢n
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
     MAPOLUE_transforma_el_cero_positivo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }
    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x1,x2);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,tam-1);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    
    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
        ep_p,&pos,MAP_SC_UDER,&fd_am)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[1];
     x2=msfo->p_ue.aux_der[2];
     x3=msfo->p_ue.aux_der[0];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[1];
     x2=msfo->p_ue.aux_izq[2];
     x3=msfo->p_ue.aux_izq[0];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=fd_am.tam;
    tam_e=fd_ae.tam;
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=fd_am.dato_patron;
    dto_e=fd_ae.dato_patron;
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_3(tam_m,dto_m,x1,x2,x3);// aux de la mantisa

    //fd_am->x1,fd_ae->x2
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x3,&(ep_p->fd_mov1));
    MAP_S_escala_auxiliares_2(tam_e,dto_e,x2,x3);// aux del exponente
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x2,x3,&(ep_p->fd_mov1));

    MAPOLUE_si_el_exponente_indica_cero(map,spc_dato,spc_dir,x2,x3);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x3,x2);
    MAP_S_escala_auxiliares_1(tam_m,dto_m,x3);// aux del exponente
    MAPLO_not(map,spc_dato,spc_dir,x1,x3);
    MAP_S_crea_sub_formato_de_dato(x3,&x_aux2,0,1,tam_m-1);// signo de a
    MAP_S_crea_sub_formato_de_dato(x3,&x_aux,0,1,0);
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,&x_aux,0);
    MAP_S_escala_auxiliares_3(1,0,x1,x2,x3);

    MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra resultado
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,x2,x1,x3);// si es cero, borra x3

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x3,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x3,&x_aux2,0);
    }
    // restaura escalado
    MAP_S_escala_auxiliares_3(tam_ant,dto_ant,x1,x2,x3);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a es positivo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_positivo(MAP_S_DATO *a, MAP_S_DATO *q)
{
   return MAP_S_positivo_n(a->ep,a,q);
}
#endif

#ifndef MAP_S_SR_NEGATIVO// negativo definida sin SR
/* a es negativo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
 - n: con selecci¢n de nivel
*/
int MAP_S_negativo_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *q)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_q;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_m,tam_e,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
   else ep_p1=q->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   
   rr=a->rr;
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);

    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_MUEV,&fd_a,&fd_q)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[0];
     x2=msfo->p_ue.aux_der[1];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[0];
     x2=msfo->p_ue.aux_izq[1];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // Traslaci¢n de operandos
    tam=ep_p->tam_dato;
    // borra x1
    MAPL_escribe(map,spc_dato,spc_dir,x1,0);
    if(fd_a.tam<tam){
     // escala tama§o del auxiliar, para contener a 'a'
     x_aux=*x1;
     x_aux.dato_patron=fd_a.dato_patron;
     x_aux.tam=fd_a.tam;
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
     // expande el bit de signo
     MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,x_aux.tam-1);
    }
    else{
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov2));
    }
    // Tipo de dato
    tipo_de_dato=fd_a.tipo;

    // Comparaci¢n
    if(tipo_de_dato==MAP_COMPLEMENTO_A_UNO){
     MAPOLUE_transforma_el_cero_negativo_c1(map,spc_dato,spc_dir,x1,x2);
    }
    else if(tipo_de_dato==MAP_COMPLEMENTO_A_DOS){
    }
    else{
     return MAP_S_ERROR_SIN_T;
    }

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,tam-1);
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    
    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
        ep_p,&pos,MAP_SC_UDER,&fd_am)) return MAP_S_ERROR_DE_EO;
#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[1];
     x2=msfo->p_ue.aux_der[2];
     x3=msfo->p_ue.aux_der[0];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<2) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[1];
     x2=msfo->p_ue.aux_izq[2];
     x3=msfo->p_ue.aux_izq[0];
    }
    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
    spc_dir3=spc_dir;
    spc_dir|=spc_dir2;
    
    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=fd_am.tam;
    tam_e=fd_ae.tam;
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=fd_am.dato_patron;
    dto_e=fd_ae.dato_patron;
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_3(tam_m,dto_m,x1,x2,x3);// aux de la mantisa

    //fd_am->x1,fd_ae->x2
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x3,&(ep_p->fd_mov1));
    MAP_S_escala_auxiliares_2(tam_e,dto_e,x2,x3);// aux del exponente
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x2,x3,&(ep_p->fd_mov1));

    MAPOLUE_si_el_exponente_indica_cero(map,spc_dato,spc_dir,x2,x3);

    // Produce resultado de un bit
    MAPLO_not(map,spc_dato,spc_dir,x3,x2);
    MAP_S_crea_sub_formato_de_dato(x1,&x_aux2,0,1,tam_m-1);// signo de a
    MAP_S_crea_sub_formato_de_dato(x3,&x_aux,0,1,0);
    MAPL_escribe(map,spc_dato,spc_dir,&x_aux,0);// borra resultado
    MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,&x_aux,0);
    MAP_S_escala_auxiliares_3(1,0,x1,x2,x3);

    MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra resultado
    MAPOL_copia_cond_uno(map,spc_dato,spc_dir,x2,x1,x3);// si es cero, borra x3

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_q,0);// borra resultado
    if(fd_q.tam==1){
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x3,&fd_q,0);
    }
    else{
     MAP_S_crea_sub_formato_de_dato(&fd_q,&x_aux2,0,1,0);
     MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x3,&x_aux2,0);
    }
    // restaura escalado
    MAP_S_escala_auxiliares_3(tam_ant,dto_ant,x1,x2,x3);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* a es negativo
 Compara dos variables:
 - El resultado queda en q
 - q, posee un bit
*/
int MAP_S_negativo(MAP_S_DATO *a, MAP_S_DATO *q)
{
   return MAP_S_negativo_n(a->ep,a,q);
}
#endif

#ifndef MAP_S_SR_SI_ES_CERO// indicador de cero definida sin SR
/* Si a es cero, escribe uno en el primer bit de r
*/
int MAP_S_si_es_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                       MAP_S_DATO *a, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_r;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_ant;
   int tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return 1;//error
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   if(a->rr&MAP_S_PUNTO_FIJO){
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   }else{
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_a);   
   }
   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   spc_dir3=spc_dir;
//   spc_dir|=spc_dir2;
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[1];
    x2=msfo->p_ue.aux_der[2];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[1];
    x2=msfo->p_ue.aux_izq[2];
   }
   // escala auxiliares
   dto_ant=x1->dato_patron;
   tam_ant=x1->tam;
   MAP_S_escala_auxiliares_2(fd_a.tam,fd_a.dato_patron,x1,x2);

   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_a,x1,x2,&(ep_p->fd_mov1));

   MAPLUE_indica_si_el_dato_no_es_cero(map,spc_dato,spc_dir,x1);
   MAPLO_not(map,spc_dato,spc_dir,x1,x2);

   MAP_S_crea_sub_formato_de_dato(x2,&x_aux,0,1,0);
   MAP_S_crea_sub_formato_de_dato(&fd_r,&x_aux2,0,1,0);
   MAPL_escribe(map,spc_dato,spc_dir,&x_aux2,0);
   MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
   
   // restaura escalado
   MAP_S_escala_auxiliares_2(tam_ant,dto_ant,x1,x2);

   return 0;
}
#endif

#ifndef MAP_S_SR_SI_NO_ES_CERO// negativo definida sin SR
/* Si a no es cero, escribe uno en el primer bit de r
*/
int MAP_S_si_no_es_cero_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_r;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_ant;
   int tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return 1;//error
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   if(a->rr&MAP_S_PUNTO_FIJO){
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   }else{
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_a);   
   }
   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   spc_dir3=spc_dir;
//   spc_dir|=spc_dir2;
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(izq_o_der==MAP_S_FO_DERECHA){
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_der[1];
    x2=msfo->p_ue.aux_der[2];
   }
   else{// MAP_S_FO_IZQUIERDA
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_izq[1];
    x2=msfo->p_ue.aux_izq[2];
   }
   // escala auxiliares
   dto_ant=x1->dato_patron;
   tam_ant=x1->tam;
   MAP_S_escala_auxiliares_2(fd_a.tam,fd_a.dato_patron,x1,x2);

   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_a,x1,x2,&(ep_p->fd_mov1));

   MAPLUE_indica_si_el_dato_no_es_cero(map,spc_dato,spc_dir,x1);

   MAP_S_crea_sub_formato_de_dato(x1,&x_aux,0,1,0);
   MAP_S_crea_sub_formato_de_dato(&fd_r,&x_aux2,0,1,0);
   MAPL_escribe(map,spc_dato,spc_dir,&x_aux2,0);
   MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux,&x_aux2,0);
   
   // restaura escalado
   MAP_S_escala_auxiliares_2(tam_ant,dto_ant,x1,x2);

   return 0;
}
#endif


#ifndef MAP_S_SR_ACTIVA_SR
 int MAP_S_activa_sr(){return 0;}
 int MAP_S_activa_srb(){return 0;}
#endif

#ifndef MAP_S_SR_LOG2
int MAP_S_log2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r){}
#endif

#ifndef MAP_S_SR_LN
int MAP_S_ln_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r){}
#endif

#ifndef MAP_S_SR_LOGX
int MAP_S_logx_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r){}                     
#endif

#ifndef MAP_S_SR_POW
int MAP_S_pow_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r){}                     
#endif

#ifndef MAP_S_SR_POW2
int MAP_S_pow2_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r){}                          
#endif

#ifndef MAP_S_SR_POW10
int MAP_S_pow10_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r){}
#endif

#ifndef MAP_S_SR_COS
int MAP_S_cos_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r){}                          
#endif

#ifndef MAP_S_SR_SIN
int MAP_S_sin_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r){}                          
#endif

#ifndef MAP_S_SR_TAN
int MAP_S_tan_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r){}                          
#endif

#ifndef MAP_S_SR_ACOS
int MAP_S_acos_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r){}                          
#endif

#ifndef MAP_S_SR_ASIN
int MAP_S_asin_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r){}                          
#endif

#ifndef MAP_S_SR_ATAN
int MAP_S_atan_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a, MAP_S_DATO *r){}
#endif


/************* CONTROL DE FLUJO DE PROGRAMA **************/

#ifndef MAP_S_SR_SI_Q_ES_UNO_COPIA// si q es uno copia definida sin SR
/* Si q es uno copia a en b
 - n: con selecci¢n de nivel
*/
int MAP_S_si_q_es_uno_copia_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                              MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_ae,fd_be;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_e,tam_m,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(q,a,b);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_b.coma,2,&limita);
     fd_a.tipo=fd_b.tipo;
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    
    if((fd_a.tam==fd_b.tam)&&(fd_a.tipo==fd_b.tipo)){
     // mueve el dato
     MAPLUSE_mueve_si_q_es_uno(map,spc_dato,spc_dir,&fd_a,&fd_b,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
    }
    else{// if((fd_a.tam!=fd_b.tam)||(fd_a.d->tipo!=fd_b.d->tipo)){
     pos=0;
     izq_o_der=MAP_S_FO_DERECHA;
     if(limita){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
      if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
     }
     else{
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
      if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
     }
     MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
     spc_dir3=spc_dir;
//     spc_dir|=spc_dir2;
     msfo=&(ep_principal->msfo[pos]);
     MAP_S_calcula_msfo(msfo,spc_dir2);
     spc_dir2=0;

     if(izq_o_der==MAP_S_FO_DERECHA){
      if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_der[0];
      x2=msfo->p_ue.aux_der[1];
      x3=msfo->p_ue.aux_der[2];
     }
     else{// MAP_S_FO_IZQUIERDA
      if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_izq[0];
      x2=msfo->p_ue.aux_izq[1];
      x3=msfo->p_ue.aux_izq[2];
     }
     // desbordamiento
//     if(msfo->clases_de_op&MAP_SC_EDES_){
//      if(b->desborde!=NULL){
//       if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//       else x_desborde=msfo->p_ue.aux_tv[0];
//       // inicializa la detecci¢n de desbordamiento
//       MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//      }
//      else x_desborde=NULL;
//     }  else{
//      MAP_S_calcula_formato_de_dato(ep_p,b,b->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }
     x_desborde=NULL;

     // Traslaci¢n de operandos
     tam=ep_p->tam_dato;
     // borra x1
     MAPL_escribe(map,spc_dato,spc_dir,x3,0);
     if(fd_a.tam<tam){
      // escala tama§o del auxiliar, para contener a 'a'
      x_aux=*x3;
      x_aux.dato_patron=fd_a.dato_patron;
      x_aux.tam=fd_a.tam;
      // mueve el dato
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x3,x2,x_aux.tam-1);
     }
     else{
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x3,&(ep_p->fd_mov2));
     }

     // Transforma tipo de dato
     tipo_de_dato=b->d->tipo;
     MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                   fd_a.tipo,tipo_de_dato,x3,x1,x2,x_desborde);

     // No se realiza ninguma operaci¢n

     // Traslaci¢n del resultado
     if(fd_b.tam<tam){
      // escala tama§o del auxiliar, para contener a 'b'
      x_aux=*x3;
      x_aux.dato_patron=fd_b.dato_patron;
      x_aux.tam=fd_b.tam;
      // detecci¢n de error por falta de bits en la salida
      if(x_desborde!=NULL){
       MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
       x_aux2=*x1;
       x_aux2.dato_patron=fd_b.dato_patron;
       x_aux2.tam=fd_b.tam;
       MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
       MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,fd_b.tam-1);

       MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x3,x2);
       MAP_S_crea_sub_formato_de_dato(x2,&x_aux2,0,1,0);
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
      }
      // mueve el dato
      MAPLUSE_mueve_si_q_es_uno(map,spc_dato,spc_dir,&x_aux,&fd_b,&fd_q,
                   &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     }
     else{
      MAPLUSE_mueve_si_q_es_uno(map,spc_dato,spc_dir,x3,&fd_b,&fd_q,
                   &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     }
     // Finaliza desbordamiento
     if(x_desborde!=NULL){
//      if((&fd_desborde)!=x_desborde)
//       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,b->desborde,0);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }

   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_bm.dato_patron,fd_be.dato_patron,fd_bm.tam,fd_be.tam,3,1);
    }
    
    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_BDER_,&fd_am,&fd_bm)) return MAP_S_ERROR_DE_EO;
#endif
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    spc_dir3=spc_dir;
//    spc_dir|=spc_dir2;
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[1];
     x4=msfo->p_ue.aux_der[0];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[1];
     x4=msfo->p_ue.aux_izq[0];
    }
    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=MAP_S_max_tam_2(fd_am.tam,fd_bm.tam);
    tam_e=MAP_S_max_tam_2(fd_ae.tam,fd_be.tam);
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=MAP_S_max_u_tam_2(fd_am.dato_patron,fd_bm.dato_patron);
    dto_e=MAP_S_max_u_tam_2(fd_ae.dato_patron,fd_be.dato_patron);
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_2(tam_m,dto_m,x1,x4);// aux de la mantisa
    MAP_S_escala_auxiliares_2(tam_e,dto_e,x2,x3);// aux del exponente

    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x4,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x2,x3,&(ep_p->fd_mov1));

    // Traslaci¢n del resultado
    if(fd_am.tam<=fd_bm.tam){
     // mueve el dato
     MAPLUSE_mueve_si_q_es_uno(map,spc_dato,spc_dir,x1,&fd_bm,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     MAP_S_escala_auxiliares_1(fd_be.tam,fd_be.dato_patron,x2);// aux del exponente
     MAPLUSE_mueve_si_q_es_uno(map,spc_dato,spc_dir,x2,&fd_be,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
    } else{
     MAP_S_escala_auxiliares_2(tam_m,dto_m,x2,x3);// aux de la mantisa
     MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,x1,x2,x3,x4,
              fd_bm.dato_patron,fd_be.dato_patron,fd_bm.tam);
     MAP_S_escala_auxiliares_1(fd_bm.tam,fd_bm.dato_patron,x1);// aux de la mantisa
     MAPLUSE_mueve_si_q_es_uno(map,spc_dato,spc_dir,x1,&fd_bm,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     MAP_S_escala_auxiliares_1(fd_be.tam,fd_be.dato_patron,x2);// aux del exponente
     MAPLUSE_mueve_si_q_es_uno(map,spc_dato,spc_dir,x2,&fd_be,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
    }
    // restaura escalado
    MAP_S_escala_auxiliares_4(tam_ant,dto_ant,x1,x2,x3,x4);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Si q es uno copia a en b
*/
int MAP_S_si_q_es_uno_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
{
   return MAP_S_si_q_es_uno_copia_n(q->ep,q,a,b);
}
#endif

#ifndef MAP_S_SR_SI_Q_ES_CERO_COPIA// si q es cero copia definida sin SR
/* Si q es cero copia a en b
 - n: con selecci¢n de nivel
*/
int MAP_S_si_q_es_cero_copia_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                               MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_q,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_ae,fd_be;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam,tam_e,tam_m,tam_ant,rr;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(b->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(q->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_3(a,b,q)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=b->ep->nivel){
    if(a->ep->nivel<=q->ep->nivel) ep_p1=a->ep;
    else ep_p1=q->ep;
   }
   else{
    if(b->ep->nivel<=q->ep->nivel) ep_p1=b->ep;
    else ep_p1=q->ep;
   }
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   rr=MAP_S_punto_fijo_o_punto_flotante_3(q,a,b);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_b.coma,2,&limita);
     fd_a.tipo=fd_b.tipo;
    }
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    
    if((fd_a.tam==fd_b.tam)&&(fd_a.tipo==fd_b.tipo)){
     // mueve el dato
     MAPLUSE_mueve_si_q_es_cero(map,spc_dato,spc_dir,&fd_a,&fd_b,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
    }
    else{// if((fd_a.tam!=fd_b.tam)||(fd_a.d->tipo!=fd_b.d->tipo)){
     pos=0;
     izq_o_der=MAP_S_FO_DERECHA;
     if(limita){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
      if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
     }
     else{
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
      if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
#endif
     }
     MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
     spc_dir3=spc_dir;
//     spc_dir|=spc_dir2;
     msfo=&(ep_principal->msfo[pos]);
     MAP_S_calcula_msfo(msfo,spc_dir2);
     spc_dir2=0;

     if(izq_o_der==MAP_S_FO_DERECHA){
      if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_der[0];
      x2=msfo->p_ue.aux_der[1];
      x3=msfo->p_ue.aux_der[2];
     }
     else{// MAP_S_FO_IZQUIERDA
      if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_izq[0];
      x2=msfo->p_ue.aux_izq[1];
      x3=msfo->p_ue.aux_izq[2];
     }
     // desbordamiento
//     if(msfo->clases_de_op&MAP_SC_EDES_){
//      if(b->desborde!=NULL){
//       if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//       else x_desborde=msfo->p_ue.aux_tv[0];
//       // inicializa la detecci¢n de desbordamiento
//       MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//      }
//      else x_desborde=NULL;
//     }  else{
//      MAP_S_calcula_formato_de_dato(ep_p,b,b->desborde,&fd_desborde);
//      x_desborde=&fd_desborde;
//     }
     x_desborde=NULL;

     // Traslaci¢n de operandos
     tam=ep_p->tam_dato;
     // borra x1
     MAPL_escribe(map,spc_dato,spc_dir,x3,0);
     if(fd_a.tam<tam){
      // escala tama§o del auxiliar, para contener a 'a'
      x_aux=*x3;
      x_aux.dato_patron=fd_a.dato_patron;
      x_aux.tam=fd_a.tam;
      // mueve el dato
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov2));
      // expande el bit de signo
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x3,x2,x_aux.tam-1);
     }
     else{
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x3,&(ep_p->fd_mov2));
     }

     // Transforma tipo de dato
     tipo_de_dato=b->d->tipo;
     MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                  fd_a.tipo,tipo_de_dato,x3,x1,x2,x_desborde);

     // No se realiza ninguma operaci¢n

     // Traslaci¢n del resultado
     if(fd_b.tam<tam){
      // escala tama§o del auxiliar, para contener a 'b'
      x_aux=*x3;
      x_aux.dato_patron=fd_b.dato_patron;
      x_aux.tam=fd_b.tam;
      // detecci¢n de error por falta de bits en la salida
      if(x_desborde!=NULL){
       MAPL_escribe(map,spc_dato,spc_dir,x1,0);// borra auxiliar
       x_aux2=*x1;
       x_aux2.dato_patron=fd_b.dato_patron;
       x_aux2.tam=fd_b.tam;
       MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
       MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,fd_b.tam-1);

       MAPOLUE_igual_c2(map,spc_dato,spc_dir,x1,x3,x2);
       MAP_S_crea_sub_formato_de_dato(x2,&x_aux2,0,1,0);
       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
      }
      // mueve el dato
      MAPLUSE_mueve_si_q_es_cero(map,spc_dato,spc_dir,&x_aux,&fd_b,&fd_q,
                   &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     }
     else{
      MAPLUSE_mueve_si_q_es_cero(map,spc_dato,spc_dir,x3,&fd_b,&fd_q,
                   &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     }
     // Finaliza desbordamiento
     if(x_desborde!=NULL){
//      if((&fd_desborde)!=x_desborde)
//       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,b->desborde,0);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }
   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,q,q->d,&fd_q);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    MAP_S_calcula_formato_de_dato(ep_p,b,b->exponente,&fd_be);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_bm.dato_patron,fd_be.dato_patron,fd_bm.tam,fd_be.tam,3,1);
    }
    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_BDER_,&fd_am,&fd_bm)) return MAP_S_ERROR_DE_EO;
#endif
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    spc_dir3=spc_dir;
//    spc_dir|=spc_dir2;
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[2];
     x2=msfo->p_ue.aux_der[3];
     x3=msfo->p_ue.aux_der[1];
     x4=msfo->p_ue.aux_der[0];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[2];
     x2=msfo->p_ue.aux_izq[3];
     x3=msfo->p_ue.aux_izq[1];
     x4=msfo->p_ue.aux_izq[0];
    }
    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=MAP_S_max_tam_2(fd_am.tam,fd_bm.tam);
    tam_e=MAP_S_max_tam_2(fd_ae.tam,fd_be.tam);
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=MAP_S_max_u_tam_2(fd_am.dato_patron,fd_bm.dato_patron);
    dto_e=MAP_S_max_u_tam_2(fd_ae.dato_patron,fd_be.dato_patron);
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_2(tam_m,dto_m,x1,x4);// aux de la mantisa
    MAP_S_escala_auxiliares_2(tam_e,dto_e,x2,x3);// aux del exponente

    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x4,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x2,x3,&(ep_p->fd_mov1));

    // Traslaci¢n del resultado
    if(fd_am.tam<=fd_bm.tam){
     // mueve el dato
     MAPLUSE_mueve_si_q_es_cero(map,spc_dato,spc_dir,x1,&fd_bm,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     MAP_S_escala_auxiliares_1(fd_be.tam,fd_be.dato_patron,x2);// aux del exponente
     MAPLUSE_mueve_si_q_es_cero(map,spc_dato,spc_dir,x2,&fd_be,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
    } else{
     MAP_S_escala_auxiliares_2(tam_m,dto_m,x2,x3);// aux de la mantisa
     MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,x1,x2,x3,x4,
              fd_bm.dato_patron,fd_be.dato_patron,fd_bm.tam);
     MAP_S_escala_auxiliares_1(fd_bm.tam,fd_bm.dato_patron,x1);// aux de la mantisa
     MAPLUSE_mueve_si_q_es_cero(map,spc_dato,spc_dir,x1,&fd_bm,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
     MAP_S_escala_auxiliares_1(fd_be.tam,fd_be.dato_patron,x2);// aux del exponente
     MAPLUSE_mueve_si_q_es_cero(map,spc_dato,spc_dir,x2,&fd_be,&fd_q,
                  &(ep_p->fd_mov1),&(ep_p->fd_mov2));
    }
    // restaura escalado
    MAP_S_escala_auxiliares_4(tam_ant,dto_ant,x1,x2,x3,x4);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Si q es cero copia a en b
*/
int MAP_S_si_q_es_cero_copia(MAP_S_DATO *q, MAP_S_DATO *a, MAP_S_DATO *b)
{
   return MAP_S_si_q_es_cero_copia_n(q->ep,q,a,b);
}
#endif


/* Normaliza
*/
int MAP_S_normaliza_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a)
{
   // Psici¢n y tama§o de operaciones
   int pos;// posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_am,fd_ae;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd1,*xtd2,*xtd3,*xtd4,*xtd5,// auxiliares de tama§o doble
                       *x1,  *x2,  *x3,  *x4,  *x5,  // tama§o normal
                       *y1,  *y2,  *y3,  *y4,  *y5,
                       *x_desborde;                  // de un bit
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3,dto_m,dto_e,dto_ant;
   int tam_m,tam_e,tam_ant;// tama§o m†ximo de la mantisa y el exponente

   if(a->rr&MAP_S_PUNTO_FIJO) return 0;
   
   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=n_ep->nivel) ep_p=a->ep;
   else ep_p=n_ep;

   MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
   MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);

   pos=0;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(
       ep_p,&pos,MAP_SC_SUMA,&fd_am)) return MAP_S_ERROR_DE_EO;
#endif
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
   // tama§o doble
   xtd1=msfo->p_ue.aux_td[1];
   xtd2=msfo->p_ue.aux_td[2];
   xtd3=msfo->p_ue.aux_td[3];
   xtd4=msfo->p_ue.aux_td[4];
   xtd5=msfo->p_ue.aux_td[0];
   // tama§o normal a la derecha
   x1=msfo->p_ue.aux_der[1];
   x2=msfo->p_ue.aux_der[2];
   x3=msfo->p_ue.aux_der[3];
   x4=msfo->p_ue.aux_der[4];
   x5=msfo->p_ue.aux_der[0];
   // tama§o normal a la izquierda
   y1=msfo->p_ue.aux_izq[1];
   y2=msfo->p_ue.aux_izq[2];
   y3=msfo->p_ue.aux_izq[3];
   y4=msfo->p_ue.aux_izq[4];
   y5=msfo->p_ue.aux_izq[0];

   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;

   // obtiene el m†ximo tama§o de la mantisa y el exponente
   tam_m=fd_am.tam;
   tam_e=fd_ae.tam;
   // obtiene el m†ximo dto de la mantisa y el exponente
   dto_m=fd_am.dato_patron;
   dto_e=fd_ae.dato_patron;

   dto_ant=x1->dato_patron;
   tam_ant=x1->tam;
   // escala auxiliares
   MAP_S_escala_auxiliares_5(tam_m,dto_m,y1,y2,y3,y4,y5);// aux de la mantisa
   MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente

   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,y1,y4,&(ep_p->fd_mov1));
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x1,x4,&(ep_p->fd_mov1));
   //MAPL_escribe(map,spc_dato,spc_dir,y2,0);
   //MAPL_escribe(map,spc_dato,spc_dir,x2,0);

   //corrige el cero, escribiendo el mÌnimo valor en el exponente
   //corrige el cero de a
   MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y1,y5,x1,x5,xtd5);
   //corrige el cero de b
   //MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y2,y5,x2,x5,xtd5);

   MAPL_escribe(map,spc_dato,spc_dir,y4,0);
   // normaliza
   x_aux=*y4;
   x_aux.dato_patron=x2->dato_patron;
   x_aux.tam=x2->tam;
   MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,y1,y4,y2,y3);

   // traslada la parte de y4 que contiene al exponente, para restar
   MAPL_escribe(map,spc_dato,spc_dir,x2,0);
   MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,x2,xtd5);
   // resta exponentes
   // el resultado queda en x3.
   // no se genera error en el complemento.
   MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x4,x5,7);
   MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x4,x3,x2,x5);
   MAPOL_copia(map,spc_dato,spc_dir,x3,x1);

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_am,0);// borra resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_ae,0);// borra resultado
   if(tam_m==fd_am.tam){
    MAPLUSE_mueve(map,spc_dato,spc_dir,y1,&fd_am,&(ep_p->fd_mov1));
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x1,&fd_ae,x4,&(ep_p->fd_mov1));
   } else{// (tam_m>fd_am.tam)
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x1,y2,y3,xtd5);

    MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,y1,y2,y3,y4,
             fd_am.dato_patron,fd_ae.dato_patron,fd_am.tam);
    y1->tam=fd_am.tam; y1->dato_patron=fd_am.dato_patron;
    MAPLUSE_mueve(map,spc_dato,spc_dir,y1,&fd_am,&(ep_p->fd_mov1));
    MAP_S_escala_auxiliares_2(tam_e,dto_e,y2,y3);// aux del exponente
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,y2,&fd_ae,y4,&(ep_p->fd_mov1));
   }
   // restaura escalado
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,y1,y2,y3,y4,y5);// aux de la mantisa

   return 0;
}






/********************* ASIGNACI‡N ***********************/

#ifndef MAP_S_SR_COPIA// copia definida sin SR
/* Copia a en r
 - n: con selecci¢n de nivel
*/
int MAP_S_copia_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *r)
{
   // Psici¢n y tama§o de operaciones
   int izq_o_der,// indicador de izquierda o derecha
       limita,
       pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_rm,fd_ae,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO //*y1,*y2,*y3,*y4,
                       *x1,*x2,*x3,*x4,*x_desborde;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int tam,rr;
   unsigned int dto_m,dto_e,dto_ant;
   int tam_m,tam_e,tam_ant;// tama§o m†ximo de la mantisa y el exponente

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;
   if(r->ep==NULL) return MAP_S_ERROR_SIN_D;
#if MAP_S_CONTROL_DE_RELACION_DE_VARIABLES == 1
   if(MAP_S_controla_relacion_de_variables_2(a,r)) return MAP_S_ERROR_DE_RV;
#endif
   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=r->ep->nivel) ep_p1=a->ep;
   else ep_p1=r->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   
   rr=MAP_S_punto_fijo_o_punto_flotante_2(a,r);
   if(rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    limita=0;
    MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);
    if(a->rr&rr){// Punto fijo
     MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    } else{// Punto flotante
     MAP_S_cambia_de_punto_flotante_a_punto_fijo_psr(ep_p,a,&fd_a,fd_r.coma,2,&limita);
     fd_a.tipo=fd_r.tipo;
    }

    if((fd_a.tam==fd_r.tam)&&(fd_a.tipo==fd_r.tipo)&&(fd_a.coma==fd_r.coma)){
     MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
     // mueve el dato
     MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&fd_r,&(ep_p->fd_mov1));
    }
    else{// if((fd_a.tam!=fd_r.tam)||(fd_a.d->tipo!=fd_r.d->tipo)){
     pos=0;
     izq_o_der=MAP_S_FO_DERECHA;
     if(limita){
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
      if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
     }
     else{
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
      if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
#endif
     }
     MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
     spc_dir3=spc_dir;
//     spc_dir|=spc_dir2;
     msfo=&(ep_principal->msfo[pos]);
     MAP_S_calcula_msfo(msfo,spc_dir2);
     spc_dir2=0;
 
     if(izq_o_der==MAP_S_FO_DERECHA){
      if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_der[1];
      x2=msfo->p_ue.aux_der[2];
      x3=msfo->p_ue.aux_der[0];
     }
     else{// MAP_S_FO_IZQUIERDA
      if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
      x1=msfo->p_ue.aux_izq[1];
      x2=msfo->p_ue.aux_izq[2];
      x3=msfo->p_ue.aux_izq[0];
     }
     // desbordamiento
//     if(msfo->clases_de_op&MAP_SC_EDES_){
//      if(r->desborde!=NULL){
//       if(msfo->clases_de_op&MAP_SC_EFLO_) x_desborde=msfo->p_ue.aux_tv[1];
//       else x_desborde=msfo->p_ue.aux_tv[0];
//       // inicializa la detecci¢n de desbordamiento
//       MAPL_escribe(map,spc_dato,spc_dir,x_desborde,0);
//      }
//      else x_desborde=NULL;
//     }
//     else{
//      if(r->desborde!=NULL){
//       MAP_S_calcula_formato_de_dato(ep_p,r,r->desborde,&fd_desborde);
//       x_desborde=&fd_desborde;
//      }  else x_desborde=NULL;
//     }
     x_desborde=NULL;

     // Traslaci¢n de operandos
     tam=ep_p->tam_dato;
     // borra x1
     MAPL_escribe(map,spc_dato,spc_dir,x1,0);
     if(fd_a.tam<tam){
      // escala tama§o del auxiliar, para contener a 'a'
      x_aux=*x1;
      x_aux.dato_patron=fd_a.dato_patron;
      x_aux.tam=fd_a.tam;
      // mueve el dato
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,&x_aux,&(ep_p->fd_mov1));
      // expande el bit de signo, para n£meros negativos
      MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x1,x2,x_aux.tam-1);
     }
     else{
      MAPLUSE_mueve(map,spc_dato,spc_dir,&fd_a,x1,&(ep_p->fd_mov1));
     }

     // Ordena la coma, con relaci¢n al resultado
     if(fd_a.coma!=fd_r.coma){
      x1->coma=fd_a.coma;
      MAP_S_ordena_la_coma(map,spc_dato,spc_dir,x1,x3,fd_r.coma);
     }
     // Transforma tipo de dato
     tipo_de_dato=r->d->tipo;
     MAP_S_transforma_tipo_de_dato(map,spc_dato,spc_dir,
                                   fd_a.tipo,tipo_de_dato,x1,x2,x3,x_desborde);

     // No se realiza ninguma operaci¢n

     // Traslaci¢n del resultado
     MAPL_escribe(map,spc_dato,spc_dir,&fd_r,0);// borra resultado
     if(fd_r.tam<tam){
      // escala tama§o del auxiliar, para contener a 'r'
      x_aux=*x1;
      x_aux.dato_patron=fd_r.dato_patron;
      x_aux.tam=fd_r.tam;
      // detecci¢n de error por falta de bits en la salida
//      if(x_desborde!=NULL){
//       MAPL_escribe(map,spc_dato,spc_dir,x3,0);// borra auxiliar
//       x_aux2=*x3;
//       x_aux2.dato_patron=fd_r.dato_patron;
//       x_aux2.tam=fd_r.tam;
//       MAPOL_copia(map,spc_dato,spc_dir,&x_aux,&x_aux2);
//       MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,x3,x2,fd_r.tam-1);
//
//       MAPOLUE_igual_c2(map,spc_dato,spc_dir,x3,x1,x2);
//       MAP_S_crea_sub_formato_de_dato(x2,&x_aux2,0,1,0);
//       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,&x_aux2,x_desborde,0);
//      }
      // mueve el dato
      MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,&fd_r,&(ep_p->fd_mov1));
     }
     else{
      MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_r,&(ep_p->fd_mov1));
     }
     // Finaliza desbordamiento
     if(x_desborde!=NULL){
//      if((&fd_desborde)!=x_desborde)
//       MAP_copia_dato_de_un_bit(map,spc_dato,spc_dir,x_desborde,r->desborde,0);
     }
    }
    //------------------------ PUNTO FIJO -----------------------------------
   }
   if(rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,r,r->mantisa,&fd_rm);
    MAP_S_calcula_formato_de_dato(ep_p,r,r->exponente,&fd_re);
    if(a->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
     MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    } else{// Punto fijo
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,a,&fd_am,&fd_ae,
          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,2,3);
    }
    
    pos=0;
    izq_o_der=MAP_S_FO_DERECHA;
#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_BDER_,&fd_am,&fd_rm)) return MAP_S_ERROR_DE_EO;
#endif
    MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
    spc_dir3=spc_dir;
//    spc_dir|=spc_dir2;
    msfo=&(ep_principal->msfo[pos]);
    MAP_S_calcula_msfo(msfo,spc_dir2);
    spc_dir2=0;

    if(izq_o_der==MAP_S_FO_DERECHA){
     if(msfo->p_ue.i_aux_der<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_der[1];
     x2=msfo->p_ue.aux_der[2];
     x3=msfo->p_ue.aux_der[3];
     x4=msfo->p_ue.aux_der[0];
    }
    else{// MAP_S_FO_IZQUIERDA
     if(msfo->p_ue.i_aux_izq<4) return MAP_S_ERROR_SIN_D;
     x1=msfo->p_ue.aux_izq[1];
     x2=msfo->p_ue.aux_izq[2];
     x3=msfo->p_ue.aux_izq[3];
     x4=msfo->p_ue.aux_izq[0];
    }
    // obtiene el m†ximo tama§o de la mantisa y el exponente
    tam_m=MAP_S_max_tam_2(fd_am.tam,fd_rm.tam);
    tam_e=MAP_S_max_tam_2(fd_ae.tam,fd_re.tam);
    // obtiene el m†ximo dto de la mantisa y el exponente
    dto_m=MAP_S_max_u_tam_2(fd_am.dato_patron,fd_rm.dato_patron);
    dto_e=MAP_S_max_u_tam_2(fd_ae.dato_patron,fd_re.dato_patron);
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;    
    MAP_S_escala_auxiliares_2(tam_m,dto_m,x1,x3);// aux de la mantisa 

    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_am,x1,x3,&(ep_p->fd_mov1));
    MAP_S_escala_auxiliares_2(tam_e,dto_e,x2,x3);// aux del exponente
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_ae,x2,x3,&(ep_principal->fd_mov1));

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_rm,0);// borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_re,0);// borra resultado
    if(fd_am.tam<=fd_rm.tam){
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_rm,&(ep_p->fd_mov1));
     MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x2,&fd_re,x3,&(ep_p->fd_mov1));
    } else{
     MAP_S_escala_auxiliares_2(tam_m,dto_m,x2,x3);// aux de la mantisa
     MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,x1,x2,x3,x4,
              fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam);
     x1->tam=fd_rm.tam; x1->dato_patron=fd_rm.dato_patron;
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_rm,&(ep_p->fd_mov1));
     MAP_S_escala_auxiliares_2(tam_e,dto_e,x2,x3);// aux del exponente
     MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,x2,&fd_re,x3,&(ep_p->fd_mov1));
    }
    // restaura escalado
    MAP_S_escala_auxiliares_4(tam_ant,dto_ant,x1,x2,x3,x4);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Copia a en r */
int MAP_S_copia(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return MAP_S_copia_n(a->ep,a,r);
}
#endif

#ifndef MAP_S_SR_ASIG_ENT_32// asigna entero de 32 bits definida sin SR
/* Asigna entero de 32 bits
 - n: con selecci¢n de nivel
*/
int MAP_S_asig_ent_32_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                        MAP_S_DATO *a, int numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_desborde;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
//    if(a->desborde!=NULL)
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
    // Proceso
    MAP_asigna_entero32(ep_principal->map,spc_dato,spc_dir,&fd_a,numero);
//    if(a->desborde!=NULL)
//      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
//    if(a->f_error!=NULL)
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->f_error,&fd_desborde);
    // Proceso
    MAP_flot_d_asigna(ep_principal->map,spc_dato,spc_dato,spc_dir,spc_dir,
                      &fd_ae,&fd_am,(double)numero);
//    if(a->f_error!=NULL)
//      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }
   
   return 0;
}

/* Asigna entero de 32 bits */
int MAP_S_asig_ent_32(MAP_S_DATO *a, int numero)
{
   return MAP_S_asig_ent_32_n(a->ep,a,numero);
}
#endif

#ifndef MAP_S_SR_ASIG_ENT_64// asigna entero de 64 bits definida sin SR
/* Asigna entero de 64 bits
 - n: con selecci¢n de nivel
*/
int MAP_S_asig_ent_64_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                        MAP_S_DATO *a, long long int numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_desborde;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
//    if(a->desborde!=NULL)
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
    // Proceso
    MAP_asigna_entero64(ep_principal->map,spc_dato,spc_dir,&fd_a,numero);
//    if(a->desborde!=NULL)
//      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
//    if(a->f_error!=NULL)
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->f_error,&fd_desborde);
    // Proceso
    MAP_flot_d_asigna(ep_principal->map,spc_dato,spc_dato,spc_dir,spc_dir,
                      &fd_ae,&fd_am,(double)numero);
//    if(a->f_error!=NULL)
//      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }

   return 0;
}

/* Asigna entero de 64 bits */
int MAP_S_asig_ent_64(MAP_S_DATO *a, long long int numero)
{
   return MAP_S_asig_ent_64_n(a->ep,a,numero);
}
#endif

#ifndef MAP_S_SR_ASIG_ENT// asigna entero definida sin SR
/* Asigna entero de 64 bits
 - n: con selecci¢n de nivel
*/
int MAP_S_asig_ent_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, long long int numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_desborde,fd_q;
   unsigned int spc_dato,spc_dir;
   MAP_S_DATO sub_e,sub_m,sub_q;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
//    if(a->desborde!=NULL)
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
    // Proceso
    MAP_asigna_entero64(ep_principal->map,spc_dato,spc_dir,&fd_a,numero);
//    if(a->desborde!=NULL)
//      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
//    if(a->f_error!=NULL)
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->f_error,&fd_desborde);
    if(numero==1){
     MAP_S_define_sub_var_q(a,&sub_q,fd_am.tam-3);
     MAP_S_calcula_formato_de_dato(ep_p,&sub_q,sub_q.d,&fd_q);
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_am,0);
     MAP_asigna_entero64(ep_principal->map,spc_dato,spc_dir,&fd_ae,-(fd_am.tam-3));
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_q,1);
    }
    else if(numero==2){
     MAP_S_define_sub_var_q(a,&sub_q,fd_am.tam-3);
     MAP_S_calcula_formato_de_dato(ep_p,&sub_q,sub_q.d,&fd_q);
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_am,0);
     MAP_asigna_entero64(ep_principal->map,spc_dato,spc_dir,&fd_ae,-(fd_am.tam-4));
     MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_q,1);
    }
    else{
     // Proceso
     //MAP_flot_d_asigna(ep_principal->map,spc_dato,spc_dato,spc_dir,spc_dir,
     //                 &(a->e),&(a->m),(double)numero);
     // Proceso
     MAP_flot_d_asigna(ep_principal->map,spc_dato,spc_dato,spc_dir,spc_dir,
                      &fd_ae,&fd_am,(double)numero);
    }
//    if(a->f_error!=NULL)
//      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }

   return 0;
}

/* Asigna entero de 64 bits */
int MAP_S_asig_ent(MAP_S_DATO *a, long long int numero)
{
   return MAP_S_asig_ent_n(a->ep,a,numero);
}
#endif

#ifndef MAP_S_SR_ASIG_FLOT// asigna flotante definida sin SR
/* Asigna flotante de 128 bits
 - n: con selecci¢n de nivel
*/
int MAP_S_asig_flot_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                      MAP_S_DATO *a, long double numero)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae,fd_desborde;
   unsigned int spc_dato,spc_dir;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
//    if(a->desborde!=NULL)
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->desborde,&fd_desborde);
    // Proceso
    MAP_asigna_flotante128(ep_principal->map,spc_dato,spc_dir,&fd_a,numero);
//    if(a->desborde!=NULL)
//      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
//    if(a->f_error!=NULL)
//      MAP_S_calcula_formato_de_dato(ep_p,a,a->f_error,&fd_desborde);
    // Proceso
    MAP_flot_d_asigna(ep_principal->map,spc_dato,spc_dato,spc_dir,spc_dir,
                      &fd_ae,&fd_am,(double)numero);
//    if(a->f_error!=NULL)
//      MAPL_escribe(ep_principal->map,spc_dato,spc_dir,&fd_desborde,0);
   }

   return 0;
}

/* Asigna flotante de 128 bits */
int MAP_S_asig_flot(MAP_S_DATO *a, long double numero)
{
   return MAP_S_asig_flot_n(a->ep,a,numero);
}
#endif


/********************* PROCESO EN SERIE ***********************/

#ifndef MAP_S_SR_ASIG_FLOT_SERIE// asigna flotante en serie definida sin SR
/* Asigna flotante de 128 bits, en serie.
  El °ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
 - n: con selecci¢n de nivel
*/
int MAP_S_asig_flot_serie_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                            MAP_S_DATO *a, long double numero, int indice)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae;
   unsigned int spc_dir;
   int i;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_dir_de_distribucion_compleja(ep_p,ep_principal,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    // Proceso
    MAP_asigna_flotante128_en_serie(ep_principal->map,indice,spc_dir,&fd_a,numero);
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    // Proceso
    MAP_flot_d_asigna_en_serie(ep_principal->map,indice,spc_dir,spc_dir,
                               &fd_ae,&fd_am,(double)numero);
   }

   return 0;
}

/* Asigna flotante de 128 bits, en serie.
  El °ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
*/
int MAP_S_asig_flot_serie(MAP_S_DATO *a, long double numero, int indice)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   return MAP_S_asig_flot_serie_n(ep_principal,a,numero,indice);
}
#endif

#ifndef MAP_S_SR_LEE_FLOT_SERIE// lee flotante en serie definida sin SR
/* Lee flotante de 128 bits, en serie.
  El °ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
 - n: con selecci¢n de nivel
*/
long double MAP_S_lee_flot_serie_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                   MAP_S_DATO *a, int indice)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO fd_a,fd_am,fd_ae;
   unsigned int spc_dir,dir2;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   ep_p1=a->ep;
   if(ep_p1->nivel<=n_ep->nivel) ep_p=ep_p1;
   else ep_p=n_ep;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_dir_de_distribucion_compleja(ep_p,ep_principal,&spc_dir);

   if(a->rr&MAP_S_PUNTO_FIJO){
    //------------------------ PUNTO FIJO -----------------------------------
    //------------------------ PUNTO FIJO -----------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
    // Proceso
    return MAP_lee_flotante128_en_serie(ep_principal->map,indice,spc_dir,&fd_a);
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    //------------------------ PUNTO FLOTANTE -------------------------------
    //------------------------ PUNTO FLOTANTE -------------------------------
    MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_ae);
    MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_am);
    // Proceso
    return MAP_flot_d_lee_en_serie(ep_principal->map,indice,spc_dir,spc_dir,
                                   &fd_ae,&fd_am);
   }
}

/* Lee flotante de 128 bits, en serie.
  El °ndice sirve para seleccionar un elemento del arreglo principal,
 indicado por 'MAP'.
*/
long double MAP_S_lee_flot_serie(MAP_S_DATO *a, int indice)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);
   return MAP_S_lee_flot_serie_n(ep_principal,a,indice);
}
#endif


/*-----------------------------------------------------------
     Entrada y salida por celdas 

             c3                c2           c1
     XXXXXXXXXXXXXXXXXXX | XXXXXXXXXXX XXXXXXXXXXX  0
     XXXXXXXXXXXXXXXXXXX | XXXXXXXXXXX XXXXXXXXXXX  1
     XXXXXXXXXXXXXXXXXXX | AAAAAAAAAAA XXXXXXXXXXX  2
     XXXXXXXXXXXXXXXXXXX | AAAAAAAAAAA XXXXXXXXXXX  3
     XXXXXXXXXXXXXXXXXXX | AAAAAAAAAAA XXXXXXXXXXX  4
     YYYYYYYYYYYYYYYYYYY | YYYYYYYYYYY SSSSSSSSSSS  5
     YYYYYYYYYYYYYYYYYYY | YYYYYYYYYYY SSSSSSSSSSS  6
     YYYYYYYYYYYYYYYYYYY | YYYYYYYYYYY SSSSSSSSSSS  7
 
     X: ubicaciÛn de los auxiliares disponibles
     S: auxiliares adicionales
     A: resguardo de los datos que estaban en S
     Y: su contenido no se modifica

PROCESO DE ENTRADA:
 El proceso se divide en varias etapas:
  1- Comienzo, guarda la informaciÛn que se en cuentra 
    en S en la posiciÛn A.
  2- Escribir celdas, empezando de la posiciÛn n-1 en caso de
    escribir n celdas, hasta la posiciÛn cero.
  3- Borrar el auxiliar (0, c3).
  4- Trasladar el contenido de la primer celda a la 
    posiciÛn (0, c3).
  5- Desplazar los ocho auxiliares de c1 un bit a la derecha.
  6- Desplazar el auxiliar (0, c3) ocho bits a la izquierda.
  7- Repetir los pasos 5 y 6, tantas veces como celdas tenga 
    el dato a escribir.
  8- Escalar y trasladar el contenido de (0, c3) a la variable
    correspondiente.
  9- Restaurar el contenido de A en la posiciÛn S  
 DivisiÛn del proceso por funciones:
  comienzo 
  escribe_celdas
  ordena_para_la_entrada
  restaura
   
PROCESO DE SALIDA:
 El proceso tambiÈn se divide en varias etapas:
  1- Comienzo, guarda la informaciÛn que se en cuentra 
    en S en la posiciÛn A.
  2- Trasladar y escala el contenido de una variable al 
    auxiliar (0, c3).
  3- Trasladar los primeros ocho bits del aux (0, c3) a la 
    primer celda.
  4- Desplazar los ocho auxiliares de c1 un bit a la izquierda.
  5- Desplazar el auxiliar (0, c3) ocho bits a la derecha.
  6- Repetir los pasos 4 y 5, tantas veces como celdas tenga 
    el dato a leer.   
  7- Leer celdas, empezando de la posiciÛn n-1 en caso de
    escribir n celdas, hasta la posiciÛn cero.
  8- Restaurar el contenido de A en la posiciÛn S  
 DivisiÛn del proceso por funciones:
  comienzo, es el mismo de la entrada 
  ordena_para_la_salida
  lee_celdas
  restaura, es el mismo de la entrada
 
TENER EN CUENTA:
 - Siempre que halla una funciÛn Comienzo tiene que haber una 
   funciÛn Restaura.
 - La funciÛn Comienzo se inicia solamente con un indicador 
   de nivel, y tiene que ser el mismo que en la funciÛn Restaura.
 - Las ˙nicas operaciones admitidas entre Comienzo y Restaura
   son las de Escribe_celdas, Lee_celdas, Ordena_para_la_entrada y
   Ordena_para_la_salida.
 
-------------------------------------------------------------*/
/* Comienzo, para la entrada y salida por celda

eysc: entrada y salida por celda
*/
int MAP_S_eysc_comienzo_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,int activa_pos,int *_pos)
{
   int pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x3,*x4,*x5;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;

   if(activa_pos){//pasa una vez
    pos=0;
    *_pos=pos;//para poder redefinir la b˙squeda de pos
   }else{
    pos=*_pos;
   }
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   map=ep_principal->map;

   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   x3=msfo->p_ue.aux_der[2];
   x4=msfo->p_ue.aux_der[3];
   x5=msfo->p_ue.aux_der[4];
   
   MAPUE_entrada_y_salida_por_celda_comienzo(map,spc_dato,spc_dir,x3,x4,x5);

   return 0;
}

/* Restaura, para la entrada y salida por celda

eysc: entrada y salida por celda
*/
int MAP_S_eysc_restaura_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,int pos)
{
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x3,*x4,*x5;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   map=ep_principal->map;

   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   x3=msfo->p_ue.aux_der[2];
   x4=msfo->p_ue.aux_der[3];
   x5=msfo->p_ue.aux_der[4];
   
   MAPUE_entrada_y_salida_por_celda_restaura(map,spc_dato,spc_dir,x3,x4,x5);

   return 0;
}

/* Ordena para la salida.
Actualiza los valores para poder leerlos por celda.
*/
int MAP_S_eysc_ordena_para_la_salida_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                       int n_celdas,int ind_y,int pos)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x5, *y1;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   x1=msfo->p_ue.aux_der[0];

   if(msfo->p_ue.i_aux_izq<6) return MAP_S_ERROR_SIN_D;
   if((ind_y<0)||(ind_y>3)) return MAP_S_ERROR_SIN_D;
   y1=msfo->p_ue.aux_izq[ind_y+2];

   MAPUE_entrada_y_salida_por_celda_ordena_para_la_salida(map,spc_dato,spc_dir,y1,x1,n_celdas);

   return 0;
}

/* Ordena para la entrada.
Actualiza los valores una vez escritos por celda.
*/
int MAP_S_eysc_ordena_para_la_entrada_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,
                                       int n_celdas,int ind_y,int pos)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x5, *y1;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   x1=msfo->p_ue.aux_der[0];

   if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
   if((ind_y<0)||(ind_y>3)) return MAP_S_ERROR_SIN_D;
   y1=msfo->p_ue.aux_izq[ind_y+2];

   MAPUE_entrada_y_salida_por_celda_ordena_para_la_entrada(map,spc_dato,spc_dir,y1,x1,n_celdas);
   
   return 0;
}



/* Primer funcion
Si exponente es 1 procesa el exponente, de lo contrario procesa la mantisa
para flotantes.
activa_pos: es para saber si ya se buscÛ pos
*/
int MAP_S_eysc_extrae_var_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                            MAP_S_DATO *a,int ind_y,int exp,
                            int activa_pos,int *_pos)
{
   int pos;      // posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x5, *y1,*y2;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int n_celdas;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=n_ep->nivel) ep_p=a->ep;
   else ep_p=n_ep;
   
   if(a->rr&MAP_S_PUNTO_FIJO) MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   else{
    if(exp)                   MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_a);
    else                      MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_a);
   }

   if(activa_pos){//pasa una vez
    pos=0;
    *_pos=pos;//para poder redefinir la b˙squeda de pos
   }else{
    pos=*_pos;
   }
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   x1=msfo->p_ue.aux_der[0];

   if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
   if((ind_y<0)||(ind_y>3)) return MAP_S_ERROR_SIN_D;
   y1=msfo->p_ue.aux_izq[ind_y+2];
   y2=msfo->p_ue.aux_izq[1];

   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,spc_dir3,spc_dir2,&fd_a,y1,y2,&(ep_p->fd_mov1));

   return 0;
}

/* Ultima funcion
Actualiza los valores una vez escritos por celda.
Si exponente es 1 procesa el exponente, de lo contrario procesa la mantisa
para flotantes.
*/
int MAP_S_eysc_ingresa_var_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                             MAP_S_DATO *a,int ind_y,int exp,int pos)
{
   MAP_FORMATO_DE_DATO fd_a;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *x1,*x2,*x3,*x4,*x5, *y1,*y2;
   unsigned int spc_dato,spc_dir,spc_dir2,spc_dir3;
   int n_celdas;

   if(a->ep==NULL) return MAP_S_ERROR_SIN_D;

   // Busca el elemento de procesamiento donde se realiza la operaci¢n
   if(a->ep->nivel<=n_ep->nivel) ep_p=a->ep;
   else ep_p=n_ep;
   
   if(a->rr&MAP_S_PUNTO_FIJO) MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   else{
    if(exp)                   MAP_S_calcula_formato_de_dato(ep_p,a,a->exponente,&fd_a);
    else                      MAP_S_calcula_formato_de_dato(ep_p,a,a->mantisa,&fd_a);
   }

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   MAP_S_calcula_distribucion_compleja_pos_y_dir(ep_principal,&pos,&spc_dir2);
   msfo=&(ep_principal->msfo[pos]);
   MAP_S_calcula_msfo(msfo,spc_dir2);
   spc_dir2=0;

   map=ep_principal->map;               
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
   spc_dir3=spc_dir;
   spc_dir|=spc_dir2;
   
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   x1=msfo->p_ue.aux_der[0];

   if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
   if((ind_y<0)||(ind_y>3)) return MAP_S_ERROR_SIN_D;
   y1=msfo->p_ue.aux_izq[ind_y+2];
   y2=msfo->p_ue.aux_izq[1];

   //MAPL_escribe(map,spc_dato,spc_dir,&fd_a,0);// borra resultado
   MAP_S_escala_y_traslada(map,spc_dato,spc_dir,spc_dir3,spc_dir2,y1,&fd_a,y2,&(ep_p->fd_mov1));

   return 0;
}

#endif




