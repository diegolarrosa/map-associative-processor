/*
  VISUALIZA EL ORDEN DE LAS VARIABLES


  FECHA: 31-12-2004
  CREADOR: DIEGO GERARDO LARROSA
*/


#define POSICION_INICIAL_DE_X  4
#define POSICION_INICIAL_DE_Y 10

/* Imprime en modo texto */
int imprime_caracter_de_formato_de_operacion(unsigned int i,
                                             char car,
                                             int x_ad1,
                                             int x_ad2)
{
   int x,y,inv_x,aux_y;
   int x_ad;

   x=i>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   y=i&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO;

   inv_x=80-(x+x_ad1+x_ad2+POSICION_INICIAL_DE_X);
   if((inv_x<1)||(inv_x>80)) return 1;
   aux_y=y*2+POSICION_INICIAL_DE_Y;
   if((aux_y<1)||(aux_y>25)) return 1;
   
   gotoxy(inv_x,aux_y);
   cprintf("%c",car);
   
   return 0;
}

/* Funci¢n copiada para imprimir */
int _MAP_S_compara_formato_de_dato_con_la_pila(
           MAP_S_FORMATO_DE_OPERACION *msfo,// contiene la pila de datos
           unsigned int dto,// dato
           unsigned int dir,
           int tam)         // tama¤o del dato
{
   unsigned int m;// m scara para comparar dos datos
   int comp;
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

   sig=msfo->sig;
   while(sig!=NULL){
    m=~sig->fd.dato_patron;
    m&=~dto;
    if((dir&m)==((sig->fd.dir_patron)&m)){
     if(tam>sig->fd.tam) comp=4;// el dato de an lisis es mayor que el analizado
     else                comp=0;
     if(sig->fd.acceso&MAP_DATO_NO_MODIFICABLE) return comp|1;// intersecci¢n
     else                                       return comp|2;
    }
    sig=sig->sig;
   }

   return 0;
}

/* Visualiza formato de operaci¢n */
int MAP_S_visualiza_formato_de_operacion_escala(
           MAP_S_FORMATO_DE_OPERACION *msfo,// formato de operaci¢n
           int primer_uno,                  // primer uno de los datos
           int tam_op,                      // tama¤o de la operaci¢n
           unsigned int dir,                // direcci¢n del formato
           unsigned int dir_comp,           // direcci¢n del formato escalado
           int x_ad1,                       // posici¢n x adicional 1
           int x_ad2,                       // posici¢n x adicional 2
           int tam_dato,                    // tama¤o de dato de comparaci¢n
           unsigned int dto,                // dato de comparaci¢n
           int i_desp)
{
   int i,j,j1,j2,j3,i1;
   int tam_dato_bit,tam_op_bit;
   int primer_uno_bit;

   primer_uno_bit=primer_uno*CANTIDAD_DE_BITS_MAP;
   tam_dato_bit=tam_dato*primer_uno_bit;
   tam_op_bit=tam_op*CANTIDAD_DE_BITS_MAP;
   // Recorre todo el formato de operaci¢n, en busca de una ubicaci¢n.
   // El recorrido est  dise¤ado para optimizar el espacio de memoria en el
   //formato de operaci¢n
   for(j1=CANTIDAD_DE_BITS_MAP-1;j1>=0;j1--){
    // movimiento vertical
    for(j2=0;j2<primer_uno_bit;j2+=CANTIDAD_DE_BITS_MAP){
     // primer movimiento horizontal
     for(j3=0;j3<tam_op_bit;j3+=tam_dato_bit){
      // segundo movimiento horizontal
      i=j3|j2|j1|dir;
      i1=(j3>>i_desp)|j2|j1|dir_comp;
      j=_MAP_S_compara_formato_de_dato_con_la_pila(msfo,dto,i,tam_dato);
      if(j==1){// dato
       textcolor(9);
       imprime_caracter_de_formato_de_operacion(i1,'²',x_ad1,x_ad2);
      }
      else if(j==2){// auxiliar
       textcolor(10);
       imprime_caracter_de_formato_de_operacion(i1,'°',x_ad1,x_ad2);
      }
      else if(j==5){// dato de menor tama¤o
       textcolor(1);
       imprime_caracter_de_formato_de_operacion(i1,'°',x_ad1,x_ad2);
      }
      else if(j==6){
       textcolor(2);
       imprime_caracter_de_formato_de_operacion(i1,'°',x_ad1,x_ad2);
      }
      else{
       textcolor(7);
       imprime_caracter_de_formato_de_operacion(i1,'x',x_ad1,x_ad2);
      }
     }
    }
   }

   return 0;
}

