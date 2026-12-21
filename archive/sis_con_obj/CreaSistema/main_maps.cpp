/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego G. Larrosa
  Fecha: 24-08-2008
*/

//#include "map/spampa/spampa.h"
#include "map/spampa/spampa.cpp"

/* Normaliza
*/
int _MAP_S_normaliza_n(MAP_S_ELEMENTO_DE_PROCESAMIENTO *n_ep, MAP_S_DATO *a)
{
   // Psici¢n y tama¤o de operaciones
   int pos;// posici¢n del formato de operaci¢n
   MAP_FORMATO_DE_DATO fd_am,fd_ae;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p,*ep_p1;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP *map;
   MAP_FORMATO_DE_DATO *xtd1,*xtd2,*xtd3,*xtd4,*xtd5,// auxiliares de tama¤o doble
                       *x1,  *x2,  *x3,  *x4,  *x5,  // tama¤o normal
                       *y1,  *y2,  *y3,  *y4,  *y5,
                       *x_desborde;                  // de un bit
   MAP_FORMATO_DE_DATO x_aux,x_aux2;
   unsigned int spc_dato,spc_dir,dto_m,dto_e,dto_ant;
   int tam_m,tam_e,tam_ant;// tama¤o m ximo de la mantisa y el exponente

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

   // obtiene el m ximo tama¤o de la mantisa y el exponente
   tam_m=fd_am.tam;
   tam_e=fd_ae.tam;
   // obtiene el m ximo dto de la mantisa y el exponente
   dto_m=fd_am.dato_patron;
   dto_e=fd_ae.dato_patron;

   dto_ant=x1->dato_patron;
   tam_ant=x1->tam;
   // escala auxiliares
   MAP_S_escala_auxiliares_5(tam_m,dto_m,y1,y2,y3,y4,y5);// aux de la mantisa
   MAP_S_escala_auxiliares_5(tam_e,dto_e,x1,x2,x3,x4,x5);// aux del exponente

   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_am,y1,y4,&(ep_p->fd_mov1));
   MAP_S_traslada_y_escala(map,spc_dato,spc_dir,&fd_ae,x1,x4,&(ep_p->fd_mov1));
   //MAPL_escribe(map,spc_dato,spc_dir,y2,0);
   //MAPL_escribe(map,spc_dato,spc_dir,x2,0);

   //corrige el cero, escribiendo el mínimo valor en el exponente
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
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,x1,&fd_ae,x4,&(ep_p->fd_mov1));
   } else{// (tam_m>fd_am.tam)
    MAP_S_traslada_y_escala(map,spc_dato,spc_dir,x1,y2,y3,xtd5);

    MAPOLUSE_transforma_punto_flotante(map,spc_dato,spc_dir,y1,y2,y3,y4,
             fd_am.dato_patron,fd_ae.dato_patron,fd_am.tam);
    y1->tam=fd_am.tam; y1->dato_patron=fd_am.dato_patron;
    MAPLUSE_mueve(map,spc_dato,spc_dir,y1,&fd_am,&(ep_p->fd_mov1));
    MAP_S_escala_auxiliares_2(tam_e,dto_e,y2,y3);// aux del exponente
    MAP_S_escala_y_traslada(map,spc_dato,spc_dir,y2,&fd_ae,y4,&(ep_p->fd_mov1));
   }
   // restaura escalado
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,x1,x2,x3,x4,x5);// aux de la mantisa
   MAP_S_escala_auxiliares_5(tam_ant,dto_ant,y1,y2,y3,y4,y5);// aux de la mantisa

   return 0;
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
   c.cambiaMInd(1);
   i=2;
   c=b/a;
   c*=i;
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
