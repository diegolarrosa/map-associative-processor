
//#include "map.c"
#include "pfdato.h"
//#include "pfvisual.h"

#include "b_e_m.c"
#include "pfcad.c"

/*
#ifndef MAXIMA_CANTIDAD_DE_INSTRUCCIONES
#define MAXIMA_CANTIDAD_DE_INSTRUCCIONES 10000
#endif

#ifndef C_PARAMETROS_INSTRUCCION
////////////////////////////////////////////////////////////////
#define C_PARAMETROS_INSTRUCCION    5//tipo de sistema utilizado
////////////////////////////////////////////////////////////////
#endif
*/

struct INCLUIR_MAP{//pila de archivos
         char *nombre;//nombre, sin directorio
         char *directorio;//directorio
         FILE *arch;
         struct INCLUIR_MAP *inc;

};

/*
#ifndef instr
// DEFINE VARIABLES GLOBALES
INSTRUCCION_MAP instr[MAXIMA_CANTIDAD_DE_INSTRUCCIONES];
#endif
*/

struct BUSCA_ERRORES__NOMBRE_DE_MACRO{
          char *nombre;
          int  i;//ubicaci¢n de la macro en el arreglo
          struct BUSCA_ERRORES__NOMBRE_DE_MACRO *p;

};

#define BUSCA_ERRORES__CANTIDAD_DE_MACROS 1000


//Declaraci¢n de Funciones

/////////// FUNCIONES PARA LA BÈSQUEDA DE INSTRUCCIONES //////////////////////
//CANTIDAD_DE_CELDAS  _n£mero de celdas_
CELDA *busca_cantidad_de_celdas(const char *linea, const char *cad,
                                int *cantidad_de_celdas,
                                int *activa_cantidad_de_celdas,
                                CELDA *celdas, int exadecimal);
int busca_numero(const char *linea, int *i, char *aux, int exadecimal);
int busca_indice(const char *linea, int *i, char *aux);
//CELDA1 _dato_ , CELDA2 _dato_ ...
int busca_dato_de_celdas(const char *linea, const char *cad,
                         int cantidad_de_celdas, int *activa_celdas,
                         CELDA *celdas, int exadecimal);
//EXADECIMAL ¢ DECIMAL
int busca_exadecimal(const char *linea, int *exadecimal);
//FORMATO_DATO1 _p1_ _p2_ _p3_ _p4_ _p5_, FORMATO_DATO2 _p1_ _p2_ _p3_ _p4_ _p5_, ...
int busca_formato_de_dato(const char *linea, const char *cad,
                          struct FORMATO_DE_DATOS *fd, int exadecimal);
//FORMATO_B_DATO1 _p1_ _p2_ _p3_ _p4_, FORMATO_B_DATO2 _p1_ _p2_ _p3_ _p4_, ...
int busca_formato_b_de_dato(const char *linea, const char *cad,
                            struct FORMATO_DE_DATOS *fd, int exadecimal);
//DATO1 _valor_, DATO2 _valor_, DATO3 _valor_, DATO4 _valor_
int busca_dato(const char *linea, const char *cad,
               struct FORMATO_DE_DATOS *fd);
int busca_primer_comentario(const char *linea, char *comentario);

///////////// FUNCIONES PARA LA BÈSQUEDA DE MACRO INSTRUCCIONES //////////////
int busca_espacio_palabra(const char *linea, int *i, const char *cad);
int busca_espacio_nombre(const char *linea, int *i, char *cad);
int busca_espacio_coma_nombre(const char *linea, int *i, char *cad);
int incrementa_pila_INCLUIR_MAP(struct INCLUIR_MAP *inc, char *nombre);
//INCLUIR "direcci¢n\nombre de archivo"
int busca_incluir(const char *linea, struct INCLUIR_MAP *inc);
//COMIENZO_DE_MACRO
int busca_comienzo_de_macro(const char *linea, const char *nombre);
//FIN_DE_MACRO
int busca_fin_de_macro(const char *linea);
FILE *busca_archivo_por_nombre_de_macro(struct INCLUIR_MAP *inc,
                                        const char *nombre);

int carga_instrucciones_2(INSTRUCCION_MAP *_instr,
                          struct PILA_DE_INSTRUCCION_MAP *aux_pila,
                          int i, const int cont);
int carga_instrucciones(INSTRUCCION_MAP *_instr,
                        struct PILA_DE_INSTRUCCION_MAP *aux_pila,
                        const int cont);
int libera_memoria_de_instrucciones(struct PILA_DE_INSTRUCCION_MAP *aux_pila);

int busca_instrucciones_por_nombre_de_macro_2(INSTRUCCION_MAP *_instr,
                                              INSTRUCCION_MAP *aux_instr,
                                              int n_i,
                                              const char *nombre);
int busca_instrucciones_por_nombre_de_macro(INSTRUCCION_MAP *_instr,
                                            const char *nombre);
int busca_instrucciones_de_la_macro(INSTRUCCION_MAP *_instr,
                                    struct INCLUIR_MAP *inc,
                                    const char *nombre);
//MACRO _nombre de macro_
int busca_macro_instruccion(const char *linea, INSTRUCCION_MAP *_instr,
                            struct INCLUIR_MAP *inc);
int cierra_archivos_incluir(struct INCLUIR_MAP *incluir);
int imprime_incluir(struct INCLUIR_MAP *inc);

//////////////// BUSCA ERRORES EN MACRO INSTRUCCIONES ////////////////////////
int busca_cantidad_de_parametros_de_instrucciones(const char *linea, int exadecimal);
int busca_errores__incrementa_pila(
      struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac, const char *nombre);
int busca_errores__busca_comienzo_de_macro(const char *linea, char *nombre);
//MACRO _nombre de macro_
int busca_errores__busca_macro_instruccion(const char *linea, char *n_sub_m);
//FIN_DE_MACRO
int busca_errores__busca_fin_de_macro(const char *linea);
int busca_errores__busca_macros(struct INCLUIR_MAP *inc,
                struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac, int n_macros);
