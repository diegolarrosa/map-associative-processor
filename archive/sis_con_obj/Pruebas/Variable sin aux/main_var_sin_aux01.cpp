/*
  Sistema en c++ para el manejo de la librería "MAPS"

  FECHA: 04-09-2008
  CREADOR: DIEGO GERARDO LARROSA
*/
//#include "map/spampa/spampa.cpp"
#include "map/spampa/spampa.h"
#include<iostream.h>

/* Objeto para manejar variables multidimensionales 
*/
class MapsVm{
  private:
   MapsVar vm;

  public:
   MapsVar *devVm();
   MapsVm();
   MapsVm(const MapsVm &var);
   //MapsVm(const MapsVm &var,int noCopia);
   //MapsVm(MapsVm *var,MapsVm *var2,int noCopia);
   ~MapsVm();
   //void recet();
//   void activaAux();
   //void borraYActivaAux();
   //void cargaDatos(int _nivMax,MAP_S_DATO *_a,MapsDv _d);
   MapsDv devNivel();
   //MAP_S_DEFINE_VARIABLE *devDv();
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
   //void creaCopia(const MapsVm &var,int noCopia);
   void creaCopia(const MapsVm &var);
   void copiaContenido(const MapsVm &var);
   void copiaFormato(const MapsVm &var);
   void copiaFormatoFlot(const MapsVm &var);
   void copiaFormatoFijo(const MapsVm &var);
   //void borraAux();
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

   //MapsVm devMantDcb();
   //MapsVm devExpDcb();
   //void devMantYExpDcb(MapsVm *mant,MapsVm *exp);
   
   void ifCopia(const MapsVm &q,const MapsVm &var);
   void ifNotCopia(const MapsVm &q,const MapsVm &var);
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
   //double operator[](int indElem);
   //void operator()(int indElem,double num);
   //void operator,(int ind);

   void operator=(const MapsEspc &);       
   void operator=(const MapsDv &);       
   void operator=(const MapsIndice &);

};

/* #MapsVm
*/
MapsVar *MapsVm::devVm()
{
   return &vm;
}

MapsVm::MapsVm()
{
}

MapsVm::~MapsVm()
{
}

MapsVm::MapsVm(const MapsVm &var)
{
   vm=var.vm;
}

/*
void MapsVm::activaAux()
{
   vm.activaAux();
}
*/

MapsDv MapsVm::devNivel()
{
   return vm.devNivel();
}

void MapsVm::cambiaNiv(int nivel)
{
   vm.cambiaNiv(nivel);
}

void MapsVm::cambiaNivMax()
{
   vm.cambiaNivMax();
}

void MapsVm::cambiaNiv(const MapsDv &dv)
{
   vm.cambiaNiv(dv);
}

void MapsVm::cambiaInd(int nivel,int ind)
{
   vm.cambiaInd(nivel,ind);
}

void MapsVm::cambiaInd(const MapsDv &dv,int ind)
{
   vm.cambiaInd(dv,ind);
}

void MapsVm::cambiaInd(int ind)
{
   vm.cambiaInd(ind);
}

int MapsVm::devInd(int nivel)
{
   return vm.devInd(nivel);
}

void MapsVm::cambiaMInd(int ind)
{
   vm.cambiaMInd(ind);
}

void MapsVm::copiaMInd(const MapsVm &var)
{
   vm.copiaMInd(var.vm);
}

void MapsVm::creaSubM(const MapsVm &var)
{
   vm.creaSubM(var.vm);
}

void MapsVm::creaSubE(const MapsVm &var)
{
   vm.creaSubE(var.vm);
}

void MapsVm::creaSubQ(const MapsVm &var,int pos)
{
   vm.creaSubQ(var.vm,pos);
}

void MapsVm::creaSubQE(const MapsVm &var,int pos)
{
   vm.creaSubQE(var.vm,pos);
}

void MapsVm::creaFijo(const MapsDv &_d,int tam, int coma)
{
   vm.creaFijo(_d,tam,coma);
}

