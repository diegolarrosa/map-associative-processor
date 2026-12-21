/*
                              dato.c

                     DEFINE EL TIPO DE DATO

                            PUNTO FIJO
*/
//#include "map.c"
#include "pfdato.h"


int si_es_numero(const char *cad, int exadecimal)
{
   int i;

   for(i=0;(cad[i]!='\0')&&(i<80);i++){
    if(exadecimal){
     if(!isxdigit(cad[i])) return 0;//no es exadecimal
    }
    else{
     if(!isdigit(cad[i])) return 0;//no es decimal
    }
   }
   
   return 1;//es n£mero
}

ull_int convierte_a_exadecimal(char *cad)
{
   int i,j,aux;
   ull_int num=0;

   for(j=0;(j<30)&&(cad[j]!='\0');j++);
   for(j--,i=0;j>=0;j--,i++)
      {
       aux=cad[j]; if(i>15) return num;
       if((aux>=48)&&(aux<=57)) aux-=48;//n£mero
       else if((aux>=97)&&(aux<=102)) aux-=87;//letra exadecimal min£scula
       else if((aux>=65)&&(aux<=70)) aux-=55;//letra exadecimal may£scula
       else {//error
        cad[0]='\0'; return 0;
       }
       num|=aux<<(i*4);
      }

   return num;
}

int cambia_de_real_a_binario(struct FORMATO_DE_DATOS *fd, long double num)
{
   long double aux;
   long double x,parte_entera,parte_fraccionaria;
   unsigned long long int signo,numero,pe,pf,n1,n2;


   fd->error = 0;
   if(fd->tam<=0) { fd->error = 1; return 0;}
   else if(fd->tam>64) { fd->error = 2; return 0;}
   if((fd->coma<0)||(fd->coma>64)) { fd->error = 3; return 0;}
   
   if(num>=0) {//positivo
    x = num;
    signo = 0;
   }
   else {//negativo
    x = -num;
    signo = 1;
   }
   pe = x;
   parte_entera = pe;
   parte_fraccionaria = x - parte_entera;
   if(parte_fraccionaria>=1) fd->error=4;//error
   n1 = 1;
   aux = (parte_fraccionaria * (long double)(n1<<63)) * (long double)2.0f;
   pf = aux;
   //cambia a binario positivo
   numero = pe;
   if(fd->coma>0) {
    numero = numero<<fd->coma;
    numero |= pf>>(64-fd->coma);
   }

   if(fd->tam<64) {
    n1=0;
    numero &= ~((~n1)<<fd->tam);
   }

   if(fd->tipo==1){//m¢dulo
    fd->dato = numero;
   }
   else if(fd->tipo==2){//signo y m¢dulo
    fd->dato = numero | (signo<<(fd->tam-1));
   }
   else if(fd->tipo==3){//complemento a uno
    if(signo==0) {//positivo
     fd->dato = numero;
    }
    else {//negativo
     fd->dato = ~numero;
    }
   }
   else if(fd->tipo==4){//complemento a dos
    if(signo==0) {//positivo
     fd->dato = numero;
    }
    else {//negativo
     fd->dato = (~numero)+1;
    }
   }
   else fd->dato=0;

   return 0;
}

