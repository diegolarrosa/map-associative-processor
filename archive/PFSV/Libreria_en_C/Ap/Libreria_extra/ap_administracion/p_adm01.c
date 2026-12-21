/*
  PRUEBA FUNCIONES DEL ARCHIVO " mapadm.c"

  Funciones:


  FECHA: 28-07-2004
  CREADOR: DIEGO GERARDO LARROSA
*/

//#define _LEE_DATO_DISTRIBUIDO_ 0 // auxiliar hasta definir funci¢n

#include "mapadm.h"
#include "mapfap.c"
#include "maputil.c"

#include "f_pfsv.c"


/***************************************************
          Desarrollo previo de "maputil.c"

          Funciones de utilidades de la memoria
          *************************************
*/


/**************************************************/


/*
typedef struct MAP_DISTRIBUCION_COMPLEJA {

       // Identificador de estructura
       int i;
       // Cantidad de elementos de esta estructura. Potencia de dos
       int n_2;
       // Máscara de bits. Los bits modificables por esta
       // estructura, contienen uno.
       unsigned int m;
       // Estructura siguiente. En orden ascendente
       struct MAP_DISTRIBUCION_COMPLEJA *p;

} MAP_DISTRIBUCION_COMPLEJA;

// Estructura principal, que contiene información de la distribución
//de la memoria en la palabra
typedef struct MAP_ELEMENTO_DE_PROCESAMIENTO {

       // Tamaño en celdas del elemento de procesamiento. Potencia de dos
       int t_ep_2;
       //contador de identififador de estructura
       int cont_i;
       // Selección por patrón
       unsigned int sp_dato;
       unsigned int sp_dir;
       // Comienzo de la distribución compleja
       struct MAP_DISTRIBUCION_COMPLEJA *p;

} MAP_ELEMENTO_DE_PROCESAMIENTO;

*/
/***************************************************
          Desarrollo previo de "mapadm.c"

          Funciones de utilidades de la memoria
          *************************************
*/

int calcula_valor_minimo_potencia_de_dos(int n)
{
   int i,aux;

   for(i=0;i<32;i++) if((1<<i)>=n) break;
   aux=1<<i;

   return aux;
}

/* Inicializa valores de destribuci¢n compleja */
int inicializa_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep, int t_ep)
{
   //tama¤o del elemento de procesamiento (potencia de dos)
   ep->t_ep_2=calcula_valor_minimo_potencia_de_dos(t_ep);
   ep->cont_i=0;
   ep->sp_dato=0;
   ep->sp_dir=0;
   ep->p=NULL;

   return 0;
}

int calcula_mascara_dc(int mascara, int n_2)
{
   int i,j,aux;

   for(i=0;i<32;i++) if((1<<i)>mascara) break;
   aux=0;
   for(j=0;j<32;j++){
    if((1<<j)>=n_2) break;
    aux|=1<<i;
    i++;
   }

   return aux;
}

int crea_dc_2_MAP(MAP_DISTRIBUCION_COMPLEJA *p, int cont_i, int n_2)
{
   int indice;
   
   if(p->p==NULL){
    p->p=malloc(sizeof(MAP_DISTRIBUCION_COMPLEJA));
    if(p->p==NULL) return -1;

    p->p->p=NULL;
    indice=p->p->i=cont_i;
    p->p->n_2=n_2;
    p->p->m=calcula_mascara_dc(p->m,n_2);
   }
   else indice=crea_dc_2_MAP(p->p,cont_i,n_2);

   return indice;
}

/* crea un elemento de distribuci¢n compleja */
int crea_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep, int n)
{
   int n_2;//numero en potencia de dos
   int indice;

   //no se pueden crear elementos de distribuci¢n compleja
   //menores a dos
   if(n<2) return -2;
   n_2=calcula_valor_minimo_potencia_de_dos(n);
   if(ep->p==NULL){
    ep->p=malloc(sizeof(MAP_DISTRIBUCION_COMPLEJA));
    if(ep->p==NULL) return -1;

    ep->p->p=NULL;
    indice=ep->p->i=ep->cont_i;
    ep->p->n_2=n_2;
    ep->p->m=calcula_mascara_dc(ep->t_ep_2,n_2);
   }
   else indice=crea_dc_2_MAP(ep->p,ep->cont_i,n_2);

   if(indice<0) return indice;
   
   (ep->cont_i)++;

   return indice;
}


