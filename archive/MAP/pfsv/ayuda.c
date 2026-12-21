
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
/////////////////////////////// AYUDA ////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////
#if !defined _CANTIDAD_DE_BITS_MAP
 #define EJECUTA_AYUDA_EN_MAIN    1
#else
 #define EJECUTA_AYUDA_EN_MAIN    0
#endif

#if EJECUTA_AYUDA_EN_MAIN == 1
 #include<stdio.h>
 #include "PFvisual.c"

 #define NOMBRE_DE_SISTEMA_MAP   "Sistema_de_simulacion_1"
 
 #define CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP   6
 #define CANTIDAD_DE_BITS_MAP                        8
 #define CANTIDAD_DE_SALTOS_MAP                      8
 #define CANTIDAD_DE_SALTOS_ADICIONAL_MAP            0
 #define SALTO1_MAP                                  1
 #define SALTO2_MAP                                  2
 #define SALTO3_MAP                                  4
 #define SALTO4_MAP                                  8
 #define SALTO5_MAP                                 16
 #define SALTO6_MAP                                 32
 #define SALTO7_MAP                                 64
 #define SALTO8_MAP                                128
 #define SALTO9_MAP                                256
 #define SALTO10_MAP                               512
 #define SALTO11_MAP                              1024
 #define SALTO12_MAP                              2048
 #define SALTO13_MAP                              4096
 #define SALTO14_MAP                              8192
 #define SALTO15_MAP                             16384
 #define SALTO16_MAP                             32768


 #define CC                   32
 #define MAXIMA_CANTIDAD_DE_DATOS  32
 #define BUSCA_ERRORES__CANTIDAD_DE_MACROS 1000

#endif

int imprime_ayuda()
{
   char tecla;
   
   textbackground(0);
   clrscr();
   textcolor(11);
       cprintf("        Programa para ejecutar instrucciones:");
   cprintf("\n\r        ------------------------------------");

   textcolor(7);
   cprintf("\n\rSISTEMA: \"una cascada\", CELDAS:%d bits, CELDAS VISUALIZADAS:%d, DATOS: 64 bits",
            CANTIDAD_DE_BITS_MAP,CC);
   cprintf("\n\n\rLas instrucciones se ingresan con un archivo de texto.");

   textcolor(11);
   cprintf("\n\n\rEJECUCI‡N:"); textcolor(7); cprintf(" (opciones)");
   textcolor(7);
      cprintf("\n\r1_Arrastrar y soltar el archivo de texto sobre el programa.");
      cprintf("\n\r2_Crear una nueva acci¢n al tipo de archivo \".txt\", para que");
      cprintf("\n\rse abra con el programa.");

   textcolor(11);   
   cprintf("\n\n\rFUNCIONAMIENTO:");
   textcolor(7);
        cprintf("\n\rCOMENTARIO:");cprintf(" Todo caracter que se encuentre luego de '#'.");
        cprintf("\n\rSISTEMA DE NUMERACI‡N:....");cprintf(" DECIMAL ¢ EXADECIMAL");
        cprintf("\n\rCONFIGURACI‡N:");
        cprintf("\n\rComienzan en una l°nea nueva.");
        cprintf("\n\rDe la cantidad de celdas:...... CANTIDAD_DE_CELDAS=_valor_");
        cprintf("\n\rDel formato de dato:.... FORMATO_DATO1 _valores_");
        cprintf("\n\r                         FORMATO_B_DATO1 _valores_");
        cprintf("\n\rINGRESO DE DATOS:");
        cprintf("\n\rPor celda:............................ CELDA1=_valor_, CELDA2=_valor_, ...");
        cprintf("\n\rSi no se ingres¢ ning£n dato por celda, se pueden ingresar:");
        cprintf("\n\rDatos distribu°dos (hasta ocho):...... DATO1=_valor_, DATO2=_valor_, ...");
        cprintf("\n\rINGRESO DE INSTRUCCIONES:");
        cprintf("\n\r_valor1_, _valor2_, _valor3_, _valor4_, _valor5_");

   tecla=getch(); if(tecla==27) return 0; else if(tecla==0) getch();
   textcolor(11);
   cprintf("\n\n\rMACRO INSTRUCCIONES:");
   textcolor(7);
     cprintf("\n\rEN EL ARCHIVO PRINCIPAL:");
     cprintf("\n\rIncluye a los archivos en los que se definen las macros:");
     cprintf("\n\r INCLUIR \"nombre de archivo\"");
     cprintf("\n\rUtilizaci¢n de la macro:");
     cprintf("\n\r MACRO _nombre_de_la_macro_");
     cprintf("\n\rEN EL ARCHIVO DE DEFINICI‡N DE MACRO:");
     cprintf("\n\rDeclara el comienzo de una macro:");
     cprintf("\n\r COMIENZO_DE_MACRO _nombre_de_la_macro_");
     cprintf("\n\r _instrucciones ¢ macro-instrucciones_");
     cprintf("\n\rDeclara el f°n de la macro:");
     cprintf("\n\r FIN_DE_MACRO");
   textcolor(11);
   cprintf("\n\n\rESTRUCTURA:");
   textcolor(7);
     cprintf("\n\rTodas las declaraciones, excepto en el ingreso de datos, ");
     cprintf("\n\rdeben comenzar en una nueva l°nea.");
     cprintf("\n\rLas comas pueden reemplazarse con espacios.");
     cprintf("\n\rLos caracteres en min£scula se interpretan igual que en may£scula.");
     cprintf("\n\rLos caracteres permitidos para declaraciones de nombres son: letras sin acento,");
     cprintf("\n\rn£meros y caracter de subrallado '_', en cualquier orden. ");


   tecla=getch(); if(tecla==27) return 0; else if(tecla==0) getch();

   textcolor(11);
   cprintf("\n\n\rVISUALIZACI‡N:");
   textcolor(7);
     cprintf("\n\rSe visualizan %d celdas, en una tabla. Cada columna representa una celda.",CC);
     cprintf("\n\rTABLA:");
     cprintf("\n\r Primera fila: ");cprintf(" Selecci¢n por patr¢n y sentido de la se§al de cascada:");

     cprintf("\n\r   : celda seleccionada y cascada descendente");
     cprintf("\n\r   : celda seleccionada y cascada ascendente");
     cprintf("\n\r   : celda seleccionada y cascada inhabilitada");
     cprintf("\n\r Segunda fila: registro de la celda (rojo: 1, gris: 0).");
     cprintf("\n\r tercera fila: datos de las celdas en binario.");
     cprintf("\n\r Posee un °ndice en la primer y £ltima celda");
     cprintf("\n\rDATOS:");cprintf(" Se muestran debajo de la tabla");
     cprintf("\n\rINSTRUCCIONES:");cprintf(" Se presentan en forma de lista numerada.");
     cprintf("\n\rCOMENTARIO:");cprintf(" Se muestra el primer comentario que aparece en el 'txt'.");

   textcolor(11);
   cprintf("\n\n\rTECLADO:");
   textcolor(7);
     cprintf("\n\rSalir del programa: 'Esc'");
     cprintf("\n\rEjecutar todas las instrucciones: 'Enter'");
     cprintf("\n\rAvanzar una instrucci¢n:....... 'Avanza P†gina' y otras teclas");
     cprintf("\n\rRetroceder una instrucci¢n:.... 'Retrocede P†gina'");
     cprintf("\n\rVisualizar celdas: (cursor)");
     cprintf("\n\r Avanzar una celda:............. 'Flecha hacia la izquierda'");
     cprintf("\n\r Retroceder una celda:.......... 'Flecha hacia la derecha'");
     cprintf("\n\r Avanzar %2d celdas:............. 'Flecha hacia arriba'",CC);
     cprintf("\n\r Retroceder %2d celda:........... 'Flecha hacia abajo'",CC);
     cprintf("\n\rVisualizar datos:............... 'Inicio' y 'Fin' ");

   tecla=getch(); if(tecla==27) return 0; else if(tecla==0) getch();

   return 0;
}



