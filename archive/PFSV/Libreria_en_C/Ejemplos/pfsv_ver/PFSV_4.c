/*****************************************************************************

                   EDITOR DE LIBRERÖAS DE TEXTO:
                   ----------------------------
                   
                 - DATOS:.......................... variable de 64 bits
                                                    cada uno (Punto fijo)

                 - CANTIDAD DE BITS POR CELDA:..... variable
                   
                 - CELDAS VISUALIZADAS:............ 32

                 - SISTEMA:........................ variable

CREADOR: DIEGO GERARDO LARROSA,
FECHA:  18-03-04
*****************************************************************************/
/*
#define CANTIDAD_DE_BITS_MAP   8

//una cascada........ 5 par metros en las instrucciones
//varias cascadas.... 6 par metros en las instrucciones
#define C_PARAMETROS_INSTRUCCION    5//tipo de sistema utilizado
*/
#define CC 32//cantidad de celdas visualizadas

#include<stdio.h>

char NOMBRE_DE_SISTEMA_MAP[256];
int busca_errores__verifica_configuracion(const char *linea, int exadecimal);

#define DIR_INCLUIR "..\\INCLUIR\\"

#include "v_c8map.h"
#include "v_map2.c"
#include "pf.h"


#include "sis_map2.c"//definici¢n de sistemas

struct MODIFICA_ARCHIVO{// Contiene la informaci¢n del archivo
    char *linea;
    int       i;//0: no es instrucci¢n, 1: es instrucci¢n, 2: es macro-instrucci¢n
    struct MODIFICA_ARCHIVO *p;
} mod_arch;

int archivo_modificado=0;//inicializa como no modificado

struct TECLADO{
    char tecla;
    int arriba,abajo,izquierda,derecha;//cursor
    int abanza_pagina,retrocede_pagina;
    int inicio,fin;
    int insertar,suprimir;
    int retroceder;
    int entrar;
    int tabular;
    int sumar,restar,multiplicar,dividir;//operaciones
    int coma,punto,punto_y_coma,dos_puntos;//puntuaci¢n
    int F1,F2,F3,F4,F5,F6,F7,F8,F9,F10,F11,F12;
};



struct CUADRO_DE_NUMEROS{
    //contenido
    int tipo;//1:num‚rico, 2:texto
    int insertar;//0:inserta, 1:agrega a la izquierda, 2:agrega a la derecha
    char texto[81];//cadena
    char *ptexto;//puntero a la cadena
    int val;//valor num‚rico
    int *pval;//puntero del valor num‚rico
    long long int max_tam;//m ximo valor num‚rico
    int min_tam;//m¡nimo valor num‚rico
    int tam_cad;//tama¤o de la cadena de texto
    int justificar;//justificaci¢n del texto
                   //1: texto hacia la izquierda
                   //2; texto hacia la derecha
                   //3; texto en el centro
    //¡ndices para pasar de valores
    int arriba;//¡ndice del elemento siguiente
    int abajo;//¡ndice del elemento anterior
    int izquierda;//¡ndice del elemento anterior
    int derecha;//¡ndice del elemento siguiente
    int inicio;//¡ndice del elemento anterior
    int fin;//¡ndice del elemento siguiente
    int tabular;//¡ndice del elemento siguiente
    //posici¢n en la pantalla
    int pos_x,pos_y;
    //color
    int col_texto,col_fondo;
    //tipo de caracter permitido
    int t_car[256];//arreglo de banderas, que indican si corresponde el caracter
    //tipo de sistema num‚rico (decimal , exadecimal, octal, binario, ..)
    int base;
};

#define CANTIDAD_DE_ELEMENTOS_DEL_CUADRO_INSTRUCCION  6

#define CEC_CONFIGURACION  5+16//Cantidad de elementos del cuadro de configuraci¢n

#define CANTIDAD_DE_LINEAS 20

#define MAX_TAM__CAD_LINEA 1024//m ximo tama¤o de la l¡nea

#include <unistd.h>





//int crea_archivo_nuevo(char *principal);
int inicializa_modifica_archivo();
int elimina_modifica_archivo();
int busca_configuracion_de_sistema(FILE *archivo);

int agrega_linea_instruccion_modifica_archivo(int pos, int tipo);
int agrega_linea_primera_instruccion_modifica_archivo(int tipo);
struct MODIFICA_ARCHIVO *agrega_linea_modifica_archivo(
                      struct MODIFICA_ARCHIVO *m_a, const char *linea, int n);
int agrega_instruccion_modifica_archivo(int pos,
                                        int *cantidad_de_instrucciones,
                                        INSTRUCCION_MAP _instr);
int lee_linea_de_archivo(FILE *archivo, char *linea);




int inicializa_arreglo_de_instrucciones_MAP()
{
   int i;

   for(i=0;i<(MAXIMA_CANTIDAD_DE_INSTRUCCIONES+AD_MAP);i++){
    instr[i].nombre=NULL;
    instr[i].n_i=0;
    instr[i].i=NULL;
   }
   return 0;
}

int ejecuta_instruccion(MAP *map, INSTRUCCION_MAP *_instr)
{
   int i;

   if(_instr->i!=NULL)
    for(i=0;i<_instr->n_i;i++) ejecuta_instruccion(map,&(_instr->i[i]));
   else{
    if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6){
     F_MAP(map,_instr->codigo_de_operacion,
                  _instr->codigo_de_salto,
                  _instr->d,
                  _instr->m,
                  _instr->dato_patron,
                  _instr->dir_patron
          );
    }
    else{
     F_MAP(map,_instr->codigo_de_operacion,
                  0,
                  _instr->d,
                  _instr->m,
                  _instr->dato_patron,
                  _instr->dir_patron
          );
    }
   }
   
   return 0;
}

int busca_instruccion(const char *linea, INSTRUCCION_MAP *_instr,
                      int exadecimal)
{
   char aux[30];
   int i,j,k,num[6];

   k=0;
   for(i=0, j=0; i<1024; i++) {
    if(isxdigit(linea[i])&&(exadecimal)) { // si es exadecimal
     aux[j] = linea[i];
     j++; if(j>=30) return 0;
     aux[j] = '\0';
    }
    else if(isdigit(linea[i])&&(!exadecimal)) { // si es digito
     aux[j] = linea[i];
     j++; if(j>=30) return 0;
     aux[j] = '\0';
    }
    else if((linea[i]=='#')||(linea[i]=='\0')) {
     if(j==0) break;
     else {
      j=0;
      if(exadecimal) num[k] = convierte_a_exadecimal(aux);//lee exadecimal
      else           num[k] = atoi(aux);//lee decimal
      k++;
      if(k==CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP) break;
      else return 0;
     }
    }
    else if((isspace(linea[i]))||(linea[i]==',')) {
         // si es espacio
     if(j!=0) {
      j=0;
      if(exadecimal) num[k] = convierte_a_exadecimal(aux);//lee exadecimal
      else           num[k] = atoi(aux);//lee decimal
      k++;
      if(k==CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP) break;
     }
    }
    else return 0;
   }

   if(k==CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP) {
    _instr->codigo_de_operacion = num[0];
    if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6){
     _instr->codigo_de_salto = num[1];
     _instr->d = num[2];
     _instr->m = num[3];
     _instr->dato_patron = num[4];
     _instr->dir_patron = num[5];
    }
    else{
     _instr->d = num[1];
     _instr->m = num[2];
     _instr->dato_patron = num[3];
     _instr->dir_patron = num[4];
    }
    _instr->nombre = NULL;
    _instr->n_i = 0;
    _instr->i = NULL;

    return 1; // se encontr¢ una instrucci¢n
   }
   else return 0;
}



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

  gotoxy(x,y);cprintf("É");gotoxy(x,y+1);cprintf("º");
  for(i=1;i<c;i++)
     {
      gotoxy(i+x,y);cprintf("Ä");
      i++;
      if(i%b) {
       gotoxy(i+x,y);cprintf("Â");gotoxy(i+x,y+1);cprintf("³");
      }
      else {
       gotoxy(i+x,y);cprintf("Ë");gotoxy(i+x,y+1);cprintf("º");
      }
     }
  gotoxy(i+x-1,y);cprintf("»");gotoxy(i+x-1,y+1);cprintf("º");


  gotoxy(x,y+2);cprintf("Ì");gotoxy(x,y+3);cprintf("º");
  for(i=1;i<c;i++)
     {
      gotoxy(i+x,y+2);cprintf("Ä");
      i++;
      if(i%b) {
       gotoxy(i+x,y+2);cprintf("Å");gotoxy(i+x,y+3);cprintf("³");
      }
      else {
       gotoxy(i+x,y+2);cprintf("Î");gotoxy(i+x,y+3);cprintf("º");
      }
     }
  gotoxy(i+x-1,y+2);cprintf("¹");gotoxy(i+x-1,y+3);cprintf("º");

  gotoxy(x,y+4);cprintf("Ì");
  for(i=1;i<c;i++)
     {
      gotoxy(i+x,y+4);cprintf("Ä");
      i++;
      if(i%b) {
       gotoxy(i+x,y+4);cprintf("Å");
      }
      else {
       gotoxy(i+x,y+4);cprintf("Î");
      }
     }
  gotoxy(i+x-1,y+4);cprintf("¹");

  a=0;

   for(;a<(2+3+2);) {
    a++;
    gotoxy(x,y+4+a);cprintf("º");
    for(i=1;i<c;i++)
      {
       i++;
       if(i%b) {
        gotoxy(i+x,y+4+a);cprintf("³");
       }
       else {
        gotoxy(i+x,y+4+a);cprintf("º");
       }
      }
    gotoxy(i+x-1,y+4+a);cprintf("º");
   }

  gotoxy(x,y+2 +3 +a);cprintf("º");gotoxy(x,y+3 +3 +a);cprintf("È");
  for(i=1;i<c;i++)
     {
      gotoxy(i+x,y+3 +3 +a);cprintf("Ä");
      i++;
      if(i%b) {
       gotoxy(i+x,y+2 +3 +a);cprintf("³");gotoxy(i+x,y+3 +3 +a);cprintf("Á");
      }
      else {
       gotoxy(i+x,y+2 +3 +a);cprintf("º");gotoxy(i+x,y+3 +3 +a);cprintf("Ê");
      }
     }
  gotoxy(i+x-1,y+3 +3 +a);cprintf("¼");gotoxy(i+x-1,y+2 +3 +a);cprintf("º");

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
      " BéSQUEDA EN PARALRLO (ENTRADAS EN CASCADA: ASCENDENTES)");
     }
    }
    else {//Cascada descendente
     if((_instr->codigo_de_operacion&1)==1) {//Escritura en paralelo
      cprintf(
      " ESCRITURA EN PARALRLO (ENTRADAS EN CASCADA: DESCENDENTES)");
     }
     else {
      cprintf(
      " BéSQUEDA EN PARALRLO (ENTRADAS EN CASCADA: DESCENDENTES)");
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
        "   BéSQUEDA EN PARALELO");
    }
   }

   return 0;
}

int imprime_salto(INSTRUCCION_MAP *_instr)
{
   int salto;
   INSTRUCCION_MAP *u_instr;

   u_instr=busca_ultima_instruccion(_instr);
   
   textcolor(15);
   cprintf("SALTO EN CASCADA:");
   
   textcolor(14);
   if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6)
    salto=TIPO_DE_SALTO_MAP(u_instr->codigo_de_salto);
   else salto=1;
   cprintf(" %4d",salto);
   textcolor(15);
   if(salto==1) cprintf(" CELDA",salto);
   else         cprintf(" CELDAS",salto);

   return 0;
}

int imprime_patron(MAP *map, MAP *map_aux, INSTRUCCION_MAP *_instr, int y,
                   int inicio, int inicio_dato, int pos_bit,
                   struct FORMATO_DE_DATOS *fd[MAXIMA_CANTIDAD_DE_DATOS])
{
   int i,j,k,num;
   //datos distribu¡dos
   long double    datos[MAXIMA_CANTIDAD_DE_DATOS];
   int color_fondo=3,c,c1=5,c2=2;
   INSTRUCCION_MAP *u_instr;

   u_instr=busca_ultima_instruccion(_instr);
   
   for(i=0,j=map->i_b_i+inicio;i<CC;i++,j++)//indicadores de q
      if(j<map->i_b_s)
        if(map_g.p[j].q)
          { textcolor(4); gotoxy(pos_x(i),pos_y(i)+y); cprintf("²");}
        else
          { textcolor(8); gotoxy(pos_x(i),pos_y(i)+y); cprintf("°");}
      else
        { textcolor(8); gotoxy(pos_x(i),pos_y(i)+y); cprintf("°");}

   for(i=0,j=map->i_b_i+inicio;i<CC;i++,j++)//flechas
      if(j<map->i_b_s)
        if(map_g.p[map_aux->i_b_i+(j-map->i_b_i)].q)
           if(u_instr->codigo_de_operacion&2)//habilita acarreo
             if(u_instr->codigo_de_operacion&4)//acarreo ascendente
               { textcolor(1); gotoxy(pos_x(i),pos_y(i)+y-2); cprintf("");}
             else//acarreo descendente
               { textcolor(1); gotoxy(pos_x(i),pos_y(i)+y-2); cprintf("");}
           else//acarreo no habilitado
             { textcolor(1); gotoxy(pos_x(i),pos_y(i)+y-2); cprintf("");}
        else
          { textcolor(8); gotoxy(pos_x(i),pos_y(i)+y-2); cprintf(" ");}
      else
        { textcolor(8); gotoxy(pos_x(i),pos_y(i)+y-2); cprintf(" ");}

   if(u_instr->codigo_de_operacion&1) c = c1;
   else c = c2;
   for(i=0,j=map->i_b_i+inicio;i<CC;i++,j++)//datos de las celdas
      if(j<map->i_b_s)
        {
         textcolor(0);
         for(k=0;(k<CANTIDAD_DE_BITS_MAP)&&(k<8);k++){
          if(u_instr->m&(1<<(k+pos_bit))) textbackground(c);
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

   //imprime datos distribu¡dos
   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++)
    datos[i]=lee_dato_distribuido(map,fd[i]);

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

   //imprime ¡ndice celda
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
   if(inicio>0) cprintf(" Ä> ");
   else {
    gotoxy(pos_x(i)-9,pos_y(i)+y-4); cprintf("         ");
   }

   i = CC-1; textcolor(14); gotoxy(pos_x(i)-1,pos_y(i)+y-4);
   cprintf("%d",i+inicio);
   if((inicio+CC)<map->t_p_2){
    textcolor(15); cprintf(" <Ä");
   }
   rellena_con_caracter(' ',10);

   //imprime ¡ndice bit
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
    if(u_instr->m&(1<<(k+pos_bit))) textbackground(c);
    else textbackground(color_fondo);
    gotoxy(i,j+y+2+k);
    if(u_instr->d&(1<<(k+pos_bit))) cprintf("1"); else cprintf("0");
   }

   textbackground(color_fondo);

