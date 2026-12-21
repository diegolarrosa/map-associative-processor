
/*Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û */
/*
     SISTEMA PARA MOSTRAR EL CONTENIDO DE LOS NUMEROS GRANDES
     --------------------------------------------------------

    Sirve para mostrar hasta 8 n£meros grandes, y compararlos entre si.


  TECLADO:
 - 'Escape': salir.
 - cursor: recorrido de los n£meros.

  PANTALLA:
 - 8 arreglos de numeros.
 - ¡ndices.

  EJEMPLO DE VISUALIZACIàN:

ÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛ
Û   PROGRAMA PARA MOSTRAR 8 NUMEROS GRANDES                                      Û
Û                                                                                Û
Û      Operaci¢n:  suma(d,a)                                                     Û
Û     32                                                              -32        Û
Û     ÚÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ¿        Û
Û 1   ³00111111111111111111111111111111,11111111111111111111111111111111³        Û
Û     ³                                                                 ³        Û
Û 2   ³00111111111111111111111111111111,11111111111111111111111111111111³        Û
Û     ³                                                                 ³        Û
Û 3   ³00111111111111111111111111111111,11111111111111111111111111111111³        Û
Û     ³                                                                 ³        Û
Û 4   ³00111111111111111111111111111111,11111111111111111111111111111111³        Û
Û     ³                                                                 ³        Û
Û 5   ³00111111111111111111111111111111,11111111111111111111111111111111³        Û
Û     ³                                                                 ³        Û
Û 6   ³00111111111111111111111111111111,11111111111111111111111111111111³        Û
Û     ³                                                                 ³        Û
Û 7   ³00111111111111111111111111111111,11111111111111111111111111111111³        Û
Û     ³                                                                 ³        Û
Û 8   ³00111111111111111111111111111111,11111111111111111111111111111111³        Û
Û     ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ        Û
Û                                                                                Û
Û                                                                                Û
Û                                                                                Û
Û                                                                                Û
ÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛÛ

*/

#include "f_ng.h"

int MAP_S_MNG_lee_bit(struct MAP_S_MNG_NUMERO *a, int i)
{
   int j,k,tam;
   
   if(a->q==0) return 0;
   if(a->cambia!=3) return 0;

   tam=a->p3.n/8;
   j=i>>3;
   if(j>=tam) return 0;
   k=1<<(i&0x7);
   
   if(a->p3.dcb[j]&k) return 1;
   else               return 0;
}

int MAP_S_MNG_escribe_bit(struct MAP_S_MNG_NUMERO *a, int i, int q)
{
   int j,k,tam;
   char aux;
   
   if(a->q==0) return 1;
   if(a->cambia!=3) return 1;

   tam=a->p3.n/8;
   j=i>>3;
   if(j>=tam) return 1;
   k=1<<(i&0x7);
   if(q) a->p3.dcb[j]=a->p3.dcb[j]|k;
   else  a->p3.dcb[j]=a->p3.dcb[j]&(~k);

   return 0;
}


/* Inicializa todo */
int MAP_S_MNG_inicializa(
              struct MAP_S_MNG_PANTALLA *pant,
              struct MAP_S_MNG_ARREGLO_DE_NUMEROS *a)
{
   int i,j,i_aux;
   int color;
   int pos_x_nivel;
   char cad_aux[256],cad_aux2[256];
//   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux1,*ep_aux2,
//                                   *ep_inf;// puntero del nivel inferior
//   struct MAP_DISTRIBUCION_COMPLEJA *p_aux;

   pant->c.a=a;

   pant->actualiza=1;
   pant->c.actualiza=1;
   pant->c.imprime_todo=1;
   // Inicializa color
   pant->color_fondo= MAP_S_MNG_FONDO_NEGRO;
   pant->color_letra1=MAP_S_MNG_BLANCO;// t¡tulos y palabras que no cambian
   pant->color_letra2=MAP_S_MNG_AMARILLO_CLARO;// ¡ndices
   pant->color_letra3=MAP_S_MNG_VERDE_CLARO;// valores seleccionables
   pant->color_letra4=MAP_S_MNG_BLANCO;// marcos
   pant->color_letra5=MAP_S_MNG_GRIS_CLARO;// texto simple
   pant->color_letra6=MAP_S_MNG_CELESTE;// texto resaltado

   pant->pos_tex_x=MAP_S_MNG_POS_CUADRO_X;
   pant->pos_tex_y=MAP_S_MNG_POS_CUADRO_Y-2;// posici¢n del texto

   sprintf(pant->cad_titulo,"PROGRAMA 1");
   // Inicializa cuadro
   pant->c.x=MAP_S_MNG_POS_CUADRO_X;
   pant->c.y=MAP_S_MNG_POS_CUADRO_Y;

