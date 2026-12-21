
/*€ € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € */
/*
     SISTEMA PARA MOSTRAR EL CONTENIDO DE LOS NUMEROS GRANDES
     --------------------------------------------------------

    Sirve para mostrar hasta 8 n£meros grandes, y compararlos entre si.


  TECLADO:
 - 'Escape': salir.
 - cursor: recorrido de los n£meros.

  PANTALLA:
 - 8 arreglos de numeros.
 - °ndices.

  EJEMPLO DE VISUALIZACI‡N:

€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€
€   PROGRAMA PARA MOSTRAR 8 NUMEROS GRANDES                                      €
€                                                                                €
€      Operaci¢n:  suma(d,a)                                                     €
€     32                                                              -32        €
€     ⁄ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒø        €
€ 1   ≥00111111111111111111111111111111,11111111111111111111111111111111≥        €
€     ≥                                                                 ≥        €
€ 2   ≥00111111111111111111111111111111,11111111111111111111111111111111≥        €
€     ≥                                                                 ≥        €
€ 3   ≥00111111111111111111111111111111,11111111111111111111111111111111≥        €
€     ≥                                                                 ≥        €
€ 4   ≥00111111111111111111111111111111,11111111111111111111111111111111≥        €
€     ≥                                                                 ≥        €
€ 5   ≥00111111111111111111111111111111,11111111111111111111111111111111≥        €
€     ≥                                                                 ≥        €
€ 6   ≥00111111111111111111111111111111,11111111111111111111111111111111≥        €
€     ≥                                                                 ≥        €
€ 7   ≥00111111111111111111111111111111,11111111111111111111111111111111≥        €
€     ≥                                                                 ≥        €
€ 8   ≥00111111111111111111111111111111,11111111111111111111111111111111≥        €
€     ¿ƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒƒŸ        €
€                                                                                €
€                                                                                €
€                                                                                €
€                                                                                €
€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€€

*/

//MNG: muestra numero grande

#ifndef   __F_NG_H__
#define   __F_NG_H__

#define MNG_C_DE_DCB      1000 //cantidad de cifras DCB
#define MNG_C_DE_BIN      1000 //cantidad de cifras binarias
#define MNG_COMA_DCB       500 //posici¢n de la coma DCB
#define MNG_COMA_BIN       500 //posici¢n de la coma binaria


/* COLOR */
#define MAP_S_MNG_BLANCO           15
#define MAP_S_MNG_ROJO              4
#define MAP_S_MNG_ROJO_CLARO       12
#define MAP_S_MNG_VERDE             2
#define MAP_S_MNG_VERDE_CLARO      10
#define MAP_S_MNG_AZUL              1
#define MAP_S_MNG_AZUL_CLARO        9
#define MAP_S_MNG_CELESTE          11
#define MAP_S_MNG_GRIS              8
#define MAP_S_MNG_GRIS_CLARO        7
#define MAP_S_MNG_AMARILLO         14
#define MAP_S_MNG_AMARILLO_CLARO   14
#define MAP_S_MNG_ANARANJADO        6

#define MAP_S_MNG_FONDO_NEGRO       0
#define MAP_S_MNG_FONDO_GRIS        7
#define MAP_S_MNG_FONDO_AZUL        1


#define MAP_S_MNG_POS_TEXTO_X           4
#define MAP_S_MNG_POS_TEXTO_Y           1
#define MAP_S_MNG_POS_CUADRO_X          7
#define MAP_S_MNG_POS_CUADRO_Y          5


/* Arreglo de decimal codificado en binario*/
struct MAP_S_MNG_DCB_1{
        int n;// cantidad de n£meros
        int coma;// posici¢n de la coma
        char *dcb;
};

/* Puntero a la memoria map*/
struct MAP_S_MNG_DCB_2{
        int n;// cantidad de n£meros
        int coma;// posici¢n de la coma
//        MAP_S_DATO *dcb;
};

/* Estructura de los n£meros que se visualizan */
struct MAP_S_MNG_NUMERO{
        int q;// 1: habilita la estructura
              // 0: no
        int x_r,y_r;// posici¢n relativa en la pantalla, se carga una vez
        int cambia;// 1: selecciona "p1"
                   // 0: selecciona "p2"
                   // 3: selecciona "p3"

        struct MAP_S_MNG_DCB_1 p1;
        struct MAP_S_MNG_DCB_2 p2;
        struct MAP_S_MNG_DCB_1 p3;
        int color_letra;// indicador
        int color_fondo;// indicador de comparaci¢n de c†lculo, con el micro
};

/* Estructura que contiene el arreglo de n£meros en DCB */
struct MAP_S_MNG_ARREGLO_DE_NUMEROS{
        struct MAP_S_MNG_NUMERO a[8];

};