   // imprime MµSCARA
   i += 3;
   textcolor(15); gotoxy(i-1,j+y+2+8); cprintf("(M)");
   textcolor(0);
   for(k=0;(k<CANTIDAD_DE_BITS_MAP)&&(k<8);k++){
    gotoxy(i,j+y+2+k);
    if(u_instr->m&(1<<(k+pos_bit))) cprintf("1"); else cprintf("0");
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
   cprintf(" -EDITA INSTRUCCIàN-                                         ");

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
   cprintf(" EDITOR DE LIBRERÖAS DE TEXTO                                ");

   return 0;
}

int copia_comentario_modifica_archivo(char *comentario, const char *linea)
{
   int i,j;
   int q,indice_comentario=0;

   comentario[0]='\0';
   q=0;//no copia
   for(i=0,j=0;(i<1024)&&(linea[i]!='\0')&&(linea[i]!='\n');i++){
    if(linea[i]=='#'){
     if(q==0) indice_comentario=i;
     q=1;
    }
    if(q){//copia
     comentario[j]=linea[i]; comentario[j+1]='\0';
     j++;
    }
   }

   return indice_comentario;
}

int guarda_archivo_modifica_archivo(const char *principal, int exadecimal)
{
   int i,j;
   struct MODIFICA_ARCHIVO *p1,*p2;
   char comentario[1024]="",cad[1024];
   int indice_comentario=0;
   fpos_t pos;
   FILE *archivo;

   archivo=fopen(principal,"wt");//abre para la escritura
   if(ferror(archivo)){
    fprintf(stderr,"\nNo se puede leer el archivo: %s",principal);
    clearerr(archivo);
    exit(1);
   }

   p1=&mod_arch;
   i=0;
   do{
      if(p1->i){//si es instrucci¢n o macro-instrucci¢n
       if(p1->linea!=NULL){
        indice_comentario=
                  copia_comentario_modifica_archivo(comentario,p1->linea);
       }
       if(p1->i==1){//instrucci¢n
        if(exadecimal)
         sprintf(cad,"     %2x    %4x  %8x  %8x  %8x  %8x",
                 instr[i].codigo_de_operacion,
                 instr[i].codigo_de_salto,
                 instr[i].d,
                 instr[i].m,
                 instr[i].dato_patron,
                 instr[i].dir_patron
                );
        else// decimal
         sprintf(cad,"     %2d    %4d  %8d  %8d  %8d  %8d",
                 instr[i].codigo_de_operacion,
                 instr[i].codigo_de_salto,
                 instr[i].d,
                 instr[i].m,
                 instr[i].dato_patron,
                 instr[i].dir_patron
                );
        fprintf(archivo,"%s",cad);
        for(j=strlen(cad)+1;j<indice_comentario;j++) fprintf(archivo," ");
        fprintf(archivo,"%s\n",comentario);
       }
       else if(p1->i==2){//macro-instrucci¢n
        sprintf(cad,"MACRO %s",instr[i].nombre);
        fprintf(archivo,"%s",cad);
        for(j=strlen(cad)+1;j<indice_comentario;j++) fprintf(archivo," ");
        fprintf(archivo,"%s\n",comentario);
       }
       i++;
      }
      else{//no es instrucci¢n
       if(p1->linea!=NULL){
        fprintf(archivo,"%s\n",p1->linea);
       }
       else{
        fclose(archivo);
        return 0;
       }
      }
      //intercambia
      p2=p1->p;
      p1=p2;
     }while(p1!=NULL);

   fclose(archivo);
   return 0;
}

int guarda_archivo_modifica_archivo_sis1(const char *principal, int exadecimal)
{// guarda el primer sistema
   int i,j;
   struct MODIFICA_ARCHIVO *p1,*p2;
   char comentario[1024]="",cad[1024];
   int indice_comentario=0;
   fpos_t pos;
   FILE *archivo;

   archivo=fopen(principal,"wt");//abre para la escritura
   if(ferror(archivo)){
    fprintf(stderr,"\nNo se puede leer el archivo: %s",principal);
    clearerr(archivo);
    exit(1);
   }

   p1=&mod_arch;
   i=0;
   do{
      if(p1->i){//si es instrucci¢n o macro-instrucci¢n
       if(p1->linea!=NULL){
        indice_comentario=
                  copia_comentario_modifica_archivo(comentario,p1->linea);
       }
       if(p1->i==1){//instrucci¢n
        if(exadecimal)
         sprintf(cad,"     %2x    %10x  %10x  %10x  %10x",
                 instr[i].codigo_de_operacion,
                 instr[i].d,
                 instr[i].m,
                 instr[i].dato_patron,
                 instr[i].dir_patron
                );
        else// decimal
         sprintf(cad,"     %2d    %10d  %10d  %10d  %10d",
                 instr[i].codigo_de_operacion,
                 instr[i].d,
                 instr[i].m,
                 instr[i].dato_patron,
                 instr[i].dir_patron
                );
        fprintf(archivo,"%s",cad);
        for(j=strlen(cad)+1;j<indice_comentario;j++) fprintf(archivo," ");
        fprintf(archivo,"%s\n",comentario);
       }
       else if(p1->i==2){//macro-instrucci¢n
        sprintf(cad,"MACRO %s",instr[i].nombre);
        fprintf(archivo,"%s",cad);
        for(j=strlen(cad)+1;j<indice_comentario;j++) fprintf(archivo," ");
        fprintf(archivo,"%s\n",comentario);
       }
       i++;
      }
      else{//no es instrucci¢n
       if(p1->linea!=NULL){
        fprintf(archivo,"%s\n",p1->linea);
       }
       else{
        fclose(archivo);
        return 0;
       }
      }
      //intercambia
      p2=p1->p;
      p1=p2;
     }while(p1!=NULL);

   fclose(archivo);
   return 0;
}

int imprime_modifica_archivo(int _archivo_modificado)
{
   textcolor(6);
   gotoxy(1,20);
   if(_archivo_modificado){
    cprintf("-ARCH MOD-");//archivo modificado
   }
   else{
    cprintf("          ");//archivo modificado
   }

   return 0;
}

/*
struct CUADRO_DE_NUMEROS{
    //contenido
    int tipo;//1:num‚rico, 2:texto
    int insertar;//0:inserta, 1:agrega a la izquierda, 2:agrega a la derecha
    char texto[81];//cadena
    char *ptexto;//puntero a la cadena
    int val;//valor num‚rico
    int *pval;//puntero del valor num‚rico
    long long int max_tam;//m ximo valor num‚rico
    int min_tam;//m¡nimo valor num‚rico
    int tam_cad;//tama¤o de la cadena de texto
    int justificar;//justificaci¢n del texto
                   //1: texto hacia la izquierda
                   //2; texto hacia la derecha
                   //3; texto en el centro
    //¡ndices para pasar de valores
    int arriba;//¡ndice del elemento siguiente
    int abajo;//¡ndice del elemento anterior
    int izquierda;//¡ndice del elemento anterior
    int derecha;//¡ndice del elemento siguiente
    int inicio;//¡ndice del elemento anterior
    int fin;//¡ndice del elemento siguiente
    int tabular;//¡ndice del elemento siguiente
    //posici¢n en la pantalla
    int pos_x,pos_y;
    //color
    int col_texto,col_fondo;
    //tipo de caracter permitido
    int t_car[256];//arreglo de banderas, que indican si corresponde el caracter
    //tipo de sistema num‚rico (decimal , exadecimal, octal, binario, ..)
    int base;
};

#define CANTIDAD_DE_ELEMENTOS_DEL_CUADRO_INSTRUCCION  6

*/
int funcion_copia_instruccion_cuadro(struct CUADRO_DE_NUMEROS *c_n,
                                      INSTRUCCION_MAP *_instr)
{
   c_n[0].val=_instr->codigo_de_operacion;
   c_n[1].val=_instr->codigo_de_salto;
   c_n[2].val=_instr->d;
   c_n[3].val=_instr->m;
   c_n[4].val=_instr->dato_patron;
   c_n[5].val=_instr->dir_patron;

   return 0;
}

int funcion_copia_cuadro_instruccion(INSTRUCCION_MAP *_instr,
                                      struct CUADRO_DE_NUMEROS *c_n)
{
   _instr->codigo_de_operacion=c_n[0].val;
   _instr->codigo_de_salto=c_n[1].val;
   _instr->d=c_n[2].val;
   _instr->m=c_n[3].val;
   _instr->dato_patron=c_n[4].val;
   _instr->dir_patron=c_n[5].val;

