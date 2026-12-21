/*
  FUNCIONES PARA VISUALIZAR EL CONTENIDO DE LAS VARIABLES
  COMPATIFLE CON C++

  Autor: Diego Gerardo Larrosa
  Fecha: 03-01-2008
*/


#include "map/laux/f_mvcpp.h"
/* librer¡a b sica */
#include "map/map_s.h"


/*
#ifdef __cplusplus
extern "C" {
#endif


struct MATRIZ_DE_VALORES_DE_VARIABLE_VALOR{
   char cad[8];   
};

struct MATRIZ_DE_VALORES_DE_VARIABLE_LINEA{
   struct MATRIZ_DE_VALORES_DE_VARIABLE_VALOR *v;// cantidad de valores=max_elementos
};

struct MATRIZ_DE_VALORES_DE_VARIABLE{
   int ini_palabras,ini_elementos,
       max_palabras,max_elementos;
   struct MATRIZ_DE_VALORES_DE_VARIABLE_LINEA *l;// cantidad de líneas=max_palabras 
};
*/

/* */
struct MATRIZ_DE_VALORES_DE_VARIABLE *crea_matriz_de_valores_de_variable(
                                       int max_palabras, int max_elementos)
{
   int i;
   struct MATRIZ_DE_VALORES_DE_VARIABLE *m;

   m=(struct MATRIZ_DE_VALORES_DE_VARIABLE *)calloc(1,sizeof(struct MATRIZ_DE_VALORES_DE_VARIABLE));
   if(m==NULL) return NULL;
   m->l=(struct MATRIZ_DE_VALORES_DE_VARIABLE_LINEA *)calloc(max_palabras,sizeof(struct MATRIZ_DE_VALORES_DE_VARIABLE_LINEA));
   if(m->l==NULL) return 0;
   for(i=0;i<max_palabras;i++){
    m->l[i].v=(struct MATRIZ_DE_VALORES_DE_VARIABLE_VALOR *)calloc(max_elementos,sizeof(struct MATRIZ_DE_VALORES_DE_VARIABLE_VALOR));
    if(m->l[i].v==NULL) return NULL;
   }  
   m->ini_palabras=0;
   m->ini_elementos=0;
   m->max_palabras=max_palabras;
   m->max_elementos=max_elementos; 
   
   return m;
}

/* Guarda en cad un número de 5 cifras, cad[8] */
int guarda_numero_de_5_cifras(double num, char *cad)
{
   int i,tam_cad;
   char cad1[256];
   
   if((num<=999.9)&&(num>=0)){
    sprintf(cad1,"%3.1f",num);
   }else if((num>=-99.9)&&(num<=0)){
    sprintf(cad1,"%2.1f",num);    
   }else if((num>=1000.0)&&(num<=99999.0)){
    i=(int)num;
    sprintf(cad1,"%5d",i);    
   }else if(num>99999.0){
    i=(int)num;    
    sprintf(cad1,"%d",i);    
   }else if((num<=-100.0)&&(num>=-9999.0)){
    i=(int)num;
    sprintf(cad1,"%4d",i);    
   }else if(num<-9999.0){
    i=(int)num;
    sprintf(cad1,"%d",i);   
   }else{
    sprintf(cad1,"no_dt");// no determinado
   }
   
   tam_cad=strlen(cad1);
   if(tam_cad==5){
    sprintf(cad,"%s ",cad1);
   }else if(tam_cad<5){
    if(tam_cad==4) sprintf(cad," %s ",cad1);
    else if(tam_cad==3) sprintf(cad,"  %s ",cad1);
    else if(tam_cad==2) sprintf(cad,"   %s ",cad1);
    else if(tam_cad==1) sprintf(cad,"    %s ",cad1);
   }else if(tam_cad>5){
    for(i=0;i<4;i++) cad[i]=cad1[i];
    cad[i]='~';
    cad[i+1]=' ';
    cad[i+2]='\0';
   }
      
   return 0;
}



/* Imprime una variable multidimensional

Muestra hasta 16 elementos 

 Variable multidimensional, 4 palabras de 2 x 4 elementos
0p        1     2     3     4     5     6     7
125.3 052.5 111.9 001.5 440.7 000.2 020.0 200.0
725.3 052.7 021.5 901.5 580.0 110.0 770.6 550.0
135.3 982.0 001.0 081.0 60108 560.0 9260~ 220.0
025.3 152.0 371.0 101.1 780.6 941.1 -10.1 3060~
                           
- M xima cantidad de palabras: 4, y 16 elementos
 
 Impresi¢n de n£meros
- de 999.9 a -99.9  (ddd.d) o (-dd.d)
- de 1000.0 a 99999  (ddddd)
- mayor a 100000  (dddd~)
- de -100 a -9999  (-dddd)
- menor de -10000  (-ddd~)

*/
int MAP_S_imprime_s_dato(MAP_S_DATO *d)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep,*ep_aux;
   int palabras,i,j,total_de_elementos;
   int max_palabras=4,max_elementos=16,ini_elementos=0,ini_palabras=0;
   double num;
   char cad[256];
   
   ep=MAP_S_obtiene_ep(d);
   palabras=MAP_S_obtiene_ep_cp(ep);
   // imprime: Variable multidimensional, 4 palabras de 2 x 4 elementos
   printf("\nVariable multidimensional, %d palabras de",palabras);
   ep_aux=ep;
   total_de_elementos=1;
   while(ep_aux!=NULL){
    i=MAP_S_obtiene_ep_cse(ep_aux);
    total_de_elementos*=i;
    if(i!=1) printf(" %d x",i);   
    else     printf(" %d",i);   
    ep_aux=ep_aux->ep_sup;    
   }   
   printf(" elementos\n");
   // imprime:0p        1     2     3     4     5     6     7
   printf("0p   ");
   for(i=0;(i<total_de_elementos-ini_elementos-1)&&(i<max_elementos);i++){
    printf("  %4d",i+ini_elementos+1);
   }
   // imprime:125.3 052.5 111.9 001.5 440.7 000.2 020.0 200.0
   //         725.3 052.7 021.5 901.5 580.0 110.0 770.6 550.0
   //         135.3 982.0 001.0 081.0 60108 560.0 9260~ 220.0
   //         025.3 152.0 371.0 101.1 780.6 941.1 -10.1 3060~
   printf("\n");
   for(i=0;(i<palabras-ini_palabras)&&(i<max_palabras);i++){
    for(j=0;(j<(total_de_elementos-ini_elementos))&&(j<max_elementos);j++){
     MAP_S_cambia_dc_imv(d,j+ini_elementos);
     num=MAP_S_lee_flot_serie(d,i+ini_palabras);
     guarda_numero_de_5_cifras(num,cad);
     printf("%s",cad);
    }
    printf("\n");
   }  
   
   return 0;
}

/*
#ifdef __cplusplus
}
#endif
*/


