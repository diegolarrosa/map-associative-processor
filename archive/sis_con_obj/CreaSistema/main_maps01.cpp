/*
  Sistema en c++ para el manejo de la librería "MAPS"

  FECHA: 24-08-2008
  CREADOR: DIEGO GERARDO LARROSA
*/

#include "map/spampa/spampa.h"


int imprime_formato_de_dato(MAP_FORMATO_DE_DATO *fd)
{

   printf("\n FORMATO DE DATO:");
   printf("\n dato_patron: %d",fd->dato_patron);
   printf("\n dir_patron:  %d",fd->dir_patron);
   printf("\n tam:         %d",fd->tam);
   //printf("\n coma:        %d",fd->coma);
}

int _MAPLUSE_mueve(MAP *map,      // puntero del bloque
        unsigned int spc_dato,   // dato de la distribuci¢n compleja
        unsigned int _spc_dir,   // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,  // dato a copiar
        MAP_FORMATO_DE_DATO *b,  // dato a escribir
        MAP_FORMATO_DE_DATO *x1) // auxiliar
{
   int j;
   unsigned int   m1,  m2,  m3;
   unsigned int dto1,dto2,dto3;
   unsigned int dir1,dir2,dir3;
   int salto;
   unsigned int dto,dir,dir_suma1,dir_suma2,dto_suma;
   unsigned int dir_aux,dto_aux;
   unsigned int primer_uno,mascara_primer_uno;
   int n_desplazamiento;
   unsigned int spc_dir=_spc_dir;

#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;//L
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_PROC|MAP_ERR_FD_NO_LINEAL;

   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_PROC|MAP_ERR_FD_NO_UNIFORME;
#endif
   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto3=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir3=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto3);
   mascara_primer_uno=primer_uno-1;

//#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
printf("pasa__ ");
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3;

   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto3,spc_dir|dir3)) return MAP_ERR_PROC|MAP_ERR_SP_UBICACION_E;
   //separaci¢n
   if(dto1&1) return MAP_ERR_PROC|MAP_ERR_SP_SIN_SEPARACION;
//   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;
//   if(primer_uno!=MAPU_primer_uno_de_dato(dto3)) return MAP_ERR_PROC|MAP_ERR_SP_S_DISTINTO;

   if(dto1!=dto2) return MAP_ERR_PROC|MAP_ERR_SP_DISTINTO;
   //x1 tiene que abarcar a 'a' y a 'b'
   if(((dto1|dir1)&(~mascara_primer_uno))>dto3) return 34;//MAP_ERR_PROC|MAP_ERR_SP_OTRO;//error
   if(((dto2|dir2)&(~mascara_primer_uno))>dto3) return MAP_ERR_PROC|MAP_ERR_SP_OTRO;//error
//#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   if(m1==m2){
    if(dir1==dir2) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1==m3){
    if((dir1&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2==m3){
    if((dir2&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_PROC|MAP_ERR_SP_SUPERPOSICION;
   }
#endif
   dto=spc_dato|dto3;
   dir=spc_dir|dir3;

   ///////////////////////////////////////////////////////////
   // COMIENZO
   ///////////////////////////////////////////////////////////
   //       a,   b,  x1
   //int   m1,  m2,  m3
   dto_suma=spc_dato|dto1;
   if((dir1&(~mascara_primer_uno))==(dir2&(~mascara_primer_uno))){
    //no hace falta un desplazamiento
    dir_suma1=spc_dir|dir1;
    dir_suma2=spc_dir|dir2;

    _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma1);
    if(dir1>dir2){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma1,dir_suma2,dto_suma,primer_uno);
     _F_MAP(map,3,salto,m2,m2,dto_suma,dir_suma2);
    }
    else if(dir1<dir2){
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma1,dir_suma2,dto_suma,primer_uno);
     _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma2);
    }
    else{
     _F_MAP(map,1,0,m2,m2,dto_suma,dir_suma2);
    }
   }
   else{// con desplazamiento
    dir_suma1=spc_dir|dir1;
    dir_aux=dir1&(~mascara_primer_uno);
    dir_suma2=spc_dir|dir_aux;

    //borra x1
    _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma2);
    _F_MAP(map,1,0, 0,m3,dto_suma,dir_suma2);
    //copia 'a' en x1
    _F_MAP(map,0,0,m1,m1,dto_suma,dir_suma1);
    if((dir1&mascara_primer_uno)>0){
     salto=MAP_recorrido_con_salto_descendente(
                map,dir_suma1,dir_suma2,dto_suma,primer_uno);
     _F_MAP(map,3,salto,m3,m3,dto_suma,dir_suma2);
    }
    else{
     _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma2);
    }
    j=indice_de_desplazamiento(primer_uno);
    n_desplazamiento=
                 (dir1&(~mascara_primer_uno))-(dir2&(~mascara_primer_uno));
    if(n_desplazamiento<0) n_desplazamiento=-n_desplazamiento;//positivo
    n_desplazamiento>>=j;
    //desplazamiento tipo copia, de x1
    if((dir1&(~mascara_primer_uno))>(dir2&(~mascara_primer_uno))){
     //a la derecha
     MAPLUSE_desplazamiento_a_la_derecha_copia_cdym(
              map,spc_dato,dto3,dir,m3,n_desplazamiento);
    }
    else{//a la izquierda
     MAPLUSE_desplazamiento_a_la_izquierda_copia_cdym(
              map,spc_dato,dto3,dir,m3,n_desplazamiento);
    }
    dir_suma1=spc_dir|dir2;
    //copia 'x1' en b
    dir_aux=dir2&(~mascara_primer_uno);
    dir_suma2=spc_dir|dir_aux;
    
    _F_MAP(map,0,0,m3,m3,dto_suma,dir_suma2);
    if((dir2&mascara_primer_uno)>0){
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma2,dir_suma1,dto_suma,primer_uno);
     _F_MAP(map,7,salto,m2,m2,dto_suma,dir_suma1);
    }
    else{
     _F_MAP(map,1,0,m2,m2,dto_suma,dir_suma1);
    }
   }

   return 0;
}






int _MAP_S_traslada_y_escala(
                MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                MAP_FORMATO_DE_DATO *fd_salida,
                MAP_FORMATO_DE_DATO *fd_destino,
                MAP_FORMATO_DE_DATO *x,
                MAP_FORMATO_DE_DATO *fd_mov)
{
   MAP_FORMATO_DE_DATO x_aux;
   int i;

   // borra fd_destino
   MAPL_escribe(map,spc_dato,spc_dir,fd_destino,0);
   if(fd_salida->tam<fd_destino->tam){
printf(" Pasa01 ");   
    // escala tama¤o del auxiliar, para contener a 'fd_salida'
    x_aux=*fd_destino;
    x_aux.dato_patron=fd_salida->dato_patron;
    x_aux.tam=fd_salida->tam;
    // mueve el dato
    i=_MAPLUSE_mueve(map,spc_dato,spc_dir,fd_salida,&x_aux,fd_mov);
printf(" i:%d, ",i);    
    // expande el bit de signo
    MAPOLUE_expande_el_bit_de_signo(map,spc_dato,spc_dir,fd_destino,x,x_aux.tam-1);
   }
   else if(fd_salida->tam>fd_destino->tam){
printf(" Pasa02 ");   
    // escala tama¤o del auxiliar, para contener a 'fd_destino'
    x_aux=*fd_salida;
    x_aux.dato_patron=fd_destino->dato_patron;
    x_aux.tam=fd_destino->tam;
    // mueve el dato
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_aux,fd_destino,fd_mov);
   }
   else{
printf(" Pasa03 ");   
    MAPLUSE_mueve(map,spc_dato,spc_dir,fd_salida,fd_destino,fd_mov);
   }

   return 0;
}



/* Para operaciones de tama¤o normal */
int MAP_S_busca_ubicacion_de_formato_de_operacion_01(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                 // tipo de operaci¢n izquierda
          MAP_FORMATO_DE_DATO *fd1)              // formato de dato 1
{
   int i_asc,// ¡ndice ascendente, suma 1
       i_des;// ¡ndice descendente, resta 1
   int inicial;// posici¢n del dato 1
   int n_msfo;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;

   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   n_msfo=ep_principal->n_msfo;
   // primer ¡ndice
   inicial=fd1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   inicial>>=ep_p->desp_tam_operacion;
   if((inicial<0)||(inicial>=n_msfo)) return 1;
   // busca el primero
   if((ep_principal->msfo[inicial].clases_de_op&t_op)==t_op){
    *pos=inicial;
    return 0;
   }
   // b£squeda radial
   for(i_asc=inicial+1,i_des=inicial-1;
       (i_asc<n_msfo)||(i_des>=0);i_asc++,i_des--){
    if(i_asc<n_msfo){
     if((ep_principal->msfo[i_asc].clases_de_op&t_op)==t_op){
      *pos=i_asc;
      return 0;
     }
    }
    if(i_des>=0){
     if((ep_principal->msfo[i_des].clases_de_op&t_op)==t_op){
      *pos=i_des;
      return 0;
     }
    }
   }
   
   return 1;
}


/* Funci¢n que sirve para buscar una ubicaci¢n para realizar las distintas
 operaciones de tama¤o normal, para tres */
int MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                     // tipo de operaci¢n
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2,              // formato de dato 2
          MAP_FORMATO_DE_DATO *fd3)              // formato de dato 3
{
//#if MAP_S_CONTROL_DE_UFO == MAP_S_ALGORITMO_POR_PRIMER_FD
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd1)) return 1;
//#endif

   return 0;
}


int MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p, // elemento de procesamiento
          int *pos,                              // dato de posici¢n
          unsigned int t_op,                     // tipo de operaci¢n
          MAP_FORMATO_DE_DATO *fd1,              // formato de dato 1
          MAP_FORMATO_DE_DATO *fd2)              // formato de dato 2
{
//#if MAP_S_CONTROL_DE_UFO == MAP_S_ALGORITMO_POR_PRIMER_FD
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_01(ep_p,pos,t_op,fd1)) return 1;
//#endif

   return 0;
}



int _MAP_S_copia_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *r)
{
   // Psici¢n y tama¤o de operaciones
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
   unsigned int spc_dato,spc_dir;
   int tam,rr;
   unsigned int dto_m,dto_e,dto_ant;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
      if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
//#endif
     }
     else{
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
      if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
//#endif
     }
printf("copia:%d ",pos);
     msfo=&(ep_principal->msfo[pos]);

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
      // escala tama¤o del auxiliar, para contener a 'a'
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
      // escala tama¤o del auxiliar, para contener a 'r'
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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_BDER_,&fd_am,&fd_rm)) return MAP_S_ERROR_DE_EO;
//#endif
printf("copiaFlot:%d ",pos);
    msfo=&(ep_principal->msfo[pos]);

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
    // obtiene el m ximo tama¤o de la mantisa y el exponente
    tam_m=MAP_S_max_tam_2(fd_am.tam,fd_rm.tam);
    tam_e=MAP_S_max_tam_2(fd_ae.tam,fd_re.tam);
    // obtiene el m ximo dto de la mantisa y el exponente
    dto_m=MAP_S_max_u_tam_2(fd_am.dato_patron,fd_rm.dato_patron);
    dto_e=MAP_S_max_u_tam_2(fd_ae.dato_patron,fd_re.dato_patron);
    // escala auxiliares
    dto_ant=x1->dato_patron;
    tam_ant=x1->tam;
    MAP_S_escala_auxiliares_2(tam_m,dto_m,x1,x4);// aux de la mantisa
    MAP_S_escala_auxiliares_2(tam_e,dto_e,x2,x3);// aux del exponente

    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_am,x1,x4,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_ae,x2,x3,&(ep_p->fd_mov1));

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_rm,0);// borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_re,0);// borra resultado
    if(fd_am.tam<=fd_rm.tam){
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_rm,&(ep_p->fd_mov1));
     MAP_S_escala_y_traslada(map,spc_dato,spc_dir,x2,&fd_re,x3,&(ep_p->fd_mov1));
    } else{
     MAP_S_escala_auxiliares_2(tam_m,dto_m,x2,x3);// aux de la mantisa
     MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,x1,x2,x3,x4,
              fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam);
     x1->tam=fd_rm.tam; x1->dato_patron=fd_rm.dato_patron;
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,&fd_rm,&(ep_p->fd_mov1));
     MAP_S_escala_auxiliares_2(tam_e,dto_e,x2,x3);// aux del exponente
     MAP_S_escala_y_traslada(map,spc_dato,spc_dir,x2,&fd_re,x3,&(ep_p->fd_mov1));
    }
    // restaura escalado
    MAP_S_escala_auxiliares_4(tam_ant,dto_ant,x1,x2,x3,x4);// aux de la mantisa
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Copia a en r */
int _MAP_S_copia(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return _MAP_S_copia_n(a->ep,a,r);
}

















int _MAP_S_suma_o_resta_flotante(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                                MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r,
                                int seleccion_de_proceso)
{
   // Psici¢n y tama¤o de operaciones
   int pos;// posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re,fd_desborde;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd1,*xtd2,*xtd3,*xtd4,*xtd5,// auxiliares de tama¤o doble
                       *x1,  *x2,  *x3,  *x4,  *x5,  // tama¤o normal
                       *y1,  *y2,  *y3,  *y4,  *y5,
                       *x_desborde;                  // de un bit
   MAP_FORMATO_DE_DATO _xi1,_xi2,_xi3,_xi4,_xi5,*xi1,*xi2,*xi3,*xi4,*xi5;
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,dto_m,dto_e,dto_ant;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
       ep_p,&pos,MAP_SC_SUMA,&fd_am,&fd_bm,&fd_rm)) return MAP_S_ERROR_DE_EO;
//#endif
printf("pos:%d, ",pos);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

   if(msfo->p_ue.i_aux_td<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_der<5) return MAP_S_ERROR_SIN_D;
   if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
   // tama¤o doble
   xtd1=msfo->p_ue.aux_td[1];
   xtd2=msfo->p_ue.aux_td[2];
   xtd3=msfo->p_ue.aux_td[3];
   xtd4=msfo->p_ue.aux_td[4];
   xtd5=msfo->p_ue.aux_td[0];
   // tama¤o normal a la derecha
   x1=msfo->p_ue.aux_der[1];
   x2=msfo->p_ue.aux_der[2];
   x3=msfo->p_ue.aux_der[3];
   x4=msfo->p_ue.aux_der[4];
   x5=msfo->p_ue.aux_der[0];
   // tama¤o normal a la izquierda
   y1=msfo->p_ue.aux_izq[1];
   y2=msfo->p_ue.aux_izq[2];
   y3=msfo->p_ue.aux_izq[3];
   y4=msfo->p_ue.aux_izq[4];
   y5=msfo->p_ue.aux_izq[0];

   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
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

   // obtiene el m ximo tama¤o de la mantisa y el exponente
   tam_m=MAP_S_max_tam_3(fd_am.tam,fd_bm.tam,fd_rm.tam);
   tam_e=MAP_S_max_tam_3(fd_ae.tam,fd_be.tam,fd_re.tam);
   // obtiene el m ximo dto de la mantisa y el exponente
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
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_am,y1,y5,&(ep_p->fd_mov1));
   }
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_ae,x1,x5,&(ep_p->fd_mov1));
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_bm,y2,y5,&(ep_p->fd_mov1));
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_be,x2,x5,&(ep_p->fd_mov1));

   //corrige el cero, escribiendo el mínimo valor en el exponente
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
   //MAP_S_escala_y_traslada(map,spc_dato,spc_dir,y3,&fd_rm,y4,&(ep_p->fd_mov1));
   //MAP_S_escala_y_traslada(map,spc_dato,spc_dir,x3,&fd_re,x4,&(ep_p->fd_mov1));

   // Traslaci¢n del resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_rm,0);// borra resultado
   MAPL_escribe(map,spc_dato,spc_dir,&fd_re,0);// borra resultado
   if(tam_m==fd_rm.tam){
    MAPLUSE_mueve(map,spc_dato,spc_dir,y3,&fd_rm,&(ep_p->fd_mov1));
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,x3,&fd_re,x4,&(ep_p->fd_mov1));
   } else{// (tam_m>fd_rm.tam)
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,x3,y2,y1,xtd5);

    MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,y3,y2,y1,y4,
             fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam);
    y3->tam=fd_rm.tam; y3->dato_patron=fd_rm.dato_patron;
    MAPLUSE_mueve(map,spc_dato,spc_dir,y3,&fd_rm,&(ep_p->fd_mov1));
    MAP_S_escala_auxiliares_2(tam_e,dto_e,y2,y3);// aux del exponente
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,y2,&fd_re,y4,&(ep_p->fd_mov1));
   }
   // restaura escalado
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,y1,y2,y3,y4,y5);// aux de la mantisa

   return 0;
}


/*************** EXTENSIàN A COMA FLOTANTE *******************/
/*************************************************************/





/********************* ARITMTICA ***********************/

/* Suma_n a y b, el resultado lo escribe en r
 - n: con selecci¢n de nivel
*/
int _MAP_S_suma_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                 MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama¤o de operaciones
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
   unsigned int spc_dato,spc_dir;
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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
         ep_p,&pos,MAP_SC_SUMA,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