struct MAP_S_MNG_INDICES{
//        int i,j;
//        int pos_x_i,pos_y_i;
//        int pos_x_j,pos_y_j;
        int color;// color de los °ndices
        // °ndices de bloque
        int i_b_inicio,i_b_fin;
        int pos_b_i_x,pos_b_i_y;// posici¢n del °ndice inicio
        int pos_b_f_x,pos_b_f_y;// posici¢n del °ndice fin
};




/* Estructura para contener el cuadro de n£meros */
struct MAP_S_MNG_CUADRO{
        int x,y;// posici¢n en la pantalla del cuadro

        int n_x;
        int cantidad_de_palabras;
        
        int n_cif;// cantidad total de cifras
        struct MAP_S_MNG_INDICES ind;// informaci¢n de los °ndices

        struct MAP_S_MNG_ARREGLO_DE_NUMEROS *a;
        int actualiza;// activa la actualizaci¢n de los valores
        int imprime_todo;// actualizaci¢n completa, cuando cambia de variable
};

/* Contiene los datos necesarios para dibujar la pantalla */
struct MAP_S_MNG_PANTALLA{
        int pos_tex_x,pos_tex_y;// posici¢n del texto
        char cad_titulo[81];
        int color_fondo;
        int color_letra1,// t°tulos y palabras que no cambian
            color_letra2,// °ndices
            color_letra3,// valores seleccionables
            color_letra4,// marcos
            color_letra5,// texto com£n
            color_letra6;// texto resaltado
        struct MAP_S_MNG_CUADRO c;
        int actualiza;// activa la actualizaci¢n de los valores
};


int MAP_S_MNG_lee_bit(struct MAP_S_MNG_NUMERO *a, int i);

int MAP_S_MNG_escribe_bit(struct MAP_S_MNG_NUMERO *a, int i, int q);


/* Inicializa todo */
int MAP_S_MNG_inicializa(
              struct MAP_S_MNG_PANTALLA *pant,
              struct MAP_S_MNG_ARREGLO_DE_NUMEROS *a);





/* Actualiza todos los valores del cuadro */
int MAP_S_MNG_actualiza_valores_cuadro(struct MAP_S_MNG_PANTALLA *pant);

/**/
int MAP_S_MNG_imprime_cadena(const char *cad, int max);

/**/
int MAP_S_MNG_imprime_cuadro(struct MAP_S_MNG_CUADRO *cuad);


/*********************************************************
                     IMPRIME
**********************************************************/
int MAP_S_MNG_imprime(struct MAP_S_MNG_PANTALLA *pant);

/* Teclado */
#define MAP_S_MNG_TEC_IZQUIERDA             0x100
#define MAP_S_MNG_TEC_DERECHA               0x200
#define MAP_S_MNG_TEC_ARRIBA                0x300
#define MAP_S_MNG_TEC_ABAJO                 0x400

#define MAP_S_MNG_TEC_RETROCEDE_PAGINA      0x500
#define MAP_S_MNG_TEC_AVANZA_PAGINA         0x600
#define MAP_S_MNG_TEC_INICIO                0x700
#define MAP_S_MNG_TEC_FIN                   0x800
#define MAP_S_MNG_TEC_INSERT                0x900
#define MAP_S_MNG_TEC_SUPR                  0xa00

#define MAP_S_MNG_TEC_F1                    0xb00
#define MAP_S_MNG_TEC_F2                    0xc00
#define MAP_S_MNG_TEC_F3                    0xd00
#define MAP_S_MNG_TEC_F4                    0xe00
#define MAP_S_MNG_TEC_F5                    0xf00
#define MAP_S_MNG_TEC_F6                   0x1000
#define MAP_S_MNG_TEC_F7                   0x1100
#define MAP_S_MNG_TEC_F8                   0x1200
#define MAP_S_MNG_TEC_F9                   0x1300

/**/
int MAP_S_MNG_lee_caracter();

int MAP_S_MNG_caracter_cursor(int car);

int MAP_S_MNG_caracter_pagina(int car);

int MAP_S_MNG_caracter_inicio_fin(int car);

int MAP_S_MNG_caracter_supr(int car);

int MAP_S_MNG_caracter_numero(int car);

int MAP_S_MNG_caracter_signo(int car);

int MAP_S_MNG_caracter_punto(int car);

int MAP_S_MNG_caracter_entrar(int car);

int MAP_S_MNG_caracter_insertar(int car);

int MAP_S_MNG_caracter_espacio(int car);

int MAP_S_MNG_caracter_para_operacion(int car);


/* Imprime en otra cadena */
int MAP_S_MNG_imprime_cadena_en_cad(char *cad_s,const char *cad, int max);