   // inicializa ¡ndices
   pant->c.ind.pos_b_i_x=MAP_S_MNG_POS_CUADRO_X+64-4;// inicio
   pant->c.ind.pos_b_i_y=MAP_S_MNG_POS_CUADRO_Y-1;
   pant->c.ind.pos_b_f_x=MAP_S_MNG_POS_CUADRO_X-4;// fin
   pant->c.ind.pos_b_f_y=MAP_S_MNG_POS_CUADRO_Y-1;

   pant->c.n_x=64;
   pant->c.cantidad_de_palabras=MNG_C_DE_DCB;

   return 0;
}





/* Actualiza todos los valores del cuadro */
int MAP_S_MNG_actualiza_valores_cuadro(struct MAP_S_MNG_PANTALLA *pant)
{
   int i,j,i_aux,k,aux;
   int inicio,inicio_bloque;
   int coma,medio;
   //unsigned int masc;
   int escala;
   unsigned int spc_dato,spc_dir,dir,dir2;
   int color_letra,color_fondo;
   long double n;
   //MAP_S_DATO *d;
   //MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;
   struct MAP_S_MNG_CUADRO *cuad;

   cuad=&(pant->c);
   if(cuad->actualiza==0) return 0;// no actualiza
   if(cuad->imprime_todo==1){// inicia ¡ndices
    if(cuad->a->a[0].q){
     if(cuad->a->a[0].cambia==1)      coma=cuad->a->a[0].p1.coma;
     else if(cuad->a->a[0].cambia==0) coma=cuad->a->a[0].p2.coma;
     else if(cuad->a->a[0].cambia==3) coma=cuad->a->a[0].p3.coma;
    }
    else coma=0;
    medio=cuad->n_x/2;
    if(medio>coma) medio=coma;
    cuad->ind.i_b_inicio=0+coma-medio;
    cuad->ind.i_b_fin=cuad->n_x-1+coma-medio;
   }

   return 0;
}

/**/
int MAP_S_MNG_imprime_cadena(const char *cad, int max)
{
   int i,tam;

   tam=strlen(cad);
   for(i=tam;i<max;i++) cprintf(" ");
   cprintf("%s",cad);

   return 0;
}

/**/
int MAP_S_MNG_imprime_cuadro(struct MAP_S_MNG_CUADRO *cuad)
{
   int i,j,coma,q;
   int imprime_coma;

   for(i=0;i<8;i++){
    if(cuad->a->a[i].q){
     gotoxy(cuad->a->a[i].x_r,cuad->a->a[i].y_r);
     textbackground(cuad->a->a[i].color_fondo);
     textcolor(cuad->a->a[i].color_letra);
     if(cuad->a->a[i].cambia==1){
      coma=cuad->a->a[i].p1.coma;
      imprime_coma=0;
      for(j=cuad->ind.i_b_fin;j>=cuad->ind.i_b_inicio;j--){
       if((j>=0)&&(j<cuad->a->a[i].p1.n)){
        cprintf("%X",(cuad->a->a[i].p1.dcb[j])&0xf);
        if(j==coma){
         cprintf(",");
         imprime_coma=1;
        }
       }
       else cprintf(" ");
      }
      if(imprime_coma==0) cprintf(" ");
     }
     else if(cuad->a->a[i].cambia==0){

     }
     else if(cuad->a->a[i].cambia==3){
      coma=cuad->a->a[i].p3.coma;
      imprime_coma=0;
      for(j=cuad->ind.i_b_fin;j>=cuad->ind.i_b_inicio;j--){
       if((j>=0)&&(j<cuad->a->a[i].p3.n)){
        q=MAP_S_MNG_lee_bit(&(cuad->a->a[i]),j);
        cprintf("%X",q);
        if(j==coma){
         cprintf(",");
         imprime_coma=1;
        }
       }
       else cprintf(" ");
      }
      if(imprime_coma==0) cprintf(" ");
     }
    }
   }

   return 0;
}