//#endif
    }
    else{   
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
         ep_p,&pos,MAP_SC_SUMA,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
//#endif
    }
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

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
     // escala tama¤o del auxiliar, para contener a 'a'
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
     // escala tama¤o del auxiliar, para contener a 'b'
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
     // escala tama¤o del auxiliar, para contener a 'r'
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
    _MAP_S_suma_o_resta_flotante(n_ep,a,b,r,MAP_S_SELECCIONA_SUMA_FLOTANTE);
    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Suma a y b, el resultado lo escribe en r

 PUNTO FIJO:
 ----------

    CARACTERÖSTICAS DE "a, b y r":
    
 - Pueden pertenecer a cualquier parte del arreglo multidimensional
 - Pueden pertenecer a distintas partes del arreglo multidimensional
 - Pueden tener cualquier tama¤o
 - Pueden tener tama¤os distintos
 - Pueden tener posiciones de coma distintas

    CARACTERÖSTICAS DE LA SUMA:

 - Calcula el desbordamiento
 - No calcula el posible desbordamiento producido al unificar las comas
*/
int _MAP_S_suma(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return _MAP_S_suma_n(a->ep,a,b,r);
}





int _MAP_S_or_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
               MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama¤o de operaciones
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
   unsigned int spc_dato,spc_dir;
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

   // OPERACIàN SàLO PARA PUNTO FIJO
   if(!(a->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(b->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   if(!(r->rr&MAP_S_PUNTO_FIJO)) return MAP_S_ERROR_SIN_D;
   
   MAP_S_calcula_formato_de_dato(ep_p,a,a->d,&fd_a);
   MAP_S_calcula_formato_de_dato(ep_p,b,b->d,&fd_b);
   MAP_S_calcula_formato_de_dato(ep_p,r,r->d,&fd_r);

   pos=0;
   izq_o_der=MAP_S_FO_DERECHA;
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
   if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
       ep_p,&pos,MAP_SC_UDER_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
//#endif

printf("pos:%d   ",pos);
//exit(0);
   
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   msfo=&(ep_principal->msfo[pos]);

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
    // escala tama¤o del auxiliar, para contener a 'a'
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
    // escala tama¤o del auxiliar, para contener a 'b'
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
    // escala tama¤o del auxiliar, para contener a 'r'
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
int _MAP_S_or(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return _MAP_S_or_n(a->ep,a,b,r);
}




int _MAP_S_mayor_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                  MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   // Psici¢n y tama¤o de operaciones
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
   unsigned int spc_dato,spc_dir,dto_m,dto_e,dto_ant;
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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
//#endif
    }
    else{
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
     if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
         ep_p,&pos,MAP_SC_BDER_,&fd_a,&fd_b)) return MAP_S_ERROR_DE_EO;
//#endif
    }
printf("pasa mayor:%d ",pos);    
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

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
     // escala tama¤o del auxiliar, para contener a 'a'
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
     // escala tama¤o del auxiliar, para contener a 'b'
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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
        ep_p,&pos,MAP_SC_SUMA,&fd_am,&fd_bm)) return MAP_S_ERROR_DE_EO;
//#endif
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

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
    // tama¤o doble
    xtd=msfo->p_ue.aux_td[0];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

    // obtiene el m ximo tama¤o de la mantisa y el exponente
    tam_m=MAP_S_max_tam_2(fd_am.tam,fd_bm.tam);
    tam_e=MAP_S_max_tam_2(fd_ae.tam,fd_be.tam);
    // obtiene el m ximo dto de la mantisa y el exponente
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
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_am,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y1,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y1,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_ae,x1,x5,&(ep_p->fd_mov1));
     // agrupa la normalizaci¢n
     MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);
     MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x3,x2,x4,x5);
     MAPL_escribe(map,spc_dato,spc_dir,y2,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x2,y2,xtd);

     // dato2 (b)
     MAP_S_escala_auxiliares_5(tam_m,dto_m,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_be,x1,x5,&(ep_p->fd_mov1));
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
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_bm,x1,x5,&(ep_p->fd_mov1));
     MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,x1,x2,x3,x4);
     MAPL_escribe(map,spc_dato,spc_dir,y3,0);
     MAPLUSE_mueve(map,spc_dato,spc_dir,x1,y3,xtd);
     MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente
     MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_be,x1,x5,&(ep_p->fd_mov1));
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

    //corrige el cero, escribiendo el mínimo valor en el exponente
    //corrige el cero de a
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y1,y5,x1,x5,xtd);
    //corrige el cero de b
    MAP_S_corrige_el_exponente_cuando_la_mantisa_es_cero(map,spc_dato,spc_dir,y2,y5,x2,x5,xtd);

    // COMPARACIàN DE SIGNOS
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
int _MAP_S_mayor(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *q)
{
   return _MAP_S_mayor_n(a->ep,a,b,q);
}




int _MAP_S_multiplicacion_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                           MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama¤o de operaciones
   int pos;      // posici¢n del formato de operaci¢n
   int limita;
   MAP_FORMATO_DE_DATO fd_a,fd_b,fd_r,fd_desborde;
   MAP_FORMATO_DE_DATO fd_am,fd_bm,fd_rm,fd_ae,fd_be,fd_re;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *_a,*_b,*s,*x1,*x2,*x3,*x4,*x5,*x6,*x_desborde;//,*xad;
   MAP_FORMATO_DE_DATO *x1der,*sder,*x3der,*x1izq,*x3izq,*ab;
   MAP_FORMATO_DE_DATO y1,y2,y3,y4,y5;
   MAP_FORMATO_DE_DATO x_aux,x_aux2,x_mant,x_exp;
   int tipo_de_dato;
   unsigned int spc_dato,spc_dir,dto_e;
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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          ep_p,&pos,MAP_SC_MULT_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
//#endif
printf("MultFijo:%d",pos);
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    // carga auxiliares
    // tama¤o doble
    if(msfo->p_ue.i_aux_td<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // contiene a 'a' y a 'b'
    if(msfo->p_ui.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    ab=msfo->p_ui.aux_td[0];
    // tama¤o normal derecha
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    sder=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    // tama¤o normal izquierda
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
     // escala tama¤o del auxiliar, para contener 'a'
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
     // escala tama¤o del auxiliar, para contener 'b'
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
     // escala tama¤o del auxiliar, para contener a 'r'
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
          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,3,0);// 0: se descarta
    }
    if(b->rr&MAP_S_PUNTO_FLOTANTE){// Punto flotante
     MAP_S_calcula_formato_de_dato(ep_p,b,b->mantisa,&fd_bm);
    } else{// Punto fijo
     MAP_S_cambia_de_punto_fijo_a_punto_flotante_psr(ep_p,b,&fd_bm,&fd_be,
          fd_rm.dato_patron,fd_re.dato_patron,fd_rm.tam,fd_re.tam,4,2);// 2: se descarta
    }

    pos=0;
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          ep_p,&pos,MAP_SC_MULT_,&fd_am,&fd_bm,&fd_rm)) return MAP_S_ERROR_DE_EO;
//#endif

//pos=0;
printf("pasa MultFlot:%d",pos);
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    // carga auxiliares
    // tama¤o doble
    if(msfo->p_ue.i_aux_td<3) return MAP_S_ERROR_SIN_D;
    x1=msfo->p_ue.aux_td[0];
    s=msfo->p_ue.aux_td[1];
    x3=msfo->p_ue.aux_td[2];
    
    if(msfo->p_un.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    x2=msfo->p_un.aux_td[0];
    // contiene a 'a' y a 'b'
    if(msfo->p_ui.i_aux_td<1) return MAP_S_ERROR_SIN_D;
    ab=msfo->p_ui.aux_td[0];
    // tama¤o normal derecha
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    sder=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    // tama¤o normal izquierda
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
     // escala tama¤o del auxiliar, para contener 'a'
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
     // escala tama¤o del auxiliar, para contener 'b'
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

    // obtiene el m ximo tama¤o del exponente
    tam_e=MAP_S_max_tam_3(fd_ae.tam,fd_be.tam,fd_re.tam);
    // obtiene el m ximo dto del exponente
    dto_e=MAP_S_max_u_tam_3(fd_ae.dato_patron,fd_be.dato_patron,fd_re.dato_patron);

    y1=*x1izq; y2=*x3izq; y3=*x4; y4=*x5; y5=*x6;
/*
imprime_formato_de_dato(&y1);
imprime_formato_de_dato(&y2);
imprime_formato_de_dato(&y3);
imprime_formato_de_dato(&y4);
imprime_formato_de_dato(&y5);
getchar();
*/
/*
imprime_formato_de_dato(x1);
imprime_formato_de_dato(&x_exp);
imprime_formato_de_dato(&y4);
imprime_formato_de_dato(&y5);
getchar();
*/
    MAP_S_escala_auxiliares_5(tam_e,dto_e,&y1,&y2,&y3,&y4,&y5);// aux del exponente

    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_ae,&y2,&y5,&(ep_p->fd_mov1));
    MAPOL_copia(map,spc_dato,spc_dir,&y2,&y3);
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_be,&y2,&y5,&(ep_p->fd_mov1));
    MAPOL_copia(map,spc_dato,spc_dir,&y3,&y1);


    // Suma exponentes
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y1,&y2,&y3,&y4,&y5);
//    MAPOL_copia(map,spc_dato,spc_dir,&y2,&y3); 
//    MAPOL_copia(map,spc_dato,spc_dir,&x_exp,&y3); 

//    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&y4,&y5,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&y4,&y5,x1);


    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y3,&y4,&y2,&y1,&y5);

//    MAPOL_copia(map,spc_dato,spc_dir,&y2,&y3); 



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

    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&y3,&y5,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&y3,&y5,x1);


    // no se genera error en el complemento.
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,&y3,&y4,&y5,7);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y2,&y4,&y3,&y1,&y5);

    // Traslaci¢n del resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_rm,0);// borra resultado
    MAPL_escribe(map,spc_dato,spc_dir,&fd_re,0);// borra resultado
    MAPLUSE_mueve(map,spc_dato,spc_dir,&x_mant,&fd_rm,&(ep_p->fd_mov1));
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,&y3,&fd_re,&y4,&(ep_p->fd_mov1));

//    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,&y3,&fd_re,&y4,&(ep_p->fd_mov1));

    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}

/* Multiplica a y b, el resultado lo escribe en r
*/
int _MAP_S_multiplicacion(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return _MAP_S_multiplicacion_n(a->ep,a,b,r);
}



int _MAP_S_division_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                     MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   // Psici¢n y tama¤o de operaciones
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
   unsigned int spc_dato,spc_dir,dto_e;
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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          ep_p,&pos,MAP_SC_DIVI_,&fd_a,&fd_b,&fd_r)) return MAP_S_ERROR_DE_EO;
//#endif
printf("divisFijo:%d ",pos);
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    // carga auxiliares
    // tama¤o doble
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
    // tama¤o normal derecha
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    sder=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    // tama¤o normal izquierda
    if(msfo->p_ue.i_aux_izq<3) return MAP_S_ERROR_SIN_D;
    x1izq=msfo->p_ue.aux_izq[0];
    sizq=msfo->p_ue.aux_izq[1];
    x3izq=msfo->p_ue.aux_izq[2];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);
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
     // escala tama¤o del auxiliar, para contener 'a'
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
     // escala tama¤o del auxiliar, para contener 'b'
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
     // escala tama¤o del auxiliar, para contener a 'r'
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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_3(
          ep_p,&pos,MAP_SC_MULT_,&fd_am,&fd_bm,&fd_rm)) return MAP_S_ERROR_DE_EO;
//#endif
printf("divisFlot:%d ",pos);
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    // carga auxiliares
    // tama¤o doble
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
    // tama¤o normal derecha
    if(msfo->p_ue.i_aux_der<3) return MAP_S_ERROR_SIN_D;
    x1der=msfo->p_ue.aux_der[0];
    sder=msfo->p_ue.aux_der[1];
    x3der=msfo->p_ue.aux_der[2];
    // tama¤o normal izquierda
    if(msfo->p_ue.i_aux_izq<5) return MAP_S_ERROR_SIN_D;
    x1izq=msfo->p_ue.aux_izq[0];
    sizq=msfo->p_ue.aux_izq[1];
    x3izq=msfo->p_ue.aux_izq[2];
    x4izq=msfo->p_ue.aux_izq[3];
    x5izq=msfo->p_ue.aux_izq[4];

    map=ep_principal->map;
    MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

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
     // escala tama¤o del auxiliar, para contener 'a'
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
     // escala tama¤o del auxiliar, para contener 'b'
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

    // obtiene el m ximo tama¤o del exponente
    tam_e=MAP_S_max_tam_3(fd_ae.tam,fd_be.tam,fd_re.tam);
    // obtiene el m ximo dto del exponente
    dto_e=MAP_S_max_u_tam_3(fd_ae.dato_patron,fd_be.dato_patron,fd_re.dato_patron);

    y1=*x1izq; y2=*x3izq; y3=*x4izq; y4=*x5izq; y5=*sizq;
    MAP_S_escala_auxiliares_5(tam_e,dto_e,&y1,&y2,&y3,&y4,&y5);// aux del exponente

    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_ae,&y2,&y5,&(ep_p->fd_mov1));
    MAPOL_copia(map,spc_dato,spc_dir,&y2,&y3);
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_be,&y2,&y5,&(ep_p->fd_mov1));
    MAPOL_copia(map,spc_dato,spc_dir,&y3,&y1);

    // Resta exponentes
    MAPOLUE_complemento_c2(map,spc_dato,spc_dir,&y2,&y3,&y4,7);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y1,&y3,&y4,&y2,&y5);

    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&y3,&y5,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&y3,&y5,x1);
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,&y3,&y4,&y2,&y1,&y5);

    x_aux2=*x1;
    x_aux=*x4;
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_aux2);
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_aux);
    MAP_S_escala_auxiliares_1(fd_rm.tam,fd_rm.dato_patron,&x_exp);
    //normaliza
    MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,&x_mant,&x_exp,&x_aux2,&x_aux);
    MAP_S_escala_auxiliares_1(fd_re.tam,fd_re.dato_patron,&x_exp);

    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&y3,&y5,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&y3,&y5,x1);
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
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,&y2,&fd_re,&y4,&(ep_p->fd_mov1));

    //------------------------ PUNTO FLOTANTE -------------------------------
   }

   return 0;
}


/* Divide a y b, el resultado lo escribe en r
*/
int _MAP_S_division(MAP_S_DATO *a, MAP_S_DATO *b, MAP_S_DATO *r)
{
   return _MAP_S_division_n(a->ep,a,b,r);
}



int _MAP_S_raiz_cuadrada_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep,
                          MAP_S_DATO *a, MAP_S_DATO *r)
{
   // Psici¢n y tama¤o de operaciones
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
   unsigned int spc_dato,spc_dir;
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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_RAIZ_,&fd_a,&fd_r)) return MAP_S_ERROR_DE_EO;
//#endif
printf("raizFijo:%d ",pos);
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    // carga auxiliares
    // tama¤o doble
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
     // escala tama¤o del auxiliar, para contener 'a'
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

    // Ra¡z cuadrada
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
     // escala tama¤o del auxiliar, para contener a 'r'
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
//#ifndef MAP_NO_BUSCA_UBICACION_DE_FORMATO_DE_OPERACION
    if(MAP_S_busca_ubicacion_de_formato_de_operacion_2(
          ep_p,&pos,MAP_SC_RAIZ_|MAP_SC_EFLO_,&fd_am,&fd_rm)) return MAP_S_ERROR_DE_EO;
//#endif
printf("raizFlot:%d ",pos);
    ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
    msfo=&(ep_principal->msfo[pos]);

    // carga auxiliares
    // tama¤o doble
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
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_am,_a,x1izq,&(ep_p->fd_mov2));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_ae,x3izq,x1izq,&(ep_p->fd_mov2));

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

    // Ra¡z cuadrada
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
    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_aux,&_x3izq,&_x1izq,&(ep_p->fd_mov1));
    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&_x4izq,&_x1izq,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_aux,&_x3izq,&_x1izq,x1);
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&_x4izq,&_x1izq,x1);

    // Suma exponentes
    MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,
                                     &_x3izq,&_x4izq,&_x2izq,&_x1izq,&_x5izq);

    // escala auxiliares para la normalizaci¢n
    _x1der=*x1der;_x2der=*x2der;_x3der=*x3der;_x4der=*x4der;
    MAP_S_escala_auxiliares_4(fd_rm.tam,fd_rm.dato_patron,
                              &_x1der,&_x2der,&_x3der,&_x4der);
    //normaliza
    MAPLUSE_normaliza_2bs(map,spc_dato,spc_dir,&x_mant,&_x3der,&_x1der,&_x4der);

    //MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&_x4izq,&_x1izq,&(ep_p->fd_mov1));
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&x_exp,&_x4izq,&_x1izq,x1);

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

/* Obtiene la ra¡z cuadrada de a, el resultado lo escribe en r
*/
int _MAP_S_raiz_cuadrada(MAP_S_DATO *a, MAP_S_DATO *r)
{
   return _MAP_S_raiz_cuadrada_n(a->ep,a,r);
}




















/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego Gerardo Larrosa
  Fecha: 24-08-2008
*/

//#include "spampa.h"