int busca_errores__libera_BUSCA_ERRORES__NOMBRE_DE_MACRO(
                            struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac);
int busca_errores_incrementa_pila_y_copia_indice(
           struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac,
           struct BUSCA_ERRORES__NOMBRE_DE_MACRO *aux, int indice, int nivel);
int busca_errores_comprueba_por_nivel(const int cont,
                       struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac,
                       struct BUSCA_ERRORES__NOMBRE_DE_MACRO *aux,
                       int indice, int nivel);
int busca_errores__copia_indice(const int cont,
                           struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac,
                           struct BUSCA_ERRORES__NOMBRE_DE_MACRO *p);
int busca_errores__bucle_infinito(const int cont,
                           struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac);
int busca_errores_de_macro_instrucciones(FILE *archivo);



//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
///////////////////////////// FUNCIONES PARA LA ///////////////////////////////
///////////////////////// BÈSQUEDA DE INSTRUCCIONES //////////////////////////
//////////////////////////////////////////////////////////////////////////////

CELDA *busca_cantidad_de_celdas(const char *linea, const char *cad,
                                int *cantidad_de_celdas,
                                int *activa_cantidad_de_celdas,
                                CELDA *celdas, int exadecimal)
{
   char aux[30];
   int i,j,k;
   CELDA *temp=NULL;

   if(*activa_cantidad_de_celdas) return celdas;// se asigna una sola vez

   k=0;
   for(i=0, j=0; i<1024; i++) {
    if((isalnum(linea[i]))||(linea[i]=='_')) { // si es letra o n£mero
     // asigna el caracter, y lo transforma en may£scula
     aux[j] = toupper(linea[i]);
     j++; if(j>=30) return celdas;
     aux[j] = '\0';
    }
    else if((linea[i]=='#')||(linea[i]=='\0')) {
     if(j==0) break;
     else {
      j=0;
      if(strcmp(aux,cad)==0) return celdas;
      else if(k==1) {
       k=2;
       break;
      }
      else return celdas;
     }
    }
    else if((isspace(linea[i]))||(linea[i]==',')) { // si es espacio
     if(j!=0) {
      j=0;
      if(strcmp(aux,cad)==0) k++;
      else if(k==1) {
       k=2;
       break;
      }
     }
    }
    else if(linea[i]=='=') {
     if(j!=0) {
      j=0;
      if(strcmp(aux,cad)==0) k++;
      else if(k==1) return celdas;// error de c¢digo
     }
    }
    else return celdas;
   }

   if(k==2) {
    for(i=0; aux[i]!='\0'; i++)
                        // si no es exadecimal
        if(exadecimal) {if(!isxdigit(aux[i])) return celdas;}
        else           {if(!isdigit(aux[i])) return celdas;}// si no es decimal
        
    if(exadecimal) *cantidad_de_celdas = convierte_a_exadecimal(aux);
    else           *cantidad_de_celdas = atoi(aux);

    temp = _calloc(*cantidad_de_celdas, sizeof(CELDA),"1");

    for(i=0; i<(*cantidad_de_celdas); i++)
        if(i<8) temp[i] = celdas[i];
        else    temp[i] = 0;
    free(celdas);
    *activa_cantidad_de_celdas = 1;
   }
   else return celdas;

   return temp;
}

int busca_numero(const char *linea, int *i, char *aux, int exadecimal)
{
   int j;

   for(j=0; (*i)<1024; (*i)++) {
    if(isxdigit(linea[*i])&&(exadecimal)) { // si es exadecimal
     aux[j] = linea[*i];
     j++; if(j>=30) return 0;
     aux[j] = '\0';
    }
    else if(isdigit(linea[*i])&&(!exadecimal)) { // si es digito
     aux[j] = linea[*i];
     j++; if(j>=30) return 0;
     aux[j] = '\0';
    }
    else if(isspace(linea[*i])) { // si es espacio
     if(j!=0) return 1;//se encontr¢ un n£mero
    }
    else if(linea[*i]=='=') {
     if(j!=0) return 0;//error
    }
    else if(linea[*i]==',') {
     if(j!=0) return 1;//se encontr¢ un n£mero
    }
    else if((linea[*i]=='#')||(linea[*i]=='\0')) {
     if(j==0) return 0;
     else return 1;//se encontr¢ un n£mero
    }
    else return 0;
   }
   return 0;
}

int busca_indice(const char *linea, int *i, char *aux)
{
   int j;

   for(j=0; (*i)<1024; (*i)++) {
    if(isdigit(linea[*i])) { // si es digito
     aux[j] = linea[*i];
     j++; if(j>=30) return 0;
     aux[j] = '\0';
    }
    else if(isspace(linea[*i])) { // si es espacio
     if(j!=0) return 1;// se encontr¢ un °ndice
     else     return 0;
    }
    else if(linea[*i]=='=') {
     if(j!=0) return 1;// se encontr¢ un °ndice
     else     return 0;
    }
    else return 0;
   }
   return 0;
}