/*********************************************************
                     IMPRIME
**********************************************************/
int MAP_S_MNG_imprime(struct MAP_S_MNG_PANTALLA *pant)
{
   int i,j,aux,i_aux,ind,iu;
   int k,q,cont;
   int pos_x_nivel,valor_de_desborde_nivel;
   int coma;
   char cad[81];
   struct MAP_S_MNG_CUADRO *cuad;

   cuad=&(pant->c);

   if(pant->actualiza){
    textbackground(pant->color_fondo);
    clrscr();
    textcolor(pant->color_letra1);
    gotoxy(pant->pos_tex_x,pant->pos_tex_y);
    cprintf("%s",pant->cad_titulo);
    // imprime marco
    gotoxy(pant->c.x,pant->c.y);
    cprintf("Ú");
    for(i=0;i<65;i++) cprintf("Ä");
    gotoxy(pant->c.x+66,pant->c.y);
    cprintf("¿");
    for(i=1;i<=8;i++){
     gotoxy(pant->c.x,pant->c.y+i);
     cprintf("³");
     gotoxy(pant->c.x+66,pant->c.y+i);
     cprintf("³");
    }
    gotoxy(pant->c.x,pant->c.y+9);
    cprintf("À");
    for(i=0;i<65;i++) cprintf("Ä");
    gotoxy(pant->c.x+66,pant->c.y+9);
    cprintf("Ù");
   }
   // cuadro
   if(cuad->actualiza){
    if(cuad->a->a[0].q){
     if(cuad->a->a[0].cambia==1)      coma=cuad->a->a[0].p1.coma;
     else if(cuad->a->a[0].cambia==0) coma=cuad->a->a[0].p2.coma;
     else if(cuad->a->a[0].cambia==3) coma=cuad->a->a[0].p3.coma;
    }
    else coma=0;
    textbackground(pant->color_fondo);
    // ¡ndices
    textcolor(pant->color_letra2);
    gotoxy(cuad->ind.pos_b_i_x,cuad->ind.pos_b_i_y);
    cprintf("%5d",cuad->ind.i_b_inicio-coma);
    gotoxy(cuad->ind.pos_b_f_x,cuad->ind.pos_b_f_y);
    cprintf("%5d",cuad->ind.i_b_fin-coma);
    MAP_S_MNG_imprime_cuadro(cuad);
   }
   // ubica el cursor
   gotoxy(1,1);

   // desactiva todo
   pant->actualiza=0;
   cuad->imprime_todo=0;
   cuad->actualiza=0;

   return 0;
}


/**/
int MAP_S_MNG_lee_caracter()
{
   char c;

   c=getch();
   if(c==27) return 27;
   while(kbhit()){
    c=getch();
    if(c==27) return 27;
   }
   if(c==0){
    c=getch();
    if(c==77)      return MAP_S_MNG_TEC_DERECHA;
    else if(c==75) return MAP_S_MNG_TEC_IZQUIERDA;
    else if(c==80) return MAP_S_MNG_TEC_ABAJO;
    else if(c==72) return MAP_S_MNG_TEC_ARRIBA;
    
    else if(c==73) return MAP_S_MNG_TEC_RETROCEDE_PAGINA;
    else if(c==81) return MAP_S_MNG_TEC_AVANZA_PAGINA;

    else if(c==71) return MAP_S_MNG_TEC_INICIO;
    else if(c==79) return MAP_S_MNG_TEC_FIN;

    else if(c==82) return MAP_S_MNG_TEC_INSERT;
    else if(c==83) return MAP_S_MNG_TEC_SUPR;
    
    else if(c==59) return MAP_S_MNG_TEC_F1;
    else if(c==60) return MAP_S_MNG_TEC_F2;
    else if(c==61) return MAP_S_MNG_TEC_F3;
    else if(c==62) return MAP_S_MNG_TEC_F4;
    else if(c==63) return MAP_S_MNG_TEC_F5;
    else if(c==64) return MAP_S_MNG_TEC_F6;
    else if(c==65) return MAP_S_MNG_TEC_F7;
    else if(c==66) return MAP_S_MNG_TEC_F8;
    else if(c==67) return MAP_S_MNG_TEC_F9;
   }

   return c;
}

int MAP_S_MNG_caracter_cursor(int car)
{
   if(car==MAP_S_MNG_TEC_IZQUIERDA) return 1;
   if(car==MAP_S_MNG_TEC_DERECHA) return 1;
   if(car==MAP_S_MNG_TEC_ARRIBA) return 1;
   if(car==MAP_S_MNG_TEC_ABAJO) return 1;

   return 0;
}

int MAP_S_MNG_caracter_pagina(int car)
{
   if(car==MAP_S_MNG_TEC_RETROCEDE_PAGINA) return 1;
   if(car==MAP_S_MNG_TEC_AVANZA_PAGINA) return 1;

   return 0;
}

int MAP_S_MNG_caracter_inicio_fin(int car)
{
   if(car==MAP_S_MNG_TEC_INICIO) return 1;
   if(car==MAP_S_MNG_TEC_FIN) return 1;

   return 0;
}

int MAP_S_MNG_caracter_supr(int car)
{
   if(car==MAP_S_MNG_TEC_SUPR) return 1;

   return 0;
}

int MAP_S_MNG_caracter_numero(int car)
{
   if((car>=48)&&(car<=57)) return 1;
   if(car=='-') return 1;
   if(car=='+') return 1;
   if(car=='.') return 1;

   return 0;
}