int tprintf(int x, int y, int n, const char *cad)
{
   if((x<1)||(x>80)||(y<4)||(y>24)||(n>80)) return 1;
   gotoxy(x,y);
   cprintf("%s",cad);
   rellena_con_caracter(' ',n);
   return 0;
}

int t2printf(int x, int y, int n, const char *cad, int i)
{
   if((x<1)||(x>80)||(y<4)||(y>24)||(n>80)) return 1;
   gotoxy(x,y);
   cprintf("%s%2d",cad,i);
   rellena_con_caracter(' ',n);
   return 0;
}

int t6printf(int x, int y, int n, const char *cad, int i)
{
   if((x<1)||(x>80)||(y<4)||(y>24)||(n>80)) return 1;
   gotoxy(x,y);
   cprintf("%s%6d",cad,i);
   rellena_con_caracter(' ',n);
   return 0;
}

int tsprintf(int x, int y, int n, const char *cad, const char *s)
{
   if((x<1)||(x>80)||(y<4)||(y>24)||(n>80)) return 1;
   gotoxy(x,y);
   cprintf("%s%s",cad,s);
   rellena_con_caracter(' ',n);
   return 0;
}

int ayuda_imprime_cuadro(int x1, int y1, int x2, int y2)
{
   int i;

   if((x1<1)||(x1>78)||(x2<3)||(x2>80)) return 1;
   if((y1<1)||(y1>23)||(y2<3)||(y2>25)) return 1;
   if((x2==80)&&(y2==25)) return 1;

   gotoxy(x1,y1);
   cprintf("⁄"); for(i=x1+1;i<x2;i++) cprintf("ƒ"); cprintf("ø");
   for(i=y1+1;i<y2;i++){
    gotoxy(x1,i); cprintf("≥");
    gotoxy(x2,i); cprintf("≥");
   }
   gotoxy(x1,y2);
   cprintf("¿"); for(i=x1+1;i<x2;i++) cprintf("ƒ"); cprintf("Ÿ");

   return 0;
}

int ayuda_ingreso_de_datos_por_celda()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int color_texto_sel=11,color_comentario=2;
   int i,j,x,x2,inicio;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_resaltar);
   gotoxy(4,1); cprintf("INGRESO DE DATOS POR CELDA:");
   gotoxy(4,2); cprintf("--------------------------");
   textcolor(7);
   ayuda_imprime_cuadro(2,3,79,25);
   textcolor(color_texto);
   x=4;x2=78;
   inicio=0;
   i=4+inicio;
   do{
    textcolor(color_texto);
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Antes de ingresar los datos de las celdas, es conveniente");
    tprintf(x,i++,x2,"definir la cantidad de celdas. TambiÇn pueden ingresarse en la");
    tprintf(x,i++,x2,"misma l°nea.");
    tprintf(x,i++,x2," Es conveniente definir previamente el sistema de codificaci¢n");
    tprintf(x,i++,x2,"numÇrico a usar, y es preferible que sea exadecimal.");
    tprintf(x,i++,x2," Al ingresar datos por celda impide el ingreso de datos, pero");
    tprintf(x,i++,x2,"no afecta su configuraci¢n ni la salida de los mismos.");
    tprintf(x,i++,x2,"");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"# Al ingresar al menos un dato por celda, impide el ingreso");
    tprintf(x,i++,x2,"#de datos, anteriores o posteriores a Çsta acci¢n");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"CELDA1 _n£mero_, CELDA2 _n£mero_, ...");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Escritura de celdas");
    tprintf(x,i++,x2,"");
    for(j=0;j<24;j++) tprintf(x,i++,x2,"");

    c=getch();
    if(c==0){
     c=getch();
     if(c==72){ inicio++;}
     else if(c==73){ inicio+=15;}
     else if(c==81){ if(i>(10+14+24)) inicio-=15;}
     else if(c==80){if(i>(10+24)) inicio--;}
//     else if(i>(10+24)) inicio--;
    }
    if(inicio>0) inicio=0;
    i=4+inicio;
   }while((c!=27)&&(c!=13));
   
   return 0;
}

int ayuda_configuracion_de_datos()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int color_texto_sel=11,color_comentario=2;
   int i,j,x,x2,inicio;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_resaltar);
   gotoxy(4,1); cprintf("CONFIGURACI‡N DE DATOS:");
   gotoxy(4,2); cprintf("----------------------");
   textcolor(7);
   ayuda_imprime_cuadro(2,3,79,25);
   x=4;x2=78;
   inicio=0;
   i=4+inicio;
   do{
    textcolor(color_texto);
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Se puenen configurar datos aunque no se ingresen.");
    tprintf(x,i++,x2," Los datos configurados tienen utilidad en la entrada y en la");
    tprintf(x,i++,x2,"salida.");
    tprintf(x,i++,x2," Existen dos tipos de configuraciones de datos, una es simple y");
    tprintf(x,i++,x2,"poco efectiva, y la otra tiene la ventaja de permitir un orden");
    tprintf(x,i++,x2,"que logra mayor eficiencia en el procesamiento.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i,1,"Primera tipo de configuraci¢n de datos:");
     textcolor(color_texto);
     tprintf(wherex(),i++,x2," (simple y unidimensional)");
    tprintf(x,i++,x2," Se compone por cinco n£meros, y se declara de la siguiente");
    tprintf(x,i++,x2,"manera:");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"# Selecciona el tama§o, la posici¢n, la destribuci¢n de bits y ");
    tprintf(x,i++,x2,"#el sistema de codificaci¢n.");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"FORMATO_DATO1 _n1_ _n2_ _n3_ _n4_ _n5_");
    tprintf(x,i++,x2,"");
    textcolor(color_texto);
    tprintf(x,i++,x2," DESCRIPCI‡N DE COMPONENTES:");
    tprintf(x,i++,x2,"1) C¢digo del sistema de representaci¢n de n£meros.");
    tprintf(x,i++,x2,"2) Cantidad de bits que salta, por cada bit del dato, para su");
    tprintf(x,i++,x2,"formaci¢n.");
    tprintf(x,i++,x2,"3) Posici¢n del bit inicial.");
    tprintf(x,i++,x2,"4) Cantidad de bits del dato.");
    tprintf(x,i++,x2,"5) Posici¢n de la coma.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i,1,"Segundo tipo de configuraci¢n de datos:");
    textcolor(color_texto);
    tprintf(wherex(),i++,x2," (compleja y multidimensional)");
    tprintf(x,i++,x2," Se compone por cuatro n£meros, y se declara de la siguiente");
    tprintf(x,i++,x2,"manera:");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"# Realiza una configuraci¢n compatible con el sistema de selecci¢n");
    tprintf(x,i++,x2,"#por patr¢n. La ubicaci¢n tama§o y distribuci¢n se obtienen del dato");
    tprintf(x,i++,x2,"#y la direcci¢n del sistema de selecci¢n por patr¢n.");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"FORMATO_B_DATO1 _n1_ _n2_ _n3_ _n4_");
    tprintf(x,i++,x2,"");
    textcolor(color_texto);
    tprintf(x,i++,x2," DESCRIPCI‡N DE COMPONENTES:");
    tprintf(x,i++,x2,"1) C¢digo del sistema de representaci¢n de n£meros.");
    tprintf(x,i++,x2,"2) Dato del sistema de selecci¢n por patr¢n, orientado a bits.");
    tprintf(x,i++,x2,"3) Direcci¢n del sistema de selecci¢n por patr¢n, orientado a bits.");
    tprintf(x,i++,x2,"4) Posici¢n de la coma.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Para probar la selecci¢n por patr¢n en datos, pueden utilizarse los");
    tprintf(x,i++,x2,"siguientes programas:");
    tprintf(x,i++,x2,"- Para celdas de 1 bit............. sp_1.exe");
    tprintf(x,i++,x2,"- Para celdas de 2 bits............ ");
    tprintf(x,i++,x2,"- Para celdas de 4 bits............ sp4_1.exe");
    tprintf(x,i++,x2,"- Para celdas de 8 bits............ sp8_1.exe");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Para celdas de mayor cantidad de bits se puede usar el");
    tprintf(x,i++,x2,"programa \"sp8_1.exe\", teniendo en cuenta la diferencia");
    tprintf(x,i++,x2,"que se genera.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"C¢digo del sistema de representaci¢n de n£meros:");
    textcolor(color_texto);
    tprintf(x,i++,x2," Es el mismo para los dos tipos de configuraciones");
    tprintf(x,i++,x2," 1: m¢dulo");
    tprintf(x,i++,x2," 2: signo y m¢dulo");
    tprintf(x,i++,x2," 3: complemento a uno");
    tprintf(x,i++,x2," 4: complemento a dos");
    tprintf(x,i++,x2,"");
    for(j=0;j<24;j++) tprintf(x,i++,x2,"");

    c=getch();
    if(c==0){
     c=getch();
     if(c==72){ inicio++;}
     else if(c==73){ inicio+=15;}
     else if(c==81){ if(i>(10+14+24)) inicio-=15;}
     else if(c==80){if(i>(10+24)) inicio--;}
//     else if(i>(10+24)) inicio--;
    }
    if(inicio>0) inicio=0;
    i=4+inicio;
   }while((c!=27)&&(c!=13));
   
   return 0;
}

