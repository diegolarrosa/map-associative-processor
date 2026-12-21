/*
  Sistema en c++ para el manejo de la librería "MAPS"

  Autor: Diego Gerardo Larrosa
  Fecha: 24-08-2008
*/

#include "spampa.h"



int MAPS_inicializa_el_sistema(int tam)
{
   //ASIGNA
   // Crea una memoria simulada
   if( inicializa_MAP(tam)) {
    printf("\nNo hay suficiente memoria para inicializar \n");
    system("Pause");
    exit(1);
   }
   MAP_inicializa_tabla();

   return 0;
}

int MAPS_finaliza_el_sistema()
{
   libera_memoria_global_MAP(); 
   return 0;
}



/*******************************************************/

/* # MapsAsociativo
*/

MapsAsociativo::MapsAsociativo()
{
   aso=NULL;
   activaCaso=0;          
   activaCompleta=1;
   activaMax=1;           
   max=32;
   bitComp=1;
   caso=0;
   cantResult=0;
   cont=0;
}

MapsAsociativo::~MapsAsociativo()
{
   if(aso==NULL) return;
   MAP_S_libera_indices_asociativos(aso);
}

void MapsAsociativo::busqueda(MapsVar var)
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
   var.borraYActivaAux();
}

void MapsAsociativo::cargaCaso()
{
   if(aso==NULL) return;
   caso=aso->caso;
}

void MapsAsociativo::cargaActComp(int _activaCompleta)
{
   activaCompleta=_activaCompleta;
}

void MapsAsociativo::cargaActCaso(int _activaCaso)
{
   activaCaso=_activaCaso;
}

void MapsAsociativo::cargaActMax(int _activaMax)
{
   activaMax=_activaMax;
}

void MapsAsociativo::cargaMax(int _max)
{
   max=_max;
}

void MapsAsociativo::cargaBitComp(int _bitComp)
{
   bitComp=_bitComp;
}

void MapsAsociativo::cambiaInd(MapsVar var)
{
   if(aso==NULL){ 
    var.borraYActivaAux();
    return;
   } 
   MAP_S_DATO *dato=var.devDato();
   
   MAP_S_cambia_indice_asociativo(dato,aso->actual);
   var.borraYActivaAux();
}

int MapsAsociativo::devCantResult()
{
   return cantResult;
}

double MapsAsociativo::lee(MapsVar var)
{
   if(aso==NULL){
    var.activaAux();
    return 0.0;
   }    
   double num=MAP_S_l_r_a(var.devDato(),aso->actual);
      
   var.borraYActivaAux();
   return num;
}

int MapsAsociativo::esUltimo()
{
   if(aso->actual==aso->ultimo) return 1;
   return 0;
}

//     Sobrecarga

void MapsAsociativo::operator=(const MapsAsociativo &asociativo)
{
   if(this->aso==asociativo.aso){
    return;//es el mismo objeto
   } 
   if(this->aso!=NULL) MAP_S_libera_indices_asociativos(aso);  
   aso=asociativo.aso;
   activaCompleta=asociativo.activaCompleta;
   activaCaso=asociativo.activaCaso;          
   activaMax=asociativo.activaMax;           
   max=asociativo.max;
   bitComp=asociativo.bitComp;
   caso=caso;
   cantResult=asociativo.cantResult;
   cont=asociativo.cont;
}

void MapsAsociativo::operator=(MapsVar var)
{
   this->busqueda(var);
   var.activaAux();
}

void MapsAsociativo::operator=(int ind)
{
   if(ind<0) return;
   cont=0;
   MAP_S_r_e_r(aso);
   for(int i=0;i<ind;i++) ++*this;
}

void MapsAsociativo::operator++()
{
   if(aso==NULL) return;
   if(aso->actual==NULL) return;
   MAP_S_INDICES_ASOCIATIVOS *aux=aso->actual;

   aso->actual=aux->sig;
   if(aso->actual==NULL){
    aso->actual=aso->ultimo;
    return;   
   }
   cont++;
}

void MapsAsociativo::operator--()
{
   *this=cont-1;   
}

/*
void MapsAsociativo::operator+(int incr)
{
   if(incr<0) *this-(-incr);
   else for(int i=0;i<incr;i++) ++*this;
}

void MapsAsociativo::operator-(int decr)
{
   if(decr<0) *this+(-decr);
   else *this=cont-decr;
}
*/
/*
MapsAsociativo MapsAsociativo::operator+(const MapsAsociativo &asoc)
{
}
*/


/* #MapsGuardaFijo
*/

MapsGuardaFijo::MapsGuardaFijo(void)
{
   carga=0;
}

int MapsGuardaFijo::devCarga()
{
   return carga;
}

int MapsGuardaFijo::encuentraVar(int _nivel)
{
   if(carga){
    if(nivel==_nivel) return 1;    
   }
   return 0;
}

int MapsGuardaFijo::encuentraVar(int _tam,int _nivel)
{
   if(carga){
    if(nivel==_nivel){
     if(tam==_tam) return 1;    
    } 
   }
   return 0;
}

MAP_S_DATO *MapsGuardaFijo::generaVar()
{  
   carga=0;
   return a;
}

void MapsGuardaFijo::cargaVar(MAP_S_DATO *_a)
{
   tam=_a->d->tam;
   nivel=_a->ep->nivel;
   a=_a;

   carga=1;
}

/* #MapsGuardaFlot
*/

MapsGuardaFlot::MapsGuardaFlot(void)
{
   carga=0;
}

int MapsGuardaFlot::devCarga()
{
   return carga;
}

int MapsGuardaFlot::encuentraVarFlot(int exp,int _nivel)
{
   if(carga){
    if(nivel==_nivel){
     if(tamE==exp) return 1;
    }  
   }
   return 0;
}

int MapsGuardaFlot::encuentraVarFlot(int mant,int exp,int _nivel)
{
   if(carga){
    if(nivel==_nivel){
     if(tamM==mant){
      if(tamE==exp) return 1;
     }
    }  
   }
   return 0;
}

MAP_S_DATO *MapsGuardaFlot::generaVar()
{
   carga=0;
   return a;  
}

void MapsGuardaFlot::cargaVar(MAP_S_DATO *_a)
{
   tamE=_a->exponente->tam;
   tamM=_a->mantisa->tam;
   nivel=_a->ep->nivel;
   a=_a;
   
   carga=1;
}

/* #MapsCacheDeVariables
*/

MapsCacheDeVariables::MapsCacheDeVariables(void)
{
   tamVFijo=20;               
   tamVFlot=20;
   tamVFijoQ=20;
   tamVFijoMenor=20;
   tamVFlotMenor=20;
   
   maxFree=20;                 //tope para contFree
   minCont=2;                  //el mínimo valor de cada contador para no vaciar su bufer
   contFree=0;                 //contador de salidas realizadas por: freeVAr();
   contVFijo=0;              
   contVFlot=0;
   contVFijoQ=0;
   contVFijoMenor=0;
   contVFlotMenor=0;
   
   vFijo=new MapsGuardaFijo[tamVFijo];      
   vFlot=new MapsGuardaFlot[tamVFlot];      
   vFijoQ=new MapsGuardaFijo[tamVFijoQ];     
   vFijoMenor=new MapsGuardaFijo[tamVFijoMenor]; 
   vFlotMenor=new MapsGuardaFlot[tamVFlotMenor];

   //estadísticas de entrada y salida
   contEntrada=0;
//   contSalida=0;
   contEEfectiva=0;
//   contSEfectiva=0;
   maxEstadistica=1<<16;
   contEstadistica=0;
   estadistica1=NULL;
   estadistica2=NULL;
   activaEstadistica=0;
}

MapsCacheDeVariables::~MapsCacheDeVariables(void)
{
   delete(vFijo);
   delete(vFlot);
   delete(vFijoQ);
   delete(vFijoMenor);
   delete(vFlotMenor);
   if(estadistica1!=NULL) delete(estadistica1);
   if(estadistica2!=NULL) delete(estadistica2);
}

void MapsCacheDeVariables::cargaTamVar(int _tamVar)
{
   tamVar=_tamVar;
}

int MapsCacheDeVariables::devTamVar()
{
   return tamVar;
}

void MapsCacheDeVariables::cargaCfnN(int _cfnN)
{
   cfnN=_cfnN;
}

void MapsCacheDeVariables::cargaCfn(int *_cfn)
{
   cfn=_cfn;
}

void MapsCacheDeVariables::cargaCfnCont(int **_cfnCont)
{
   cfnCont=_cfnCont;
}

void MapsCacheDeVariables::cargaCfnHorizontal(int _cfnHorizontal)
{
   cfnHorizontal=_cfnHorizontal;
}

void MapsCacheDeVariables::cargaCfnVertical(int _cfnVertical)
{
   cfnVertical=_cfnVertical;
}  

void MapsCacheDeVariables::imprimeCfn()
{
   int i,j;

   printf("\n cfn:%d\n",cfn[0]);
   for(j=0;j<cfnVertical;j++){
    for(i=0;i<cfnHorizontal;i++){
     printf("%2d,",cfn[i+j*cfnHorizontal+1]);
    }
    printf("\n");
   }   
}


MapsGuardaFijo *MapsCacheDeVariables::buscaEnCacheFijo(int tam,int nivel)
{
   int i;

   if(tam==tamVar){
    for(i=0;i<tamVFijo;i++) if(vFijo[i].encuentraVar(nivel)){
     return &(vFijo[i]);  
    } 
   }else if(tam==1){
    for(i=0;i<tamVFijoQ;i++) if(vFijoQ[i].encuentraVar(nivel)){
     return &(vFijoQ[i]);
    } 
   }else{
    for(i=0;i<tamVFijoMenor;i++) if(vFijoMenor[i].encuentraVar(tam,nivel)){
     return &(vFijoMenor[i]);   
    } 
   }
   return NULL;   
}

MapsGuardaFlot *MapsCacheDeVariables::buscaEnCacheFlot(int mant,int exp,int nivel)
{
   int i;

   if(mant==tamVar){
    for(i=0;i<tamVFlot;i++) if(vFlot[i].encuentraVarFlot(exp,nivel)){
     return &(vFlot[i]);  
    } 
   }else{
    for(i=0;i<tamVFlotMenor;i++) if(vFlotMenor[i].encuentraVarFlot(mant,exp,nivel)){    
     return &(vFlotMenor[i]);   
    } 
   }
   return NULL;
}

void MapsCacheDeVariables::freeVarEfectivoFinal(MAP_S_DATO *a)
{
   int cont,nivel=a->ep->nivel;
       
   if(a->rr&MAP_S_PUNTO_FIJO){
    cont=cfnCont[nivel][a->dir_niv];
    cont--;
    if(cont<=0){
     cont=0;
     cfn[a->dir_niv]=0;
    }
    cfnCont[nivel][a->dir_niv]=cont;    
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){
    cont=cfnCont[nivel][a->dir_niv_m];
    cont--;
    if(cont<=0){
     cont=0;
     cfn[a->dir_niv_m]=0;
    }
    cfnCont[nivel][a->dir_niv_m]=cont;     

    cont=cfnCont[nivel][a->dir_niv_e];
    cont--;
    if(cont<=0){
     cont=0;
     cfn[a->dir_niv_e]=0;
    }
    cfnCont[nivel][a->dir_niv_e]=cont;     
   }
   contEEfectiva--;
   MAP_S_free_var(a);
   delete(a);
}


void MapsCacheDeVariables::liberaTotalBuff()//libera los buff menos usados
{
   int i;
   MAP_S_DATO *a;
   
   for(i=0;i<tamVFijo;i++) if(vFijo[i].devCarga()){
    a=vFijo[i].generaVar();
    this->freeVarEfectivoFinal(a);
   }   
   for(i=0;i<tamVFlot;i++) if(vFlot[i].devCarga()){
    a=vFlot[i].generaVar();
    this->freeVarEfectivoFinal(a);
   }   
   for(i=0;i<tamVFijoQ;i++) if(vFijoQ[i].devCarga()){
    a=vFijoQ[i].generaVar();
    this->freeVarEfectivoFinal(a);
   }    
   for(i=0;i<tamVFijoMenor;i++) if(vFijoMenor[i].devCarga()){
    a=vFijoMenor[i].generaVar();
    this->freeVarEfectivoFinal(a);     
   }
   for(i=0;i<tamVFlotMenor;i++) if(vFlotMenor[i].devCarga()){
    a=vFlotMenor[i].generaVar();
    this->freeVarEfectivoFinal(a);     
   }
   contFree=0;                 
   contVFijo=0;              
   contVFlot=0;
   contVFijoQ=0;
   contVFijoMenor=0;
   contVFlotMenor=0;
}