int busca_dato_de_celdas(const char *linea, const char *cad,
                         int cantidad_de_celdas, int *activa_celdas,
                         CELDA *celdas, int exadecimal)
{
   char aux[30]="",aux2[30]="";
   int i,j,j2,k;
   int numero_de_celda,dato_de_celda;

   k = 0;
   for(i=0, j=0, j2=0; i<1024; i++) {
    if(isalpha((linea[i]))||(linea[i]=='_')) { // si es letra
     // asigna el caracter, y lo transforma en may£scula
     aux[j] = toupper(linea[i]);
     j++; if(j>=30) return 0;
     aux[j] = '\0';
     if(strcmp(aux,cad)==0) k = 1;
    }
    else if((linea[i]=='#')||(linea[i]=='\0')) {
     return 0;
    }
    else if(isxdigit(linea[i])&&(exadecimal)) { // si es exadecimal
     j = 0;
    }
    else if(linea[i]==',') {
     j = 0;
    }
    else if(isspace(linea[i])) { // si es espacio
     j = 0;
    }
    else return 0;

    if(k==1) {
     k = 0;
     i++;
     if(busca_indice(linea, &i, aux2)) {
      numero_de_celda = atoi(aux2) - 1;
      if((numero_de_celda<0)||(numero_de_celda>=cantidad_de_celdas));
      else {
       if(busca_numero(linea, &i, aux2, exadecimal)) {
        if(exadecimal) dato_de_celda = convierte_a_exadecimal(aux2);
        else           dato_de_celda = atoi(aux2);
        celdas[numero_de_celda] = dato_de_celda;
        *activa_celdas = 1;
       }
      }
     }
     i--;
    }
   }

   return 0;
}

int busca_exadecimal(const char *linea, int *exadecimal)
{
   char aux[30];
   int i,j;

   for(i=0, j=0; i<1024; i++) {
    if(isalpha((linea[i]))||(linea[i]=='_')) { // si es letra
     // asigna el caracter, y lo transforma en may£scula
     aux[j] = toupper(linea[i]);
     j++; if(j>=30) return 0;
     aux[j] = '\0';
    }
    else if(linea[i]=='#') {
     if(j==0) break;
     else {
      j=0;
      if(strcmp(aux,"EXADECIMAL")==0) {*exadecimal=1; return 0;}
      if(strcmp(aux,"DECIMAL")==0) {*exadecimal=0; return 0;}
      return 0;
     }
    }
    else if((isspace(linea[i]))||(linea[i]=='\0')) { // si es espacio
     if(j!=0) {
      j=0;
      if(strcmp(aux,"EXADECIMAL")==0) {*exadecimal=1; return 0;}
      if(strcmp(aux,"DECIMAL")==0) {*exadecimal=0; return 0;}
     }
    }
    else return 0;
   }

   return 0;
}




int busca_formato_de_dato(const char *linea, const char *cad,
                          struct FORMATO_DE_DATOS *fd, int exadecimal)
{
   char aux[30]="",aux2[30]="";
   int i,j;
   long double num;
   int tipo,salto,inicial,tam;
   int base;

   if(exadecimal) base=16; else base=10;

   for(i=0, j=0; i<1024; i++) {
    if((isalnum(linea[i]))||(linea[i]=='_')) { // si es letra o n£mero
     // asigna el caracter, y lo transforma en may£scula
     aux[j] = toupper(linea[i]);
     j++; if(j>=30) return 0;
     aux[j] = '\0';
    }
    else if((linea[i]=='#')||(linea[i]=='\0')) {
     return 0;
    }
    else if(isspace(linea[i])) { // si es espacio
     if(j!=0) {
      j=0;
      if(strcmp(aux,cad)==0) {
       if(busca_numero(linea, &i, aux2, exadecimal)) {
//        tipo=atoi(aux2);
        tipo=strtol(aux2,NULL,base);
        if(busca_numero(linea, &i, aux2, exadecimal)) {
         salto=strtol(aux2,NULL,base);
         if(busca_numero(linea, &i, aux2, exadecimal)) {
          inicial=strtol(aux2,NULL,base);
          if(busca_numero(linea, &i, aux2, exadecimal)) {
           tam=strtol(aux2,NULL,base);
           if(busca_numero(linea, &i, aux2, exadecimal)) {
            fd->coma=strtol(aux2,NULL,base);
            fd->tipo = tipo;
            fd->salto = salto;
            fd->inicial = inicial;
            fd->tam = tam;
            fd->tipo_de_formato = 0;
            return 1;
           }
           else return 0;
          }
          else return 0;
         }
         else return 0;
        }
        else return 0;
       }
       else return 0;
      }
     }
    }
    else if(linea[i]==',') {
     if(j!=0) {
      j=0;
      if(strcmp(aux,cad)==0) {
       if(busca_numero(linea, &i, aux2, exadecimal)) {
        tipo=strtol(aux2,NULL,base);
        if(busca_numero(linea, &i, aux2, exadecimal)) {
         salto=strtol(aux2,NULL,base);
         if(busca_numero(linea, &i, aux2, exadecimal)) {
          inicial=strtol(aux2,NULL,base);
          if(busca_numero(linea, &i, aux2, exadecimal)) {
           tam=strtol(aux2,NULL,base);
           if(busca_numero(linea, &i, aux2, exadecimal)) {
            fd->coma=strtol(aux2,NULL,base);
            fd->tipo = tipo;
            fd->salto = salto;
            fd->inicial = inicial;
            fd->tam = tam;
            fd->tipo_de_formato = 0;
            return 1;
           }
           else return 0;
          }
          else return 0;
         }
         else return 0;
        }
        else return 0;
       }
       else return 0;
      }
     }
    }
    else return 0;
   }
}

int busca_formato_b_de_dato(const char *linea, const char *cad,
                            struct FORMATO_DE_DATOS *fd, int exadecimal)
{
   char aux[30]="",aux2[30]="";
   int i,j;
   long double num;
   int tipo,dato_patron,dir_patron;
   int base;

   if(exadecimal) base=16; else base=10;
   