int ayuda_ingreso_de_datos()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int color_texto_sel=11,color_comentario=2;
   int i,j,x,x2,inicio;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_resaltar);
   gotoxy(4,1); cprintf("INGRESO DE DATOS:");
   gotoxy(4,2); cprintf("----------------");
   textcolor(7);
   ayuda_imprime_cuadro(2,3,79,25);
   x=4;x2=78;
   inicio=0;
   i=4+inicio;
   do{
    textcolor(color_texto);
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Los datos siempre se ingresan en el sistema decimal, es decir que");
    tprintf(x,i,1,"no tiene efecto la configuraci¢n del sistema numÇrico (");
     textcolor(color_texto_sel);
     tprintf(wherex(),i,1,"EXADECIMAL");
     textcolor(color_texto);
     tprintf(wherex(),i++,x2,")");
    tprintf(x,i++,x2," Se pueden ingresar n£meros con coma y en notaci¢n cient°fica.");
    tprintf(x,i++,x2," Es conveniente configurar el dato antes del ingreso del mismo.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Ingreso de datos:");
    textcolor(color_texto);
    t2printf(x,i,1," Se pueden ingresar hasta ",MAXIMA_CANTIDAD_DE_DATOS);
      tprintf(wherex(),i++,x2," datos, y en la misma l°nea.");
//    tprintf(x,i++,x2,"");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"DATO1 _n£mero_, DATO2 _n£mero_, ...");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Se ingresa el primer y segundo dato");
    tprintf(x,i++,x2,"");  
    tprintf(x,i++,x2,"");
    for(j=0;j<24;j++) tprintf(x,i++,x2,"");

    c=getch();
    if(c==0){
     c=getch();
     if(c==72){ inicio++;}
     else if(c==73){ inicio+=15;}
     else if(c==81){ if(i>(10+14+24)) inicio-=15;}
     else if(c==80){if(i>(10+24)) inicio--;}
//     else if(i>(10+24)) inicio--;
    }
    if(inicio>0) inicio=0;
    i=4+inicio;
   }while((c!=27)&&(c!=13));
   
   return 0;
}

int ayuda_macros()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int color_texto_sel=11,color_comentario=2;
   int i,j,x,x2,inicio;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_resaltar);
   gotoxy(4,1); cprintf("MACROS:");
   gotoxy(4,2); cprintf("------");
   textcolor(7);
   ayuda_imprime_cuadro(2,3,79,25);
   textcolor(color_texto);
   x=4;x2=78;
   inicio=0;
   i=4+inicio;
   do{
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Cada macro es conjunto de instrucciones que puede utilizarse");
    tprintf(x,i++,x2,"varias veces, con s¢lo poner el nombre que la identifique.");
    tprintf(x,i++,x2," Se pueden ingresar indefinidamente macros dentro de macros, pero");
    tprintf(x,i++,x2,"no en forma recursiva, ya que no tiene ning£n mecanismo de parada,");
    tprintf(x,i++,x2,"lo que generar°a un bucle infinito.");
    tprintf(x,i++,x2," Para poder utilizarlas hay que crearlas o definirlas en otro");
    tprintf(x,i++,x2,"archivo.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Inclusi¢n de archivos de macro:");
    textcolor(color_texto);
    tprintf(x,i++,x2," S¢lo se pueden incluir archivos de macros en el archivo principal,");
    tprintf(x,i++,x2,"no se pueden incluir archivos de macros en otros archivos de macros.");
    tprintf(x,i++,x2,"");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"INCLUIR \"nombre de archivo\"");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Incluye las macros que contiene ese archivo");
    textcolor(color_texto);
    tprintf(x,i++,x2," Existe un l°mite de archivos que pueden ser inclu°dos (40");
    t2printf(x,i++,x2,"aproximadamente), y el l°mite de macros es de: ",BUSCA_ERRORES__CANTIDAD_DE_MACROS);
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Inclusi¢n de macros:");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"MACRO _nombre_de_macro_");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Incluye las instrucciones");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Creaci¢n de macros:");
    textcolor(color_texto);
    tprintf(x,i++,x2," No se pueden crear macros en el archivo principal.");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"COMIENZO_DE_MACRO _nombre_de_macro_");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Declara el comienzo");
    textcolor(color_texto_sel);  
    tprintf(x,i++,x2," _Primera instrucci¢n_");
    tprintf(x,i++,x2," _Segunda instrucci¢n_");
    tprintf(x,i++,x2," ...");
    tprintf(x,i,1,"FIN_DE_MACRO");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Termina de incluir instrucciones en la macro");
    textcolor(color_texto);
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Verificaci¢n del sistema:");
    textcolor(color_texto);
    tprintf(x,i++,x2," Se incluye en los archivos de macros, para impedir los conflictos");
    tprintf(x,i++,x2,"de compatibilidad.");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"VERIFICA_CONFIGURACION _constante del sistema_ _operador_ _n£mero_");
    textcolor(color_texto);
    tprintf(x,i++,x2," Si el resultado de la operaci¢n es verdadero, el programa contin£a,");
    tprintf(x,i++,x2,"en cambio si es falso, se detiene y muestra un mensaje de error.");
    tprintf(x,i,1," Las constantes del sistema, son:");
      textcolor(color_texto_sel);
      tprintf(wherex(),i,1," CANTIDAD_DE_BITS_MAP, SALTO1_MAP,");
      textcolor(color_texto);
      tprintf(wherex(),i++,x2," etc.");
    tprintf(x,i++,x2," Los operadores permitidos, son:");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"  < ");
      textcolor(color_texto);
      tprintf(wherex(),i++,x2,": menor");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"  > ");
      textcolor(color_texto);
      tprintf(wherex(),i++,x2,": mayor");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"  <=");
      textcolor(color_texto);
      tprintf(wherex(),i++,x2,": menor o igual");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"  >=");
      textcolor(color_texto);
      tprintf(wherex(),i++,x2,": mayor o igual");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"  ==");
      textcolor(color_texto);
      tprintf(wherex(),i++,x2,": igual");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"  !=");
      textcolor(color_texto);
      tprintf(wherex(),i++,x2,": distinto");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Detecci¢n de errores:");
    textcolor(color_texto);
    tprintf(x,i++,x2," Pr†cticamente son los £nicos errores que se detectan, ");
    tprintf(x,i++,x2,"ya que ocacionar°an problemas graves:");
    tprintf(x,i++,x2,"- Toda clase de bucles infinitos (infinitas instrucciones),");
    tprintf(x,i++,x2,"por ejemplo una macro que llama a la misma macro.");
    tprintf(x,i++,x2,"- Macro no encontrada");
    tprintf(x,i++,x2,"- Archivo de macro no encontrado");
    tprintf(x,i++,x2,"- F°n de macro no encontrada");
    tprintf(x,i++,x2,"");
    for(j=0;j<24;j++) tprintf(x,i++,x2,"");

    c=getch();
    if(c==0){
     c=getch();
     if(c==72){ inicio++;}
     else if(c==73){ inicio+=15;}
     else if(c==81){ if(i>(10+14+24)) inicio-=15;}
     else if(c==80){if(i>(10+24)) inicio--;}
//     else if(i>(10+24)) inicio--;
    }
    if(inicio>0) inicio=0;
    i=4+inicio;
   }while((c!=27)&&(c!=13));
   
   return 0;
}