void MapsCacheDeVariables::liberaParcialBuff()//libera los buff menos usados
{
   int i;
   MAP_S_DATO *a;
   
   if(contVFijo<minCont){
    for(i=0;i<tamVFijo;i++) if(vFijo[i].devCarga()){
     a=vFijo[i].generaVar();
     this->freeVarEfectivoFinal(a);
    }   
    contVFijo=0;              
   }              
   if(contVFlot<minCont){
    for(i=0;i<tamVFlot;i++) if(vFlot[i].devCarga()){
     a=vFlot[i].generaVar();
     this->freeVarEfectivoFinal(a);
    }   
    contVFlot=0;
   }
   if(contVFijoQ<minCont){
    for(i=0;i<tamVFijoQ;i++) if(vFijoQ[i].devCarga()){
     a=vFijoQ[i].generaVar();
     this->freeVarEfectivoFinal(a);
    }    
    contVFijoQ=0;
   }
   if(contVFijoMenor<minCont){
    for(i=0;i<tamVFijoMenor;i++) if(vFijoMenor[i].devCarga()){
     a=vFijoMenor[i].generaVar();
     this->freeVarEfectivoFinal(a);     
    }
    contVFijoMenor=0;
   }
   if(contVFlotMenor<minCont){
    for(i=0;i<tamVFlotMenor;i++) if(vFlotMenor[i].devCarga()){
     a=vFlotMenor[i].generaVar();
     this->freeVarEfectivoFinal(a);     
    }
    contVFlotMenor=0;
   }   
   contFree=0;                 
}

void MapsCacheDeVariables::freeVarEfectivo(MAP_S_DATO *a)
{
   contFree++;
   if(contFree>=maxFree) this->liberaParcialBuff();
   this->freeVarEfectivoFinal(a);
}

void MapsCacheDeVariables::cargaEnCacheFijo(MAP_S_DATO *a,int tam)
{
   int i;

   if(tam==tamVar){
    for(i=0;i<tamVFijo;i++) if(vFijo[i].devCarga()==0){
     vFijo[i].cargaVar(a);
     contVFijo++;
     return;
    }  
   }else if(tam==1){
    for(i=0;i<tamVFijoQ;i++) if(vFijoQ[i].devCarga()==0){
     vFijoQ[i].cargaVar(a);
     contVFijoQ++;
     return;
    }
   }else{
    for(i=0;i<tamVFijoMenor;i++) if(vFijoMenor[i].devCarga()==0){
     vFijoMenor[i].cargaVar(a);
     contVFijoMenor++;
     return;
    }   
   }
   this->freeVarEfectivo(a);
}

void MapsCacheDeVariables::cargaEnCacheFlot(MAP_S_DATO *a,int mant)
{
   int i;

   if(mant==tamVar){
    for(i=0;i<tamVFlot;i++) if(vFlot[i].devCarga()==0){
     vFlot[i].cargaVar(a);
     contVFlot++;
     return;
    }      
   }else{
    for(i=0;i<tamVFlotMenor;i++) if(vFlotMenor[i].devCarga()==0){
     vFlotMenor[i].cargaVar(a);
     contVFlotMenor++;
     return;
    }    
   }
   this->freeVarEfectivo(a);
}

void MapsCacheDeVariables::errorIndCfn()
{
   printf("\nError: en índice de nivel\n");
   system("Pause");
   exit(1);
}

MAP_S_DATO *MapsCacheDeVariables::buscaVarFijo(MAP_S_DEFINE_VARIABLE *dv,int tam, int coma)
{
//printf(" fijo");
//getchar();
//if(MAP_S_declara_fijo(dv,a,tam,coma)) return 1;
//return 0;

   MapsGuardaFijo *guarda;
   MAP_S_DATO *a;
   int nivel;
   
   this->actualizaEstadistica();
   contEntrada++;
   nivel=dv->ep.nivel;
   guarda=this->buscaEnCacheFijo(tam,nivel);
   if(guarda!=NULL){
    a=guarda->generaVar();
    a->d->coma=coma;//cambia la coma
    return a;    
   }else{
    a=new MAP_S_DATO;
    if(MAP_S_declara_fijo(dv,a,tam,coma)){
     this->liberaParcialBuff();
     if(MAP_S_declara_fijo(dv,a,tam,coma)){
      this->liberaTotalBuff();
      if(MAP_S_declara_fijo(dv,a,tam,coma)){
       delete(a);
       return NULL;
      } 
     }
    } 
   }
   contEEfectiva++;
   if((a->dir_niv>=cfnN)||(a->dir_niv<=0)) this->errorIndCfn();
   (cfnCont[nivel][a->dir_niv])++;
   cfn[a->dir_niv]=nivel;
     
   return a;
}

MAP_S_DATO *MapsCacheDeVariables::buscaVarFlot(MAP_S_DEFINE_VARIABLE *dv,int mant, int exp)
{
//printf(" flot");
//getchar();
//if(MAP_S_declara_flotante(dv,a,mant,exp)) return 1;
//return 0;

   MapsGuardaFlot *guarda;
   MAP_S_DATO *a;
   int nivel,cont;
   
   this->actualizaEstadistica();
   contEntrada++;
   nivel=dv->ep.nivel;
   guarda=this->buscaEnCacheFlot(mant,exp,nivel);
   if(guarda!=NULL){
    a=guarda->generaVar();
    return a;    
   }else{
    a=new MAP_S_DATO;
    if(MAP_S_declara_flotante(dv,a,mant,exp)){
     this->liberaParcialBuff();
     if(MAP_S_declara_flotante(dv,a,mant,exp)){
      this->liberaTotalBuff();
      if(MAP_S_declara_flotante(dv,a,mant,exp)){
       delete(a);
       return NULL;
      } 
     }
    } 
   }
   contEEfectiva++;
   if((a->dir_niv_m>=cfnN)||(a->dir_niv_m<=0)) this->errorIndCfn();
   (cfnCont[nivel][a->dir_niv_m])++;
   cfn[a->dir_niv_m]=nivel;

   if((a->dir_niv_e>=cfnN)||(a->dir_niv_e<=0)) this->errorIndCfn();
   (cfnCont[nivel][a->dir_niv_e])++;
   cfn[a->dir_niv_e]=nivel;
  
   return a;
}

void MapsCacheDeVariables::freeVar(MAP_S_DATO *a)
{
//printf(" free ");
//getchar();
//MAP_S_free_var(a);
//return;
   this->actualizaEstadistica();
   contEntrada--;
   if(a->rr&MAP_S_PUNTO_FIJO) this->cargaEnCacheFijo(a,a->d->tam);
   if(a->rr&MAP_S_PUNTO_FLOTANTE) this->cargaEnCacheFlot(a,a->mantisa->tam);
}

void MapsCacheDeVariables::actualizaEstadistica()
{
   if(activaEstadistica){
    if(contEstadistica>=maxEstadistica) return;
    estadistica1[contEstadistica]=contEntrada;
    estadistica2[contEstadistica]=contEEfectiva;
    contEstadistica++;
   }
}

void MapsCacheDeVariables::cargaMaxEstadistica(int _maxEstadistica)
{
   maxEstadistica=_maxEstadistica;
}

void MapsCacheDeVariables::creaEstadistica()
{
   estadistica1=new int[maxEstadistica];
   estadistica2=new int[maxEstadistica];
}

int *MapsCacheDeVariables::devEstadistica1()
{
   return estadistica1;
}

int *MapsCacheDeVariables::devEstadistica2()
{
   return estadistica2;
}

int MapsCacheDeVariables::devMaxEstadistica()
{
   return maxEstadistica;
}

void MapsCacheDeVariables::cargaActivaEstadistica(int _activaEstadistica)
{
   activaEstadistica=_activaEstadistica;
}



/* #MapsDv
*/


MapsDv::MapsDv(void)
{ 
   niv=0;
   n_niveles=0;
   dv=NULL;  
   indicaDimAct=NULL;
   cache=NULL;
   aiSel=NULL;  
} 

MapsDv::~MapsDv(void)
{  
} 

void MapsDv::cargaNiv(int _niv)
{
   niv=_niv;
}

void MapsDv::cargaDatos(int _niv,int _n_niveles,MAP_S_DEFINE_VARIABLE *_dv,int *_indicaDimAct,MapsCacheDeVariables *_cache)
{
   niv=_niv;
   n_niveles=_n_niveles;
   dv=_dv;
   cache=_cache;
   indicaDimAct=_indicaDimAct;
}

MapsDv MapsDv::devNivel(int nivel)
{
   MapsDv a=*this;
   
   if(nivel<=n_niveles) a.niv=nivel;
   else                 a.niv=0;

   return a;
}

int MapsDv::devNiv()
{
   return niv;
}

MAP_S_DEFINE_VARIABLE *MapsDv::devDv()
{
   return dv;
}

MAP_S_ELEMENTO_DE_PROCESAMIENTO *MapsDv::devEp(int _niv)
{
   if(_niv>n_niveles) return &(dv[niv].ep);
   return &(dv[_niv].ep);
}

int MapsDv::devTamNiv(int nivel)
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep=this->devEp(nivel+1);
   
   return ep->n_2;
}

int MapsDv::devTamNiv()
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep=this->devEp(niv+1);
   
   return ep->n_2;
}

int MapsDv::devCantPalabras()
{
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep=this->devEp(niv),*ep_principal;
   
   ep_principal=MAP_S_busca_elemento_de_procesamiento_principal(ep);
   
   return ep_principal->map->bloque;
}

int MapsDv::devVIndicaDimAct()
{
   if(indicaDimAct==NULL) return 0;
   return *indicaDimAct;
}

void MapsDv::activaNiv()
{
   MAP_S_cambia_dc_fs(&(dv[niv].ep),MAP_SEL_DC);
}

void MapsDv::desactivaNiv()
{
   MAP_S_cambia_dc_fs(&(dv[niv].ep),MAP_NO_SEL_DC);
}


void MapsDv::imprime()
{
   printf("\nniv:%d ",niv);
   printf("\nn_niveles:%d ",n_niveles);
}

void MapsDv::cargaAiSel(int *_aiSel)
{
   aiSel=_aiSel;
}

int *MapsDv::devAiSel()
{
   return aiSel;
}


//       funciones sobrecargadas

void MapsDv::operator=(int num)
{
   if((num>n_niveles)||(num<0)) return;
   niv=num;
}

MapsDv MapsDv::operator+(int num)
{
   MapsDv v;
  
   v=*this; 
   v=this->niv+num;
   
   return v;
}

MapsDv MapsDv::operator-(int num)
{
   MapsDv v;
  
   v=*this; 
   v=this->niv-num;
   
   return v;
}

void MapsDv::operator++()
{
   MapsDv v;
  
   v=*this; 
   *this=v+1;
}

void MapsDv::operator--()
{
   MapsDv v;
  
   v=*this; 
   *this=v-1;
}


/* #MapsDimension
*/
MapsDimension::MapsDimension()
{     
   int i;
   const int nivMax=64;
   
   cont=0;
   nivelBasico=1;
   niveles=new int [nivMax];
   for(i=0;i<nivMax;i++) niveles[i]=0; 
   dv=NULL;
   numPal=1;
   tamVar=32;                 
   separacion=2;           
   indicaDimAct=0;   
}

MapsDimension::~MapsDimension()
{ 
   delete(niveles);
   MAP_S_libera_define_var(&(dv[0]));
   delete(dv);
   indicaDimAct=0;
}

void MapsDimension::cambiaNivelBasico(int _nivelBasico)
{
   if(_nivelBasico<=0) return;
   nivelBasico=MAP_S_calcula_valor_minimo_potencia_de_dos(_nivelBasico);
}

void MapsDimension::errorCrea()
{
   printf("\nError: al crear el bloque de memoria\n");
   system("Pause");
   exit(1);
}


void MapsDimension::errorTamVar()
{
   printf("\nError: tamaño de variable incorrecto\n");
   system("Pause");
   exit(1);
}

void MapsDimension::buscaErrorTamVar(int tam)
{
   if(tam>tamVar) this->errorTamVar();
}


void MapsDimension::creaNivel(int tam_nivel)
{
   if(tam_nivel<=1) return;//tiene q ser 2 o mayor
   niveles[cont]=MAP_S_calcula_valor_minimo_potencia_de_dos(tam_nivel);
   cont++;
}

void MapsDimension::cargaNumPal(int _numPal)
{
   numPal=_numPal;
}

void MapsDimension::cargaTamVar(int _tamVar)
{
   tamVar=MAP_S_calcula_valor_minimo_potencia_de_dos(_tamVar);
}

void MapsDimension::cargaSeparacion(int _separacion)
{
   separacion=MAP_S_calcula_valor_minimo_potencia_de_dos(_separacion);
}

void MapsDimension::creaBloque(int _num_pal, int _tam_var, int _separacion)
{
   numPal=_num_pal;
   tamVar=_tam_var;                 
   separacion=_separacion;
   
   this->creaBloque();
}