   for(i=0, j=0; i<1024; i++) {
    if((isalnum(linea[i]))||(linea[i]=='_')) { // si es letra o n£mero
     // asigna el caracter, y lo transforma en may£scula
     aux[j] = toupper(linea[i]);
     j++; if(j>=30) return 0;
     aux[j] = '\0';
    }
    else if((linea[i]=='#')||(linea[i]=='\0')) {
     return 0;
    }
    else if(isspace(linea[i])) { // si es espacio
     if(j!=0) {
      j=0;
      if(strcmp(aux,cad)==0) {
       if(busca_numero(linea, &i, aux2, exadecimal)) {
        tipo=strtol(aux2,NULL,base);
        if(busca_numero(linea, &i, aux2, exadecimal)) {
         dato_patron=strtol(aux2,NULL,base);
         if(busca_numero(linea, &i, aux2, exadecimal)) {
          dir_patron=strtol(aux2,NULL,base);
          if(busca_numero(linea, &i, aux2, exadecimal)) {
           fd->coma=strtol(aux2,NULL,base);
           fd->tipo = tipo;
           fd->dato_patron = dato_patron;
           fd->dir_patron = dir_patron;
           fd->tipo_de_formato = 1;
           calcula_cantidad_de_bits_del_formato_b(fd);
           return 1;
          }
          else return 0;
         }
         else return 0;
        }
        else return 0;
       }
       else return 0;
      }
     }
    }
    else if(linea[i]==',') {
     if(j!=0) {
      j=0;
      if(strcmp(aux,cad)==0) {
       if(busca_numero(linea, &i, aux2, exadecimal)) {
        tipo=strtol(aux2,NULL,base);
        if(busca_numero(linea, &i, aux2, exadecimal)) {
         dato_patron=strtol(aux2,NULL,base);
         if(busca_numero(linea, &i, aux2, exadecimal)) {
          dir_patron=strtol(aux2,NULL,base);
          if(busca_numero(linea, &i, aux2, exadecimal)) {
           fd->coma=strtol(aux2,NULL,base);
           fd->tipo = tipo;
           fd->dato_patron = dato_patron;
           fd->dir_patron = dir_patron;
           fd->tipo_de_formato = 1;
           calcula_cantidad_de_bits_del_formato_b(fd);
           return 1;
          }
          else return 0;
         }
         else return 0;
        }
        else return 0;
       }
       else return 0;
      }
     }
    }
    else return 0;
   }
}

int busca_dato(const char *linea, const char *cad,
               struct FORMATO_DE_DATOS *fd)
{
   char aux[30];
   int i,j,k;
   long double num;

   k=0;
   for(i=0, j=0; i<1024; i++) {
    if((isalnum(linea[i]))||(linea[i]=='_')||(linea[i]=='.')||
       (linea[i]=='-')||(linea[i]=='+')) { // si es letra o n£mero
     // asigna el caracter, y lo transforma en may£scula
     if(isalpha(linea[i])) aux[j] = toupper(linea[i]);
     else aux[j] = linea[i];
     j++; if(j>=30) return 0;
     aux[j] = '\0';
    }
    else if((linea[i]=='#')||(linea[i]=='\0')) {
     if(j==0) break;
     else {
      j=0;
      if(strcmp(aux,cad)==0) k++;
      else if(k==1) {
       k=2;
       break;
      }
      else return 0;
     }
    }
    else if(isspace(linea[i])) { // si es espacio
     if(j!=0) {
      j=0;
      if(strcmp(aux,cad)==0) k++;
      else if(k==1) {
       k=2;
       break;
      }
     }
    }
    else if(linea[i]==',') {
     if(j!=0) {
      j=0;
      if(strcmp(aux,cad)==0) return 0;
      else if(k==1) {
       k=2;
       break;
      }
     }
    }
    else if(linea[i]=='=') {
     if(j!=0) {
      j=0;
      if(strcmp(aux,cad)==0) k++;
      else if(k==1) return 0;// error de c¢digo
     }
    }
    else return 0;
   }

   if(k==2) {
    num = _atold(aux);
    cambia_de_real_a_binario(fd,num);
    return 1; // se encontr¢ una instrucci¢n
   }
   else return 0;
}

int busca_primer_comentario(const char *linea, char *comentario)
{
   int i,j;

   if(comentario[0]!='\0') return 0;
   
   for(i=0;(linea[i]!='#')&&(i<1024);i++){//anula espacios
    if(linea[i]=='\0') return 0;
   }
   for(;(linea[i]=='#')&&(i<1024);i++){//anula '#'
    if(linea[i]=='\0') return 0;
   }
   for(j=0;(linea[i]!='\0')&&(i<1024);i++,j++){//copia comentario
    comentario[j]=linea[i]; comentario[j+1]='\0';
   }

   return 0;
}







//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
///////////////////////////// FUNCIONES PARA LA ///////////////////////////////
////////////////////// BÈSQUEDA DE MACRO INSTRUCCIONES ///////////////////////
//////////////////////////////////////////////////////////////////////////////
int busca_espacio_palabra(const char *linea, int *i, const char *cad)
{
   int j;

   for(;linea[*i]==' ';(*i)++);
   for(j=0;
       (toupper(linea[*i])==cad[j])&&(cad[j]!='\0')&&(j<80)&&((*i)<1024);
       (*i)++,j++);
   if(cad[j]!='\0') return 0;//no se encontr¢

   return 1;//se encontr¢ la palabra
}

int busca_espacio_nombre(const char *linea, int *i, char *cad)
{
   int j;

   cad[0]='\0';
   for(;linea[*i]==' ';(*i)++);
   for(j=0; (linea[*i]!='\0')&&(linea[*i]!=' ')&&(linea[*i]!='#')&&
            (j<79)&&((*i)<1024);
       (*i)++,j++){
    cad[j]=toupper(linea[*i]); cad[j+1]='\0';
   }
   if(cad[0]=='\0') return 0;//no se encontr¢

   return 1;//se encontr¢ el nombre
}

int busca_espacio_coma_nombre(const char *linea, int *i, char *cad)
{
   int j;

   cad[0]='\0';
   for(;(linea[*i]==' ')||(linea[*i]==',');(*i)++);
   for(j=0; (linea[*i]!='\0')&&(linea[*i]!=' ')&&(linea[*i]!='#')&&
            (linea[*i]!=',')&&(j<79)&&((*i)<1024);
       (*i)++,j++){
    cad[j]=toupper(linea[*i]); cad[j+1]='\0';
   }
   if(cad[0]=='\0') return 0;//no se encontr¢

   return 1;//se encontr¢ el nombre
}


