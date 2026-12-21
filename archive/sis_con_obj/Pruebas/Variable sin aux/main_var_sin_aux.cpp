/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego G. Larrosa
  Fecha: 07-10-2008
*/
//#include "map/spampa/spampa.cpp"
#include "map/spampa/spampa.h"
using namespace std;
#include<iostream>







void funcion_de_prueba()
{
   MapsDimension dim;
   MapsDv niv,niv1,niv2;
//   MapsVar a,b,c,q1,q2,q3,i,j,k,l,subQ,aux;
//   MapsVar a_m,a_e,b_m,b_e,c_m,c_e;
   MapsVm a,b,c,q1,q2,q3,i,j,k,l,subQ,aux;
   MapsVm a_m,a_e,b_m,b_e,c_m,c_e;
   MapsAsociativo asoc;
   char let;
   int num,tam_var=64,exponente;
   int cant_de_pal=4,dimens1=4,dimens2=2,dimens_total;
   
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
   //cin>>let;
   let='F';
   if((let=='F')||(let=='f')){
    cout<<"a Flotante"<<endl;
    a.creaFlot(niv);
   }else{
    cout<<"a Fijo"<<endl;
    a.creaFijo(niv);
   }
   cout<<" Segunda Variable"<<endl;
   //cin>>let;
   let='F';
   if((let=='F')||(let=='f')){
    cout<<"b Flotante"<<endl;   
    b.creaFlot(niv);
   }else{
    cout<<"b Fijo"<<endl;
    b.creaFijo(niv);
   }
   cout<<" Tercer Variable"<<endl;
   //cin>>let;
   let='F';
   if((let=='F')||(let=='f')){
    cout<<"c Flotante"<<endl;
    c.creaFlot(niv);
   }else{
    cout<<"c Fijo"<<endl;
    c.creaFijo(niv);
   }
    
   //b.creaFlot(niv);
   //c.creaFlot(niv);
   q1.creaFijoQ(niv);
   q2.creaFijoQ(niv);
   q3.creaFijoQ(niv);
   i.creaFijo(niv,tam_var,0);
   j.creaFijo(niv,tam_var,0);
   //i.creaFijo(niv,tam_var,10);
   //j.creaFijo(niv,tam_var,15);
   k.creaFijo(niv,tam_var,0);
   l.creaFijo(niv,2,0);
   subQ.creaSubQ(k,0);
  
   a_m.creaSubM(a);
   a_e.creaSubE(a);
   b_m.creaSubM(b);
   b_e.creaSubE(b);
   c_m.creaSubM(c);
   c_e.creaSubE(c);
     
   cout<<"Comienza la prueba de todos los métodos y las sobrecargas"<<endl;
   do{
    cout<<"1: Operaciones aritméticas"<<endl;
    cout<<"2: Operaciones en punto fijo"<<endl;
    cout<<"3: Operaciones relacionales"<<endl;
    cout<<"4: Operaciones de copia condicional"<<endl;
    cout<<"5: Operaciones en serie y multidimensional"<<endl;
    cout<<"6: Operaciones asociativas"<<endl;
    cout<<"7: Operaciones compuestas"<<endl;
    cout<<"8: Operaciones trigonométricas"<<endl;
    cout<<"9: Operaciones de conversion en punto fijo"<<endl;
    cout<<"A: Operaciones de entrada y salida por celda"<<endl;
    cin>>let;
    switch(let){
     case '1':
      a=15.0; b=-10.0;
      a.imprime(); b.imprime();
      getchar();
      c=a+b;
      cout<<"a+b"<<endl;
      c.imprime();      
      getchar();
      c=a-b;
      cout<<"a-b"<<endl;
      c.imprime();
      getchar();
      c=a*b;
      cout<<"a*b"<<endl;
      c.imprime();
      getchar();      
      c=a/b;
      cout<<"a/b"<<endl;
      c.imprime();
      getchar();
      break;
      
     case '2': 
      // Punto fijo
      i=6; // 0110 (en base dos)  
      j=3; // 0011 (en base dos)
      i.imprime(); j.imprime();
      getchar();   
      k=i|j;
      cout<<"i|j"<<endl;
      k.imprime();
      getchar();      
      k=i&j;
      cout<<"i&j"<<endl;
      k.imprime();
      getchar();      
      k=i^j;
      cout<<"i^j"<<endl;
      k.imprime();
      getchar();      
      k=~i;
      cout<<"~i"<<endl;
      k.imprime();
      getchar();      
      k=i<<1;
      cout<<"i<<1"<<endl;
      k.imprime();
      getchar();      
      k=i>>1;
      cout<<"i>>1"<<endl;
      k.imprime();
      getchar();      
      k=i; ++k;
      cout<<"++i"<<endl;
      k.imprime();
      getchar();      
      k=i; --k;
      cout<<"--i"<<endl;
      k.imprime();
      getchar();      
      k=i; -k;
      cout<<"-i"<<endl;
      k.imprime();
      getchar();
      break;
      
     case '3':
      // relacionales
      a=-12;b=10;      
      a.imprime(); b.imprime();
      k=a!=b;
      cout<<"a!=B"<<endl;
      k.imprime();
      getchar();      
      k=a<=b;
      cout<<"a<=B"<<endl;
      k.imprime();
      getchar();      
      k=a>=b;
      cout<<"a>=B"<<endl;
      k.imprime();
      getchar();      
      k=a<b;
      cout<<"a<B"<<endl;
      k.imprime();
      getchar();      
      k=a>b;
      cout<<"a>B"<<endl;
      k.imprime();
      getchar();      
      k=(a<b)&&(a!=b);
      cout<<"(a<b)&&(a!=b)"<<endl;
      k.imprime();
      getchar();      
      k=(a<b)||(a!=b);
      cout<<"(a<b)||(a!=b)"<<endl;
      k.imprime();
      getchar();
      break;

     case '4':      
      // copia condicional
      a=15.4;b=15.2;
      a.imprime(); b.imprime();      
      c=0;
      c(a<b,b);
      cout<<"c(a<b,b)"<<endl;
      c.imprime();
      getchar();
      c=0; c(a>b,b);
      cout<<"c(a>b,b)"<<endl;
      c.imprime();
      getchar();
      break;

     case '5':      
      // manejo en serie y multidimensional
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
      getchar();

      a.cambiaNiv(0);
      b.cambiaNiv(0);
      //c.cambiaNiv(0);
      a.cambiaMInd(2);
      b.cambiaMInd(3);
      //c.cambiaMInd(1);
      c=3;
      c.cambiaMInd(1);
      c=a+b;
      cout<<"a+b, a posicion 2, b posicion 3, c posicion 1"<<endl;   
      c.imprime();
      getchar();
      break;
      
     case '6':
      // manejo asociativo
      cout<<" Manejo asociativo"<<endl;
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
      getchar();
      c=36.2;
      asoc=b>c;
      num=asoc.devCantResult();
      cout<<"(b>40), cantidad de resultados: "<<num<<endl;      
      for(int m=0;m<num;m++,++asoc){
       cout<<" "<<asoc.lee(b);
      }
      getchar();      
      asoc=0;
      num=asoc.devCantResult();
      for(int m=0;m<num;m++,++asoc){
       cout<<" "<<asoc.lee(b);
       if(asoc.esUltimo()) break;
      }
      getchar();      
      asoc=2;
      --asoc;
      --asoc;
      num=asoc.devCantResult();
      for(int m=0;m<num;m++,++asoc){
       cout<<" "<<asoc.lee(b);
       if(asoc.esUltimo()) break;
      }
      getchar();      
      break;
     
     case '7':
      cout<<"\nComienzo potencia ..."<<endl;
      //a=8;
      a=11131.2311;
      b=2.78;      
      printf("\na:%f, b:%f",a.lee(0),b.lee(0));
      c=a.pow(b);
      printf("\n a^b=c:%f ",c.lee(0));
      cout<<"\n..Termina potencia"<<endl;
      //getchar();           
      cout<<"\n\nComienzo logaritmo de base 2 ..."<<endl;
      a=0.0155;
      printf("\na:%f ",a.lee(0));      
      c=a.log2();
      printf("\nc:%f ",c.lee(0));
      cout<<"\n..Termina logaritmo en base 2"<<endl;
      cout<<"\n\nComienzo logaritmo de base x ..."<<endl;
      b=2;
      printf("\na:%f, b:%f ",a.lee(0),b.lee(0));      
      c=a.logx(b);
      printf("\nc:%f\n",c.lee(0));
      cout<<"\n..Termina logaritmo en base x"<<endl;
      cout<<"\n\nComienzo logaritmo natural ..."<<endl;
      b=15.36;
      printf("\nb:%f ",b.lee(0));      
      c=b.ln();
      printf("\nc:%f ",c.lee(0));
      cout<<"\n..Termina logaritmo natural"<<endl;
      getchar();           
      a.imprime();
      b.imprime();
      c.imprime();
      getchar();
      break;
      
     case '8':
      cout<<"\nComienzo sin() ..."<<endl;
      a=19;
      printf("\na:%f ",a.lee(0));      
      c=a.sin();
      printf("\nsin: %3.20f",c.lee(0));
      break;

     case '9':      
      {
//       MapsVar i2,j2,k2;
       MapsVm i2,j2,k2;
      
       i2.creaFijo(niv,1,0);
       j2.creaFijo(niv,2,1);
       k2.creaFijo(niv,8,4);
      
       i=1;
       i2=i;
       j2=i;
       k2=i;
       j=i2;
       printf("\ni:%f, i2:%f, j2:%f, k2:%f, j:%f",i.lee(0),i2.lee(0),j2.lee(0),k2.lee(0),j.lee(0));
       k2=-5;
       j=k2;
       printf("\nk2:%f, j:%f",k2.lee(0),j.lee(0));
       j2=-1;
       j=j2;
       printf("\nk2:%f, j:%f",j2.lee(0),j.lee(0));
       printf("\n");
      }
      break;

     case 'A':
     case 'a':
      {
       MapsEspc espc;
       a=15.62;
       b=12.3;
       for(int m=0;m<cant_de_pal;m++)
        for(int n=0;n<dimens_total;n++){
         a.cambiaMInd(n);
         a.escribe(m,n/10.0+m);
        }
       a=-7.25; 

       espc=a;
       
       for(int m=0;m<20;m++) espc.escribe(m,-10.2+m);
       printf("\n");
       for(int m=0;m<32;m++) printf("%3.3f, ",espc.lee(m));
       
       b=espc;
       
       b.imprime();
       getchar();
       getchar();
      }
      printf("\n");
      break;

     default:;  
    }
    a.cambiaNiv(2);
    b.cambiaNiv(2);
   }while((let!='s')&&(let!='S'));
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