long double cambia_de_binario_a_real(struct FORMATO_DE_DATOS *fd)
{
   long double aux,n1,n2;
   unsigned long long int i0=0,i1=1,i2,i3,mascara;
   int signo,i;

   if(fd->tam<64) mascara = ~((~i0)<<fd->tam);
   else{
    mascara=~i0;
   }

   if(fd->tipo==1){//m¢dulo
    n1 = fd->dato;
    n2 = i1<<fd->coma;
    aux = n1/n2;
   }
   else if(fd->tipo==2){//signo y m¢dulo
    i2 = fd->dato;
    if(i2&(i1<<(fd->tam-1))) signo=1;//negativo
    else                     signo=0;//positivo
    i3 = ~(i1<<(fd->tam-1));
    i2 &= i3;//elimina el bit de signo

    n1 = i2;
    n2 = i1<<fd->coma;
    if(signo) aux = -n1/n2;//negativo
    else      aux = n1/n2;//positivo
   }
   else if(fd->tipo==3){//complemento a uno
    i2 = fd->dato;
    if(i2&(i1<<(fd->tam-1))) signo=1;//negativo
    else                     signo=0;//positivo
    if(signo==0) {//positivo
     n1 = i2;
     n2 = i1<<fd->coma;
     aux = n1/n2;
    }
    else {//negativo
     n1 = (~i2)&mascara;
     n2 = i1<<fd->coma;
     aux = -n1/n2;
    }
   }
   else if(fd->tipo==4){//complemento a dos
    i2 = fd->dato;
    if(i2&(i1<<(fd->tam-1))) signo=1;//negativo
    else                     signo=0;//positivo
    if(signo==0) {//positivo
     n1 = i2;
     n2 = i1<<fd->coma;
     aux = n1/n2;
    }
    else {//negativo
     i3 = i2-i1;
     if(!(i3&(i1<<(fd->tam-1)))) fd->error=9;//positivo,  ERROR (cambia de signo)
     i3 = (~i3)&mascara;
     n1 = i3;
     n2 = i1<<fd->coma;
     aux = -n1/n2;
    }
   }
   else aux = 0.0f;

   return aux;
}


int escribe_bit_MAP(MAP *map, int i, int q)
{//Funciona solamente si todos los bits contienen cero como estado inicial
   int j,k;
   CELDA cl;

   j = i/CANTIDAD_DE_BITS_MAP;
   k = i%CANTIDAD_DE_BITS_MAP;
   cl = lee_bloque_MAP(map,j);
   if(q) escribe_bloque_MAP(map, j, cl|(1<<k));
   
   return 0;
}

int lee_bit_MAP(MAP *map, int i)
{
   int j,k;
   CELDA cl;

   j = i/CANTIDAD_DE_BITS_MAP;
   k = i%CANTIDAD_DE_BITS_MAP;
   cl = lee_bloque_MAP(map,j);
   if(cl&(1<<k)) return 1;
   else          return 0;
}

int calcula_cantidad_de_bits_del_formato_b(struct FORMATO_DE_DATOS *fd)
{
   int i,j;
   int incremento_minimo;
   int DATO_PATRON, DIR_PATRON;
   int q;
   int t_p_2;

   if(fd->dir_patron<0)
     {//no corresponde el patr¢n
      fd->error=6;
      fd->tam=0;
      return 0;
     }
   t_p_2=1;
   for(i=0;i<32;i++)
      {//£ltimo uno
       if((fd->dato_patron|fd->dir_patron)&(1<<i)) t_p_2=2<<i;
      }
   incremento_minimo=1;   
   for(i=0;i<31;i++)
      {//busca el incremento m¡nimo
       if(incremento_minimo>=t_p_2) break;
       if((fd->dato_patron&(1<<i))==0) incremento_minimo=2<<i;
       else break;
      }
   q=0;
   DATO_PATRON=fd->dato_patron;
   DIR_PATRON=fd->dir_patron;
   for(i=0;i<32;i++)
      {
       //encuentra el primer uno y activa
       if(t_p_2&(1<<i)) q=1;
       //si est  activado, rellena con unos y ceros respectivamente
       if(q){ DATO_PATRON|=1<<i; DIR_PATRON&=~(1<<i);}
      }
   for(i=0;i<32;i++)
      {//escribe 'cero' en DIR_PATRON, en las posiciones de bits que posee
       //'uno' el DATO_PATRON
       if((1<<i)<t_p_2){
        if(DATO_PATRON&(1<<i)) DIR_PATRON&=~(1<<i);
       }
       else break;
      }

   //recorre la palabra
   j=0;
   for(i=DIR_PATRON;i<t_p_2;i+=incremento_minimo)
      {
       if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
       j++;
      }
   fd->tam=j;

   return j;
}