/**/
int imprime_orden_de_variables_escala2(
                         MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,int inicio)
{
   int i,j,x,y;
   int tam_op,dir,dir_bit;
   int tam_comp;
   unsigned int dto_comp;
   int i_desp;
   unsigned int dir_comp,dir_bit_comp;
   int aux;

   if(ep->primer_uno<=2)      aux=4;
   else if(ep->primer_uno==4) aux=2;
   else                       aux=1;
   tam_comp=ep->tam_dato>>2;
   dto_comp=ep->dto&(ep->dto>>2);
   i_desp=indice_de_desplazamiento(tam_comp);
   dir=ep->tam_operacion*CANTIDAD_DE_BITS_MAP;
   dir_comp=(ep->tam_operacion>>i_desp)*CANTIDAD_DE_BITS_MAP;
   for(i=inicio,j=0;(i<ep->n_msfo)&&(j<aux);i++,j++){// imprime hasta cuatro
    dir_bit=dir*i;
    dir_bit_comp=dir_comp*i;
    x=80-(j*(ep->tam_operacion>>i_desp)+POSICION_INICIAL_DE_X+10+3*j);
    if((x>=1)&&(x<=80)){
     y=POSICION_INICIAL_DE_Y-2;
     if((y>=1)&&(y<=25)){
      gotoxy(x,y);
      textcolor(12);
      cprintf("Num Op:%4d",i);
     }
    }
    MAP_S_visualiza_formato_de_operacion_escala(
           &(ep->msfo[i]),ep->primer_uno,
           ep->tam_operacion,dir_bit,dir_bit_comp,
           3*j,-((ep->tam_operacion>>i_desp)*inicio),
           tam_comp,dto_comp,i_desp);
   }

   return 0;
}

/**/
int imprime_orden_de_variables_escala(MAP_S_DEFINE_VARIABLE *dv)
{
   char car,car1;
   int i,aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   ep=&(dv->ep);

   textbackground(0);
   clrscr();

   gotoxy(1,1);
   textcolor(14);
   cprintf("     MUESTRA LA UBICACIàN DE LAS VARIABLES");
   cprintf(" EN EL ELEMENTO DE PROCESAMIENTO: ");
   textcolor(7);
   gotoxy(2,3);
   cprintf(" Separaci¢n de las variables:");
   textcolor(15);
   cprintf(" %2d",ep->primer_uno);
   textcolor(7);
   gotoxy(2,4);
   cprintf(" Tama¤o m ximo de las variables:");
   textcolor(15);
   cprintf(" %5d",ep->tam_dato);
   textcolor(7);
   gotoxy(2,5);
   cprintf(" N£mero de celdas por operaci¢n:");
   textcolor(15);
   cprintf(" %5d",ep->tam_operacion);
   textcolor(7);
   gotoxy(2,6);
   cprintf(" N£mero de celdas del elemento de procesamiento:");
   textcolor(15);
   cprintf(" %5d",ep->tam_elemento_de_procesamiento);
   
   if(ep->primer_uno<=2)      aux=3;
   else if(ep->primer_uno==4) aux=1;
   else                       aux=0;
   i=0;
   imprime_orden_de_variables_escala2(ep,i);
   car=getch();
   car1=0;
   if(car==0) car1=getch();
   while(car!=27){
    if(car1==77){//derecha
     i--;
     if(i<0) i++;
    }
    else if(car1==75){//izquierda
     i++;
     if((i+aux)>=ep->n_msfo) i--;
    }
    else if(car1==72){//arriba
     i+=4;
     if((i+aux)>=ep->n_msfo){
      i=ep->n_msfo-1-aux;
      if(i<0) i=0;
     }
    }
    else if(car1==80){//abajo
     i-=4;
     if(i<0) i=0;
    }
    imprime_orden_de_variables_escala2(ep,i);
    car=getch();
    car1=0;
    if(car==0) car1=getch();
   }

   return 0;
}





/*                      IMPRIME PILAS                      */