int MAP_S_MNG_caracter_signo(int car)
{
   if(car=='-') return 1;
   if(car=='+') return 1;

   return 0;
}

int MAP_S_MNG_caracter_punto(int car)
{
   if(car=='.') return 1;

   return 0;
}

int MAP_S_MNG_caracter_entrar(int car)
{
   if(car==13) return 1;

   return 0;
}

int MAP_S_MNG_caracter_insertar(int car)
{
   if(car==MAP_S_MNG_TEC_INSERT) return 1;

   return 0;
}

int MAP_S_MNG_caracter_espacio(int car)
{
   if(car==' ') return 1;

   return 0;
}

int MAP_S_MNG_caracter_para_operacion(int car)
{
   if(car=='a') return 1;
   if(car=='s') return 1;
   if(car=='d') return 1;
   if(car=='f') return 1;
   if(car=='A') return 1;
   if(car=='S') return 1;
   if(car=='D') return 1;
   if(car=='F') return 1;

   if(car=='q') return 1;
   if(car=='w') return 1;
   if(car=='e') return 1;
   if(car=='r') return 1;
   if(car=='Q') return 1;
   if(car=='W') return 1;
   if(car=='E') return 1;
   if(car=='R') return 1;

   return 0;
}


/* Imprime en otra cadena */
int MAP_S_MNG_imprime_cadena_en_cad(char *cad_s,const char *cad, int max)
{
   int i,tam;

   cad_s[0]='\0';
   tam=strlen(cad);
   for(i=tam;i<max;i++) strcat(cad_s," ");
   strcat(cad_s,cad);

   return 0;
}


int MAP_S_MNG_imprime_mensaje_de_espera(char *cad)
{
   gotoxy(MAP_S_MNG_POS_CUADRO_X+22,MAP_S_MNG_POS_CUADRO_Y+6);
   textcolor(MAP_S_MNG_ROJO_CLARO);
   cprintf("%s",cad);

   return 0;
}

/* Carga n£meros aleatorios */
/*
int MAP_S_MNG_aleatorio(MAP_S_DATO *v)
{
   int i,j;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_p;// elemento de procesamiento donde se realiza la operaci¢n
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP *map;
   unsigned int spc_dato,spc_dir,dir;
   long double num;

   if(v->ep==NULL) return 1;
   ep_p=v->ep;

   //MAP_S_calcula_formato_de_dato(ep_p,v,v->d,&fd_v);
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep_p);
   map=ep_principal->map;
   MAP_S_calcula_distribucion_compleja(ep_p,ep_principal,&spc_dato,&spc_dir);

   // escribe
   for(i=0;i<map->bloque;i++){
    for(j=0;j<map->t_p_2;j++){
     dir=j*ep_p->tam_elemento_de_procesamiento;
     if((spc_dato|spc_dir)!=(spc_dato|dir)){
      continue;
     }
     num=random()%100000;
     num/=1000.0f;
     if(random()%2) num=-num;
     if((random()%4)==0) num/=1000;
     if(v->rr&MAP_S_PUNTO_FIJO){
      MAP_asigna_flotante128_en_serie(map,i,dir,v->d,num);
     }
     if(v->rr&MAP_S_PUNTO_FLOTANTE){
      MAP_flot_d_asigna_en_serie(map,i,dir,dir,v->exponente,v->mantisa,num);
     }
    }
   }

   return 0;
}
*/



// Pase r pido MAP_S_MNG_operacion_
/* Funci¢n principal */
int MAP_S_MNG_muestra_el_contenido_de_variables_DCB(
              struct MAP_S_MNG_ARREGLO_DE_NUMEROS *a)
{
   int i;
   int car;
   int cambia;
   struct MAP_S_MNG_PANTALLA pant;

   if(a==NULL) return 1;
   
   MAP_S_MNG_inicializa(&pant,a);
   MAP_S_MNG_actualiza_valores_cuadro(&pant);