int incrementa_pila_INCLUIR_MAP(struct INCLUIR_MAP *inc, char *nombre)
{
   char cad1[256]="",cad2[256]="",nom[256];

   divide_cadena_en_directorio_y_nombre(cad1,cad2,nombre);
   if(inc->nombre==NULL){
    inc->arch=fopen(nombre,"rt");
    if(inc->arch==NULL){
     strcat(cad1,DIR_INCLUIR);
     strcpy(nom,cad1);
     strcat(nom,cad2);
     inc->arch=fopen(nom,"rt");
     if(inc->arch==NULL){
      fprintf(stderr,"\nERROR: no se encuentra el archivo \"%s\" a incluir",
              nombre);
      exit(1);
     }
    }
    chdir(directorio_de_trabajo);

    inc->nombre=_calloc(strlen(cad2)+1, sizeof(char),"2");
    strcpy(inc->nombre,cad2);
    inc->directorio=_calloc(strlen(cad1)+1, sizeof(char),"2_1");
    strcpy(inc->directorio,cad1);
   }
   else{
    if((strcmp(inc->directorio,cad1)==0)&&(strcmp(inc->nombre,cad2)==0))
     return 0;//es igual, no se incrementa
    if(inc->inc==NULL){
     inc->inc=_calloc(1,sizeof(struct INCLUIR_MAP),"3");
     inc->inc->nombre=NULL;
     inc->inc->directorio=NULL;
     inc->inc->inc=NULL;

     incrementa_pila_INCLUIR_MAP(inc->inc,nombre);
    }
    else incrementa_pila_INCLUIR_MAP(inc->inc,nombre);
   }

   return 0;
}


int busca_incluir(const char *linea, struct INCLUIR_MAP *inc)
{
   char aux[80]="";
   int i,j;

   i=0;
   if(busca_espacio_palabra(linea,&i,"INCLUIR")){//encontr¢ primero la palabra
    if(linea[i]=='\0') return 0;
    if(busca_espacio_palabra(linea,&i,"\"")){//encontr¢ primero la palabra
     for(j=0;(j<80)&&(linea[i]!='\0')&&(linea[i]!='\"');j++,i++){
      aux[j]=linea[i]; aux[j+1]='\0';
     }
     if(linea[i]=='\"'){
      incrementa_pila_INCLUIR_MAP(inc,aux);
     }
    }
   }

   return 0;
}

int busca_comienzo_de_macro(const char *linea, const char *nombre)
{
   int i;
   char cad[80];

   i=0;
   if(busca_espacio_palabra(linea,&i,"COMIENZO_DE_MACRO")){//encontr¢ primero la palabra
    if(linea[i]=='\0') return 0;
    if(busca_espacio_nombre(linea,&i,cad)){//encontr¢ el nombre de la macro
     if(strcmp(cad,nombre)==0) return 1;
    }
   }

   return 0;
}

int busca_fin_de_macro(const char *linea)
{
   int i;

   i=0;
   if(busca_espacio_palabra(linea,&i,"FIN_DE_MACRO")) return 1;//encontr¢ primero la palabra

   return 0;
}



FILE *busca_archivo_por_nombre_de_macro(struct INCLUIR_MAP *inc,
                                        const char *nombre)
{
   FILE *arch;
   int encuentra=0;
   char linea[1024];
   fpos_t i;

   if(inc->arch!=NULL){
    cambia_el_directorio(inc->directorio);
    i=0;
    fsetpos(inc->arch,&i);
    while((!ferror(inc->arch))&&(!feof(inc->arch)))
          {
           linea[0]='\0';
           //fscanf(inc->arch, " %[^\n]", linea);
           if(lee_linea_de_archivo(inc->arch, linea)){
//            fprintf(stderr," PR0 (l 789, pfbusca.c) %s,i:%d",nombre,i);
//            fprintf(stderr,"\n directorio %s",inc->directorio);
//            exit(1);
            break;
           }
           
           if(busca_comienzo_de_macro(linea, nombre) ){ encuentra=1; break;}//encuentra
          }
    if(ferror(inc->arch)) clearerr(inc->arch);
    i=0;
    fsetpos(inc->arch,&i);
   }
   else{
//    fprintf(stderr," PR1 (l 797, pfbusca.c)");
//    exit(1);
    return NULL;
   }
   
   if(encuentra) return inc->arch;
   else{
    cambia_el_directorio(directorio_de_trabajo);
    if(inc->inc!=NULL)
       arch=busca_archivo_por_nombre_de_macro(inc->inc, nombre);
    else{
//     fprintf(stderr," PR2 (l 808, pfbusca.c), %s",nombre);
//     fprintf(stderr,"\n directorio %s",inc->directorio);
//     exit(1);
     return NULL;//no se encontr¢ el archvo
    }
   }

   return arch;
}

int carga_instrucciones_2(INSTRUCCION_MAP *_instr,
                          struct PILA_DE_INSTRUCCION_MAP *aux_pila,
                          int i, const int cont)
{
   if(i>=cont) return 0;//f°n de la carga
   if(aux_pila->instr==NULL) return 1;
//   _instr->i[i]=(*(aux_pila->instr));
   _instr->i[i]=aux_pila->instr[0];

   if(aux_pila->pila==NULL) return 1;
   carga_instrucciones_2(_instr,aux_pila->pila,i+1,cont);
   
   return 0;
}

int carga_instrucciones(INSTRUCCION_MAP *_instr,
                        struct PILA_DE_INSTRUCCION_MAP *aux_pila,
                        const int cont)
{
   int i;
   
   if(cont==0) return 0;
   _instr->n_i=cont;
   _instr->i=_calloc(cont,sizeof(struct INSTRUCCION_MAP),"4");

   i=0;
   carga_instrucciones_2(_instr,aux_pila,i,cont);

}