void MapsVm::creaFlot(const MapsDv &_d,int mant, int exp)
{
   vm.creaFlot(_d,mant,exp);
}

void MapsVm::creaFijo(const MapsDv &_d)
{
   vm.creaFijo(_d);
}

void MapsVm::creaFlot(const MapsDv &_d)
{
   vm.creaFlot(_d);
}

void MapsVm::creaFijoQ(const MapsDv &_d)
{
   vm.creaFijoQ(_d);
}

void MapsVm::creaCopia(const MapsVm &var)
{
   vm.creaCopia(var.vm);
}

void MapsVm::copiaContenido(const MapsVm &var)
{
   vm.copiaContenido(var.vm);
}

void MapsVm::copiaFormato(const MapsVm &var)
{
   vm.copiaFormato(var.vm);
}

void MapsVm::copiaFormatoFlot(const MapsVm &var)
{
   vm.copiaFormatoFlot(var.vm);
}

void MapsVm::copiaFormatoFijo(const MapsVm &var)
{
   vm.copiaFormatoFijo(var.vm);
}

void MapsVm::imprime()
{
   vm.imprime();
}

void MapsVm::imprimeInt()
{
   vm.imprimeInt();
}

void MapsVm::imprimeDcb()
{
   vm.imprimeDcb();
}

MAP_S_DATO *MapsVm::devDato()
{
   return vm.devDato();
}

void MapsVm::cambiaComa(int coma)
{
   vm.cambiaComa(coma);
}

void MapsVm::soloFlot()
{
   vm.soloFlot();
}

void MapsVm::soloFlot(const MapsVm &var)
{
   vm.soloFlot(var.vm);
}

void MapsVm::soloFijo()
{
   vm.soloFijo();
}

void MapsVm::soloFijo(const MapsVm &var)
{
   vm.soloFijo(var.vm);
}

int MapsVm::devNivMax()
{
   return vm.devNivMax();
}

int MapsVm::esFlot()
{
   return vm.esFlot();
}

int MapsVm::devTamMant()
{
   return vm.devTamMant();
}

int MapsVm::devTamExp()
{
   return vm.devTamExp();
}

int MapsVm::devComa()
{
   return vm.devComa();
}

int MapsVm::esSr()
{
   return vm.esSr();
}

int MapsVm::esSrb()
{
   return vm.esSrb();
}

int MapsVm::esQ()
{
   return vm.esQ();
}


void MapsVm::ifCopia(const MapsVm &q,const MapsVm &var)
{
   vm.ifCopia(q.vm,var.vm);
}

void MapsVm::ifNotCopia(const MapsVm &q,const MapsVm &var)
{
   vm.ifNotCopia(q.vm,var.vm);
}

double MapsVm::lee(int ind)
{
   return vm.lee(ind);
}

void MapsVm::escribe(int ind,double num)
{
   vm.escribe(ind,num);
}


void MapsVm::asignaUno()
{
   vm.asignaUno();
}

MapsVm MapsVm::isPositive()
{
   MapsVm aux;   
   aux.vm=vm.isPositive();   
   return aux;
}

MapsVm MapsVm::isNegative()
{
   MapsVm aux;   
   aux.vm=vm.isNegative();   
   return aux;
}

MapsVm MapsVm::isZero()
{
   MapsVm aux;   
   aux.vm=vm.isZero();   
   return aux;
}

MapsVm MapsVm::abs()
{
   MapsVm aux;   
   aux.vm=vm.abs();   
   return aux;
}

void MapsVm::normaliza()
{
   vm.normaliza();
}

  
MapsVm MapsVm::sqrt()
{
   MapsVm aux;   
   aux.vm=vm.sqrt();   
   return aux;
}

MapsVm MapsVm::logInt2()
{
   MapsVm aux;   
   aux.vm=vm.logInt2();   
   return aux;
}

MapsVm MapsVm::log2()
{
   MapsVm aux;   
   aux.vm=vm.log2();   
   return aux;
}

