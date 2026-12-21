/*
                            pfvisual.c

                         FUNCIONES ÈTILES
*/
#ifndef   __PFVISUAL__
#define   __PFVISUAL__

#include<stdio.h>

//#define CC 16//cantidad de celdas visualizadas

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
#endif
