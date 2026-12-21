/*****************************************************************************

        FUNCIONES PARA LA VISUALIZACI‡N DEL PROCESO

CREADOR: DIEGO GERARDO LARROSA,
FECHA:  13-07-04
*****************************************************************************/
#define CC 32//cantidad de celdas visualizadas

#include<stdio.h>

#define MAX_TAM__CAD_LINEA 1024//m†ximo tama§o de la l°nea

#define MAXIMA_CANTIDAD_DE_DATOS 32

#include "map/map2.c"

///////////////////////////////////////////////////////////////////////////////
//Declaraci¢n de funciones
int rellena_con_caracter(char c,int hasta);
int imprime_comentario(int x, int y, int alto, int ancho,
                       const char car, const char *s);

int rellena_con_caracter(char c,int hasta)
{
   int i,r;
   char resto[81];

   i=wherex();
   for(r=i;i<=hasta;i++){
    resto[i-r]=c;
    resto[i-r+1]='\0';
   }
   if(r<=hasta) cprintf("%s",resto);

   return 0;
}

int imprime_comentario(int x, int y, int alto, int ancho,
                           const char car, const char *s)
{
   int i,j,cont,cont_ancho,cont_palabra;
   int imprime_palabra;
   int color_letra=10,color_caracter=7;
   char cad[80]="";

   //imprime estructura
   textcolor(color_caracter);
   gotoxy(x,y);
   for(i=x;i<=(ancho+x);i++) cprintf("%c",car);
   gotoxy(x,y+alto);
   for(i=x;i<=(ancho+x);i++) cprintf("%c",car);

   for(i=y+1;i<(alto+y);i++){ gotoxy(x,i); cprintf("%c",car);}
   for(i=y+1;i<(alto+y);i++){ gotoxy(x+ancho,i); cprintf("%c",car);}

   //imprime texto
   textcolor(color_letra);
   cont=0;
   imprime_palabra=0;
   cont_palabra=0;
   for(j=y+1;j<(alto+y);j++){
    gotoxy(x+1,j);
    cont_ancho=0;
    do{
       if(imprime_palabra){
        if(cad[cont_palabra]=='\0'){
         imprime_palabra=0;
         cont_palabra=0;
         if(s[cont]=='\0') return 0;//£ltima palabra
        }
        else{
         cprintf("%c",cad[cont_palabra]);
         cont_ancho++;
         cont_palabra++;
        }
       }
       else{
        for(i=0;(i<79)&&(s[cont]!='\0');i++){
         cad[i]=s[cont]; cad[i+1]='\0';
         cont++;
         if(s[cont-1]==' ') break;
        }
        imprime_palabra=1;
        if(cont_ancho!=0) if((cont_ancho+i)>=ancho) break;
       }
      }while(cont_ancho<(ancho-1));
   }
   
   return 0;
}
///////////////////////////////////////////////////////////////////////////////

int pos_x(int x)//arreglo
{
  char arreglo[CC+16]=
       {  0, 2, 4, 6,  8,10,12,14, 16,18,20,22, 24,26,28,30,
         32,34,36,38, 40,42,44,46, 48,50,52,54, 56,58,60,62
       };
  if((x>=32)||(x<0)) exit(2);

  return arreglo[(CC-x-1)%32]+2;
}

int pos_y(int y)//arreglo
{
  return 3;
}