   MAP_S_MNG_imprime(&pant);
   car=MAP_S_MNG_lee_caracter();
   while(car!=27){
    cambia=1;
    if(MAP_S_MNG_caracter_cursor(car)){// cursor
     // recorre contenido de variables
     if(car==MAP_S_MNG_TEC_IZQUIERDA){//i_b_inicio,i_b_fin;
      pant.c.ind.i_b_inicio+=1;
      if(pant.c.ind.i_b_inicio>=pant.c.cantidad_de_palabras){
       pant.c.ind.i_b_inicio-=1;
       cambia=0;
      }
      else pant.c.ind.i_b_fin+=1;
     }
     else if(car==MAP_S_MNG_TEC_DERECHA){
      pant.c.ind.i_b_inicio-=1;
      if(pant.c.ind.i_b_inicio<0){
       pant.c.ind.i_b_inicio+=1;
       cambia=0;
      }
      else pant.c.ind.i_b_fin-=1;
     }
     else if(car==MAP_S_MNG_TEC_ARRIBA){
      pant.c.ind.i_b_inicio+=pant.c.n_x;
      if(pant.c.ind.i_b_inicio>=pant.c.cantidad_de_palabras){
       pant.c.ind.i_b_inicio-=pant.c.n_x;
       cambia=0;
      }
      else pant.c.ind.i_b_fin+=pant.c.n_x;
     }
     else if(car==MAP_S_MNG_TEC_ABAJO){
      pant.c.ind.i_b_inicio-=pant.c.n_x;
      if(pant.c.ind.i_b_inicio<0){
       pant.c.ind.i_b_inicio+=pant.c.n_x;
       cambia=0;
      }
      else pant.c.ind.i_b_fin-=pant.c.n_x;
     }
     if(cambia){
      pant.c.actualiza=1;
      MAP_S_MNG_actualiza_valores_cuadro(&pant);
     }
    }
    else if(MAP_S_MNG_caracter_pagina(car)){// retrocede p gina, avanza p gina
     if(car==MAP_S_MNG_TEC_AVANZA_PAGINA){
     }
     else if(car==MAP_S_MNG_TEC_RETROCEDE_PAGINA){
     }
    }
    else if(MAP_S_MNG_caracter_inicio_fin(car)){// inicio y fin
     if(car==MAP_S_MNG_TEC_FIN){
     }
     else if(car==MAP_S_MNG_TEC_INICIO){
     }
    }
    else if(MAP_S_MNG_caracter_supr(car)){// supr
    }
    else if(MAP_S_MNG_caracter_insertar(car)){// insert
     if(car==MAP_S_MNG_TEC_INSERT){
     }
    }
    else if(MAP_S_MNG_caracter_numero(car)){// 0-9, -, +, .
     if(MAP_S_MNG_caracter_signo(car)){// -, +
     }
     else if(MAP_S_MNG_caracter_punto(car)){// .
     }
     else{
     }
    }
    else if(MAP_S_MNG_caracter_entrar(car)){// intro
    }
    else if(MAP_S_MNG_caracter_espacio(car)){// espacio
    }
    else if(MAP_S_MNG_caracter_para_operacion(car)){// q,w,e,r, a,s,d,f
     if((car=='q')||(car=='Q')){// primera variable
     }
     else if((car=='w')||(car=='W')){
     }
     else if((car=='e')||(car=='E')){
     }
     else if((car=='r')||(car=='R')){
     }
     else if((car=='a')||(car=='A')){
     }
     else if((car=='s')||(car=='S')){
     }
     else if((car=='d')||(car=='D')){
     }
     else if((car=='f')||(car=='F')){
     }
    }
    else if((car=='c')||(car=='C')){// c, C
     // detecta los resultados incorrectos, cambiandolos de color
//     vg_detecta_resultados_incorrectos=!vg_detecta_resultados_incorrectos;
    }
    else if((car=='o')||(car=='O')){// o, O
    }
    MAP_S_MNG_imprime(&pant);
    car=MAP_S_MNG_lee_caracter();
   }

   return 0;
}


int MAP_S_MNG_crea_DCB(struct MAP_S_MNG_NUMERO *a, int n, int coma, int pos)
{
   a->q=1;
   a->x_r=MAP_S_MNG_POS_CUADRO_X+1;
   a->y_r=MAP_S_MNG_POS_CUADRO_Y+pos;
   // datos
   a->cambia=1;
   a->p1.n=n;
   a->p1.coma=coma;
   a->p1.dcb=calloc(sizeof(char),n);
   if(a->p1.dcb==NULL) a->q=0;// deshabilita el n£mero

   a->color_letra=MAP_S_MNG_VERDE_CLARO;
   a->color_fondo=MAP_S_MNG_FONDO_NEGRO;

   return 0;
}

int MAP_S_MNG_crea_BIN(struct MAP_S_MNG_NUMERO *a, int n, int coma, int pos)
{
   a->q=1;
   a->x_r=MAP_S_MNG_POS_CUADRO_X+1;
   a->y_r=MAP_S_MNG_POS_CUADRO_Y+pos;
   // datos
   a->cambia=3;
   a->p3.n=n;
   a->p3.coma=coma;
   a->p3.dcb=calloc(sizeof(char),n/8+1);
   if(a->p3.dcb==NULL) a->q=0;// deshabilita el n£mero

   a->color_letra=MAP_S_MNG_AZUL_CLARO;
   a->color_fondo=MAP_S_MNG_FONDO_NEGRO;

   return 0;
}