MapsVm MapsVm::ln()
{
   MapsVm aux;   
   aux.vm=vm.ln();   
   return aux;
}

MapsVm MapsVm::logx(const MapsVm &base)
{
   MapsVm aux;   
   aux.vm=vm.logx(base.vm);   
   return aux;
}

MapsVm MapsVm::pow(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm.pow(var.vm);   
   return aux;
}

MapsVm MapsVm::powInt(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm.powInt(var.vm);   
   return aux;
}

MapsVm MapsVm::pow2()        
{
   MapsVm aux;   
   aux.vm=vm.pow2();   
   return aux;
}

MapsVm MapsVm::pow10()         
{
   MapsVm aux;   
   aux.vm=vm.pow10();   
   return aux;
}

MapsVm MapsVm::sin()         
{
   MapsVm aux;   
   aux.vm=vm.sin();   
   return aux;
}

MapsVm MapsVm::cos()         
{
   MapsVm aux;   
   aux.vm=vm.cos();   
   return aux;
}

MapsVm MapsVm::tan()         
{
   MapsVm aux;   
   aux.vm=vm.tan();   
   return aux;
}

   
//funciones sobrecargadas
void MapsVm::operator=(const MapsVm &var)
{
   vm=var.vm;
}

void MapsVm::operator+=(const MapsVm &var)
{
   vm+=var.vm;
}

void MapsVm::operator-=(const MapsVm &var)
{
   vm-=var.vm;
}

void MapsVm::operator*=(const MapsVm &var)
{
   vm*=var.vm;
}

void MapsVm::operator/=(const MapsVm &var)
{
   vm/=var.vm;
}

void MapsVm::operator%=(const MapsVm &var)
{
   vm=vm%var.vm;
}

void MapsVm::operator<<=(int num)
{
   vm<<=num;
}

void MapsVm::operator>>=(int num)
{
   vm>>=num;
}

void MapsVm::operator&=(const MapsVm &var)
{
   vm&=var.vm;
}

void MapsVm::operator|=(const MapsVm &var)
{
   vm|=var.vm;
}

void MapsVm::operator^=(const MapsVm &var)
{
   vm^=var.vm;
}


void MapsVm::operator=(double num)
{
   vm=num;
}

   
MapsVm MapsVm::operator+(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm+var.vm;   
   return aux;
}

MapsVm MapsVm::operator-(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm-var.vm;   
   return aux;
}

MapsVm MapsVm::operator*(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm*var.vm;   
   return aux;
}

MapsVm MapsVm::operator/(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm/var.vm;   
   return aux;
}

MapsVm MapsVm::operator%(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm%var.vm;   
   return aux;
}

   
void MapsVm::operator++()
{
   ++vm;
}

void MapsVm::operator--()
{
   --vm;
}

MapsVm MapsVm::operator-()
{
   MapsVm aux;   
   aux.vm=-vm;   
   return aux;
}

   
MapsVm MapsVm::operator~()   
{
   MapsVm aux;   
   aux.vm=~vm;   
   return aux;
}

MapsVm MapsVm::operator<<(int num)
{
   MapsVm aux;   
   aux.vm=vm<<num;   
   return aux;
}

MapsVm MapsVm::operator>>(int num)
{
   MapsVm aux;   
   aux.vm=vm>>num;   
   return aux;
}

MapsVm MapsVm::operator|(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm|var.vm;   
   return aux;
}

MapsVm MapsVm::operator&(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm&var.vm;   
   return aux;
}

MapsVm MapsVm::operator^(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm^var.vm;   
   return aux;
}


MapsVm MapsVm::operator!()
{
   MapsVm aux;   
   aux.vm=!vm;   
   return aux;
}

MapsVm MapsVm::operator&&(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm&&var.vm;   
   return aux;
}

MapsVm MapsVm::operator||(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm||var.vm;   
   return aux;
}

MapsVm MapsVm::operator==(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm==var.vm;   
   return aux;
}

