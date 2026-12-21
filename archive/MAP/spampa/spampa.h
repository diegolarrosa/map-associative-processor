/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego Gerardo Larrosa
  Fecha: 24-08-2008
*/

#include "map/dll.h"
#include "map/spampa_def.h"
/* configuraci¢n hardware */
//#include "map/conf/cmap.h"
/* librería básica */
//#include "map/maperr.h"
//#include "map/map_s.h"
//#include "map/laux/f_mvcpp.h"

DLLIMPORT int MAPS_inicializa_el_sistema(int tam);
DLLIMPORT int MAPS_finaliza_el_sistema();

/* SISTEMA EN C++
*/

//class MapsVarDoble;
class MapsEspc;
class MapsDv;
class MapsIndice;
class MapsVm;
class MapsVmBin;

class DLLIMPORT MapsGuardaFijo{
  private:
   int carga;//indica si esta cargado o no, carga == 0 -> vacio
   int nivel;
   int tam;
   MAP_S_DATO *a;

  public:
   MapsGuardaFijo();
   int devCarga();
   int encuentraVar(int _nivel);
   int encuentraVar(int _tam,int _nivel);
   MAP_S_DATO *generaVar();
   void cargaVar(MAP_S_DATO *_a);
};

class DLLIMPORT MapsGuardaFlot{
  private:
   int carga;//indica si esta cargado o no, carga == 0 -> vacio
   int nivel;
   int tamM,tamE;
   MAP_S_DATO *a;
   
  public:
   MapsGuardaFlot();
   int devCarga();
   int encuentraVarFlot(int exp,int _nivel);
   int encuentraVarFlot(int mant,int exp,int _nivel);
   MAP_S_DATO *generaVar();
   void cargaVar(MAP_S_DATO *_a);

};

class DLLIMPORT MapsCacheDeVariables{
  private:
   int tamVar;
   int cfnN;                   //tamaño de cfn
   int *cfn;                   //configuración de niveles, en forma variable
   int **cfnCont;              //contador de configuración de niveles, por niveles  (cfnCont[nivel][])
   int cfnHorizontal;
   int cfnVertical;   
   int tamVFijo;               //tamaño del arreglo, a menor tamaño mas agil y rápido, a mayor tamaño mas flexible y lento
   int tamVFlot;
   int tamVFijoQ;
   int tamVFijoMenor;
   int tamVFlotMenor;
   //contadores de salidas
   int maxFree;                //tope para contFree
   int minCont;                //el mínimo valor de cada contador para no vaciar su bufer
   int contFree;               //contador de salidas realizadas por: freeVAr();
   int contVFijo;              //indica la cantidad de salidas, del respectivo buff
   int contVFlot;
   int contVFijoQ;
   int contVFijoMenor;
   int contVFlotMenor;
   //bufers
   MapsGuardaFijo *vFijo;      //arreglo de variables en punto fijo de mayor tamaño
   MapsGuardaFlot *vFlot;      //arreglo de variables en coma flotante de mayor tamaño
   MapsGuardaFijo *vFijoQ;     //arreglo de variables de 1 bit
   MapsGuardaFijo *vFijoMenor; //arreglo de variables de un tamaño menor al máximo
   MapsGuardaFlot *vFlotMenor; //
   //estadísticas de entrada y salida
   int contEntrada,
       //contSalida,
       contEEfectiva//,
       //contSEfectiva
       ;
   int maxEstadistica;
   int contEstadistica;
   int *estadistica1;
   int *estadistica2;
   int activaEstadistica;
   
   MapsGuardaFijo *buscaEnCacheFijo(int tam,int nivel);
   MapsGuardaFlot *buscaEnCacheFlot(int mant,int exp,int nivel);
   void cargaEnCacheFijo(MAP_S_DATO *a,int tam);
   void cargaEnCacheFlot(MAP_S_DATO *a,int mant);   
   void errorIndCfn();
   void liberaTotalBuff();
   void liberaParcialBuff();
   void freeVarEfectivoFinal(MAP_S_DATO *a);
   void _freeVarEfectivoFinal(MAP_S_DATO *a);
   void freeVarEfectivo(MAP_S_DATO *a);
   void actualizaEstadistica();

  public:
   MapsCacheDeVariables();
   ~MapsCacheDeVariables();
   void cargaTamVar(int _tamVar);
   int devTamVar();
   void cargaCfnN(int _cfnN);
   void cargaCfn(int *);
   void cargaCfnCont(int **);
   void cargaCfnHorizontal(int);
   void cargaCfnVertical(int);
   
   void imprimeCfn();