int libera_memoria_de_instrucciones(struct PILA_DE_INSTRUCCION_MAP *aux_pila)
{
   free(aux_pila->instr); aux_pila->instr=NULL;
   if(aux_pila->pila!=NULL) libera_memoria_de_instrucciones(aux_pila->pila);
   free(aux_pila->pila); aux_pila->pila=NULL;

   return 0;
}

int busca_instrucciones_por_nombre_de_macro_2(INSTRUCCION_MAP *_instr,
                                              INSTRUCCION_MAP *aux_instr,
                                              int n_i,
                                              const char *nombre)
{
   int i,j;

   for(i=0;i<n_i;i++){
    if(aux_instr[i].i!=NULL){
     if(strcmp(aux_instr[i].nombre,nombre)==0){
      _instr->nombre=aux_instr[i].nombre;
      _instr->n_i=aux_instr[i].n_i;
      _instr->i=aux_instr[i].i;
      return 1;
     }
     if(busca_instrucciones_por_nombre_de_macro_2(_instr,aux_instr[i].i,
                                                  aux_instr[i].n_i,nombre) ){
      return 1;
     }
    }
   }

   return 0;
}

int busca_instrucciones_por_nombre_de_macro(INSTRUCCION_MAP *_instr,
                                            const char *nombre)
{
   int i,j;

   if(nombre==NULL) return 0;
   
   for(i=0;i<MAXIMA_CANTIDAD_DE_INSTRUCCIONES;i++){
    if(instr[i].i!=NULL){
     if(strcmp(instr[i].nombre,nombre)==0){
      _instr->nombre=instr[i].nombre;
      _instr->n_i=instr[i].n_i;
      _instr->i=instr[i].i;
      return 1;
     }
     if(busca_instrucciones_por_nombre_de_macro_2(_instr,instr[i].i,
                                               instr[i].n_i,nombre) ){
      return 1;
     }
    }
   }

   return 0;
}

int busca_instrucciones_de_la_macro(INSTRUCCION_MAP *_instr,
                                    struct INCLUIR_MAP *inc,
                                    const char *nombre)
{
   char linea[1024];
   fpos_t i;
   int cont;//cantidad de sub-instrucciones
   int exadecimal;
   struct PILA_DE_INSTRUCCION_MAP aux_pila, *aux_pila1, *aux_pila2;
   FILE *archivo;
   char directorio[256]="";

   //busca instrucciones asignadas
   if(busca_instrucciones_por_nombre_de_macro(_instr,nombre)){//encuentra
    return 1;
   }

   //busca el archivo
   archivo=busca_archivo_por_nombre_de_macro(inc, nombre);
   if(archivo==NULL){
    if(tolera_error_lista_macro_instr){
     return 0;
    }
    else{
     fprintf(stderr,"\nERROR(1): no se encuentra la macro %s",nombre);
     exit(1);
    }
   }

   //busca el comienzo de la macro
   while((!ferror(archivo))&&(!feof(archivo)))
        {
         linea[0]='\0';
         //fscanf(archivo, " %[^\n]", linea);
         if(lee_linea_de_archivo(archivo, linea)) break;

         if(busca_comienzo_de_macro(linea, nombre) ) break;//encuentra comienzo de macro
        }
   //copia nombre de macro
   _instr->nombre=asigna_y_copia_nombre(nombre);

   //busca las instrucciones
   cont=0;
   aux_pila.pila=NULL;
   aux_pila.instr=_calloc(1,sizeof(struct INSTRUCCION_MAP),"5");
   aux_pila.instr->n_i=0;
   aux_pila.instr->i=NULL;
   aux_pila.instr->nombre=NULL;
   
   aux_pila1=&aux_pila;
   getcwd(directorio,256);
   while((!ferror(archivo))&&(!feof(archivo)))
        {
         linea[0]='\0';
         //fscanf(archivo, " %[^\n]", linea);
         if(lee_linea_de_archivo(archivo, linea)) break;
         
         busca_exadecimal(linea,&exadecimal);
         if(busca_instruccion(linea,aux_pila1->instr,exadecimal) ){
          aux_pila2=aux_pila1;
          aux_pila2->pila=
                      _calloc(1,sizeof(struct PILA_DE_INSTRUCCION_MAP),"6");
          aux_pila1=aux_pila2->pila;

          aux_pila1->pila=NULL;
          aux_pila1->instr=_calloc(1,sizeof(struct INSTRUCCION_MAP),"7");
          aux_pila1->instr->n_i=0;
          aux_pila1->instr->i=NULL;
          aux_pila1->instr->nombre=NULL;
          
          cont++;
         }
         fgetpos(archivo,&i);
         if(busca_macro_instruccion(linea,aux_pila1->instr,inc)){
          chdir(directorio,256);
          fsetpos(archivo,&i);
          
          aux_pila2=aux_pila1;
          aux_pila2->pila=
                      _calloc(1,sizeof(struct PILA_DE_INSTRUCCION_MAP),"8");
          aux_pila1=aux_pila2->pila;

          aux_pila1->pila=NULL;
          aux_pila1->instr=_calloc(1,sizeof(struct INSTRUCCION_MAP),"9");
          aux_pila1->instr->n_i=0;
          aux_pila1->instr->i=NULL;
          aux_pila1->instr->nombre=NULL;
          
          cont++;
         }
         if(busca_fin_de_macro(linea) ) break;//encuentra f°n de macro
        }
   if(ferror(archivo)) clearerr(archivo);
   i=0;
   fsetpos(archivo,&i);

   //carga las instrucciones
   carga_instrucciones(_instr,&aux_pila,cont);
   libera_memoria_de_instrucciones(&aux_pila);
     
   return 1;
}

int busca_macro_instruccion(const char *linea, INSTRUCCION_MAP *_instr,
                            struct INCLUIR_MAP *inc)
{
   int i,j;
   char nombre[80]="";