MapsVm MapsVm::operator!=(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm!=var.vm;   
   return aux;
}

MapsVm MapsVm::operator<=(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm<=var.vm;   
   return aux;
}

MapsVm MapsVm::operator>=(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm>=var.vm;   
   return aux;
}

MapsVm MapsVm::operator<(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm<var.vm;   
   return aux;
}

MapsVm MapsVm::operator>(const MapsVm &var)
{
   MapsVm aux;   
   aux.vm=vm>var.vm;   
   return aux;
}

   
void MapsVm::operator()(const MapsVm &q,const MapsVm &var)
{
   vm(q.vm,var.vm);
}


void MapsVm::operator=(const MapsEspc &espc)       
{
   vm=espc;
}

void MapsVm::operator=(const MapsDv &dv)       
{
   vm=dv;
}

void MapsVm::operator=(const MapsIndice &indice)
{
   vm=indice;
}

/* #MapsIndice
*/
/*
void MapsIndice::copiaMInd(MapsVm var)
{
   for(int i=0;i<nivMax;i++) indices[i]=var.devInd(i);
   
//   var.activaAux();
}
   
// Sobrecarga
void MapsIndice::operator=(MapsVm var)
{
   this->recet();
   nivel=var.devNivel();
   nivMax=var.devNivMax();
   indices=new int[nivMax];   
   this->copiaMInd(var);

//   var.activaAux();
}
*/
void MapsIndice::copiaMInd(MapsVm &var)
{
   MapsVar *aux=var.devVm();   
   this->copiaMInd(*aux);
}
   
// Sobrecarga
void MapsIndice::operator=(MapsVm &var)
{
   MapsVar *aux=var.devVm();   
   *this=*aux;
}