int MAPS_inicializa_el_sistema(int tam)
{
   //ASIGNA
   // Crea una memoria simulada
   if( inicializa_MAP(tam)) {
    printf("\nNo hay suficiente memoria para inicializar \n");
    system("Pause");
    exit(1);
   }
   MAP_inicializa_tabla();

   return 0;
}

int MAPS_finaliza_el_sistema()
{
   libera_memoria_global_MAP(); 
   return 0;
}



/*******************************************************/

/* # MapsAsociativo
*/

MapsAsociativo::MapsAsociativo()
{
   aso=NULL;
   activaCaso=0;          
   activaCompleta=1;
   activaMax=1;           
   max=32;
   bitComp=1;
   caso=0;
   cantResult=0;
   cont=0;
}

MapsAsociativo::~MapsAsociativo()
{
   if(aso==NULL) return;
   MAP_S_libera_indices_asociativos(aso);
}

void MapsAsociativo::busqueda(MapsVar var)
{
   var.soloFijo();
   MapsDv v=var.devNivel();
   int min=v.devNiv();//v.devEp(min)   
   MAP_S_DATO *dato=var.devDato();

   if(activaCaso==1){
    caso=MAP_S_busqueda_asociativa_caso(dato,bitComp);
   }
   else 
    if(activaCompleta==1){
     if(activaMax==1){
      aso=MAP_S_busqueda_asociativa_max_c_n(v.devEp(min),dato,bitComp,max);
     }else{
      aso=MAP_S_busqueda_asociativa_c_n(v.devEp(min),dato,bitComp);     
     }
    }else{
     if(activaMax==1){
      aso=MAP_S_busqueda_asociativa_max_n(v.devEp(min),dato,bitComp,max);     
     }else{
      aso=MAP_S_busqueda_asociativa_n(v.devEp(min),dato,bitComp);     
     }    
    }    
   cantResult=MAP_S_c_r_a(aso);
   this->cargaCaso();
   var.borraYActivaAux();
}

void MapsAsociativo::cargaCaso()
{
   if(aso==NULL) return;
   caso=aso->caso;
}

void MapsAsociativo::cargaActComp(int _activaCompleta)
{
   activaCompleta=_activaCompleta;
}

void MapsAsociativo::cargaActCaso(int _activaCaso)
{
   activaCaso=_activaCaso;
}

void MapsAsociativo::cargaActMax(int _activaMax)
{
   activaMax=_activaMax;
}

void MapsAsociativo::cargaMax(int _max)
{
   max=_max;
}

void MapsAsociativo::cargaBitComp(int _bitComp)
{
   bitComp=_bitComp;
}

void MapsAsociativo::cambiaInd(MapsVar var)
{
   if(aso==NULL){ 
    var.borraYActivaAux();
    return;
   } 
   MAP_S_DATO *dato=var.devDato();
   
   MAP_S_cambia_indice_asociativo(dato,aso->actual);
   var.borraYActivaAux();
}

int MapsAsociativo::devCantResult()
{
   return cantResult;
}

double MapsAsociativo::lee(MapsVar var)
{
   if(aso==NULL){
    var.activaAux();
    return 0.0;
   }    
   double num=MAP_S_l_r_a(var.devDato(),aso->actual);
      
   var.borraYActivaAux();
   return num;
}

int MapsAsociativo::esUltimo()
{
   if(aso->actual==aso->ultimo) return 1;
   return 0;
}

//     Sobrecarga

void MapsAsociativo::operator=(const MapsAsociativo &asociativo)
{
   if(this->aso==asociativo.aso){
    return;//es el mismo objeto
   } 
   if(this->aso!=NULL) MAP_S_libera_indices_asociativos(aso);  
   aso=asociativo.aso;
   activaCompleta=asociativo.activaCompleta;
   activaCaso=asociativo.activaCaso;          
   activaMax=asociativo.activaMax;           
   max=asociativo.max;
   bitComp=asociativo.bitComp;
   caso=caso;
   cantResult=asociativo.cantResult;
   cont=asociativo.cont;
}

void MapsAsociativo::operator=(MapsVar var)
{
   this->busqueda(var);
   var.activaAux();
}

void MapsAsociativo::operator=(int ind)
{
   if(ind<0) return;
   cont=0;
   MAP_S_r_e_r(aso);
   for(int i=0;i<ind;i++) ++*this;
}

void MapsAsociativo::operator++()
{
   if(aso==NULL) return;
   if(aso->actual==NULL) return;
   MAP_S_INDICES_ASOCIATIVOS *aux=aso->actual;

   aso->actual=aux->sig;
   if(aso->actual==NULL){
    aso->actual=aso->ultimo;
    return;   
   }
   cont++;
}

void MapsAsociativo::operator--()
{
   *this=cont-1;   
}

/*
void MapsAsociativo::operator+(int incr)
{
   if(incr<0) *this-(-incr);
   else for(int i=0;i<incr;i++) ++*this;
}

void MapsAsociativo::operator-(int decr)
{
   if(decr<0) *this+(-decr);
   else *this=cont-decr;
}
*/
/*
MapsAsociativo MapsAsociativo::operator+(const MapsAsociativo &asoc)
{
}
*/


/* #MapsGuardaFijo
*/

MapsGuardaFijo::MapsGuardaFijo(void)
{
   carga=0;
}

int MapsGuardaFijo::devCarga()
{
   return carga;
}

int MapsGuardaFijo::encuentraVar(int _nivel)
{
   if(carga){
    if(nivel==_nivel) return 1;    
   }
   return 0;
}

int MapsGuardaFijo::encuentraVar(int _tam,int _nivel)
{
   if(carga){
    if(nivel==_nivel){
     if(tam==_tam) return 1;    
    } 
   }
   return 0;
}

MAP_S_DATO *MapsGuardaFijo::generaVar()
{  
   carga=0;
   return a;
}

void MapsGuardaFijo::cargaVar(MAP_S_DATO *_a)
{
   tam=_a->d->tam;
   nivel=_a->ep->nivel;
   a=_a;

   carga=1;
}

/* #MapsGuardaFlot
*/

MapsGuardaFlot::MapsGuardaFlot(void)
{
   carga=0;
}

int MapsGuardaFlot::devCarga()
{
   return carga;
}

int MapsGuardaFlot::encuentraVarFlot(int exp,int _nivel)
{
   if(carga){
    if(nivel==_nivel){
     if(tamE==exp) return 1;
    }  
   }
   return 0;
}

int MapsGuardaFlot::encuentraVarFlot(int mant,int exp,int _nivel)
{
   if(carga){
    if(nivel==_nivel){
     if(tamM==mant){
      if(tamE==exp) return 1;
     }
    }  
   }
   return 0;
}

MAP_S_DATO *MapsGuardaFlot::generaVar()
{
   carga=0;
   return a;  
}

void MapsGuardaFlot::cargaVar(MAP_S_DATO *_a)
{
   tamE=_a->exponente->tam;
   tamM=_a->mantisa->tam;
   nivel=_a->ep->nivel;
   a=_a;
   
   carga=1;
}

/* #MapsCacheDeVariables
*/

MapsCacheDeVariables::MapsCacheDeVariables(void)
{
   tamVFijo=20;               
   tamVFlot=20;
   tamVFijoQ=20;
   tamVFijoMenor=20;
   tamVFlotMenor=20;
   
   maxFree=20;                 //tope para contFree
   minCont=2;                  //el mínimo valor de cada contador para no vaciar su bufer
   contFree=0;                 //contador de salidas realizadas por: freeVAr();
   contVFijo=0;              
   contVFlot=0;
   contVFijoQ=0;
   contVFijoMenor=0;
   contVFlotMenor=0;
   
   vFijo=new MapsGuardaFijo[tamVFijo];      
   vFlot=new MapsGuardaFlot[tamVFlot];      
   vFijoQ=new MapsGuardaFijo[tamVFijoQ];     
   vFijoMenor=new MapsGuardaFijo[tamVFijoMenor]; 
   vFlotMenor=new MapsGuardaFlot[tamVFlotMenor];

   //estadísticas de entrada y salida
   contEntrada=0;
//   contSalida=0;
   contEEfectiva=0;
//   contSEfectiva=0;
   maxEstadistica=1<<16;
   contEstadistica=0;
   estadistica1=NULL;
   estadistica2=NULL;
   activaEstadistica=0;
}

MapsCacheDeVariables::~MapsCacheDeVariables(void)
{
   delete(vFijo);
   delete(vFlot);
   delete(vFijoQ);
   delete(vFijoMenor);
   delete(vFlotMenor);
   if(estadistica1!=NULL) delete(estadistica1);
   if(estadistica2!=NULL) delete(estadistica2);
}

void MapsCacheDeVariables::cargaTamVar(int _tamVar)
{
   tamVar=_tamVar;
}

int MapsCacheDeVariables::devTamVar()
{
   return tamVar;
}

void MapsCacheDeVariables::cargaCfnN(int _cfnN)
{
   cfnN=_cfnN;
}

void MapsCacheDeVariables::cargaCfn(int *_cfn)
{
   cfn=_cfn;
}

void MapsCacheDeVariables::cargaCfnCont(int **_cfnCont)
{
   cfnCont=_cfnCont;
}

void MapsCacheDeVariables::cargaCfnHorizontal(int _cfnHorizontal)
{
   cfnHorizontal=_cfnHorizontal;
}

void MapsCacheDeVariables::cargaCfnVertical(int _cfnVertical)
{
   cfnVertical=_cfnVertical;
}  

void MapsCacheDeVariables::imprimeCfn()
{
   int i,j;

   printf("\n cfn:%d\n",cfn[0]);
   for(j=0;j<cfnVertical;j++){
    for(i=0;i<cfnHorizontal;i++){
     printf("%2d,",cfn[i+j*cfnHorizontal+1]);
    }
    printf("\n");
   }   
}


MapsGuardaFijo *MapsCacheDeVariables::buscaEnCacheFijo(int tam,int nivel)
{
   int i;

   if(tam==tamVar){
    for(i=0;i<tamVFijo;i++) if(vFijo[i].encuentraVar(nivel)){
     return &(vFijo[i]);  
    } 
   }else if(tam==1){
    for(i=0;i<tamVFijoQ;i++) if(vFijoQ[i].encuentraVar(nivel)){
     return &(vFijoQ[i]);
    } 
   }else{
    for(i=0;i<tamVFijoMenor;i++) if(vFijoMenor[i].encuentraVar(tam,nivel)){
     return &(vFijoMenor[i]);   
    } 
   }
   return NULL;   
}

MapsGuardaFlot *MapsCacheDeVariables::buscaEnCacheFlot(int mant,int exp,int nivel)
{
   int i;

   if(mant==tamVar){
    for(i=0;i<tamVFlot;i++) if(vFlot[i].encuentraVarFlot(exp,nivel)){
     return &(vFlot[i]);  
    } 
   }else{
    for(i=0;i<tamVFlotMenor;i++) if(vFlotMenor[i].encuentraVarFlot(mant,exp,nivel)){    
     return &(vFlotMenor[i]);   
    } 
   }
   return NULL;
}

void MapsCacheDeVariables::freeVarEfectivoFinal(MAP_S_DATO *a)
{
   int cont,nivel=a->ep->nivel;
       
   if(a->rr&MAP_S_PUNTO_FIJO){
    cont=cfnCont[nivel][a->dir_niv];
    cont--;
    if(cont<=0){
     cont=0;
     cfn[a->dir_niv]=0;
    }
    cfnCont[nivel][a->dir_niv]=cont;    
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    cont=cfnCont[nivel][a->dir_niv_m];
    cont--;
    if(cont<=0){
     cont=0;
     cfn[a->dir_niv_m]=0;
    }
    cfnCont[nivel][a->dir_niv_m]=cont;     

    cont=cfnCont[nivel][a->dir_niv_e];
    cont--;
    if(cont<=0){
     cont=0;
     cfn[a->dir_niv_e]=0;
    }
    cfnCont[nivel][a->dir_niv_e]=cont;     
   }
   contEEfectiva--;
   MAP_S_free_var(a);
   delete(a);
}


void MapsCacheDeVariables::liberaTotalBuff()//libera los buff menos usados
{
   int i;
   MAP_S_DATO *a;
   
   for(i=0;i<tamVFijo;i++) if(vFijo[i].devCarga()){
    a=vFijo[i].generaVar();
    this->freeVarEfectivoFinal(a);
   }   
   for(i=0;i<tamVFlot;i++) if(vFlot[i].devCarga()){
    a=vFlot[i].generaVar();
    this->freeVarEfectivoFinal(a);
   }   
   for(i=0;i<tamVFijoQ;i++) if(vFijoQ[i].devCarga()){
    a=vFijoQ[i].generaVar();
    this->freeVarEfectivoFinal(a);
   }    
   for(i=0;i<tamVFijoMenor;i++) if(vFijoMenor[i].devCarga()){
    a=vFijoMenor[i].generaVar();
    this->freeVarEfectivoFinal(a);     
   }
   for(i=0;i<tamVFlotMenor;i++) if(vFlotMenor[i].devCarga()){
    a=vFlotMenor[i].generaVar();
    this->freeVarEfectivoFinal(a);     
   }
   contFree=0;                 
   contVFijo=0;              
   contVFlot=0;
   contVFijoQ=0;
   contVFijoMenor=0;
   contVFlotMenor=0;
}

void MapsCacheDeVariables::liberaParcialBuff()//libera los buff menos usados
{
   int i;
   MAP_S_DATO *a;
   
   if(contVFijo<minCont){
    for(i=0;i<tamVFijo;i++) if(vFijo[i].devCarga()){
     a=vFijo[i].generaVar();
     this->freeVarEfectivoFinal(a);
    }   
    contVFijo=0;              
   }              
   if(contVFlot<minCont){
    for(i=0;i<tamVFlot;i++) if(vFlot[i].devCarga()){
     a=vFlot[i].generaVar();
     this->freeVarEfectivoFinal(a);
    }   
    contVFlot=0;
   }
   if(contVFijoQ<minCont){
    for(i=0;i<tamVFijoQ;i++) if(vFijoQ[i].devCarga()){
     a=vFijoQ[i].generaVar();
     this->freeVarEfectivoFinal(a);
    }    
    contVFijoQ=0;
   }
   if(contVFijoMenor<minCont){
    for(i=0;i<tamVFijoMenor;i++) if(vFijoMenor[i].devCarga()){
     a=vFijoMenor[i].generaVar();
     this->freeVarEfectivoFinal(a);     
    }
    contVFijoMenor=0;
   }
   if(contVFlotMenor<minCont){
    for(i=0;i<tamVFlotMenor;i++) if(vFlotMenor[i].devCarga()){
     a=vFlotMenor[i].generaVar();
     this->freeVarEfectivoFinal(a);     
    }
    contVFlotMenor=0;
   }   
   contFree=0;                 
}

void MapsCacheDeVariables::freeVarEfectivo(MAP_S_DATO *a)
{
   contFree++;
   if(contFree>=maxFree) this->liberaParcialBuff();
   this->freeVarEfectivoFinal(a);
}

void MapsCacheDeVariables::cargaEnCacheFijo(MAP_S_DATO *a,int tam)
{
   int i;

   if(tam==tamVar){
    for(i=0;i<tamVFijo;i++) if(vFijo[i].devCarga()==0){
     vFijo[i].cargaVar(a);
     contVFijo++;
     return;
    }  
   }else if(tam==1){
    for(i=0;i<tamVFijoQ;i++) if(vFijoQ[i].devCarga()==0){
     vFijoQ[i].cargaVar(a);
     contVFijoQ++;
     return;
    }
   }else{
    for(i=0;i<tamVFijoMenor;i++) if(vFijoMenor[i].devCarga()==0){
     vFijoMenor[i].cargaVar(a);
     contVFijoMenor++;
     return;
    }   
   }
   this->freeVarEfectivo(a);
}

void MapsCacheDeVariables::cargaEnCacheFlot(MAP_S_DATO *a,int mant)
{
   int i;

   if(mant==tamVar){
    for(i=0;i<tamVFlot;i++) if(vFlot[i].devCarga()==0){
     vFlot[i].cargaVar(a);
     contVFlot++;
     return;
    }      
   }else{
    for(i=0;i<tamVFlotMenor;i++) if(vFlotMenor[i].devCarga()==0){
     vFlotMenor[i].cargaVar(a);
     contVFlotMenor++;
     return;
    }    
   }
   this->freeVarEfectivo(a);
}

void MapsCacheDeVariables::errorIndCfn()
{
   printf("\nError: en índice de nivel\n");
   system("Pause");
   exit(1);
}

MAP_S_DATO *MapsCacheDeVariables::buscaVarFijo(MAP_S_DEFINE_VARIABLE *dv,int tam, int coma)
{
//printf(" fijo");
//getchar();
//if(MAP_S_declara_fijo(dv,a,tam,coma)) return 1;
//return 0;

   MapsGuardaFijo *guarda;
   MAP_S_DATO *a;
   int nivel;
   
   this->actualizaEstadistica();
   contEntrada++;
   nivel=dv->ep.nivel;
   guarda=this->buscaEnCacheFijo(tam,nivel);
   if(guarda!=NULL){
    a=guarda->generaVar();
    a->d->coma=coma;//cambia la coma
    return a;    
   }else{
    a=new MAP_S_DATO;
    if(MAP_S_declara_fijo(dv,a,tam,coma)){
     this->liberaParcialBuff();
     if(MAP_S_declara_fijo(dv,a,tam,coma)){
      this->liberaTotalBuff();
      if(MAP_S_declara_fijo(dv,a,tam,coma)){
       delete(a);
       return NULL;
      } 
     }
    } 
   }
   contEEfectiva++;
   if((a->dir_niv>=cfnN)||(a->dir_niv<=0)) this->errorIndCfn();
   (cfnCont[nivel][a->dir_niv])++;
   cfn[a->dir_niv]=nivel;
     
   return a;
}