int imprime_estructura_MAP_base_32x8(int y)
{
  int i,j,x,k;
  int a,b,c=CC*2+1;

  x=1; b=16;

  gotoxy(x,y);cprintf("…");gotoxy(x,y+1);cprintf("∫");
  for(i=1;i<c;i++)
     {
      gotoxy(i+x,y);cprintf("ƒ");
      i++;
      if(i%b) {
       gotoxy(i+x,y);cprintf("¬");gotoxy(i+x,y+1);cprintf("≥");
      }
      else {
       gotoxy(i+x,y);cprintf("À");gotoxy(i+x,y+1);cprintf("∫");
      }
     }
  gotoxy(i+x-1,y);cprintf("ª");gotoxy(i+x-1,y+1);cprintf("∫");


  gotoxy(x,y+2);cprintf("Ã");gotoxy(x,y+3);cprintf("∫");
  for(i=1;i<c;i++)
     {
      gotoxy(i+x,y+2);cprintf("ƒ");
      i++;
      if(i%b) {
       gotoxy(i+x,y+2);cprintf("≈");gotoxy(i+x,y+3);cprintf("≥");
      }
      else {
       gotoxy(i+x,y+2);cprintf("Œ");gotoxy(i+x,y+3);cprintf("∫");
      }
     }
  gotoxy(i+x-1,y+2);cprintf("π");gotoxy(i+x-1,y+3);cprintf("∫");

  gotoxy(x,y+4);cprintf("Ã");
  for(i=1;i<c;i++)
     {
      gotoxy(i+x,y+4);cprintf("ƒ");
      i++;
      if(i%b) {
       gotoxy(i+x,y+4);cprintf("≈");
      }
      else {
       gotoxy(i+x,y+4);cprintf("Œ");
      }
     }
  gotoxy(i+x-1,y+4);cprintf("π");

  a=0;

   for(;a<(2+3+2);) {
    a++;
    gotoxy(x,y+4+a);cprintf("∫");
    for(i=1;i<c;i++)
      {
       i++;
       if(i%b) {
        gotoxy(i+x,y+4+a);cprintf("≥");
       }
       else {
        gotoxy(i+x,y+4+a);cprintf("∫");
       }
      }
    gotoxy(i+x-1,y+4+a);cprintf("∫");
   }

  gotoxy(x,y+2 +3 +a);cprintf("∫");gotoxy(x,y+3 +3 +a);cprintf("»");
  for(i=1;i<c;i++)
     {
      gotoxy(i+x,y+3 +3 +a);cprintf("ƒ");
      i++;
      if(i%b) {
       gotoxy(i+x,y+2 +3 +a);cprintf("≥");gotoxy(i+x,y+3 +3 +a);cprintf("¡");
      }
      else {
       gotoxy(i+x,y+2 +3 +a);cprintf("∫");gotoxy(i+x,y+3 +3 +a);cprintf(" ");
      }
     }
  gotoxy(i+x-1,y+3 +3 +a);cprintf("º");gotoxy(i+x-1,y+2 +3 +a);cprintf("∫");

  return 0;
}

int imprime_dato(MAP *map,int y)
{
  int i,j;

  for(i=0,j=map->i_b_i;i<CC;i++,j++)//datos de las celdas
     if(j<map->i_b_s)
       { textcolor(0); gotoxy(pos_x(i),pos_y(i)+y+2);
         cprintf("%x",map_g.p[j].d);
       }
     else
       { textcolor(8); gotoxy(pos_x(i),pos_y(i)+y+2); cprintf(" ");}
       
  return 0;
}

int imprime_codigo_de_operacion(INSTRUCCION_MAP *_instr)
{
   if(_instr->i!=NULL){//no imprime
    return 0;
   }
   if((_instr->codigo_de_operacion&2)==2) {//Habilita entradas en cascada
    if((_instr->codigo_de_operacion&4)==4) {//Cascada ascendente
     if((_instr->codigo_de_operacion&1)==1) {//Escritura en paralelo
      cprintf(
      " ESCRITURA EN PARALRLO (ENTRADAS EN CASCADA: ASCENDENTES)");
     }
     else {
      cprintf(
      " BÈSQUEDA EN PARALRLO (ENTRADAS EN CASCADA: ASCENDENTES)");
     }
    }
    else {//Cascada descendente
     if((_instr->codigo_de_operacion&1)==1) {//Escritura en paralelo
      cprintf(
      " ESCRITURA EN PARALRLO (ENTRADAS EN CASCADA: DESCENDENTES)");
     }
     else {
      cprintf(
      " BÈSQUEDA EN PARALRLO (ENTRADAS EN CASCADA: DESCENDENTES)");
     }
    }
   }
   //////////////////////////////////////////////////////////////////////////
   else {//No habilita entradas en cascada
    if((_instr->codigo_de_operacion&1)==1) {//Escritura en paralelo
     cprintf(
        "   ESCRITURA EN PARALELO");
    }
    else {
     cprintf(
        "   BÈSQUEDA EN PARALELO");
    }
   }

   return 0;
}