/* #MapsEspc
*/
/*
void MapsEspc::comienzoLectura(MapsVm var)
{
   int actExp;

   esFlot=var.esFlot();
   d=var.devNivel();
   ep=d.devEp(d.devNiv());
   actExp=0;// mantisa
   MAP_S_eysc_extrae_var_n(ep,var.devDato(),0,actExp,actPos,&pos);
   actPos=0;// pos ya fue leido
   if(esFlot){
    actExp=1;// exponente
    MAP_S_eysc_extrae_var_n(ep,var.devDato(),1,actExp,actPos,&pos);
   }
   MAP_S_eysc_comienzo_n(ep,actPos,&pos);

   this->calculaDir(&var);
   this->creaMemoria(&var);
   //acomoda la mantisa en las celdas, para la lectura
   MAP_S_eysc_ordena_para_la_salida_n(ep,celdasMant,0,pos);
   if(esFlot){
    //acomoda el exponente en las celdas, para la lectura
    MAP_S_eysc_ordena_para_la_salida_n(ep,celdasExp,1,pos);
   }           
                                                                
//   var.activaAux();
}

void MapsEspc::finLectura(const MapsVm &var)
{
   MAP_S_eysc_restaura_n(ep,pos);
   
//   var.activaAux();
}

void MapsEspc::comienzoEscritura(MapsVm var)
{
   int actExp;

   if(actPos){
    esFlot=var.esFlot();
    d=var.devNivel();
    ep=d.devEp(d.devNiv());
   }
   MAP_S_eysc_comienzo_n(ep,actPos,&pos);
   actPos=0;// pos ya fue leido

   this->calculaDir(&var);
   this->creaMemoria(&var);
                                                                
//   var.activaAux();
}

void MapsEspc::finEscritura(MapsVm &var)
{
   int actExp;

   MAP_S_eysc_ordena_para_la_entrada_n(ep,celdasMant,0,pos);
   if(esFlot){
    MAP_S_eysc_ordena_para_la_entrada_n(ep,celdasExp,1,pos);
   }
   MAP_S_eysc_restaura_n(ep,pos);
   actExp=0;// mantisa
   MAP_S_eysc_ingresa_var_n(ep,var.devDato(),0,actExp,pos);
   if(esFlot){
    actExp=1;// exponente
    MAP_S_eysc_ingresa_var_n(ep,var.devDato(),1,actExp,pos);
   }
   
//   var.activaAux();
}

void MapsEspc::calculaDir(MapsVm *var)
{
   MAP_S_FORMATO_DE_OPERACION *msfo;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_principal;// principal
   MAP_FORMATO_DE_DATO *fd;
   unsigned int primer_uno,dto;
   int i,j;
   
   if(actDir) return;// las direcciones ya fueron calculadas
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   map=ep_principal->map;
   msfo=&(ep_principal->msfo[pos]);   
   fd=msfo->p_ue.aux_der[0];
   dirDato=fd->dir_patron&(~fd->dato_patron);
   dirDato>>=3;
   dto=fd->dato_patron;
   dto=dto&(dto>>1);
   dto>>=3;
   tamIncDir=fd->tam>>1;
   despIncDir=0;
   for(i=0;(!(dto&(1<<i)))&&(i<32);i++);
   if(i<32) despIncDir=i;
   mascIncDir=~dto;
   mascIncDir2=~mascIncDir;

   tamIndice=d.devCantPalabras();
   dto=map->t_p_2;
   despIndice=0;
   for(i=0;(!(dto&(1<<i)))&&(i<32);i++);
   if(i<32) despIndice=i;
   mascIndice=~(map->m_p_2);
   mascIndice2=~mascIndice;
   dir=dirDato;

   i=d.devNiv()+1;
   activaNivel=new int[i];
   tamSpcDir=new int[i];
   despSpcDir=new int[i];
   despSpcDirComp=new int[i];
   mascSpcDir=new unsigned int[i];
   mascSpcDir2=new unsigned int[i];
   spcDir=0;
   for(i=d.devNiv();i>0;i--){
    int tam=d.devTamNiv(i-1);
    MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep_aux=d.devEp(i);
    
    if(ep_aux->dc_sel==MAP_SEL_DC) activaNivel[i]=1;
    else                           activaNivel[i]=0;
    tamSpcDir[i]=tam;
    despSpcDir[i]=ep_aux->n_2_desp;    
    mascSpcDir[i]=~(ep_aux->m);
    dto=mascSpcDir2[i]=~(mascSpcDir[i]);
    despSpcDirComp[i]=0;
    for(j=0;(!(dto&(1<<j)))&&(j<32);j++);
    if(j<32) despSpcDirComp[i]=j;
    if(activaNivel[i]==0) spcDir|=((var->devInd(i-1))<<despSpcDirComp[i])&(mascSpcDir2[i]);
   }
   dir|=spcDir;
   actDir=1; 
}

void MapsEspc::creaMemoria(MapsVm *var)
{
   int i,j;
   unsigned int dto;

   if(nEleTotal) return;// la memoria ya fue creada
   if(esFlot){
    i=var->devTamMant();
    tamMant=i;
    i>>=3;
    if(!i) i=1;
    celdasMant=i;
    i=var->devTamExp();
    i>>=3;
    if(!i) i=1;
    celdasExp=i;
   }else{
    i=var->devTamMant();
    tamMant=i;
    i>>=3;
    if(!i) i=1;
    celdasMant=i;
    coma=var->devComa();
   }
   nEle=1;
   for(i=d.devNiv();i>0;i--){
    nEle*=d.devTamNiv(i-1);
   }
   nPal=d.devCantPalabras();   
   nEleTotal=nEle*nPal;
   mant=new unsigned char*[nEleTotal];
   for(i=0;i<nEleTotal;i++) mant[i]=new unsigned char[celdasMant];
   if(esFlot){
    exp=new unsigned char*[nEleTotal];
    for(i=0;i<nEleTotal;i++) exp[i]=new unsigned char[celdasExp];
   }
}

void MapsEspc::comparaFormato(MapsVm *var)
{
   MapsDv v=var->devNivel();
   int i=var->devTamExp();
   
   //if(!nEleTotal) this->errorInicializa();
   if(!nEleTotal) return;
   if(this->d.devNiv()!=v.devNiv()) this->errorFormato();
   if(coma!=var->devComa()) this->errorFormato();
   if(esFlot!=var->esFlot()) this->errorFormato();
   if(tamMant!=var->devTamMant()) this->errorFormato();
   i>>=3;
   if(!i) i=1;
   if(celdasExp!=i) this->errorFormato();
}

void MapsEspc::operator=(const MapsVm &var)
{
   int k;

   if(nEleTotal) this->recet();
   this->comienzoLectura(var);
   for(int j=0,k=0;j<nPal;j++){
    this->cambiaIndPal(j);
    for(int i=0;i<nEle;i++,k++){
     this->cambiaMIndNiv(i);
     this->leeInterno(k);
    }
   }
   this->finLectura(var);

//   var.activaAux();
}
*/
void MapsEspc::comienzoLectura(MapsVm &var)
{
   MapsVar *aux=var.devVm();   
   this->comienzoLectura(*aux);
}