MAP_S_DATO *MapsCacheDeVariables::buscaVarFlot(MAP_S_DEFINE_VARIABLE *dv,int mant, int exp)
{
//printf(" flot");
//getchar();
//if(MAP_S_declara_flotante(dv,a,mant,exp)) return 1;
//return 0;

   MapsGuardaFlot *guarda;
   MAP_S_DATO *a;
   int nivel,cont;
   
   this->actualizaEstadistica();
   contEntrada++;
   nivel=dv->ep.nivel;
   guarda=this->buscaEnCacheFlot(mant,exp,nivel);
   if(guarda!=NULL){
    a=guarda->generaVar();
    return a;    
   }else{
    a=new MAP_S_DATO;
    if(MAP_S_declara_flotante(dv,a,mant,exp)){
     this->liberaParcialBuff();
     if(MAP_S_declara_flotante(dv,a,mant,exp)){
      this->liberaTotalBuff();
      if(MAP_S_declara_flotante(dv,a,mant,exp)){
       delete(a);
       return NULL;
      } 
     }
    } 
   }
   contEEfectiva++;
   if((a->dir_niv_m>=cfnN)||(a->dir_niv_m<=0)) this->errorIndCfn();
   (cfnCont[nivel][a->dir_niv_m])++;
   cfn[a->dir_niv_m]=nivel;

   if((a->dir_niv_e>=cfnN)||(a->dir_niv_e<=0)) this->errorIndCfn();
   (cfnCont[nivel][a->dir_niv_e])++;
   cfn[a->dir_niv_e]=nivel;
  
   return a;
}

void MapsCacheDeVariables::freeVar(MAP_S_DATO *a)
{
//printf(" free ");
//getchar();
//MAP_S_free_var(a);
//return;
   this->actualizaEstadistica();
   contEntrada--;
   if(a->rr&MAP_S_PUNTO_FIJO) this->cargaEnCacheFijo(a,a->d->tam);
   if(a->rr&MAP_S_PUNTO_FLOTANTE) this->cargaEnCacheFlot(a,a->mantisa->tam);
}

void MapsCacheDeVariables::actualizaEstadistica()
{
   if(activaEstadistica){
    if(contEstadistica>=maxEstadistica) return;
    estadistica1[contEstadistica]=contEntrada;
    estadistica2[contEstadistica]=contEEfectiva;
    contEstadistica++;
   }
}

void MapsCacheDeVariables::cargaMaxEstadistica(int _maxEstadistica)
{
   maxEstadistica=_maxEstadistica;
}

void MapsCacheDeVariables::creaEstadistica()
{
   estadistica1=new int[maxEstadistica];
   estadistica2=new int[maxEstadistica];
}

int *MapsCacheDeVariables::devEstadistica1()
{
   return estadistica1;
}

int *MapsCacheDeVariables::devEstadistica2()
{
   return estadistica2;
}

int MapsCacheDeVariables::devMaxEstadistica()
{
   return maxEstadistica;
}

void MapsCacheDeVariables::cargaActivaEstadistica(int _activaEstadistica)
{
   activaEstadistica=_activaEstadistica;
}



/* #MapsDv
*/


MapsDv::MapsDv(void)
{ 
   niv=0;
   n_niveles=0;
   dv=NULL;  
   indicaDimAct=NULL;
   cache=NULL;  
} 

MapsDv::~MapsDv(void)
{  
} 

void MapsDv::cargaNiv(int _niv)
{
   niv=_niv;
}

void MapsDv::cargaDatos(int _niv,int _n_niveles,MAP_S_DEFINE_VARIABLE *_dv,int *_indicaDimAct,MapsCacheDeVariables *_cache)
{
   niv=_niv;
   n_niveles=_n_niveles;
   dv=_dv;
   cache=_cache;
   indicaDimAct=_indicaDimAct;
}

MapsDv MapsDv::devNivel(int nivel)
{
   MapsDv a=*this;
   
   if(nivel<=n_niveles) a.niv=nivel;
   else                 a.niv=0;

   return a;
}

int MapsDv::devNiv()
{
   return niv;
}

MAP_S_DEFINE_VARIABLE *MapsDv::devDv()
{
   return dv;
}

MAP_S_ELEMENTO_DE_PROCESAMIENTO *MapsDv::devEp(int _niv)
{
   if(_niv>n_niveles) return &(dv[niv].ep);
   return &(dv[_niv].ep);
}

int MapsDv::devTamNiv(int nivel)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep=this->devEp(nivel+1);
   
   return ep->n_2;
}

int MapsDv::devTamNiv()
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep=this->devEp(niv+1);
   
   return ep->n_2;
}

int MapsDv::devCantPalabras()
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep=this->devEp(niv),*ep_principal;
   
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   
   return ep_principal->map->bloque;
}

int MapsDv::devVIndicaDimAct()
{
   if(indicaDimAct==NULL) return 0;
   return *indicaDimAct;
}

void MapsDv::activaNiv()
{
   MAP_S_cambia_dc_fs(&(dv[niv].ep),MAP_SEL_DC);
}

void MapsDv::desactivaNiv()
{
   MAP_S_cambia_dc_fs(&(dv[niv].ep),MAP_NO_SEL_DC);
}


void MapsDv::imprime()
{
   printf("\nniv:%d ",niv);
   printf("\nn_niveles:%d ",n_niveles);
}


//       funciones sobrecargadas

void MapsDv::operator=(int num)
{
   if((num>n_niveles)||(num<0)) return;
   niv=num;
}

MapsDv MapsDv::operator+(int num)
{
   MapsDv v;
  
   v=*this; 
   v=this->niv+num;
   
   return v;
}

MapsDv MapsDv::operator-(int num)
{
   MapsDv v;
  
   v=*this; 
   v=this->niv-num;
   
   return v;
}

void MapsDv::operator++()
{
   MapsDv v;
  
   v=*this; 
   *this=v+1;
}

void MapsDv::operator--()
{
   MapsDv v;
  
   v=*this; 
   *this=v-1;
}


/* #MapsDimension
*/
MapsDimension::MapsDimension()
{     
   int i;
   const int nivMax=64;
   
   cont=0;
   nivelBasico=1;
   niveles=new int [nivMax];
   for(i=0;i<nivMax;i++) niveles[i]=0; 
   dv=NULL;
   numPal=1;
   tamVar=32;                 
   separacion=2;           
   indicaDimAct=0;   
}

MapsDimension::~MapsDimension()
{ 
   delete(niveles);
   MAP_S_libera_define_var(&(dv[0]));
   delete(dv);
   indicaDimAct=0;
}

void MapsDimension::cambiaNivelBasico(int _nivelBasico)
{
   if(_nivelBasico<=0) return;
   nivelBasico=MAP_S_calcula_valor_minimo_potencia_de_dos(_nivelBasico);
}

void MapsDimension::errorCrea()
{
   printf("\nError: al crear el bloque de memoria\n");
   system("Pause");
   exit(1);
}


void MapsDimension::errorTamVar()
{
   printf("\nError: tamaño de variable incorrecto\n");
   system("Pause");
   exit(1);
}

void MapsDimension::buscaErrorTamVar(int tam)
{
   if(tam>tamVar) this->errorTamVar();
}


void MapsDimension::creaNivel(int tam_nivel)
{
   if(tam_nivel<=1) return;//tiene q ser 2 o mayor
   niveles[cont]=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_nivel);
   cont++;
}

void MapsDimension::cargaNumPal(int _numPal)
{
   numPal=_numPal;
}

void MapsDimension::cargaTamVar(int _tamVar)
{
   tamVar=MAP_S_calcula_valor_minimo_potencia_de_dos(_tamVar);
}

void MapsDimension::cargaSeparacion(int _separacion)
{
   separacion=MAP_S_calcula_valor_minimo_potencia_de_dos(_separacion);
}

void MapsDimension::creaBloque(int _num_pal, int _tam_var, int _separacion)
{
   numPal=_num_pal;
   tamVar=_tam_var;                 
   separacion=_separacion;
   
   this->creaBloque();
}

void MapsDimension::creaBloque()
{
   MAP_S_DEFINE_VARIABLE *_dv=new MAP_S_DEFINE_VARIABLE [cont+2];
   int i,aux,cont2,*niveles2,j;
   int cfnHorizontal,cfnVertical,*cfn,**cfnCont;
   unsigned int cfo[]={
                       MAP_SC_REPITE_TODO,// método de repetición
                       MAP_SC_TODO,
                       MAP_SC_MUEV,
                       MAP_SC_MUEV,
                       MAP_SC_MUEV,
                       MAP_SC_FIN// Fin del arreglo
                      };//secuencia por defecto: MAP_SC_TODO,MAP_SC_MUEV,MAP_SC_MUEV,MAP_SC_MUEV,MAP_SC_TODO,MAP_SC_MUEV,MAP_SC_MUEV,MAP_SC_MUEV, ...

   if(nivelBasico==1){
    cont2=cont;
    niveles2=niveles;
   }
   else{
    cont2=cont+1;
    niveles2=new int[cont+1];
    niveles2[0]=nivelBasico; 
    for(i=0;i<cont;i++) niveles2[i+1]=niveles[i];   
   }
   switch(nivelBasico)
   {
    case 1: 
     cfo[2]=MAP_SC_FIN;// secuencia: MAP_SC_TODO,MAP_SC_TODO,MAP_SC_TODO,...
     break;
    case 2: 
     cfo[3]=MAP_SC_FIN;// secuencia: MAP_SC_TODO,MAP_SC_MUEV,MAP_SC_TODO,MAP_SC_MUEV,MAP_SC_TODO,MAP_SC_MUEV,...
   }
   //configuración de asignación de variables por nivel
   cfnHorizontal=separacion*2;
   cfnVertical=CANTIDAD_DE_BITS_MAP;
   aux=cfnHorizontal*cfnVertical+2;

   cfn=new int[aux];
   cfn[0]=cfnHorizontal;
   cfn[aux-1]=MAP_SC_N_FIN;
   for(i=1;i<(aux-1);i++) cfn[i]=0;  

   cfnCont=new int*[cont+2];
   for(i=0;i<(cont+2);i++) cfnCont[i]=new int[aux];
   for(j=0;j<(cont+2);j++)
    for(i=0;i<aux;i++) cfnCont[j][i]=0;   
   cache.cargaCfnHorizontal(cfnHorizontal);
   cache.cargaCfnVertical(cfnVertical);
   cache.cargaCfnN(cfnHorizontal*cfnVertical+1);
   cache.cargaCfn(cfn);
   cache.cargaCfnCont(cfnCont);
   cache.cargaTamVar(tamVar);
   
   for(i=0;i<=cont2;i++) MAP_S_inicializa(&(_dv[i]));   
   aux=1;
   for(i=0;i<cont2;i++) aux*=niveles2[i]; 
   if(MAP_S_crea_EP(&(_dv[0]),numPal,aux,tamVar,separacion,cfo,cfn)) this->errorCrea();

   for(i=0;i<cont2;i++) MAP_S_crea_sub_EP(&(_dv[i]),&(_dv[i+1]),niveles2[cont2-1-i]);
   //for(i=0;i<cont2;i++) MAP_S_crea_sub_EP(&(_dv[i]),&(_dv[i+1]),niveles2[i]);
   dv=_dv;
   indicaDimAct=1;
}


MapsDv MapsDimension::devNivel(int nivel)
{
   MapsDv a;
   
   if(nivel<=cont) a.cargaDatos(nivel,cont,dv,&indicaDimAct,&(this->cache));
   else            a.cargaDatos(0,cont,dv,&indicaDimAct,&(this->cache));

   return a;
}

MapsDv MapsDimension::devNivel()
{
   MapsDv a;

   a.cargaDatos(cont,cont,dv,&indicaDimAct,&(this->cache));

   return a;
}

int MapsDimension::devTamVar()
{
   return tamVar;
}

MapsCacheDeVariables *MapsDimension::devPCache()
{
   return &cache;
}

int MapsDimension::devCont()
{
   return cont;
}

void MapsDimension::comienzaEstadistica()
{
   cache.cargaActivaEstadistica(1);
}

void MapsDimension::finalizaEstadistica()
{
   cache.cargaActivaEstadistica(0);
}

int *MapsDimension::devEstadistica1()
{
   return cache.devEstadistica1();
}

int *MapsDimension::devEstadistica2()
{
   return cache.devEstadistica2();
}


// --------- SOBRECARGA ----------
void MapsDimension::operator[](int dim)
{
   this->creaNivel(dim);   
}



/* #MapsVar
*/

MapsVar::MapsVar()
{
   nivMax=0; 
   esAux=0;  
   esSubVar=0;
   a=NULL;
   d=new MapsDv;
}

MapsVar::MapsVar(const MapsVar &var,int noCopia)
{
   this->creaCopia(var,noCopia);
}

MapsVar::MapsVar(MapsVar *var,MapsVar *var2,int noCopia)
{
   if(var->esFlot())
    this->creaCopia(*var,noCopia);
   else 
    this->creaCopia(*var2,noCopia);
}

void MapsVar::creaCopia(const MapsVar &var,int noCopia)
{
   if(var.a==NULL){
    nivMax=0; 
    if(noCopia) esAux=1;
    else        esAux=0;
    a=NULL;
    d=new MapsDv;
    esSubVar=0;
    return;
   }
   if(var.esAux&&(noCopia!=2)){
    if(noCopia) esAux=1;
    else        esAux=var.esAux;
    a=var.a;
    d=var.d;
    nivMax=var.nivMax;
    esSubVar=var.esSubVar;
    return;
   } 
   this->creaCopia2(var);
   if(noCopia!=1){
    int i=d->devNiv();
    MAP_S_copia_n(d->devEp(i),var.a,a);    
   } 
   else esAux=1;  
}

MapsVar::~MapsVar()
{
   if(esAux) return;
   if(esSubVar){
    free(a->d);
    delete(d); 
    delete(a);   
    return;
   } 
   if(d->devVIndicaDimAct()){// se elimina solamente si no fue destruido el objeto MapsDimension
    if(a!=NULL) d->cache->freeVar(a);//this->freeVar();//MAP_S_free_var(a);
   }
   delete(d);
   //delete(a);
}

void MapsVar::errorRecet()
{
   printf("\nError: no se puede reasignar formato a una variable auxiliar \n");
   system("Pause");
   exit(1);
}

void MapsVar::recet()
{
   if(esAux) this->errorRecet();
   if(!esSubVar) d->cache->freeVar(a);//this->freeVar();//MAP_S_free_var(a);
   esSubVar=0;
   a=NULL;   
}

void MapsVar::cambiaComa(int coma)
{
   if(this->esFlot()) a->mantisa->coma=coma;
   else               a->d->coma=coma;
}

void MapsVar::activaAux()
{
   esAux=1;
}

void MapsVar::borraYActivaAux()
{
   this->borraAux();
   esAux=1;
}

void MapsVar::cargaDatos(int _nivMax,MAP_S_DATO *_a,MapsDv _d)
{
   nivMax=_nivMax;
   a=_a;
   *d=_d;
}

MapsDv MapsVar::devNivel()
{
   return *d; 
}

MAP_S_DEFINE_VARIABLE *MapsVar::devDv()
{
   MAP_S_DEFINE_VARIABLE *dv;
   int niv;
   MapsDv v=this->devNivel();
   
   niv=v.devNiv();
   dv=v.devDv();
      
   return &(dv[niv]);
}

int MapsVar::devInd(int nivel)
{
   if(nivel>=a->ep->nivel) return 0;
   return a->a_i_sel[nivel+1];
}

int MapsVar::devComa()
{
   if(this->esFlot()) return 0;
   else return a->d->coma;
}

void MapsVar::cambiaNiv(int nivel)
{
   if(nivel>nivMax) return;
   d->cargaNiv(nivel);
}

void MapsVar::cambiaNiv(MapsDv dv)
{
   if(dv.devNiv()>nivMax) return;
   d->cargaNiv(dv.devNiv());
}

void MapsVar::cambiaInd(int nivel,int ind)
{
   if(nivel>=nivMax) return;
   MAP_S_cambia_indice_de_variable(nivel+2,a,ind);
}

void MapsVar::cambiaInd(MapsDv dv,int ind)
{
   if(dv.devNiv()>=nivMax) return;
   MAP_S_cambia_indice_de_variable(dv.devNiv()+2,a,ind);
}

void MapsVar::cambiaInd(int ind)
{
   if(d->devNiv()>=nivMax) return;
   MAP_S_cambia_indice_de_variable(d->devNiv()+2,a,ind);
}