   MAP_S_DATO *buscaVarFijo(MAP_S_DEFINE_VARIABLE *dv,int tam,int coma);
   MAP_S_DATO *buscaVarFlot(MAP_S_DEFINE_VARIABLE *dv,int mant,int exp);

   void freeVar(MAP_S_DATO *a);
   
   //estadísticas
   void cargaMaxEstadistica(int);
   void creaEstadistica();//asigna la memoria
   int *devEstadistica1();
   int *devEstadistica2();
   int devMaxEstadistica();
   void cargaActivaEstadistica(int);

};

class DLLIMPORT MapsDimension{
  private:
   int cont;                   //contador de configuración de niveles  
   int nivelBasico;            //es la primera dimension
                               //es 1 por defecto, de lo contrario se limita el ultimo nivel
   int *niveles;               //arreglo para configurar los niveles
   MAP_S_DEFINE_VARIABLE *dv;  //arreglo de niveles
   int numPal;                 //cantidad de palabras o elementos (por defecto es 1)
   int tamVar;                 //tamaño en bits de las variables (por defecto es 32)
   int separacion;             //tamaño de la separación (por defecto es 2)
   int indicaDimAct;           //construido==1, de lo contrario toma el valor 0
   MapsCacheDeVariables cache; //definición rápida de variables
   
   void errorTamVar();
   void errorCrea();

  public:
   MapsDimension();            //constructor
   ~MapsDimension();           //destructor
   void cambiaNivelBasico(int _nivelBasico);
   void creaNivel(int tam_nivel); //crea un nivel
   void cargaNumPal(int _numPal);
   void cargaTamVar(int _tamVar);
   void cargaSeparacion(int _separacion);
   void creaBloque();
   void creaBloque(int num_pal, int tam_var, int _separacion); //crea el bloque de trabajo
   MapsDv devNivel(int nivel); //devuelve un indicador de nivel    
   MapsDv devNivel(); //devuelve un indicador de nivel  
   void buscaErrorTamVar(int tam);   
   int *devPIndicaDimAct();//devuelve el puntero que apunta a indicaDimAct  
   int devTamVar();
   MapsCacheDeVariables *devPCache();
   int devCont();
   
   void comienzaEstadistica();
   void finalizaEstadistica();
   int *devEstadistica1();
   int *devEstadistica2();
   //funciones sobrecargadas
   void operator[](int);
};

class DLLIMPORT MapsDv{
  public:
   MapsCacheDeVariables *cache;
  
  private:
   int niv;                    //nivel que representa
   int n_niveles;              //cantidad de niveles
   MAP_S_DEFINE_VARIABLE *dv;  //arreglo de niveles
   int *indicaDimAct;          //indica si no fue destruido el objeto MapsDimension
                               //para poder destruir la variable
   int *aiSel;                 //puntero a los índices de una variable

  public:
   MapsDv();                   //constructor
   ~MapsDv();                  //destructor
   void cargaNiv(int _niv);
   void cargaDatos(int _niv,int _n_niveles,MAP_S_DEFINE_VARIABLE *_dv,int *_indicaDimAct,MapsCacheDeVariables *_cache);
   MapsDv devNivel(int nivel); //devuelve un indicador de nivel
   int devNiv();
   int devTamNiv(int nivel);
   int devTamNiv();
   int devCantPalabras();
   MAP_S_DEFINE_VARIABLE *devDv();
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *devEp(int _niv);
   int devVIndicaDimAct();//devuelve el valor del puntero, si es NULL devuelve cero
   void activaNiv();           //activa el nivel para trabajar en paralelo
   void desactivaNiv();        //nivel para trabajar en serie
   void imprime();
   void cargaAiSel(int *);
   int *devAiSel();

   //funciones sobrecargadas
   void operator=(int num);
   MapsDv operator+(int num);
   MapsDv operator-(int num);
   void operator++();
   void operator--();
   
};

class DLLIMPORT MapsVar{
  private:
   int nivMax;    //nivel máximo de la variable
   int esAux;     //indicador de variable auxiliar, si es auxiliar se elimina solo con el metodo borraAux()
   int esSubVar;  //indica si es subvariable
   MAP_S_DATO *a; //información de la variable
   MapsDv *d;     //información del nivel de la variable 
   