void MapsDimension::creaBloque()
{
   MAP_S_DEFINE_VARIABLE *_dv=new MAP_S_DEFINE_VARIABLE [cont+2];
   int i,aux,cont2,*niveles2,j;
   int cfnHorizontal,cfnVertical,*cfn,**cfnCont;
   unsigned int cfo[]={
                       MAP_SC_REPITE_TODO,// método de repetición
                       MAP_SC_TODO,
                       MAP_SC_MUEV,
                       MAP_SC_MUEV,
                       MAP_SC_MUEV,
                       MAP_SC_FIN// Fin del arreglo
                      };//secuencia por defecto: MAP_SC_TODO,MAP_SC_MUEV,MAP_SC_MUEV,MAP_SC_MUEV,MAP_SC_TODO,MAP_SC_MUEV,MAP_SC_MUEV,MAP_SC_MUEV, ...

   if(nivelBasico==1){
    cont2=cont;
    niveles2=niveles;
   }
   else{
    cont2=cont+1;
    niveles2=new int[cont+1];
    niveles2[0]=nivelBasico; 
    for(i=0;i<cont;i++) niveles2[i+1]=niveles[i];   
   }
   switch(nivelBasico)
   {
    case 1: 
     cfo[2]=MAP_SC_FIN;// secuencia: MAP_SC_TODO,MAP_SC_TODO,MAP_SC_TODO,...
     break;
    case 2: 
     cfo[3]=MAP_SC_FIN;// secuencia: MAP_SC_TODO,MAP_SC_MUEV,MAP_SC_TODO,MAP_SC_MUEV,MAP_SC_TODO,MAP_SC_MUEV,...
   }
   //configuración de asignación de variables por nivel
   cfnHorizontal=separacion*2;
   cfnVertical=CANTIDAD_DE_BITS_MAP;
   aux=cfnHorizontal*cfnVertical+2;

   cfn=new int[aux];
   cfn[0]=cfnHorizontal;
   cfn[aux-1]=MAP_SC_N_FIN;
   for(i=1;i<(aux-1);i++) cfn[i]=0;  

   cfnCont=new int*[cont+2];
   for(i=0;i<(cont+2);i++) cfnCont[i]=new int[aux];
   for(j=0;j<(cont+2);j++)
    for(i=0;i<aux;i++) cfnCont[j][i]=0;   
   cache.cargaCfnHorizontal(cfnHorizontal);
   cache.cargaCfnVertical(cfnVertical);
   cache.cargaCfnN(cfnHorizontal*cfnVertical+1);
   cache.cargaCfn(cfn);
   cache.cargaCfnCont(cfnCont);
   cache.cargaTamVar(tamVar);
   
   for(i=0;i<=cont2;i++) MAP_S_inicializa(&(_dv[i]));
   MAP_S_carga_nivel_basico(&(_dv[0]),nivelBasico);   
   aux=1;
   for(i=0;i<cont2;i++) aux*=niveles2[i]; 
   if(MAP_S_crea_EP(&(_dv[0]),numPal,aux,tamVar,separacion,cfo,cfn)) this->errorCrea();

   for(i=0;i<cont2;i++) MAP_S_crea_sub_EP(&(_dv[i]),&(_dv[i+1]),niveles2[cont2-1-i]);
   //for(i=0;i<cont2;i++) MAP_S_crea_sub_EP(&(_dv[i]),&(_dv[i+1]),niveles2[i]);
   dv=_dv;
   indicaDimAct=1;
}


MapsDv MapsDimension::devNivel(int nivel)
{
   MapsDv a;
   
   if(nivel<=cont) a.cargaDatos(nivel,cont,dv,&indicaDimAct,&(this->cache));
   else            a.cargaDatos(0,cont,dv,&indicaDimAct,&(this->cache));

   return a;
}

MapsDv MapsDimension::devNivel()
{
   MapsDv a;

   a.cargaDatos(cont,cont,dv,&indicaDimAct,&(this->cache));

   return a;
}

int MapsDimension::devTamVar()
{
   return tamVar;
}

MapsCacheDeVariables *MapsDimension::devPCache()
{
   return &cache;
}

int MapsDimension::devCont()
{
   return cont;
}

void MapsDimension::comienzaEstadistica()
{
   cache.cargaActivaEstadistica(1);
}

void MapsDimension::finalizaEstadistica()
{
   cache.cargaActivaEstadistica(0);
}

int *MapsDimension::devEstadistica1()
{
   return cache.devEstadistica1();
}

int *MapsDimension::devEstadistica2()
{
   return cache.devEstadistica2();
}


// --------- SOBRECARGA ----------
void MapsDimension::operator[](int dim)
{
   this->creaNivel(dim);   
}



/* #MapsVar
*/

MapsVar::MapsVar()
{
   nivMax=0; 
   esAux=0;  
   esSubVar=0;
   a=NULL;
   d=new MapsDv;
}

MapsVar::MapsVar(const MapsVar &var,int noCopia)
{
   this->creaCopia(var,noCopia);
}

MapsVar::MapsVar(MapsVar *var,MapsVar *var2,int noCopia)
{
   if(var->esFlot())
    this->creaCopia(*var,noCopia);
   else 
    this->creaCopia(*var2,noCopia);
}

void MapsVar::creaCopia(const MapsVar &var,int noCopia)
{
   if(var.a==NULL){
    nivMax=0; 
    if(noCopia) esAux=1;
    else        esAux=0;
    a=NULL;
    d=new MapsDv;
    esSubVar=0;
    return;
   }
   if(var.esAux&&(noCopia!=2)){
    if(noCopia) esAux=1;
    else        esAux=var.esAux;
    a=var.a;
    d=var.d;
    nivMax=var.nivMax;
    esSubVar=var.esSubVar;
    return;
   } 
   this->creaCopia2(var);
   if(noCopia!=1){
    int i=d->devNiv();
    MAP_S_copia_n(d->devEp(i),var.a,a);    
   } 
   else esAux=1;  
}

MapsVar::~MapsVar()
{
   if(esAux) return;
   if(esSubVar){
    free(a->d);
    delete(d); 
    delete(a);   
    return;
   } 
   if(d->devVIndicaDimAct()){// se elimina solamente si no fue destruido el objeto MapsDimension
    if(a!=NULL) d->cache->freeVar(a);//this->freeVar();//MAP_S_free_var(a);
   }
   delete(d);
   //delete(a);
}

void MapsVar::errorRecet()
{
   printf("\nError: no se puede reasignar formato a una variable auxiliar \n");
   system("Pause");
   exit(1);
}

void MapsVar::recet()
{
   if(esAux) this->errorRecet();
   if(!esSubVar) d->cache->freeVar(a);//this->freeVar();//MAP_S_free_var(a);
   esSubVar=0;
   a=NULL;   
}

void MapsVar::cambiaComa(int coma)
{
   if(this->esFlot()) a->mantisa->coma=coma;
   else               a->d->coma=coma;
}

void MapsVar::activaAux()
{
   esAux=1;
}

void MapsVar::borraYActivaAux()
{
   this->borraAux();
   esAux=1;
}

void MapsVar::cargaDatos(int _nivMax,MAP_S_DATO *_a,MapsDv _d)
{
   nivMax=_nivMax;
   a=_a;
   *d=_d;
}

MapsDv MapsVar::devNivel()
{
   MapsDv aux=*d;
   aux.cargaAiSel(NULL);//para no pasar índices de una variable que puede ser eliminada
   return aux; 
}

MAP_S_DEFINE_VARIABLE *MapsVar::devDv()
{
//   MAP_S_DEFINE_VARIABLE *dv;
//   int niv;
//   MapsDv v=this->devNivel();
   
//   niv=v.devNiv();
//   dv=v.devDv();
   MAP_S_DEFINE_VARIABLE *dv=d->devDv();
   return &(dv[d->devNiv()]);
}

int MapsVar::devInd(int nivel)
{
   if(nivel>=a->ep->nivel) return 0;
   return a->a_i_sel[nivel+1];
}

int MapsVar::devComa()
{
   if(this->esFlot()) return 0;
   else return a->d->coma;
}

void MapsVar::cambiaNiv(int nivel)
{
   if(nivel>nivMax) return;
   d->cargaNiv(nivel);
}

void MapsVar::cambiaNivMax()
{
   d->cargaNiv(nivMax);
}

void MapsVar::cambiaNiv(MapsDv dv)
{
   if(dv.devNiv()>nivMax) return;
   d->cargaNiv(dv.devNiv());
}

void MapsVar::cambiaInd(int nivel,int ind)
{
   if(nivel>=nivMax) return;
   MAP_S_cambia_indice_de_variable(nivel+2,a,ind);
}

void MapsVar::cambiaInd(MapsDv dv,int ind)
{
   if(dv.devNiv()>=nivMax) return;
   MAP_S_cambia_indice_de_variable(dv.devNiv()+2,a,ind);
}

void MapsVar::cambiaInd(int ind)
{
   if(d->devNiv()>=nivMax) return;
   MAP_S_cambia_indice_de_variable(d->devNiv()+2,a,ind);
}

void MapsVar::cambiaMInd(long long int ind)
{
   MAP_S_cambia_dc_imv(a,ind);
}

void MapsVar::recetMInd()
{
   for(int i=1;i<=nivMax;i++) a->a_i_sel[i]=0;
}

void MapsVar::copiaMInd(const MapsVar &var)
{
   for(int i=1;(i<=nivMax)&&(i<=var.nivMax);i++) a->a_i_sel[i]=var.a->a_i_sel[i];
}

void MapsVar::copiaMInd(int *ind)
{
   if(ind==NULL) return;
   for(int i=1;(i<=nivMax)&&(sizeof(ind));i++) a->a_i_sel[i]=ind[i];
}


void MapsVar::creaSubM(const MapsVar &var)
{
   if(a!=NULL) this->recet();
   a=new MAP_S_DATO;   
   MAP_S_define_sub_var_m(var.a,a);
   nivMax=var.nivMax;
   *d=*(var.d);
   esSubVar=1;
   //this->copiaMInd(var);// no hace falta, tiene una copia de los indices, si cambia uno tambien cambia el otro
}

void MapsVar::creaSubE(const MapsVar &var)
{
   if(a!=NULL) this->recet();
   a=new MAP_S_DATO;   
   MAP_S_define_sub_var_e(var.a,a);
   nivMax=var.nivMax;
   *d=*(var.d);
   esSubVar=1;
}

void MapsVar::creaSubQ(const MapsVar &var,int pos)
{
   if(a!=NULL) this->recet();
   a=new MAP_S_DATO;   
   MAP_S_define_sub_var_q(var.a,a,pos);
   nivMax=var.nivMax;
   *d=*(var.d);
   esSubVar=1;
}

void MapsVar::creaSubQE(const MapsVar &var,int pos)
{
   if(a!=NULL) this->recet();
   a=new MAP_S_DATO;   
   MAP_S_define_sub_var_q_e(var.a,a,pos);
   nivMax=var.nivMax;
   *d=*(var.d);
   esSubVar=1;
}

void MapsVar::errorCrea()
{
   printf("\nError: al crear variable\n");
   system("Pause");
   exit(1);
}

void MapsVar::creaFijo(int _nivMax,MapsDv v,int tam, int coma)
{
   if(a!=NULL) this->recet();
   MAP_S_DEFINE_VARIABLE *dv=v.devDv();
//   int niv=v.devNiv();   
   
   nivMax=_nivMax;
   *d=v;
   a=v.cache->buscaVarFijo(&(dv[_nivMax]),tam,coma);
   if(a==NULL) this->errorCrea();
   this->copiaMInd(v.devAiSel());
   d->cargaAiSel(a->a_i_sel);
   //this->recetMInd();
}

void MapsVar::creaFlot(int _nivMax,MapsDv v,int mant, int exp)
{
   if(a!=NULL) this->recet();
   MAP_S_DEFINE_VARIABLE *dv=v.devDv();
//   int niv=v.devNiv();

   nivMax=_nivMax;
   *d=v;
   a=v.cache->buscaVarFlot(&(dv[_nivMax]),mant,exp);
   if(a==NULL) this->errorCrea();
   this->copiaMInd(v.devAiSel());
   d->cargaAiSel(a->a_i_sel);
   //this->recetMInd();
}

void MapsVar::creaFijo(MapsDv v,int tam, int coma)
{
   this->creaFijo(v.devNiv(),v,tam,coma);
}

void MapsVar::creaFlot(MapsDv v,int mant, int exp)
{
   this->creaFlot(v.devNiv(),v,mant,exp);
}


void MapsVar::creaFijo(int _nivMax,MapsDv v)
{
   int tam;   
   
   tam=v.cache->devTamVar();

   this->creaFijo(_nivMax,v,tam,tam/2);
}

void MapsVar::creaFlot(int _nivMax,MapsDv v)
{
   int mant,exp;   
   
   mant=v.cache->devTamVar();
   if(mant<=16) exp=mant/2;
   else if((mant==64)||(mant==32)) exp=mant/4;
   else exp=32;

   this->creaFlot(_nivMax,v,mant,exp);
}

void MapsVar::creaFijoQ(int _nivMax,MapsDv v)
{
   this->creaFijo(_nivMax,v,1,0);
}

void MapsVar::creaFijo(MapsDv v)
{
   this->creaFijo(v.devNiv(),v);
}

void MapsVar::creaFlot(MapsDv v)
{
   this->creaFlot(v.devNiv(),v);
}

void MapsVar::creaFijoQ(MapsDv v)
{
   this->creaFijoQ(v.devNiv(),v);
}