int MAP_S_MNG_inicializa_DCB(struct MAP_S_MNG_ARREGLO_DE_NUMEROS *a)
{
   int i;

   for(i=0;i<8;i++){
    a->a[i].q=0;
   }

   return 0;
}

int MAP_S_MNG_aleatorio_DCB(struct MAP_S_MNG_NUMERO *a, int k)
{
   int i;

   if(a->q==0) return 0;
   if(a->cambia!=1) return 0;

   for(i=0;i<a->p1.n;i++){
    a->p1.dcb[i]=i+k;
   }

   return 0;
}

int MAP_S_MNG_aleatorio_BIN(struct MAP_S_MNG_NUMERO *a, int k)
{
   int i,tam;

   if(a->q==0) return 0;
   if(a->cambia!=3) return 0;

   tam=a->p3.n/8;
   for(i=0;i<tam;i++){
    a->p3.dcb[i]=i+k;
   }

   return 0;
}

















/////////////////////////////////////////////////////////////////////
//                  PROCESAMIENTO DE DCB
//
/////////////////////////////////////////////////////////////////////
/*
int MAP_S_MNG_escribe_BIN(struct MAP_S_MNG_NUMERO *a, int ir, int q);
int MAP_S_MNG_escribe_DCB(struct MAP_S_MNG_NUMERO *a, int ir, int d);
int MAP_S_MNG_borra_DCB(struct MAP_S_MNG_NUMERO *a);
int MAP_S_MNG_asigna(struct MAP_S_MNG_NUMERO *a, double d);
int MAP_S_MNG_multiplica_por_dos_DCB(struct MAP_S_MNG_NUMERO *a);
int MAP_S_MNG_divide_por_dos_DCB(struct MAP_S_MNG_NUMERO *a);
int MAP_S_MNG_suma_DCB(struct MAP_S_MNG_NUMERO *a,
                       struct MAP_S_MNG_NUMERO *b,
                       struct MAP_S_MNG_NUMERO *c);
int MAP_S_MNG_copia(struct MAP_S_MNG_NUMERO *a, struct MAP_S_MNG_NUMERO *b,
                    struct MAP_S_MNG_NUMERO *aux1);

*/

/**/
int MAP_S_MNG_escribe_BIN(struct MAP_S_MNG_NUMERO *a, int ir, int q)
{//ir: posici¢n del arreglo a partir de la coma
 //q; dato a escribir
   if(a->cambia!=3) return 1;
   MAP_S_MNG_escribe_bit(a,ir+a->p3.coma,q);

   return 0;
}

/**/
int MAP_S_MNG_escribe_DCB(struct MAP_S_MNG_NUMERO *a, int ir, int d)
{//ir: posici¢n del arreglo a partir de la coma
 //d; dato a escribir
   if(a->cambia!=1) return 1;
   if((ir+a->p1.coma)<0) return 1;
   if((ir+a->p1.coma)>=a->p1.n) return 1;
   a->p1.dcb[ir+a->p1.coma]=d&0xf;

   return 0;
}

/**/
int MAP_S_MNG_borra_DCB(struct MAP_S_MNG_NUMERO *a)
{
   int i;

   if(a->cambia==1){
    for(i=0;i<a->p1.n;i++) a->p1.dcb[i]=0;
   } else if(a->cambia==0){
   
   } else if(a->cambia==3){
    for(i=0;i<(a->p3.n/8);i++) a->p3.dcb[i]=0;
   }

   return 0;
}

int MAP_S_MNG_multiplica_por_dos_DCB2(char *dcb)
{
   int i;

   for(i=0;i<64;i++){
    dcb[i]=dcb[i]<<1;
   }
   for(i=0;i<63;i++){
    if(dcb[i]>=10){
     dcb[i]-=10;
     dcb[i+1]+=1;
    }
   }

   return 0;
}

int MAP_S_MNG_divide_por_dos_DCB2(char *dcb)
{
   int i,q1,q2;

   q1=q2=0;
   for(i=63;i>=0;i--){
    q1=1&dcb[i];//impar
    dcb[i]=dcb[i]>>1;
    if(q2) dcb[i]+=5;
    q2=q1;
   }

   return 0;
}

int MAP_S_MNG_suma_DCB2(char *dcb1, char *dcb2, char *dcb3)
{
   int i;

   for(i=0;i<64;i++){
    dcb3[i]=dcb1[i]+dcb2[i];
   }
   for(i=0;i<63;i++){
    if(dcb3[i]>=10){
     dcb3[i]-=10;
     dcb3[i+1]+=1;
    }
   }

   return 0;
}