   void creaCopia2(const MapsVar &var); // sirve solo cuando la variable ya esta creada
   void errorSoloFijo();
   void errorSoloFlot();
   void errorCrea();
   void sinAndCos(MapsVar *sr,MapsVar *cr);
   void quitaRot(const MapsVar &escala);
   MapsVar escalaSinAndCos(const MapsVar &escala,MapsVar *sen,MapsVar *cos);   
   MapsVar devExpDcbFlot();// devuelve el exponente para el cálculo de DCB, lo transforma en punto flotante
   void errorRecet();// no se permite recetear a una variable auxiliar
   void recetMInd();// pone cero en todos los indices
   void copiaMInd(int *);
   //void creaVarFijo(MAP_S_DEFINE_VARIABLE *dv,int tam, int coma);
   //void creaVarFlot(MAP_S_DEFINE_VARIABLE *dv,int mant, int exp);
   //void freeVar();
  public:     
   MapsVar();    //constructor
   //MapsVar(const MapsVar &var); //constructor de copia
   MapsVar(const MapsVar &var,int noCopia); //constructor de copia
   MapsVar(MapsVar *var,MapsVar *var2,int noCopia); //constructor de copia
   ~MapsVar();   //destructor
   void recet();// deja una variable lista para darle formato
   void activaAux();
   void borraYActivaAux();
   void cargaDatos(int _nivMax,MAP_S_DATO *_a,MapsDv _d);
   MapsDv devNivel(); //devuelve el nivel de trabajo
   MAP_S_DEFINE_VARIABLE *devDv();
   void cambiaNiv(int nivel);  //cambia el nivel de trabajo
   void cambiaNivMax();  //cambia el nivel de trabajo, el maximo
   void cambiaNiv(MapsDv);  //cambia el nivel de trabajo
   void cambiaInd(int nivel,int ind);  //cambia el índice de un nivel
   void cambiaInd(MapsDv,int ind);  //cambia el índice de un nivel
   void cambiaInd(int ind);  //cambia el índice del nivel que se encuentra la variable
   int devInd(int nivel);//devuelve el indice del nivel indicado  
   void cambiaMInd(long long int ind);  //cambia índices multidimensionalmente  
   void copiaMInd(const MapsVar &var);  //copia indices  
   void creaSubM(const MapsVar &var); //crea una sub variable, mantisa
   void creaSubE(const MapsVar &var); //crea una sub variable, exponente
   void creaSubQ(const MapsVar &var,int pos); //crea una sub variable de un bit, obtenida de la mantisa
   void creaSubQE(const MapsVar &var,int pos); //crea una sub variable de un bit, obtenida del exponente
   void creaFijo(int _nivMax,MapsDv _d,int tam, int coma); //crea una variable en coma fija y en complemento a dos
   void creaFlot(int _nivMax,MapsDv _d,int mant, int exp); //crea una variavle en coma flotante
   void creaFijo(MapsDv _d,int tam, int coma); //crea una variable en coma fija y en complemento a dos
   void creaFlot(MapsDv _d,int mant, int exp); //crea una variavle en coma flotante
   void creaFijo(MapsDv _d); //crea una variable en coma fija y en complemento a dos
   void creaFlot(MapsDv _d); //crea una variavle en coma flotante
   void creaFijoQ(MapsDv _d);//variable un punto fijo de 1 bit
   void creaFijo(int _nivMax,MapsDv _d); //crea una variable en coma fija y en complemento a dos
   void creaFlot(int _nivMax,MapsDv _d); //crea una variavle en coma flotante
   void creaFijoQ(int _nivMax,MapsDv _d);//variable un punto fijo de 1 bit
   void creaCopia(const MapsVar &var,int noCopia); // si noCopia==1 solamente copia el formato y no el contenido
   void creaCopia(const MapsVar &var);
   void copiaContenido(const MapsVar &var);
   void copiaFormato(const MapsVar &var);
   void copiaFormatoFlot(const MapsVar &var);// copia formato si var es flotante, si no crea formato flotante
   void copiaFormatoFijo(const MapsVar &var);// copia formato fijo, si no crea fijo
   void borraAux();
   void imprime();
   void imprimeInt();
   void imprimeFlot();
   void imprimeDcb();
   MAP_S_DATO *devDato();
   void cambiaComa(int);// cambia la posición de la coma de la variable
   void soloFlot();// solamente puede ser una variable en coma flotante, de lo contrario marca error
   void soloFlot(const MapsVar &var);
   void soloFijo();
   void soloFijo(const MapsVar &var);
   int devNivMax();
   int esFlot();// devuelve 1 si es flotante, 0 si es fijo
   int devTamMant();// devuelve tamaño de mantisa
   int devTamExp();// devuelve tamaño del exponente
   int devComa();// devuelve la coma
   int esSr();// devuelve 1 si sr está activado
   int esSrb();// devuelve 1 si sr o srb está activado
   int esQ();// devuelve 1 si es fijo y de un bit