int imprime_salto(INSTRUCCION_MAP *_instr)
{
   int salto;
   
   textcolor(15);
   cprintf("SALTO EN CASCADA:");
   
   textcolor(14);
   if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6)
    salto=TIPO_DE_SALTO_MAP(_instr->codigo_de_salto);
   else salto=1;
   cprintf(" %4d",salto);
   textcolor(15);
   if(salto==1) cprintf(" CELDA",salto);
   else         cprintf(" CELDAS",salto);

   return 0;
}

int imprime_patron(MAP *map, MAP *map_aux, INSTRUCCION_MAP *_instr, int y,
                   int inicio, int inicio_dato, int pos_bit,
                   struct MAP_FORMATO_DE_DATO *fd[MAXIMA_CANTIDAD_DE_DATOS])
{
   int i,j,k,num;
   //datos distribu°dos
   long double    datos[MAXIMA_CANTIDAD_DE_DATOS];
   int color_fondo=3,c,c1=5,c2=2;

   for(i=0,j=map->i_b_i+inicio;i<CC;i++,j++)//indicadores de q
      if(j<map->i_b_s)
        if(map_g.p[j].q)
          { textcolor(4); gotoxy(pos_x(i),pos_y(i)+y); cprintf("≤");}
        else
          { textcolor(8); gotoxy(pos_x(i),pos_y(i)+y); cprintf("∞");}
      else
        { textcolor(8); gotoxy(pos_x(i),pos_y(i)+y); cprintf("∞");}

//   cprintf("SALE0 "); getch(); exit(2);

   for(i=0,j=map->i_b_i+inicio;i<CC;i++,j++)//flechas
      if(j<map->i_b_s)
        if(map_g.p[map_aux->i_b_i+(j-map->i_b_i)].q)
           if(_instr->codigo_de_operacion&2)//habilita acarreo
             if(_instr->codigo_de_operacion&4)//acarreo ascendente
               { textcolor(1); gotoxy(pos_x(i),pos_y(i)+y-2); cprintf("");}
             else//acarreo descendente
               { textcolor(1); gotoxy(pos_x(i),pos_y(i)+y-2); cprintf("");}
           else//acarreo no habilitado
             { textcolor(1); gotoxy(pos_x(i),pos_y(i)+y-2); cprintf("");}
        else
          { textcolor(8); gotoxy(pos_x(i),pos_y(i)+y-2); cprintf(" ");}
      else
        { textcolor(8); gotoxy(pos_x(i),pos_y(i)+y-2); cprintf(" ");}

//   cprintf("SALE1 "); getch(); exit(2);


   if(_instr->codigo_de_operacion&1) c = c1;
   else c = c2;
   for(i=0,j=map->i_b_i+inicio;i<CC;i++,j++)//datos de las celdas
      if(j<map->i_b_s)
        {
         textcolor(0);
         for(k=0;(k<CANTIDAD_DE_BITS_MAP)&&(k<8);k++){
          if(_instr->m&(1<<(k+pos_bit))) textbackground(c);
          else textbackground(color_fondo);
          gotoxy(pos_x(i),pos_y(i)+y+2+k);
          if(map_g.p[j].d&(1<<(k+pos_bit))) cprintf("1"); else cprintf("0");
         }
         textbackground(color_fondo);
        }
      else
        {
         textcolor(8);
         for(k=0;(k<CANTIDAD_DE_BITS_MAP)&&(k<8);k++){
          gotoxy(pos_x(i),pos_y(i)+y+2+k); cprintf(" ");
         }
        }

//   cprintf("SALE "); getch(); exit(2);

