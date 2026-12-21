/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego Gerardo Larrosa
  Fecha: 11-09-2008
*/
#include "spampap.h"


/* #MapsSerieDeBits
*/
MapsSerieDeBits::MapsSerieDeBits()
{
   numBits=0;
   comaBits=0;
   numPal=0;
   actDcb=0;
   numDcb=0;
   comaDcb=0;
   serie=NULL;
   indPalVar=0;
   esAux=0;
   signo=0;
}

MapsSerieDeBits::~MapsSerieDeBits()
{
   if(esAux) return;
   if(numPal) delete(serie);
}

void MapsSerieDeBits::recet()
{
   if(numPal) delete(serie);
   numBits=0;
   comaBits=0;
   numPal=0;
   actDcb=0;
   numDcb=0;
   comaDcb=0;
   serie=NULL;
   indPalVar=0;
   esAux=0;
   signo=0;
}

void MapsSerieDeBits::escribeCero()
{
   for(int i=0;i<numPal;i++) serie[i]=0;
}

char MapsSerieDeBits::lee(int pos)
{
   unsigned char byte;
   
   byte=this->leePal(pos>>3);
   if(byte&(1<<(pos&0x7))) return 1;
   else                    return 0;
}

void MapsSerieDeBits::escribe(int pos,char bit)
{
   if((pos>>3)>=numPal) return;
   if(bit){
    serie[pos>>3]|=1<<(pos&0x7);
   }
   else{
    serie[pos>>3]&=~(1<<(pos&0x7));
   }
}

unsigned char MapsSerieDeBits::leePal(int pos)
{
   if(pos>=numPal) return 0;
   return serie[pos];
}

void MapsSerieDeBits::escribePal(int pos,unsigned char byte)
{
   if(pos>=numPal) return;
   serie[pos]=byte;
}

char MapsSerieDeBits::leeDcb(int pos)
{
   unsigned char byte;
   
   byte=this->leePal(pos>>1);
   if(pos&0x1){//1
    return 0xf&(byte>>4);
   }else{//0
    return 0xf&byte;
   }
}

void MapsSerieDeBits::escribeDcb(int pos,char byte)
{
   unsigned char pal;
   int _pos;
   
   _pos=pos>>1;
   if(_pos>=numPal) return;
   pal=leePal(_pos);
   if(pos&0x1){
    pal&=0xf;
    serie[_pos]=pal|(byte<<4);
   }
   else{
    pal&=0xf0;
    serie[_pos]=pal|(byte);
   }
}

void MapsSerieDeBits::cargaActivaDcb(int actDcb)
{
   actDcb=actDcb;
}

void MapsSerieDeBits::activaDcb()
{
   actDcb=1;
}

void MapsSerieDeBits::activaAux()
{
   esAux=1;
}

int MapsSerieDeBits::devNumBits()
{
   return numBits;
}

int MapsSerieDeBits::devComaBits()
{
   return comaBits;
}

void MapsSerieDeBits::cargaComaBits(int _comaBits)
{
   comaBits=_comaBits;
}

int MapsSerieDeBits::devNumPal()
{
   return numPal;
}

int MapsSerieDeBits::devNumDcb()
{
   return numDcb;
}

int MapsSerieDeBits::devComaDcb()
{
   return comaDcb;
}

void MapsSerieDeBits::cargaComaDcb(int _comaDcb)
{
   comaDcb=_comaDcb;
}

void MapsSerieDeBits::creaDcb(MapsVar var)
{
   MapsDv dv=var.devNivel();
   MapsVar aux;
   int elem;
   
   if(numPal) this->recet();
   actDcb=1;
   aux=var;
   elem=1;
   for(int i=dv.devNiv();i>0;i--) elem*=dv.devTamNiv(i-1);
   numPal=elem>>1;
   numDcb=elem;
   if(numPal==0) numPal=1;
   serie=new unsigned char[numPal];
   this->escribeCero();
   for(int i=0;i<elem;i++){
    aux.cambiaMInd(i);
    this->escribeDcb(i,(char)aux.lee(indPalVar));
   } 
   
   var.activaAux();
}