   return 0;
}

int lee_teclado(struct TECLADO *tec)
{
   char c;

   tec->abajo=tec->arriba=tec->izquierda=tec->derecha=0;//cursor
   tec->abanza_pagina=tec->retrocede_pagina=0;
   tec->inicio=tec->fin=0;
   tec->insertar=tec->suprimir=0;
   tec->F1=tec->F2=tec->F3=tec->F4=tec->F5=tec->F6=0;
   tec->F7=tec->F8=tec->F9=tec->F10=tec->F11=tec->F12=0;
   tec->retroceder=0;
   tec->entrar=0;
   tec->tabular=0;
   tec->sumar=tec->restar=tec->multiplicar=tec->dividir=0;//operaciones
   tec->coma=tec->punto=tec->punto_y_coma=tec->dos_puntos=0;//puntuaci¢n

   c=getch();
   tec->tecla=c;
   if(c==0){
    c=getch();
    if(c==72) tec->arriba=1;
    else if(c==80) tec->abajo=1;
    else if(c==75) tec->izquierda=1;
    else if(c==77) tec->derecha=1;
    else if(c==73) tec->abanza_pagina=1;
    else if(c==81) tec->retrocede_pagina=1;
    else if(c==71) tec->inicio=1;
    else if(c==79) tec->fin=1;
    else if(c==82) tec->insertar=1;
    else if(c==83) tec->suprimir=1;
    else if(c==59) tec->F1=1;
    else if(c==60) tec->F2=1;
    else if(c==61) tec->F3=1;
    else if(c==62) tec->F4=1;
    else if(c==63) tec->F5=1;
    else if(c==64) tec->F6=1;
    else if(c==65) tec->F7=1;
    else if(c==66) tec->F8=1;
    else if(c==67) tec->F9=1;
    else if(c==68) tec->F10=1;
    else if(c==-123) tec->F11=1;
    else if(c==-122) tec->F12=1;
   }
   else if(c==8) tec->retroceder=1;
   else if(c==13) tec->entrar=1;
   else if(c==9) tec->tabular=1;
   else if(c==43) tec->sumar=1;
   else if(c==45) tec->restar=1;
   else if(c==42) tec->multiplicar=1;
   else if(c==47) tec->dividir=1;
   else if(c==44) tec->coma=1;
   else if(c==46) tec->punto=1;
   else if(c==59) tec->punto_y_coma=1;
   else if(c==59) tec->dos_puntos=1;


   return 0;
}

int c_n_inicia_t_car(int *t_car, int q)
{
   int i;
   for(i=0;i<256;i++) t_car[i]=q;
}

int c_n_agrega_exadecimal(int *t_car)
{
   int i;
   for(i=0;i<256;i++) if(isxdigit(i)) t_car[i]=1;
}

int c_n_agrega_decimal(int *t_car)
{
   int i;
   for(i=0;i<256;i++) if(isdigit(i)) t_car[i]=1;
}

int c_n_agrega_caracter(int *t_car, unsigned char caracter)
{
   t_car[caracter]=1;
}

int c_n_agrega_binario(int *t_car)
{
   c_n_agrega_caracter(t_car,'0');
   c_n_agrega_caracter(t_car,'1');
}

int c_n_agrega_letra(int *t_car)
{
   int i;
   for(i=0;i<256;i++) if(isalpha(i)) t_car[i]=1;
}

int c_n_agrega_simbolo(int *t_car)
{
   c_n_agrega_caracter(t_car,'_');
   c_n_agrega_caracter(t_car,' ');
   c_n_agrega_caracter(t_car,'#');
   c_n_agrega_caracter(t_car,'-');
   c_n_agrega_caracter(t_car,'+');
   c_n_agrega_caracter(t_car,'*');
   c_n_agrega_caracter(t_car,'/');
   c_n_agrega_caracter(t_car,'\\');
   c_n_agrega_caracter(t_car,'!');
   c_n_agrega_caracter(t_car,'=');
   c_n_agrega_caracter(t_car,',');
   c_n_agrega_caracter(t_car,';');
   c_n_agrega_caracter(t_car,':');
   c_n_agrega_caracter(t_car,'%');
   c_n_agrega_caracter(t_car,'&');
   c_n_agrega_caracter(t_car,'@');
   c_n_agrega_caracter(t_car,'>');
   c_n_agrega_caracter(t_car,'<');
   c_n_agrega_caracter(t_car,'|');
   c_n_agrega_caracter(t_car,'[');
   c_n_agrega_caracter(t_car,']');
   c_n_agrega_caracter(t_car,'{');
   c_n_agrega_caracter(t_car,'}');
   c_n_agrega_caracter(t_car,'^');
   c_n_agrega_caracter(t_car,'.');
   c_n_agrega_caracter(t_car,'(');
   c_n_agrega_caracter(t_car,')');
   c_n_agrega_caracter(t_car,'?');
   c_n_agrega_caracter(t_car,'¨');
   c_n_agrega_caracter(t_car,'€');
   c_n_agrega_caracter(t_car,'$');
   c_n_agrega_caracter(t_car,'"');
   c_n_agrega_caracter(t_car,'ú');
   c_n_agrega_caracter(t_car,'¦');
   c_n_agrega_caracter(t_car,'ª');
   c_n_agrega_caracter(t_car,'');
   c_n_agrega_caracter(t_car,'');
   c_n_agrega_caracter(t_car,'ù');
}


int c_n_quita_exadecimal(int *t_car)
{
   int i;
   for(i=0;i<256;i++) if(isxdigit(i)) t_car[i]=0;
}

int c_n_quita_decimal(int *t_car)
{
   int i;
   for(i=0;i<256;i++) if(isdigit(i)) t_car[i]=0;
}

int c_n_quita_caracter(int *t_car, unsigned char caracter)
{
   t_car[caracter]=0;
}

int c_n_quita_binario(int *t_car)
{
   c_n_quita_caracter(t_car,'0');
   c_n_quita_caracter(t_car,'1');
}

int c_n_quita_letra(int *t_car)
{
   int i;
   for(i=0;i<256;i++) if(isalpha(i)) t_car[i]=0;
}

int c_n_quita_no_imprimibles(int *t_car)
{
   c_n_quita_caracter(t_car,0);
   c_n_quita_caracter(t_car,7);
   c_n_quita_caracter(t_car,8);
   c_n_quita_caracter(t_car,9);
   c_n_quita_caracter(t_car,10);
   c_n_quita_caracter(t_car,13);
   c_n_quita_caracter(t_car,26);
   c_n_quita_caracter(t_car,255);
}

int inicia_cuadro_de_numeros(struct CUADRO_DE_NUMEROS *c_n, int t_p_2,
                             int color_fondo_seleccion, int base)
{
   int i;

   for(i=0;i<CANTIDAD_DE_ELEMENTOS_DEL_CUADRO_INSTRUCCION;i++){
    c_n[i].tipo=1;//num‚rico
    c_n[i].insertar=2;//agrega a la derecha
    c_n[i].texto[0]='\0';
    c_n[i].justificar=2;//texto hacia la derecha
    c_n[i].col_texto=11;
    c_n[i].col_fondo=color_fondo_seleccion;
    c_n[i].izquierda=i-1;
    if((i+1)<CANTIDAD_DE_ELEMENTOS_DEL_CUADRO_INSTRUCCION){
     c_n[i].derecha=i+1;
     c_n[i].tabular=i+1;
    }
    else{
     c_n[i].derecha=-1;
     c_n[i].tabular=0;
    }
    c_n[i].pos_y=24;
    c_n[i].arriba=c_n[i].abajo=-1;//no permite el movimiento
    c_n[i].inicio=c_n[i].fin=-1;//no permite el movimiento
    c_n[i].min_tam=0;
    c_n[i].base=base;
    c_n_inicia_t_car(c_n[i].t_car,0);
    if(base==16)      c_n_agrega_exadecimal(c_n[i].t_car);
    else if(base==10) c_n_agrega_decimal(c_n[i].t_car);
    else if(base==2)  c_n_agrega_binario(c_n[i].t_car);
   }

   c_n[0].insertar=0;//inserta
   
   c_n[0].tam_cad=2;
   c_n[1].tam_cad=4;
   c_n[2].tam_cad=8;
   c_n[3].tam_cad=8;
   c_n[4].tam_cad=8;
   c_n[5].tam_cad=8;

   c_n[0].pos_x=22;
   c_n[1].pos_x=32;
   c_n[2].pos_x=38;
   c_n[3].pos_x=48;
   c_n[4].pos_x=58;
   c_n[5].pos_x=68;

   c_n[0].max_tam=7;
   c_n[1].max_tam=CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP-1;
   c_n[2].max_tam=MASCARA_DATOS_CELDA_MAP;
   c_n[3].max_tam=MASCARA_DATOS_CELDA_MAP;
   c_n[4].max_tam=t_p_2-1;
   c_n[5].max_tam=t_p_2-1;

   return 0;
}

int c_n_imprime(struct CUADRO_DE_NUMEROS *cuadro)
{
   int i,j;
   char cad[81];
   int tam,diferencia,medio;

   tam=strlen(cuadro->texto);
   if(tam>cuadro->tam_cad){
    for(i=0;i<cuadro->tam_cad;i++){
     cad[i]='-'; cad[i+1]='\0';
    }
   }
   else{
    diferencia=cuadro->tam_cad-tam;
    if(cuadro->justificar==1)//a la izquierda
     for(i=0;i<cuadro->tam_cad;i++){
      if(i<tam) cad[i]=cuadro->texto[i];
      else      cad[i]=' ';
      cad[i+1]='\0';
     }
    else if(cuadro->justificar==2)//a la derecha
     for(i=0,j=0;i<cuadro->tam_cad;i++){
      if(i<diferencia) cad[i]=' ';
      else{
       cad[i]=cuadro->texto[j];
       j++;
      }
      cad[i+1]='\0';
     }
    else if(cuadro->justificar==3){//al centro
     medio=diferencia/2;
     for(i=0,j=0;i<cuadro->tam_cad;i++){
      if(i<medio) cad[i]=' ';
      else{
       if(j<tam) cad[i]=cuadro->texto[j];
       else      cad[i]=' ';
       j++;
      }
      cad[i+1]='\0';
     }
    }
   }
   textbackground(cuadro->col_fondo);
   textcolor(cuadro->col_texto);

   gotoxy(cuadro->pos_x,cuadro->pos_y);
   cprintf("%s",cad);

   return 0;
}

int c_n_actualiza_pantalla(struct CUADRO_DE_NUMEROS *c_n, int n)
{
   int i;

   for(i=0;i<n;i++) c_n_imprime(&(c_n[i]));

   return 0;
}

int c_n_posiciona_cursor(struct CUADRO_DE_NUMEROS *cuadro,
                                       int i_texto)
{
   int x,y;
   int tam,diferencia,medio;

   y=cuadro->pos_y;
   tam=strlen(cuadro->texto);
   if(tam==0) tam=1;

   diferencia=cuadro->tam_cad-tam;
   if(cuadro->justificar==1)//a la izquierda
    x=cuadro->pos_x+i_texto;
   else if(cuadro->justificar==2)//a la derecha
    x=cuadro->pos_x+i_texto+diferencia;
   else if(cuadro->justificar==3){//al centro
    medio=diferencia/2;
    x=cuadro->pos_x+i_texto+medio;
   }

   gotoxy(x,y);

   return 0;
}

int texto_suprime_caracter_izquierda(char *cad, int *i_texto)
{
   int i,tam;

   if(strlen(cad)<=(*i_texto)) return 0;
   for(i=*i_texto;cad[i]!='\0';i++){
    cad[i]=cad[i+1];
   }

   return 0;
}

int texto_suprime_caracter_derecha(char *cad, int *i_texto)
{
   int i,tam;

   tam=strlen(cad);
   if(((*i_texto)+1)==tam){
    cad[*i_texto]='\0';
    (*i_texto)--;
    if((*i_texto)<0) (*i_texto)=0;
    return 0;
   }
   for(i=*i_texto;i<tam;i++){
    cad[i]=cad[i+1];
   }

   return 0;
}

int texto_retrocede_caracter(char *cad, int *i_texto)
{
   int i;

   if((*i_texto)==0) return 0;
   (*i_texto)--;
   texto_suprime_caracter_izquierda(cad,i_texto);

   return 0;
}

int texto_agrea_derecha_caracter(char *cad, char tecla, int *i_texto)
{
   int i,tam;

   tam=strlen(cad);
   if(tam==0){
    cad[0]=tecla;
    cad[1]='\0';
    (*i_texto)=0;
    return 0;
   }
   for(i=tam;i>(*i_texto);i--){
    cad[i+1]=cad[i];
    if(i==((*i_texto)+1)) cad[i]=tecla;
   }
   (*i_texto)++;

   return 0;
}

int texto_agrea_izquierda_caracter(char *cad, char tecla, int *i_texto)
{
   int i,tam;

   tam=strlen(cad);
   if(tam==0){
    cad[0]=tecla;
    cad[1]='\0';
    (*i_texto)=1;
    return 0;
   }
   for(i=tam;i>=(*i_texto);i--){
    cad[i+1]=cad[i];
    if(i==(*i_texto)) cad[i]=tecla;
   }
   (*i_texto)++;

   return 0;
}

int texto_inserta_caracter(char *cad, char tecla, int *i_texto)
{
   int i,tam;

   tam=strlen(cad);
   if(tam==0){
    cad[0]=tecla;
    cad[1]='\0';
    (*i_texto)=0;
    return 0;
   }
   if((*i_texto)<tam) cad[*i_texto]=tecla;

   return 0;
}

int c_n_refresca(struct CUADRO_DE_NUMEROS *cuadro)
{
   int num;
   char cad_aux[81];
   
   if(cuadro->tipo==1)//num‚rico
    if(cuadro->texto[0]=='\0'){
     num=cuadro->min_tam;
     itoa(num,cad_aux,cuadro->base);

     strcpy(cuadro->texto,cad_aux);
     c_n_imprime(cuadro);
    }

   return 0;
}

int c_n_procesa(struct CUADRO_DE_NUMEROS *c_n,
                                      struct TECLADO *tec,
                                      int *i_cuadro, int *i_texto)
{
   int tam;
   int aux;
   char cad[81],cad_aux[81];
   long long int num;
   int i_t,i_c;

   strcpy(cad,c_n[*i_cuadro].texto);
   tam=strlen(c_n[*i_cuadro].texto);
   i_t=*i_texto;
   i_c=*i_cuadro;

   if(tec->derecha){
    (*i_texto)++;
    if((*i_texto)>=tam){
     aux=c_n[*i_cuadro].derecha;
     if(aux>=0){
      c_n_refresca(&(c_n[*i_cuadro]));
      *i_cuadro=aux;
      *i_texto=0;
     }
     else (*i_texto)--;
    }
    return 0;
   }
   else if(tec->izquierda){
    (*i_texto)--;
    if((*i_texto)<0){
     aux=c_n[*i_cuadro].izquierda;
     if(aux>=0){
      c_n_refresca(&(c_n[*i_cuadro]));
      *i_cuadro=aux;
      *i_texto=strlen(c_n[*i_cuadro].texto)-1;
      if((*i_texto)<0) (*i_texto)=0;
     }
     else (*i_texto)++;
    }
    return 0;
   }
   else if(tec->arriba){
    aux=c_n[*i_cuadro].arriba;
    if(aux>=0){
     c_n_refresca(&(c_n[*i_cuadro]));
     *i_cuadro=aux;
     *i_texto=0;
    }
    return 0;
   }
   else if(tec->abajo){
    aux=c_n[*i_cuadro].abajo;
    if(aux>=0){
     c_n_refresca(&(c_n[*i_cuadro]));
     *i_cuadro=aux;
     *i_texto=0;
    }
    return 0;
   }
   else if(tec->inicio){
    aux=c_n[*i_cuadro].inicio;
    if(aux>=0){
     c_n_refresca(&(c_n[*i_cuadro]));
     *i_cuadro=aux;
     *i_texto=0;
    }
    else{
     *i_texto=0;
    }
    return 0;
   }
   else if(tec->fin){
    aux=c_n[*i_cuadro].fin;
    if(aux>=0){
     c_n_refresca(&(c_n[*i_cuadro]));
     *i_cuadro=aux;
     *i_texto=0;
    }
    else{
     *i_texto=tam-1;
     if((*i_texto)<0) *i_texto=0;
    }
    return 0;
   }
   else if(tec->tabular){
    aux=c_n[*i_cuadro].tabular;
    if(aux>=0){
     c_n_refresca(&(c_n[*i_cuadro]));
     *i_cuadro=aux;
     *i_texto=0;
    }
    return 0;
   }
   else if(tec->suprimir){
    if(c_n[*i_cuadro].insertar==0)
     texto_suprime_caracter_izquierda(cad,&i_t);
    else if(c_n[*i_cuadro].insertar==1)
     texto_suprime_caracter_izquierda(cad,&i_t);
    else if(c_n[*i_cuadro].insertar==2)
     texto_suprime_caracter_derecha(cad,&i_t);
   }
   else if(tec->retroceder){
    texto_retrocede_caracter(cad,&i_t);
   }
   else{
    if(c_n[*i_cuadro].tipo==1){//num‚rico
     if(c_n[*i_cuadro].t_car[tec->tecla]){//si es un caracter permitido
      if((tam==1)&&(cad[0]=='0')){
       texto_inserta_caracter(cad,tec->tecla,&i_t);
       if(c_n[*i_cuadro].insertar==1) i_t++;
      }
      else{
       if(c_n[*i_cuadro].insertar==0)
        texto_inserta_caracter(cad,tec->tecla,&i_t);
       else if(c_n[*i_cuadro].insertar==1)
        texto_agrea_izquierda_caracter(cad,tec->tecla,&i_t);
       else if(c_n[*i_cuadro].insertar==2){
        if(cad[i_t]!='\0') texto_agrea_derecha_caracter(cad,tec->tecla,&i_t);
        else{
         texto_agrea_izquierda_caracter(cad,tec->tecla,&i_t);
         i_t--; if(i_t<0) i_t=0;
        }
       }
      }
      if(i_t>c_n[*i_cuadro].tam_cad) i_t=c_n[*i_cuadro].tam_cad;
      if(strlen(cad)>=c_n[*i_cuadro].tam_cad) cad[c_n[*i_cuadro].tam_cad]='\0';
     }
    }
    else{//texto
     if(c_n[*i_cuadro].t_car[tec->tecla]){//si es un caracter permitido
      if(c_n[*i_cuadro].insertar==0)
       texto_inserta_caracter(cad,tec->tecla,&i_t);
      else if(c_n[*i_cuadro].insertar==1)
       texto_agrea_izquierda_caracter(cad,tec->tecla,&i_t);
      else if(c_n[*i_cuadro].insertar==2){
       if(cad[i_t]!='\0') texto_agrea_derecha_caracter(cad,tec->tecla,&i_t);
       else{
        texto_agrea_izquierda_caracter(cad,tec->tecla,&i_t);
        i_t--; if(i_t<0) i_t=0;
       }
      }
      if(i_t>c_n[*i_cuadro].tam_cad) i_t=c_n[*i_cuadro].tam_cad;
      if(strlen(cad)>=c_n[*i_cuadro].tam_cad) cad[c_n[*i_cuadro].tam_cad]='\0';
     }
    }
   }

   if(c_n[*i_cuadro].tipo==1){//num‚rico
    num=strtoll(cad,NULL,c_n[*i_cuadro].base);
    if(cad[0]=='\0'){
     num=c_n[*i_cuadro].min_tam;
     i_t=0;
    }
    if((num>=c_n[*i_cuadro].min_tam)&&(num<=c_n[*i_cuadro].max_tam)){
     *i_texto=i_t;
     strcpy(c_n[*i_cuadro].texto,cad);
     c_n[*i_cuadro].val=num;
    }
   }
   else{//texto
    *i_texto=i_t;
    strcpy(c_n[*i_cuadro].texto,cad);
    if(cad[0]=='\0') *i_texto=0;
   }
   
   return 0;
}

int c_n_crea_numero(struct CUADRO_DE_NUMEROS *cuadro, int *n, int min, int max,
                    int base)
{
   int x,y;
   int col_texto=15,col_fondo=0;
   int tam_cadena=16;
   enum {inserta,izquierda,derecha,centro};

   x=wherex();y=wherey();

   cuadro->tipo=1;//num‚rico
   cuadro->insertar=derecha;//agrega a la derecha
   itoa(*n,cuadro->texto,base);
   cuadro->justificar=derecha;//texto hacia la derecha
   cuadro->col_texto=col_texto;
   cuadro->col_fondo=col_fondo;
   cuadro->pos_x=x;
   cuadro->pos_y=y;
   cuadro->tam_cad=tam_cadena;

   cuadro->val=*n;
   cuadro->pval=n;
   cuadro->min_tam=min;
   cuadro->max_tam=max;
   cuadro->base=base;
   
   cuadro->izquierda=-1;
   cuadro->derecha=-1;
   cuadro->arriba=-1;
   cuadro->abajo=-1;
   cuadro->inicio=-1;
   cuadro->fin=-1;
   cuadro->tabular=-1;
   
   c_n_inicia_t_car(cuadro->t_car,0);
   if(base==16)      c_n_agrega_exadecimal(cuadro->t_car);
   else if(base==10) c_n_agrega_decimal(cuadro->t_car);
   else if(base==2)  c_n_agrega_binario(cuadro->t_car);


   return 0;
}

int c_n_crea_texto(struct CUADRO_DE_NUMEROS *cuadro, char *texto)
{
   int col_texto=15,col_fondo=0;
   int tam_cadena=81-wherex();
   enum {INSERTA,IZQUIERDA,DERECHA,CENTRO};

   cuadro->tipo=2;//texto
   cuadro->insertar=IZQUIERDA;//agrega a la derecha
   strcpy(cuadro->texto,texto);
   cuadro->ptexto=texto;
   cuadro->justificar=IZQUIERDA;//texto hacia la derecha
   cuadro->col_texto=col_texto;
   cuadro->col_fondo=col_fondo;
   cuadro->pos_x=wherex();
   cuadro->pos_y=wherey();
   cuadro->tam_cad=tam_cadena;

   cuadro->val=0;
   cuadro->pval=NULL;
   cuadro->min_tam=0;
   cuadro->max_tam=0;
   cuadro->base=10;
   
   cuadro->izquierda=-1;
   cuadro->derecha=-1;
   cuadro->arriba=-1;
   cuadro->abajo=-1;
   cuadro->inicio=-1;
   cuadro->fin=-1;
   cuadro->tabular=-1;
   
   c_n_inicia_t_car(cuadro->t_car,1);

   return 0;
}

int c_n_cambia_color(struct CUADRO_DE_NUMEROS *c_n, int n,
                     int col_t, int col_f)
{
   int i;

   for(i=0;i<n;i++){
    c_n[i].col_texto=col_t;
    c_n[i].col_fondo=col_f;
   }

   return 0;
}

int c_n_relacion_tabular(struct CUADRO_DE_NUMEROS *c_n, int n)
{
   int i;

   for(i=0;i<n;i++){
    if((i+1)<n){
     c_n[i].tabular=i+1;
    }
    else{
     c_n[i].tabular=0;
    }
   }

   return 0;
}

int c_n_relacion_fila(struct CUADRO_DE_NUMEROS *c_n, int inicio, int fin)
{
   int i;

   if(inicio<fin)
    for(i=inicio;i<=fin;i++){
     if(i==inicio){
      c_n[i].derecha=i+1;
     }
     else if(i==fin){
      c_n[i].izquierda=i-1;
     }
     else{
      c_n[i].derecha=i+1;
      c_n[i].izquierda=i-1;
     }
    }

   return 0;
}

int c_n_relacion_columna(struct CUADRO_DE_NUMEROS *c_n, int inicio, int fin)
{
   int i;

   if(inicio<fin)
    for(i=inicio;i<=fin;i++){
     if(i==inicio){
      c_n[i].abajo=i+1;
     }
     else if(i==fin){
      c_n[i].arriba=i-1;
     }
     else{
      c_n[i].abajo=i+1;
      c_n[i].arriba=i-1;
     }
    }

   return 0;
}

int c_n_relacion_multiple_derecha(struct CUADRO_DE_NUMEROS *c_n,
                             int inicio, int fin, int i_cuadro)
{
   int i;

   if(inicio<=fin) for(i=inicio;i<=fin;i++) c_n[i].izquierda=i_cuadro;
   c_n[i_cuadro].derecha=inicio;

   return 0;
}

int c_n_relacion_multiple_izquierda(struct CUADRO_DE_NUMEROS *c_n,
                             int inicio, int fin, int i_cuadro)
{
   int i;

   if(inicio<=fin) for(i=inicio;i<=fin;i++) c_n[i].derecha=i_cuadro;
   c_n[i_cuadro].izquierda=inicio;

   return 0;
}

int c_n_relacion_multiple_arriba(struct CUADRO_DE_NUMEROS *c_n,
                             int inicio, int fin, int i_cuadro)
{
   int i;

   if(inicio<=fin) for(i=inicio;i<=fin;i++) c_n[i].abajo=i_cuadro;
   c_n[i_cuadro].arriba=inicio;

   return 0;
}

int c_n_relacion_multiple_abajo(struct CUADRO_DE_NUMEROS *c_n,
                                int inicio, int fin, int i_cuadro)
{
   int i;

   if(inicio<=fin) for(i=inicio;i<=fin;i++) c_n[i].arriba=i_cuadro;
   c_n[i_cuadro].abajo=inicio;

   return 0;
}

int editar_linea_de_instruccion(INSTRUCCION_MAP *_instr, int y,
                                int exadecimal, int n, int t_p_2)
{
   int i,base;
   INSTRUCCION_MAP aux_instr=*_instr;
   int color_fondo_seleccion=0;
   struct TECLADO tec;
   struct CUADRO_DE_NUMEROS c_n[CANTIDAD_DE_ELEMENTOS_DEL_CUADRO_INSTRUCCION];
   int i_cuadro,i_texto;

   textbackground(color_fondo_seleccion);

   funcion_copia_instruccion_cuadro(c_n,&aux_instr);
   if(exadecimal) base=16; else base=10;
   inicia_cuadro_de_numeros(c_n,t_p_2,color_fondo_seleccion,base);

   if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==5){
    c_n[0].derecha=2;
    c_n[2].izquierda=0;
   }
   
   for(i=0;i<CANTIDAD_DE_ELEMENTOS_DEL_CUADRO_INSTRUCCION;i++)
    itoa(c_n[i].val,c_n[i].texto,base);
   gotoxy(1,c_n[0].pos_y);
   textcolor(11+128);
   cprintf("instrucci¢n %4d>",n+1);
   //imprime todo
   for(i=0;i<CANTIDAD_DE_ELEMENTOS_DEL_CUADRO_INSTRUCCION;i++){
    rellena_con_caracter(' ',c_n[i].pos_x);
    c_n_imprime(&(c_n[i]));
   }
   rellena_con_caracter(' ',80);

   i_cuadro=i_texto=0;
   do{
      c_n_imprime(&(c_n[i_cuadro]));
      c_n_posiciona_cursor(&(c_n[i_cuadro]),i_texto);
      lee_teclado(&tec);
      c_n_procesa(c_n,&tec,&i_cuadro,&i_texto/*,exadecimal*/);
     }while((tec.tecla!=27)&&(tec.tecla!=13));

   funcion_copia_cuadro_instruccion(&aux_instr,c_n);
   
   if(tec.tecla!=27){
    *_instr=aux_instr;
    return 1;//modifica
   }

   return 0;//no modifica
}

int c_n_dialogo(struct CUADRO_DE_NUMEROS *c_n)//arreglo de elementos
{
   struct TECLADO tec;
   int i_cuadro,i_texto;

   i_cuadro=i_texto=0;
   do{
      c_n_imprime(&(c_n[i_cuadro]));
      c_n_posiciona_cursor(&(c_n[i_cuadro]),i_texto);
      lee_teclado(&tec);
      c_n_procesa(c_n,&tec,&i_cuadro,&i_texto);
     }while((tec.tecla!=27)&&(tec.tecla!=13));

   if(tec.tecla!=27){
    return 1;//modifica
   }

   return 0;//no modifica
}

