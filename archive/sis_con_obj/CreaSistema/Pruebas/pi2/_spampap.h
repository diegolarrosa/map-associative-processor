/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego Gerardo Larrosa
  Fecha: 11-09-2008
*/
//#include "spampa.h"

/* Contiene una serie de bits */
class DLLIMPORT MapsSerieDeBits{
  private:
   int numBits;          // cantidad de bits
   int comaBits;
   int numPal;           // cantidad de palabras
   int actDcb;           // indica que la serie contiene cifras en dcb, 2 por byte
   int numDcb;           // cantidad de cifras dcb
   int comaDcb;
   unsigned char *serie; // contiene la serie de bits
   int indPalVar;        // indice de la palabra de la variable a leer
   int esAux;
   int signo;            // 0: positivo, 1: negativo
   
   void recet();         // borra y elimina memoria
  
  public:
   MapsSerieDeBits();
   ~MapsSerieDeBits();
   char lee(int pos);// lee un bit en la posición indicada
   void escribe(int pos,char bit);// escribe un bit en la serie
   unsigned char leePal(int pos);// lee una palabra
   void escribePal(int pos,unsigned char byte);// escribe una palabra
   char leeDcb(int pos);// lee una cifra dcb
   void escribeDcb(int pos,char byte);// escribe una cifra dcb
   void cargaActivaDcb(int);
   void activaDcb();
   int devNumBits();
   int devComaBits();
   void cargaComaBits(int);
   int devNumPal();
   int devNumDcb();   
   int devComaDcb();   
   void cargaComaDcb(int);
   void creaDcb(MapsVar);// crea una serie dcb
   void creaBin(MapsVar);// crea una serie binaria
   void cargaIndPalVar(int);// cambia el índice de la palabra a leer
   void escribeCero();// escribe cero en todos los bytes
   void activaAux();
   void cargaSigno(int);
   void imprime();

   MapsSerieDeBits dcb();//convierte de binario a dcb, utiliza la clase MapsVarBin

   // Sobrecarga
   void operator=(const MapsSerieDeBits &);
   void operator=(const MapsVar &);// si activaDcb == 1, crea DCB 
   void operator=(int);
   void operator=(double);
          
};