void MapsVar::cambiaMInd(int ind)
{
   MAP_S_cambia_dc_imv(a,ind);
}

void MapsVar::recetMInd()
{
   for(int i=1;i<=nivMax;i++) a->a_i_sel[i]=0;
}

void MapsVar::copiaMInd(const MapsVar &var)
{
   for(int i=1;i<=nivMax;i++) a->a_i_sel[i]=var.a->a_i_sel[i];
}


void MapsVar::creaSubM(const MapsVar &var)
{
   if(a!=NULL) this->recet();
   a=new MAP_S_DATO;   
   MAP_S_define_sub_var_m(var.a,a);
   nivMax=var.nivMax;
   *d=*(var.d);
   esSubVar=1;
   //this->copiaMInd(var);// no hace falta, tiene una copia de los indices, si cambia uno tambien cambia el otro
}

void MapsVar::creaSubE(const MapsVar &var)
{
   if(a!=NULL) this->recet();
   a=new MAP_S_DATO;   
   MAP_S_define_sub_var_e(var.a,a);
   nivMax=var.nivMax;
   *d=*(var.d);
   esSubVar=1;
}

void MapsVar::creaSubQ(const MapsVar &var,int pos)
{
   if(a!=NULL) this->recet();
   a=new MAP_S_DATO;   
   MAP_S_define_sub_var_q(var.a,a,pos);
   nivMax=var.nivMax;
   *d=*(var.d);
   esSubVar=1;
}

void MapsVar::creaSubQE(const MapsVar &var,int pos)
{
   if(a!=NULL) this->recet();
   a=new MAP_S_DATO;   
   MAP_S_define_sub_var_q_e(var.a,a,pos);
   nivMax=var.nivMax;
   *d=*(var.d);
   esSubVar=1;
}

void MapsVar::errorCrea()
{
   printf("\nError: al crear variable\n");
   system("Pause");
   exit(1);
}

void MapsVar::creaFijo(MapsDv v,int tam, int coma)
{
   if(a!=NULL) this->recet();
   MAP_S_DEFINE_VARIABLE *dv=v.devDv();
   int niv=v.devNiv();   
   
   nivMax=niv;
   *d=v;
   a=v.cache->buscaVarFijo(&(dv[niv]),tam,coma);
   if(a==NULL) this->errorCrea();
   //this->recetMInd();
}

void MapsVar::creaFlot(MapsDv v,int mant, int exp)
{
   if(a!=NULL) this->recet();
   MAP_S_DEFINE_VARIABLE *dv=v.devDv();
   int niv=v.devNiv();

   nivMax=niv;
   *d=v;
   a=v.cache->buscaVarFlot(&(dv[niv]),mant,exp);
   if(a==NULL) this->errorCrea();
   //this->recetMInd();
}

void MapsVar::creaFijo(MapsDv v)
{
   int tam;   
   
   tam=v.cache->devTamVar();

   this->creaFijo(v,tam,tam/2);
}

void MapsVar::creaFlot(MapsDv v)
{
   int mant,exp;   
   
   mant=v.cache->devTamVar();
   if(mant<=16) exp=mant/2;
   else if((mant==64)||(mant==32)) exp=mant/4;
   else exp=32;

   this->creaFlot(v,mant,exp);
}

void MapsVar::creaFijoQ(MapsDv v)
{
   this->creaFijo(v,1,0);
}



void MapsVar::creaCopia2(const MapsVar &var)// copia el formato
{
   esAux=0;
   esSubVar=0;
   d=new MapsDv;
   a=NULL;
   if(var.a->rr&MAP_S_PUNTO_FIJO){
    this->creaFijo(*(var.d),var.a->d->tam,var.a->d->coma);
   }
   else if(var.a->rr&MAP_S_PUNTO_FLOTANTE){
    this->creaFlot(*(var.d),var.a->mantisa->tam,var.a->exponente->tam);
   } 
}

void MapsVar::creaCopia(const MapsVar &var)
{
   this->creaCopia(var,2);// copia el formato y el contenido
}

void MapsVar::copiaContenido(const MapsVar &var)
{
   if(a==NULL) return;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_copia_n(d->devEp(min),var.a,a);   
}

void MapsVar::copiaFormato(const MapsVar &var)
{
//   this->creaCopia2(var);
   if(var.a->rr&MAP_S_PUNTO_FIJO){
    this->creaFijo(*(var.d),var.a->d->tam,var.a->d->coma);
   }
   else if(var.a->rr&MAP_S_PUNTO_FLOTANTE){
    this->creaFlot(*(var.d),var.a->mantisa->tam,var.a->exponente->tam);
   } 
}

void MapsVar::copiaFormatoFlot(const MapsVar &var)
{
   if(var.a->rr&MAP_S_PUNTO_FLOTANTE) this->creaFlot(*(var.d),var.a->mantisa->tam,var.a->exponente->tam);    
   else                               this->creaFlot(*(var.d));   
}

void MapsVar::copiaFormatoFijo(const MapsVar &var)
{
   if(var.a->rr&MAP_S_PUNTO_FIJO) this->creaFijo(*(var.d),var.a->d->tam,var.a->d->coma);   
   else                           this->creaFijo(*(var.d));   
}

void MapsVar::borraAux()
{
   if(esAux){  
    if(esSubVar) return;
    if(d==NULL) return;
    d->cache->freeVar(a);//this->freeVar();//MAP_S_free_var(a);
    delete(d); 
    //delete(a); 
   }
}

void MapsVar::imprime()
{
   MapsIndice _ind;
   
   _ind=*this;//guarda los índices
   MAP_S_imprime_s_dato(a);
   *this=_ind;//recupera los índices
}

void MapsVar::imprimeInt()
{
   MapsVar q,aux;   
   int tamVar=this->devTamMant();
   
   aux=*this;
   q.creaSubQ(aux,tamVar-1);
   
   printf("\n");
   for(int i=0;i<tamVar;i++){
    if(q.lee(0)) printf("1");
    else         printf("0");
    aux<<=1; 
   }      
}

MAP_S_DATO *MapsVar::devDato()
{
   return a;
}


void MapsVar::ifCopia(MapsVar q,MapsVar var)
{
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),niv3=q.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   if(niv3<min) min=niv3;
   MAP_S_si_q_es_uno_copia_n(d->devEp(min),q.a,var.a,a);

   q.borraYActivaAux();   
   var.borraYActivaAux();   
}

void MapsVar::ifNotCopia(MapsVar q,MapsVar var)
{
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),niv3=q.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   if(niv3<min) min=niv3;
   MAP_S_si_q_es_cero_copia_n(d->devEp(min),q.a,var.a,a);
   
   q.borraYActivaAux();   
   var.borraYActivaAux();   
}

double MapsVar::lee(int ind)
{
   if(this->devTamMant()>64){//para poder leer valores de variables de mas de 64 bits
    MapsVar aux;
    aux.creaFlot(*d,64,16);
    aux.copiaMInd(*this);
    aux=*this;
    return MAP_S_lee_flot_serie_n(d->devEp(0),aux.a,ind);
   }
   return MAP_S_lee_flot_serie_n(d->devEp(0),a,ind);
}

void MapsVar::escribe(int ind,double num)
{
   MAP_S_asig_flot_serie_n(d->devEp(0),a,num,ind);
}

void MapsVar::errorSoloFijo()
{
   printf("\nError: variable en coma flotante, donde se admite fijo\n");
   system("Pause");
   exit(1);
}   

void MapsVar::soloFijo()
{
   if(a->rr&MAP_S_PUNTO_FIJO) return;
   this->errorSoloFijo();
}

void MapsVar::soloFijo(const MapsVar &var)
{
   if((var.a->rr&MAP_S_PUNTO_FIJO)&&(a->rr&MAP_S_PUNTO_FIJO)) return;
   this->errorSoloFijo();
}

void MapsVar::errorSoloFlot()
{
   printf("\nError: variable en punto fijo, donde se admite flotante\n");
   system("Pause");
   exit(1);
}

void MapsVar::soloFlot()
{
   if(a->rr&MAP_S_PUNTO_FLOTANTE) return;
   this->errorSoloFlot();
}

int MapsVar::devNivMax()
{
   return nivMax;
}

int MapsVar::esFlot()
{
   if(a->rr&MAP_S_PUNTO_FLOTANTE) return 1;
   return 0;
}

void MapsVar::soloFlot(const MapsVar &var)
{
   if((var.a->rr&MAP_S_PUNTO_FLOTANTE)&&(a->rr&MAP_S_PUNTO_FLOTANTE)) return;
   this->errorSoloFlot();
}

int MapsVar::devTamMant()
{
   if(a->rr&MAP_S_PUNTO_FLOTANTE) return a->mantisa->tam;
   if(a->rr&MAP_S_PUNTO_FIJO) return a->d->tam;
   return 0;   
}

int MapsVar::devTamExp()
{
   if(a->rr&MAP_S_PUNTO_FLOTANTE) return a->exponente->tam;
   if(a->rr&MAP_S_PUNTO_FIJO) return a->d->tam;
   return 0;
}

int MapsVar::esQ()
{
   if(a->rr&MAP_S_PUNTO_FIJO) if(a->d->tam&1) return 1;    
   return 0;   
}

int MapsVar::esSr()
{
   return MAP_S_activa_sr();
}

int MapsVar::esSrb()
{
   return MAP_S_activa_srb();
}

void MapsVar::asignaUno()
{
   if(this->esSr()){//solo para sr
    *this=1;
    return;
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){    
    MapsVar q,e,m;
    int i=this->devTamMant();
    q.creaSubQ(*this,i-3);
    e.creaSubE(*this);
    m.creaSubM(*this);
    e=-i+3;
    m=0;
    q=1;             
    return;
   }
   *this=1;
}