#define MAP_NO_SEL_DC  0
#define MAP_SEL_DC     1// Selecciona todo el elemento de
                        // distribuci¢n compleja

MAP_DISTRIBUCION_COMPLEJA *busca_elemento_de_distribucion_compleja(
                                  MAP_DISTRIBUCION_COMPLEJA *p,
                                  int indice)
{
   MAP_DISTRIBUCION_COMPLEJA *aux;

   if(p==NULL) return NULL;
   if(p->i==indice) return p;
   else aux=busca_elemento_de_distribucion_compleja(p->p,indice);
   
   return aux;
}

/* cambia valores de distribuci¢n compleja */
int cambia_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
                  int indice,// indice de la estructura a procesar
                  int sel_dato,// (MAP_NO_SEL_DC, MAP_SEL_DC)
                  int sel_dir)// ¡ndice del arreglo
{
   int i,sp_dir;
   MAP_DISTRIBUCION_COMPLEJA *p;

   p=busca_elemento_de_distribucion_compleja(ep->p,indice);
   if(p==NULL) return -1;
   //reset
   ep->sp_dato&=~p->m;// deselecciona todos
   ep->sp_dir&=~p->m;// ¡ndice al principio
   
   if(sel_dato==MAP_SEL_DC) ep->sp_dato|=p->m;//selecciona todos
   sp_dir=sel_dir;
   for(i=0;i<32;i++) {
    if((p->m)&(1<<i)) break;
    sp_dir=sp_dir<<1;
   }
   sp_dir&=p->m;
   ep->sp_dir|=sp_dir;

   return 0;
}

/* cambia valores de distribuci¢n compleja, con variables externas */
int cambia_dc_ve_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep,// elemento de procesamiento
                  unsigned int *sp_dato,
                  unsigned int *sp_dir,
                  int indice,// indice de la estructura a procesar
                  int sel_dato,// (MAP_NO_SEL_DC, MAP_SEL_DC)
                  int sel_dir)// ¡ndice del arreglo
{
   int i,_sp_dir;
   MAP_DISTRIBUCION_COMPLEJA *p;

   p=busca_elemento_de_distribucion_compleja(ep->p,indice);
   if(p==NULL) return -1;
   //reset
   (*sp_dato)&=~p->m;// deselecciona todos
   (*sp_dir)&=~p->m;// ¡ndice al principio
   
   if(sel_dato==MAP_SEL_DC) (*sp_dato)|=p->m;//selecciona todos
   _sp_dir=sel_dir;
   for(i=0;i<32;i++) {
    if((p->m)&(1<<i)) break;
    _sp_dir=_sp_dir<<1;
   }
   _sp_dir&=p->m;
   (*sp_dir)|=_sp_dir;

   return 0;
}

MAP_DISTRIBUCION_COMPLEJA *busca_ultimo_elemento_de_distribucion_compleja(
                                               MAP_DISTRIBUCION_COMPLEJA *p)
{
   MAP_DISTRIBUCION_COMPLEJA *u_p;

   if(p->p==NULL) return p;
   u_p=busca_ultimo_elemento_de_distribucion_compleja(p->p);

   return u_p;
}

/* calcula el tama¤o de la palabra, a partir de la distribuci¢n compleja */
int calcula_palabra_dc_MAP(MAP_ELEMENTO_DE_PROCESAMIENTO *ep)
{
   int t_2;
   int i,q;
   MAP_DISTRIBUCION_COMPLEJA *u_p;

   if(ep->p==NULL) return ep->t_ep_2;
   u_p=busca_ultimo_elemento_de_distribucion_compleja(ep->p);
   q=0;
   for(i=0;i<32;i++) {
    if(u_p->m&(1<<i)) q=1;
    else if(q) break;
   }
   i--;
   t_2=1<<i;
   
   return t_2;
}

/**************************************************/