   MapsVar devMantDcb();// devuelve la mantisa para el cálculo de DCB, lo transforma en punto fijo
   MapsVar devExpDcb();// devuelve el exponente para el cálculo de DCB, lo transforma en punto fijo
   void devMantYExpDcb(MapsVar *mant,MapsVar *exp);
   
   void ifCopy(MapsVar q,MapsVar var);// copia si q es uno por cada elemento
   void ifNotCopy(MapsVar q,MapsVar var);// copia si q es cero por cada elemento
   double lee(int ind);// lee un elemento en serie
   void escribe(int ind,double num);// escribe un elemento en serie

   void asignaUno();// escribe 1, para que quede normalizado
   MapsVar isPositive();// si es positivo o cero
   MapsVar isNegative();// si es negativo
   MapsVar isZero();// si es cero
   MapsVar abs();// devuelve el valor absoluto
   void normaliza();// normaliza   
  
   MapsVar sqrt();// raiz cuadrada
   MapsVar logInt2();// logaritmo en base dos de un entero
   MapsVar log2();// logaritmo en base dos
   MapsVar ln();// logaritmo natural
   MapsVar logx(MapsVar base);// logaritmo 
   MapsVar pow(MapsVar var);// potencia        
   MapsVar powInt(MapsVar var);// potencia, var es entero       
   MapsVar pow2();        
   MapsVar pow10();         
   MapsVar sin();         
   MapsVar cos();         
   MapsVar tan();         
   
   //funciones sobrecargadas
   void operator=(MapsVar var);
   void operator+=(const MapsVar &var);
   void operator-=(const MapsVar &var);
   void operator*=(const MapsVar &var);
   void operator/=(const MapsVar &var);
   void operator%=(const MapsVar &var);
   void operator<<=(int num);
   void operator>>=(int num);
   void operator&=(const MapsVar &var);
   void operator|=(const MapsVar &var);
   void operator^=(const MapsVar &var);

   void operator=(double num);
   
   MapsVar operator+(MapsVar var);
   MapsVar operator-(MapsVar var);
   MapsVar operator*(MapsVar var);
   MapsVar operator/(MapsVar var);
   MapsVar operator%(const MapsVar &var);
   
   void operator++();//no retorna un objeto, para no generar variables que no se puedan eliminar
   void operator--();
   MapsVar operator-();
   
   MapsVar operator~();   
   MapsVar operator<<(int num);
   MapsVar operator>>(int num);
   MapsVar operator|(const MapsVar &var);
   MapsVar operator&(const MapsVar &var);
   MapsVar operator^(const MapsVar &var);

   MapsVar operator!();
   MapsVar operator&&(const MapsVar &var);
   MapsVar operator||(const MapsVar &var);
   MapsVar operator==(MapsVar var);
   MapsVar operator!=(MapsVar var);
   MapsVar operator<=(MapsVar var);
   MapsVar operator>=(MapsVar var);
   MapsVar operator<(MapsVar var);
   MapsVar operator>(MapsVar var);
   
   void operator()(MapsVar q,const MapsVar &var);// si q es uno copia
   //double operator[](int indElem);// lee un elemento en serie
   //void operator()(int indElem,double num);// escribe un elemento en serie 
   //void operator,(int ind);

   void operator=(MapsEspc);       
   void operator=(MapsDv);       
   void operator=(MapsIndice);
//   void operator=(MapsVarDoble &);
};


class DLLIMPORT MapsAsociativo{
  private:
   MAP_S_ASOCIATIVO *aso;
   int activaCompleta;                //búsqueda completa
   int activaCaso;                    //por caso
   int activaMax;                     //limita la busqueda
   int max;                           //límite de casos
   int bitComp;                       //bit a comparar
   int caso;                          //copia el caso de aso
   int cantResult;                    //cantidad de resultados de la busqueda
   int cont;                          //contador de la pila de índices
   
   void cargaCaso();
   
  public:
   MapsAsociativo();
   ~MapsAsociativo();
   void busqueda(MapsVar);// metodo principal
   void cargaActComp(int);
   void cargaActCaso(int);
   void cargaActMax(int);
   void cargaMax(int);
   void cargaBitComp(int);
   int devCantResult();// devuelve la cantidad de resultados
   void cambiaInd(MapsVar var);//cambia los índices de la variable
   double lee(MapsVar var);//obtiene el valor de la variable del índice asociativo 'actual'
   int esUltimo();//indica si es el último elemento