   //imprime datos distribu°dos
   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++)
    datos[i]=lee_dato_distribuido(map,_LEE_DATO_DISTRIBUIDO_,fd[i]);

   textbackground(1);
   for(i=0;(i<MAXIMA_CANTIDAD_DE_DATOS)&&(i<2);i++){
    if(!(i%2)) gotoxy(1,14+y+(i/2));//impar
    else       gotoxy(40,14+y+(i/2));//par
    textcolor(15); cprintf("D%d: ",i+1+inicio_dato);
    if(fd[i+inicio_dato]->error){
     cprintf("(%d)",fd[i+inicio_dato]->error);
     textcolor(4);
    } else textcolor(11);
    cprintf("%f",(double)datos[i+inicio_dato]);
    if(!(i%2)) rellena_con_caracter(' ',39);//impar
    else       rellena_con_caracter(' ',80);//par
   }

   //imprime °ndice celda
   textbackground(color_fondo);
   i = 0; textcolor(14); gotoxy(pos_x(i)-3,pos_y(i)+y-4);
   cprintf("%4d",i+inicio);
   textcolor(15);
   if(inicio<10) gotoxy(pos_x(i)-4,pos_y(i)+y-4);
   else if(inicio<100) gotoxy(pos_x(i)-5,pos_y(i)+y-4);
   else if(inicio<1000) gotoxy(pos_x(i)-6,pos_y(i)+y-4);
   else if(inicio<10000) gotoxy(pos_x(i)-7,pos_y(i)+y-4);
   else if(inicio<100000) gotoxy(pos_x(i)-8,pos_y(i)+y-4);
   else if(inicio<1000000) gotoxy(pos_x(i)-9,pos_y(i)+y-4);
   if(inicio>0) cprintf(" ƒ> ");
   else {
    gotoxy(pos_x(i)-9,pos_y(i)+y-4); cprintf("         ");
   }

   i = CC-1; textcolor(14); gotoxy(pos_x(i)-1,pos_y(i)+y-4);
   cprintf("%d",i+inicio);
   if((inicio+CC)<map->t_p_2){
    textcolor(15); cprintf(" <ƒ");
   }
   rellena_con_caracter(' ',10);

   //imprime °ndice bit
   textcolor(14); gotoxy(80-5,y+5); cprintf("%2d",pos_bit);
   if(pos_bit>0){
    textcolor(15); gotoxy(80-5+1,y+5+1); cprintf("",pos_bit);
   }
   else{
    textcolor(15); gotoxy(80-5+1,y+5+1); cprintf(" ",pos_bit);
   }

   textcolor(14); gotoxy(80-5,y+5+7); cprintf("%2d",pos_bit+7);
   if((pos_bit+8)<CANTIDAD_DE_BITS_MAP){
    textcolor(15); gotoxy(80-5+1,y+5+7-1); cprintf("",pos_bit+7);
   }
   else{
    textcolor(15); gotoxy(80-5+1,y+5+7-1); cprintf(" ",pos_bit+7);
   }

   // imprime DATO
   i = 67; j = 3;
   textcolor(15); gotoxy(i-1,j+y+2+8); cprintf("(D)");
   textcolor(0);
   for(k=0;(k<CANTIDAD_DE_BITS_MAP)&&(k<8);k++){
    if(_instr->m&(1<<(k+pos_bit))) textbackground(c);
    else textbackground(color_fondo);
    gotoxy(i,j+y+2+k);
    if(_instr->d&(1<<(k+pos_bit))) cprintf("1"); else cprintf("0");
   }

   textbackground(color_fondo);

   // imprime MµSCARA
   i += 3;
   textcolor(15); gotoxy(i-1,j+y+2+8); cprintf("(M)");
   textcolor(0);
   for(k=0;(k<CANTIDAD_DE_BITS_MAP)&&(k<8);k++){
    gotoxy(i,j+y+2+k);
    if(_instr->m&(1<<(k+pos_bit))) cprintf("1"); else cprintf("0");
   }

   return 0;
}