int ayuda_instrucciones()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int color_texto_sel=11,color_comentario=2;
   int i,j,x,x2,inicio;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_resaltar);
   gotoxy(4,1); cprintf("INSTRUCCIONES:");
   gotoxy(4,2); cprintf("-------------");
   textcolor(7);
   ayuda_imprime_cuadro(2,3,79,25);
   textcolor(color_texto);
   x=4;x2=78;
   inicio=0;
   i=4+inicio;
   do{
    textcolor(color_texto);
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"PRIMER SISTEMA (cinco n£meros)");
    textcolor(color_texto);
    tprintf(x,i++,x2," 1) C¢digo de operaci¢n:");
    tprintf(x,i++,x2,"   - Primer bit, selecciona con 1: la \"escritura en paralelo\" y con");
    tprintf(x,i++,x2,"    0: la \"b£squeda en paralelo\"");
    tprintf(x,i++,x2,"   - Segundo bit, con 1: habilita las entradas en cascada, y con");
    tprintf(x,i++,x2,"    0: las inhabilita");
    tprintf(x,i++,x2,"   - Tercer bit: cambia el sentido de las se§ales en cascada, 1:");
    tprintf(x,i++,x2,"    ascendente, y 0: descendente");
    tprintf(x,i++,x2," 2) Dato:");
    tprintf(x,i++,x2," 3) M†scara:");
    tprintf(x,i++,x2," 4) Dato de la selecci¢n por patr¢n");
    tprintf(x,i++,x2," 5) Direcci¢n de la selecci¢n por patr¢n");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"SEGUNDO SISTEMA (seis n£meros)");
    textcolor(color_texto);
    tprintf(x,i++,x2," Se agrega el c¢digo de salto en cascada, en la segunda posici¢n de la ");
    tprintf(x,i++,x2,"instrucci¢n.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," C¢digo de salto: Es un °ndice para las 16 constantes,");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"SALTO1_MAP, SALTO2_MAP, ..., SALTO16_MAP,");
    textcolor(color_texto);
    tprintf(wherex(),i++,x2," que contienen la cantidad de");
    tprintf(x,i++,x2,"celdas del salto en cascada.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"SELECCI‡N POR PATR‡N:");
    textcolor(color_texto);
    tprintf(x,i++,x2," Es un dispositivo que tiene una salida para cada celda, y su funci¢n");
    tprintf(x,i++,x2,"es la selecci¢n de un conjunto de celdas con un patr¢n de separaci¢n");
    tprintf(x,i++,x2,"variable, distribu°do por toda la memoria. Posee dos sectores de entradas,");
    tprintf(x,i++,x2,"para controlar la selecci¢n. en el primer sector se ingresa un dato, que");
    tprintf(x,i++,x2,"controla la direcci¢n que se ingresa en el segundo sector, los dos poseen");
    tprintf(x,i++,x2,"la misma cantidad de bits.");
    tprintf(x,i++,x2," El n£mero total de modos diferentes de selecci¢n, es igual a tres elevado");
    tprintf(x,i++,x2,"al n£mero de bits.");
    tprintf(x,i++,x2,"");
    for(j=0;j<24;j++) tprintf(x,i++,x2,"");

    c=getch();
    if(c==0){
     c=getch();
     if(c==72){ inicio++;}
     else if(c==73){ inicio+=15;}
     else if(c==81){ if(i>(10+14+24)) inicio-=15;}
     else if(c==80){if(i>(10+24)) inicio--;}
//     else if(i>(10+24)) inicio--;
    }
    if(inicio>0) inicio=0;
    i=4+inicio;
   }while((c!=27)&&(c!=13));
   
   return 0;
}

int ayuda_visualizacion_y_teclado()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int color_texto_sel=11,color_comentario=2;
   int i,j,x,x2,inicio;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_resaltar);
   gotoxy(4,1); cprintf("VISUALIZACI‡N Y TELADO:");
   gotoxy(4,2); cprintf("----------------------");
   textcolor(7);
   ayuda_imprime_cuadro(2,3,79,25);
   textcolor(color_texto);
   x=4;x2=78;
   inicio=0;
   i=4+inicio;
   do{
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2,"VISUALIZACI‡N:");
    textcolor(color_texto);
    tprintf(x,i++,x2,"");
    t2printf(x,i,1," Se visualizan ",CC);
    tprintf(wherex(),i++,x2," celdas, en una tabla. Cada columna representa una celda.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," TABLA:");
    tprintf(x,i++,x2," - Primera fila: Selecci¢n por patr¢n y sentido de la se§al de cascada:");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"    ");
    textcolor(color_texto);
    tprintf(wherex(),i++,x2,": celda seleccionada y cascada descendente");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"    ");
    textcolor(color_texto);
    tprintf(wherex(),i++,x2,": celda seleccionada y cascada ascendente");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"    ");
    textcolor(color_texto);
    tprintf(wherex(),i++,x2,": celda seleccionada y cascada inhabilitada");
    tprintf(x,i++,x2," - Segunda fila: registro de la celda (rojo: 1, gris: 0).");
    tprintf(x,i++,x2," - Tercera fila: datos de las celdas en el sistema binario.");
    tprintf(x,i++,x2," - Posee un °ndice de celda en la parte superior, y un °ndice de bit");
    tprintf(x,i++,x2,"a la derecha. Si aparece una flecha apuntando a un °ndice, indica que");
    tprintf(x,i++,x2,"posee m†s elementos que pueden ser visualizados en esa direcci¢n.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," DATOS: Se muestran debajo de la tabla");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," INSTRUCCIONES: Se presentan en forma de lista numerada.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," COMENTARIO: Se muestra el primer comentario que aparece en el 'txt'.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"TECLADO:");
    tprintf(x,i++,x2,"");
    textcolor(color_texto);
    tprintf(x,i++,x2," Para salir del programa presione la tecla escape (Esc).");
    tprintf(x,i++,x2," Ejecutar todas las instrucciones:.. 'Enter'");
    tprintf(x,i++,x2," Avanzar una instrucci¢n:........... 'Avanza P†gina' o 'barra de espaciado'");
    tprintf(x,i++,x2," Retroceder una instrucci¢n:........ 'Retrocede P†gina'");
    tprintf(x,i++,x2," Visualizar todas las celdas: (cursor)");
    tprintf(x,i++,x2,"  Avanzar una celda:................ 'Flecha hacia la izquierda'");
    tprintf(x,i++,x2,"  Retroceder una celda:............. 'Flecha hacia la derecha'");
    tprintf(x,i++,x2,"  Avanzar 32 celdas:................ 'Flecha hacia arriba'");
    tprintf(x,i++,x2,"  Retroceder 32 celda:.............. 'Flecha hacia abajo'");
    tprintf(x,i++,x2," Visualizar datos:.................. 'Inicio' y 'Fin'");
    tprintf(x,i++,x2," Visualizar los siguientes ocho bits de las celdas:... 'Insert' y 'Supr'");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," FUNCIONES:");
    tprintf(x,i++,x2,"  F1: Ayuda");
    tprintf(x,i++,x2,"  F2: Guardar (s¢lo si aparace el indicador de archivo");
       tprintf(x,i,1,"     modificado: ");
    textcolor(4);
    tprintf(wherex(),i,1,"-ARCH MOD-");
    textcolor(color_texto);
    tprintf(wherex(),i++,x2,")");
    tprintf(x,i++,x2,"  F3: Crear archivo nuevo");
    tprintf(x,i++,x2,"  F4: Editar");
    tprintf(x,i++,x2,"  F5: Agregar instrucci¢n");
    tprintf(x,i++,x2,"  F6: Copiar");
    tprintf(x,i++,x2,"  F7: Pegar");
    tprintf(x,i++,x2,"  F8: Eliminar");
    tprintf(x,i++,x2,"  F9: Agregar macro");
    for(j=0;j<24;j++) tprintf(x,i++,x2,"");

    c=getch();
    if(c==0){
     c=getch();
     if(c==72){ inicio++;}
     else if(c==73){ inicio+=15;}
     else if(c==81){ if(i>(10+14+24)) inicio-=15;}
     else if(c==80){if(i>(10+24)) inicio--;}
//     else if(i>(10+24)) inicio--;
    }
    if(inicio>0) inicio=0;
    i=4+inicio;
   }while((c!=27)&&(c!=13));
   
   return 0;
}