   i=0;
   if(busca_espacio_palabra(linea,&i,"MACRO")){//encontr¢ primero la palabra
    if(linea[i]=='\0') return 0;
    if(busca_espacio_nombre(linea,&i,nombre)){//encontr¢ el nombre de la macro
     if(busca_instrucciones_de_la_macro(_instr, inc, nombre))// busca la macro en todos los archivos
      return 1;
     else return 0;
    }
   }

   return 0;
}

int cierra_archivos_incluir(struct INCLUIR_MAP *incluir)
{
   free(incluir->nombre); incluir->nombre=NULL;
   free(incluir->directorio); incluir->directorio=NULL;
   if(incluir->arch!=NULL){ fclose(incluir->arch); incluir->arch=NULL;}
   if(incluir->inc!=NULL) cierra_archivos_incluir(incluir->inc);
   free(incluir->inc); incluir->inc=NULL;

   return 0;
}

/////////////////////// FUNCI‡N DE AYUDA /////////////////////////////////////
int imprime_incluir(struct INCLUIR_MAP *inc)
{
   fprintf(stderr,"\nimprime_incluir");
   if(inc->nombre!=NULL) fprintf(stderr,"\n nombre=%s", inc->nombre);
   if(inc->directorio!=NULL)
    fprintf(stderr,"\n directorio=%s\n",inc->directorio);
   if(inc->inc!=NULL) imprime_incluir(inc->inc);

   return 0;
}
//////////////////////////////////////////////////////////////////////////////



//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
///////////////////////////// BUSCA ERRORES //////////////////////////////////
//////////////////////// EN MACRO INSTRUCCIONES //////////////////////////////
//////////////////////////////////////////////////////////////////////////////
int busca_cantidad_de_parametros_de_instrucciones(const char *linea, int exadecimal)
{
   int i,j;
   char cad[80];

   i=0;j=0;
   do{
      if(busca_espacio_coma_nombre(linea, &i, cad)){
       if(!si_es_numero(cad,exadecimal)) return 1;
       j++;
      }
     }while((linea[i]!='\0')&&(linea[i]!='#'));

   if(j&&(j!=CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP)){
    fprintf(stderr,"\nERROR: cantidad de par†metros de instrucci¢n:%d",j);
    fprintf(stderr,"\nEn la l°nea:\"%s\"",linea);
    exit(1);
   }

   return 0;
}


int busca_errores__incrementa_pila(
      struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac, const char *nombre)
{
   if(nom_mac->p==NULL){
    nom_mac->p=_calloc(1,sizeof(struct BUSCA_ERRORES__NOMBRE_DE_MACRO),"12");
    nom_mac->p->nombre=asigna_y_copia_nombre(nombre);
    nom_mac->p->p=NULL;
   }
   else{
    busca_errores__incrementa_pila(nom_mac->p,nombre);
   }
   
   return 0;
}

int busca_errores__busca_comienzo_de_macro(const char *linea, char *nombre)
{
   int i;

   i=0;
   if(busca_espacio_palabra(linea,&i,"COMIENZO_DE_MACRO")){//encontr¢ primero la palabra
    if(linea[i]=='\0') return 0;
    if(busca_espacio_nombre(linea,&i,nombre)){//encontr¢ el nombre de la macro
     return 1;
    }
   }

   return 0;
}

int busca_errores__busca_macro_instruccion(const char *linea, char *n_sub_m)
{
   int i;

   i=0;
   if(busca_espacio_palabra(linea,&i,"MACRO")){//encontr¢ primero la palabra
    if(linea[i]=='\0') return 0;
    if(busca_espacio_nombre(linea,&i,n_sub_m)){//encontr¢ el nombre de la macro
     return 1;
    }
   }

   return 0;
}

int busca_errores__busca_fin_de_macro(const char *linea)
{
   return busca_fin_de_macro(linea);
}

int busca_errores__busca_macros(struct INCLUIR_MAP *inc,
                struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac, int n_macros)
{
   int i,
       q=0;//0:no hay macro abierta, 1:macro cerrada
   int cont=n_macros;
   FILE *archivo;
   char linea[1024];
   char nombre[80],n_sub_m[80];
   int exadecimal;

   if(inc->arch!=NULL){
    archivo=inc->arch;

    while((!ferror(archivo))&&(!feof(archivo)))
         {
          linea[0]='\0';
          //fscanf(archivo, " %[^\n]", linea);
          if(lee_linea_de_archivo(archivo, linea)) break;

          //busca error de tipo de sistema
          busca_exadecimal(linea,&exadecimal);
          //busca tipo de sistema: 5 ¢ 6 par†metros
          busca_cantidad_de_parametros_de_instrucciones(linea,exadecimal);
          //verifica configuraci¢n
          busca_errores__verifica_configuracion(linea,exadecimal);
          
          //busca comienzo
          if(busca_errores__busca_comienzo_de_macro(linea,nombre) ){//encuentra comienzo de macro
           if(cont>=BUSCA_ERRORES__CANTIDAD_DE_MACROS){
            fprintf(stderr,"\nERROR: desborde de macros: %d",
                           BUSCA_ERRORES__CANTIDAD_DE_MACROS);
            exit(1);
           }
           if(q){
            fprintf(stderr,"\nERROR:no se encontr¢ fin de macro:%s",
                    nom_mac[cont].nombre);
            exit(1);
           }
           for(i=0;i<cont;i++){
            if(strcmp(nom_mac[i].nombre,nombre)==0){
             fprintf(stderr,"\nERROR:la macro:%s, est† repetida",
                     nom_mac[i].nombre);
             exit(1);
            }
           }
           nom_mac[cont].nombre=asigna_y_copia_nombre(nombre);
           nombres_lista_macro_instr[cont]=asigna_y_copia_nombre(nombre);
           q=1;
          }
          //busca medio
          if(q){
           if(busca_errores__busca_macro_instruccion(linea,n_sub_m) ){
            busca_errores__incrementa_pila(&(nom_mac[cont]),n_sub_m);
           }
          }
          //busca f°n
          if(busca_errores__busca_fin_de_macro(linea) ){
           if(q==0){
            fprintf(stderr,"\nERROR:desconocido");
            exit(1);
           }
           q=0;
           cont++;
          }
         }
    if(q){
     fprintf(stderr,"\nERROR:no se encontr¢ fin de macro:%s",
                    nom_mac[cont].nombre);
     exit(1);
    }
   }

   if(inc->inc!=NULL)
      cont=busca_errores__busca_macros(inc->inc,nom_mac,cont);

   return cont;
}