int MAP_S_MNG_transforma_a_DCB(struct MAP_S_MNG_NUMERO *a, int pe, int pf)
{
   int i;
   char dcb1[64],dcb2[64];

   if(a->cambia!=1) return 1;
   //reset
   for(i=0;i<64;i++){
    dcb1[i]=0;
    dcb2[i]=0;
   }
   dcb1[32]=1;
   for(i=0;i<32;i++){
    if(pe&(1<<i)){
     MAP_S_MNG_suma_DCB2(dcb1,dcb2,dcb2);
    }
    MAP_S_MNG_multiplica_por_dos_DCB2(dcb1);
   }
   //reset
   for(i=0;i<64;i++){
    dcb1[i]=0;
   }
   // parte fraccionaria
   dcb1[31]=5;
   for(i=31;i>=0;i--){
    if(pf&(1<<i)){
     MAP_S_MNG_suma_DCB2(dcb1,dcb2,dcb2);
    }
    MAP_S_MNG_divide_por_dos_DCB2(dcb1);
   }

   //copia
   MAP_S_MNG_borra_DCB(a);
   for(i=0;i<64;i++){
    MAP_S_MNG_escribe_DCB(a,i-32,(int)(dcb2[i]&0xf));
   }

   return 0;
}

/* Asigna un n£mero
*/
int MAP_S_MNG_asigna(struct MAP_S_MNG_NUMERO *a, double d)
{
   int i;
   int pe,pf;// parte entera y parte fraccionaria
   double aux;

   pe=d;
   // asignaci¢n simple
   aux=pe;
   if((d>=0)&&(d<16)&&(aux==d)){
    MAP_S_MNG_borra_DCB(a);
    if(a->cambia==1){
     MAP_S_MNG_escribe_DCB(a,0,(int)d);
    } else if(a->cambia==0){
    
    } else if(a->cambia==3){
     MAP_S_MNG_escribe_BIN(a,0,(int)d);
    }
    return 0;
   }
   //
   aux=d-pe;
   pf=aux*((double)(1<<30));
   pf<<=2;

   if(a->cambia==1){
    MAP_S_MNG_transforma_a_DCB(a,pe,pf);
   } else if(a->cambia==0){

   } else if(a->cambia==3){
    MAP_S_MNG_borra_DCB(a);
    for(i=0;i<32;i++){
     MAP_S_MNG_escribe_BIN(a,i,pe&(1<<i));
     MAP_S_MNG_escribe_BIN(a,i-32,pf&(1<<i));
    }
   }

   return 0;
}

/**/
int MAP_S_MNG_multiplica_por_dos_DCB(struct MAP_S_MNG_NUMERO *a)
{
   int i;

   if(a->cambia!=1) return 1;

   for(i=0;i<a->p1.n;i++){
    a->p1.dcb[i]=a->p1.dcb[i]<<1;
   }
   for(i=0;i<(a->p1.n-1);i++){
    if(a->p1.dcb[i]>=10){
     a->p1.dcb[i]-=10;
     a->p1.dcb[i+1]+=1;
    }
   }

   return 0;
}

/**/
int MAP_S_MNG_divide_por_dos_DCB(struct MAP_S_MNG_NUMERO *a)
{
   int i,q1,q2;

   if(a->cambia!=1) return 1;

   q1=q2=0;
   for(i=a->p1.n-1;i>=0;i--){
    q1=1&a->p1.dcb[i];//impar
    a->p1.dcb[i]=a->p1.dcb[i]>>1;
    if(q2) a->p1.dcb[i]+=5;
    q2=q1;
   }

   return 0;
}

/**/
int MAP_S_MNG_suma_DCB(struct MAP_S_MNG_NUMERO *a,
                       struct MAP_S_MNG_NUMERO *b,
                       struct MAP_S_MNG_NUMERO *c)
{
   int i;

   if(a->cambia!=1) return 1;
   if(b->cambia!=1) return 1;
   if(c->cambia!=1) return 1;
   if((a->p1.n!=b->p1.n)) return 1;
   if((a->p1.n!=c->p1.n)) return 1;

   for(i=0;i<a->p1.n;i++){
    c->p1.dcb[i]=a->p1.dcb[i]+b->p1.dcb[i];
   }
   for(i=0;i<(a->p1.n-1);i++){
    if(c->p1.dcb[i]>=10){
     c->p1.dcb[i]-=10;
     c->p1.dcb[i+1]+=1;
    }
   }

   return 0;
}

/* Cambia de binario a dcb
*/
int MAP_S_MNG_cambia_de_BIN_a_DCB(struct MAP_S_MNG_NUMERO *a,   // bin
                                  struct MAP_S_MNG_NUMERO *b,   // dcb
                                  struct MAP_S_MNG_NUMERO *aux1)// dcb
{
   int i;