int ayuda_estructura_y_funcionamiento()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int color_texto_sel=11,color_comentario=2;
   int i,j,x,x2,inicio;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_resaltar);
   gotoxy(4,1); cprintf("ESTRUCTURA Y FUNCIONAMIENTO:");
   gotoxy(4,2); cprintf("---------------------------");
   textcolor(7);
   ayuda_imprime_cuadro(2,3,79,25);
   textcolor(color_texto);
   x=4;x2=78;
   inicio=0;
   i=4+inicio;
   do{
    textcolor(color_texto);
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," El programa est† preparado para ejecutar instrucciones desde un archivo");
    tprintf(x,i++,x2,"de texto:");
    tprintf(x,i++,x2,"Primera l°nea: -instrucci¢n 1-");
    tprintf(x,i++,x2,"Segunda l°nea: -instrucci¢n 2-");
    tprintf(x,i++,x2,"       ...");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Cada instrucci¢n debe comenzar en una nueva l°nea, y se compone por");
    tprintf(x,i++,x2,"cinco o seis n£meros, dependiendo del tipo de sistema de simulaci¢n.");
    tprintf(x,i++,x2," Para las instrucciones de seis n£meros: el primero es c¢digo de operaci¢n,");
    tprintf(x,i++,x2,"el segundo es el c¢gigo de salto en cascada, el tercero es el dato, el");
    tprintf(x,i++,x2,"cuarto es la m†scara, el quinto es el dato para la selecci¢n por patr¢n,");
    tprintf(x,i++,x2,"y el sexto es la direcci¢n para la selecci¢n por patr¢n.");
    tprintf(x,i++,x2," Las instrucciones de cinco n£meros no contienen el c¢digo de salto.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2," Se puede ingresar, en el mismo archivo de texto, una serie de variantes:");
    textcolor(color_texto);
    tprintf(x,i++,x2,"- Seleccionar el sistema de numeraci¢n utilizado en la lectura de los");
    tprintf(x,i++,x2,"datos del archivo (decimal o exadecimal)");
    tprintf(x,i++,x2,"- Cambiar la configuraci¢n del sistema de simulaci¢n");
    tprintf(x,i++,x2,"- Cambiar la cantidad de celdas de la palabra (predeterminado en ocho)");
    tprintf(x,i++,x2,"- Configurar datos");
    tprintf(x,i++,x2,"- Ingresar datos (predeterminados en cero)");
    tprintf(x,i++,x2,"- Ingresar datos por celda (desactiva el ingreso de datos)");
    tprintf(x,i++,x2,"- Incluir archivos de macros");
    tprintf(x,i++,x2,"- Incluir macros en la lista de instrucciones");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," TambiÇn se pueden ingresar comentarios en el archivo de texto. Para");
    tprintf(x,i,1,"incluirlos, s¢lo ingrese el caracter '");
      textcolor(color_texto_sel);
      tprintf(wherex(),i,1,"#");
      textcolor(color_texto);
      tprintf(wherex(),i++,x2,"', y todo lo que se encuentre a");
    tprintf(x,i++,x2,"la derecha de este, y en la misma l°nea, no ser† tenido en cuenta por el");
    tprintf(x,i++,x2,"programa. El primer comentario se imprime en la parte superior izquierda");
    tprintf(x,i++,x2,"del programa.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Sistema de numeraci¢n: (debe empezar en una nueva l°nea)");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"DECIMAL");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2,"    # Sistema decimal (predeterminado)");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"EXADECIMAL");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Sistema exadecimal");
    textcolor(color_texto); 
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Configuraci¢n del sistema:");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"NOMBRE_DE_SISTEMA_MAP _nombre_ ");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Nombre del sistema de simulaci¢n");
    textcolor(color_texto);
    textcolor(color_comentario);
    tprintf(x,i++,x2,"# Cantidad de n£meros en las instrucciones");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP _n£mero_");
    tprintf(x,i,1,"CANTIDAD_DE_BITS_MAP _n£mero_");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Cantidad de bits por celda");
    textcolor(color_texto_sel); 
    tprintf(x,i,1,"CANTIDAD_DE_SALTOS_MAP _n£mero_");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Cantidad de saltos en cascada");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"CANTIDAD_DE_SALTOS_ADICIONAL_MAP _n£mero_");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Cantidad de saltos adicionales");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"SALTO1_MAP  _n£mero_");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Primer salto en cascada");
    textcolor(color_texto_sel); 
    tprintf(x,i++,x2," ...");
    tprintf(x,i,1,"SALTO16_MAP _n£mero_");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Èltimo salto en cascada");
    textcolor(color_texto); 
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Cantidad de celdas de la palabra:");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"CANTIDAD_DE_CELDAS _n£mero_");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # cantidad de celdas");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Configuraci¢n de datos:");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"# Selecciona el tama§o, la posici¢n, la destribuci¢n de bits y ");
    tprintf(x,i++,x2,"#el sistema de codificaci¢n.");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"FORMATO_DATO1 _n1_ _n2_ _n3_ _n4_ _n5_");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"# Realiza una configuraci¢n compatible con el sistema de selecci¢n");
    tprintf(x,i++,x2,"#por patr¢n. La ubicaci¢n tama§o y distribuci¢n se obtienen del dato");
    tprintf(x,i++,x2,"#y la direcci¢n del sistema de selecci¢n por patr¢n.");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"FORMATO_B_DATO1 _n1_ _n2_ _n3_ _n4_");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Ingreso de datos:");
    textcolor(color_texto);
    t2printf(x,i,1," Se pueden ingresar hasta ",MAXIMA_CANTIDAD_DE_DATOS);
      tprintf(wherex(),i++,x2," datos, y en la misma l°nea.");