void MapsVar::creaCopia2(const MapsVar &var)// copia el formato
{
   esAux=0;
   esSubVar=0;
   d=new MapsDv;
   a=NULL;
   this->copiaFormato(var);
}

void MapsVar::creaCopia(const MapsVar &var)
{
   this->creaCopia(var,2);// copia el formato y el contenido
}

void MapsVar::copiaContenido(const MapsVar &var)
{
   if(a==NULL) return;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_copia_n(d->devEp(min),var.a,a);   
}

void MapsVar::copiaFormato(const MapsVar &var)
{
   if(var.a->rr&MAP_S_PUNTO_FIJO){
    this->creaFijo(var.nivMax,*(var.d),var.a->d->tam,var.a->d->coma);
   }
   else if(var.a->rr&MAP_S_PUNTO_FLOTANTE){
    this->creaFlot(var.nivMax,*(var.d),var.a->mantisa->tam,var.a->exponente->tam);
   } 
   //this->copiaMInd(var.d->devAiSel());
   //d->cargaNiv(var.d->devNiv());
}

void MapsVar::copiaFormatoFlot(const MapsVar &var)
{
   if(var.a->rr&MAP_S_PUNTO_FLOTANTE) this->creaFlot(var.nivMax,*(var.d),var.a->mantisa->tam,var.a->exponente->tam);    
   else                               this->creaFlot(var.nivMax,*(var.d));   
   //this->copiaMInd(var.d->devAiSel());
   //d->cargaNiv(var.d->devNiv());
}

void MapsVar::copiaFormatoFijo(const MapsVar &var)
{
   if(var.a->rr&MAP_S_PUNTO_FIJO) this->creaFijo(var.nivMax,*(var.d),var.a->d->tam,var.a->d->coma);   
   else                           this->creaFijo(var.nivMax,*(var.d));   
   //this->copiaMInd(var.d->devAiSel());
   //d->cargaNiv(var.d->devNiv());
}

void MapsVar::borraAux()
{
   if(esAux){  
    if(esSubVar) return;
    if(d==NULL) return;
    d->cache->freeVar(a);//this->freeVar();//MAP_S_free_var(a);
    delete(d); 
    //delete(a); 
   }
}

void MapsVar::imprime()
{
   MapsIndice _ind;
   
   _ind=*this;//guarda los índices
   MAP_S_imprime_s_dato(a);
   *this=_ind;//recupera los índices
}

void MapsVar::imprimeInt()
{
   MapsVar q,aux;   
   int tamVar=this->devTamMant();
   
   aux=*this;
   q.creaSubQ(aux,tamVar-1);
   
   printf("\n");
   for(int i=0;i<tamVar;i++){
    if(q.lee(0)) printf("1");
    else         printf("0");
    aux<<=1; 
   }      
}

void MapsVar::imprimeFlot()
{
   MapsVar mant,exp;   

   mant.creaSubM(*this);
   exp.creaSubE(*this);
   mant.imprimeInt();
   exp.imprimeInt();
}

MAP_S_DATO *MapsVar::devDato()
{
   return a;
}


void MapsVar::ifCopy(MapsVar q,MapsVar var)
{
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),niv3=q.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   if(niv3<min) min=niv3;
   MAP_S_si_q_es_uno_copia_n(d->devEp(min),q.a,var.a,a);

   q.borraYActivaAux();   
   var.borraYActivaAux();   
}

void MapsVar::ifNotCopy(MapsVar q,MapsVar var)
{
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),niv3=q.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   if(niv3<min) min=niv3;
   MAP_S_si_q_es_cero_copia_n(d->devEp(min),q.a,var.a,a);
   
   q.borraYActivaAux();   
   var.borraYActivaAux();   
}

double MapsVar::lee(int ind)
{
   if(this->devTamMant()>64){//para poder leer valores de variables de mas de 64 bits
    MapsVar aux;
    aux.creaFlot(nivMax,*d,64,16);
    aux.copiaMInd(*this);
    aux=*this;
    return MAP_S_lee_flot_serie_n(d->devEp(0),aux.a,ind);
   }
   return MAP_S_lee_flot_serie_n(d->devEp(0),a,ind);
}

void MapsVar::escribe(int ind,double num)
{
   MAP_S_asig_flot_serie_n(d->devEp(0),a,num,ind);
}

void MapsVar::errorSoloFijo()
{
   printf("\nError: variable en coma flotante, donde se admite fijo\n");
   system("Pause");
   exit(1);
}   

void MapsVar::soloFijo()
{
   if(a->rr&MAP_S_PUNTO_FIJO) return;
   this->errorSoloFijo();
}

void MapsVar::soloFijo(const MapsVar &var)
{
   if((var.a->rr&MAP_S_PUNTO_FIJO)&&(a->rr&MAP_S_PUNTO_FIJO)) return;
   this->errorSoloFijo();
}

void MapsVar::errorSoloFlot()
{
   printf("\nError: variable en punto fijo, donde se admite flotante\n");
   system("Pause");
   exit(1);
}

void MapsVar::soloFlot()
{
   if(a->rr&MAP_S_PUNTO_FLOTANTE) return;
   this->errorSoloFlot();
}

int MapsVar::devNivMax()
{
   return nivMax;
}

int MapsVar::esFlot()
{
   if(a->rr&MAP_S_PUNTO_FLOTANTE) return 1;
   return 0;
}

void MapsVar::soloFlot(const MapsVar &var)
{
   if((var.a->rr&MAP_S_PUNTO_FLOTANTE)&&(a->rr&MAP_S_PUNTO_FLOTANTE)) return;
   this->errorSoloFlot();
}

int MapsVar::devTamMant()
{
   if(a->rr&MAP_S_PUNTO_FLOTANTE) return a->mantisa->tam;
   if(a->rr&MAP_S_PUNTO_FIJO) return a->d->tam;
   return 0;   
}

int MapsVar::devTamExp()
{
   if(a->rr&MAP_S_PUNTO_FLOTANTE) return a->exponente->tam;
   if(a->rr&MAP_S_PUNTO_FIJO) return a->d->tam;
   return 0;
}

int MapsVar::esQ()
{
   if(a->rr&MAP_S_PUNTO_FIJO) if(a->d->tam&1) return 1;    
   return 0;   
}

int MapsVar::esSr()
{
   return MAP_S_activa_sr();
}

int MapsVar::esSrb()
{
   return MAP_S_activa_srb();
}

void MapsVar::asignaUno()
{
   if(this->esSr()){//solo para sr
    *this=1;
    return;
   }
   if(a->rr&MAP_S_PUNTO_FLOTANTE){    
    MapsVar q,e,m;
    int i=this->devTamMant();
    q.creaSubQ(*this,i-3);
    e.creaSubE(*this);
    m.creaSubM(*this);
    e=-i+3;
    m=0;
    q=1;             
    return;
   }
   *this=1;
}