MapsVar MapsVar::devMantDcb()
{
   MapsVar aux,mant;
   int tamMant=this->devTamMant();

   aux.creaFijo(*d,tamMant,0);
   mant.creaSubM(*this);

   aux=mant;
   aux.cambiaComa(tamMant-2);
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::devExpDcb()
{
   MapsVar aux,exp,aux2,dies;
   int tamMant=this->devTamMant();

   aux.creaFijo(*d,tamMant,tamMant/2);
   aux2.creaFijo(*d,tamMant,tamMant/2);
   dies.creaFlot(*d);
   exp.creaSubE(*this);

   dies=10;
   aux2=tamMant-2;
   aux=(exp+aux2)/dies.log2();
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::devExpDcbFlot()
{
   MapsVar aux,exp,aux2,dies;
   int tamMant=this->devTamMant();

   aux.creaFlot(*d);
   aux2.creaFijo(*d,tamMant,tamMant/2);
   dies.creaFlot(*d);
   exp.creaSubE(*this);

   dies=10;
   aux2=tamMant-2;
   aux=(exp+aux2)/dies.log2();
   
   aux.activaAux();
   return aux;
}

void MapsVar::devMantYExpDcb(MapsVar *mant,MapsVar *exp)
{
   MapsVar dies,aux,mantAux;
   int tamExp=this->devTamExp();

   aux.creaFlot(*d);
   exp->creaFijo(*d,tamExp,0);
   dies.creaFlot(*d);

   mantAux=this->devMantDcb();
   mant->copiaFormato(mantAux);
   *mant=mantAux;
   aux=this->devExpDcbFlot();
   *exp=aux;
   dies=10;
   *mant*=(aux-*exp).pow10()/dies;
   ++*exp;
}


// --------- SOBRECARGA ----------

void MapsVar::operator=(MapsVar var)
{
   if(a==NULL){
    this->creaCopia(var);
   }else{   
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
    if(niv1<niv2) min=niv1; else min=niv2; 
    _MAP_S_copia_n(d->devEp(min),var.a,a); 
   }   
      
   var.borraYActivaAux();
}


void MapsVar::operator+=(const MapsVar &var)
{
   *this=*this+var;
}

void MapsVar::operator-=(const MapsVar &var)
{
   *this=*this-var;
}

void MapsVar::operator*=(const MapsVar &var)
{
   *this=*this*var;
}

void MapsVar::operator/=(const MapsVar &var)
{
   *this=*this/var;
}

void MapsVar::operator<<=(int num)
{
   *this=*this<<num;
}

void MapsVar::operator>>=(int num)
{
   *this=*this>>num;
}

void MapsVar::operator|=(const MapsVar &var)
{
   *this=*this|var;
}

void MapsVar::operator&=(const MapsVar &var)
{
   *this=*this&var;
}

void MapsVar::operator^=(const MapsVar &var)
{
   *this=*this^var;
}

void MapsVar::operator=(double num)
{
   int min,niv1=d->devNiv();
   if(this->devTamMant()>64){//para poder asignar valores a variables de mas de 64 bits
    MapsVar aux;
    aux.creaFlot(*d,64,16);
    MAP_S_asig_flot_n(d->devEp(niv1),aux.a,num);
    *this=aux;
    return;
   }
   MAP_S_asig_flot_n(d->devEp(niv1),a,num);
   //if(this->esFlot()) this->normaliza();
}

MapsVar MapsVar::operator+(MapsVar var)
{
   MapsVar aux=MapsVar(&var,this,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();

   if(niv1<niv2) min=niv1; else min=niv2; 
   _MAP_S_suma_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);

   if(var.esFlot()) this->borraAux();
   else             var.borraAux();     
   var.activaAux();   
   return aux;
}

MapsVar MapsVar::operator-(MapsVar var)
{
   MapsVar aux=MapsVar(&var,this,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_resta_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   if(var.esFlot()) this->borraAux();
   else             var.borraAux();     
   if(!var.esAux)   var.activaAux();   
   return aux;
}

MapsVar MapsVar::operator*(MapsVar var)
{
   MapsVar aux=MapsVar(&var,this,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   _MAP_S_multiplicacion_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   if(var.esFlot()) this->borraAux();
   else             var.borraAux();     
   if(!var.esAux)   var.activaAux();   
   return aux;
}

MapsVar MapsVar::operator/(MapsVar var)
{
   MapsVar aux=MapsVar(&var,this,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   _MAP_S_division_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   if(var.esFlot()) this->borraAux();
   else             var.borraAux();     
   if(!var.esAux)   var.activaAux();   
   return aux;
}

MapsVar MapsVar::operator%(const MapsVar &var)
{
   MapsVar aux,var1,var2;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),tamVar=d->cache->devTamVar();
   
   if(niv1<niv2) min=niv1; else min=niv2;
   var1.creaFijo(*d,tamVar,0);
   var2.creaFijo(*d,tamVar,0); 
   aux.creaFijo(*d,tamVar,0);
   var1=*this;
   var2=var;
      
   aux=var1-(var1/var2)*var2;
   aux.cambiaNiv(min);

   aux.activaAux();
   return aux;
}

void MapsVar::operator++()
{
   this->soloFijo();
   int i=d->devNiv();
   
   MAP_S_incremento_n(d->devEp(i),a);
}

void MapsVar::operator--()
{
   this->soloFijo();
   int i=d->devNiv();
   
   MAP_S_decremento_n(d->devEp(i),a);
}

MapsVar MapsVar::operator-()
{
   MapsVar aux;
   int i=d->devNiv();
   
   aux=*this;
   MAP_S_invierte_n(d->devEp(i),aux.a);
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator~()
{
   this->soloFijo();
   MapsVar aux=MapsVar(*this,1);
   int i=d->devNiv();
   
   MAP_S_not_n(d->devEp(i),a,aux.a);
   
   return aux;
}

MapsVar MapsVar::operator<<(int num)
{
   this->soloFijo();
   MapsVar aux;
   int i=d->devNiv();
   
   aux=*this;
   MAP_S_desplazamiento_i_n(d->devEp(i),aux.a,num);
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator>>(int num)
{
   this->soloFijo();
   MapsVar aux;
   int i=d->devNiv();
   
   aux=*this;
   MAP_S_desplazamiento_d_n(d->devEp(i),aux.a,num);
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator|(const MapsVar &var)//or
{
   this->soloFijo(var);
   MapsVar aux=MapsVar(var,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   _MAP_S_or_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   return aux;
}

MapsVar MapsVar::operator&(const MapsVar &var)//and
{
   this->soloFijo(var);
   MapsVar aux=MapsVar(var,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_and_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   return aux;
}

MapsVar MapsVar::operator^(const MapsVar &var)//xor
{
   this->soloFijo(var);
   MapsVar aux=MapsVar(var,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_xor_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   return aux;
}

MapsVar MapsVar::operator!()
{
   this->soloFijo();
   if(this->esQ()){
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();
   
    MAP_S_not_n(d->devEp(i),a,aux.a);
   
    return aux;
   }
   MapsVar aux,q1;
   int i=d->devNiv();
   
   aux.creaFijo(*d,1,0);    
   q1.creaFijo(*d,1,0);    
   q1.copiaContenido(*this);
   
   MAP_S_not_n(d->devEp(i),q1.a,aux.a);

   this->borraAux();   
   aux.activaAux();
   return aux;
}


MapsVar MapsVar::operator&&(const MapsVar &var)
{
   this->soloFijo(var);
   if(this->esQ()&(var.a->d->tam)){
    MapsVar aux=MapsVar(var,1);
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_and_n(d->devEp(min),a,var.a,aux.a);
    aux.cambiaNiv(min);
   
    this->borraAux();   
    return aux;
   }
   MapsVar aux,q1,q2;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(*d,1,0);    
   q1.creaFijo(*d,1,0);    
   q2.creaFijo(*d,1,0);
   q1.copiaContenido(*this);
   q2=var;
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_and_n(d->devEp(min),q1.a,q2.a,aux.a);
   aux.cambiaNiv(min);

   this->borraAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator||(const MapsVar &var)
{
   this->soloFijo(var);
   if(this->esQ()&(var.a->d->tam)){
    MapsVar aux=MapsVar(var,1);
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_or_n(d->devEp(min),a,var.a,aux.a);
    aux.cambiaNiv(min);
   
    this->borraAux();   
    return aux;
   }
   MapsVar aux,q1,q2;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(*d,1,0);    
   q1.creaFijo(*d,1,0);    
   q2.creaFijo(*d,1,0);
   q1.copiaContenido(*this);
   q2=var;
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_or_n(d->devEp(min),q1.a,q2.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   aux.activaAux();
   return aux;
}
       
MapsVar MapsVar::operator==(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_igual_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator!=(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_igual_n(d->devEp(min),a,var.a,aux.a);
   MAP_S_not_n(d->devEp(min),aux.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator<=(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_menor_o_igual_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator>=(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_mayor_o_igual_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator<(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_menor_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator>(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   _MAP_S_mayor_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

void MapsVar::operator()(MapsVar q,const MapsVar &var)
{
   this->ifCopia(q,var);   
   q.activaAux();
}

/* Método de #MapsEspc */
void MapsVar::operator=(MapsEspc espc)
{
   int k,nPal=espc.devNPal(),nEle=espc.devNEle();

   espc.comparaFormato(this);// las variables tienen que tener el mismo formato
   espc.comienzoEscritura(*this);
   for(int j=0,k=0;j<nPal;j++){
    espc.cambiaIndPal(j);
    for(int i=0;i<nEle;i++,k++){
     espc.cambiaMIndNiv(i);
     espc.escribeInterno(k);
    }
   }
   espc.finEscritura(*this);

   espc.activaAux();
}

/* Método de #MapsDv */
void MapsVar::operator=(MapsDv dv)
{
   if(dv.devNiv()>nivMax) return;
   d->cargaNiv(dv.devNiv());
}

/* Método de #MapsNivel */
void MapsVar::operator=(MapsIndice _ind)
{
   for(int i=0;i<nivMax;i++) this->cambiaInd(i,_ind.devInd(i));
  
   _ind.activaAux();
}

/*
double MapsVar::operator[](int indElem)
{
   this->lee(indElem);
}

void MapsVar::operator()(int indElem,double num)
{  
   this->escribe(indElem,num);
}

void MapsVar::operator,(int ind)
{
   this->cambiaMInd(ind);
}
*/

MapsVar MapsVar::sqrt()
{
   MapsVar aux=MapsVar(*this,1);
   int i=d->devNiv();
   
   _MAP_S_raiz_cuadrada_n(d->devEp(i),a,aux.a);
   
   return aux;
}

MapsVar MapsVar::isPositive()
{
   if(this->esSr()){//solo para sr
    MapsVar aux_q;
    int i=d->devNiv();   
    aux_q.creaFijoQ(*d);
    MAP_S_mayor_o_igual_que_cero_n(d->devEp(i),a,aux_q.a);
    aux_q.activaAux();
    return aux_q;
   }
   MapsVar aux_q,q;
   int i=d->devNiv();
   
   aux_q.creaFijoQ(*d);
   q.creaSubQ(*this,this->devTamMant()-1);
   MAP_S_not_n(d->devEp(i),q.a,aux_q.a);

   aux_q.activaAux();
   return aux_q;
}

MapsVar MapsVar::isNegative()
{
   if(this->esSr()){//solo para sr
    MapsVar aux_q;
    int i=d->devNiv();   
    aux_q.creaFijoQ(*d);
    MAP_S_negativo_n(d->devEp(i),a,aux_q.a);
    aux_q.activaAux();
    return aux_q;
   }
   MapsVar aux_q,q;
   int i=d->devNiv();
   
   aux_q.creaFijoQ(*d);
   q.creaSubQ(*this,this->devTamMant()-1);
   MAP_S_copia_n(d->devEp(i),q.a,aux_q.a);

   aux_q.activaAux();
   return aux_q;
}

MapsVar MapsVar::isZero()
{
   MapsVar aux_q;
   int i=d->devNiv();
   
   aux_q.creaFijoQ(*d);
   MAP_S_si_es_cero_n(d->devEp(i),a,aux_q.a);

   aux_q.activaAux();
   return aux_q; 
}

MapsVar MapsVar::abs()
{
   MapsVar aux;

   aux.copiaFormato(*this);
   aux=*this;
   aux(aux.isNegative(),-aux);
   
   aux.activaAux();
   return aux; 
}

void MapsVar::normaliza()
{
   if(this->esSrb()) return;
   MapsVar aux,mant;

   aux=*this;
   mant.creaSubM(aux);
   mant=0;
   *this+=aux;         
}


/***********************************************/


/* potencia x a la y
*/
MapsVar MapsVar::pow(MapsVar var)
{
   if(this->esSrb()){//solo para sr y srb
    MapsVar aux=MapsVar(&var,this,1);
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
 
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_pow_n(d->devEp(min),a,var.a,aux.a);
    aux.cambiaNiv(min);

    if(var.esFlot()) this->borraAux();
    else             var.borraAux();     
    if(!var.esAux)   var.activaAux();   
    return aux;
   }
   MapsVar x,y,x_m,x_e,n1,uno,aux,aux1,acum,q,aux1_e,q1;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),tamVar=d->cache->devTamVar();
   int rep,i;
   
   rep=tamVar-3;   
   if(niv1<niv2) min=niv1; else min=niv2; 
   x.creaFlot(*d);
   y.creaFlot(*d);
   aux.creaFlot(*d);
   aux1.creaFlot(*d);
   uno.creaFlot(*d);
   acum.creaFlot(*d);
   n1.creaFijo(*d,tamVar,tamVar-2);
   q1.creaFijoQ(*d);
   q.creaSubQ(n1,tamVar-2);
   aux1_e.creaSubE(aux1);

   x=*this;
   y=var;
   x_m.creaSubM(x);
   x_e.creaSubE(x);
   
   uno.asignaUno();
   aux=(y-uno)*x_m.logInt2()+x_e*y;
   x_e=aux;   
   aux1=aux-x_e;
   
   q1=aux1.isNegative();
   aux1=aux1.abs();
   n1=aux1;
   acum=1;
   aux1.asignaUno();
   ++aux1_e;
   i=0;
   do{
    aux1=aux1.sqrt();
    n1<<=1;
    acum(q,acum*aux1);
    i++;   
   }while(i<rep);
   acum(q1,uno/acum);   
   aux=x*acum;
   aux.cambiaNiv(min);
   
   var.activaAux();
   aux.activaAux();
   return aux;
}

/* potencia x a la y
*/
MapsVar MapsVar::powInt(MapsVar var)
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(&var,this,1);
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
 
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_pow_n(d->devEp(min),a,var.a,aux.a);
    aux.cambiaNiv(min);

    if(var.esFlot()) this->borraAux();
    else             var.borraAux();     
    if(!var.esAux)   var.activaAux();   
    return aux;
   }
   MapsVar xpot,y_q,acum,x,y,x_e,y_e,negativo;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),tamVar=var.devTamMant();
   int rep,i;
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   rep=tamVar-2;
   y.creaFijo(*d,tamVar,0);
   y_q.creaSubQ(y,0);
   negativo.creaFijoQ(*d);
   x.copiaFormatoFlot(*this);
   x=*this;
   y=var;   
   negativo=y.isNegative();
   y(negativo,-y);//si es negativo, lo pasa a positivo
   
   xpot=x;
   acum.copiaFormatoFlot(x);
   acum=1;
   //parte entera
   i=0;
   do{
    acum(y_q,acum*xpot);
    y>>=1;
    xpot*=xpot;
    i++;
   }while(i<rep);   
   acum.cambiaNiv(min);
   
   xpot.asignaUno();
   acum(negativo,xpot/acum);//si var es negativo, el resultado es el recíproco
   
   var.activaAux();
   acum.activaAux();
   return acum;
}

/* potencia 2 a la y
*/
MapsVar MapsVar::pow2()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_pow2_n(d->devEp(i),a,aux.a);   
    return aux;
   }
   MapsVar aux;
   
   aux.copiaFormatoFlot(*this);   
   aux=2;
   aux=aux.pow(*this);
   
   aux.activaAux();
   return aux;
}

/* potencia 10 a la y
*/
MapsVar MapsVar::pow10()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_pow10_n(d->devEp(i),a,aux.a);   
    return aux;
   }
   MapsVar aux;
   
   aux.copiaFormatoFlot(*this);   
   aux=10;
   aux=aux.pow(*this);
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::logInt2()
{
   MapsVar b,acum,acumAux,q,n1,n2,n3,n4,sub;
   int tamVar=d->cache->devTamVar();
   int repm,i,j,tam;
   
   b.creaFijo(*d,tamVar,0);
   acum.creaFijo(*d,tamVar,0);
   acumAux.creaFijo(*d,tamVar,0);
   n1.creaFijo(*d,tamVar,0);
   n2.creaFijo(*d,tamVar,0);
   n3.creaFijo(*d,tamVar,0);
   n4.creaFijo(*d,tamVar,0);
   q.creaFijoQ(*d);
   tam=this->devTamMant();
   b=*this;
   
   for(i=1,j=0;j<32;j++,i<<=1) if(tam&i) break;
   
   i>>=1;
   j--;
   n2=0;
   n3=0;
   sub.creaSubQ(n3,j);
   sub=1;
   acum=1;
   acumAux=acum;
   for(;j>=0;j--,i>>=1){
    MapsVar qAux;
    n1=0;
    qAux.creaSubQ(n1,i);
    qAux=1;
    acumAux*=n1;
    q=acumAux<=b;
    n2(q,n2|n3);
    acum(q,acum*n1);
    acumAux(!q,acum);
    n3>>=1;
   }   

   repm=tamVar-2;
   acumAux=acum;
   acum.creaFlot(*d);
   acum=acumAux;
   acumAux=b;
   b.creaFlot(*d);
   b=acumAux;
   acumAux.creaFlot(*d);
   acumAux=acum;
   n1.creaFlot(*d);
   n1.asignaUno();
   sub.creaSubE(n1);
   ++sub;
   sub.creaSubQ(n3,tamVar-3);
   sub=1;   
   n4=0;   
   for(i=0;i<repm;i++){
    n1=n1.sqrt();
    acumAux*=n1;
    q=acumAux<=b;
    n4(q,n4|n3);
    acum(q,acum*n1);
    acumAux(!q,acum);
    n3>>=1;
   }         
   sub.creaSubM(acum);
   sub=n2;
   sub.creaSubE(acum);
   sub=0;
   acumAux.asignaUno();
   acum*=acumAux;//normaliza
   sub.creaSubM(acumAux);
   sub=n4;
   sub.creaSubE(acumAux);
   sub=-repm;
   acum=acum+acumAux;
  
   acum.activaAux(); 
   return acum;
}

/* Logaritmo de base 2
*/
MapsVar MapsVar::log2()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();    
    MAP_S_log2_n(d->devEp(i),a,aux.a);   
    return aux;   
   }
   MapsVar aux,aux_m,aux_e;
   
   aux.copiaFormatoFlot(*this);
   aux_m.creaSubM(aux);
   aux_e.creaSubE(aux);
   aux=*this;
   
   aux=aux_m.logInt2()+aux_e;
   
   aux.activaAux();
   return aux;
}

/* Logaritmo de base x
*/
MapsVar MapsVar::logx(MapsVar base)
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(&base,this,1);
    int min,niv1=d->devNiv(),niv2=base.d->devNiv();
 
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_logx_n(d->devEp(min),a,base.a,aux.a);
    aux.cambiaNiv(min);

    if(base.esFlot()) this->borraAux();
    else              base.borraAux();     
    if(!base.esAux)   base.activaAux();   
    return aux;
   }
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=base.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   aux.copiaFormatoFlot(*this);
   aux=base;
   aux=this->log2()/aux.log2();
   aux.cambiaNiv(min);
   
   base.activaAux();
   aux.activaAux();
   return aux;
}

/* Logaritmo natural
*/
MapsVar MapsVar::ln()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_ln_n(d->devEp(i),a,aux.a);   
    return aux;
   }
   MapsVar aux;
   
   aux.copiaFormatoFlot(*this);
   aux=2.7182818284590452354L;//aux=e;
   aux=this->log2()/aux.log2();
   
   aux.activaAux();
   return aux;
}

/* para el cálculo del seno y el coseno
*/
void MapsVar::sinAndCos(MapsVar *sr,MapsVar *cr)
{
   MapsVar ang,ang_q,sa,ca,sen,cos,uno;
   MapsVar sen_e,cos_e;
   int i,rep,tamVar=d->cache->devTamVar();

   cos.creaFlot(*d);
   sen.creaFlot(*d);
   sa.creaFlot(*d);
   ca.creaFlot(*d);
   uno.creaFlot(*d);
   ang.creaFijo(*d,tamVar,tamVar-2);
   ang_q.creaSubQ(ang,tamVar-2);

   ang=*this;
   rep=tamVar-3;

   sen_e.creaSubE(sen);
   cos_e.creaSubE(cos);
   
   uno.asignaUno();
   sa=1;
   ca=0;
   *sr=0;
   *cr=1;
   (*sr)(ang_q,sa);
   (*cr)(ang_q,ca);
   sa=*sr;
   ca=*cr;
   i=0;
   cos=0;
   do{
    sen=uno-cos;
    --sen_e;
    sen=sen.sqrt();
    cos=uno+cos;
    --cos_e;
    cos=cos.sqrt();

    ang<<=1;
    (*sr)(ang_q,sa*cos+sen*ca);
    (*cr)(ang_q,ca*cos-sa*sen);
    sa(ang_q,*sr);
    ca(ang_q,*cr);
    i++;
   }while(i<rep);
}

/* calcula la rotación en el rango de 360 grados, dependiendo de la escala, 
por ejemplo Pi, o grados
*/
void MapsVar::quitaRot(const MapsVar &escala)
{
   MapsVar esc,ent,aux;
   int tamVar=d->cache->devTamVar();
   
   esc.creaFlot(*d);
   aux.creaFlot(*d);
   ent.creaFijo(*d,tamVar,0);
   esc=escala;
   
   ent=*this/esc;
   aux=ent;
   *this-=esc*aux;
}

/* Calcula el seno y el coseno a partir 
de un ángulo y una escala
*/
MapsVar MapsVar::escalaSinAndCos(const MapsVar &escala,MapsVar *sen,MapsVar *cos)
{
   MapsVar aux2,aux2_e,q1,q2,*ang,*esc;
   
   aux2.creaFlot(*d);
   aux2_e.creaSubE(aux2);
   q1.creaFijoQ(*d);
   q2.creaFijoQ(*d);

   ang=cos;
   esc=sen;
   *esc=escala;//grados
   *ang=*this;
   ang->quitaRot(*esc);//deja el rango de 0 a 360 grados
   //aux2=0;
   //(*ang)(*ang<aux2,*esc-*ang);//pasa a positivo
   (*ang)(ang->isNegative(),*esc-*ang);//pasa a positivo
   aux2=*esc;
   --aux2_e;//180 grados
   q1=*ang<=aux2;//primer y segundo cuadrante
   --aux2_e;//90 grados
   q2=(*ang>=(*esc-aux2))||(*ang<=aux2);//primer y cuarto cuadrante
   (*ang)((q1)&&(!q2),aux2+aux2-*ang);//segundo cuadrante
   (*ang)((!q1)&&(!q2),*ang-aux2-aux2);//tercer cuadrante
   (*ang)((!q1)&&(q2),*esc-*ang);//cuarto cuadrante
   
   *ang=*ang/aux2;//ang esta en el rango de 0 a 90 grados, o 0 a pi/2
   ang->sinAndCos(sen,cos);
   (*sen)(!q1,-*sen);
   (*cos)(!q2,-*cos);
}


/* coseno
*/
MapsVar MapsVar::cos()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_cos_n(d->devEp(i),a,aux.a);   
    return aux;
   }
   MapsVar escala,sen,cos;
   
   escala.creaFlot(*d);
   sen.creaFlot(*d);
   cos.creaFlot(*d);

   //escala=360;// en grados
   escala=6.283185307179586476925286766559;// en radianes, 2 PI
   this->escalaSinAndCos(escala,&sen,&cos);
  
   cos.activaAux();
   return cos;
}

/* seno
*/
MapsVar MapsVar::sin()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_sin_n(d->devEp(i),a,aux.a);   
    return aux;
   }   
   MapsVar escala,sen,cos;
   
   escala.creaFlot(*d);
   sen.creaFlot(*d);
   cos.creaFlot(*d);

   //escala=360;// en grados
   escala=6.283185307179586476925286766559;// en radianes, 2 PI
   this->escalaSinAndCos(escala,&sen,&cos);
  
   sen.activaAux();
   return sen;
}

/* tangente
*/
MapsVar MapsVar::tan()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_tan_n(d->devEp(i),a,aux.a);   
    return aux;
   }
   MapsVar escala,sen,cos;
   
   escala.creaFlot(*d);
   sen.creaFlot(*d);
   cos.creaFlot(*d);

   //escala=360;// en grados
   escala=6.283185307179586476925286766559;// en radianes, 2 PI
   this->escalaSinAndCos(escala,&sen,&cos);
  
   sen=sen/cos;
   sen.activaAux();
   return sen;
}