void MapsSerieDeBits::creaBin(MapsVar var)
{
   var.soloFijo();
   MapsDv dv=var.devNivel();
   MapsVar aux,sig;
   int elem,tamVar=var.devTamMant(),k;
   
   if(numPal) this->recet();
   actDcb=0;
   sig=var.isNegative();
   signo=(int)sig.lee(indPalVar);
   comaBits=var.devComa();
   aux.copiaFormato(var);
   aux=var;
   aux=aux.abs();
   elem=1;
   for(int i=dv.devNiv();i>0;i--) elem*=dv.devTamNiv(i-1);
   numBits=elem*tamVar;
   numPal=numBits>>3;
   if(numPal==0) numPal=1;
   serie=new unsigned char[numPal];
   this->escribeCero();
   k=0;
//   for(int i=0,k=0;i<elem;i++){
//    aux.cambiaMInd(i);
    for(int j=0;j<tamVar;j++,k++){
     MapsVar q;
     q.creaSubQ(aux,j);
     this->escribe(k,(char)q.lee(indPalVar));
    } 
//   } 

   var.activaAux();
}

void MapsSerieDeBits::cargaIndPalVar(int indPal)
{
   indPalVar=indPal;
}

void MapsSerieDeBits::cargaSigno(int _signo)
{
   signo=_signo;
}

void MapsSerieDeBits::imprime()
{
   char dcb,act;
   
   printf("\n");
   if(signo) printf("-");
   if(actDcb)
    for(int i=numDcb-1,act=0;i>=0;i--){
     dcb=this->leeDcb(i);
     if(dcb) act=1;
     if((i<=comaDcb)||act) printf("%d",dcb);
     if(comaDcb==i) printf(",");    
    }
   else 
    for(int i=numBits-1,act=0;i>=0;i--){
     dcb=this->lee(i);
     if(dcb) act=1;
     if((i<=comaBits)||act) printf("%d",dcb);
     if(comaBits==i) printf(",");    
    }
}