void MapsEspc::finLectura(MapsVm &var)
{
   MapsVar *aux=var.devVm();   
   this->finLectura(*aux);
}

void MapsEspc::comienzoEscritura(MapsVm &var)
{
   MapsVar *aux=var.devVm();   
   this->comienzoEscritura(*aux);
}

void MapsEspc::finEscritura(MapsVm &var)
{
   MapsVar *aux=var.devVm();   
   this->finEscritura(*aux);
}
/*
void MapsEspc::calculaDir(MapsVm *var)
{
   MapsVar *aux=var->devVm();   
   this->calculaDir(*aux);
}

void MapsEspc::creaMemoria(MapsVm *var)
{
   MapsVar *aux=var->devVm();   
   this->creaMemoria(*aux);
}

void MapsEspc::comparaFormato(MapsVm *var)
{
   MapsVar *aux=var->devVm();   
   this->comparaFormato(*aux);
}
*/

void MapsEspc::operator=(MapsVm &var)
{
   MapsVar *aux=var.devVm();   
   *this=*aux;
}


/* #MapsAsociativo
*/
/*
void MapsAsociativo::busqueda(MapsVm var)
{
   var.soloFijo();
   MapsDv v=var.devNivel();
   int min=v.devNiv();//v.devEp(min)   
   MAP_S_DATO *dato=var.devDato();

   if(activaCaso==1){
    caso=MAP_S_busqueda_asociativa_caso(dato,bitComp);
   }
   else 
    if(activaCompleta==1){
     if(activaMax==1){
      aso=MAP_S_busqueda_asociativa_max_c_n(v.devEp(min),dato,bitComp,max);
     }else{
      aso=MAP_S_busqueda_asociativa_c_n(v.devEp(min),dato,bitComp);     
     }
    }else{
     if(activaMax==1){
      aso=MAP_S_busqueda_asociativa_max_n(v.devEp(min),dato,bitComp,max);     
     }else{
      aso=MAP_S_busqueda_asociativa_n(v.devEp(min),dato,bitComp);     
     }    
    }    
   cantResult=MAP_S_c_r_a(aso);
   this->cargaCaso();
//   var.activaAux();
}

void MapsAsociativo::cambiaInd(MapsVm &var)
{
   if(aso==NULL){ 
//    var.activaAux();
    return;
   } 
   MAP_S_DATO *dato=var.devDato();
   
   MAP_S_cambia_indice_asociativo(dato,aso->actual);
//   var.activaAux();
}

double MapsAsociativo::lee(MapsVm &var)
{
   if(aso==NULL){
//    var.activaAux();
    return 0.0;
   }    
   double num=MAP_S_l_r_a(var.devDato(),aso->actual);
      
//   var.activaAux();
   return num;
}

void MapsAsociativo::operator=(const MapsVm &var)
{
   this->busqueda(var);
}
*/