   if((aux1->p1.n!=b->p1.n)||(aux1->p1.coma!=b->p1.coma)) return 1;
   if(a->cambia!=3) return 1;
   if(aux1->cambia!=1) return 1;
   if(b->cambia!=1) return 1;

   MAP_S_MNG_borra_DCB(b);
   MAP_S_MNG_borra_DCB(aux1);
   
   MAP_S_MNG_asigna(aux1,1);
//   dcb1[32]=1;
   for(i=a->p3.coma;i<a->p3.n;i++){
    if(MAP_S_MNG_lee_bit(a,i)){
     MAP_S_MNG_suma_DCB(aux1,b,b);
    }
    MAP_S_MNG_multiplica_por_dos_DCB(aux1);
   }
   //reset
   MAP_S_MNG_borra_DCB(aux1);

   // parte fraccionaria
   MAP_S_MNG_asigna(aux1,0.5);
   for(i=(a->p3.coma-1);i>=0;i--){
    if(MAP_S_MNG_lee_bit(a,i)){
     MAP_S_MNG_suma_DCB(aux1,b,b);
    }
    MAP_S_MNG_divide_por_dos_DCB(aux1);
   }

   return 0;
}

/* Copia a en b
*/
int MAP_S_MNG_copia(struct MAP_S_MNG_NUMERO *a, struct MAP_S_MNG_NUMERO *b,
                    struct MAP_S_MNG_NUMERO *aux1)
{
   int i;

   if(a->cambia==1){
   /////////////////////////
    if(b->cambia==1){
     if((a->p1.n==b->p1.n)&&(a->p1.coma==b->p1.coma)){
      for(i=0;i<a->p1.n;i++){
       b->p1.dcb[i]=a->p1.dcb[i];
      }
     }
    } else if(b->cambia==0){
    } else if(b->cambia==3){
     // cambia de dcb a binario
     
    }
   
   } else if(a->cambia==0){
   /////////////////////////
    if(b->cambia==1){
   
    } else if(b->cambia==0){
    } else if(b->cambia==3){
    }
   } else if(a->cambia==3){
   /////////////////////////
    if(b->cambia==1){
     // cambia de binario a dcb
     MAP_S_MNG_cambia_de_BIN_a_DCB(a,b,aux1);
    } else if(b->cambia==0){
    } else if(b->cambia==3){
     if((a->p1.n==b->p1.n)&&(a->p1.coma==b->p1.coma)){
      for(i=0;i<(a->p1.n/8);i++){
       b->p1.dcb[i]=a->p1.dcb[i];
      }
     }
    }
   }

   return 0;
}


/* Obtiene la coma */
int MAP_S_MNG_coma(struct MAP_S_MNG_NUMERO *a)
{
   int coma=0;

   if(a->cambia==1){
    coma=a->p1.coma;
   } else if(a->cambia==0){
    coma=a->p2.coma;
   } else if(a->cambia==3){
    coma=a->p3.coma;
   }
   
   return coma;
}

/* Obtiene la cantidad de cifras */
int MAP_S_MNG_tam(struct MAP_S_MNG_NUMERO *a)
{
   int tam=0;

   if(a->cambia==1){
    tam=a->p1.n;
   } else if(a->cambia==0){
    tam=a->p2.n;
   } else if(a->cambia==3){
    tam=a->p3.n;
   }
   
   return tam;
}







///////////////////////////////////////////////////////////////////
//          APLICACIONES PARA NUMEROS BINARIOS
//
///////////////////////////////////////////////////////////////////

int MAP_S_MNG_suma_BIN(struct MAP_S_MNG_NUMERO *a,
                       struct MAP_S_MNG_NUMERO *b,
                       struct MAP_S_MNG_NUMERO *c);

/**/
int MAP_S_MNG_suma_BIN(struct MAP_S_MNG_NUMERO *a,
                       struct MAP_S_MNG_NUMERO *b,
                       struct MAP_S_MNG_NUMERO *c)
{
   int i;

   if(a->cambia!=3) return 1;
   if(b->cambia!=3) return 1;
   if(c->cambia!=3) return 1;
   if((a->p3.n!=b->p3.n)) return 1;
   if((a->p3.n!=c->p3.n)) return 1;

   for(i=0;i<a->p3.n/8;i++){
    c->p3.dcb[i]=a->p3.dcb[i]+b->p3.dcb[i];
   }
   for(i=0;i<((a->p3.n/8)-1);i++){
    if(c->p3.dcb[i]>=16){
     c->p3.dcb[i]-=16;
     c->p3.dcb[i+1]+=1;
    }
   }

   return 0;
}



/*Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û Û */