   void busqueda(MapsVm);// metodo principal
   void cambiaInd(MapsVm &);//cambia los índices de la variable
   double lee(MapsVm &);//obtiene el valor de la variable del índice asociativo 'actual'

   // Sobrecarga
   void operator=(const MapsAsociativo &);
   void operator=(MapsVar);// metodo principal sobrecargado   
   void operator=(const MapsVm &);// metodo principal sobrecargado   
   void operator=(int);// pone el índice en la posición indicada(=0 es rápida, las demas son lentas)   
   void operator++(); //pasa al siguiente elemento de la pila
   void operator--(); //pasa al elemento anterior de la pila
   //void operator+(int); //incrementa varios elementos de la pila
   //void operator-(int); //retrocede varios elementos de la pila
   //MapsAsociativo operator+(const MapsAsociativo &); //junta los dos casos (método rápido)
   //MapsAsociativo operator-(const MapsAsociativo &asoc); //quita los casos de asoc (método lento)
   //MapsAsociativo operator|(const MapsAsociativo &asoc); //union (método lento)
   //MapsAsociativo operator&(const MapsAsociativo &asoc); //interseccion (método lento)
};

class DLLIMPORT MapsEspc{
  private:
   MAP *map;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;

   unsigned int dirDato;
   // indice de palabra
   int          tamIndice;
   int          despIndice;// desplazamiento para el indice
   unsigned int mascIndice;// mascara para quitar indice
   unsigned int mascIndice2;// ~mascIndice
   //unsigned int indice;
   // indice de celda
   int          tamIncDir;
   int          despIncDir;// desplazamiento para obtener inc_dir
   unsigned int mascIncDir;// mascara para quitar incDir   
   unsigned int mascIncDir2;// ~mascIncDir   
   //unsigned int incDir;   
   // indices de niveles
   int          *activaNivel;// indica si el nivel esta activo para seleccionar en paralelo
   int          *tamSpcDir;
   int          *despSpcDir;// desplazamiento para obtener spcDir, diferencia
   int          *despSpcDirComp;// desplazamiento completo para obtener spcDir
   unsigned int *mascSpcDir;// mascara para quitar spcDir
   unsigned int *mascSpcDir2;// ~*mascSpcDir
   unsigned int spcDir;

   unsigned int dir;       // dir=dirDato|incDir|spcDir|indice
   
   int esAux;
   int actDir;// indica si las direcciones fueron calculadas
   int actPos;// activa la busqueda de pos, es uno una sola vez
   int pos;
   int esFlot;
   int tamMant;
   int coma;
   MapsDv d;
   int celdasMant;
   int celdasExp;
   int nPal;// cantidad de palabras
   int nEle;// cantidad de elementos de cada palabra
   int nEleTotal;// cantidad total de elementos: nPal * nEle
   unsigned char **mant;
   unsigned char **exp;
   
   void recet();//limpia
   void operator=(MapsEspc *);
   void transformaDeFlotante64(double numero,long long int *n64,int tam,int *n32,int tam_e);
   void transformaDeFlotante32(double numero,int *n32,int tam,int *e32,int tam_e);
   double transformaAFlotante64(unsigned long long int n64,int tam,unsigned int n32,int tam_e);
   float transformaAFlotante32(unsigned int n32,int tam,unsigned int e32,int tam_e);
   void errorInicializa();
   void errorFormato();
   
  public:
   MapsEspc();
   ~MapsEspc();
   int devNPal();
   int devNEle();
   void comienzoLectura(MapsVar);
   void finLectura(MapsVar);
   void comienzoEscritura(MapsVar);
   void finEscritura(MapsVar);
   void calculaDir(MapsVar *);
   void creaMemoria(MapsVar *);
   void cambiaIndPal(int);//cambia indice de palabra
   void cambiaIndCel(int);//cambia indice de celda
   void cambiaIndNiv(int nivel,int ind);// cambia indice de un nivel
   void cambiaMIndNiv(int);//cambia los índices de todos los niveles
   void leeInterno(int ind);// lee un conjunto de celdas, correspondiente a la mantisa y al exponente
   void escribeInterno(int ind);// escribe un conjunto de celdas
   double lee(int ind);
   void escribe(int ind,double);
   //void ordenaSalida(int nCeldas);// ordena para leer celdas, nCeldas: numero de celdas a ordenar
   //void ordenaEntrada(int nCeldas);// ordena una vez escritas las celdas, nCeldas: numero de celdas a ordenar
   void activaAux();
   void comparaFormato(MapsVar *);

