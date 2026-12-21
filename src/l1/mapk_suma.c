/*
 * src/l1/mapk_suma.c — CARRIL EVOLUTIVO
 *
 * Suma y resta de punto fijo en complemento a dos por prefijos (Kogge-Stone),
 * con los contratos de las rutinas de 2004 que reemplazan, para que la
 * libreria las use sin cambiar nada mas (src/l1/patch.py hace el desvio sobre
 * la copia temporal de las fuentes):
 *
 *   MAPK_suma_c2(map, spc_dato, spc_dir, a, b, r, x1, x2)
 *       contrato de MAPOLUE_suma_con_dos_auxiliares_c2 (MAP_S_suma_n)
 *   MAPK_resta_c2(...)  mismos argumentos, r = a - b  (MAP_S_resta_n)
 *   MAPK_resta_complemento_c2(...) / MAPK_resta_copia(...)
 *       MAP_S_resta_n niega b, lo copia y suma. Si la resta va por prefijos,
 *       esas dos no hacen nada: la negacion entra gratis en G y K, y el +1
 *       como acarreo inicial
 *   MAPK_suma_cdym(map, spc_dato, dto1, dir, m1, m2, m3, m4, m5)
 *       contrato de MAPOLUE_suma_con_dos_auxiliares_cdym: m3 = m1 + m2 sobre
 *       las celdas dto1|spc_dato, dir; m4 y m5 auxiliares. Lo usan las
 *       "sumas completas" de la multiplicacion y la division
 *
 * Los operandos NO se modifican: tres columnas de escritura (resultado y dos
 * auxiliares), como las rutinas de 2004.
 *
 * Por que alcanzan tres columnas: el operador de prefijos se lleva como dos
 * marcas monotonas, G (el rango genera acarreo) y K (lo anula); "propaga" es
 * ni G ni K. Un rango mas ancho que el debido sigue dando G y K correctos
 * (el bit decisivo mas cercano es el mismo), asi que cada nivel puede leer a
 * la vecina ya actualizada y no hace falta guardar P exacta en otra columna.
 *
 *   nivel k:  G |= (no G y no K) . G[i - 2^k]     K |= (no G y no K) . K[i - 2^k]
 *
 * El bit 0 se hace decisivo (K, o G si hay acarreo inicial) para que ningun
 * rango salga de su instancia. Suma final: R = H xor G[i-1], en el lugar, con
 * K de marca (ya no hace falta).
 *
 * Solo instrucciones de la celda de 2002: busqueda (op0), escritura donde
 * q = 1 (op1) y busqueda con cascada (op6). Cada paso de cascada se parte en
 * dos instrucciones (celdas con el bit k en 1 y en 0): ninguna lee lo que ella
 * misma escribe (profundidad de cadena 1). Ver docs/history/es/EXP-SUMA-SIN-OR.md.
 *
 * Formato que acepta: bits del operando en celdas a paso constante 2^f0 (el
 * patron de celdas es una corrida de unos) y la escalera de saltos con la
 * distancia 2^(f0 + k) para los primeros niveles. Si no se cumple, o el ancho
 * es menor que 2^MAPK_L_MINIMO, se usa la rutina de 2004: mismo resultado,
 * costo de antes.
 *
 * Mas alla del salto maximo: si la escalera llega hasta el nivel m-1 y el
 * operando necesita L > m niveles, el nivel m-1 se repite. Cada repeticion
 * extiende el rango 2^(m-1) bits (los rangos que se solapan dan G y K
 * correctos, por lo mismo de arriba): 2^(L-m+1) - 2 repeticiones en lugar de
 * L - m niveles. Es la misma serializacion que la suma de 2004 hace pasado el
 * salto maximo (docs/history/es/EXP-ANOMALIA-1024.md), con 12 instrucciones por
 * paso. Con la escalera real gana hasta 4 niveles ausentes (8192 bits: 724
 * contra 740) y pierde con 5 (16384: 1300 contra 1052): con mas de
 * MAPK_AUSENTES_MAX se usa la rutina de 2004.
 *
 * Costo: suma 12*L + 24, resta 12*L + 30 instrucciones, L = log2(tam). La de
 * 2004 cuesta 2,5*L^2 + 4,5*L + 1: a 64 bits 96 contra 118; a 32 bits 84
 * contra 86 (empate practico: se deja la de 2004); a 16 bits 72 contra 59.
 */