int c_n_actualiza_valores(struct CUADRO_DE_NUMEROS *c_n, int n)
{
   int i;

   for(i=0;i<n;i++){
    if(c_n[i].tipo==1){//num‚rico
     if(c_n[i].pval!=NULL){
      *(c_n[i].pval)=c_n[i].val;
     }
    }
    else if(c_n[i].tipo==2){//texto
     if(c_n[i].ptexto!=NULL){
      strcpy(c_n[i].ptexto,c_n[i].texto);
     }
    }
   }

   return 0;
}

int imprime_cuadro_de_macros(int i_macro, int y)
{
   int x;
   
   gotoxy(2,y-2);
   textcolor(15);
   cprintf("(MACRO: %3d)",i_macro+1);
   textcolor(11);
   if((lista_macro_instr[i_macro].nombre)!=NULL)
    cprintf(" %s",lista_macro_instr[i_macro].nombre); x=wherex();
   rellena_con_caracter(' ',79);
   gotoxy(x,y-2);
   
   return 0;
}

int procesa_teclado_macros(struct TECLADO *tec, int *i_macro)
{
   int i_m=*i_macro;

   if(tec->arriba) i_m--;
   else if(tec->abajo) i_m++;
   
   if(i_m<0) return 0;
   if(i_m>=MAXIMA_CANTIDAD_DE_MACRO_INSTRUCCION_LISTA_MAP) return 0;

   if(lista_macro_instr[i_m].i!=NULL){
    *i_macro=i_m;
   }

   return 0;
}

int editar_linea_de_macro_instruccion(INSTRUCCION_MAP *_instr, int y, int n)
{
   int i;
   INSTRUCCION_MAP aux_instr=*_instr;
   int color_fondo_seleccion=0;
   struct TECLADO tec;
   int i_macro=0;

   textbackground(color_fondo_seleccion);
   gotoxy(1,y-3);
   cprintf("ÉÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍLISTA DE MACROSÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ»");
   gotoxy(1,y-2);
   cprintf("º                                                                              º");
   gotoxy(1,y-1);
   cprintf("ÈÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ¼");

   gotoxy(1,y);
   textcolor(11+128);
   cprintf("instrucci¢n %4d>",n+1);
   textcolor(11);
   cprintf(" (MACRO)   \"%s\"",aux_instr.nombre);
   rellena_con_caracter(' ',80);
   do{
      imprime_cuadro_de_macros(i_macro,y);
//      c_n_posiciona_cursor(&(c_n[i_cuadro]),i_texto);
      lee_teclado(&tec);
      procesa_teclado_macros(&tec,&i_macro);
     }while((tec.tecla!=27)&&(tec.tecla!=13));

   if(tec.tecla!=27){
    if((lista_macro_instr[i_macro].i)!=NULL){
     *_instr=lista_macro_instr[i_macro];
     return 1;//modifica
    }
    else return 0;//no modifica
   }

   return 0;//no modifica
}

int prueba_sistema_de_seleccion_por_patron_MAP(MAP *map,
                       int *cantidad_de_instrucciones,
                       INSTRUCCION_MAP *_instr,
                       int exadecimal,
                       struct FORMATO_DE_DATOS *fd[MAXIMA_CANTIDAD_DE_DATOS],
                       const char *com,
                       const char *principal,
                       int *sale_de_ayuda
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
   INSTRUCCION_MAP *u_instr;
   //sirve para acumular las instrucciones
   MAP *map_retroceder;
   int y_instruccion=24;
   int pos_bit=0;
   int no_pasa_la_primera_vez=1;
   INSTRUCCION_MAP instr_copia, instr_aux={
                                           0,0,0,0,0,0,//instrucci¢n
                                           NULL,
                                           0,
                                           NULL
                                          };


   if(map==NULL) exit(1);
   map_retroceder=asignar_MAP(*cantidad_de_instrucciones+AD_MAP,map->patron);
   if(map_retroceder==NULL) {
    fprintf(stderr," No hay suficiente memoria asociativa");
    exit(1);
   }
   
   textbackground(3);
   textcolor(11);
   clrscr(); gotoxy(1,4);
   imprime_estructura_MAP_base_32x8(altura);

   imprime_comentario(66, altura-3, 7, 14, '#', com);
   
   textcolor(8);
   for(i=0;i<CC;i++){ gotoxy(pos_x(i),pos_y(i)+altura); cprintf("°");}

   map_aux=asignar_MAP(map->bloque,map->patron);
   if(map_aux==NULL) {
    fprintf(stderr," No hay suficiente memoria asociativa");
    exit(1);
   }

   textbackground(color_fondo);
   gotoxy(1,19);
   textcolor(15);
   cprintf(" OPERACIàN: ");
   rellena_con_caracter(' ',80);

   imprime_menu1_map();

   textcolor(color_instruccion);
   textbackground(color_fondo);

   //ÖNDICE DE BIT
   gotoxy(80-2,altura+5); textcolor(15); cprintf("BIT");
   gotoxy(80-2,altura+5+7); textcolor(15); cprintf("BIT");
   
   textcolor(color_instruccion);

   for(j=0;j<map_aux->t_b_2;j++) map_g.p[map_aux->i_b_i+j].q = 0;
   imprime_patron(map,map_aux,&instr_aux,altura,
                  inicio,inicio_dato,pos_bit,fd);

   gotoxy(14,20);
   textcolor(color_instruccion);
   if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6)
    cprintf(
        "    (Cod. de Op.) (Salto)  (Dato) (M scara) (Dato Pat.) (Dir. Pat.)");
   else
    cprintf(
        "    (Cod. de Op.)          (Dato) (M scara) (Dato Pat.) (Dir. Pat.)");

   textbackground(color_fondo);
   imprime_modifica_archivo(archivo_modificado);
   
   textcolor(color_instruccion);
   while(kbhit()) getch();
   k=0;
   cont=0;
   cont_ad=0;
   copia_palabra_MAP(map_retroceder,map,0,0);
   for(;;)
    {
         gotoxy(1,25);
         if(*cantidad_de_instrucciones)
          if(cont>=(*cantidad_de_instrucciones)){
           textcolor(15); textbackground(4);
           cprintf(" éLTIMA INSTRUCCIàN, TOTAL:%d",
                     cuenta_instrucciones(*cantidad_de_instrucciones,_instr)
                  );
          }
          else{
           textcolor(color_instruccion); textbackground(color_fondo);
          }
         else{
          textcolor(color_instruccion); textbackground(color_fondo);
         }
         rellena_con_caracter(' ',79);
         textcolor(color_instruccion); textbackground(color_fondo);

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
              if(inicio>=map->patron) inicio = map->patron-1;
             }
             //abajo
             else if(tecla==80) {inicio-=CC;if(inicio<0) inicio+=CC;}
             //arriba
             else if(tecla==72) {
              inicio+=CC;
              if(inicio>=map->patron) inicio-=CC;
             }
             //retrocede p gina (retrocede instrucci¢n)
             else if(tecla==73) {
              cont-=2; if(cont<0) cont=0;
              k--; if(k<0) k=0;
              copia_palabra_MAP(map,map_retroceder,0,cont);
              break;
             }
             //avanza p gina (avanza instrucci¢n)
             else if(tecla==81) {
              break;
             }
             //inicio
             else if(tecla==71) {
              inicio_dato-=2; if(inicio_dato<0) inicio_dato=0;
             }
             //f¡n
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
              libera_memoria_MAP( map_retroceder);
              //imprime_ayuda();
              imprime_ayuda2();
              *sale_de_ayuda=cont-1;
              if((*sale_de_ayuda)<0) *sale_de_ayuda=0;
              return 1;//regresa
             }
             //F2, GUARDAR
             else if(tecla==60) {
              if(archivo_modificado){
               if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6)
                guarda_archivo_modifica_archivo(principal,exadecimal);
               else
                guarda_archivo_modifica_archivo_sis1(principal,exadecimal);
               archivo_modificado=0;
               textbackground(color_fondo);
               imprime_modifica_archivo(archivo_modificado);
              }
             }
             //F3, NUEVO
             else if(tecla==61) {
              libera_memoria_MAP( map_aux);
              libera_memoria_MAP( map_retroceder);
              return 2;//regresa y crea archivo nuevo
             }
             //F4, EDITAR
             else if(tecla==62) {
              if(cont){
               cont--;
               k--; if(k<0) k=0;
              }
              else break;
              
              imprime_menu2_map();
              if(_instr[cont].i==NULL)//macro_instrucci¢n
               i=editar_linea_de_instruccion(&(_instr[cont]),y_instruccion,
                                             exadecimal,cont,map->t_p_2);
              else{
               i=editar_linea_de_macro_instruccion(&(_instr[cont]),
                                                   y_instruccion,cont);
               textbackground(color_fondo);                                    
               gotoxy(1,y_instruccion-3);rellena_con_caracter(' ',80);
               gotoxy(1,y_instruccion-2);rellena_con_caracter(' ',80);
               gotoxy(1,y_instruccion-1);rellena_con_caracter(' ',80);
              }
              if(i){//archivo modificado
               archivo_modificado=1;
               textbackground(color_fondo);
               imprime_modifica_archivo(archivo_modificado);
              }
              imprime_menu1_map();
              textbackground(color_fondo);
              copia_palabra_MAP(map,map_retroceder,0,cont);
              break;
             }
             //F5, AGREGAR
             else if(tecla==63) {
              if(cont){
               agrega_instruccion_modifica_archivo(cont-1,
                                                  cantidad_de_instrucciones,
                                                  instr_aux);
               archivo_modificado=1;
               textbackground(color_fondo);
               imprime_modifica_archivo(archivo_modificado);
               cont_ad++;
               break;
              }
              else if((*cantidad_de_instrucciones)==0){
               agrega_instruccion_modifica_archivo(cont,
                                                  cantidad_de_instrucciones,
                                                  instr_aux);
               archivo_modificado=1;
               textbackground(color_fondo);
               imprime_modifica_archivo(archivo_modificado);
               cont_ad++;
               break;
              }
             }
             //F6, COPIAR
             else if(tecla==64) {
              if(cont){
               copiado=1;
               instr_copia=_instr[cont-1];
              }
             }
             //F7, PEGAR
             else if(tecla==65) {
              if(copiado){
               if(cont){
                agrega_instruccion_modifica_archivo(cont-1,
                                                  cantidad_de_instrucciones,
                                                  instr_copia);
                archivo_modificado=1;
                imprime_modifica_archivo(archivo_modificado);
                cont_ad++;
                break;
               }
               else{
                agrega_instruccion_modifica_archivo(cont,
                                                  cantidad_de_instrucciones,
                                                  instr_copia);
                archivo_modificado=1;
                imprime_modifica_archivo(archivo_modificado);
                cont_ad++;
                break;
               }
              }
             }
             //F8, ELIMINAR
             else if(tecla==66) {
              if(cont){
               elimina_instruccion_modifica_archivo(cont-1,
                                            cantidad_de_instrucciones);
               archivo_modificado=1;
               imprime_modifica_archivo(archivo_modificado);
               if((*cantidad_de_instrucciones)==0){
                gotoxy(1,y_instruccion-3);rellena_con_caracter(' ',80);
                gotoxy(1,y_instruccion-2);rellena_con_caracter(' ',80);
                gotoxy(1,y_instruccion-1);rellena_con_caracter(' ',80);
                gotoxy(1,y_instruccion);rellena_con_caracter(' ',80);
               }
               cont-=2; if(cont<0) cont=0;
               k--; if(k<0) k=0;
               copia_palabra_MAP(map,map_retroceder,0,cont);
               cont_ad--;
               break;
              }
             }
             //F9, AGREGAR MACRO-INSTRUCCIàN
             else if(tecla==67) {
              if(lista_macro_instr[0].i==NULL) continue;
              if(cont){
               agrega_instruccion_modifica_archivo(cont-1,
                                                  cantidad_de_instrucciones,
                                                  lista_macro_instr[0]);
               archivo_modificado=1;
               textbackground(color_fondo);
               imprime_modifica_archivo(archivo_modificado);
               cont_ad++;
               break;
              }
              else if((*cantidad_de_instrucciones)==0){
               agrega_instruccion_modifica_archivo(cont,
                                                  cantidad_de_instrucciones,
                                                  lista_macro_instr[0]);
               archivo_modificado=1;
               textbackground(color_fondo);
               imprime_modifica_archivo(archivo_modificado);
               cont_ad++;
               break;
              }
             }
             
             if(cont) imprime_patron(map,map_aux,&(_instr[cont-1]),
                                     altura,inicio,inicio_dato,pos_bit,fd);
             else imprime_patron(map,map_aux,&instr_aux,altura,inicio,
                                 inicio_dato,pos_bit,fd);
             
             tecla=getch();
            } while(!tecla);
         }

         textcolor(color_instruccion); textbackground(color_fondo);
         
         if(cont>=(*cantidad_de_instrucciones)) {
          if(tecla==27){
           libera_memoria_MAP( map_aux);
           libera_memoria_MAP( map_retroceder);
           return 0;//escape
          }
          continue;
         }
         else{
          copia_palabra_MAP(map_retroceder,map,cont,0);
         }
         
         if(tecla==27){
          libera_memoria_MAP( map_aux);
          libera_memoria_MAP( map_retroceder);
          return 0;//escape
         }
         else if(tecla==13) {//enter
          ejecuta_instrucciones(map,map_retroceder,
                                *cantidad_de_instrucciones,_instr,cont);
          cont=(*cantidad_de_instrucciones)-1;
          if(k<cont) k=cont;
         }
         else{
          if(*sale_de_ayuda>0){//viene de la ayuda
           ejecuta_instrucciones(map,map_retroceder,
                                 (*sale_de_ayuda)+1,_instr,cont);
           cont=*sale_de_ayuda;
           if(k<cont) k=cont;
           *sale_de_ayuda=0;
          }
          if((tecla2==0)||(tecla==' '))
           ejecuta_instruccion(map,&(_instr[cont]));
          else continue;
         }

         for(j=0;j<map_aux->t_b_2;j++) map_g.p[map_aux->i_b_i+j].q=0;
         u_instr=busca_ultima_instruccion(&(_instr[cont]));
         F_MAP(map_aux, 0, 0, 0, 0, u_instr->dato_patron,u_instr->dir_patron);

         gotoxy(12,19);
         textcolor(14); textbackground(color_fondo);
         imprime_codigo_de_operacion(&(_instr[cont]));
         rellena_con_caracter(' ',80);

         gotoxy(20,altura-1);
         imprime_salto(&(_instr[cont]));
         rellena_con_caracter(' ',56);

         textbackground(color_fondo);
         imprime_patron(map,map_aux,&(_instr[cont]),altura,inicio,
                        inicio_dato,pos_bit,fd);

         textcolor(11); textbackground(color_fondo_instruccion);
         gotoxy(1,y_instruccion);
         imprime_insruccion(&(_instr[cont]),exadecimal,cont);
         rellena_con_caracter(' ',80);

         textcolor(color_instruccion);
         if(k>0) {
             gotoxy(1,y_instruccion-1);
             if((cont-1)>=0)
              imprime_insruccion(&(_instr[cont-1]),exadecimal,cont-1);
              rellena_con_caracter(' ',80);
           }
         if(k>1) {
             gotoxy(1,y_instruccion-2);
             if((cont-2)>=0)
              imprime_insruccion(&(_instr[cont-2]),exadecimal,cont-2);
              rellena_con_caracter(' ',80);
           }
         if(k>2) {
             gotoxy(1,y_instruccion-3);
             if((cont-3)>=0)
              imprime_insruccion(&(_instr[cont-3]),exadecimal,cont-3);
              rellena_con_caracter(' ',80);
           }
         textbackground(color_fondo);
         if(k<=cont) k++;
         cont++;
    }
   libera_memoria_MAP( map_aux);
   libera_memoria_MAP( map_retroceder);

   return 0;
}

int busca_espacio_numero(const char *linea, int *i, int *conf, int exadecimal)
{
   char cad[30]="";

   if(busca_numero(linea,i,cad,exadecimal)){
    if(exadecimal) *conf=strtol(cad,NULL,16);//exadecimal
    else           *conf=strtol(cad,NULL,10);//decimal
   }

   return 0;
}

int busca_linea_configuracion_de_sistema_nombre(const char *linea,
                                                const char *cad,
                                                char *nom)
{
   int i;
   char aux[80];

   i=0;
   if(busca_espacio_palabra(linea,&i,cad))
    if(busca_espacio_nombre(linea,&i,aux)){
     strcpy(nom,aux);
     return 1;//encontr¢ configuraci¢n
    }
    
   return 0;
}

int busca_linea_configuracion_de_sistema(const char *linea,
                                         const char *cad, int *conf,
                                         int exadecimal)
{
   int i;

   i=0;
   if(busca_espacio_palabra(linea,&i,cad))
    if(busca_espacio_numero(linea,&i,conf,exadecimal)) return 1;//encontr¢ configuraci¢n

   return 0;
}