   void comienzoLectura(MapsVm &);
   void finLectura(MapsVm &);
   void comienzoEscritura(MapsVm &);
   void finEscritura(MapsVm &);
   //void calculaDir(MapsVm *);
   //void creaMemoria(MapsVm *);
   //void comparaFormato(MapsVm *);
   
   //Sobrecarga
   void operator=(MapsEspc);//elimina el anterior y copia el nuevo
   void operator=(MapsVar);// lee todos los valores de la variable   
   void operator=(MapsVm &);// lee todos los valores de la variable   
};

class DLLIMPORT MapsIndice{
  private:
   int nivMax;//cantidad máxima de indices
   int *indices;// arreglo de indices
   MapsDv nivel;
   
   void recet();//borra los indices y la memoria asignada

  public:
   MapsIndice();
   ~MapsIndice();

   void cambiaInd(int nivel,int ind);  //cambia el índice de un nivel
   void cambiaInd(MapsDv &,int ind);  //cambia el índice de un nivel
   int devInd(int nivel);//devuelve el indice del nivel indicado  
   int devInd(MapsDv &);//devuelve el indice del nivel indicado  
   void cambiaMInd(int ind);  //cambia índices multidimensionalmente  
   void copiaMInd(MapsVar var);  //copia indices  
   void copiaMInd(MapsVm &var);  //copia indices  
   void copiaMInd(MapsVmBin &var);  //copia indices  
   MapsDv devNivel();
   int devTamNiv(int nivel);
   int devNivMax();
   void activaAux();
   
   // Sobrecarga
   void operator=(MapsVar var);// copia los índices 
   void operator=(MapsVm &var);// copia los índices 
   void operator=(MapsVmBin &var);// copia los índices 
};

class DLLIMPORT MapsDimensionBin: public MapsDimension{
  private:
   int elementos;//cantidad total de elementos
   int niveles;//cantidad de niveles
   
   void errorCont();
  
  public:
   MapsDimensionBin();
   int devElementos();
   int devNiveles();
   void cargaElementos(int);//carga la cantidad de elementos binarios
   virtual void creaBloque();
   virtual void creaBloque(int num_pal, int tam_var, int _separacion); //crea el bloque de trabajo
   void creaBloqueBinario(int);
   
};

class DLLIMPORT MapsVarBin: public MapsVar{
  private:
   int elem;//cantidad total de elementos
   int niveles;//cantidad de niveles
   
   void calculaDatos();// calcula elementos y niveles
   void errorNoEsBinario();
     
  public:
   MapsVarBin();
   int devElem();
   int devNiveles();  
   virtual void creaSubM(const MapsVar &var); 
   virtual void creaSubE(const MapsVar &var); 
   virtual void creaSubQ(const MapsVar &var,int pos); 
   virtual void creaSubQE(const MapsVar &var,int pos); 
   virtual void creaFijo(MapsDv _d,int tam, int coma);
   virtual void creaFlot(MapsDv _d,int mant, int exp);
   virtual void creaFijo(MapsDv _d);
   virtual void creaFlot(MapsDv _d);
   virtual void creaFijoQ(MapsDv _d);

   void cargaIndices();// Copia una serie de indices (0,1,2,3,4,...)
   MapsVarBin desplazaIzq();// Desplaza un elemento a la izquierda
   MapsVarBin desplazaDer();// Desplaza un elemento a la derecha

   // Sobrecarga
   //void operator=(MapsVarBin var);
   void operator=(const MapsVar &);
   void operator=(double num);
   void operator=(const MapsEspc &);       
   void operator=(const MapsDv &);       
   void operator=(const MapsIndice &);
      
};

/* Objeto para manejar variables multidimensionales 
*/
class DLLIMPORT MapsVm{
  private:
   MapsVar vm;

  public:
   MapsVar *devVm();