MapsSerieDeBits MapsSerieDeBits::dcb()
{
   MapsDimensionBin dim;
   MapsDv niv;
   MapsVarBin dcb1,dcb2,dcbAux1,dcbAux2,acumDcb1,acumDcb2,dies,cinco,uno,q,q2,q3,dcb1_q;
   MapsSerieDeBits serieDcb;
   int elem,niveles,tamVar=8,i,j,k,coma;

   elem=(int)((numBits/3.3219280)+3.0);
   dim.cambiaNivelBasico(2);
   dim.cargaTamVar(tamVar);
   dim.creaBloqueBinario(elem);   
   niv=dim.devNivel();
   niveles=dim.devNiveles();

   dcb1.creaFijo(niv,tamVar,0);
   dcb2.creaFijo(niv,tamVar,0);
   acumDcb1.creaFijo(niv,tamVar,0);
   acumDcb2.creaFijo(niv,tamVar,0);
   dcbAux1.creaFijo(niv,tamVar,0);
   dcbAux2.creaFijo(niv,tamVar,0);
   dies.creaFijo(niv,tamVar,0);
   cinco.creaFijo(niv,tamVar,0);
   uno.creaFijo(niv,tamVar,0);
   q.creaFijoQ(niv);
   q3.creaFijoQ(niv);
   q2.creaSubQ(acumDcb2,0);
   dcb1_q.creaSubQ(dcb1,0);
   
   coma=(int)((comaBits/3.3219280)+2.0);
   //coma+=dim.devElementos()-elem;

   dies=10;
   cinco=5;
   uno=1;
   dcb1=0;
   dcb2=0;
   acumDcb1=0;
   acumDcb2=0;
   dcb1.cambiaNiv(0);
   dcb1.cambiaMInd(coma);
   dcb1=1;
   dcb1=niv;
   
   //parte entera
   for(i=comaBits,j=0,k=0;i<numBits;i++,j++){   
    if(this->lee(i)){
     //suma acum+=dcb
     acumDcb1+=dcb1;
     dcbAux1=acumDcb1-dies;
     acumDcb1.ifCopy(dcbAux1.isPositive(),dcbAux1);
     acumDcb2.ifCopy(dcbAux1.isPositive(),acumDcb2+uno);     
     acumDcb2+=dcb2;
     dcbAux1=acumDcb2-dies;
     acumDcb2.ifCopy(dcbAux1.isPositive(),dcbAux1);     
     k++;
     if(k>=3){
      //descarga acum2
      dcbAux1=acumDcb2.desplazaIzq();
      acumDcb2=0;
      acumDcb1+=dcbAux1;
      dcbAux1=acumDcb1-dies;
      acumDcb1.ifCopy(dcbAux1.isPositive(),dcbAux1);
      acumDcb2.ifCopy(dcbAux1.isPositive(),uno);     
      
      k=0;
     }
    }
    //multiplica dcb por dos   
    dcb1<<=1;
    dcb2<<=1;
    dcbAux1=dcb1-dies;
    dcb1.ifCopy(dcbAux1.isPositive(),dcbAux1);
    dcb2.ifCopy(dcbAux1.isPositive(),dcb2+uno);    
    if(j>=2){
     //descarga dcb2
     dcbAux1=dcb2.desplazaIzq();
     dcb2=0;
     dcb1+=dcbAux1;
     dcbAux1=dcb1-dies;
     dcb1.ifCopy(dcbAux1.isPositive(),dcbAux1);
     dcb2.ifCopy(dcbAux1.isPositive(),uno);     
    
     j=0;
    }
   }
   // deja un máximo de uno en acumDcb2
   dcbAux1=acumDcb2.desplazaIzq();
   acumDcb2=0;
   acumDcb1+=dcbAux1;
   dcbAux1=acumDcb1-dies;
   acumDcb1.ifCopy(dcbAux1.isPositive(),dcbAux1);
   acumDcb2.ifCopy(dcbAux1.isPositive(),uno);     

   if(coma){
    dcb1=0;
    //dcb2=0;//no se usa
    dcb1.cambiaNiv(0);
    dcb1.cambiaMInd(coma-1);
    dcb1=5;
    dcb1=niv;   
    //parte fraccionaria
    for(i=comaBits-1,j=0,k=0;i>=0;i--,j++){   
     if(this->lee(i)){
      //suma acum+=dcb
      acumDcb1+=dcb1;
      dcbAux1=acumDcb1-dies;
      acumDcb1.ifCopy(dcbAux1.isPositive(),dcbAux1);
      acumDcb2.ifCopy(dcbAux1.isPositive(),acumDcb2+uno);     
      //acumDcb2+=dcb2;
      //dcbAux1=acumDcb2-dies;
      //acumDcb2(dcbAux1.isPositive(),dcbAux1);     
      k++;
      if(k>=8){
       //descarga acum2
       dcbAux1=acumDcb2.desplazaIzq();
       acumDcb2=0;
       acumDcb1+=dcbAux1;
       dcbAux1=acumDcb1-dies;
       acumDcb1.ifCopy(dcbAux1.isPositive(),dcbAux1);
       acumDcb2.ifCopy(dcbAux1.isPositive(),uno);     
      
       k=0;
      }
     }
     //divide dcb por dos
     q=dcb1_q.desplazaDer();  
     dcb1>>=1;
     dcb1.ifCopy(q,dcb1+cinco);     
    }
   }
   // deja un máximo de uno en acumDcb2
   dcbAux1=acumDcb2.desplazaIzq();
   acumDcb2=0;
   acumDcb1+=dcbAux1;
   dcbAux1=acumDcb1-dies;
   acumDcb1.ifCopy(dcbAux1.isPositive(),dcbAux1);
   acumDcb2.ifCopy(dcbAux1.isPositive(),uno);     

   // Suma completa
   dcb1=acumDcb1;
   dcbAux1=9;
   dcb1-=dcbAux1;
   dcbAux1=0;
   q3=0;
   q=dcb1.isZero();
   dcb1=acumDcb1+uno;
   dcb1.ifCopy(q,dcbAux1);   
   niv=0;
   q2=niv;//desborde anterior
   q=niv;//desborde condicional
   q3=niv;//desborde efectivo
   i=0;
   q2.cambiaMInd(i);
   for(;i<(dim.devElementos()-1);i++){
    q.cambiaMInd(i+1);
    q3.copiaMInd(q);
    q3=q2;
    q2.copiaMInd(q);
    q2|=q3&q;
   }
   niv=niveles;//restaura
   q3=niv;
   acumDcb1.ifCopy(q3,dcb1);
   
   serieDcb.activaDcb();
   serieDcb=acumDcb1;
   serieDcb.cargaComaDcb(coma);
   serieDcb.cargaSigno(signo);

   serieDcb.activaAux();
   return serieDcb;
}


