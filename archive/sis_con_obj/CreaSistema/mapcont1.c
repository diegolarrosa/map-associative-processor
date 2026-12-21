/*
  FUNCIONES PARA EL CONTROL

  FECHA: 09-02-2007
  CREADOR: DIEGO GERARDO LARROSA
*/


int imprime_cadena(const char *cad);

int cambia_instruccion(int a,int b,int c,int d,int e,int f)
{
   vg_instr->codigo_de_operacion=a;
   vg_instr->codigo_de_salto=b;
   vg_instr->d=c;
   vg_instr->m=d;
   vg_instr->dato_patron=e;
   vg_instr->dir_patron=f;
}

int _F_MAP(MAP *map,int a,int b,int c,int d,int e,int f)
{
   F_MAP(map, a,b,c,d,e,f);
   cambia_instruccion(a,b,c,d,e,f);

   vg_numero_de_instruccion++;
/*
   imprime_cadena("                                    ");
   printf("N§ de instr:%5d",vg_numero_de_instruccion);

   muestra_valores_de_la_memoria_MAP();
*/
}

struct SALIDA_ASOCIATIVA _S_MAP(MAP *map,int a,int b,int c,int d,int e,int f)
{
   cambia_instruccion(a,b,c,d,e,f);

   vg_numero_de_instruccion++;

   return S_MAP(map, a,b,c,d,e,f);
/*
   imprime_cadena("                                    ");
   printf("N§ de instr:%5d",vg_numero_de_instruccion);

   muestra_valores_de_la_memoria_MAP();
*/
}


int imprime_formato_de_dato(MAP_FORMATO_DE_DATO *fd)
{

//   clrscr();
   cprintf  ("\n\r FORMATO DE DATO:");
//   printf("\n ---------------\n");
   cprintf("\n\r dato_patron: %d",fd->dato_patron);
   cprintf("\n\r dir_patron:  %d",fd->dir_patron);
   cprintf("\n\r tam:         %d",fd->tam);
   cprintf("\n\r coma:        %d",fd->coma);
//   printf("\n tipo:        %d, %d",fd->tipo,MAP_COMPLEMENTO_A_DOS);
//   getch();
   
//   exit(2);
}

int imprime_map(MAP *map)
{

//   clrscr();
   cprintf  ("\n\r FORMATO DE MAP:");
//   printf("\n --------  -----\n");
   cprintf("\n\r t_b_2:%d, i_b_i:%d, i_b_s:%d",map->t_b_2,map->i_b_i,map->i_b_s);
   cprintf("\n\r i_b_s2:%d, t_p_2:%d, m_p_2:%d",map->i_b_s2,map->t_p_2,map->m_p_2);
   cprintf("\n\r bloque, patron",map->bloque,map->patron);
   cprintf("\n\r");
   
//   exit(2);
}



/**/
int carga_datos_8x8(MAP_S_DATO *a, float *dato)
{
   int i,j,cont;
   int aux;
   MAP_S_ELEMENTO_DE_PROCESAMIENTO *ep;// principal


   ep=MAP_S_busca_elemento_de_procesamiento_principal(a->ep);

//   nivel=a->ep->nivel;
   cont=0;
   for(j=0;j<8;j++){//arreglo multidimensional
    MAP_S_cambia_indice_multidimensional_de_var(1,a,j);
    for(i=7;i>=0;i--){//palabras
     MAP_S_asig_flot_serie_n(ep,a,dato[cont],i);
     cont++;
    }
   }

   return 0;
}


/*
typedef struct MAP_S_INDICES_ASOCIATIVOS{
     int ind_p;// ¡ndice de palabra
     int *ind_m;// indices multidimensional
     int n_ind_m;// numero de ¡ndices multidimensional
     struct MAP_S_INDICES_ASOCIATIVOS *sig;// siguiente elemento de la pila
     
} MAP_S_INDICES_ASOCIATIVOS;
*/

/*AUXILIAR*/
int imprime_r(MAP_S_INDICES_ASOCIATIVOS *r)
{
   int i;

   printf("\n  imprime_r   \n");
   printf("\nind_p: %d",r->ind_p);

   for(i=0;i<r->n_ind_m;i++){
    printf("\nind %d, %d ",i,r->ind_m[i]);
   }
   getch();

   return 0;
}