int imprime_insruccion(INSTRUCCION_MAP *_instr, int exadecimal, int n)
{
   if(_instr->i!=NULL){
    cprintf("instrucci¢n %4d> (MACRO)   \"%s\"",n+1,_instr->nombre);
    return 0;
   }

   if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6){
    if(exadecimal)// imprime en exadecimal
     cprintf("instrucci¢n %4d>"
             "    %2x        %4x  %8x  %8x  %8x  %8x",
                                   n+1,
                                   _instr->codigo_de_operacion,
                                   _instr->codigo_de_salto,
                                   _instr->d,
                                   _instr->m,
                                   _instr->dato_patron,
                                   _instr->dir_patron);
    else// decimal
     cprintf("instrucci¢n %3d>"
             "    %2d        %4d  %8d  %8d  %8d  %8d",
                                   n+1,
                                   _instr->codigo_de_operacion,
                                   _instr->codigo_de_salto,
                                   _instr->d,
                                   _instr->m,
                                   _instr->dato_patron,
                                   _instr->dir_patron);
   }
   else{
    if(exadecimal)// imprime en exadecimal
     cprintf("instrucci¢n %4d>"
             "    %2x            %10x%10x%10x%10x",
                                   n+1,
                                   _instr->codigo_de_operacion,
                                   _instr->d,
                                   _instr->m,
                                   _instr->dato_patron,
                                   _instr->dir_patron);
    else// decimal
     cprintf("instrucci¢n %3d>"
             "    %2d            %10d%10d%10d%10d",
                                   n+1,
                                   _instr->codigo_de_operacion,
                                   _instr->d,
                                   _instr->m,
                                   _instr->dato_patron,
                                   _instr->dir_patron);

   }
   
   return 0;
}

int imprime_menu2_map()
{
   gotoxy(2,1);
   textbackground(1);
   rellena_con_caracter(' ',62);

   textbackground(7);
   gotoxy(3,1);
   textcolor(4); cprintf(" F6"); textcolor(0); cprintf(" COPIAR ");
   gotoxy(15,1);
   textcolor(4); cprintf(" F7"); textcolor(0); cprintf(" PEGAR ");
   gotoxy(26,1);
   textcolor(4); cprintf(" F8"); textcolor(0); cprintf(" ELIMINAR ");
   gotoxy(40,1);
   textcolor(4); cprintf(" F9"); textcolor(0); cprintf(" AGREGAR MACRO ");

   textbackground(1); textcolor(15);
   gotoxy(2,2);
   cprintf(" -EDITA INSTRUCCI‡N-                                         ");

   return 0;
}

int imprime_menu1_map()
{
   gotoxy(2,1);
   textbackground(1);
   rellena_con_caracter(' ',62);

   textbackground(7);
   gotoxy(3,1);
   textcolor(4); cprintf(" F1"); textcolor(0); cprintf(" AYUDA ");
   gotoxy(14,1);
   textcolor(4); cprintf(" F2"); textcolor(0); cprintf(" GUARDAR ");
   gotoxy(27,1);
   textcolor(4); cprintf(" F3"); textcolor(0); cprintf(" NUEVO ");
   gotoxy(38,1);
   textcolor(4); cprintf(" F4"); textcolor(0); cprintf(" EDITAR ");
   gotoxy(50,1);
   textcolor(4); cprintf(" F5"); textcolor(0); cprintf(" AGREGAR ");

   textbackground(1); textcolor(15);
   gotoxy(2,2);
   cprintf(" EDITOR DE LIBRER÷AS DE TEXTO                                ");

   return 0;
}