int busca_configuracion_de_sistema(FILE *archivo)
{
   char linea[1024];
   int e=0;//decimal
   int c_de_b_m=-1;
   fpos_t pos;

   while((!ferror(archivo))&&(!feof(archivo)))
        {
         linea[0]='\0';
         if(lee_linea_de_archivo(archivo, linea)) break;

         busca_exadecimal(linea,&e);
         busca_linea_configuracion_de_sistema_nombre(linea,
                                              "NOMBRE_DE_SISTEMA_MAP",
                                              NOMBRE_DE_SISTEMA_MAP);
         busca_linea_configuracion_de_sistema(linea,
                               "CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP",
                               &CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP,e);
         busca_linea_configuracion_de_sistema(linea,
                       "CANTIDAD_DE_BITS_MAP",&c_de_b_m,e);
         busca_linea_configuracion_de_sistema(linea,
                       "CANTIDAD_DE_SALTOS_MAP",&CANTIDAD_DE_SALTOS_MAP,e);
         busca_linea_configuracion_de_sistema(linea,
                       "CANTIDAD_DE_SALTOS_ADICIONAL_MAP",
                       &CANTIDAD_DE_SALTOS_ADICIONAL_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO1_MAP",&SALTO1_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO2_MAP",&SALTO2_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO3_MAP",&SALTO3_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO4_MAP",&SALTO4_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO5_MAP",&SALTO5_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO6_MAP",&SALTO6_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO7_MAP",&SALTO7_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO8_MAP",&SALTO8_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO9_MAP",&SALTO9_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO10_MAP",&SALTO10_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO11_MAP",&SALTO11_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO12_MAP",&SALTO12_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO13_MAP",&SALTO13_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO14_MAP",&SALTO14_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO15_MAP",&SALTO15_MAP,e);
         busca_linea_configuracion_de_sistema(linea,"SALTO16_MAP",&SALTO16_MAP,e);
        }
   pos=0;
   fsetpos(archivo,&pos);

   if(c_de_b_m==1) CANTIDAD_DE_BITS_MAP=1;
   else if(c_de_b_m==2) CANTIDAD_DE_BITS_MAP=2;
   else if(c_de_b_m==4) CANTIDAD_DE_BITS_MAP=4;
   else if(c_de_b_m==8) CANTIDAD_DE_BITS_MAP=8;
   else if(c_de_b_m==16) CANTIDAD_DE_BITS_MAP=16;
   else if(c_de_b_m==32) CANTIDAD_DE_BITS_MAP=32;

   if((CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP!=6)&&
      (CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP!=5)){
    //El sistema no est  preparado para manejar otro tipo de configuraci¢n
    fprintf(stderr,"\nError, CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP = %d",
              CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP);
    exit(1);
   }

   return 0;
}

int inicializa_modifica_archivo()
{
   mod_arch.linea=NULL;
   mod_arch.i=0;
   mod_arch.p=NULL;
}

int elimina_modifica_archivo_2(struct MODIFICA_ARCHIVO *p)
{
   free(p->linea);
   if(p->p!=NULL) elimina_modifica_archivo_2(p->p);
   free(p->p);

   return 0;
}

int elimina_modifica_archivo()
{
   free(mod_arch.linea);
   if(mod_arch.p!=NULL) elimina_modifica_archivo_2(mod_arch.p);
   free(mod_arch.p);

   return 0;
}

int agrega_linea_instruccion_modifica_archivo(int pos, int tipo)
{
   int i;
   struct MODIFICA_ARCHIVO *p1,*p2,*aux_p;

   p1=&mod_arch;
   i=0;
   do{
      if(p1->i){//si es instrucci¢n o macro-instrucci¢n
       if(i==pos){//agrega elemento
        aux_p=_calloc(1,sizeof(struct MODIFICA_ARCHIVO),"1_1");
        aux_p->linea=NULL;
        aux_p->i=tipo;//1:instrucci¢n, 2:macro-instrucci¢n
        //agrega
        aux_p->p=p1->p;
        p1->p=aux_p;
        break;
       }
       i++;
      }
      //intercambia
      p2=p1->p;
      p1=p2;
     }while(p1!=NULL);

   return 0;
}

int elimina_linea_instruccion_modifica_archivo(int pos)
{
   int i;
   struct MODIFICA_ARCHIVO *p1,*p2,*anterior_p;

   anterior_p=NULL;
   p1=&mod_arch;
   i=0;
   do{
      if(p1->i){//si es instrucci¢n o macro-instrucci¢n
       if(i==pos){//elimina elemento
        if(anterior_p!=NULL){
         if((pos!=0)||(p1->p!=NULL)){
          anterior_p->p=p1->p;
          free(p1->linea);
          free(p1);
         }
         else p1->i=0;//primera instrucci¢n
        }
        break;
       }
       i++;
      }
      //intercambia
      p2=p1->p;
      anterior_p=p1;
      p1=p2;
     }while(p1!=NULL);

   return 0;
}

int agrega_linea_primera_instruccion_modifica_archivo(int tipo)
{
   int i;
   struct MODIFICA_ARCHIVO *p1,*p2;

   p1=&mod_arch;
   do{
      if(p1->linea==NULL){//Primera instrucci¢n
       p1->i=tipo;//instrucci¢n ¢ macro-instrucci¢n
       p1->p=NULL;
       break;
      }
      //intercambia
      p2=p1->p;
      p1=p2;
     }while(p1!=NULL);

   return 0;
}

struct MODIFICA_ARCHIVO *agrega_linea_modifica_archivo(
                      struct MODIFICA_ARCHIVO *m_a, const char *linea, int n)
{
   m_a->linea=asigna_y_copia_nombre(linea);
   m_a->i=n;
   m_a->p=_calloc(1,sizeof(struct MODIFICA_ARCHIVO),"1_1");
   m_a->p->p=NULL;
   m_a->p->i=0;
   m_a->p->linea=NULL;

   return m_a->p;
}

int agrega_instruccion_modifica_archivo(int pos,
                                        int *cantidad_de_instrucciones,
                                        INSTRUCCION_MAP _instr)
{
   int i,tipo;

   if((*cantidad_de_instrucciones)>=(MAXIMA_CANTIDAD_DE_INSTRUCCIONES+AD_MAP)){
    return 1;
   }
   if(_instr.i==NULL) tipo=1;//instrucci¢n
   else               tipo=2;//macro-instrucci¢n
   if((*cantidad_de_instrucciones)==0){
    if(pos==0){//primera instruccion
     instr[0]=_instr;
     (*cantidad_de_instrucciones)++;
     agrega_linea_primera_instruccion_modifica_archivo(tipo);
     return 0;
    }
    else{
     fprintf(stderr,"\npos!=0",pos);
     exit(2);
    }
   }

   for(i=(*cantidad_de_instrucciones)-1;i>=pos;i--){
    if(i==pos) instr[i+1]=_instr;
    else instr[i+1]=instr[i];
   }
   (*cantidad_de_instrucciones)++;
   agrega_linea_instruccion_modifica_archivo(pos,tipo);
   
   return 0;
}

int elimina_instruccion_modifica_archivo(int pos,
                                         int *cantidad_de_instrucciones)
{
   int i;

   if((*cantidad_de_instrucciones)==0){
    return 1;
   }
   for(i=pos;i<((*cantidad_de_instrucciones)-1);i++){
    instr[i]=instr[i+1];
   }
   (*cantidad_de_instrucciones)--;
   elimina_linea_instruccion_modifica_archivo(pos);
   
   return 0;
}

int carga_configuracion_de_sistema(int i_conf)
{
   CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP=sistema_map2[i_conf].c_p_i;
   CANTIDAD_DE_SALTOS_MAP=sistema_map2[i_conf].c_s;
   CANTIDAD_DE_SALTOS_ADICIONAL_MAP=sistema_map2[i_conf].c_s_a;
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=1)
    SALTO1_MAP=sistema_map2[i_conf].t_s[0];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=2)
    SALTO2_MAP=sistema_map2[i_conf].t_s[1];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=3)
    SALTO3_MAP=sistema_map2[i_conf].t_s[2];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=4)
    SALTO4_MAP=sistema_map2[i_conf].t_s[3];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=5)
    SALTO5_MAP=sistema_map2[i_conf].t_s[4];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=6)
    SALTO6_MAP=sistema_map2[i_conf].t_s[5];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=7)
    SALTO7_MAP=sistema_map2[i_conf].t_s[6];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=8)
    SALTO8_MAP=sistema_map2[i_conf].t_s[7];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=9)
    SALTO9_MAP=sistema_map2[i_conf].t_s[8];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=10)
    SALTO10_MAP=sistema_map2[i_conf].t_s[9];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=11)
    SALTO11_MAP=sistema_map2[i_conf].t_s[10];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=12)
    SALTO12_MAP=sistema_map2[i_conf].t_s[11];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=13)
    SALTO13_MAP=sistema_map2[i_conf].t_s[12];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=14)
    SALTO14_MAP=sistema_map2[i_conf].t_s[13];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=15)
    SALTO15_MAP=sistema_map2[i_conf].t_s[14];
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=16)
    SALTO16_MAP=sistema_map2[i_conf].t_s[15];
    
   CANTIDAD_DE_BITS_MAP=sistema_map2[i_conf].c_b;

   strcpy(NOMBRE_DE_SISTEMA_MAP,sistema_map2[i_conf].nombre);

   return 0;
}

int elimina_caracter(char *cad, int i)
{
   int j;
   
   for(j=i;cad[j]!='\0';j++){
    cad[j]=cad[j+1];
   }
   
   return 0;
}

int agrega_caracter(char *cad, char c, int i)
{
   int j;
   char car;
   
   for(j=78;j>=i;j--){
    car=cad[j];
    if((j!=78)||(cad[79]!='\0')) cad[j+1]=car;
   }
   cad[i]=c;

   return 0;
}

int ingresa_nombre(char *nombre)
{
   int i,j;
   int inicial_x,inicial_y;
   char cad[80],c;
   int  color=11;

   strcpy(cad,nombre);
   cad[79]='\0';
   textcolor(color);
   inicial_x=wherex(); inicial_y=wherey();
   for(i=0;(i<79);)
      {
       gotoxy(inicial_x,inicial_y);
       cprintf("%s",cad); rellena_con_caracter(' ',80);
       gotoxy(inicial_x+i,inicial_y);
       c=getch();
       if(c==13) break;
       else if(c==27){
        return 0;
       }
       else if(c==8){//retroceso
        i--;
        if(i<0) i++;
        else
         for(j=i;j<79;j++){
          cad[j]=cad[j+1];
         }
       }
       else if(c==0)
              {
               c=getch();
               if(c==75){// flecha izquierda
                i--;if(i<0) i++;
               }
               else if(c==77) // flecha a la derecha
               {
                i++;if(i>=78) i--;
                if(cad[i-1]=='\0') i--;
               }
               else if(c==71){//inicio
                i=0;
               }
               else if(c==79){//f¡n
                for(i=0;cad[i]!='\0';i++);
               }
               else if(c==83){//Supr
                elimina_caracter(cad,i);
               }
              }
       else{
        agrega_caracter(cad,c,i);
        i++;
       }
      }
   strcpy(nombre,cad);

   return 1;
}

int nuevo_carga_configuracion_de_sistema()
{
   int i,x,y;
   int cont;
   int c_s;
   int h;
   int color_seleccion=1,color_fondo=0,color_resaltar=15;
   struct TECLADO tec;
   int x0,y0,x1,y1,x2,y2,x3,y3,x4,y4,x5,y5,x6,y6;

   textbackground(color_fondo);
   clrscr();

   textcolor(15);
   gotoxy(1,1); cprintf("   CARGA CONFIGURACIàN DE SISTEMA:");
   gotoxy(1,2); cprintf("   ------------------------------");

   h=5;
   gotoxy(1,h-1);
   cprintf("ÉÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍLISTA DE SISTEMASÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ»");
   gotoxy(1,h);
   cprintf("º                                                                              º");
   gotoxy(1,h+1);
   cprintf("ÈÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍÍ¼");

   textcolor(color_resaltar);
   gotoxy(1,h+4); cprintf("--------------------------------------------------------------------------------");
   //imprime configuraci¢n
   textcolor(color_resaltar);
   gotoxy(1,h+5); cprintf("CONFIGURACIàN DE SISTEMA:");

   gotoxy(3,h);
   cprintf("Sistema:");
   x0=wherex();y0=wherey();

   textcolor(7);
   gotoxy(2,h+6);  cprintf("CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP..... ");
   x1=wherex();y1=wherey();
   gotoxy(2,h+7);  cprintf("CANTIDAD_DE_BITS_MAP.......................... ");
   x2=wherex();y2=wherey();
   gotoxy(2,h+8);  cprintf("NOMBRE_DE_SISTEMA_MAP.... ");
   x3=wherex();y3=wherey();
   gotoxy(2,h+10); cprintf("CANTIDAD_DE_SALTOS_MAP........................ ");
   x4=wherex();y4=wherey();
   gotoxy(2,h+11); cprintf("CANTIDAD_DE_SALTOS_ADICIONAL_MAP.............. ");
   x5=wherex();y5=wherey();
   gotoxy(3,h+12); cprintf("SALTO");
   textcolor(15);
   cprintf("*");
   textcolor(7);
   cprintf("_MAP....... ");
   x6=wherex();y6=wherey();
   
   cont=0;
   do{
      textcolor(11);
      gotoxy(x0,y0);cprintf("%3d",cont+1);
      textcolor(color_resaltar);cprintf(">");
      textcolor(11);
      cprintf(" %s",sistema_map2[cont].nombre);
      rellena_con_caracter(' ',79);
      textcolor(15);
      gotoxy(x1,y1); cprintf("%1d",sistema_map2[cont].c_p_i);
      gotoxy(x2,y2); cprintf("%2d",sistema_map2[cont].c_b);
      gotoxy(x3,y3); cprintf("%s",sistema_map2[cont].nombre);
      rellena_con_caracter(' ',80);                       
      gotoxy(x4,y4); cprintf("%2d",sistema_map2[cont].c_s);
      gotoxy(x5,y5); cprintf("%2d",sistema_map2[cont].c_s_a);
      c_s=sistema_map2[cont].c_s+sistema_map2[cont].c_s_a;
      gotoxy(x6,y6);
      if(c_s>=1) cprintf("%3d,",sistema_map2[cont].t_s[0]);
      if(c_s>=2) cprintf("%3d,",sistema_map2[cont].t_s[1]);
      if(c_s>=3) cprintf("%3d,",sistema_map2[cont].t_s[2]);
      if(c_s>=4) cprintf("%3d,",sistema_map2[cont].t_s[3]);
      if(c_s>=5) cprintf("%3d,",sistema_map2[cont].t_s[4]);
      if(c_s>=6) cprintf("%3d,",sistema_map2[cont].t_s[5]);
      if(c_s>=7) cprintf("%3d,",sistema_map2[cont].t_s[6]);
      if(c_s>=8) cprintf("%3d,",sistema_map2[cont].t_s[7]);
      if(c_s>=9) cprintf("%3d,",sistema_map2[cont].t_s[8]);
      if(c_s>=10) cprintf("%3d,",sistema_map2[cont].t_s[9]);
      if(c_s>=11) cprintf("%3d,",sistema_map2[cont].t_s[10]);
      if(c_s>=12) cprintf("%3d,",sistema_map2[cont].t_s[11]);
      if(c_s>=13) cprintf("%3d,",sistema_map2[cont].t_s[12]);
      if(c_s>=14) cprintf("%3d,",sistema_map2[cont].t_s[13]);
      if(c_s>=15) cprintf("%3d,",sistema_map2[cont].t_s[14]);
      if(c_s>=16) cprintf("%3d",sistema_map2[cont].t_s[15]);

      rellena_con_caracter(' ',80);
      rellena_con_caracter(' ',80);

      lee_teclado(&tec);
      if(tec.arriba){
       cont--;
       if(cont<0) cont=0;
      }
      else if(tec.abajo){
       cont++;
       if(cont>=CANTIDAD_DE_SISTEMAS_MAP2)
        cont=CANTIDAD_DE_SISTEMAS_MAP2-1;
        if(cont<0) cont=0;
      }
      
     }while((tec.tecla!=27)&&(tec.tecla!=13));

   if((cont>=0)&&(cont<CANTIDAD_DE_SISTEMAS_MAP2))
   if(tec.entrar) carga_configuracion_de_sistema(cont);

   return 0;
}

int ingresa_nombre_de_archivo(char *principal)
{
   textbackground(0);
   clrscr();

   gotoxy(1,1); textcolor(15);
   cprintf("   INGRESE EL NOMBRE DEL ARCHIVO NUEVO:");
   gotoxy(1,2);
   cprintf("   -----------------------------------");
   gotoxy(1,4); textcolor(7);
   cprintf("Nombre de Archivo: ");
   ingresa_nombre(principal);

   return 0;
}

/*
#define CEC_CONFIGURACION  5+16//Cantidad de elementos del cuadro de configuraci¢n
*/