void MapsAsociativo::busqueda(MapsVm var)
{
   MapsVar *aux=var.devVm();   
   this->busqueda(*aux);
}

void MapsAsociativo::cambiaInd(MapsVm &var)
{
   MapsVar *aux=var.devVm();   
   this->cambiaInd(*aux);
}

double MapsAsociativo::lee(MapsVm &var)
{
   MapsVar *aux=var.devVm();   
   return this->lee(*aux);
}

void MapsAsociativo::operator=(const MapsVm &var)
{
   this->busqueda(var);
}




class MapsVmBin: public MapsVm{
  private:
   int elem;//cantidad total de elementos
   int niveles;//cantidad de niveles
   
   void calculaDatos(MapsVm);// calcula elementos y niveles
   void errorNoEsBinario();
     
  public:
   MapsVmBin();
   int devElem();
   int devNiveles();  
   virtual void creaSubM(const MapsVm &var); 
   virtual void creaSubE(const MapsVm &var); 
   virtual void creaSubQ(const MapsVm &var,int pos); 
   virtual void creaSubQE(const MapsVm &var,int pos); 
   virtual void creaFijo(const MapsDv &_d,int tam, int coma);
   virtual void creaFlot(const MapsDv &_d,int mant, int exp);
   virtual void creaFijo(const MapsDv &_d);
   virtual void creaFlot(const MapsDv &_d);
   virtual void creaFijoQ(const MapsDv &_d);

   void cargaIndices();// Copia una serie de indices (0,1,2,3,4,...)
   MapsVmBin desplazaIzq();// Desplaza un elemento a la izquierda
   MapsVmBin desplazaDer();// Desplaza un elemento a la derecha

   // Sobrecarga
   //void operator=(MapsVmBin var);
   void operator=(const MapsVm &);
   void operator=(double num);
   void operator=(const MapsEspc &);       
   void operator=(const MapsDv &);       
   void operator=(const MapsIndice &);
      
};


/* #MapsVmBin
*/
void MapsVmBin::errorNoEsBinario()
{
   printf("\nError: no es un sistema con dimensiones de dos elementos\n");
   system("Pause");
   exit(1);
}

void MapsVmBin::calculaDatos(MapsVm var)
{  
   MapsDv dv=var.devNivel();
   niveles=dv.devNiv();   
   elem=1<<niveles;
//   var.activaAux();
}

MapsVmBin::MapsVmBin()
{
   elem=0;
   niveles=0;
}

int MapsVmBin::devElem()
{
   return elem;
}

int MapsVmBin::devNiveles()
{
   return niveles;
}

void MapsVmBin::creaSubM(const MapsVm &var)
{
   MapsVm *varBase=this;
   
   varBase->creaSubM(var);
   this->calculaDatos(var);
}

void MapsVmBin::creaSubE(const MapsVm &var)
{
   MapsVm *varBase=this;
   
   varBase->creaSubE(var);
   this->calculaDatos(var);
}

void MapsVmBin::creaSubQ(const MapsVm &var,int pos)
{
   MapsVm *varBase=this;
   
   varBase->creaSubQ(var,pos);
   this->calculaDatos(var);
}

void MapsVmBin::creaSubQE(const MapsVm &var,int pos)
{
   MapsVm *varBase=this;
   
   varBase->creaSubQE(var,pos);
   this->calculaDatos(var);
}

void MapsVmBin::creaFijo(const MapsDv &_d,int tam, int coma)
{
   MapsVm *varBase=this;
   
   varBase->creaFijo(_d,tam,coma);
   this->calculaDatos(*this);
}

void MapsVmBin::creaFlot(const MapsDv &_d,int mant, int exp)
{
   MapsVm *varBase=this;
   
   varBase->creaFlot(_d,mant,exp);
   this->calculaDatos(*this);
}

void MapsVmBin::creaFijo(const MapsDv &_d)
{
   MapsVm *varBase=this;
   
   varBase->creaFijo(_d);
   this->calculaDatos(*this);
}