MapsVar MapsVar::devMantDcb()
{
   MapsVar aux,mant;
   int tamMant=this->devTamMant();

   aux.creaFijo(nivMax,*d,tamMant,0);
   mant.creaSubM(*this);

   aux=mant;
   aux.cambiaComa(tamMant-2);
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::devExpDcb()
{
   MapsVar aux,exp,aux2,dies;
   int tamMant=this->devTamMant();

   aux.creaFijo(nivMax,*d,tamMant,tamMant/2);
   aux2.creaFijo(nivMax,*d,tamMant,tamMant/2);
   dies.creaFlot(nivMax,*d);
   exp.creaSubE(*this);

   dies=10;
   aux2=tamMant-2;
   aux=(exp+aux2)/dies.log2();
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::devExpDcbFlot()
{
   MapsVar aux,exp,aux2,dies;
   int tamMant=this->devTamMant();

   aux.creaFlot(nivMax,*d);
   aux2.creaFijo(nivMax,*d,tamMant,tamMant/2);
   dies.creaFlot(nivMax,*d);
   exp.creaSubE(*this);

   dies=10;
   aux2=tamMant-2;
   aux=(exp+aux2)/dies.log2();
   
   aux.activaAux();
   return aux;
}

void MapsVar::devMantYExpDcb(MapsVar *mant,MapsVar *exp)
{
   MapsVar dies,aux,mantAux;
   int tamExp=this->devTamExp();

   aux.creaFlot(nivMax,*d);
   exp->creaFijo(nivMax,*d,tamExp,0);
   dies.creaFlot(nivMax,*d);

   mantAux=this->devMantDcb();
   mant->copiaFormato(mantAux);
   *mant=mantAux;
   aux=this->devExpDcbFlot();
   *exp=aux;
   dies=10;
   *mant*=(aux-*exp).pow10()/dies;
   ++*exp;
}


// --------- SOBRECARGA ----------

void MapsVar::operator=(MapsVar var)
{
   if(a==NULL){
    this->creaCopia(var);
   }else{   
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_copia_n(d->devEp(min),var.a,a); 
   }   
      
   var.borraYActivaAux();
}


void MapsVar::operator+=(const MapsVar &var)
{
   *this=*this+var;
}

void MapsVar::operator-=(const MapsVar &var)
{
   *this=*this-var;
}

void MapsVar::operator*=(const MapsVar &var)
{
   *this=*this*var;
}

void MapsVar::operator/=(const MapsVar &var)
{
   *this=*this/var;
}

void MapsVar::operator<<=(int num)
{
   *this=*this<<num;
}

void MapsVar::operator>>=(int num)
{
   *this=*this>>num;
}

void MapsVar::operator|=(const MapsVar &var)
{
   *this=*this|var;
}

void MapsVar::operator&=(const MapsVar &var)
{
   *this=*this&var;
}

void MapsVar::operator^=(const MapsVar &var)
{
   *this=*this^var;
}

void MapsVar::operator=(double num)
{
   int min,niv1=d->devNiv();
   if(this->devTamMant()>64){//para poder asignar valores a variables de mas de 64 bits
    MapsVar aux;
    aux.creaFlot(nivMax,*d,64,16);
    MAP_S_asig_flot_n(d->devEp(niv1),aux.a,num);
    *this=aux;
    return;
   }
   MAP_S_asig_flot_n(d->devEp(niv1),a,num);
   if(this->esFlot()) if(num) this->normaliza();//si es cero no normaliza
}

MapsVar MapsVar::operator+(MapsVar var)
{
   MapsVar aux=MapsVar(&var,this,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();

   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_suma_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);

   if(var.esFlot()) this->borraAux();
   else             var.borraAux();     
   var.activaAux();   
   return aux;
}

MapsVar MapsVar::operator-(MapsVar var)
{
   MapsVar aux=MapsVar(&var,this,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_resta_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   if(var.esFlot()) this->borraAux();
   else             var.borraAux();     
   if(!var.esAux)   var.activaAux();   
   return aux;
}

MapsVar MapsVar::operator*(MapsVar var)
{
   MapsVar aux=MapsVar(&var,this,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_multiplicacion_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   if(var.esFlot()) this->borraAux();
   else             var.borraAux();     
   if(!var.esAux)   var.activaAux();   
   return aux;
}

MapsVar MapsVar::operator/(MapsVar var)
{
   MapsVar aux=MapsVar(&var,this,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_division_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   if(var.esFlot()) this->borraAux();
   else             var.borraAux();     
   if(!var.esAux)   var.activaAux();   
   return aux;
}

MapsVar MapsVar::operator%(const MapsVar &var)
{
   MapsVar aux,var1,var2;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),tamVar=d->cache->devTamVar();
   
   if(niv1<niv2) min=niv1; else min=niv2;
   var1.creaFijo(nivMax,*d,tamVar,0);
   var2.creaFijo(nivMax,*d,tamVar,0); 
   aux.creaFijo(nivMax,*d,tamVar,0);
   var1=*this;
   var2=var;
      
   aux=var1-(var1/var2)*var2;
   aux.cambiaNiv(min);

   aux.activaAux();
   return aux;
}

void MapsVar::operator++()
{
   this->soloFijo();
   int i=d->devNiv();
   
   MAP_S_incremento_n(d->devEp(i),a);
}

void MapsVar::operator--()
{
   this->soloFijo();
   int i=d->devNiv();
   
   MAP_S_decremento_n(d->devEp(i),a);
}

MapsVar MapsVar::operator-()
{
   MapsVar aux;
   int i=d->devNiv();
   
   aux=*this;
   MAP_S_invierte_n(d->devEp(i),aux.a);
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator~()
{
   this->soloFijo();
   MapsVar aux=MapsVar(*this,1);
   int i=d->devNiv();
   
   MAP_S_not_n(d->devEp(i),a,aux.a);
   
   return aux;
}

MapsVar MapsVar::operator<<(int num)
{
   this->soloFijo();
   MapsVar aux;
   int i=d->devNiv();
   
   aux=*this;
   MAP_S_desplazamiento_i_n(d->devEp(i),aux.a,num);
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator>>(int num)
{
   this->soloFijo();
   MapsVar aux;
   int i=d->devNiv();
   
   aux=*this;
   MAP_S_desplazamiento_d_n(d->devEp(i),aux.a,num);
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator|(const MapsVar &var)//or
{
   this->soloFijo(var);
   MapsVar aux=MapsVar(var,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_or_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   return aux;
}

MapsVar MapsVar::operator&(const MapsVar &var)//and
{
   this->soloFijo(var);
   MapsVar aux=MapsVar(var,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_and_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   return aux;
}

MapsVar MapsVar::operator^(const MapsVar &var)//xor
{
   this->soloFijo(var);
   MapsVar aux=MapsVar(var,1);
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_xor_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   return aux;
}

MapsVar MapsVar::operator!()
{
   this->soloFijo();
   if(this->esQ()){
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();
   
    MAP_S_not_n(d->devEp(i),a,aux.a);
   
    return aux;
   }
   MapsVar aux,q1;
   int i=d->devNiv();
   
   aux.creaFijo(nivMax,*d,1,0);    
   q1.creaFijo(nivMax,*d,1,0);    
   q1.copiaContenido(*this);
   
   MAP_S_not_n(d->devEp(i),q1.a,aux.a);

   this->borraAux();   
   aux.activaAux();
   return aux;
}


MapsVar MapsVar::operator&&(const MapsVar &var)
{
   this->soloFijo(var);
   if(this->esQ()&(var.a->d->tam)){
    MapsVar aux=MapsVar(var,1);
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_and_n(d->devEp(min),a,var.a,aux.a);
    aux.cambiaNiv(min);
   
    this->borraAux();   
    return aux;
   }
   MapsVar aux,q1,q2;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(nivMax,*d,1,0);    
   q1.creaFijo(nivMax,*d,1,0);    
   q2.creaFijo(nivMax,*d,1,0);
   q1.copiaContenido(*this);
   q2=var;
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_and_n(d->devEp(min),q1.a,q2.a,aux.a);
   aux.cambiaNiv(min);

   this->borraAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator||(const MapsVar &var)
{
   this->soloFijo(var);
   if(this->esQ()&(var.a->d->tam)){
    MapsVar aux=MapsVar(var,1);
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_or_n(d->devEp(min),a,var.a,aux.a);
    aux.cambiaNiv(min);
   
    this->borraAux();   
    return aux;
   }
   MapsVar aux,q1,q2;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(nivMax,*d,1,0);    
   q1.creaFijo(nivMax,*d,1,0);    
   q2.creaFijo(nivMax,*d,1,0);
   q1.copiaContenido(*this);
   q2=var;
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_or_n(d->devEp(min),q1.a,q2.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   aux.activaAux();
   return aux;
}
       
MapsVar MapsVar::operator==(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(nivMax,*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_igual_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator!=(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(nivMax,*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_igual_n(d->devEp(min),a,var.a,aux.a);
   MAP_S_not_n(d->devEp(min),aux.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator<=(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(nivMax,*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_menor_o_igual_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator>=(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(nivMax,*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_mayor_o_igual_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator<(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(nivMax,*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_menor_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::operator>(MapsVar var)
{
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv();
   
   aux.creaFijo(nivMax,*d,1,0);    
   if(niv1<niv2) min=niv1; else min=niv2; 
   MAP_S_mayor_n(d->devEp(min),a,var.a,aux.a);
   aux.cambiaNiv(min);
   
   this->borraAux();   
   var.borraYActivaAux();   
   aux.activaAux();
   return aux;
}


void MapsVar::operator()(MapsVar q,const MapsVar &var)
{
   this->ifCopy(q,var);   
   q.activaAux();
}


/* Método de #MapsEspc */
void MapsVar::operator=(MapsEspc espc)
{
   int k,nPal=espc.devNPal(),nEle=espc.devNEle();

   espc.comparaFormato(this);// las variables tienen que tener el mismo formato
   espc.comienzoEscritura(*this);
   for(int j=0,k=0;j<nPal;j++){
    espc.cambiaIndPal(j);
    for(int i=0;i<nEle;i++,k++){
     espc.cambiaMIndNiv(i);
     espc.escribeInterno(k);
    }
   }
   espc.finEscritura(*this);

   espc.activaAux();
}

/* Método de #MapsDv */
void MapsVar::operator=(MapsDv dv)
{
   if(dv.devNiv()>nivMax) return;
   d->cargaNiv(dv.devNiv());
}

/* Método de #MapsNivel */
void MapsVar::operator=(MapsIndice _ind)
{
   for(int i=0;i<nivMax;i++) this->cambiaInd(i,_ind.devInd(i));
  
   _ind.activaAux();
}

/*
double MapsVar::operator[](int indElem)
{
   this->lee(indElem);
}

void MapsVar::operator()(int indElem,double num)
{  
   this->escribe(indElem,num);
}

void MapsVar::operator,(int ind)
{
   this->cambiaMInd(ind);
}
*/

MapsVar MapsVar::sqrt()
{
   MapsVar aux=MapsVar(*this,1);
   int i=d->devNiv();
   
   MAP_S_raiz_cuadrada_n(d->devEp(i),a,aux.a);
   
   return aux;
}

MapsVar MapsVar::isPositive()
{
   if(this->esSr()){//solo para sr
    MapsVar aux_q;
    int i=d->devNiv();   
    aux_q.creaFijoQ(nivMax,*d);
    MAP_S_mayor_o_igual_que_cero_n(d->devEp(i),a,aux_q.a);
    aux_q.activaAux();
    return aux_q;
   }
   MapsVar aux_q,q;
   int i=d->devNiv();
   
   aux_q.creaFijoQ(nivMax,*d);
   q.creaSubQ(*this,this->devTamMant()-1);
   MAP_S_not_n(d->devEp(i),q.a,aux_q.a);

   aux_q.activaAux();
   return aux_q;
}

MapsVar MapsVar::isNegative()
{
   if(this->esSr()){//solo para sr
    MapsVar aux_q;
    int i=d->devNiv();   
    aux_q.creaFijoQ(nivMax,*d);
    MAP_S_negativo_n(d->devEp(i),a,aux_q.a);
    aux_q.activaAux();
    return aux_q;
   }
   MapsVar aux_q,q;
   int i=d->devNiv();
   
   aux_q.creaFijoQ(nivMax,*d);
   q.creaSubQ(*this,this->devTamMant()-1);
   MAP_S_copia_n(d->devEp(i),q.a,aux_q.a);

   aux_q.activaAux();
   return aux_q;
}

MapsVar MapsVar::isZero()
{
   MapsVar aux_q;
   int i=d->devNiv();
   
   aux_q.creaFijoQ(nivMax,*d);
   MAP_S_si_es_cero_n(d->devEp(i),a,aux_q.a);

   aux_q.activaAux();
   return aux_q; 
}

MapsVar MapsVar::abs()
{
   MapsVar aux;

   aux.copiaFormato(*this);
   aux=*this;
   aux.ifCopy(aux.isNegative(),-aux);
   
   aux.activaAux();
   return aux; 
}

void MapsVar::normaliza()
{
   if(this->esSrb()) return;
   int i=d->devNiv();

   MAP_S_normaliza_n(d->devEp(i),a);
}


/***********************************************/


/* potencia x a la y
*/
MapsVar MapsVar::pow(MapsVar var)
{
   if(this->esSrb()){//solo para sr y srb
    MapsVar aux=MapsVar(&var,this,1);
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
 
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_pow_n(d->devEp(min),a,var.a,aux.a);
    aux.cambiaNiv(min);

    if(var.esFlot()) this->borraAux();
    else             var.borraAux();     
    if(!var.esAux)   var.activaAux();   
    return aux;
   }
   MapsVar x,y,x_m,x_e,n1,uno,aux,aux1,acum,q,aux1_e,q1;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),tamVar=d->cache->devTamVar();
   int rep,i;
   
   rep=tamVar-3;   
   if(niv1<niv2) min=niv1; else min=niv2; 
   x.creaFlot(nivMax,*d);
   y.creaFlot(nivMax,*d);
   aux.creaFlot(nivMax,*d);
   aux1.creaFlot(nivMax,*d);
   uno.creaFlot(nivMax,*d);
   acum.creaFlot(nivMax,*d);
   n1.creaFijo(nivMax,*d,tamVar,tamVar-2);
   q1.creaFijoQ(nivMax,*d);
   q.creaSubQ(n1,tamVar-2);
   aux1_e.creaSubE(aux1);

   x=*this;
   y=var;
   x_m.creaSubM(x);
   x_e.creaSubE(x);
   
   uno.asignaUno();
   aux=(y-uno)*x_m.logInt2()+x_e*y;
   x_e=aux;   
   aux1=aux-x_e;
   
   q1=aux1.isNegative();
   aux1=aux1.abs();
   n1=aux1;
   acum=1;
   aux1.asignaUno();
   ++aux1_e;
   i=0;
   do{
    aux1=aux1.sqrt();
    n1<<=1;
    acum.ifCopy(q,acum*aux1);
    i++;   
   }while(i<rep);
   acum.ifCopy(q1,uno/acum);   
   aux=x*acum;
   aux.cambiaNiv(min);
   
   var.activaAux();
   aux.activaAux();
   return aux;
}

/* potencia x a la y
*/
MapsVar MapsVar::powInt(MapsVar var)
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(&var,this,1);
    int min,niv1=d->devNiv(),niv2=var.d->devNiv();
 
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_pow_n(d->devEp(min),a,var.a,aux.a);
    aux.cambiaNiv(min);

    if(var.esFlot()) this->borraAux();
    else             var.borraAux();     
    if(!var.esAux)   var.activaAux();   
    return aux;
   }
   MapsVar xpot,y_q,acum,x,y,x_e,y_e,negativo;
   int min,niv1=d->devNiv(),niv2=var.d->devNiv(),tamVar=var.devTamMant();
   int rep,i;
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   rep=tamVar-2;
   y.creaFijo(nivMax,*d,tamVar,0);
   y_q.creaSubQ(y,0);
   negativo.creaFijoQ(nivMax,*d);
   x.copiaFormatoFlot(*this);
   x=*this;
   y=var;   
   negativo=y.isNegative();
   y.ifCopy(negativo,-y);//si es negativo, lo pasa a positivo
   
   xpot=x;
   acum.copiaFormatoFlot(x);
   acum=1;
   //parte entera
   i=0;
   do{
    acum.ifCopy(y_q,acum*xpot);
    y>>=1;
    xpot*=xpot;
    i++;
   }while(i<rep);   
   acum.cambiaNiv(min);
   
   xpot.asignaUno();
   acum.ifCopy(negativo,xpot/acum);//si var es negativo, el resultado es el recíproco
   
   var.activaAux();
   acum.activaAux();
   return acum;
}

/* potencia 2 a la y
*/
MapsVar MapsVar::pow2()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_pow2_n(d->devEp(i),a,aux.a);   
    return aux;
   }
   MapsVar aux;
   
   aux.copiaFormatoFlot(*this);   
   aux=2;
   aux=aux.pow(*this);
   
   aux.activaAux();
   return aux;
}

/* potencia 10 a la y
*/
MapsVar MapsVar::pow10()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_pow10_n(d->devEp(i),a,aux.a);   
    return aux;
   }
   MapsVar aux;
   
   aux.copiaFormatoFlot(*this);   
   aux=10;
   aux=aux.pow(*this);
   
   aux.activaAux();
   return aux;
}

MapsVar MapsVar::logInt2()
{
   MapsVar b,acum,acumAux,q,n1,n2,n3,n4,sub;
   int tamVar=d->cache->devTamVar();
   int repm,i,j,tam,_nivMax;
   MapsDv dv=*d;
   
   _nivMax=nivMax;
   b.creaFijo(_nivMax,dv,tamVar,0);
   acum.creaFijo(_nivMax,dv,tamVar,0);
   acumAux.creaFijo(_nivMax,dv,tamVar,0);
   n1.creaFijo(_nivMax,dv,tamVar,0);
   n2.creaFijo(_nivMax,dv,tamVar,0);
   n3.creaFijo(_nivMax,dv,tamVar,0);
   n4.creaFijo(_nivMax,dv,tamVar,0);
   q.creaFijoQ(_nivMax,dv);
   tam=this->devTamMant();
   b=*this;
   
   for(i=1,j=0;j<32;j++,i<<=1) if(tam&i) break;
   
   i>>=1;
   j--;
   n2=0;
   n3=0;
   sub.creaSubQ(n3,j);
   sub=1;
   acum=1;
   acumAux=acum;
   for(;j>=0;j--,i>>=1){
    MapsVar qAux;
    n1=0;
    qAux.creaSubQ(n1,i);
    qAux=1;
    acumAux*=n1;
    q=acumAux<=b;
    n2.ifCopy(q,n2|n3);
    acum.ifCopy(q,acum*n1);
    acumAux.ifCopy(!q,acum);
    n3>>=1;
   }   

   repm=tamVar-2;
   acumAux=acum;
   acum.creaFlot(_nivMax,dv);
   acum=acumAux;
   acumAux=b;
   b.creaFlot(_nivMax,dv);
   b=acumAux;
   acumAux.creaFlot(_nivMax,dv);
   acumAux=acum;
   n1.creaFlot(_nivMax,dv);
   n1.asignaUno();
   sub.creaSubE(n1);
   ++sub;
   sub.creaSubQ(n3,tamVar-3);
   sub=1;   
   n4=0;   
   for(i=0;i<repm;i++){
    n1=n1.sqrt();
    acumAux*=n1;
    q=acumAux<=b;
    n4.ifCopy(q,n4|n3);
    acum.ifCopy(q,acum*n1);
    acumAux.ifCopy(!q,acum);
    n3>>=1;
   }         
   sub.creaSubM(acum);
   sub=n2;
   sub.creaSubE(acum);
   sub=0;
   acumAux.asignaUno();
   acum*=acumAux;//normaliza
   sub.creaSubM(acumAux);
   sub=n4;
   sub.creaSubE(acumAux);
   sub=-repm;
   acum=acum+acumAux;
  
   acum.activaAux(); 
   return acum;
}

/* Logaritmo de base 2
*/
MapsVar MapsVar::log2()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();    
    MAP_S_log2_n(d->devEp(i),a,aux.a);   
    return aux;   
   }
   MapsVar aux,aux_m,aux_e;
   
   aux.copiaFormatoFlot(*this);
   aux_m.creaSubM(aux);
   aux_e.creaSubE(aux);
   aux=*this;
   
   aux=aux_m.logInt2()+aux_e;
   
   aux.activaAux();
   return aux;
}

/* Logaritmo de base x
*/
MapsVar MapsVar::logx(MapsVar base)
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(&base,this,1);
    int min,niv1=d->devNiv(),niv2=base.d->devNiv();
 
    if(niv1<niv2) min=niv1; else min=niv2; 
    MAP_S_logx_n(d->devEp(min),a,base.a,aux.a);
    aux.cambiaNiv(min);

    if(base.esFlot()) this->borraAux();
    else              base.borraAux();     
    if(!base.esAux)   base.activaAux();   
    return aux;
   }
   MapsVar aux;
   int min,niv1=d->devNiv(),niv2=base.d->devNiv();
   
   if(niv1<niv2) min=niv1; else min=niv2; 
   aux.copiaFormatoFlot(*this);
   aux=base;
   aux=this->log2()/aux.log2();
   aux.cambiaNiv(min);
   
   base.activaAux();
   aux.activaAux();
   return aux;
}

/* Logaritmo natural
*/
MapsVar MapsVar::ln()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_ln_n(d->devEp(i),a,aux.a);   
    return aux;
   }
   MapsVar aux;
   
   aux.copiaFormatoFlot(*this);
   aux=2.7182818284590452354L;//aux=e;
   aux=this->log2()/aux.log2();
   
   aux.activaAux();
   return aux;
}

/* para el cálculo del seno y el coseno
*/
void MapsVar::sinAndCos(MapsVar *sr,MapsVar *cr)
{
   MapsVar ang,ang_q,sa,ca,sen,cos,uno;
   MapsVar sen_e,cos_e;
   int i,rep,tamVar=d->cache->devTamVar();

   cos.creaFlot(nivMax,*d);
   sen.creaFlot(nivMax,*d);
   sa.creaFlot(nivMax,*d);
   ca.creaFlot(nivMax,*d);
   uno.creaFlot(nivMax,*d);
   ang.creaFijo(nivMax,*d,tamVar,tamVar-2);
   ang_q.creaSubQ(ang,tamVar-2);

   ang=*this;
   rep=tamVar-3;

   sen_e.creaSubE(sen);
   cos_e.creaSubE(cos);
   
   uno.asignaUno();
   sa=1;
   ca=0;
   *sr=0;
   *cr=1;
   sr->ifCopy(ang_q,sa);
   cr->ifCopy(ang_q,ca);
   sa=*sr;
   ca=*cr;
   i=0;
   cos=0;
   do{
    sen=uno-cos;
    --sen_e;
    sen=sen.sqrt();
    cos=uno+cos;
    --cos_e;
    cos=cos.sqrt();

    ang<<=1;
    sr->ifCopy(ang_q,sa*cos+sen*ca);
    cr->ifCopy(ang_q,ca*cos-sa*sen);
    sa.ifCopy(ang_q,*sr);
    ca.ifCopy(ang_q,*cr);
    i++;
   }while(i<rep);
}

/* calcula la rotación en el rango de 360 grados, dependiendo de la escala, 
por ejemplo Pi, o grados
*/
void MapsVar::quitaRot(const MapsVar &escala)
{
   MapsVar esc,ent,aux;
   int tamVar=d->cache->devTamVar();
   
   esc.creaFlot(nivMax,*d);
   aux.creaFlot(nivMax,*d);
   ent.creaFijo(nivMax,*d,tamVar,0);
   esc=escala;
   
   ent=*this/esc;
   aux=ent;
   *this-=esc*aux;
}

/* Calcula el seno y el coseno a partir 
de un ángulo y una escala
*/
MapsVar MapsVar::escalaSinAndCos(const MapsVar &escala,MapsVar *sen,MapsVar *cos)
{
   MapsVar aux2,aux2_e,q1,q2,*ang,*esc;
   
   aux2.creaFlot(nivMax,*d);
   aux2_e.creaSubE(aux2);
   q1.creaFijoQ(nivMax,*d);
   q2.creaFijoQ(nivMax,*d);

   ang=cos;
   esc=sen;
   *esc=escala;//grados
   *ang=*this;
   ang->quitaRot(*esc);//deja el rango de 0 a 360 grados
   //aux2=0;
   //ang->ifCopy(*ang<aux2,*esc-*ang);//pasa a positivo
   ang->ifCopy(ang->isNegative(),*esc+*ang);//pasa a positivo
   aux2=*esc;
   --aux2_e;//180 grados
   q1=*ang<=aux2;//primer y segundo cuadrante
   --aux2_e;//90 grados
   q2=(*ang>=(*esc-aux2))||(*ang<=aux2);//primer y cuarto cuadrante
   ang->ifCopy((q1)&&(!q2),aux2+aux2-*ang);//segundo cuadrante
   ang->ifCopy((!q1)&&(!q2),*ang-aux2-aux2);//tercer cuadrante
   ang->ifCopy((!q1)&&(q2),*esc-*ang);//cuarto cuadrante
   
   *ang=*ang/aux2;//ang esta en el rango de 0 a 90 grados, o 0 a pi/2
   ang->sinAndCos(sen,cos);
   sen->ifCopy(!q1,-*sen);
   cos->ifCopy(!q2,-*cos);
}


/* coseno
*/
MapsVar MapsVar::cos()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_cos_n(d->devEp(i),a,aux.a);   
    return aux;
   }
   MapsVar escala,sen,cos;
   
   escala.creaFlot(nivMax,*d);
   sen.creaFlot(nivMax,*d);
   cos.creaFlot(nivMax,*d);

   //escala=360;// en grados
   escala=6.283185307179586476925286766559;// en radianes, 2 PI
   this->escalaSinAndCos(escala,&sen,&cos);
  
   cos.activaAux();
   return cos;
}

/* seno
*/
MapsVar MapsVar::sin()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_sin_n(d->devEp(i),a,aux.a);   
    return aux;
   }   
   MapsVar escala,sen,cos;
   
   escala.creaFlot(nivMax,*d);
   sen.creaFlot(nivMax,*d);
   cos.creaFlot(nivMax,*d);

   //escala=360;// en grados
   escala=6.283185307179586476925286766559;// en radianes, 2 PI
   this->escalaSinAndCos(escala,&sen,&cos);
  
   sen.activaAux();
   return sen;
}

/* tangente
*/
MapsVar MapsVar::tan()
{
   if(this->esSrb()){//solo para sr
    MapsVar aux=MapsVar(*this,1);
    int i=d->devNiv();   
    MAP_S_tan_n(d->devEp(i),a,aux.a);   
    return aux;
   }
   MapsVar escala,sen,cos;
   
   escala.creaFlot(nivMax,*d);
   sen.creaFlot(nivMax,*d);
   cos.creaFlot(nivMax,*d);

   //escala=360;// en grados
   escala=6.283185307179586476925286766559;// en radianes, 2 PI
   this->escalaSinAndCos(escala,&sen,&cos);
  
   sen=sen/cos;
   sen.activaAux();
   return sen;
}


/* #MapsEspc
*/

MapsEspc::MapsEspc()
{
   map=NULL;
   ep=NULL;
   actDir=0;
   actPos=1;
   pos=0;   
   esFlot=0;
   tamMant=0;
   coma=0;
   celdasMant=0;
   celdasExp=0;
   nPal=0;
   nEle=0;
   nEleTotal=0;//cantidad total de elementos
   mant=NULL;
   exp=NULL;
   esAux=0;   
}

MapsEspc::~MapsEspc()
{
   if(esAux) return;   
   int i;
   
   for(i=0;i<nEleTotal;i++) delete(mant[i]);
   if(nEleTotal) delete(mant);
   if(esFlot){
    for(i=0;i<nEleTotal;i++) delete(exp[i]);
    if(nEleTotal) delete(exp);
   }       
   if(nEleTotal) delete(activaNivel);
   if(nEleTotal) delete(tamSpcDir);
   if(nEleTotal) delete(despSpcDir);
   if(nEleTotal) delete(despSpcDirComp);
   if(nEleTotal) delete(mascSpcDir);
   if(nEleTotal) delete(mascSpcDir2);
}

void MapsEspc::recet()
{
   int i;

   for(i=0;i<nEleTotal;i++) delete(mant[i]);
   if(nEleTotal) delete(mant);
   if(esFlot){
    for(i=0;i<nEleTotal;i++) delete(exp[i]);
    if(nEleTotal) delete(exp);
   }       
   if(nEleTotal) delete(activaNivel);
   if(nEleTotal) delete(tamSpcDir);
   if(nEleTotal) delete(despSpcDir);
   if(nEleTotal) delete(despSpcDirComp);
   if(nEleTotal) delete(mascSpcDir);
   if(nEleTotal) delete(mascSpcDir2);
   map=NULL;
   ep=NULL;
   actDir=0;
   actPos=1;
   pos=0;   
   esFlot=0;
   tamMant=0;
   coma=0;
   celdasMant=0;
   celdasExp=0;
   nPal=0;
   nEle=0;
   nEleTotal=0;//cantidad total de elementos
   mant=NULL;
   exp=NULL;
   esAux=0;   
}

void MapsEspc::errorInicializa()
{
   printf("\nError: falta inicializar. \n");
   system("Pause");
   exit(1);
}

void MapsEspc::errorFormato()
{
   printf("\nError: el formato de la variable tiene que ser igual. \n");
   system("Pause");
   exit(1);
}

void MapsEspc::comparaFormato(MapsVar *var)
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

void MapsEspc::activaAux()
{
   esAux=1;
}

int MapsEspc::devNPal()
{
   return nPal;
}

int MapsEspc::devNEle()
{
   return nEle;
}

void MapsEspc::cambiaIndPal(int ind)
{
   dir&=mascIndice;   
   dir|=ind<<despIndice;
}

void MapsEspc::cambiaIndCel(int ind)
{
   dir&=mascIncDir;   
   dir|=(ind<<despIncDir)&mascIncDir2;
}

void MapsEspc::cambiaIndNiv(int nivel,int ind)
{
   dir&=mascSpcDir[nivel];   
   dir|=(ind<<despSpcDirComp[nivel])&(mascSpcDir2[nivel]);
}


void MapsEspc::cambiaMIndNiv(int ind)
{
   int i,indice,niv=d.devNiv();
   
   indice=ind;
   for(i=niv;i>0;i--){   
    this->cambiaIndNiv(i,indice);
    if(activaNivel[i]) indice>>=despSpcDir[i];
   }
}

void MapsEspc::calculaDir(MapsVar *var)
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

void MapsEspc::creaMemoria(MapsVar *var)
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

void MapsEspc::comienzoLectura(MapsVar var)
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
                                                                
   var.activaAux();
}

void MapsEspc::finLectura(MapsVar var)
{
   MAP_S_eysc_restaura_n(ep,pos);
   
   var.activaAux();
}

void MapsEspc::comienzoEscritura(MapsVar var)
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
                                                                
   var.activaAux();
}

void MapsEspc::finEscritura(MapsVar var)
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
   
   var.activaAux();
}

void MapsEspc::leeInterno(int ind)
{
   int celdas=celdasExp+celdasMant-1,j;
   
   for(int i=0;i<celdasMant;i++){
    this->cambiaIndCel(celdas-i);
    mant[ind][i]=lee_bloque_MAP(map,dir);
   }
   if(!esFlot) return;
   for(int i=celdasMant,j=0;i<=celdas;i++,j++){
    this->cambiaIndCel(celdas-i);
    exp[ind][j]=lee_bloque_MAP(map,dir);
   } 
}

void MapsEspc::escribeInterno(int ind)
{
   int celdas=celdasExp+celdasMant-1,j;

   if(esFlot)
    for(int i=0;i<=celdasExp;i++){
     this->cambiaIndCel(celdas-i);
     escribe_bloque_MAP(map,dir,exp[ind][i]);
    } 
   for(int i=celdasExp,j=0;i<=celdas;i++,j++){
    this->cambiaIndCel(celdas-i);
    escribe_bloque_MAP(map,dir,mant[ind][j]);
   } 
}

void MapsEspc::transformaDeFlotante64(double numero,long long int *n64,int tam,int *n32,int tam_e)
{
   double e,m;
   long double lm;

   MAP_convierte_flotante_d_en_exponente_y_mantisa_cc(numero,&e,&m,tam);
   lm=m;
   *n64=(long long int)lm;
   *n32=(int)e;
}

void MapsEspc::transformaDeFlotante32(double numero,int *n32,int tam,int *e32,int tam_e)
{
   double e,m;

   MAP_convierte_flotante_d_en_exponente_y_mantisa_cc(numero,&e,&m,tam);
   *n32=(int)m;
   *e32=(int)e;
}

double MapsEspc::transformaAFlotante64(unsigned long long int n64,int tam,unsigned int n32,int tam_e)
{
   double numero;
   long long int _n64=(long long int)n64;
   int _n32=(int)n32;
   
   if(tam<64){
    if(n64&(1LL<<(tam-1))){//negativo
     _n64=-1;
     _n64&=~((1LL<<tam)-1);
     _n64|=n64;
    }
   }   
   if(tam_e<32){
    if(n32&(1<<(tam_e-1))){//negativo
     _n32=-1;
     _n32&=~((1<<tam_e)-1);
     _n32|=n32;
    }
   }   
   MAP_convierte_exponente_y_mantisa_en_flotante_d((double)_n32,(double)_n64,&numero);

   return numero;
}

float MapsEspc::transformaAFlotante32(unsigned int n32,int tam,unsigned int e32,int tam_e)
{
   double numero;
   int _n32=(int)n32;
   int _e32=(int)e32;
   
   if(tam<32){
    if(n32&(1<<(tam-1))){//negativo
     _n32=-1;
     _n32&=~((1<<tam)-1);
     _n32|=n32;
    }
   }   
   if(tam_e<32){
    if(e32&(1<<(tam_e-1))){//negativo
     _e32=-1;
     _e32&=~((1<<tam_e)-1);
     _e32|=e32;
    }
   }
   MAP_convierte_exponente_y_mantisa_en_flotante_d((double)_e32,(double)_n32,&numero);

   return (float)numero;
}


double MapsEspc::lee(int ind)
{
   unsigned long long int n64=0;
   unsigned int n32=0;
   int tam,tam_e,i;
   
   tam=celdasMant<<3;// no tiene en cuenta cuando es menor de 8 bits
   tam_e=celdasExp<<3;
   for(i=0;i<celdasMant;i++){
    n64|=((unsigned long long int)mant[ind][i])<<(i<<3);
   }
   if(esFlot)
    for(i=0;i<celdasExp;i++){
     n32|=((unsigned int)exp[ind][i])<<(i<<3);
    }
   else{
    tam_e=8;
    n32=-coma;
   } 
   return this->transformaAFlotante64(n64,tamMant,n32,tam_e);
}

void MapsEspc::escribe(int ind,double num)
{
   long long int n64;
   int e32,n32;
   int /*tam,*/tam_e,i;
   
   //tam=celdasMant<<3;// no tiene en cuenta cuando es menor de 8 bits
   tam_e=celdasExp<<3;
   if(tamMant==64){
    this->transformaDeFlotante64(num,&n64,tamMant,&e32,tam_e);
    if(!esFlot){
     int dif=e32+coma;
     if(dif<0){
      dif=-dif;     
      if(dif<64) n64>>=dif;
      else n64>>=63;
     }
     else{
      if(dif<64) n64<<=dif;
      else n64=0;
     }
    }
    for(i=0;i<celdasMant;i++){
     mant[ind][i]=(unsigned char)(n64>>(i<<3));
    }
   }
   else{
    if(tamMant>64) return;// error, no puede convertir mas de 64 bits
    this->transformaDeFlotante32(num,&n32,tamMant,&e32,tam_e);
    if(!esFlot){
     int dif=e32+coma;
     if(dif<0){
      dif=-dif;     
      if(dif<32) n32>>=dif;
      else n32>>=31;
     }
     else{
      if(dif<32) n32<<=dif;
      else n32=0;
     }
    }
    for(i=0;i<celdasMant;i++){
     mant[ind][i]=(unsigned char)(n32>>(i<<3));
    }   
   }
   if(esFlot)
    for(i=0;i<celdasExp;i++){
     exp[ind][i]=(unsigned char)(e32>>(i<<3));
    }   
}


// Sobrecarga

void MapsEspc::operator=(MapsEspc *espc)
{
   map        =       espc->map;
   ep         =       espc->ep;

   dirDato    =       espc->dirDato;
   tamIndice  =       espc->tamIndice;
   despIndice =       espc->despIndice;
   mascIndice =       espc->mascIndice;
   mascIndice2=       espc->mascIndice2;
   tamIncDir  =       espc->tamIncDir;
   despIncDir =       espc->despIncDir;
   mascIncDir =       espc->mascIncDir;
   mascIncDir2=       espc->mascIncDir2;
   activaNivel=       espc->activaNivel;
   tamSpcDir  =       espc->tamSpcDir;
   despSpcDir =       espc->despSpcDir;
   despSpcDirComp=    espc->despSpcDirComp;
   mascSpcDir =       espc->mascSpcDir;
   mascSpcDir2=       espc->mascSpcDir2;
   spcDir     =       espc->spcDir;

   dir        =       espc->dir;
   
   esAux      =       espc->esAux;
   actDir     =       espc->actDir;
   actPos     =       espc->actPos;
   pos        =       espc->pos;
   esFlot     =       espc->esFlot;
   d          =       espc->d;
   celdasMant =       espc->celdasMant;
   celdasExp  =       espc->celdasExp;
   nPal       =       espc->nPal;
   nEle       =       espc->nEle;
   nEleTotal  =       espc->nEleTotal;
   mant       =       espc->mant;
   exp        =       espc->exp;
}

void MapsEspc::operator=(MapsEspc espc)
{
   this->recet();
   *this=&espc;   
   espc.activaAux();
}

void MapsEspc::operator=(MapsVar var)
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

   var.activaAux();
}

/* #MapsIndice
*/

MapsIndice::MapsIndice()
{
   nivMax=0;
   indices=NULL;
}

MapsIndice::~MapsIndice()
{
   if(!nivMax) return;
   delete(indices);
}

void MapsIndice::recet()
{
   if(!nivMax) return;
   delete(indices);
   nivMax=0;
   indices=NULL;
}

void MapsIndice::activaAux()
{
   nivMax=0;
}

void MapsIndice::cambiaInd(int niv,int ind)
{
   if(niv>=nivMax) return;
   indices[niv]=ind;
}

void MapsIndice::cambiaInd(MapsDv &dv,int ind)
{
   if(dv.devNiv()>=nivMax) return;
   indices[dv.devNiv()]=ind;
}

int MapsIndice::devInd(int niv)
{
   if(niv>=nivMax) return 0;
   return indices[niv];
}

int MapsIndice::devInd(MapsDv &dv)
{
   if(dv.devNiv()>=nivMax) return 0;
   return indices[dv.devNiv()];
}

int MapsIndice::devTamNiv(int niv)
{
   return nivel.devTamNiv(niv);
}

int MapsIndice::devNivMax()
{
   return nivMax;
}

void MapsIndice::cambiaMInd(int ind)
{
   int _ind=ind,tamNiv;
   unsigned int mascara;
      
   for(int i=nivMax-1;i>=0;i--){
    tamNiv=nivel.devTamNiv(i);
    mascara=tamNiv-1;
    this->cambiaInd(i,_ind&mascara);
    for(int j=0;(j<32)&&(!(tamNiv&1<<j));j++,_ind>>=1);    
   } 
}

void MapsIndice::copiaMInd(MapsVar var)
{
   for(int i=0;i<nivMax;i++) indices[i]=var.devInd(i);
   
   var.activaAux();
}
   
// Sobrecarga

void MapsIndice::operator=(MapsVar var)
{
   this->recet();
   nivel=var.devNivel();
   nivMax=var.devNivMax();
   indices=new int[nivMax];   
   this->copiaMInd(var);

   var.activaAux();
}

/* #MapsDimensionBin
*/

MapsDimensionBin::MapsDimensionBin()
{
   elementos=1;
   niveles=0;   
}

void MapsDimensionBin::errorCont()
{
   printf("\nError: previa definicion de niveles \n");
   system("Pause");
   exit(1);
}

int MapsDimensionBin::devElementos()
{
   return elementos;
}

int MapsDimensionBin::devNiveles()
{
   return niveles;
}

void MapsDimensionBin::cargaElementos(int _elementos)
{
   elementos=MAP_S_calcula_valor_minimo_potencia_de_dos(_elementos);
}

void MapsDimensionBin::creaBloque()
{
   MapsDimension *dim=this;   
   
   if(this->devCont()) this->errorCont();
   for(niveles=0;(niveles<32)&&(!(elementos&(1<<niveles)));niveles++);   
   for(int i=0;i<niveles;i++) (*this)[2];
   
   dim->creaBloque();   
}

void MapsDimensionBin::creaBloque(int num_pal, int tam_var, int _separacion)
{
   MapsDimension *dim=this;  

   if(this->devCont()) this->errorCont();
   for(niveles=0;(niveles<32)&&(!(elementos&(1<<niveles)));niveles++);   
   for(int i=0;i<niveles;i++) (*this)[2];
   
   dim->creaBloque(num_pal,tam_var,_separacion);   
}

void MapsDimensionBin::creaBloqueBinario(int _elementos)
{
   elementos=MAP_S_calcula_valor_minimo_potencia_de_dos(_elementos);
   this->creaBloque();
}

/* #MapsVarBin
*/
void MapsVarBin::errorNoEsBinario()
{
   printf("\nError: no es un sistema con dimensiones de dos elementos\n");
   system("Pause");
   exit(1);
}

void MapsVarBin::calculaDatos()
{  
   MapsDv dv=this->devNivel();
   niveles=dv.devNiv();   
   elem=1<<niveles;
}

MapsVarBin::MapsVarBin()
{
   elem=0;
   niveles=0;
}

int MapsVarBin::devElem()
{
   return elem;
}

int MapsVarBin::devNiveles()
{
   return niveles;
}

void MapsVarBin::creaSubM(const MapsVar &var)
{
   MapsVar *varBase=this;
   
   varBase->creaSubM(var);
   this->calculaDatos();
}

void MapsVarBin::creaSubE(const MapsVar &var)
{
   MapsVar *varBase=this;
   
   varBase->creaSubE(var);
   this->calculaDatos();
}

void MapsVarBin::creaSubQ(const MapsVar &var,int pos)
{
   MapsVar *varBase=this;
   
   varBase->creaSubQ(var,pos);
   this->calculaDatos();
}

void MapsVarBin::creaSubQE(const MapsVar &var,int pos)
{
   MapsVar *varBase=this;
   
   varBase->creaSubQE(var,pos);
   this->calculaDatos();
}

void MapsVarBin::creaFijo(MapsDv _d,int tam, int coma)
{
   MapsVar *varBase=this;
   
   varBase->creaFijo(_d,tam,coma);
   this->calculaDatos();
}

void MapsVarBin::creaFlot(MapsDv _d,int mant, int exp)
{
   MapsVar *varBase=this;
   
   varBase->creaFlot(_d,mant,exp);
   this->calculaDatos();
}

void MapsVarBin::creaFijo(MapsDv _d)
{
   MapsVar *varBase=this;
   
   varBase->creaFijo(_d);
   this->calculaDatos();
}

void MapsVarBin::creaFlot(MapsDv _d)
{
   MapsVar *varBase=this;
   
   varBase->creaFlot(_d);
   this->calculaDatos();
}

void MapsVarBin::creaFijoQ(MapsDv _d)
{
   MapsVar *varBase=this;
   
   varBase->creaFijoQ(_d);
   this->calculaDatos();
}

void MapsVarBin::cargaIndices()
{
   MapsVarBin n2;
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

MapsVarBin MapsVarBin::desplazaIzq()
{
   MapsVarBin aux;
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
   
   aux.activaAux();
   return aux;
}

MapsVarBin MapsVarBin::desplazaDer()
{
   MapsVarBin aux;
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
   
   aux.activaAux();
   return aux;
}
 

// Sobrecarga
void MapsVarBin::operator=(const MapsVar &var)
{
   MapsVar *varBase=this;

   *varBase=var;
}

void MapsVarBin::operator=(double num)
{
   MapsVar *varBase=this;

   *varBase=num;
}

void MapsVarBin::operator=(const MapsEspc &espc)
{
   MapsVar *varBase=this;

   *varBase=espc;
}

void MapsVarBin::operator=(const MapsDv &dv)
{
   MapsVar *varBase=this;

   *varBase=dv;
}

void MapsVarBin::operator=(const MapsIndice &_ind)
{
   MapsVar *varBase=this;

   *varBase=_ind;
}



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

void MapsVm::creaFijo(int _nivMax,const MapsDv &_d,int tam, int coma)
{
   vm.creaFijo(_nivMax,_d,tam,coma);
}

void MapsVm::creaFlot(int _nivMax,const MapsDv &_d,int mant, int exp)
{
   vm.creaFlot(_nivMax,_d,mant,exp);
}

void MapsVm::creaFijo(int _nivMax,const MapsDv &_d)
{
   vm.creaFijo(_nivMax,_d);
}

void MapsVm::creaFlot(int _nivMax,const MapsDv &_d)
{
   vm.creaFlot(_nivMax,_d);
}

void MapsVm::creaFijoQ(int _nivMax,const MapsDv &_d)
{
   vm.creaFijoQ(_nivMax,_d);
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


void MapsVm::ifCopy(const MapsVm &q,const MapsVm &var)
{
   vm.ifCopy(q.vm,var.vm);
}

void MapsVm::ifNotCopy(const MapsVm &q,const MapsVm &var)
{
   vm.ifNotCopy(q.vm,var.vm);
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

void MapsEspc::operator=(MapsVm &var)
{
   MapsVar *aux=var.devVm();   
   *this=*aux;
}


/* #MapsAsociativo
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



/* #MapsVmBin
*/
MapsVarBin *MapsVmBin::devVmBin()
{
   return &vm;
}

MapsVmBin::MapsVmBin()
{
}

MapsVmBin::~MapsVmBin()
{
}

MapsVmBin::MapsVmBin(const MapsVmBin &var)
{
   vm=var.vm;
}

MapsDv MapsVmBin::devNivel()
{
   return vm.devNivel();
}

void MapsVmBin::cambiaNiv(int nivel)
{
   vm.cambiaNiv(nivel);
}

void MapsVmBin::cambiaNivMax()
{
   vm.cambiaNivMax();
}

void MapsVmBin::cambiaNiv(const MapsDv &dv)
{
   vm.cambiaNiv(dv);
}

void MapsVmBin::cambiaInd(int nivel,int ind)
{
   vm.cambiaInd(nivel,ind);
}

void MapsVmBin::cambiaInd(const MapsDv &dv,int ind)
{
   vm.cambiaInd(dv,ind);
}

void MapsVmBin::cambiaInd(int ind)
{
   vm.cambiaInd(ind);
}

int MapsVmBin::devInd(int nivel)
{
   return vm.devInd(nivel);
}

void MapsVmBin::cambiaMInd(int ind)
{
   vm.cambiaMInd(ind);
}

void MapsVmBin::copiaMInd(const MapsVmBin &var)
{
   vm.copiaMInd(var.vm);
}

void MapsVmBin::creaSubM(const MapsVmBin &var)
{
   vm.creaSubM(var.vm);
}

void MapsVmBin::creaSubE(const MapsVmBin &var)
{
   vm.creaSubE(var.vm);
}

void MapsVmBin::creaSubQ(const MapsVmBin &var,int pos)
{
   vm.creaSubQ(var.vm,pos);
}

void MapsVmBin::creaSubQE(const MapsVmBin &var,int pos)
{
   vm.creaSubQE(var.vm,pos);
}

void MapsVmBin::creaFijo(const MapsDv &_d,int tam, int coma)
{
   vm.creaFijo(_d,tam,coma);
}

void MapsVmBin::creaFlot(const MapsDv &_d,int mant, int exp)
{
   vm.creaFlot(_d,mant,exp);
}

void MapsVmBin::creaFijo(const MapsDv &_d)
{
   vm.creaFijo(_d);
}

void MapsVmBin::creaFlot(const MapsDv &_d)
{
   vm.creaFlot(_d);
}

void MapsVmBin::creaFijoQ(const MapsDv &_d)
{
   vm.creaFijoQ(_d);
}

/*
void MapsVmBin::creaFijo(int _nivMax,const MapsDv &_d,int tam, int coma)
{
   vm.creaFijo(_nivMax,_d,tam,coma);
}

void MapsVmBin::creaFlot(int _nivMax,const MapsDv &_d,int mant, int exp)
{
   vm.creaFlot(_nivMax,_d,mant,exp);
}

void MapsVmBin::creaFijo(int _nivMax,const MapsDv &_d)
{
   vm.creaFijo(_nivMax,_d);
}

void MapsVmBin::creaFlot(int _nivMax,const MapsDv &_d)
{
   vm.creaFlot(_nivMax,_d);
}

void MapsVmBin::creaFijoQ(int _nivMax,const MapsDv &_d)
{
   vm.creaFijoQ(_nivMax,_d);
}
*/

void MapsVmBin::creaCopia(const MapsVmBin &var)
{
   vm.creaCopia(var.vm);
}

void MapsVmBin::copiaContenido(const MapsVmBin &var)
{
   vm.copiaContenido(var.vm);
}

void MapsVmBin::copiaFormato(const MapsVmBin &var)
{
   vm.copiaFormato(var.vm);
}

void MapsVmBin::copiaFormatoFlot(const MapsVmBin &var)
{
   vm.copiaFormatoFlot(var.vm);
}

void MapsVmBin::copiaFormatoFijo(const MapsVmBin &var)
{
   vm.copiaFormatoFijo(var.vm);
}

void MapsVmBin::imprime()
{
   vm.imprime();
}

void MapsVmBin::imprimeInt()
{
   vm.imprimeInt();
}

void MapsVmBin::imprimeDcb()
{
   vm.imprimeDcb();
}

MAP_S_DATO *MapsVmBin::devDato()
{
   return vm.devDato();
}

void MapsVmBin::cambiaComa(int coma)
{
   vm.cambiaComa(coma);
}

void MapsVmBin::soloFlot()
{
   vm.soloFlot();
}

void MapsVmBin::soloFlot(const MapsVmBin &var)
{
   vm.soloFlot(var.vm);
}

void MapsVmBin::soloFijo()
{
   vm.soloFijo();
}

void MapsVmBin::soloFijo(const MapsVmBin &var)
{
   vm.soloFijo(var.vm);
}

int MapsVmBin::devNivMax()
{
   return vm.devNivMax();
}

int MapsVmBin::esFlot()
{
   return vm.esFlot();
}

int MapsVmBin::devTamMant()
{
   return vm.devTamMant();
}

int MapsVmBin::devTamExp()
{
   return vm.devTamExp();
}

int MapsVmBin::devComa()
{
   return vm.devComa();
}

int MapsVmBin::esSr()
{
   return vm.esSr();
}

int MapsVmBin::esSrb()
{
   return vm.esSrb();
}

int MapsVmBin::esQ()
{
   return vm.esQ();
}


void MapsVmBin::ifCopy(const MapsVmBin &q,const MapsVmBin &var)
{
   vm.ifCopy(q.vm,var.vm);
}

void MapsVmBin::ifNotCopy(const MapsVmBin &q,const MapsVmBin &var)
{
   vm.ifNotCopy(q.vm,var.vm);
}

double MapsVmBin::lee(int ind)
{
   return vm.lee(ind);
}

void MapsVmBin::escribe(int ind,double num)
{
   vm.escribe(ind,num);
}


void MapsVmBin::asignaUno()
{
   vm.asignaUno();
}

MapsVmBin MapsVmBin::isPositive()
{
   MapsVmBin aux;   
   aux.vm=vm.isPositive();   
   return aux;
}

MapsVmBin MapsVmBin::isNegative()
{
   MapsVmBin aux;   
   aux.vm=vm.isNegative();   
   return aux;
}

MapsVmBin MapsVmBin::isZero()
{
   MapsVmBin aux;   
   aux.vm=vm.isZero();   
   return aux;
}

MapsVmBin MapsVmBin::abs()
{
   MapsVmBin aux;   
   aux.vm=vm.abs();   
   return aux;
}

void MapsVmBin::normaliza()
{
   vm.normaliza();
}

  
MapsVmBin MapsVmBin::sqrt()
{
   MapsVmBin aux;   
   aux.vm=vm.sqrt();   
   return aux;
}

MapsVmBin MapsVmBin::logInt2()
{
   MapsVmBin aux;   
   aux.vm=vm.logInt2();   
   return aux;
}

MapsVmBin MapsVmBin::log2()
{
   MapsVmBin aux;   
   aux.vm=vm.log2();   
   return aux;
}

MapsVmBin MapsVmBin::ln()
{
   MapsVmBin aux;   
   aux.vm=vm.ln();   
   return aux;
}

MapsVmBin MapsVmBin::logx(const MapsVmBin &base)
{
   MapsVmBin aux;   
   aux.vm=vm.logx(base.vm);   
   return aux;
}

MapsVmBin MapsVmBin::pow(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm.pow(var.vm);   
   return aux;
}

MapsVmBin MapsVmBin::powInt(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm.powInt(var.vm);   
   return aux;
}

MapsVmBin MapsVmBin::pow2()        
{
   MapsVmBin aux;   
   aux.vm=vm.pow2();   
   return aux;
}

MapsVmBin MapsVmBin::pow10()         
{
   MapsVmBin aux;   
   aux.vm=vm.pow10();   
   return aux;
}

MapsVmBin MapsVmBin::sin()         
{
   MapsVmBin aux;   
   aux.vm=vm.sin();   
   return aux;
}

MapsVmBin MapsVmBin::cos()         
{
   MapsVmBin aux;   
   aux.vm=vm.cos();   
   return aux;
}

MapsVmBin MapsVmBin::tan()         
{
   MapsVmBin aux;   
   aux.vm=vm.tan();   
   return aux;
}

//exclusivo binario
int MapsVmBin::devElem()
{
   return vm.devElem();
}

int MapsVmBin::devNiveles()
{
   return vm.devNiveles();
}

void MapsVmBin::cargaIndices()
{
   vm.cargaIndices();
}

MapsVmBin MapsVmBin::desplazaIzq()
{
   vm.desplazaIzq();
}

MapsVmBin MapsVmBin::desplazaDer()
{
   vm.desplazaDer();
}

   
//funciones sobrecargadas
void MapsVmBin::operator=(const MapsVmBin &var)
{
   vm=var.vm;
}

void MapsVmBin::operator+=(const MapsVmBin &var)
{
   vm+=var.vm;
}

void MapsVmBin::operator-=(const MapsVmBin &var)
{
   vm-=var.vm;
}

void MapsVmBin::operator*=(const MapsVmBin &var)
{
   vm*=var.vm;
}

void MapsVmBin::operator/=(const MapsVmBin &var)
{
   vm/=var.vm;
}

void MapsVmBin::operator%=(const MapsVmBin &var)
{
   vm=vm%var.vm;
}

void MapsVmBin::operator<<=(int num)
{
   vm<<=num;
}

void MapsVmBin::operator>>=(int num)
{
   vm>>=num;
}

void MapsVmBin::operator&=(const MapsVmBin &var)
{
   vm&=var.vm;
}

void MapsVmBin::operator|=(const MapsVmBin &var)
{
   vm|=var.vm;
}

void MapsVmBin::operator^=(const MapsVmBin &var)
{
   vm^=var.vm;
}


void MapsVmBin::operator=(double num)
{
   vm=num;
}

   
MapsVmBin MapsVmBin::operator+(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm+var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator-(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm-var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator*(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm*var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator/(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm/var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator%(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm%var.vm;   
   return aux;
}

   
void MapsVmBin::operator++()
{
   ++vm;
}

void MapsVmBin::operator--()
{
   --vm;
}

MapsVmBin MapsVmBin::operator-()
{
   MapsVmBin aux;   
   aux.vm=-vm;   
   return aux;
}

   
MapsVmBin MapsVmBin::operator~()   
{
   MapsVmBin aux;   
   aux.vm=~vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator<<(int num)
{
   MapsVmBin aux;   
   aux.vm=vm<<num;   
   return aux;
}

MapsVmBin MapsVmBin::operator>>(int num)
{
   MapsVmBin aux;   
   aux.vm=vm>>num;   
   return aux;
}

MapsVmBin MapsVmBin::operator|(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm|var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator&(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm&var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator^(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm^var.vm;   
   return aux;
}


MapsVmBin MapsVmBin::operator!()
{
   MapsVmBin aux;   
   aux.vm=!vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator&&(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm&&var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator||(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm||var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator==(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm==var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator!=(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm!=var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator<=(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm<=var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator>=(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm>=var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator<(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm<var.vm;   
   return aux;
}

MapsVmBin MapsVmBin::operator>(const MapsVmBin &var)
{
   MapsVmBin aux;   
   aux.vm=vm>var.vm;   
   return aux;
}

   
void MapsVmBin::operator()(const MapsVmBin &q,const MapsVmBin &var)
{
   vm(q.vm,var.vm);
}


void MapsVmBin::operator=(const MapsEspc &espc)       
{
   vm=espc;
}

void MapsVmBin::operator=(const MapsDv &dv)       
{
   vm=dv;
}

void MapsVmBin::operator=(const MapsIndice &indice)
{
   vm=indice;
}

/* #MapsIndice
*/

void MapsIndice::copiaMInd(MapsVmBin &var)
{
   MapsVar *aux=var.devVmBin();   
   this->copiaMInd(*aux);
}
   
// Sobrecarga
void MapsIndice::operator=(MapsVmBin &var)
{
   MapsVar *aux=var.devVmBin();   
   *this=*aux;
}