//    tprintf(x,i++,x2,"");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"DATO1 _n£mero_, DATO2 _n£mero_, ...");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Se ingresa el primer y segundo dato");
    tprintf(x,i++,x2,"");  
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Ingreso de datos por celda:");
    textcolor(color_texto);
    tprintf(x,i++,x2," Antes de ingresar los datos de las celdas, es conveniente");
    tprintf(x,i++,x2,"definir la cantidad de celdas. TambiÇn pueden ingresarse en la");
    tprintf(x,i++,x2,"misma l°nea.");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"# Al ingresar al menos un dato por celda, impide el ingreso");
    tprintf(x,i++,x2,"#de datos, anteriores o posteriores a Çsta acci¢n");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"CELDA1 _n£mero_, CELDA2 _n£mero_, ...");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Escritura de celdas");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Inclusi¢n de archivos de macros:");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"INCLUIR \"_nombre de archivo_\"");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Incluye todas las macros del archivo");
    tprintf(x,i++,x2,"");  
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Inclusi¢n de macros:");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"MACRO _nombre de la macro_");
      textcolor(color_comentario);
      tprintf(wherex(),i++,x2," # Incluye las instrucciones de la macro");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Reglas para la escritura del archivo de texto:");
    textcolor(color_texto);
    tprintf(x,i++,x2,"- Todas las declaraciones, excepto en el ingreso de datos, deben");
    tprintf(x,i++,x2,"comenzar en una l°nea nueva.");
    tprintf(x,i++,x2,"- Las comas pueden reemplazarse con espacios.");
    tprintf(x,i++,x2,"- Los caracteres en min£scula se interpretan igual que en may£scula.");
    tprintf(x,i++,x2,"- Los caracteres permitidos para declaraciones de nombres son:");
    tprintf(x,i++,x2,"letras sin acento, n£meros y caracter de subrayado '_', en ");
    tprintf(x,i++,x2,"cualquier orden.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Ejemplo:");
    textcolor(color_texto);
    textcolor(color_comentario);
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2,"# Obtiene una nand, entre el primer y segundo bit de cada celda,");
    tprintf(x,i++,x2,"# el resultado lo escribe en el tercer bit, el cual debe poseer cero");
    tprintf(x,i++,x2,"# como estado inicial.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2,"# Estado predeterminado de codificaci¢n numÇrica.");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"DECIMAL");
    tprintf(x,i++,x2,"");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"################################################################");
    tprintf(x,i++,x2,"#                                                              #");
    tprintf(x,i++,x2,"#             DECLARA LA CONFIGURACION DEL SISTEMA             #");
    tprintf(x,i++,x2,"#                                                              #");
    tprintf(x,i++,x2,"################################################################");
    tprintf(x,i++,x2,"#                                                              #");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"  NOMBRE_DE_SISTEMA_MAP   Sistema_por_Defecto");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"#                                                              #");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"  CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP     6              ");
    textcolor(color_comentario);
    tprintf(wherex(),i++,x2,"#");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"  CANTIDAD_DE_BITS_MAP                          4              ");
    textcolor(color_comentario);
    tprintf(wherex(),i++,x2,"#");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"  CANTIDAD_DE_SALTOS_MAP                        1              ");
    textcolor(color_comentario);
    tprintf(wherex(),i++,x2,"#");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"  CANTIDAD_DE_SALTOS_ADICIONAL_MAP              0              ");
    textcolor(color_comentario);
    tprintf(wherex(),i++,x2,"#");
    textcolor(color_texto_sel);
    tprintf(x,i,1,"   SALTO1_MAP                                 1                ");
    textcolor(color_comentario);
    tprintf(wherex(),i++,x2,"#");
    tprintf(x,i++,x2,"#                                                              #");
    tprintf(x,i++,x2,"################################################################");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2,"# Declara la cantidad de celdas del programa");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"CANTIDAD_DE_CELDAS   8");
    tprintf(x,i++,x2,"");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"# Ingreso de datos distribu°dos");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"DATO1=138, DATO2=40, DATO3=0, DATO4=0");
    tprintf(x,i++,x2,"");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"# Sistema de codificaci¢n numÇrica");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"EXADECIMAL");
    tprintf(x,i++,x2,"");
    textcolor(color_comentario);
    tprintf(x,i++,x2,"################################################################");
    tprintf(x,i++,x2,"# COMIENZO DE INSTRUCCIONES                                    #");
    tprintf(x,i++,x2,"#                                                              #");
    tprintf(x,i++,x2,"#  (C¢digo                              (Dato     (Direcci¢n   #");
    tprintf(x,i++,x2,"#  de Op.) (Salto)  (Dato)  (M†scara)   Patr¢n)   Patr¢n)      #");
    textcolor(color_texto_sel);
    tprintf(x,i++,x2,"      0       0         0         3         7         0");
    tprintf(x,i++,x2,"      1       0         4         4         7         0");
    tprintf(x,i++,x2,"      0       0         1         3         7         0");
    tprintf(x,i++,x2,"      1       0         4         4         7         0");
    tprintf(x,i++,x2,"      0       0         2         3         7         0");
    tprintf(x,i++,x2,"      1       0         4         4         7         0");
    for(j=0;j<24;j++) tprintf(x,i++,x2,"");

    c=getch();
    if(c==0){
     c=getch();
     if(c==72){ inicio++;}
     else if(c==73){ inicio+=15;}
     else if(c==81){ if(i>(10+14+24)) inicio-=15;}
     else if(c==80){if(i>(10+24)) inicio--;}
//     else if(i>(10+24)) inicio--;
    }
    if(inicio>0) inicio=0;
    i=4+inicio;
   }while((c!=27)&&(c!=13));
   
   return 0;
}

int ayuda_ejecucion()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int i,j,x,x2,inicio;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_resaltar);
   gotoxy(4,1); cprintf("EJECUCI‡N DEL PROGRAMA:");
   gotoxy(4,2); cprintf("----------------------");
   textcolor(7);
   ayuda_imprime_cuadro(2,3,79,25);
   textcolor(color_texto);
   x=4;x2=78;
   inicio=0;
   i=4+inicio;
   do{
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Para ejecutar el programa realice una de estas acciones");
    textcolor(color_texto);
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," 1) Arrastre y suelte el archivo de texto sobre el programa.");
    tprintf(x,i++,x2," 2) Cree una nueva acci¢n para el tipo de archivo que desee probar,");
    tprintf(x,i++,x2,"de este modo se abrir† con el programa.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Se aconseja realizar la £ltima acci¢n para que los archivos creados");
    tprintf(x,i++,x2,"no tengan que permanecer junto al programa. Permitiendo la");
    tprintf(x,i++,x2,"clasificaci¢n de los mismos.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Ubicaci¢n del Programa y de las Macros:");
    textcolor(color_texto);
    tprintf(x,i++,x2," El programa puede ser ubicado en cualquier carpeta.");
    tprintf(x,i++,x2," Se aconseja la siguiente ubicaci¢n para el programa:");
    tprintf(x,i++,x2,"  C:\\PFSV\\BIN\\");
    tprintf(x,i++,x2," Los archivos de macros pueden ubicarse junto al programa, o");
    tprintf(x,i++,x2,"en un archivo que posee la siguiente direcci¢n:");
    tprintf(x,i++,x2,"  ..\\INCLUIR\\");
    tprintf(x,i++,x2," Se aconseja la siguiente ubicaci¢n para las macros:");
    tprintf(x,i++,x2,"  C:\\PFSV\\INCLUIR\\");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2,"");
    for(j=0;j<24;j++) tprintf(x,i++,x2,"");

    c=getch();
    if(c==0){
     c=getch();
     if(c==72){ inicio++;}
     else if(c==73){ inicio+=15;}
     else if(c==81){ if(i>(10+14+24)) inicio-=15;}
     else if(c==80){if(i>(10+24)) inicio--;}
//     else if(i>(10+24)) inicio--;
    }
    if(inicio>0) inicio=0;
    i=4+inicio;
   }while((c!=27)&&(c!=13));
   
   return 0;
}