int nuevo_edita_configuracion_de_sistema()
{
   int i,base=10;
   int h=-2;
   int color_texto=15,color_fondo=0;
   struct CUADRO_DE_NUMEROS c_n[CEC_CONFIGURACION];
   enum {INSERTA,IZQUIERDA,DERECHA,CENTRO};
   struct TECLADO tec;
   int i_cuadro,i_texto;
   int val_aux;

   textbackground(color_fondo);
   clrscr();
   
   gotoxy(1,1); textcolor(15);
   cprintf("   CAMBIA LA CONFIGURACIàN DEL SISTEMA: (DECIMAL)");
   gotoxy(1,2);
   cprintf("   -----------------------------------");

   textcolor(7);
   gotoxy(2,h+6); cprintf("CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP..... ");
   c_n_crea_numero(&(c_n[0]),&CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP,5,6,base);
   c_n[0].insertar=INSERTA;
   gotoxy(2,h+7); cprintf("CANTIDAD_DE_BITS_MAP.......................... ");
   c_n_crea_numero(&(c_n[1]),&CANTIDAD_DE_BITS_MAP,1,32,base);
   gotoxy(2,h+8); cprintf("NOMBRE_DE_SISTEMA_MAP.... ");
   c_n_crea_texto(&(c_n[2]),NOMBRE_DE_SISTEMA_MAP);
   //borra
   c_n_inicia_t_car(c_n[2].t_car,0);
   //caracteres permitidos
   c_n_agrega_letra(c_n[2].t_car);
   c_n_agrega_decimal(c_n[2].t_car);
   c_n_agrega_caracter(c_n[2].t_car,'_');

   gotoxy(2,h+10); cprintf("CANTIDAD_DE_SALTOS_MAP........................ ");
   c_n_crea_numero(&(c_n[3]),&CANTIDAD_DE_SALTOS_MAP,1,16,base);
   gotoxy(2,h+11); cprintf("CANTIDAD_DE_SALTOS_ADICIONAL_MAP.............. ");
   c_n_crea_numero(&(c_n[4]),&CANTIDAD_DE_SALTOS_ADICIONAL_MAP,1,16,base);
   gotoxy(2,h+12); cprintf("SALTO");
   textcolor(15);
   cprintf("*");
   textcolor(7);
   cprintf("_MAP... ");
   c_n_crea_numero(&(c_n[5]),&SALTO1_MAP,1,256*256,base);
   cprintf("%5d,",SALTO1_MAP);
   c_n_crea_numero(&(c_n[6]),&SALTO2_MAP,1,256*256,base);
   cprintf("%5d,",SALTO2_MAP);
   c_n_crea_numero(&(c_n[7]),&SALTO3_MAP,1,256*256,base);
   cprintf("%5d,",SALTO3_MAP);
   c_n_crea_numero(&(c_n[8]),&SALTO4_MAP,1,256*256,base);
   cprintf("%5d,",SALTO4_MAP);
   c_n_crea_numero(&(c_n[9]),&SALTO5_MAP,1,256*256,base);
   cprintf("%5d,",SALTO5_MAP);
   c_n_crea_numero(&(c_n[10]),&SALTO6_MAP,1,256*256,base);
   cprintf("%5d,",SALTO6_MAP);
   c_n_crea_numero(&(c_n[11]),&SALTO7_MAP,1,256*256,base);
   cprintf("%5d,",SALTO7_MAP);
   c_n_crea_numero(&(c_n[12]),&SALTO8_MAP,1,256*256,base);
   cprintf("%5d,",SALTO8_MAP);
   c_n_crea_numero(&(c_n[13]),&SALTO9_MAP,1,256*256,base);
   cprintf("%5d,",SALTO9_MAP);
   c_n_crea_numero(&(c_n[14]),&SALTO10_MAP,1,256*256,base);
   cprintf("%5d,",SALTO10_MAP);
   c_n_crea_numero(&(c_n[15]),&SALTO11_MAP,1,256*256,base);
   cprintf("%5d,",SALTO11_MAP);
   c_n_crea_numero(&(c_n[16]),&SALTO12_MAP,1,256*256,base);
   cprintf("%5d,",SALTO12_MAP);
   c_n_crea_numero(&(c_n[17]),&SALTO13_MAP,1,256*256,base);
   cprintf("%5d,",SALTO13_MAP);
   c_n_crea_numero(&(c_n[18]),&SALTO14_MAP,1,256*256,base);
   cprintf("%5d,",SALTO14_MAP);
   c_n_crea_numero(&(c_n[19]),&SALTO15_MAP,1,256*256,base);
   cprintf("%5d,",SALTO15_MAP);
   c_n_crea_numero(&(c_n[20]),&SALTO16_MAP,1,256*256,base);
   cprintf("%5d",SALTO16_MAP);

   for(i=4;i<CEC_CONFIGURACION;i++){
    c_n[i].tam_cad=5;
   }
   for(i=0;i<CEC_CONFIGURACION;i++){
    c_n[i].justificar=IZQUIERDA;
   }

   c_n_cambia_color(c_n,CEC_CONFIGURACION,11,0);
   c_n_relacion_tabular(c_n,CEC_CONFIGURACION);
   c_n_relacion_columna(c_n,0,5);
   c_n_relacion_fila(c_n,5,CEC_CONFIGURACION-1);
   c_n_relacion_multiple_abajo(c_n,5,CEC_CONFIGURACION-1,4);
   c_n_actualiza_pantalla(c_n,CEC_CONFIGURACION);

   val_aux=c_n[0].val;
   if(c_n[0].val==5){
    c_n_cambia_color(c_n,CEC_CONFIGURACION,7,0);
    c_n_cambia_color(c_n,3,11,0);
    c_n[2].abajo=-1;
    strcpy(c_n[3].texto,"1");
    strcpy(c_n[4].texto,"0");
    strcpy(c_n[5].texto,"1");
    c_n_actualiza_pantalla(c_n,CEC_CONFIGURACION);
   }
   i_cuadro=i_texto=0;
   do{
      c_n_imprime(&(c_n[i_cuadro]));
      c_n_posiciona_cursor(&(c_n[i_cuadro]),i_texto);
      lee_teclado(&tec);
      c_n_procesa(c_n,&tec,&i_cuadro,&i_texto);
      if(c_n[0].val!=val_aux){//detecta un cambio
       if(c_n[0].val==5){
        c_n_cambia_color(c_n,CEC_CONFIGURACION,7,0);
        c_n_cambia_color(c_n,3,11,0);
        c_n[2].abajo=-1;
        strcpy(c_n[3].texto,"1");
        strcpy(c_n[4].texto,"0");
        strcpy(c_n[5].texto,"1");
        c_n_actualiza_pantalla(c_n,CEC_CONFIGURACION);
       }
       else if(c_n[0].val==6){
        c_n_cambia_color(c_n,CEC_CONFIGURACION,11,0);
        c_n_relacion_tabular(c_n,CEC_CONFIGURACION);
        c_n_relacion_columna(c_n,0,5);
        itoa(c_n[3].val,c_n[3].texto,10);
        itoa(c_n[4].val,c_n[4].texto,10);
        itoa(c_n[5].val,c_n[5].texto,10);
        c_n_actualiza_pantalla(c_n,CEC_CONFIGURACION);
       }
       val_aux=c_n[0].val;
      }
     }while((tec.tecla!=27)&&(tec.tecla!=13));

   if(tec.tecla!=27){
    if(c_n[0].val==5){
     c_n[3].val=1;
     c_n[4].val=0;
     c_n[5].val=1;
    }
    c_n_actualiza_valores(c_n,CEC_CONFIGURACION);
   }

/*
   if(c_n_dialogo(c_n)){
    c_n_actualiza_valores(c_n,CEC_CONFIGURACION);
   }
*/

   return 0;
}

int imprime_opciones_de_crea_archivo_nuevo(char *principal, int c_c, int opcion)
{
   int i,x,y;
   int h;
   int color_seleccion=1,color_fondo=0,color_resaltar=15;
   
   textcolor(15);
   gotoxy(32,1); cprintf("ARCHIVO NUEVO:");

   textcolor(11);
   if(opcion==0) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,3); cprintf("INGRESAR NOMBRE DE ARCHIVO ");
   rellena_con_caracter(' ',80);
   if(opcion==1) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,4); cprintf("SELECCIONAR SISTEMA ");
   rellena_con_caracter(' ',80);
   if(opcion==2) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,5); cprintf("EDITAR SISTEMA ");
   rellena_con_caracter(' ',80);
   if(opcion==3) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,6); cprintf("INGRESAR CANTIDAD DE CELDAS ");
   rellena_con_caracter(' ',80);
   if(opcion==4) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,7); cprintf("INGRESAR LÖNEAS ");
   rellena_con_caracter(' ',80);
   if(opcion==5) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,8); cprintf("ACEPTAR");
   rellena_con_caracter(' ',80);
   
   textbackground(color_fondo);

   h=8;
   textcolor(color_resaltar);
   gotoxy(1,h+2); cprintf("--------------------------------------------------------------------------------");
   //imprime nombre de archivo
   textcolor(color_resaltar);
   gotoxy(1,h+3); cprintf("NOMBRE DE ARCHIVO:");
   textcolor(7);
   gotoxy(2,h+4); cprintf("%s",principal);

   //imprime configuraci¢n
   textcolor(color_resaltar);
   gotoxy(1,h+5); cprintf("CONFIGURACIàN DE SISTEMA:");

   textcolor(7);
   gotoxy(2,h+6); cprintf("CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP..... %d",
                         CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP);
   gotoxy(2,h+7); cprintf("CANTIDAD_DE_BITS_MAP.......................... %d",
                         CANTIDAD_DE_BITS_MAP);
   gotoxy(2,h+8); cprintf("NOMBRE_DE_SISTEMA_MAP.... %s",
                         NOMBRE_DE_SISTEMA_MAP);
   gotoxy(2,h+10); cprintf("CANTIDAD_DE_SALTOS_MAP....................... %d",
                          CANTIDAD_DE_SALTOS_MAP);
   gotoxy(2,h+11); cprintf("CANTIDAD_DE_SALTOS_ADICIONAL_MAP............. %d",
                          CANTIDAD_DE_SALTOS_ADICIONAL_MAP);
   gotoxy(3,h+12); cprintf("SALTO");
   textcolor(15);
   cprintf("*");
   textcolor(7);
   cprintf("_MAP..... ");
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=1)
    cprintf("%d,",SALTO1_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=2)
    cprintf("%d,",SALTO2_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=3)
    cprintf("%d,",SALTO3_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=4)
    cprintf("%d,",SALTO4_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=5)
    cprintf("%d,",SALTO5_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=6)
    cprintf("%d,",SALTO6_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=7)
    cprintf("%d,",SALTO7_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=8)
    cprintf("%d,",SALTO8_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=9)
    cprintf("%d,",SALTO9_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=10)
    cprintf("%d,",SALTO10_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=11)
    cprintf("%d,",SALTO11_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=12)
    cprintf("%d,",SALTO12_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=13)
    cprintf("%d,",SALTO13_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=14)
    cprintf("%d,",SALTO14_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=15)
    cprintf("%d,",SALTO15_MAP);
   if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>=16)
    cprintf("%d",SALTO16_MAP);

   x=wherex(); y=wherey();
   if(x!=1) gotoxy(x-1,y);
   cprintf(" ");

   textcolor(color_resaltar);
   gotoxy(1,y+2); cprintf("CONFIGURACIàN DE PROGRAMA:");
   textcolor(7);
   gotoxy(2,y+3); cprintf("Cantidad de celdas: %d",c_c);

   return 0;
}

int nuevo_edita_cantidad_de_celdas(int *cantidad_de_celdas)
{
   int i,base=10;
   int color_texto=15,color_fondo=0;
   struct CUADRO_DE_NUMEROS c_n[1];
   enum {INSERTA,IZQUIERDA,DERECHA,CENTRO};

   textbackground(color_fondo);
   clrscr();
   
   gotoxy(1,1); textcolor(15);
   cprintf("   INGRESE CANTIDAD DE CELDAS: (DECIMAL)");
   gotoxy(1,2);
   cprintf("   --------------------------");

   textcolor(7);
   gotoxy(1,4); cprintf("Cantidad de celdas: ");
   c_n_crea_numero(&(c_n[0]),cantidad_de_celdas,1,256*256,base);
   c_n[0].tam_cad=8;

   for(i=0;i<1;i++){
    c_n[i].justificar=IZQUIERDA;
   }
   c_n_cambia_color(c_n,1,11,0);
   c_n_actualiza_pantalla(c_n,1);
   
   if(c_n_dialogo(c_n)){
    c_n_actualiza_valores(c_n,1);
   }
   
   return 0;
}

/*
#define CANTIDAD_DE_LINEAS 20
*/

int nuevo_ingresa_lineas(char cuadro_de_texto[CANTIDAD_DE_LINEAS][81],
                         int n_lineas)
{
   int i;
   int color_texto=15,color_fondo=0;
   struct CUADRO_DE_NUMEROS c_n[CANTIDAD_DE_LINEAS];
   enum {INSERTA,IZQUIERDA,DERECHA,CENTRO};

   textbackground(color_fondo);
   clrscr();
   
   gotoxy(1,1); textcolor(15);
   cprintf("   INGRESE LÖNEAS:");
   gotoxy(1,2);
   cprintf("   --------------");

   textcolor(7);
   for(i=0;i<n_lineas;i++){
    gotoxy(1,i+4);
    c_n_crea_texto(&(c_n[i]),cuadro_de_texto[i]);
    //quita caracteres no imprimibles
    c_n_quita_no_imprimibles(c_n[i].t_car);
    //    c_n[i].justificar=IZQUIERDA;
    //    c_n[i].insertar=IZQUIERDA;
   }
   c_n_cambia_color(c_n,n_lineas,11,0);
   c_n_relacion_columna(c_n,0,n_lineas-1);
   c_n_actualiza_pantalla(c_n,n_lineas);

   if(c_n_dialogo(c_n)){
    c_n_actualiza_valores(c_n,n_lineas);
   }

   return 0;
}

int crea_nuevo_busca_errores_de_macro_instrucciones(
                          char cuadro_de_texto[CANTIDAD_DE_LINEAS][81])
{// 0: sin errores -
 // 1: no se encuentra el archivo %s a incluir -
 // 2: no se encuentra la macro %s -
 // 3: no se encuentra el f¡n de la macro -
 // 4: macro ya definida -
 // 5: macro dentro de la misma macro %s (instrucci¢nes infinitas)
 // 6: otro caso de instrucciones infinitas %s,..
 // 7: error desconocido
   int error=0;
   int i;
   char linea[1024];
   struct INCLUIR_MAP incluir;
   struct BUSCA_ERRORES__NOMBRE_DE_MACRO
                              nom_mac[BUSCA_ERRORES__CANTIDAD_DE_MACROS];
   int exadecimal;
   int cont_lineas;

   //1
   exadecimal=0;
   incluir.nombre=NULL; incluir.directorio=NULL;
   incluir.inc=NULL; incluir.arch=NULL;
   cont_lineas=0;
   while(cont_lineas<CANTIDAD_DE_LINEAS)
        {
         strcpy(linea,cuadro_de_texto[cont_lineas]);
         
         busca_incluir(linea,&incluir);
         busca_exadecimal(linea,&exadecimal);
         //busca tipo de sistema: 5 ¢ 6 par metros
         busca_cantidad_de_parametros_de_instrucciones(linea,exadecimal);
         cont_lineas++;
        }

   //2
   for(i=0;i<BUSCA_ERRORES__CANTIDAD_DE_MACROS;i++){
    nom_mac[i].nombre=NULL; nom_mac[i].p=NULL;
   }
   
   i=busca_errores__busca_macros(&incluir,nom_mac,0);

   cierra_archivos_incluir(&incluir);
   
   busca_errores__bucle_infinito(i,nom_mac);

   for(i=0;i<BUSCA_ERRORES__CANTIDAD_DE_MACROS;i++)
       busca_errores__libera_BUSCA_ERRORES__NOMBRE_DE_MACRO(&(nom_mac[i]));
   if(error){
    fprintf(stderr,"\nERROR:%d",error);
    exit(1);
   }
   
   return 0;
}