int busca_errores__libera_BUSCA_ERRORES__NOMBRE_DE_MACRO(
                            struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac)
{
   free(nom_mac->nombre); nom_mac->nombre=NULL;
   if(nom_mac->p!=NULL)
     busca_errores__libera_BUSCA_ERRORES__NOMBRE_DE_MACRO(nom_mac->p);
   free(nom_mac->p); nom_mac->p=NULL;

   return 0;
}

int busca_errores_incrementa_pila_y_copia_indice(
           struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac,
           struct BUSCA_ERRORES__NOMBRE_DE_MACRO *aux, int indice, int nivel)
{
   int i;
   struct BUSCA_ERRORES__NOMBRE_DE_MACRO *p1,*p2;

   p1=aux;
   for(i=0;i<=nivel;i++){
    if(i==nivel){
     p1->i=indice;
     break;
    }
    if(p1->i==indice){
     fprintf(stderr,"\nERROR: bucle infinito en macro: %s",nom_mac[indice]);
     exit(1);
    }
    if(p1->p==NULL){
     p1->p=_calloc(1,sizeof(struct BUSCA_ERRORES__NOMBRE_DE_MACRO),"10_1");
     p1->p->nombre=NULL;
     p1->p->p=NULL;
    }
    p2=p1;
    p1=p2->p;
   }

   return 0;
}

int busca_errores_comprueba_por_nivel(const int cont,
                       struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac,
                       struct BUSCA_ERRORES__NOMBRE_DE_MACRO *aux,
                       int indice, int nivel)
{
   struct BUSCA_ERRORES__NOMBRE_DE_MACRO *p1,*p2;
   
   busca_errores_incrementa_pila_y_copia_indice(nom_mac,aux,indice,nivel);

   p1=nom_mac[indice].p;
   while(p1!=NULL){
    busca_errores_comprueba_por_nivel(cont,nom_mac,aux,p1->i,nivel+1);
    p2=p1;
    p1=p2->p;
   }
   
   return 0;
}

int busca_errores__copia_indice(const int cont,
                           struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac,
                           struct BUSCA_ERRORES__NOMBRE_DE_MACRO *p)
{
   int i;

   if(p->nombre==NULL){
    fprintf(stderr,"\nERROR: no se asign¢ nombre a macro");
    exit(1);
   }
   for(i=0;i<cont;i++){
    if(strcmp(nom_mac[i].nombre,p->nombre)==0){
     p->i=i;
     break;
    }
   }
   if(i>=cont){
    fprintf(stderr,"\nERROR: no se encuentra la macro: %s",p->nombre);
    exit(1);
   }
   
   if(p->p!=NULL)
     busca_errores__copia_indice(cont,nom_mac,p->p);
   
   return 0;
}

int busca_errores__bucle_infinito(const int cont,
                           struct BUSCA_ERRORES__NOMBRE_DE_MACRO *nom_mac)
{
   int i;
   struct BUSCA_ERRORES__NOMBRE_DE_MACRO aux;

   //inicializa b£squeda
   for(i=0;i<cont;i++)
    if(nom_mac[i].nombre==NULL){
     fprintf(stderr,"\nERROR: no se asign¢ nombre a macro %d",i+1);
     exit(1);
    }
   for(i=0;i<cont;i++){
    if(nom_mac[i].p!=NULL)
      busca_errores__copia_indice(cont,nom_mac,nom_mac[i].p);
   }

   //b£squeda
   aux.nombre=NULL; aux.i=0; aux.p=NULL;

   for(i=0;i<cont;i++)
    busca_errores_comprueba_por_nivel(cont,nom_mac,&aux,i,0);

   return 0;
}

int busca_errores_de_macro_instrucciones(FILE *archivo)
{// 0: sin errores -
 // 1: no se encuentra el archivo %s a incluir -
 // 2: no se encuentra la macro %s -
 // 3: no se encuentra el f°n de la macro -
 // 4: macro ya definida -
 // 5: macro dentro de la misma macro %s (instrucci¢nes infinitas)
 // 6: otro caso de instrucciones infinitas %s,..
 // 7: error desconocido
   int error=0;
   char linea[1024];
   struct INCLUIR_MAP incluir;
   struct BUSCA_ERRORES__NOMBRE_DE_MACRO
                              nom_mac[BUSCA_ERRORES__CANTIDAD_DE_MACROS];
   int exadecimal;
   fpos_t i;

   if(ferror(archivo)) exit(50);
   //1
   exadecimal=0;
   incluir.nombre=NULL; incluir.directorio=NULL;
   incluir.inc=NULL; incluir.arch=NULL;
   while((!ferror(archivo))&&(!feof(archivo)))
        {
         linea[0]='\0';
         //fscanf(archivo, " %[^\n]", linea);
         if(lee_linea_de_archivo(archivo, linea)) break;

         busca_incluir(linea,&incluir);

         busca_exadecimal(linea,&exadecimal);
         //busca tipo de sistema: 5 ¢ 6 par†metros
         busca_cantidad_de_parametros_de_instrucciones(linea,exadecimal);
        }
   if(ferror(archivo)) clearerr(archivo);
   i=0;
   fsetpos(archivo,&i);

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
