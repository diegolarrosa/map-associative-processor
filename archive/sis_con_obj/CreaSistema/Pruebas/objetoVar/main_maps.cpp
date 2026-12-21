/*
  Sistema en c++ para el manejo de la librería "MAPS"

  FECHA: 24-08-2008
  CREADOR: DIEGO GERARDO LARROSA
*/
#include "map/spampa/spampa.cpp"
#include<iostream.h>


class MapsVarPrueba{
  private:
   int nivMax;    //nivel máximo de la variable
   int esAux;     //indicador de variable auxiliar, si es auxiliar se elimina solo con el metodo borraAux()
   int esSubVar;  //indica si es subvariable
   MAP_S_DATO *a; //información de la variable
   MapsDv *d;     //información del nivel de la variable 

  public:
   MapsVarPrueba();    //constructor
   ~MapsVarPrueba();   //destructor
   void activaAux();
   void borraYActivaAux();
   MapsDv devNivel(); //devuelve el nivel de trabajo
   MAP_S_DEFINE_VARIABLE *devDv();
   int devInd(int nivel);//devuelve el indice del nivel indicado  
   void borraAux();
   MAP_S_DATO *devDato();
   int devNivMax();

   //funciones sobrecargadas
   void operator=(MapsVarPrueba &var);
   void operator=(double num);   
   void operator+=(MapsVarPrueba var);
   MapsVarPrueba &operator+(MapsVarPrueba var);
   
   
    
};

MapsVarPrueba::MapsVarPrueba()
{
   printf("\nConstructor ");
   nivMax=0; 
   esAux=0;  
   esSubVar=0;
   a=NULL;
   d=new MapsDv;
}

MapsVarPrueba::~MapsVarPrueba()
{
   printf("\nDestructor esAux:%d ",esAux);
   nivMax=0; 
   esAux=0;  
   esSubVar=0;
   a=NULL;
   d=NULL;
}

void MapsVarPrueba::activaAux()
{
   esAux=1;
}

void MapsVarPrueba::borraYActivaAux()
{

}

MapsDv MapsVarPrueba::devNivel()
{
   return *d; 
}

MAP_S_DEFINE_VARIABLE *MapsVarPrueba::devDv()
{

}

int MapsVarPrueba::devInd(int nivel)
{

}

void MapsVarPrueba::borraAux()
{

}

MAP_S_DATO *MapsVarPrueba::devDato()
{
   return a;
}

int MapsVarPrueba::devNivMax()
{
   return nivMax;
}



   //funciones sobrecargadas
void MapsVarPrueba::operator=(MapsVarPrueba &var)
{
//   var.activaAux();
}

void MapsVarPrueba::operator=(double num)
{

}

void MapsVarPrueba::operator+=(MapsVarPrueba var)
{
//   *this=*this+var;
}

MapsVarPrueba &MapsVarPrueba::operator+(MapsVarPrueba var)
{
   MapsVarPrueba aux;
   
   aux.nivMax=1;
   
   return aux;   
}





void funcion_de_prueba_01()
{
   MapsVarPrueba a,b,c;
   
   a=b+c;
   
   printf("\nnivMax:%d "a.devNivMax);
}



main()
{
   MAPS_inicializa_el_sistema(1<<20);

   funcion_de_prueba_01();
   printf("\nTermina ");
   getchar();

   MAPS_finaliza_el_sistema();
   
   exit(0);
}