int copia_cuadro_de_instrucciones(struct MODIFICA_ARCHIVO *m_a, char *linea,
                                  int exadecimal)
{
   sprintf(linea,"# Sistema de codificacion numerica");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   if(exadecimal) sprintf(linea,"EXADECIMAL");
   else           sprintf(linea,"DECIMAL #\" POSIBLE ERROR DE CODIFICACION NUMERICA\"");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   m_a=agrega_linea_modifica_archivo(m_a,"",0);
   sprintf(linea,"################################################################");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   sprintf(linea,"# COMIENZO DE INSTRUCCIONES                                    #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   sprintf(linea,"#                                                              #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   sprintf(linea,"#  (Codigo                              (Dato     (Direccion   #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   sprintf(linea,"#  de Op.) (Salto)  (Dato)  (Mascara)   Patron)   Patron)      #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
//   sprintf(linea,"################################################################");
//   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
          
   return 0;
}

int copia_cuadro_de_instrucciones_sis1(struct MODIFICA_ARCHIVO *m_a, char *linea,
                                       int exadecimal)
{
   sprintf(linea,"# Sistema de codificacion numerica");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   if(exadecimal) sprintf(linea,"EXADECIMAL");
   else           sprintf(linea,"DECIMAL #\" POSIBLE ERROR DE CODIFICACION NUMERICA\"");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   m_a=agrega_linea_modifica_archivo(m_a,"",0);
   sprintf(linea,"################################################################");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   sprintf(linea,"# COMIENZO DE INSTRUCCIONES                                    #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   sprintf(linea,"#                                                              #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   sprintf(linea,"#  (Codigo                             (Dato      (Direccion   #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   sprintf(linea,"#  de Op.)       (Dato)   (Mascara)     Patron)    Patron)     #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
//   sprintf(linea,"################################################################");
//   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
          
   return 0;
}

CELDA *crea_archivo_nuevo_2(const char *dir, int *cantidad_de_celdas,
                            char cuadro_de_texto[CANTIDAD_DE_LINEAS][81],
                            struct FORMATO_DE_DATOS *fd_aux,
                            CELDA *celdas, int *entrada_de_datos, int *cont,
                            int *exadecimal)
{
   char linea[1024];
   char cad[256]="",cad1[256];
   int i,j;
   int /*cont,*/cont_lineas;
//   int exadecimal;
   int activa_celdas,activa_cantidad_de_celdas;
   struct INCLUIR_MAP incluir;
   int es_instruccion;
   struct MODIFICA_ARCHIVO *m_a;
   INSTRUCCION_MAP instr_aux={
                              0,0,0,0,0,0,//instrucci¢n
                              NULL,
                              0,
                              NULL
                             },instr_aux2;
   int copia_cuadro_de_instrucciones1=1;

   m_a=&mod_arch;

   sprintf(linea,"# ARCHIVO NUEVO");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   m_a=agrega_linea_modifica_archivo(m_a,"",0);
   m_a=agrega_linea_modifica_archivo(m_a,"",0);

   *exadecimal = 0;// predeterminado como decimal
   sprintf(linea,"# Sistema de codificacion numerica");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   if(*exadecimal) sprintf(linea,"EXADECIMAL");
   else           sprintf(linea,"DECIMAL");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   m_a=agrega_linea_modifica_archivo(m_a,"",0);
   sprintf(linea,"################################################################");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);                     
   sprintf(linea,"#                                                              #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);                     
   sprintf(linea,"#             DECLARA LA CONFIGURACION DEL SISTEMA             #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);                     
   sprintf(linea,"#                                                              #");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   sprintf(linea,"################################################################");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   m_a=agrega_linea_modifica_archivo(m_a,
                 "#                                                              #",0);
   sprintf(linea,"  NOMBRE_DE_SISTEMA_MAP   %s",
                        NOMBRE_DE_SISTEMA_MAP);
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);                     
   m_a=agrega_linea_modifica_archivo(m_a,
                 "#                                                              #",0);
   sprintf(linea,"  CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP     %1d              #",
                 CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP);
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);              
   sprintf(linea,"  CANTIDAD_DE_BITS_MAP                         %2d              #",
                 CANTIDAD_DE_BITS_MAP);
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);              
   sprintf(linea,"  CANTIDAD_DE_SALTOS_MAP                       %2d              #",
                 CANTIDAD_DE_SALTOS_MAP);
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);              
   sprintf(linea,"  CANTIDAD_DE_SALTOS_ADICIONAL_MAP             %2d              #",
                 CANTIDAD_DE_SALTOS_ADICIONAL_MAP);
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);              
   sprintf(linea,"   SALTO1_MAP                             %5d                #",SALTO1_MAP);
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   i=2;
   do{
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO2_MAP                             %5d                #",SALTO2_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO3_MAP                             %5d                #",SALTO3_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO4_MAP                             %5d                #",SALTO4_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO5_MAP                             %5d                #",SALTO5_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO6_MAP                             %5d                #",SALTO6_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO7_MAP                             %5d                #",SALTO7_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO8_MAP                             %5d                #",SALTO8_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO9_MAP                             %5d                #",SALTO9_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO10_MAP                            %5d                #",SALTO10_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO11_MAP                            %5d                #",SALTO11_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO12_MAP                            %5d                #",SALTO12_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO13_MAP                            %5d                #",SALTO13_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO14_MAP                            %5d                #",SALTO14_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO15_MAP                            %5d                #",SALTO15_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
      sprintf(linea,"   SALTO16_MAP                            %5d                #",SALTO16_MAP);
      m_a=agrega_linea_modifica_archivo(m_a,linea,0);
      if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)<i) break; i++;
     }while(0);//sale siempre

   m_a=agrega_linea_modifica_archivo(m_a,
                    "#                                                              #",0);
   sprintf(linea,"################################################################");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   m_a=agrega_linea_modifica_archivo(m_a,"",0);
   sprintf(linea,"# Declara la cantidad de celdas del programa");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   sprintf(linea,"CANTIDAD_DE_CELDAS  %2d",*cantidad_de_celdas);
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);              
   m_a=agrega_linea_modifica_archivo(m_a,"",0);
/*
   sprintf(linea,"# Sistema de codificacion numerica");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   if(*exadecimal) sprintf(linea,"EXADECIMAL");
   else           sprintf(linea,"DECIMAL");
   m_a=agrega_linea_modifica_archivo(m_a,linea,0);
   m_a=agrega_linea_modifica_archivo(m_a,"",0);
*/
   ////////////////CARGA LINEAS///////////////////////
   instr_aux2=instr_aux;
   for(i=0;i<MAXIMA_CANTIDAD_DE_MACRO_INSTRUCCION_LISTA_MAP;i++){
    nombres_lista_macro_instr[i]=NULL;
    lista_macro_instr[i]=instr_aux2;
   }
   tolera_error_lista_macro_instr=0;//no tolera errores
   crea_nuevo_busca_errores_de_macro_instrucciones(cuadro_de_texto);

   for(i=0;i<(MAXIMA_CANTIDAD_DE_INSTRUCCIONES+AD_MAP);i++){
    instr[i].nombre=NULL;
    instr[i].i=NULL;
   }
//   cont = 0;//contador de instrucciones
   activa_celdas = activa_cantidad_de_celdas = 0;
   //formato de datos
   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd_aux[i].tipo_de_formato=0;
    fd_aux[i].tipo=1;
    fd_aux[i].salto=CANTIDAD_DE_BITS_MAP;
    fd_aux[i].inicial=i;
    fd_aux[i].tam=8;
    fd_aux[i].coma=0;
    fd_aux[i].error=0;
    fd_aux[i].dato=0;

    entrada_de_datos[i]=0;//se inicia como no ingresado
   }

   //inicia pila de archivos
   incluir.nombre=NULL; incluir.directorio=NULL;
   incluir.inc=NULL; incluir.arch=NULL;
//   getcwd(dir,256);
   cont_lineas=0;
   while(cont_lineas<CANTIDAD_DE_LINEAS)
        {
         strcpy(linea,cuadro_de_texto[cont_lineas]);

         //si no hay m s texto, sale
         for(i=cont_lineas;i<CANTIDAD_DE_LINEAS;i++){
          if(cuadro_de_texto[i][0]!='\0') break;
         }
         if(i>=CANTIDAD_DE_LINEAS) break;
         
         es_instruccion=0;
         if(busca_incluir(linea,&incluir)) chdir(dir);
         busca_exadecimal(linea,exadecimal);
         if(busca_instruccion(linea,&(instr[*cont]),*exadecimal) ){
          (*cont)++;
          if((*cont)>=MAXIMA_CANTIDAD_DE_INSTRUCCIONES){
           fprintf(stderr,"\nDesborde de instrucciones: %d",
                          MAXIMA_CANTIDAD_DE_INSTRUCCIONES);
           exit(1);
          }
          es_instruccion=1;
         }
         if(busca_macro_instruccion(linea,&(instr[*cont]),&incluir)){
          chdir(dir);
          (*cont)++;
          if((*cont)>=MAXIMA_CANTIDAD_DE_INSTRUCCIONES){
           fprintf(stderr,"\nDesborde de instrucciones: %d",
                          MAXIMA_CANTIDAD_DE_INSTRUCCIONES);
           exit(1);
          }
          es_instruccion=2;
         }
         if(copia_cuadro_de_instrucciones1&&es_instruccion){
          if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6)
           copia_cuadro_de_instrucciones(m_a,linea,*exadecimal);
          else
           copia_cuadro_de_instrucciones_sis1(m_a,linea,*exadecimal);
          copia_cuadro_de_instrucciones1=0;
         }
         m_a=agrega_linea_modifica_archivo(m_a,linea,es_instruccion);
         
         for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
          sprintf(cad1,"%d",i+1);
          //cambia el formato de los datos
          strcpy(cad,"FORMATO_DATO"); strcat(cad,cad1);
          busca_formato_de_dato(linea,cad,&fd_aux[i],*exadecimal);

          //cambia el formato de los datos
          strcpy(cad,"FORMATO_B_DATO"); strcat(cad,cad1);
          busca_formato_b_de_dato(linea,cad,&fd_aux[i],*exadecimal);

          //ingreso de datos distribu¡dos, n£meros reales
          strcpy(cad,"DATO"); strcat(cad,cad1);
          if(busca_dato(linea,cad,&fd_aux[i])) entrada_de_datos[i]=1;

         }

         //selecciona la cantidad de celdas
         celdas=busca_cantidad_de_celdas(linea,"CANTIDAD_DE_CELDAS",
                                         cantidad_de_celdas,
                                         &activa_cantidad_de_celdas,
                                         celdas,*exadecimal);
         //permite ingresar datos en las celdas
         busca_dato_de_celdas(linea,"CELDA",
                              *cantidad_de_celdas,
                              &activa_celdas,
                              celdas,*exadecimal);
         cont_lineas++;                     
        }
   tolera_error_lista_macro_instr=1;//tolera errores
   
   for(i=0,j=0;(i<MAXIMA_CANTIDAD_DE_MACRO_INSTRUCCION_LISTA_MAP)&&
                               (nombres_lista_macro_instr[i]!=NULL);i++){
    if(busca_instrucciones_de_la_macro(&instr_aux2,&incluir,
                                       nombres_lista_macro_instr[i])){
     lista_macro_instr[j]=instr_aux2;
     instr_aux2=instr_aux;
     j++;
    }
   }
   cierra_archivos_incluir(&incluir);

   if(copia_cuadro_de_instrucciones1){
     *exadecimal=1;//predeterminado como exadecimal
     if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6)
      copia_cuadro_de_instrucciones(m_a,linea,*exadecimal);
     else
      copia_cuadro_de_instrucciones_sis1(m_a,linea,*exadecimal);
     copia_cuadro_de_instrucciones1=0;
   }

   return celdas;
}

CELDA *crea_archivo_nuevo(const char *dir, char *principal,
                          struct FORMATO_DE_DATOS *fd_aux,
                          CELDA *celdas, int *entrada_de_datos,
                          int *cantidad_de_celdas, int *cont,
                          int *exadecimal)
{
   int i_sistema,i;
   struct TECLADO tec;
   int opcion,cantidad_de_opciones=6;
   int actualiza;
   int color_fondo=0;
   int n_lineas=CANTIDAD_DE_LINEAS;//n£mero de l¡neas
   char cuadro_de_texto[CANTIDAD_DE_LINEAS][81];

   for(i=0;i<n_lineas;i++) strcpy(cuadro_de_texto[i],"");

   strcpy(principal,"nuevo.txt");
   carga_configuracion_de_sistema(0);
   *cantidad_de_celdas=8;
//   const struct SISTEMA_MAP2 sistema_inicial_map2={6,1,1,8};
   opcion=0;actualiza=1;
   do{
      if(actualiza){
       textbackground(color_fondo);
       clrscr();
       actualiza=0;
      }
      imprime_opciones_de_crea_archivo_nuevo(principal,*cantidad_de_celdas,opcion);
      lee_teclado(&tec);
      if(tec.entrar){
       if(opcion==0) ingresa_nombre_de_archivo(principal);
       if(opcion==1) nuevo_carga_configuracion_de_sistema();
       if(opcion==2) nuevo_edita_configuracion_de_sistema();
       if(opcion==3) nuevo_edita_cantidad_de_celdas(cantidad_de_celdas);
       if(opcion==4) nuevo_ingresa_lineas(cuadro_de_texto,n_lineas);
       if(opcion==5) break;
       actualiza=1;
      }
      else if(tec.arriba){
       opcion--; if(opcion<0) opcion=cantidad_de_opciones-1;
      }
      else if(tec.abajo){
       opcion++; if(opcion>=cantidad_de_opciones) opcion=0;
      }
     }while(((tec.tecla!=27)&&(tec.tecla!=13))||(actualiza));

   if(tec.tecla==27) return NULL;
   
   celdas=crea_archivo_nuevo_2(dir,cantidad_de_celdas,cuadro_de_texto,
                               fd_aux,celdas,entrada_de_datos,cont,
                               exadecimal);

   return celdas;
}

/*
#define MAX_TAM__CAD_LINEA 1024//m ximo tama¤o de la l¡nea
*/

int busca_cadena(const char *linea, char *cad, int *t_car, int *ind)
{
   int j;

   for(j=0,cad[0]='\0';(linea[*ind]!='\0')&&((*ind)<(MAX_TAM__CAD_LINEA-1))&&
           (j<(MAX_TAM__CAD_LINEA-1));(*ind)++){
    if(t_car[linea[*ind]]){//caracter permitido
     cad[j]=linea[*ind];
     cad[j+1]='\0';
     j++;
    }
    else{//caracter no permitido
     break;
    }
   }
   
   return j;
}

int busca_errores__error(const char *linea)
{
   fprintf(stderr,"\nError de configuraci¢n de macro en l¡nea:\n %s",linea);
   exit(1);
     
   return 0;
}

int busca_errores__verifica_configuracion_de_sistema_nombre(
                                            const char *linea,
                                            const char *cad,
                                            const char *nom)
{
   int t_car[256];//tipos de caracteres permitidos
   int t_espacio[256],t_nombre[256],t_operador[256];
   int ind;
   char cad_aux[1024],cad_aux2[1024];

   //carga espacio
   c_n_inicia_t_car(t_espacio,0);
   c_n_agrega_caracter(t_espacio,' ');
   //carga alfanum‚rico y '_'
   c_n_inicia_t_car(t_nombre,0);
   c_n_agrega_letra(t_nombre);
   c_n_agrega_decimal(t_nombre);
   c_n_agrega_caracter(t_nombre,'_');

   //inicio
   ind=0;
   
   busca_cadena(linea,cad_aux,t_espacio,&ind);
   busca_cadena(linea,cad_aux,t_nombre,&ind);
   strupr(cad_aux);//cambia a may£scualas
   if(strcmp(cad_aux,"VERIFICA_CONFIGURACION")==0){
    //se encontr¢ la verificaci¢n de la configuraci¢n del nombre
    if(!busca_cadena(linea,cad_aux,t_espacio,&ind))//espacio obligatorio
     busca_errores__error(linea);
    busca_cadena(linea,cad_aux,t_nombre,&ind);
    strupr(cad_aux);//cambia a may£scualas
    if(strcmp(cad_aux,cad)==0){
     //se encontr¢ la configuraci¢n del nombre
     if(!busca_cadena(linea,cad_aux,t_espacio,&ind))//espacio obligatorio
      busca_errores__error(linea);
     busca_cadena(linea,cad_aux,t_nombre,&ind);
     strupr(cad_aux);//cambia a may£scualas
     strcpy(cad_aux2,nom);
     strupr(cad_aux2);//cambia a may£scualas
     if(strcmp(cad_aux,cad_aux2)){
      //no es igual
      fprintf(stderr,"\nError de configuraci¢n de _nombre_, en l¡nea:\n %s",
                     linea);
      exit(1);
     }
    }
   }

   return 0;
}