#define IMPRIME_POS_X 2
#define IMPRIME_POS_Y 4

#define IMPRIME_CANTIDAD_DE_CARACTERES 16

/**/
int imprime_pila_de_s_dato(struct MAP_PILA_DE_S_DATO *p)
{
   int i,x;
   struct MAP_PILA_DE_S_DATO *sig;

   i=0;
   sig=p->sig;
   while(sig!=NULL){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y);
    printf("Û");
    sig=sig->sig;
    i++;
   }
   for(;i<IMPRIME_CANTIDAD_DE_CARACTERES;i++){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y);
    printf("°");
   }

   return 0;
}

/**/
int imprime_pila_de_formato_de_dato(MAP_S_FORMATO_DE_OPERACION *p)
{
   int i,x;
   struct MAP_S_PILA_DE_FORMATO_DE_DATO *sig;

   i=0;
   sig=p->sig;
   while(sig!=NULL){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y+2);
    printf("Û");
    sig=sig->sig;
    i++;
   }
   for(;i<IMPRIME_CANTIDAD_DE_CARACTERES;i++){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y+2);
    printf("°");
   }

   return 0;
}

/**/
int imprime_pila_de_formato_de_operacion(struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *p)
{
   int i,x;
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION *sig;

   i=0;
   sig=p->sig;
   while(sig!=NULL){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y+4);
    printf("Û");
    sig=sig->sig;
    i++;
   }
   for(;i<IMPRIME_CANTIDAD_DE_CARACTERES;i++){
    x=IMPRIME_POS_X+i;
    if((x<1)||(x>80)) break;
    gotoxy(x,IMPRIME_POS_Y+4);
    printf("°");
   }

   return 0;
}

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

/**/
int prueba_pilas()
{
   MAP_S_DATO d;
   int tam,coma;
   char car;
   struct MAP_PILA_DE_S_DATO psd;
   MAP_S_DEFINE_VARIABLE dv;
   MAP_S_FORMATO_DE_OPERACION msfo;
   struct MAP_PILA_DE_S_FORMATO_DE_OPERACION pfo;

   clrscr();// borra la pantalla

   gotoxy(1,1);
   printf("    Prueba MAP_PILA_DE_S_DATO                  ");
   tam=4;coma=0;
   MAP_S_comienzo_define_var(&dv);
   imprime_pila_de_s_dato(&dv.psd);
   car=getch();
   if(car==0) car=getch();
   while(car!=27){
    if((car=='a')||(car=='A'))
     MAP_S_define_var_fijo(&dv,&d,tam,coma,MAP_COMPLEMENTO_A_DOS);
    else if((car=='q')||(car=='Q'))
     MAP_S_quita_un_elemento_de_la_pila_de_s_dato(&dv.psd);
    imprime_pila_de_s_dato(&dv.psd);
    car=getch();
    if(car==0) car=getch();
   }

   gotoxy(1,1);
   printf("    Prueba MAP_S_PILA_DE_FORMATO_DE_DATO       ");
   MAP_S_inicializa_pila_de_formato_de_dato(&msfo);
   imprime_pila_de_formato_de_dato(&msfo);
   car=getch();
   if(car==0) car=getch();
   while(car!=27){
    if((car=='a')||(car=='A'))
     MAP_S_carga_pila_de_formato_de_dato(&msfo);
    else if((car=='q')||(car=='Q'))
     MAP_S_quita_un_elemento_de_la_pila_de_formato_de_dato(&msfo);
    imprime_pila_de_formato_de_dato(&msfo);
    car=getch();
    if(car==0) car=getch();
   }

   gotoxy(1,1);
   printf("    Prueba MAP_PILA_DE_S_FORMATO_DE_OPERACION  ");
   MAP_S_inicializa_pila_de_formato_de_operacion(&pfo);
   imprime_pila_de_formato_de_operacion(&pfo);
   car=getch();
   if(car==0) car=getch();
   while(car!=27){
    if((car=='a')||(car=='A'))
     MAP_S_carga_pila_de_formato_de_operacion(&pfo);
    else if((car=='q')||(car=='Q'))
     MAP_S_quita_un_elemento_de_la_pila_de_formato_de_operacion(&pfo);
    imprime_pila_de_formato_de_operacion(&pfo);
    car=getch();
    if(car==0) car=getch();
   }

   return 0;
}