void MapsVmBin::creaFlot(const MapsDv &_d)
{
   MapsVm *varBase=this;
   
   varBase->creaFlot(_d);
   this->calculaDatos(*this);
}

void MapsVmBin::creaFijoQ(const MapsDv &_d)
{
   MapsVm *varBase=this;
   
   varBase->creaFijoQ(_d);
   this->calculaDatos(*this);
}

void MapsVmBin::cargaIndices()
{
   MapsVmBin n2;
   MapsDv niv=this->devNivel();
   int i,guardaNivel;
   
   guardaNivel=niv.devNiv();
   n2.copiaFormato(*this);
   *this=0;
   n2.asignaUno();
   for(i=0;i<niveles;i++){
    --niv;
    *this=niv;
    this->cambiaInd(1);
    *this|=n2;
    this->cambiaInd(0);
    n2<<=1;
   }
   n2.copiaMInd(*this);
   i--;
   for(;i>0;i--){
    ++niv;
    *this=niv;
    n2=*this;
    this->cambiaInd(1);
    n2.cambiaInd(0);
    *this|=n2;    
   }
   this->cambiaNiv(guardaNivel);
}

MapsVmBin MapsVmBin::desplazaIzq()
{
   MapsVmBin aux;
   MapsDv niv=this->devNivel();
   MapsIndice guardaIndices;
   int guardaNivel=niv.devNiv();
   
   guardaIndices=*this;
   aux.copiaFormato(*this);
   aux=0;
   for(int i=0;i<niveles;i++){
    --niv;
    aux=niv;
    aux.cambiaInd(1);
    this->cambiaInd(niv,0);
    aux=*this;
    aux.cambiaInd(0);       
    this->cambiaInd(niv,1);
   }
   niv=guardaNivel;//restaura
   aux=niv;
   *this=guardaIndices;
   
   return aux;
}

MapsVmBin MapsVmBin::desplazaDer()
{
   MapsVmBin aux;
   MapsDv niv=this->devNivel();
   MapsIndice guardaIndices;
   int guardaNivel=niv.devNiv();
   
   guardaIndices=*this;
   aux.copiaFormato(*this);
   aux=0;
   for(int i=0;i<niveles;i++){
    --niv;
    aux=niv;
    aux.cambiaInd(0);
    this->cambiaInd(niv,1);
    aux=*this;
    aux.cambiaInd(1);       
    this->cambiaInd(niv,0);
   }
   niv=guardaNivel;//restaura
   aux=niv;
   *this=guardaIndices;
   
   return aux;
}
 

// Sobrecarga
void MapsVmBin::operator=(const MapsVm &var)
{
   MapsVm *varBase=this;

   *varBase=var;
}

void MapsVmBin::operator=(double num)
{
   MapsVm *varBase=this;

   *varBase=num;
}

void MapsVmBin::operator=(const MapsEspc &espc)
{
   MapsVm *varBase=this;

   *varBase=espc;
}

void MapsVmBin::operator=(const MapsDv &dv)
{
   MapsVm *varBase=this;

   *varBase=dv;
}

void MapsVmBin::operator=(const MapsIndice &_ind)
{
   MapsVm *varBase=this;

   *varBase=_ind;
}






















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
      c_m.imprimeInt();
      c_e.imprimeInt();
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
      cout<<"(b>40), cantidad de resultados: "<<dec<<num<<endl;      
      for(int m=0;m<num;m++,++asoc){
       cout<<" "<<dec<<asoc.lee(b);
      }
      getchar();      
      asoc=0;
      num=asoc.devCantResult();
      for(int m=0;m<num;m++,++asoc){
       cout<<" "<<dec<<asoc.lee(b);
       if(asoc.esUltimo()) break;
      }
      getchar();      
      asoc=2;
      --asoc;
      --asoc;
      num=asoc.devCantResult();
      for(int m=0;m<num;m++,++asoc){
       cout<<" "<<dec<<asoc.lee(b);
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