int escribe_dato_distribuido_b(MAP *map, struct FORMATO_DE_DATOS *fd)
{
   int i;
   long long int j,i1;
   int incremento_minimo;
   int DATO_PATRON, DIR_PATRON;
   int base;
   int q;
   const long long int uno=1;
   int t_p_2=map->t_p_2*CANTIDAD_DE_BITS_MAP;

   if(fd->dir_patron<0)
     {//no corresponde el patr¢n
      fd->error=10;
      return 0;
     }
   incremento_minimo=1;  
   for(i=0;i<32;i++)
      {//busca el incremento m¡nimo
       if(incremento_minimo>=t_p_2) break;
       if((fd->dato_patron&(1<<i))==0) incremento_minimo=2<<i;
       else break;
      }
   q=0;
   DATO_PATRON=fd->dato_patron;
   DIR_PATRON=fd->dir_patron;
   for(i=0;i<32;i++)
      {
       //encuentra el primer uno y activa
       if(t_p_2&(1<<i)) q=1;
       //si est  activado, rellena con unos y ceros respectivamente
       if(q){ DATO_PATRON|=1<<i; DIR_PATRON&=~(1<<i);}
      }
   for(i=0;i<32;i++)
      {//escribe 'cero' en DIR_PATRON, en las posiciones de bits que posee
       //'uno' el DATO_PATRON
       if((1<<i)<t_p_2){
        if(DATO_PATRON&(1<<i)) DIR_PATRON&=~(1<<i);
       }
       else break;
      }

   base=map->i_b_i*CANTIDAD_DE_BITS_MAP;
   //recorre la palabra
   j=0;
   for(i=base+DIR_PATRON;(i<(t_p_2+base))&&
                         (j<fd->tam);i+=incremento_minimo)
      {
       if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
       i1=uno<<j;
       if(fd->dato&i1) q=1; else q=0;
       escribe_bit_MAP(map,i,q);
       j++;
      }

   return 0;
}

long double lee_dato_distribuido_b(MAP *map, struct FORMATO_DE_DATOS *fd)
{
   int i;
   long long int j,i1,n;
   int incremento_minimo;
   int DATO_PATRON, DIR_PATRON;
   int base;
   int q;
   const long long int uno=1;
   long double aux;
   int t_p_2=map->t_p_2*CANTIDAD_DE_BITS_MAP;

   if(fd->dir_patron<0)
     {//no corresponde el patr¢n
      fd->error=11;
      return 0;
     }
   incremento_minimo=1;  
   for(i=0;i<32;i++)
      {//busca el incremento m¡nimo
       if(incremento_minimo>=t_p_2) break;
       if((fd->dato_patron&(1<<i))==0) incremento_minimo=2<<i;
       else break;
      }
   q=0;
   DATO_PATRON=fd->dato_patron;
   DIR_PATRON=fd->dir_patron;
   for(i=0;i<32;i++)
      {
       //encuentra el primer uno y activa
       if(t_p_2&(1<<i)) q=1;
       //si est  activado, rellena con unos y ceros respectivamente
       if(q){ DATO_PATRON|=1<<i; DIR_PATRON&=~(1<<i);}
      }
   for(i=0;i<32;i++)
      {//escribe 'cero' en DIR_PATRON, en las posiciones de bits que posee
       //'uno' el DATO_PATRON
       if((1<<i)<t_p_2){
        if(DATO_PATRON&(uno<<i)) DIR_PATRON&=~(1<<i);
       }
       else break;
      }

   base=map->i_b_i*CANTIDAD_DE_BITS_MAP;
   //recorre la palabra
   j=0;
   n=0;
   for(i=base+DIR_PATRON;(i<(t_p_2+base))&&
                         (j<fd->tam);i+=incremento_minimo)
      {
       if((DATO_PATRON|DIR_PATRON)!=(DATO_PATRON|i)) continue;
       q=lee_bit_MAP(map,i);
       if(q) n|=uno<<j;
       j++;
      }
   fd->dato=n;
   aux=cambia_de_binario_a_real(fd);

   return aux;
}

int escribe_dato_distribuido_a(MAP *map, struct FORMATO_DE_DATOS *fd)
{
   int q;
   long long int i;
   unsigned long long int i1,uno=1;

   for(i=0;i<fd->tam;i++) {
    i1=uno<<i;
    if(fd->dato&i1) q=1;
    else q=0;
    escribe_bit_MAP(map,(int)(i*fd->salto+fd->inicial),q);
   }
    
   return 0;
}

long double lee_dato_distribuido_a(MAP *map, struct FORMATO_DE_DATOS *fd)
{
   int i,q;
   unsigned long long int n,i1;
   long double aux;

   n=0;i1=1;
   for(i=0;i<fd->tam;i++) {
    q=lee_bit_MAP(map,i*fd->salto+fd->inicial);
    if(q) n|=i1<<i;
   }
   fd->dato=n;
   aux=cambia_de_binario_a_real(fd);
   
   return aux;
}