#ifndef MAPK_L_MINIMO
 #define MAPK_L_MINIMO 6
#endif

/* indice de la escalera cuyo salto es exactamente d celdas, o -1 */
static int MAPK_codigo_de_salto(int d)
{
   int c;
   for(c=0;c<CANTIDAD_DE_SALTOS_MAP;c++) if(TIPO_DE_SALTO_MAP(c)==d) return c;
   return -1;
}

#ifndef MAPK_AUSENTES_MAX
 #define MAPK_AUSENTES_MAX 4
#endif
#define MAPK_PASOS_MAX 256

/* Si el patron de celdas dto1 admite prefijos, llena f0, los pasos (codigo de
   salto y bit de la celda que parte cada paso en dos) y su cantidad, y
   devuelve 1; si no, 0 (se usa la rutina de 2004). tam = 0: no se controla
   contra el formato. */
static int MAPK_aplica(unsigned int dto1, int tam, int *f0, int *pasos, int *salto, int *bit)
{
   int k,L,m,n;
   if(dto1==0) return 0;
   for(*f0=0;!(dto1&(1u<<*f0));(*f0)++);
   for(L=0;dto1&(1u<<(*f0+L));L++);
   if((dto1>>*f0)!=(1u<<L)-1) return 0;
   if(tam>0 && (1<<L)!=tam) return 0;
   if(L<MAPK_L_MINIMO) return 0;
   for(m=0;m<L;m++){
      if((salto[m]=MAPK_codigo_de_salto(1<<(*f0+m)))<0) break;
      bit[m]=m;
   }
   if(m==0 || L-m>MAPK_AUSENTES_MAX) return 0;
   n=m;
   if(m<L){                                  //pasado el salto maximo: repetir el nivel m-1
      int extra=(1<<(L-m+1))-2;
      if(m+extra>MAPK_PASOS_MAX) return 0;
      for(k=0;k<extra;k++,n++){ salto[n]=salto[m-1]; bit[n]=m-1; }
   }
   *pasos=n;
   return 1;
}

/* El nucleo. resta = 0: R = A + B. resta = 1: R = A + not(B) + 1 = A - B.
   A y B no se tocan; escribe R, G y K. dto incluye la distribucion compleja;
   dir esta normalizado. */