int busca_errores__verifica_configuracion_de_sistema(const char *linea,
                                                     const char *cad,
                                                     int num, int e)
{
   int i;
   int t_car[256];//tipos de caracteres permitidos
   int t_espacio[256],t_nombre[256],t_operador[256];/*,
       t_decimal[256],t_exadecimal[256];*/
   int ind,error;
   char cad_aux[1024];
   int cantidad_de_operadores;
   char op[6][3]={
                   "<", //0, menor
                   ">", //1, mayor
                   "<=",//2, menor o igual
                   ">=",//3, mayor o igual
                   "==",//4, igual
                   "!=" //5, distinto
                  };
   int num_comp;//n£mero de comparaci¢n

   cantidad_de_operadores=6;
   //carga espacio
   c_n_inicia_t_car(t_espacio,0);
   c_n_agrega_caracter(t_espacio,' ');
   //carga alfanum‚rico y '_'
   c_n_inicia_t_car(t_nombre,0);
   c_n_agrega_letra(t_nombre);
   c_n_agrega_decimal(t_nombre);
   c_n_agrega_caracter(t_nombre,'_');
   //carga s¡mbolos de operaci¢n
   c_n_inicia_t_car(t_operador,0);
   c_n_agrega_caracter(t_operador,'<');
   c_n_agrega_caracter(t_operador,'>');
   c_n_agrega_caracter(t_operador,'=');
   c_n_agrega_caracter(t_operador,'!');

   //inicio
   ind=0;
   
   busca_cadena(linea,cad_aux,t_espacio,&ind);
   busca_cadena(linea,cad_aux,t_nombre,&ind);
   strupr(cad_aux);//cambia a may£scualas
   if(strcmp(cad_aux,"VERIFICA_CONFIGURACION")==0){
    //se encontr¢ la verificaci¢n de la configuraci¢n del nombre
    if(!busca_cadena(linea,cad_aux,t_espacio,&ind))//espacio obligatorio
     busca_errores__error(linea);
    busca_cadena(linea,cad_aux,t_nombre,&ind);
    strupr(cad_aux);//cambia a may£scualas
    if(strcmp(cad_aux,cad)==0){
     //se encontr¢ la configuraci¢n
     busca_cadena(linea,cad_aux,t_espacio,&ind);//espacio no obligatorio
     if(!busca_cadena(linea,cad_aux,t_operador,&ind))//operador obligatorio
      busca_errores__error(linea);
     for(i=0;(i<cantidad_de_operadores)&&(strcmp(op[i],cad_aux));i++);
     if(i>=cantidad_de_operadores) busca_errores__error(linea);//se encontr¢ un error
     busca_cadena(linea,cad_aux,t_espacio,&ind);//espacio no obligatorio

     //busca n£mero
     c_n_inicia_t_car(t_car,0);
     if(e) c_n_agrega_exadecimal(t_car);
     else  c_n_agrega_decimal(t_car);
     if(!busca_cadena(linea,cad_aux,t_car,&ind))//n£mero obligatorio
      busca_errores__error(linea);
     num_comp=atoi(cad_aux);
     error=1;
     if(i==0){//menor
      if(num<num_comp) error=0;
     }
     else if(i==1){//mayor
      if(num>num_comp) error=0;
     }
     else if(i==2){//menor o igual
      if(num<=num_comp) error=0;
     }
     else if(i==3){//mayor o igual
      if(num>=num_comp) error=0;
     }
     else if(i==4){//igual
      if(num==num_comp) error=0;
     }
     else if(i==5){//distinto
      if(num!=num_comp) error=0;
     }
     if(error){//error
      fprintf(stderr,"\nError de configuraci¢n de %s, en l¡nea:\n %s",
                     cad,linea);
      exit(1);
     }
     
     busca_cadena(linea,cad_aux,t_espacio,&ind);//espacio no obligatorio
     //f¡n de cadena, obligatorio
     if((linea[ind]!='\0')&&(linea[ind]!='#')) busca_errores__error(linea);//se encontr¢ un error

    }
   }

   return 0;
}

int busca_errores__verifica_configuracion(const char *linea, int e)
{

   busca_errores__verifica_configuracion_de_sistema_nombre(linea,
         "NOMBRE_DE_SISTEMA_MAP",NOMBRE_DE_SISTEMA_MAP);
   busca_errores__verifica_configuracion_de_sistema(linea,
         "CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP",CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,
         "CANTIDAD_DE_BITS_MAP",CANTIDAD_DE_BITS_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,
         "CANTIDAD_DE_SALTOS_MAP",CANTIDAD_DE_SALTOS_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,
         "CANTIDAD_DE_SALTOS_ADICIONAL_MAP",
         CANTIDAD_DE_SALTOS_ADICIONAL_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO1_MAP",SALTO1_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO2_MAP",SALTO2_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO3_MAP",SALTO3_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO4_MAP",SALTO4_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO5_MAP",SALTO5_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO6_MAP",SALTO6_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO7_MAP",SALTO7_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO8_MAP",SALTO8_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO9_MAP",SALTO9_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO10_MAP",SALTO10_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO11_MAP",SALTO11_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO12_MAP",SALTO12_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO13_MAP",SALTO13_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO14_MAP",SALTO14_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO15_MAP",SALTO15_MAP,e);
   busca_errores__verifica_configuracion_de_sistema(linea,"SALTO16_MAP",SALTO16_MAP,e);

   return 0;
}

/*
#include <unistd.h>
*/

int imprime_el_archivo_existe(char *nom)
{
   int i;
   char car;
   int opcion,cantidad_de_opciones=3;
   int actualiza;
   int color_fondo=0,color_seleccion=1;
   enum {ESCRIBE,NO_ESCRIBE,CAMBIA_NOMBRE};

   opcion=0;actualiza=1;
   do{
      if(actualiza){
       textbackground(color_fondo);
       clrscr();
       actualiza=0;
      }
      textcolor(15);
      textbackground(color_fondo);
      gotoxy(6,1); cprintf("El archivo existe, seleccione una opci¢n");
      textcolor(11);
      if(opcion==0) textbackground(color_seleccion);
      else          textbackground(color_fondo);
      gotoxy(1,4); cprintf("    Cambiar el nombre");rellena_con_caracter(' ',80);
      if(opcion==1) textbackground(color_seleccion);
      else          textbackground(color_fondo);
      gotoxy(1,6); cprintf("    Reemplazarlo");rellena_con_caracter(' ',80);
      if(opcion==2) textbackground(color_seleccion);
      else          textbackground(color_fondo);
      gotoxy(1,8); cprintf("    Cancelar");rellena_con_caracter(' ',80);
      car=getch();
      if(car==13){//entrar
//       if(opcion==0) el_archivo_existe_cambiar_nombre(nom);
       if(opcion==0) {ingresa_nombre_de_archivo(nom); return CAMBIA_NOMBRE;}
       if(opcion==1) return ESCRIBE;
       if(opcion==2) return NO_ESCRIBE;
       actualiza=1;
      }
      else if(car==0){
       car=getch();
       if(car==72){//arriba
        opcion--; if(opcion<0) opcion=cantidad_de_opciones-1;
       }
       else if(car==80){//abajo
        opcion++; if(opcion>=cantidad_de_opciones) opcion=0;
       }
      }
     }while(((car!=27)&&(car!=13))||(actualiza));

   return NO_ESCRIBE;
}

int si_el_archivo_existe(const char *dir, char *nom)
{
   char aux[256];
   FILE *archivo;
   int accion;
   enum {ESCRIBE,NO_ESCRIBE,CAMBIA_NOMBRE};

   clrscr();
   do{
      strcpy(aux,dir);
      strcat(aux,nom);
   
      if(__file_exists(aux)){//si el archivo existe
       accion=imprime_el_archivo_existe(nom);
       if(accion==ESCRIBE){ return ESCRIBE;}//escribe
       else if(accion==NO_ESCRIBE){return NO_ESCRIBE;}
       else if(accion==CAMBIA_NOMBRE){}
      }
      else return ESCRIBE;//escribe
     }while(1);

   return 0;
}

int lee_linea_de_archivo(FILE *archivo, char *linea)
{
   int i,j;
   char c;

   i=0;
   linea[0]='\0';
   c=fgetc(archivo);
   if((ferror(archivo))||(feof(archivo))) return 1;
   while((!ferror(archivo))&&(!feof(archivo))&&(c!='\n'))
   {
    linea[i]=c; linea[i+1]='\0';
    i++;
    if(i>=1023){
     char cad[80];
     fprintf(stderr,"\nL¡nea demasiado larga:");
     for(j=0;j<70;j++){ cad[j]=linea[j]; cad[j+1]='\0';}
     fprintf(stderr,"\nL¡nea:%s...",cad);
     exit(1);
    }
    c=fgetc(archivo);
   }

   return 0;
}

//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
/////////////////////////////// COMIENZO /////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
int  main( int argc, char **argv)
{
   char linea[1024];
   char cad[256]="",cad1[256],principal[256]="";
   int i,j,k;
   CELDA *celdas;
   MAP *map;
   int cont, exadecimal;
   int cantidad_de_celdas, activa_celdas, activa_cantidad_de_celdas;
   FILE *archivo;
   struct FORMATO_DE_DATOS fd_aux[MAXIMA_CANTIDAD_DE_DATOS],
                          *fd[MAXIMA_CANTIDAD_DE_DATOS];
   int entrada_de_datos[MAXIMA_CANTIDAD_DE_DATOS];//indica si se ingres¢ el dato
   char comentario[1024]="";
   struct INCLUIR_MAP incluir;
   char directorio[256]="",directorio_de_archivo[256];
   int es_instruccion;
   struct MODIFICA_ARCHIVO *m_a;
   INSTRUCCION_MAP instr_aux={
                              0,0,0,0,0,0,//instrucci¢n
                              NULL,
                              0,
                              NULL
                             },instr_aux2;
   int sale_de_ayuda=0;

   //inicializa
   clrscr();
   carga_directorio_de_trabajo(argv[0]);
   inicializa_arreglo_de_punteros();
   inicializa_arreglo_de_instrucciones_MAP();
   NOMBRE_DE_SISTEMA_MAP[0]='\0';
   inicializa_sistema_variable_MAP();
   inicializa_modifica_archivo();
   m_a=&mod_arch;



   if(argc!=2){//no se asign¢ ninguna instrucci¢n
     imprime_ayuda2();
     exit(1);
   }
   divide_cadena_en_directorio_y_nombre(directorio_de_archivo,cad,argv[1]);
   strcpy(principal,argv[1]);
   archivo=fopen(principal,"rt");//abre para la lectura

   chdir(directorio_de_trabajo);
/*
   strcpy(principal,directorio_de_trabajo);
   strcat(principal,"mult.txt");
//   strcat(principal,"_xor.txt");
//   strcat(cad,"ejemplo.txt");
   archivo=fopen(principal,"rt");//abre para la lectura
*/
   if(ferror(archivo)){
    fprintf(stderr,"\nNo se puede leer el archivo: %s",principal);
    clearerr(archivo);
    exit(1);
   }

   //ASIGNA
   // Crea una memoria de 2097152 celdas
   if( inicializa_MAP( 1<<21)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }
   busca_configuracion_de_sistema(archivo);
   actualiza_sistema_variable_MAP();
   
   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]=_calloc(1,sizeof(struct FORMATO_DE_DATOS),"14");
   }

//   busca_configuracion_de_sistema(archivo);

   instr_aux2=instr_aux;
   for(i=0;i<MAXIMA_CANTIDAD_DE_MACRO_INSTRUCCION_LISTA_MAP;i++){
    nombres_lista_macro_instr[i]=NULL;
    lista_macro_instr[i]=instr_aux2;
   }
   busca_errores_de_macro_instrucciones(archivo);

   for(i=0;i<(MAXIMA_CANTIDAD_DE_INSTRUCCIONES+AD_MAP);i++){
    instr[i].nombre=NULL;
    instr[i].i=NULL;
   }
   cont = 0;//contador de instrucciones
   exadecimal = 0;// predeterminado como decimal
   cantidad_de_celdas = 8;// predeterminado con ocho celdas por palabra
   celdas = _calloc(cantidad_de_celdas,sizeof(CELDA),"13");
   for(i=0; i<cantidad_de_celdas; i++) celdas[i] = 0;
   activa_celdas = activa_cantidad_de_celdas = 0;
   //formato de datos
   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd_aux[i].tipo_de_formato=0;
    fd_aux[i].tipo=1;
    fd_aux[i].salto=CANTIDAD_DE_BITS_MAP;
    fd_aux[i].inicial=i;
    fd_aux[i].tam=8;
    fd_aux[i].coma=0;
    fd_aux[i].error=0;
    fd_aux[i].dato=0;

    entrada_de_datos[i]=0;//se inicia como no ingresado
   }

   //inicia pila de archivos
   incluir.nombre=NULL; incluir.directorio=NULL;
   incluir.inc=NULL; incluir.arch=NULL;
   getcwd(directorio,256);
   while((!ferror(archivo))&&(!feof(archivo)))
        {
         linea[0]='\0';
         //fscanf(archivo, " %[^\n]", linea);
         if(lee_linea_de_archivo(archivo, linea)) break;

         es_instruccion=0;
         busca_primer_comentario(linea,comentario);
         if(busca_incluir(linea,&incluir)) chdir(directorio);
         busca_exadecimal(linea,&exadecimal);
         if(busca_instruccion(linea,&(instr[cont]),exadecimal) ){
          cont++;
          if(cont>=MAXIMA_CANTIDAD_DE_INSTRUCCIONES){
           fprintf(stderr,"\nDesborde de instrucciones: %d",
                          MAXIMA_CANTIDAD_DE_INSTRUCCIONES);
           exit(1);
          }
          es_instruccion=1;
         }
         if(busca_macro_instruccion(linea,&(instr[cont]),&incluir)){
          chdir(directorio);
          cont++;
          if(cont>=MAXIMA_CANTIDAD_DE_INSTRUCCIONES){
           fprintf(stderr,"\nDesborde de instrucciones: %d",
                          MAXIMA_CANTIDAD_DE_INSTRUCCIONES);
           exit(1);
          }
          es_instruccion=2;
         }
         m_a=agrega_linea_modifica_archivo(m_a,linea,es_instruccion);
         
         for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
          sprintf(cad1,"%d",i+1);
          //cambia el formato de los datos
          strcpy(cad,"FORMATO_DATO"); strcat(cad,cad1);
          busca_formato_de_dato(linea,cad,&fd_aux[i],exadecimal);

          //cambia el formato de los datos
          strcpy(cad,"FORMATO_B_DATO"); strcat(cad,cad1);
          busca_formato_b_de_dato(linea,cad,&fd_aux[i],exadecimal);

          //ingreso de datos distribu¡dos, n£meros reales
          strcpy(cad,"DATO"); strcat(cad,cad1);
          if(busca_dato(linea,cad,&fd_aux[i])) entrada_de_datos[i]=1;
         }

         //selecciona la cantidad de celdas
         celdas=busca_cantidad_de_celdas(linea,"CANTIDAD_DE_CELDAS",
                                   &cantidad_de_celdas,
                                   &activa_cantidad_de_celdas,
                                   celdas,exadecimal);
         //permite ingresar datos en las celdas
         busca_dato_de_celdas(linea,"CELDA",
                              cantidad_de_celdas,&activa_celdas,
                              celdas,exadecimal);
        }
   tolera_error_lista_macro_instr=1;//tolera errores
   
   for(i=0,j=0;(i<MAXIMA_CANTIDAD_DE_MACRO_INSTRUCCION_LISTA_MAP)&&
                               (nombres_lista_macro_instr[i]!=NULL);i++){
    if(busca_instrucciones_de_la_macro(&instr_aux2,&incluir,
                                       nombres_lista_macro_instr[i])){
     lista_macro_instr[j]=instr_aux2;
     instr_aux2=instr_aux;
     j++;
    }
   }


   fclose(archivo);     
   cierra_archivos_incluir(&incluir);

   // Crea un bloque de 1 palabra
   map=asignar_MAP(1,cantidad_de_celdas);
   if(map==NULL) {
    fprintf(stderr,"\nNo hay suficiente memoria asociativa");
    exit(1);
   }

   i=0;
   do{
      //borra bloque
      for(i=map->i_b_i;i<map->i_b_s;i++){
       map_g.p[i].d=0; map_g.p[i].q=0;
      }
      //copia el formato de los datos
      for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++) *fd[i]=fd_aux[i];

      if(!activa_celdas) {// ingreso de datos distribu¡dos
       for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
        if(entrada_de_datos[i]) escribe_dato_distribuido(map,fd[i]);
       }
      }
      else {// ingreso de datos no distribu¡dos
       for(i=map->i_b_i,j=0; (i<map->i_b_s)&&(j<cantidad_de_celdas); i++,j++)
           escribe_bloque_MAP(map, i, celdas[j]);
      }
      i=prueba_sistema_de_seleccion_por_patron_MAP(map,
                                                   &cont,
                                                   instr,
                                                   exadecimal,
                                                   fd,
                                                   comentario,
                                                   principal,
                                                   &sale_de_ayuda
                                                  );
      if(i==0) break;
      if(i==2){//nuevo
       libera_memoria_MAP(map);
       elimina_modifica_archivo();

       cont=0;
       inicializa_arreglo_de_instrucciones_MAP();
       inicializa_modifica_archivo();
       celdas=crea_archivo_nuevo(directorio,cad,
                                 fd_aux,celdas,entrada_de_datos,
                                 &cantidad_de_celdas,&cont,&exadecimal);
       if(celdas==NULL) break;
       actualiza_sistema_variable_MAP();
       if(si_el_archivo_existe(directorio_de_archivo,cad)) break;
       strcpy(principal,directorio_de_archivo);
       strcat(principal,cad);
       comentario[0]='\0';
       busca_primer_comentario(mod_arch.linea,comentario);
       // Crea un bloque de 1 palabra
       if((cantidad_de_celdas<1)||(cantidad_de_celdas>(1024*128))){
        fprintf(stderr,"\nError de cantidad de celdas: %d",
                       cantidad_de_celdas);
        exit(1);
       }
       map=asignar_MAP(1,cantidad_de_celdas);
       if(map==NULL) {
        fprintf(stderr,"\nNo hay suficiente memoria asociativa");
        exit(1);
       }
//       exadecimal=1;//exadecimal
       if(CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP==6)
        guarda_archivo_modifica_archivo(principal,exadecimal);
       else
        guarda_archivo_modifica_archivo_sis1(principal,exadecimal);
       archivo_modificado=0;
       i=2;
      }
     }while(i);

   libera_memoria_MAP( map);
   libera_memoria_global_MAP();
   exit(0);
}