// Sobrecarga

void MapsSerieDeBits::operator=(const MapsSerieDeBits &sdb)
{
   if(numPal) this->recet();
   this->numBits   = sdb.numBits;
   this->comaBits  = sdb.comaBits;
   this->numPal    = sdb.numPal;
   this->actDcb    = sdb.actDcb;
   this->numDcb    = sdb.numDcb;
   this->comaDcb   = sdb.comaDcb;
   this->serie     = sdb.serie;
   this->indPalVar = sdb.indPalVar;
   this->signo     = sdb.signo;
}

void MapsSerieDeBits::operator=(const MapsVar &var)
{
   if(actDcb) this->creaDcb(var);
   else       this->creaBin(var);
}

void MapsSerieDeBits::operator=(int num)
{
   if(numPal) this->recet();
   if(num<0){   
    signo=1;
    num=-num;
   } 
   actDcb=0;
   numPal=4;
   numBits=32;
   serie=new unsigned char[numPal];
   this->escribeCero();
   for(int i=0;i<numBits;i++){
    if(num&(1<<i)) this->escribe(i,1);
    else           this->escribe(i,0);
   } 
}

void MapsSerieDeBits::operator=(double num)
{
   int ent,frac,j; //parte entera y parte fraccionaria
   
   if(numPal) this->recet();
   if(num<0){   
    signo=1;
    num=-num;
   }   
   ent=(int)num;
   frac=(int)((num-ent)*(1LL<<32));

   actDcb=0;
   numPal=8;
   numBits=64;
   comaBits=32;
   serie=new unsigned char[numPal];
   this->escribeCero();
   //parte entera
   for(int i=comaBits,j=0;i<numBits;i++,j++){
    if(ent&(1<<j)) this->escribe(i,1);
    else           this->escribe(i,0);
   }
   //parte fraccionaria
   for(int i=comaBits-1;i>=0;i--){
    if(frac&(1<<i)) this->escribe(i,1);
    else            this->escribe(i,0);
   }    
}

void MapsVar::imprimeDcb()
{   
   if(this->esFlot()){
    MapsVar auxM,auxE;   
    MapsSerieDeBits serieBits,serieDcb;

    this->devMantYExpDcb(&auxM,&auxE);
   
    serieBits=auxM;
    serieDcb=serieBits.dcb();   
    serieDcb.imprime();
 
    serieBits=auxE;
    serieDcb=serieBits.dcb();   
    serieDcb.imprime();
   }else{
    MapsSerieDeBits serieBits,serieDcb;
    
    serieBits=*this;
    serieDcb=serieBits.dcb();   
    serieDcb.imprime();   
   }
}