/* #MapsEspc
*/

MapsEspc::MapsEspc()
{
   map=NULL;
   ep=NULL;
   actDir=0;
   actPos=1;
   pos=0;   
   esFlot=0;
   tamMant=0;
   coma=0;
   celdasMant=0;
   celdasExp=0;
   nPal=0;
   nEle=0;
   nEleTotal=0;//cantidad total de elementos
   mant=NULL;
   exp=NULL;
   esAux=0;   
}

MapsEspc::~MapsEspc()
{
   if(esAux) return;   
   int i;
   
   for(i=0;i<nEleTotal;i++) delete(mant[i]);
   if(nEleTotal) delete(mant);
   if(esFlot){
    for(i=0;i<nEleTotal;i++) delete(exp[i]);
    if(nEleTotal) delete(exp);
   }       
   if(nEleTotal) delete(activaNivel);
   if(nEleTotal) delete(tamSpcDir);
   if(nEleTotal) delete(despSpcDir);
   if(nEleTotal) delete(despSpcDirComp);
   if(nEleTotal) delete(mascSpcDir);
   if(nEleTotal) delete(mascSpcDir2);
}

void MapsEspc::recet()
{
   int i;

   for(i=0;i<nEleTotal;i++) delete(mant[i]);
   if(nEleTotal) delete(mant);
   if(esFlot){
    for(i=0;i<nEleTotal;i++) delete(exp[i]);
    if(nEleTotal) delete(exp);
   }       
   if(nEleTotal) delete(activaNivel);
   if(nEleTotal) delete(tamSpcDir);
   if(nEleTotal) delete(despSpcDir);
   if(nEleTotal) delete(despSpcDirComp);
   if(nEleTotal) delete(mascSpcDir);
   if(nEleTotal) delete(mascSpcDir2);
   map=NULL;
   ep=NULL;
   actDir=0;
   actPos=1;
   pos=0;   
   esFlot=0;
   tamMant=0;
   coma=0;
   celdasMant=0;
   celdasExp=0;
   nPal=0;
   nEle=0;
   nEleTotal=0;//cantidad total de elementos
   mant=NULL;
   exp=NULL;
   esAux=0;   
}

void MapsEspc::errorInicializa()
{
   printf("\nError: falta inicializar. \n");
   system("Pause");
   exit(1);
}

void MapsEspc::errorFormato()
{
   printf("\nError: el formato de la variable tiene que ser igual. \n");
   system("Pause");
   exit(1);
}

void MapsEspc::comparaFormato(MapsVar *var)
{
   MapsDv v=var->devNivel();
   int i=var->devTamExp();
   
   //if(!nEleTotal) this->errorInicializa();
   if(!nEleTotal) return;
   if(this->d.devNiv()!=v.devNiv()) this->errorFormato();
   if(coma!=var->devComa()) this->errorFormato();
   if(esFlot!=var->esFlot()) this->errorFormato();
   if(tamMant!=var->devTamMant()) this->errorFormato();
   i>>=3;
   if(!i) i=1;
   if(celdasExp!=i) this->errorFormato();
}

void MapsEspc::activaAux()
{
   esAux=1;
}

int MapsEspc::devNPal()
{
   return nPal;
}

int MapsEspc::devNEle()
{
   return nEle;
}

void MapsEspc::cambiaIndPal(int ind)
{
   dir&=mascIndice;   
   dir|=ind<<despIndice;
}

void MapsEspc::cambiaIndCel(int ind)
{
   dir&=mascIncDir;   
   dir|=(ind<<despIncDir)&mascIncDir2;
}

void MapsEspc::cambiaIndNiv(int nivel,int ind)
{
   dir&=mascSpcDir[nivel];   
   dir|=(ind<<despSpcDirComp[nivel])&(mascSpcDir2[nivel]);
}


void MapsEspc::cambiaMIndNiv(int ind)
{
   int i,indice,niv=d.devNiv();
   
   indice=ind;
   for(i=niv;i>0;i--){   
    this->cambiaIndNiv(i,indice);
    if(activaNivel[i]) indice>>=despSpcDir[i];
   }
}

void MapsEspc::calculaDir(MapsVar *var)
{
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO *fd;
   unsigned int primer_uno,dto;
   int i,j;
   
   if(actDir) return;// las direcciones ya fueron calculadas
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   map=ep_principal->map;
   msfo=&(ep_principal->msfo[pos]);   
   fd=msfo->p_ue.aux_der[0];
   dirDato=fd->dir_patron&(~fd->dato_patron);
   dirDato>>=3;
   dto=fd->dato_patron;
   dto=dto&(dto>>1);
   dto>>=3;
   tamIncDir=fd->tam>>1;
   despIncDir=0;
   for(i=0;(!(dto&(1<<i)))&&(i<32);i++);
   if(i<32) despIncDir=i;
   mascIncDir=~dto;
   mascIncDir2=~mascIncDir;

   tamIndice=d.devCantPalabras();
   dto=map->t_p_2;
   despIndice=0;
   for(i=0;(!(dto&(1<<i)))&&(i<32);i++);
   if(i<32) despIndice=i;
   mascIndice=~(map->m_p_2);
   mascIndice2=~mascIndice;
   dir=dirDato;

   i=d.devNiv()+1;
   activaNivel=new int[i];
   tamSpcDir=new int[i];
   despSpcDir=new int[i];
   despSpcDirComp=new int[i];
   mascSpcDir=new unsigned int[i];
   mascSpcDir2=new unsigned int[i];
   spcDir=0;
   for(i=d.devNiv();i>0;i--){
    int tam=d.devTamNiv(i-1);
    MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux=d.devEp(i);
    
    if(ep_aux->dc_sel==MAP_SEL_DC) activaNivel[i]=1;
    else                           activaNivel[i]=0;
    tamSpcDir[i]=tam;
    despSpcDir[i]=ep_aux->n_2_desp;    
    mascSpcDir[i]=~(ep_aux->m);
    dto=mascSpcDir2[i]=~(mascSpcDir[i]);
    despSpcDirComp[i]=0;
    for(j=0;(!(dto&(1<<j)))&&(j<32);j++);
    if(j<32) despSpcDirComp[i]=j;
    if(activaNivel[i]==0) spcDir|=((var->devInd(i-1))<<despSpcDirComp[i])&(mascSpcDir2[i]);
   }
   dir|=spcDir;
   actDir=1; 
}

void MapsEspc::creaMemoria(MapsVar *var)
{
   int i,j;
   unsigned int dto;

   if(nEleTotal) return;// la memoria ya fue creada
   if(esFlot){
    i=var->devTamMant();
    tamMant=i;
    i>>=3;
    if(!i) i=1;
    celdasMant=i;
    i=var->devTamExp();
    i>>=3;
    if(!i) i=1;
    celdasExp=i;
   }else{
    i=var->devTamMant();
    tamMant=i;
    i>>=3;
    if(!i) i=1;
    celdasMant=i;
    coma=var->devComa();
   }
   nEle=1;
   for(i=d.devNiv();i>0;i--){
    nEle*=d.devTamNiv(i-1);
   }
   nPal=d.devCantPalabras();   
   nEleTotal=nEle*nPal;
   mant=new unsigned char*[nEleTotal];
   for(i=0;i<nEleTotal;i++) mant[i]=new unsigned char[celdasMant];
   if(esFlot){
    exp=new unsigned char*[nEleTotal];
    for(i=0;i<nEleTotal;i++) exp[i]=new unsigned char[celdasExp];
   }
}

void MapsEspc::comienzoLectura(MapsVar var)
{
   int actExp;

   esFlot=var.esFlot();
   d=var.devNivel();
   ep=d.devEp(d.devNiv());
   actExp=0;// mantisa
   MAP_S_eysc_extrae_var_n(ep,var.devDato(),0,actExp,actPos,&pos);
   actPos=0;// pos ya fue leido
   if(esFlot){
    actExp=1;// exponente
    MAP_S_eysc_extrae_var_n(ep,var.devDato(),1,actExp,actPos,&pos);
   }
   MAP_S_eysc_comienzo_n(ep,actPos,&pos);

   this->calculaDir(&var);
   this->creaMemoria(&var);
   //acomoda la mantisa en las celdas, para la lectura
   MAP_S_eysc_ordena_para_la_salida_n(ep,celdasMant,0,pos);
   if(esFlot){
    //acomoda el exponente en las celdas, para la lectura
    MAP_S_eysc_ordena_para_la_salida_n(ep,celdasExp,1,pos);
   }           
                                                                
   var.activaAux();
}

void MapsEspc::finLectura(MapsVar var)
{
   MAP_S_eysc_restaura_n(ep,pos);
   
   var.activaAux();
}

void MapsEspc::comienzoEscritura(MapsVar var)
{
   int actExp;

   if(actPos){
    esFlot=var.esFlot();
    d=var.devNivel();
    ep=d.devEp(d.devNiv());
   }
   MAP_S_eysc_comienzo_n(ep,actPos,&pos);
   actPos=0;// pos ya fue leido

   this->calculaDir(&var);
   this->creaMemoria(&var);
                                                                
   var.activaAux();
}

void MapsEspc::finEscritura(MapsVar var)
{
   int actExp;

   MAP_S_eysc_ordena_para_la_entrada_n(ep,celdasMant,0,pos);
   if(esFlot){
    MAP_S_eysc_ordena_para_la_entrada_n(ep,celdasExp,1,pos);
   }
   MAP_S_eysc_restaura_n(ep,pos);
   actExp=0;// mantisa
   MAP_S_eysc_ingresa_var_n(ep,var.devDato(),0,actExp,pos);
   if(esFlot){
    actExp=1;// exponente
    MAP_S_eysc_ingresa_var_n(ep,var.devDato(),1,actExp,pos);
   }
   
   var.activaAux();
}

void MapsEspc::leeInterno(int ind)
{
   int celdas=celdasExp+celdasMant-1,j;
   
   for(int i=0;i<celdasMant;i++){
    this->cambiaIndCel(celdas-i);
    mant[ind][i]=lee_bloque_MAP(map,dir);
   }
   if(!esFlot) return;
   for(int i=celdasMant,j=0;i<=celdas;i++,j++){
    this->cambiaIndCel(celdas-i);
    exp[ind][j]=lee_bloque_MAP(map,dir);
   } 
}

void MapsEspc::escribeInterno(int ind)
{
   int celdas=celdasExp+celdasMant-1,j;

   if(esFlot)
    for(int i=0;i<=celdasExp;i++){
     this->cambiaIndCel(celdas-i);
     escribe_bloque_MAP(map,dir,exp[ind][i]);
    } 
   for(int i=celdasExp,j=0;i<=celdas;i++,j++){
    this->cambiaIndCel(celdas-i);
    escribe_bloque_MAP(map,dir,mant[ind][j]);
   } 
}

void MapsEspc::transformaDeFlotante64(double numero,long long int *n64,int tam,int *n32,int tam_e)
{
   double e,m;
   long double lm;

   MAP_convierte_flotante_d_en_exponente_y_mantisa_cc(numero,&e,&m,tam);
   lm=m;
   *n64=(long long int)lm;
   *n32=(int)e;
}

void MapsEspc::transformaDeFlotante32(double numero,int *n32,int tam,int *e32,int tam_e)
{
   double e,m;

   MAP_convierte_flotante_d_en_exponente_y_mantisa_cc(numero,&e,&m,tam);
   *n32=(int)m;
   *e32=(int)e;
}

double MapsEspc::transformaAFlotante64(unsigned long long int n64,int tam,unsigned int n32,int tam_e)
{
   double numero;
   long long int _n64=(long long int)n64;
   int _n32=(int)n32;
   
   if(tam<64){
    if(n64&(1LL<<(tam-1))){//negativo
     _n64=-1;
     _n64&=~((1LL<<tam)-1);
     _n64|=n64;
    }
   }   
   if(tam_e<32){
    if(n32&(1<<(tam_e-1))){//negativo
     _n32=-1;
     _n32&=~((1<<tam_e)-1);
     _n32|=n32;
    }
   }   
   MAP_convierte_exponente_y_mantisa_en_flotante_d((double)_n32,(double)_n64,&numero);

   return numero;
}

float MapsEspc::transformaAFlotante32(unsigned int n32,int tam,unsigned int e32,int tam_e)
{
   double numero;
   int _n32=(int)n32;
   int _e32=(int)e32;
   
   if(tam<32){
    if(n32&(1<<(tam-1))){//negativo
     _n32=-1;
     _n32&=~((1<<tam)-1);
     _n32|=n32;
    }
   }   
   if(tam_e<32){
    if(e32&(1<<(tam_e-1))){//negativo
     _e32=-1;
     _e32&=~((1<<tam_e)-1);
     _e32|=e32;
    }
   }
   MAP_convierte_exponente_y_mantisa_en_flotante_d((double)_e32,(double)_n32,&numero);

   return (float)numero;
}


double MapsEspc::lee(int ind)
{
   unsigned long long int n64=0;
   unsigned int n32=0;
   int tam,tam_e,i;
   
   tam=celdasMant<<3;// no tiene en cuenta cuando es menor de 8 bits
   tam_e=celdasExp<<3;
   for(i=0;i<celdasMant;i++){
    n64|=((unsigned long long int)mant[ind][i])<<(i<<3);
   }
   if(esFlot)
    for(i=0;i<celdasExp;i++){
     n32|=((unsigned int)exp[ind][i])<<(i<<3);
    }
   else{
    tam_e=8;
    n32=-coma;
   } 
   return this->transformaAFlotante64(n64,tamMant,n32,tam_e);
}

void MapsEspc::escribe(int ind,double num)
{
   long long int n64;
   int e32,n32;
   int /*tam,*/tam_e,i;
   
   //tam=celdasMant<<3;// no tiene en cuenta cuando es menor de 8 bits
   tam_e=celdasExp<<3;
   if(tamMant==64){
    this->transformaDeFlotante64(num,&n64,tamMant,&e32,tam_e);
    if(!esFlot){
     int dif=e32+coma;
     if(dif<0){
      dif=-dif;     
      if(dif<64) n64>>=dif;
      else n64>>=63;
     }
     else{
      if(dif<64) n64<<=dif;
      else n64=0;
     }
    }
    for(i=0;i<celdasMant;i++){
     mant[ind][i]=(unsigned char)(n64>>(i<<3));
    }
   }
   else{
    if(tamMant>64) return;// error, no puede convertir mas de 64 bits
    this->transformaDeFlotante32(num,&n32,tamMant,&e32,tam_e);
    if(!esFlot){
     int dif=e32+coma;
     if(dif<0){
      dif=-dif;     
      if(dif<32) n32>>=dif;
      else n32>>=31;
     }
     else{
      if(dif<32) n32<<=dif;
      else n32=0;
     }
    }
    for(i=0;i<celdasMant;i++){
     mant[ind][i]=(unsigned char)(n32>>(i<<3));
    }   
   }
   if(esFlot)
    for(i=0;i<celdasExp;i++){
     exp[ind][i]=(unsigned char)(e32>>(i<<3));
    }   
}


// Sobrecarga

void MapsEspc::operator=(MapsEspc *espc)
{
   map        =       espc->map;
   ep         =       espc->ep;

   dirDato    =       espc->dirDato;
   tamIndice  =       espc->tamIndice;
   despIndice =       espc->despIndice;
   mascIndice =       espc->mascIndice;
   mascIndice2=       espc->mascIndice2;
   tamIncDir  =       espc->tamIncDir;
   despIncDir =       espc->despIncDir;
   mascIncDir =       espc->mascIncDir;
   mascIncDir2=       espc->mascIncDir2;
   activaNivel=       espc->activaNivel;
   tamSpcDir  =       espc->tamSpcDir;
   despSpcDir =       espc->despSpcDir;
   despSpcDirComp=    espc->despSpcDirComp;
   mascSpcDir =       espc->mascSpcDir;
   mascSpcDir2=       espc->mascSpcDir2;
   spcDir     =       espc->spcDir;

   dir        =       espc->dir;
   
   esAux      =       espc->esAux;
   actDir     =       espc->actDir;
   actPos     =       espc->actPos;
   pos        =       espc->pos;
   esFlot     =       espc->esFlot;
   d          =       espc->d;
   celdasMant =       espc->celdasMant;
   celdasExp  =       espc->celdasExp;
   nPal       =       espc->nPal;
   nEle       =       espc->nEle;
   nEleTotal  =       espc->nEleTotal;
   mant       =       espc->mant;
   exp        =       espc->exp;
}

void MapsEspc::operator=(MapsEspc espc)
{
   this->recet();
   *this=&espc;   
   espc.activaAux();
}

void MapsEspc::operator=(MapsVar var)
{
   int k;

   if(nEleTotal) this->recet();
   this->comienzoLectura(var);
   for(int j=0,k=0;j<nPal;j++){
    this->cambiaIndPal(j);
    for(int i=0;i<nEle;i++,k++){
     this->cambiaMIndNiv(i);
     this->leeInterno(k);
    }
   }
   this->finLectura(var);

   var.activaAux();
}