int MAP_S_MNG_imprime_mensaje_de_espera(char *cad);




/* Funci¢n principal */
int MAP_S_MNG_muestra_el_contenido_de_variables_DCB(
              struct MAP_S_MNG_ARREGLO_DE_NUMEROS *a);


int MAP_S_MNG_crea_DCB(struct MAP_S_MNG_NUMERO *a, int n, int coma, int pos);

int MAP_S_MNG_crea_BIN(struct MAP_S_MNG_NUMERO *a, int n, int coma, int pos);

int MAP_S_MNG_inicializa_DCB(struct MAP_S_MNG_ARREGLO_DE_NUMEROS *a);

int MAP_S_MNG_aleatorio_DCB(struct MAP_S_MNG_NUMERO *a, int k);

int MAP_S_MNG_aleatorio_BIN(struct MAP_S_MNG_NUMERO *a, int k);

















/////////////////////////////////////////////////////////////////////
//                  PROCESAMIENTO DE DCB
//
/////////////////////////////////////////////////////////////////////
/*
int MAP_S_MNG_escribe_BIN(struct MAP_S_MNG_NUMERO *a, int ir, int q);
int MAP_S_MNG_escribe_DCB(struct MAP_S_MNG_NUMERO *a, int ir, int d);
int MAP_S_MNG_borra_DCB(struct MAP_S_MNG_NUMERO *a);
int MAP_S_MNG_asigna(struct MAP_S_MNG_NUMERO *a, double d);
int MAP_S_MNG_multiplica_por_dos_DCB(struct MAP_S_MNG_NUMERO *a);
int MAP_S_MNG_divide_por_dos_DCB(struct MAP_S_MNG_NUMERO *a);
int MAP_S_MNG_suma_DCB(struct MAP_S_MNG_NUMERO *a,
                       struct MAP_S_MNG_NUMERO *b,
                       struct MAP_S_MNG_NUMERO *c);
int MAP_S_MNG_copia(struct MAP_S_MNG_NUMERO *a, struct MAP_S_MNG_NUMERO *b,
                    struct MAP_S_MNG_NUMERO *aux1);

*/

/**/
int MAP_S_MNG_escribe_BIN(struct MAP_S_MNG_NUMERO *a, int ir, int q);

/**/
int MAP_S_MNG_escribe_DCB(struct MAP_S_MNG_NUMERO *a, int ir, int d);

/**/
int MAP_S_MNG_borra_DCB(struct MAP_S_MNG_NUMERO *a);

int MAP_S_MNG_multiplica_por_dos_DCB2(char *dcb);

int MAP_S_MNG_divide_por_dos_DCB2(char *dcb);

int MAP_S_MNG_suma_DCB2(char *dcb1, char *dcb2, char *dcb3);

int MAP_S_MNG_transforma_a_DCB(struct MAP_S_MNG_NUMERO *a, int pe, int pf);

/* Asigna un n£mero
*/
int MAP_S_MNG_asigna(struct MAP_S_MNG_NUMERO *a, double d);

/**/
int MAP_S_MNG_multiplica_por_dos_DCB(struct MAP_S_MNG_NUMERO *a);

/**/
int MAP_S_MNG_divide_por_dos_DCB(struct MAP_S_MNG_NUMERO *a);

/**/
int MAP_S_MNG_suma_DCB(struct MAP_S_MNG_NUMERO *a,
                       struct MAP_S_MNG_NUMERO *b,
                       struct MAP_S_MNG_NUMERO *c);

/* Cambia de binario a dcb
*/
int MAP_S_MNG_cambia_de_BIN_a_DCB(struct MAP_S_MNG_NUMERO *a,   // bin
                                  struct MAP_S_MNG_NUMERO *b,   // dcb
                                  struct MAP_S_MNG_NUMERO *aux1);// dcb

/* Copia a en b
*/
int MAP_S_MNG_copia(struct MAP_S_MNG_NUMERO *a, struct MAP_S_MNG_NUMERO *b,
                    struct MAP_S_MNG_NUMERO *aux1);


/* Obtiene la coma */
int MAP_S_MNG_coma(struct MAP_S_MNG_NUMERO *a);

/* Obtiene la cantidad de cifras */
int MAP_S_MNG_tam(struct MAP_S_MNG_NUMERO *a);







///////////////////////////////////////////////////////////////////
//          APLICACIONES PARA NUMEROS BINARIOS
//
///////////////////////////////////////////////////////////////////

int MAP_S_MNG_suma_BIN(struct MAP_S_MNG_NUMERO *a,
                       struct MAP_S_MNG_NUMERO *b,
                       struct MAP_S_MNG_NUMERO *c);

/**/



/*€ € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € € */

#endif