int prueba_sistema_de_seleccion_por_patron_MAP(MAP *map,
//                       int *cantidad_de_instrucciones,
                       INSTRUCCION_MAP *_instr,
//                       int exadecimal,
                       struct MAP_FORMATO_DE_DATO *fd[MAXIMA_CANTIDAD_DE_DATOS]//,
//                       const char *com,
//                       const char *principal,
//                       int *sale_de_ayuda
                                              )
{
   int i,j,k,altura=4;
   int color_instruccion=15,
   color_fondo=3,
   color_fondo_instruccion=1,
       color_fondo_datos=2;
   MAP *map_aux;
   int cont,cont_ad;
   char tecla,tecla2;
   int copiado=0;//se inicializa como no copiado
   int inicio=0,inicio_dato=0;
   int y_instruccion=24;
   int pos_bit=0;
   int no_pasa_la_primera_vez=1;

///////////////////////////////////////////////////////////////////////////
   int exadecimal;
   const char com[80]="programa de aplicaciones";
///////////////////////////////////////////////////////////////////////////

   if(map==NULL) exit(1);
   textbackground(3);
   textcolor(11);
   clrscr(); gotoxy(1,4);
   imprime_estructura_MAP_base_32x8(altura);

   imprime_comentario(66, altura-3, 7, 14, '#', com);
   
   textcolor(8);
   for(i=0;i<CC;i++){ gotoxy(pos_x(i),pos_y(i)+altura); cprintf("∞");}


   map_aux=asignar_MAP(map->bloque,map->patron);
   if(map_aux==NULL) {
    fprintf(stderr," No hay suficiente memoria asociativa");
    exit(1);
   }

   textbackground(color_fondo);
   gotoxy(1,19);
   textcolor(15);
   cprintf(" OPERACI‡N: ");
   rellena_con_caracter(' ',80);

   imprime_menu1_map();

   textcolor(color_instruccion);
   textbackground(color_fondo);

   //÷NDICE DE BIT
   gotoxy(80-2,altura+5); textcolor(15); cprintf("BIT");
   gotoxy(80-2,altura+5+7); textcolor(15); cprintf("BIT");
   
   textcolor(color_instruccion);

   for(j=0;j<map_aux->t_b_2;j++) map_g.p[map_aux->i_b_i+j].q = 0;
   imprime_patron(map,map_aux,_instr,altura,
                  inicio,inicio_dato,pos_bit,fd);

   gotoxy(14,20);
   textcolor(color_instruccion);
   if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6)
    cprintf(
        "    (Cod. de Op.) (Salto)  (Dato) (M†scara) (Dato Pat.) (Dir. Pat.)");
   else
    cprintf(
        "    (Cod. de Op.)          (Dato) (M†scara) (Dato Pat.) (Dir. Pat.)");

   textbackground(color_fondo);
   
   textcolor(color_instruccion);
   while(kbhit()) getch();
   k=0;
   cont=0;
   cont_ad=0;
   for(;;)
    {
         gotoxy(1,25);

         textcolor(color_instruccion); textbackground(color_fondo);
         rellena_con_caracter(' ',79);

         if(no_pasa_la_primera_vez){
          no_pasa_la_primera_vez=0;
          tecla=' ';
         }
         else tecla=getch();
         tecla2=tecla;
         if(tecla==0) {
          do{
             tecla=getch();
             //derecha
             if(tecla==77) {inicio--;if(inicio<0) inicio = 0;}
             //izquierda
             else if(tecla==75) {
              inicio++;
//              if(inicio>=map->patron) inicio = map->patron-1;
              if(inicio>=(map->t_p_2*map->bloque))
               inicio = map->t_p_2*map->bloque-1;
             }
             //abajo
             else if(tecla==80) {inicio-=CC;if(inicio<0) inicio=0;}
             //arriba
             else if(tecla==72) {
              inicio+=CC;
//              if(inicio>=map->patron) inicio-=CC;
              if(inicio>=(map->t_p_2*map->bloque))
               inicio = map->t_p_2*map->bloque-1;
             }
             //retrocede p†gina (retrocede instrucci¢n)
             else if(tecla==73) {
              cont-=2; if(cont<0) cont=0;
              k--; if(k<0) k=0;
              break;
             }
             //avanza p†gina (avanza instrucci¢n)
             else if(tecla==81) {
              break;
             }
             //inicio
             else if(tecla==71) {
              inicio_dato-=2; if(inicio_dato<0) inicio_dato=0;
             }
             //f°n
             else if(tecla==79) {
              inicio_dato+=2;
              if(inicio_dato>=MAXIMA_CANTIDAD_DE_DATOS)
               inicio_dato=MAXIMA_CANTIDAD_DE_DATOS-2;
             }
             //Insert
             else if(tecla==82) {
              pos_bit-=8; if(pos_bit<0) pos_bit=0;
             }
             //Supr
             else if(tecla==83) {
              pos_bit+=8; if(pos_bit>=CANTIDAD_DE_BITS_MAP) pos_bit-=8;
             }
             //F1, ayuda
             else if(tecla==59) {
              libera_memoria_MAP( map_aux);
              return 1;//regresa
             }
             //F2, GUARDAR
             else if(tecla==60) {
             }
             //F3, NUEVO
             else if(tecla==61) {
             }
             //F4, EDITAR
             else if(tecla==62) {
             }
             //F5, AGREGAR
             else if(tecla==63) {
             }
             //F6, COPIAR
             else if(tecla==64) {
             }
             //F7, PEGAR
             else if(tecla==65) {
             }
             //F8, ELIMINAR
             else if(tecla==66) {
             }
             //F9, AGREGAR MACRO-INSTRUCCI‡N
             else if(tecla==67) {
             }
             
             if(cont) imprime_patron(map,map_aux,_instr,
                                     altura,inicio,inicio_dato,pos_bit,fd);
             else imprime_patron(map,map_aux,_instr,altura,inicio,
                                 inicio_dato,pos_bit,fd);
             
             tecla=getch();
            } while(!tecla);
         }

         textcolor(color_instruccion); textbackground(color_fondo);
         if(tecla==27){
          libera_memoria_MAP( map_aux);
          return 0;//escape
         }
         else if(tecla==13) {//enter
         }
         else{
         }

         for(j=0;j<map_aux->t_b_2;j++) map_g.p[map_aux->i_b_i+j].q=0;
         F_MAP(map_aux, 0, 0, 0, 0, _instr->dato_patron,_instr->dir_patron);

         gotoxy(12,19);
         textcolor(14); textbackground(color_fondo);
         imprime_codigo_de_operacion(_instr);
         rellena_con_caracter(' ',80);

         gotoxy(20,altura-1);
         imprime_salto(_instr);
         rellena_con_caracter(' ',56);

         textbackground(color_fondo);
         imprime_patron(map,map_aux,_instr,altura,inicio,
                        inicio_dato,pos_bit,fd);

         textcolor(11); textbackground(color_fondo_instruccion);
         gotoxy(1,y_instruccion);
         imprime_insruccion(_instr,exadecimal,cont);
         rellena_con_caracter(' ',80);

         textcolor(color_instruccion);
         if(k>0) {
             gotoxy(1,y_instruccion-1);
             if((cont-1)>=0)
              imprime_insruccion(_instr,exadecimal,cont-1);
              rellena_con_caracter(' ',80);
           }
         if(k>1) {
             gotoxy(1,y_instruccion-2);
             if((cont-2)>=0)
              imprime_insruccion(_instr,exadecimal,cont-2);
              rellena_con_caracter(' ',80);
           }
         if(k>2) {
             gotoxy(1,y_instruccion-3);
             if((cont-3)>=0)
              imprime_insruccion(_instr,exadecimal,cont-3);
              rellena_con_caracter(' ',80);
           }
         textbackground(color_fondo);
         if(k<=cont) k++;
         cont++;
    }
   libera_memoria_MAP( map_aux);

   return 0;
}