int escribe_dato_distribuido(MAP *map, struct FORMATO_DE_DATOS *fd)
{
   if(fd->tipo_de_formato) escribe_dato_distribuido_b(map,fd);
   else escribe_dato_distribuido_a(map,fd);

   return 0;
}

long double lee_dato_distribuido(MAP *map, struct FORMATO_DE_DATOS *fd)
{
   long double aux;

   if(fd->tipo_de_formato) aux=lee_dato_distribuido_b(map,fd);
   else aux=lee_dato_distribuido_a(map,fd);
   
   return aux;
}

/////////////////

INSTRUCCION_MAP *busca_ultima_instruccion(INSTRUCCION_MAP *_instr)
{
   if(_instr->i==NULL) return _instr;
   else return busca_ultima_instruccion(&(_instr->i[_instr->n_i-1]));
}

int cuenta_instrucciones(int _cont, INSTRUCCION_MAP *_instr)
{
   int i,cont;

   cont=0;
   for(i=0;i<_cont;i++)
    if(_instr[i].i==NULL) cont++;
    else cont+=cuenta_instrucciones(_instr[i].n_i,_instr[i].i);

   return cont;
}

BYTE lee_registro_MAP( int dir)// lee en toda la memoria
{
   if( (dir>=0)&&(dir<map_g.tam) )
     return map_g.p[dir].q;

   return 0;
}

int escribe_registro_MAP( int dir, BYTE q)// escribe en toda la memoria
{
   if( (dir>=0)&&(dir<map_g.tam) )
     {
      map_g.p[dir].q=q;
      return 0;
     }
   return 1;
}

BYTE lee_registro_bloque_MAP( MAP *map, int dir )
{// Lee en el bloque "map"
   int i;

   i=dir+map->i_b_i;
   if(i<map->i_b_s)  return lee_registro_MAP( i);

   return 0;
}

int escribe_registro_bloque_MAP( MAP *map, int dir, BYTE q)
{// Escribe en el bloque "map"
   int i;

   map_g.clock_4++;
   i=dir+map->i_b_i;
   if(i<map->i_b_s)
     {
      if( escribe_registro_MAP( i, q)) return 1;
      return 0;
     }
   return 1;
}

int copia_palabra_MAP(MAP *map1, MAP *map2, int i1, int i2)
{
   int i;
   CELDA c;
   BYTE q;

   if(map1->patron!=map2->patron){
    fprintf(stderr,"ERROR: los bloques tienen distino formato");
    exit(1);
   }
   if(i1>=map1->bloque){
    fprintf(stderr,"ERROR: desborde de ¡ndice, map1");
    exit(1);
   }
   if(i2>=map2->bloque){
    fprintf(stderr,"ERROR: desborde de ¡ndice, map2");
    exit(1);
   }

   for(i=0;i<map1->patron;i++){
    c=lee_bloque_MAP(map2,i2*map2->t_p_2+i);
    escribe_bloque_MAP(map1,i1*map1->t_p_2+i,c);
    q=lee_registro_bloque_MAP(map2,i2*map2->t_p_2+i);
    escribe_registro_bloque_MAP(map1,i1*map1->t_p_2+i,q);
   }

   return 0;
}

/*
int ejecuta_instruccion(MAP *map, INSTRUCCION_MAP *_instr)
{
   int i;

   if(_instr->i!=NULL)
    for(i=0;i<_instr->n_i;i++) ejecuta_instruccion(map,&(_instr->i[i]));
   else F_MAP(map,_instr->codigo_de_operacion,
                  _instr->D,
                  _instr->M,
                  _instr->dato_patron,
                  _instr->dir_patron
             );
   return 0;
}
*/

int ejecuta_instrucciones(MAP *map, MAP *map_retroceder,
                          int cantidad_de_instrucciones,
                          INSTRUCCION_MAP *_instr,int cont)
{
   int i=cont;

   for(;i<cantidad_de_instrucciones;i++){
    if(i!=cont) copia_palabra_MAP(map_retroceder,map,i,0);
    ejecuta_instruccion(map,&(_instr[i]));
   }

   return 0;
}