static void MAPK_prefijos(MAP *map, unsigned int dto1, unsigned int dto, unsigned int dir,
                          int f0, int pasos, const int *salto, const int *bit,
                          unsigned int mA, unsigned int mB, unsigned int mR,
                          unsigned int mG, unsigned int mK, int resta)
{
   unsigned int d0=dto&~dto1;          //patron de la celda del bit 0 (y del de arriba)
   unsigned int mGK=mG|mK;
   int k,v;
#define BIT_DTO(k)   (dto&~(1u<<(f0+bit[k])))
#define BIT_DIR(k,v) (dir|((unsigned)(v)<<(f0+bit[k])))

   //preparacion: G genera, K anula, R = H = la suma sin acarreo
   _F_MAP(map,0,0,0,0,dto,dir); _F_MAP(map,1,0,0,mR|mG|mK,dto,dir);
   if(!resta){
     _F_MAP(map,0,0,mA|mB,mA|mB,dto,dir); _F_MAP(map,1,0,mG,mG,dto,dir);        //G = a.b
     _F_MAP(map,0,0,    0,mA|mB,dto,dir); _F_MAP(map,1,0,mK,mK,dto,dir);        //K = no a . no b
     _F_MAP(map,0,0,   mA,mA|mB,dto,dir); _F_MAP(map,1,0,mR,mR,dto,dir);        //H = a xor b
     _F_MAP(map,0,0,   mB,mA|mB,dto,dir); _F_MAP(map,1,0,mR,mR,dto,dir);
     _F_MAP(map,0,0,mR,mR,d0,dir);        _F_MAP(map,1,0,mK,mK,d0,dir);         //bit 0 decisivo: sin acarreo
   } else {
     _F_MAP(map,0,0,   mA,mA|mB,dto,dir); _F_MAP(map,1,0,mG,mG,dto,dir);        //G = a.no b
     _F_MAP(map,0,0,   mB,mA|mB,dto,dir); _F_MAP(map,1,0,mK,mK,dto,dir);        //K = no a . b
     _F_MAP(map,0,0,mA|mB,mA|mB,dto,dir); _F_MAP(map,1,0,mR,mR,dto,dir);        //H = a xnor b
     _F_MAP(map,0,0,    0,mA|mB,dto,dir); _F_MAP(map,1,0,mR,mR,dto,dir);
     _F_MAP(map,0,0,mR,mR,d0,dir);        _F_MAP(map,1,0,mG,mG,d0,dir);         //bit 0: acarreo inicial
   }

   //pasos: 6 para G y 6 para K; el ultimo solo G
   for(k=0;k<pasos;k++){
     for(v=1;v>=0;v--){
       _F_MAP(map,0,0,mG,mG,dto,dir);
       _F_MAP(map,6,salto[k],0,mGK,BIT_DTO(k),BIT_DIR(k,v));
       _F_MAP(map,1,0,mG,mG,BIT_DTO(k),BIT_DIR(k,v));
     }
     if(k==pasos-1) break;
     for(v=1;v>=0;v--){
       _F_MAP(map,0,0,mK,mK,dto,dir);
       _F_MAP(map,6,salto[k],0,mGK,BIT_DTO(k),BIT_DIR(k,v));
       _F_MAP(map,1,0,mK,mK,BIT_DTO(k),BIT_DIR(k,v));
     }
   }

   //suma: R = H xor G[i-1]. G de la celda de arriba se borra: no pasa acarreo a
   //la instancia siguiente, y fuera del bloque la cascada ya da 0.
   _F_MAP(map,0,0,0,0,d0,dir|dto1); _F_MAP(map,1,0,0,mG,d0,dir|dto1);
   _F_MAP(map,0,0,0,0,dto,dir);     _F_MAP(map,1,0,0,mK,dto,dir);
   for(v=1;v>=0;v--){                                       //K = acarreo y H = 1
     _F_MAP(map,0,0,mG,mG,dto,dir);
     _F_MAP(map,6,salto[0],mR,mR,BIT_DTO(0),BIT_DIR(0,v));
     _F_MAP(map,1,0,mK,mK,BIT_DTO(0),BIT_DIR(0,v));
   }
   for(v=1;v>=0;v--){                                       //acarreo y H = 0: R = 1
     _F_MAP(map,0,0,mG,mG,dto,dir);
     _F_MAP(map,6,salto[0],0,mR,BIT_DTO(0),BIT_DIR(0,v));
     _F_MAP(map,1,0,mR,mR,BIT_DTO(0),BIT_DIR(0,v));
   }
   _F_MAP(map,0,0,mK,mK,dto,dir); _F_MAP(map,1,0,0,mR,dto,dir);       //marca K: R = 0
   if(resta){                     //el bit 0 recibe el acarreo inicial: R0 = a0 xor b0
     _F_MAP(map,0,0,0,0,d0,dir);       _F_MAP(map,1,0,0,mR,d0,dir);
     _F_MAP(map,0,0,mA,mA|mB,d0,dir);  _F_MAP(map,1,0,mR,mR,d0,dir);
     _F_MAP(map,0,0,mB,mA|mB,d0,dir);  _F_MAP(map,1,0,mR,mR,d0,dir);
   }
#undef BIT_DTO
#undef BIT_DIR
}

#define MAPK_MASCARA(fd) (1u<<((fd)->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO))

/* aplica para un formato de la libreria (punto fijo, MAP_S_*) */
static int MAPK_aplica_fd(MAP_FORMATO_DE_DATO *a, int *f0, int *pasos, int *salto, int *bit)
{
   return MAPK_aplica(a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO,a->tam,f0,pasos,salto,bit);
}