int ayuda_configuracion()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int i,j,x,x2,inicio;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_resaltar);
   gotoxy(4,1); cprintf("SISTEMA DE SIMULACI‡N DE LA MEMORIA:");
   gotoxy(4,2); cprintf("-----------------------------------");
   textcolor(7);
   ayuda_imprime_cuadro(2,3,79,25);
   textcolor(color_texto);
   x=4;x2=78;
   inicio=0;
   i=4+inicio;
   do{
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Configuraci¢n actual del sistema:");
    textcolor(color_texto);
    tprintf(x,i++,x2,"");
    tsprintf(x,i++,x2," NOMBRE_DE_SISTEMA_MAP.... ",NOMBRE_DE_SISTEMA_MAP);
    tprintf(x,i++,x2,"");
    t2printf(x,i++,x2," CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP........ ",CANTIDAD_DE_PARAMETROS_DE_INSTRUCCION_MAP);
    t2printf(x,i++,x2," CANTIDAD_DE_BITS_MAP............................. ",CANTIDAD_DE_BITS_MAP);
    t2printf(x,i++,x2," CANTIDAD_DE_SALTOS_MAP........................... ",CANTIDAD_DE_SALTOS_MAP);
    t2printf(x,i++,x2," CANTIDAD_DE_SALTOS_ADICIONAL_MAP................. ",CANTIDAD_DE_SALTOS_ADICIONAL_MAP);
    t6printf(x,i++,x2," SALTO1_MAP............................. ",SALTO1_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>1)
     t6printf(x,i++,x2," SALTO2_MAP............................. ",SALTO2_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>2)
     t6printf(x,i++,x2," SALTO3_MAP............................. ",SALTO3_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>3)
     t6printf(x,i++,x2," SALTO4_MAP............................. ",SALTO4_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>4)
     t6printf(x,i++,x2," SALTO5_MAP............................. ",SALTO5_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>5)
     t6printf(x,i++,x2," SALTO6_MAP............................. ",SALTO6_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>6)
     t6printf(x,i++,x2," SALTO7_MAP............................. ",SALTO7_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>7)
     t6printf(x,i++,x2," SALTO8_MAP............................. ",SALTO8_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>8)
     t6printf(x,i++,x2," SALTO9_MAP............................. ",SALTO9_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>9)
     t6printf(x,i++,x2," SALTO10_MAP............................ ",SALTO10_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>10)
     t6printf(x,i++,x2," SALTO11_MAP............................ ",SALTO11_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>11)
     t6printf(x,i++,x2," SALTO12_MAP............................ ",SALTO12_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>12)
     t6printf(x,i++,x2," SALTO13_MAP............................ ",SALTO13_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>13)
     t6printf(x,i++,x2," SALTO14_MAP............................ ",SALTO14_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>14)
     t6printf(x,i++,x2," SALTO15_MAP............................ ",SALTO15_MAP);
    if((CANTIDAD_DE_SALTOS_MAP+CANTIDAD_DE_SALTOS_ADICIONAL_MAP)>15)
     t6printf(x,i++,x2," SALTO16_MAP............................ ",SALTO16_MAP);
    tprintf(x,i++,x2,"");
    for(j=0;j<24;j++) tprintf(x,i++,x2,"");

    c=getch();
    if(c==0){
     c=getch();
     if(c==72){ inicio++;}
     else if(c==73){ inicio+=15;}
     else if(c==81){ if(i>(10+14+24)) inicio-=15;}
     else if(c==80){if(i>(10+24)) inicio--;}
//     else if(i>(10+24)) inicio--;
    }
    if(inicio>0) inicio=0;
    i=4+inicio;
   }while((c!=27)&&(c!=13));
   
   return 0;
}

int ayuda_descripcion()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int i,j,x,x2,inicio;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_resaltar);
   gotoxy(4,1); cprintf("DESCRIPCI‡N:");
   gotoxy(4,2); cprintf("-----------");
   textcolor(7);
   ayuda_imprime_cuadro(2,3,79,25);
   textcolor(color_texto);
   x=4;x2=78;
   inicio=0;
   i=4+inicio;
   do{
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Es un programa editor, que sirve para crear programas que se pueden");
    tprintf(x,i++,x2,"correr en la memoria asociativa con capacidad de proceso en paralelo.");
    tprintf(x,i++,x2," Los programas creados est†n escritos en c¢digo m†quina, el c¢digo");
    tprintf(x,i++,x2,"que entiende la memoria. êstos programas se dividen en instrucciones.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Las instrucciones contienen cinco n£meros para el primer sistema,");
    tprintf(x,i++,x2,"y seis n£meros para el segundo sistema, el cual contiene el c¢digo");
    tprintf(x,i++,x2,"de salto de cascada. El primer sistema no necesita el c¢digo de salto,");
    tprintf(x,i++,x2,"porque posee uno s¢lo.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Lo £nico que se prueba en la memoria, son las funciones de");
    tprintf(x,i++,x2,"procesamiento. Las otras funciones que posee la memoria son de entrada,");
    tprintf(x,i++,x2,"salida (lectura y escritura) y una funci¢n de salida asociativa.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Las capacidades del editor son las siguientes:");
    textcolor(color_texto);
    tprintf(x,i++,x2," - Creaci¢n de archivos nuevos, seleccionando y editando");
    tprintf(x,i++,x2,"el sistema de simulaci¢n a utilizar.");
    tprintf(x,i++,x2," - Agrupamiento de conjuntos de instrucciones, que se utilizan con mucha");
    tprintf(x,i++,x2,"frecuencia, en macros, pudiendo ser ingresadas con el nombre.");
    tprintf(x,i++,x2," - Visualizaci¢n de la ejecuci¢n del programa creado en el archivo de");
    tprintf(x,i++,x2,"texto, instrucci¢n por instrucci¢n.");
    tprintf(x,i++,x2," - Creaci¢n, copia, pegado y eliminaci¢n de las instrucciones y");
    tprintf(x,i++,x2,"macro-instrucciones, al mismo tiempo muestra del resultado de la");
    tprintf(x,i++,x2,"ejecuci¢n de la instrucci¢n o macro-instrucci¢n en el monitor.");
    tprintf(x,i++,x2," - Retroceso de la ejecuci¢n de las instrucciones o macros.");
    tprintf(x,i++,x2," - Visualizaci¢n de datos en punto fijo de hasta 64 bits.");
    tprintf(x,i++,x2," - Visualizaci¢n de todo el contenido, en c¢digo binario, de la");
    tprintf(x,i++,x2,"palabra creada, que puede tener una cantidad casi ilimitada de celdas,");
    tprintf(x,i++,x2,"y hasta 32 bits por celda.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Representaci¢n de n£meros reales:");
    textcolor(color_texto);
    tprintf(x,i++,x2," - Punto fijo de 64 bits");
    tprintf(x,i++,x2," - Complemento a 2");
    tprintf(x,i++,x2," - Complemento a 1");
    tprintf(x,i++,x2," - M¢dulo");
    tprintf(x,i++,x2," - Signo y m¢dulo");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Se puede seleccionar un formato diferente para cada dato, y se lo");
    tprintf(x,i++,x2,"puede ubicar en cualquier parte de la palabra.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"                       UTILIZACI‡N:");
    textcolor(color_texto);
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," El c¢digo generado con este programa puede ser aplicado directamente");
    tprintf(x,i++,x2,"en la memoria, sin embargo tiene muchos inconvenientes, por ejemplo");
    tprintf(x,i++,x2,"un programa s¢lo sirve para una sola o pocas clases de memorias, es");
    tprintf(x,i++,x2,"decir hay que programar varias veces una funci¢n o procedimiento.");
    tprintf(x,i++,x2," Sin embargo podr°an ser utilizados algunos programas, por no requerir");
    tprintf(x,i++,x2,"un procesamiento que genere instrucciones, lo que resulta en un mayor");
    tprintf(x,i++,x2,"rendimiento.");
    tprintf(x,i++,x2," El mejor uso que se le puede dar a este programa, es el de probar el");
    tprintf(x,i++,x2,"comportamiento de las instrucciones, para luego escribir ese c¢digo");
    tprintf(x,i++,x2,"adaptado en un lenguage de programaci¢n, en este caso C.");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Caracter°sticas del c¢digo generado en este programa:");
    textcolor(color_texto);
    tprintf(x,i++,x2," - Aplicaci¢n directa a la m†quina");
    tprintf(x,i++,x2," - No puede ser modificado durante la ejecuci¢n");
    tprintf(x,i++,x2," - No permite variables");
    tprintf(x,i++,x2," - No permite bucles de repetici¢n");
    tprintf(x,i++,x2," - No permite saltos, condicional o incondicional");
    tprintf(x,i++,x2," - M†xima velocidad de ejecuci¢n");
    tprintf(x,i++,x2," - Un programa puede ser aplicado a muy pocas m†quinas distintas");
    tprintf(x,i++,x2," - Es sencillo el cambio de este c¢digo al de C");
    tprintf(x,i++,x2,"");
    textcolor(color_resaltar);
    tprintf(x,i++,x2,"Caracter°sticas del c¢digo generado en el lenguage de programaci¢n C:");
    textcolor(color_texto);
    tprintf(x,i++,x2," No tiene los inconvenientes del c¢digo de este programa, pero necesita");
    tprintf(x,i++,x2,"ser procesado, antes de llegar a la m†quina.");
    tprintf(x,i++,x2," - Aplicaci¢n indirecta a la m†quina (pre-procesamiento y procesamiento");
    tprintf(x,i++,x2,"del c¢digo)");
    tprintf(x,i++,x2," - Puede ser creado para muchos tipos de m†quinas (variantes de la");
    tprintf(x,i++,x2,"memoria)");
    tprintf(x,i++,x2," - Se puede utilizar toda la potencia del lenguage");
    tprintf(x,i++,x2," - Se puede utilizar tambiÇn el c¢digo de m†quina");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2," Las ventajas superan con amplio margen a las desventajas, y el c¢digo");
    tprintf(x,i++,x2,"escrito puede considerarse como definitivo.");
    tprintf(x,i++,x2,"");
    tprintf(x,i++,x2,"");
    for(j=0;j<24;j++) tprintf(x,i++,x2,"");

    c=getch();
    if(c==0){
     c=getch();
     if(c==72){ inicio++;}
     else if(c==73){ inicio+=15;}
     else if(c==81){ if(i>(10+14+24)) inicio-=15;}
     else if(c==80){if(i>(10+24)) inicio--;}
    }
    if(inicio>0) inicio=0;
    i=4+inicio;
   }while((c!=27)&&(c!=13));
   
   return 0;
}