/* #MapsIndice
*/

MapsIndice::MapsIndice()
{
   nivMax=0;
   indices=NULL;
}

MapsIndice::~MapsIndice()
{
   if(!nivMax) return;
   delete(indices);
}

void MapsIndice::recet()
{
   if(!nivMax) return;
   delete(indices);
   nivMax=0;
   indices=NULL;
}

void MapsIndice::activaAux()
{
   nivMax=0;
}

void MapsIndice::cambiaInd(int niv,int ind)
{
   if(niv>=nivMax) return;
   indices[niv]=ind;
}

void MapsIndice::cambiaInd(MapsDv &dv,int ind)
{
   if(dv.devNiv()>=nivMax) return;
   indices[dv.devNiv()]=ind;
}

int MapsIndice::devInd(int niv)
{
   if(niv>=nivMax) return 0;
   return indices[niv];
}

int MapsIndice::devInd(MapsDv &dv)
{
   if(dv.devNiv()>=nivMax) return 0;
   return indices[dv.devNiv()];
}

int MapsIndice::devTamNiv(int niv)
{
   return nivel.devTamNiv(niv);
}

int MapsIndice::devNivMax()
{
   return nivMax;
}

void MapsIndice::cambiaMInd(int ind)
{
   int _ind=ind,tamNiv;
   unsigned int mascara;
      
   for(int i=nivMax-1;i>=0;i--){
    tamNiv=nivel.devTamNiv(i);
    mascara=tamNiv-1;
    this->cambiaInd(i,_ind&mascara);
    for(int j=0;(j<32)&&(!(tamNiv&1<<j));j++,_ind>>=1);    
   } 
}

void MapsIndice::copiaMInd(MapsVar var)
{
   for(int i=0;i<nivMax;i++) indices[i]=var.devInd(i);
   
   var.activaAux();
}
   
// Sobrecarga

void MapsIndice::operator=(MapsVar var)
{
   this->recet();
   nivel=var.devNivel();
   nivMax=var.devNivMax();
   indices=new int[nivMax];   
   this->copiaMInd(var);

   var.activaAux();
}

/* #MapsDimensionBin
*/

MapsDimensionBin::MapsDimensionBin()
{
   elementos=1;
   niveles=0;   
}

void MapsDimensionBin::errorCont()
{
   printf("\nError: previa definicion de niveles \n");
   system("Pause");
   exit(1);
}

int MapsDimensionBin::devElementos()
{
   return elementos;
}

int MapsDimensionBin::devNiveles()
{
   return niveles;
}

void MapsDimensionBin::cargaElementos(int _elementos)
{
   elementos=MAP_S_calcula_valor_minimo_potencia_de_dos(_elementos);
}

void MapsDimensionBin::creaBloque()
{
   MapsDimension *dim=this;   
   
   if(this->devCont()) this->errorCont();
   for(niveles=0;(niveles<32)&&(!(elementos&(1<<niveles)));niveles++);   
   for(int i=0;i<niveles;i++) (*this)[2];
   
   dim->creaBloque();   
}

void MapsDimensionBin::creaBloque(int num_pal, int tam_var, int _separacion)
{
   MapsDimension *dim=this;  

   if(this->devCont()) this->errorCont();
   for(niveles=0;(niveles<32)&&(!(elementos&(1<<niveles)));niveles++);   
   for(int i=0;i<niveles;i++) (*this)[2];
   
   dim->creaBloque(num_pal,tam_var,_separacion);   
}

void MapsDimensionBin::creaBloqueBinario(int _elementos)
{
   elementos=MAP_S_calcula_valor_minimo_potencia_de_dos(_elementos);
   this->creaBloque();
}

/* #MapsVarBin
*/
void MapsVarBin::errorNoEsBinario()
{
   printf("\nError: no es un sistema con dimensiones de dos elementos\n");
   system("Pause");
   exit(1);
}

void MapsVarBin::calculaDatos(MapsVar var)
{  
   MapsDv dv=var.devNivel();
   niveles=dv.devNiv();   
   elem=1<<niveles;
   var.activaAux();
}

MapsVarBin::MapsVarBin()
{
   elem=0;
   niveles=0;
}

int MapsVarBin::devElem()
{
   return elem;
}

int MapsVarBin::devNiveles()
{
   return niveles;
}

void MapsVarBin::creaSubM(const MapsVar &var)
{
   MapsVar *varBase=this;
   
   varBase->creaSubM(var);
   this->calculaDatos(var);
}

void MapsVarBin::creaSubE(const MapsVar &var)
{
   MapsVar *varBase=this;
   
   varBase->creaSubE(var);
   this->calculaDatos(var);
}

void MapsVarBin::creaSubQ(const MapsVar &var,int pos)
{
   MapsVar *varBase=this;
   
   varBase->creaSubQ(var,pos);
   this->calculaDatos(var);
}

void MapsVarBin::creaSubQE(const MapsVar &var,int pos)
{
   MapsVar *varBase=this;
   
   varBase->creaSubQE(var,pos);
   this->calculaDatos(var);
}

void MapsVarBin::creaFijo(MapsDv _d,int tam, int coma)
{
   MapsVar *varBase=this;
   
   varBase->creaFijo(_d,tam,coma);
   this->calculaDatos(*this);
}

void MapsVarBin::creaFlot(MapsDv _d,int mant, int exp)
{
   MapsVar *varBase=this;
   
   varBase->creaFlot(_d,mant,exp);
   this->calculaDatos(*this);
}

void MapsVarBin::creaFijo(MapsDv _d)
{
   MapsVar *varBase=this;
   
   varBase->creaFijo(_d);
   this->calculaDatos(*this);
}

void MapsVarBin::creaFlot(MapsDv _d)
{
   MapsVar *varBase=this;
   
   varBase->creaFlot(_d);
   this->calculaDatos(*this);
}

void MapsVarBin::creaFijoQ(MapsDv _d)
{
   MapsVar *varBase=this;
   
   varBase->creaFijoQ(_d);
   this->calculaDatos(*this);
}

void MapsVarBin::cargaIndices()
{
   MapsVarBin n2;
   MapsDv niv=this->devNivel();
   int i,guardaNivel;
   
   guardaNivel=niv.devNiv();
   n2.copiaFormato(*this);
   *this=0;
   n2.asignaUno();
   for(i=0;i<niveles;i++){
    --niv;
    *this=niv;
    this->cambiaInd(1);
    *this|=n2;
    this->cambiaInd(0);
    n2<<=1;
   }
   n2.copiaMInd(*this);
   i--;
   for(;i>0;i--){
    ++niv;
    *this=niv;
    n2=*this;
    this->cambiaInd(1);
    n2.cambiaInd(0);
    *this|=n2;    
   }
   this->cambiaNiv(guardaNivel);
}

MapsVarBin MapsVarBin::desplazaIzq()
{
   MapsVarBin aux;
   MapsDv niv=this->devNivel();
   MapsIndice guardaIndices;
   int guardaNivel=niv.devNiv();
   
   guardaIndices=*this;
   aux.copiaFormato(*this);
   aux=0;
   for(int i=0;i<niveles;i++){
    --niv;
    aux=niv;
    aux.cambiaInd(1);
    this->cambiaInd(niv,0);
    aux=*this;
    aux.cambiaInd(0);       
    this->cambiaInd(niv,1);
   }
   niv=guardaNivel;//restaura
   aux=niv;
   *this=guardaIndices;
   
   aux.activaAux();
   return aux;
}

MapsVarBin MapsVarBin::desplazaDer()
{
   MapsVarBin aux;
   MapsDv niv=this->devNivel();
   MapsIndice guardaIndices;
   int guardaNivel=niv.devNiv();
   
   guardaIndices=*this;
   aux.copiaFormato(*this);
   aux=0;
   for(int i=0;i<niveles;i++){
    --niv;
    aux=niv;
    aux.cambiaInd(0);
    this->cambiaInd(niv,1);
    aux=*this;
    aux.cambiaInd(1);       
    this->cambiaInd(niv,0);
   }
   niv=guardaNivel;//restaura
   aux=niv;
   *this=guardaIndices;
   
   aux.activaAux();
   return aux;
}
 

// Sobrecarga
void MapsVarBin::operator=(const MapsVar &var)
{
   MapsVar *varBase=this;

   *varBase=var;
}

void MapsVarBin::operator=(double num)
{
   MapsVar *varBase=this;

   *varBase=num;
}

void MapsVarBin::operator=(const MapsEspc &espc)
{
   MapsVar *varBase=this;

   *varBase=espc;
}

void MapsVarBin::operator=(const MapsDv &dv)
{
   MapsVar *varBase=this;

   *varBase=dv;
}

void MapsVarBin::operator=(const MapsIndice &_ind)
{
   MapsVar *varBase=this;

   *varBase=_ind;
}

/* #MapsVarDoble
*/
MapsVarDoble::MapsVarDoble()
{
}

MapsVarDoble::~MapsVarDoble()
{
}

MapsVarDoble::MapsVarDoble(const MapsVarDoble &vd)
{
   a=vd.a;
   b=vd.b;
}

MapsVar MapsVarDoble::suma()
{
   MapsVar aux;
   
   aux=a+b;
   
   aux.activaAux();
   return aux;
}

void MapsVarDoble::clear()
{
   a.recet();
   b.recet();
}

void MapsVarDoble::operator=(const MapsVarDoble &vd)
{
   a=vd.a;
   b=vd.b;
}

void MapsVarDoble::operator+=(const MapsVarDoble &vd)
{
   *this=*this+vd;
}

void MapsVarDoble::operator-=(const MapsVarDoble &vd)
{
   *this=*this-vd;
}

void MapsVarDoble::operator*=(const MapsVarDoble &vd)
{
   *this=*this*vd;
}

MapsVarDoble MapsVarDoble::operator+(const MapsVarDoble &vd)
{
   MapsVarDoble aux;
   
   aux=a+vd.a;
   aux.b+=b+vd.b;
   
   return aux;   
}

MapsVarDoble MapsVarDoble::operator-(const MapsVarDoble &vd)
{
   MapsVarDoble aux;
   
   aux=a-vd.a;
   aux.b+=b-vd.b;
   
   return aux;   
}

MapsVarDoble MapsVarDoble::operator*(const MapsVarDoble &vd)
{
   MapsVarDoble aux1,aux2;
   
   aux1=a*vd.a;
   aux2=a*vd.b;
   aux1+=aux2;
   aux2=b*vd.a;
   aux1+=aux2;
   aux2.b=b*vd.b;
   aux1.b+=aux2.b;
   
   return aux1;
}
   
MapsVarDoble MapsVarDoble::operator-()
{
   a=-a;
   b=-b;
}

void MapsVarDoble::operator=(const MapsVar &var)
{
   MapsVar a_m,b_m,a_e,b_e,aux,signo,q;
   
   a.copiaFormatoFlot(var);
   b.copiaFormatoFlot(var);
   a_m.creaSubM(a);
   a_e.creaSubE(a);
   b_m.creaSubM(b);
   b_e.creaSubE(b);
   aux.copiaFormato(a_m);   
   q.creaSubQ(aux,(a.devTamMant()>>1)+2);
   
   a=var;
   b=0;
   a+=b;
   signo=a.isNegative();
   aux=0;
   q=1;
   --aux;
   b_m=a_m&aux;
   a_m&=~aux;
   b_m<<=(a.devTamMant()>>1)-6;
   b_e=-(a.devTamMant()>>1)+6;
   b_e+=a_e;
}       

/* #MapsVar
*/
void MapsVar::operator=(MapsVarDoble &vd)
{
   *this=vd.suma();
}



















//#include "map/spampa/spampa.cpp"
//#include "map/spampa/spampa.h"
#include<iostream.h>

void funcion_de_prueba()
{
   MapsDimension dim;
   MapsDv niv,niv1,niv2;
   MapsVar a,b,c,q1,q2,q3,i,j,k,l,subQ,aux;
   MapsVar a_m,a_e,b_m,b_e,c_m,c_e;
   MapsAsociativo asoc;
   char let;
   int num,tam_var=64,exponente;
   int cant_de_pal=1,dimens1=4,dimens2=2,dimens_total;
   //int cant_de_pal=1,dimens1=1,dimens2=1,dimens_total;
   
   dimens_total=dimens1*dimens2;
   dim.cambiaNivelBasico(2);
   dim.cargaNumPal(cant_de_pal);
   dim.cargaTamVar(tam_var);
   dim.cargaSeparacion(2);
   if(dimens1>1) dim[dimens1];
   if(dimens2>1) dim[dimens2];
   dim.creaBloque();

   niv=dim.devNivel();
   --niv;
   ++niv;
   //niv=0;
 
   exponente=tam_var/4;  
   cout<<"Primer Variable (F: punto flotante, D: punto fijo)"<<endl;
//   cin>>let;
   let='F';
   if((let=='F')||(let=='f')){
    cout<<"a Flotante 01"<<endl;
    a.creaFlot(niv,32,8);
    //a.creaFlot(niv);
   }else{
    cout<<"a Fijo"<<endl;
    //a.creaFijo(niv,tam_var,tam_var/2);
    a.creaFijo(niv);
   }
   cout<<" Segunda Variable"<<endl;
//   cin>>let;
   let='F';
   if((let=='F')||(let=='f')){
    cout<<"b Flotante"<<endl;   
    //b.creaFlot(niv,tam_var,exponente);
    b.creaFlot(niv);
   }else{
    cout<<"b Fijo"<<endl;
    //b.creaFijo(niv,tam_var,tam_var/2);
    b.creaFijo(niv);
   }
   cout<<" Tercer Variable"<<endl;
//   cin>>let;
   let='F';
   if((let=='F')||(let=='f')){
    cout<<"c Flotante"<<endl;
    c.creaFlot(niv,16,8);
    //c.creaFlot(niv);
   }else{
    cout<<"c Fijo"<<endl;
    c.creaFijo(niv,32,16);
    //c.creaFijo(niv);
   }
    
   //b.creaFlot(niv);
   //c.creaFlot(niv);
   q1.creaFijoQ(niv);
   q2.creaFijoQ(niv);
   q3.creaFijoQ(niv);
   i.creaFijo(niv,tam_var,0);
   j.creaFijo(niv,tam_var,0);
//   i.creaFijo(niv,tam_var,10);
//   j.creaFijo(niv,tam_var,15);
   k.creaFijo(niv,tam_var,0);
   l.creaFijo(niv,2,0);
   subQ.creaSubQ(k,0);
  
   a_m.creaSubM(a);
   a_e.creaSubE(a);
   b_m.creaSubM(b);
   b_e.creaSubE(b);
   c_m.creaSubM(c);
   c_e.creaSubE(c);
     
   cout<<" Manejo en serie y multidimensional"<<endl;
   getchar();
   for(int m=0;m<cant_de_pal;m++)
    for(int n=0;n<dimens_total;n++){
     a.cambiaMInd(n);
     a.escribe(m,n/10.0+m);
    }
   for(int m=0;m<cant_de_pal;m++)
    for(int n=0;n<dimens_total;n++){
     b.cambiaMInd(n);
     b.escribe(m,n*10+m/10.0);
     if(m==3) b.escribe(m,n*10+(m-1)/10.0);
    }
   a.imprime();  
   b.imprime();  
//   getchar();

   a.cambiaNiv(0);
   b.cambiaNiv(0);
   //c.cambiaNiv(0);
   a.cambiaMInd(3);
   b.cambiaMInd(3);
   //c.cambiaMInd(1);
   c=3;
   printf("\n\nSuma:\n");
   c.cambiaMInd(0);
   c=b.sqrt();
   cout<<"a+b, a posicion 2, b posicion 2"<<endl;   
   c.imprime();
   c_m.imprimeInt();
   c_e.imprimeInt();
   getchar();

   printf("\ni,j:");
   for(int m=0;m<cant_de_pal;m++)
    for(int n=0;n<dimens_total;n++){
     i.cambiaMInd(n);
     i.escribe(m,n);
    }
   for(int m=0;m<cant_de_pal;m++)
    for(int n=0;n<dimens_total;n++){
     j.cambiaMInd(n);
     j.escribe(m,n*16);
    }
   i.imprime();  
   j.imprime();  
//   getchar();
//   j=10000;

   i.cambiaNiv(0);
   j.cambiaNiv(0);
   //c.cambiaNiv(0);
   i.cambiaMInd(3);
   j.cambiaMInd(3);
   k=99;
   k.cambiaMInd(0);
   printf("\n\nOr:\n");
   k=j*i;
   cout<<"i|j, i posicion 2, j posicion 2"<<endl;   
   k.imprime();
   getchar();

}

void holaMundo()
{
   MapsDimension dim;
   MapsDv niv;
   MapsVar var;
   
   dim.creaBloque();
   niv=dim.devNivel();
   var.creaFlot(niv);
   
   cout<<"Hola Mundo"<<endl;
    
   getchar();   
}


main()
{
   MAPS_inicializa_el_sistema(1<<20);

   //holaMundo();
   funcion_de_prueba();

   MAPS_finaliza_el_sistema();
   
   exit(0);
}