  public:
   MapsVm();
   MapsVm(const MapsVm &var);
   ~MapsVm();
   MapsDv devNivel();
   void cambiaNiv(int nivel);
   void cambiaNivMax();
   void cambiaNiv(const MapsDv &);
   void cambiaInd(int nivel,int ind);
   void cambiaInd(const MapsDv &,int ind);
   void cambiaInd(int ind);
   int devInd(int nivel);
   void cambiaMInd(int ind);
   void copiaMInd(const MapsVm &var);
   void creaSubM(const MapsVm &var);
   void creaSubE(const MapsVm &var);
   void creaSubQ(const MapsVm &var,int pos);
   void creaSubQE(const MapsVm &var,int pos);
   void creaFijo(const MapsDv &_d,int tam, int coma);
   void creaFlot(const MapsDv &_d,int mant, int exp);
   void creaFijo(const MapsDv &_d);
   void creaFlot(const MapsDv &_d);
   void creaFijoQ(const MapsDv &_d);
   void creaFijo(int _nivMax,const MapsDv &_d,int tam, int coma);
   void creaFlot(int _nivMax,const MapsDv &_d,int mant, int exp);
   void creaFijo(int _nivMax,const MapsDv &_d);
   void creaFlot(int _nivMax,const MapsDv &_d);
   void creaFijoQ(int _nivMax,const MapsDv &_d);
   void creaCopia(const MapsVm &var);
   void copiaContenido(const MapsVm &var);
   void copiaFormato(const MapsVm &var);
   void copiaFormatoFlot(const MapsVm &var);
   void copiaFormatoFijo(const MapsVm &var);
   void imprime();
   void imprimeInt();
   void imprimeDcb();
   MAP_S_DATO *devDato();
   void cambiaComa(int);
   void soloFlot();
   void soloFlot(const MapsVm &var);
   void soloFijo();
   void soloFijo(const MapsVm &var);
   int devNivMax();
   int esFlot();
   int devTamMant();
   int devTamExp();
   int devComa();
   int esSr();
   int esSrb();
   int esQ();

   void ifCopy(const MapsVm &q,const MapsVm &var);
   void ifNotCopy(const MapsVm &q,const MapsVm &var);
   double lee(int ind);
   void escribe(int ind,double num);

   void asignaUno();
   MapsVm isPositive();
   MapsVm isNegative();
   MapsVm isZero();
   MapsVm abs();
   void normaliza();
  
   MapsVm sqrt();
   MapsVm logInt2();
   MapsVm log2();
   MapsVm ln();
   MapsVm logx(const MapsVm &base);
   MapsVm pow(const MapsVm &var);
   MapsVm powInt(const MapsVm &var);
   MapsVm pow2();        
   MapsVm pow10();         
   MapsVm sin();         
   MapsVm cos();         
   MapsVm tan();         
   
   //funciones sobrecargadas
   void operator=(const MapsVm &var);
   void operator+=(const MapsVm &var);
   void operator-=(const MapsVm &var);
   void operator*=(const MapsVm &var);
   void operator/=(const MapsVm &var);
   void operator%=(const MapsVm &var);
   void operator<<=(int num);
   void operator>>=(int num);
   void operator&=(const MapsVm &var);
   void operator|=(const MapsVm &var);
   void operator^=(const MapsVm &var);

   void operator=(double num);
   
   MapsVm operator+(const MapsVm &var);
   MapsVm operator-(const MapsVm &var);
   MapsVm operator*(const MapsVm &var);
   MapsVm operator/(const MapsVm &var);
   MapsVm operator%(const MapsVm &var);
   
   void operator++();
   void operator--();
   MapsVm operator-();
   
   MapsVm operator~();   
   MapsVm operator<<(int num);
   MapsVm operator>>(int num);
   MapsVm operator|(const MapsVm &var);
   MapsVm operator&(const MapsVm &var);
   MapsVm operator^(const MapsVm &var);

   MapsVm operator!();
   MapsVm operator&&(const MapsVm &var);
   MapsVm operator||(const MapsVm &var);
   MapsVm operator==(const MapsVm &var);
   MapsVm operator!=(const MapsVm &var);
   MapsVm operator<=(const MapsVm &var);
   MapsVm operator>=(const MapsVm &var);
   MapsVm operator<(const MapsVm &var);
   MapsVm operator>(const MapsVm &var);
   
   void operator()(const MapsVm &q,const MapsVm &var);

   void operator=(const MapsEspc &);       
   void operator=(const MapsDv &);       
   void operator=(const MapsIndice &);

};

/* Variables multidimensionales binarias, sin el manejo de variables auxiliares */
class DLLIMPORT MapsVmBin{
  private:
   MapsVarBin vm;

  public:
   MapsVarBin *devVmBin();