int imprime_opciones_de_ayuda(int opcion)
{
   int i,x,y;
   int h;
   int color_seleccion=1,color_fondo=0,color_resaltar=15;


   textbackground(color_fondo);
   textcolor(15);
   gotoxy(22,1); cprintf("AYUDA:");
   gotoxy(22,2); cprintf("-----");

   textcolor(11);
   if(opcion==0) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,4);  cprintf("1)  DESCRIPCI‡N DEL PROGRAMA");
   rellena_con_caracter(' ',80);
   if(opcion==1) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,6);  cprintf("2)  SISTEMA DE SIMULACI‡N DE LA MEMORIA");
   rellena_con_caracter(' ',80);
   if(opcion==2) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,8);  cprintf("3)  EJECUCI‡N DEL PROGRAMA");
   rellena_con_caracter(' ',80);
   if(opcion==3) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,10); cprintf("4)  ESTRUCTURA Y FUNCIONAMIENTO");
   rellena_con_caracter(' ',80);
   if(opcion==4) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,12); cprintf("5)  VISUALIZACI‡N Y TECLADO");
   rellena_con_caracter(' ',80);
   if(opcion==5) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,14); cprintf("6)  INSTRUCCIONES");
   rellena_con_caracter(' ',80);
   if(opcion==6) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,16); cprintf("7)  MACROS");
   rellena_con_caracter(' ',80);
   if(opcion==7) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,18); cprintf("8)  INGRESO DE DATOS");
   rellena_con_caracter(' ',80);
   if(opcion==8) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,20); cprintf("9)  CONFIGURACI‡N DE DATOS");
   rellena_con_caracter(' ',80);
   if(opcion==9) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,22); cprintf("10) INGRESO DE DATOS POR CELDA");
   rellena_con_caracter(' ',80);
   if(opcion==10) textbackground(color_seleccion);
   else          textbackground(color_fondo);
   gotoxy(1,24); cprintf("11) SALIR");
   rellena_con_caracter(' ',80);

   return 0;
}

int ayuda_creditos()
{
   char c;
   int color_seleccion=1,color_fondo=0,color_texto=7,color_resaltar=15;
   int i;

   textbackground(color_fondo);
   clrscr();
   textcolor(color_texto);
   for(i=7;i<9;i++){
    textbackground(i+1);
    textcolor(i+1);
    ayuda_imprime_cuadro(1+i,2+i,80-i,24-i);
   }

   textbackground(color_fondo);
   textcolor(color_texto);
   gotoxy(15,12);
   cprintf("EL PROGRAMA FUE CREADO POR:");
   textcolor(color_resaltar);
   cprintf(" DIEGO GERARDO LARROSA");
   gotoxy(15,14);
   textcolor(color_texto);
   cprintf("FECHA DE TERMINACI‡N:");
   textcolor(color_resaltar);
   cprintf(" 23-03-2004");

//   if(getch()==0) getch();
   
   return 0;
}

int imprime_ayuda2()
{
   int i;
   char car;
   int opcion,cantidad_de_opciones=11;
   int actualiza;
   int color_fondo=0;

   opcion=0;actualiza=1;
   do{
      if(actualiza){
       textbackground(color_fondo);
       clrscr();
       actualiza=0;
      }
      imprime_opciones_de_ayuda(opcion);
      car=getch();
      if(car==13){//entrar
       if(opcion==0) ayuda_descripcion();
       if(opcion==1) ayuda_configuracion();
       if(opcion==2) ayuda_ejecucion();
       if(opcion==3) ayuda_estructura_y_funcionamiento();
       if(opcion==4) ayuda_visualizacion_y_teclado();
       if(opcion==5) ayuda_instrucciones();
       if(opcion==6) ayuda_macros();
       if(opcion==7) ayuda_ingreso_de_datos();
       if(opcion==8) ayuda_configuracion_de_datos();
       if(opcion==9) ayuda_ingreso_de_datos_por_celda();
       if(opcion==10){ ayuda_creditos(); break;}
       actualiza=1;
      }
      else if(car==0){
       car=getch();
       if(car==72){//arriba
        opcion--; if(opcion<0) opcion=cantidad_de_opciones-1;
       }
       else if(car==80){//abajo
        opcion++; if(opcion>=cantidad_de_opciones) opcion=0;
       }
      }
     }while(((car!=27)&&(car!=13))||(actualiza));


   return 0;
}



#if EJECUTA_AYUDA_EN_MAIN
main()
{
   char c;

/*
   do{
      //imprime_ayuda();
*/
      imprime_ayuda2();
/*
      textbackground(0);
      clrscr();
      textcolor(7);
      cprintf("Desea continuar (S\\N)");
      c=getch(); if(c==0) getch();
     }while((c!=27)&&(c!='N')&&(c!='n'));
*/
   exit(0);
}
#endif

#undef EJECUTA_AYUDA_EN_MAIN