static void MAPK_prefijos_fd(MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                             MAP_FORMATO_DE_DATO *a, MAP_FORMATO_DE_DATO *b,
                             MAP_FORMATO_DE_DATO *r,
                             MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2,
                             int f0, int pasos, const int *salto, const int *bit, int resta)
{
   unsigned int dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   unsigned int dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   unsigned int dto=dto1|spc_dato;
   MAPK_prefijos(map,dto1,dto,(dir1|spc_dir)&~dto,f0,pasos,salto,bit,
                 MAPK_MASCARA(a),MAPK_MASCARA(b),MAPK_MASCARA(r),MAPK_MASCARA(x1),MAPK_MASCARA(x2),resta);
}

int MAPK_suma_c2(MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                 MAP_FORMATO_DE_DATO *a, MAP_FORMATO_DE_DATO *b,
                 MAP_FORMATO_DE_DATO *r,
                 MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2)
{
   int f0,pasos,salto[MAPK_PASOS_MAX],bit[MAPK_PASOS_MAX];
   if(!MAPK_aplica_fd(a,&f0,&pasos,salto,bit))
     return MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,a,b,r,x1,x2);
   MAPK_prefijos_fd(map,spc_dato,spc_dir,a,b,r,x1,x2,f0,pasos,salto,bit,0);
   return 0;
}

/* MAP_S_resta_n: complemento de b (en r), copia de r en b, suma. Las tres
   deciden igual, por el formato de b, que es el de a. */
int MAPK_resta_complemento_c2(MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                              MAP_FORMATO_DE_DATO *b, MAP_FORMATO_DE_DATO *r,
                              MAP_FORMATO_DE_DATO *x1, int seleccion)
{
   int f0,pasos,salto[MAPK_PASOS_MAX],bit[MAPK_PASOS_MAX];
   if(MAPK_aplica_fd(b,&f0,&pasos,salto,bit)) return 0;      //la negacion la hace MAPK_resta_c2
   return MAPOLUE_complemento_c2(map,spc_dato,spc_dir,b,r,x1,seleccion);
}

int MAPK_resta_copia(MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                     MAP_FORMATO_DE_DATO *r, MAP_FORMATO_DE_DATO *b)
{
   int f0,pasos,salto[MAPK_PASOS_MAX],bit[MAPK_PASOS_MAX];
   if(MAPK_aplica_fd(b,&f0,&pasos,salto,bit)) return 0;
   return MAPOL_copia(map,spc_dato,spc_dir,r,b);
}

int MAPK_resta_c2(MAP *map, unsigned int spc_dato, unsigned int spc_dir,
                  MAP_FORMATO_DE_DATO *a, MAP_FORMATO_DE_DATO *b,
                  MAP_FORMATO_DE_DATO *r,
                  MAP_FORMATO_DE_DATO *x1, MAP_FORMATO_DE_DATO *x2)
{
   int f0,pasos,salto[MAPK_PASOS_MAX],bit[MAPK_PASOS_MAX];
   if(!MAPK_aplica_fd(b,&f0,&pasos,salto,bit))                //b ya llega negado
     return MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,a,b,r,x1,x2);
   MAPK_prefijos_fd(map,spc_dato,spc_dir,a,b,r,x1,x2,f0,pasos,salto,bit,1);
   return 0;
}

int MAPK_suma_cdym(MAP *map, unsigned int spc_dato, unsigned int dto1,
                   unsigned int dir, unsigned int m1, unsigned int m2,
                   unsigned int m3, unsigned int m4, unsigned int m5)
{
   int f0,pasos,salto[MAPK_PASOS_MAX],bit[MAPK_PASOS_MAX];
   unsigned int dto=dto1|spc_dato;
   if(!MAPK_aplica(dto1,0,&f0,&pasos,salto,bit))
     return MAPOLUE_suma_con_dos_auxiliares_cdym(map,spc_dato,dto1,dir,m1,m2,m3,m4,m5);
   MAPK_prefijos(map,dto1,dto,dir&~dto,f0,pasos,salto,bit,m1,m2,m3,m4,m5,0);
   return 0;
}