  public:
   MapsVmBin();
   MapsVmBin(const MapsVmBin &var);
   ~MapsVmBin();
   MapsDv devNivel();
   void cambiaNiv(int nivel);
   void cambiaNivMax();
   void cambiaNiv(const MapsDv &);
   void cambiaInd(int nivel,int ind);
   void cambiaInd(const MapsDv &,int ind);
   void cambiaInd(int ind);
   int devInd(int nivel);
   void cambiaMInd(int ind);
   void copiaMInd(const MapsVmBin &var);
   void creaSubM(const MapsVmBin &var);
   void creaSubE(const MapsVmBin &var);
   void creaSubQ(const MapsVmBin &var,int pos);
   void creaSubQE(const MapsVmBin &var,int pos);
   void creaFijo(const MapsDv &_d,int tam, int coma);
   void creaFlot(const MapsDv &_d,int mant, int exp);
   void creaFijo(const MapsDv &_d);
   void creaFlot(const MapsDv &_d);
   void creaFijoQ(const MapsDv &_d);
   //void creaFijo(int _nivMax,const MapsDv &_d,int tam, int coma);
   //void creaFlot(int _nivMax,const MapsDv &_d,int mant, int exp);
   //void creaFijo(int _nivMax,const MapsDv &_d);
   //void creaFlot(int _nivMax,const MapsDv &_d);
   //void creaFijoQ(int _nivMax,const MapsDv &_d);
   void creaCopia(const MapsVmBin &var);
   void copiaContenido(const MapsVmBin &var);
   void copiaFormato(const MapsVmBin &var);
   void copiaFormatoFlot(const MapsVmBin &var);
   void copiaFormatoFijo(const MapsVmBin &var);
   void imprime();
   void imprimeInt();
   void imprimeDcb();
   MAP_S_DATO *devDato();
   void cambiaComa(int);
   void soloFlot();
   void soloFlot(const MapsVmBin &var);
   void soloFijo();
   void soloFijo(const MapsVmBin &var);
   int devNivMax();
   int esFlot();
   int devTamMant();
   int devTamExp();
   int devComa();
   int esSr();
   int esSrb();
   int esQ();

   void ifCopy(const MapsVmBin &q,const MapsVmBin &var);
   void ifNotCopy(const MapsVmBin &q,const MapsVmBin &var);
   double lee(int ind);
   void escribe(int ind,double num);

   void asignaUno();
   MapsVmBin isPositive();
   MapsVmBin isNegative();
   MapsVmBin isZero();
   MapsVmBin abs();
   void normaliza();
  
   MapsVmBin sqrt();
   MapsVmBin logInt2();
   MapsVmBin log2();
   MapsVmBin ln();
   MapsVmBin logx(const MapsVmBin &base);
   MapsVmBin pow(const MapsVmBin &var);
   MapsVmBin powInt(const MapsVmBin &var);
   MapsVmBin pow2();        
   MapsVmBin pow10();         
   MapsVmBin sin();         
   MapsVmBin cos();         
   MapsVmBin tan();         
   
   //métodos exclusivos binarios
   int devElem();
   int devNiveles();  

   void cargaIndices();// Copia una serie de indices (0,1,2,3,4,...)
   MapsVmBin desplazaIzq();// Desplaza un elemento a la izquierda
   MapsVmBin desplazaDer();// Desplaza un elemento a la derecha
   
   //funciones sobrecargadas
   void operator=(const MapsVmBin &var);
   void operator+=(const MapsVmBin &var);
   void operator-=(const MapsVmBin &var);
   void operator*=(const MapsVmBin &var);
   void operator/=(const MapsVmBin &var);
   void operator%=(const MapsVmBin &var);
   void operator<<=(int num);
   void operator>>=(int num);
   void operator&=(const MapsVmBin &var);
   void operator|=(const MapsVmBin &var);
   void operator^=(const MapsVmBin &var);

   void operator=(double num);
   
   MapsVmBin operator+(const MapsVmBin &var);
   MapsVmBin operator-(const MapsVmBin &var);
   MapsVmBin operator*(const MapsVmBin &var);
   MapsVmBin operator/(const MapsVmBin &var);
   MapsVmBin operator%(const MapsVmBin &var);
   
   void operator++();
   void operator--();
   MapsVmBin operator-();
   
   MapsVmBin operator~();   
   MapsVmBin operator<<(int num);
   MapsVmBin operator>>(int num);
   MapsVmBin operator|(const MapsVmBin &var);
   MapsVmBin operator&(const MapsVmBin &var);
   MapsVmBin operator^(const MapsVmBin &var);

   MapsVmBin operator!();
   MapsVmBin operator&&(const MapsVmBin &var);
   MapsVmBin operator||(const MapsVmBin &var);
   MapsVmBin operator==(const MapsVmBin &var);
   MapsVmBin operator!=(const MapsVmBin &var);
   MapsVmBin operator<=(const MapsVmBin &var);
   MapsVmBin operator>=(const MapsVmBin &var);
   MapsVmBin operator<(const MapsVmBin &var);
   MapsVmBin operator>(const MapsVmBin &var);
   
   void operator()(const MapsVmBin &q,const MapsVmBin &var);

   void operator=(const MapsEspc &);       
   void operator=(const MapsDv &);       
   void operator=(const MapsIndice &);

};