int imprime_cadena(const char *cad)
{
   gotoxy(1,5);
   printf("%s",cad);
}

int main(int *argc, char **argv)
{
   int i,j;
   char let,cad[256];
   long double a,b;
   unsigned int sp_dato,sp_dir;
   MAP *map;
   MAP_FORMATO_DE_DATO *fd[MAXIMA_CANTIDAD_DE_DATOS];
   INSTRUCCION_MAP _instr={
                           0,0,0,0,0,0,//instrucci¢n
                           NULL,
                           0,
                           NULL
                          };
   MAP_ELEMENTO_DE_PROCESAMIENTO ep;
   int elemento_1,elemento_2,elemento_3;

   //ASIGNA
   // Crea una memoria de 64k celdas
   if( inicializa_MAP( 1<<16)) {
    fprintf(stderr,"\nNo hay suficiente memoria para inicializar");
    exit(1);
   }

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]=calloc(1,sizeof(struct MAP_FORMATO_DE_DATO));
   }

   for(i=0;i<MAXIMA_CANTIDAD_DE_DATOS;i++){
    fd[i]->tipo=MAP_COMPLEMENTO_A_UNO;
    fd[i]->acceso=0;
    fd[i]->dato_patron=0;
    fd[i]->dir_patron=0;
    fd[i]->tam=8;
    fd[i]->coma=0;
    fd[i]->error=0;
    fd[i]->dato=0;
   }

   inicializa_dc_MAP(&ep,4);
   elemento_1=crea_dc_MAP(&ep, 2);
   elemento_2=crea_dc_MAP(&ep, 16);
   elemento_3=crea_dc_MAP(&ep, 32);
   
   sp_dato=0;
   sp_dir=0;
   cambia_dc_MAP(&ep,elemento_1,MAP_SEL_DC,5);
   cambia_dc_ve_MAP(&ep,&sp_dato,&sp_dir,elemento_1,MAP_SEL_DC,6);
   cambia_dc_MAP(&ep,elemento_2,MAP_NO_SEL_DC,11);
   cambia_dc_ve_MAP(&ep,&sp_dato,&sp_dir,elemento_2,MAP_NO_SEL_DC,11);

//   cambia_dc_MAP(&ep,&sp_dato,&sp_dir,elemento_3,MAP_NO_SEL_DC,5);
   
   i=calcula_palabra_dc_MAP(&ep);
   clrscr();
   printf("\n DATOS: \nsp_dato:%d \nsp_dir: %d",ep.sp_dato,ep.sp_dir);
   printf("\n DATOS 2: \nsp_dato:%d \nsp_dir: %d",sp_dato,sp_dir);
   printf("\nt_ep_2:%d \npalabra:%d",ep.t_ep_2,i);
   getch();
   // Crea un bloque de 3 palabras
   map=asignar_MAP(3,i);
   if(map==NULL) {
    fprintf(stderr,"\nNo hay suficiente memoria asociativa");
    exit(1);
   }
//    sprintf(cad,"bits de celdas (i=2,q=%d)",j);
//    imprime_cadena(cad);
   //--------------- INICIALIZA DATOS ------------------
   i=0;
   fd[i]->dato_patron=0x7c;
   fd[i]->dir_patron=0x0;
   fd[i]->coma=16;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=1;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x1;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=2;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x2;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   
   i=3;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x80;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=4;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x81;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);
   i=5;
   fd[i]->dato_patron=0x3c;
   fd[i]->dir_patron=0x82;
   fd[i]->coma=0;
   calcula_cantidad_de_bits_del_formato(fd[i]);

   //--------------- PRUEBA FUNCIONES ------------------
   inicializa_valores_de_la_memoria_MAP(map,&_instr,fd);

   muestra_valores_de_la_memoria_MAP();
   i=2;j=0;
   sp_dir=0;
   convierte_punto_flotante_en_punto_fijo_64_bits(fd[i],-1011.222);
   escribe_dato_distribuido(map,j,sp_dir,fd[i]);
   imprime_cadena(" Hecho!");
   muestra_valores_de_la_memoria_MAP();

   finaliza_valores_de_la_memoria_MAP();
   
   exit(0);
}

