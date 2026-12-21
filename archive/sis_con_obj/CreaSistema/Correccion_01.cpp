
Error encontrado:

Mal:
   if((dir4|dto4)<(dir_mitad|dto_completo)){
printf("[pasa 13]");
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir4|dto4,dir|dir_mitad|dto_completo,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dir_mitad|dto_completo);
   }

Corregido:
   if((dir4|dto4)<(dir4|dir_mitad|dto_completo)){
printf("[pasa 13]");
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir4|dto4,dir|dir_mitad|dto_completo,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dir_mitad|dto_completo);
   }


int _MAPOLUES_multiplicacion_c2(MAP *map, // puntero del bloque
        unsigned int _spc_dato,     // dato de la distribuci¢n compleja
        unsigned int _spc_dir,      // direcci¢n de la distribuci¢n compleja
        MAP_FORMATO_DE_DATO *a,     // operando 1, longitud simple (1l)
        MAP_FORMATO_DE_DATO *b,     // operando 2, 1l
        MAP_FORMATO_DE_DATO *s,     // resultado, longitud doble (2l)
        MAP_FORMATO_DE_DATO *x1,    // auxiliar 1, 2l
        MAP_FORMATO_DE_DATO *x2,    // auxiliar 2, 2l
        MAP_FORMATO_DE_DATO *x3,    // auxiliar 3, 1l
        MAP_FORMATO_DE_DATO *x4,    // auxiliar 4, 1l
        MAP_FORMATO_DE_DATO *x5,    // auxiliar 5, 1l
        MAP_FORMATO_DE_DATO *x6)    // auxiliar 6, 1l
{
   //              a,   b,   s,  x1,  x2,  x3,  x4,  x5,  x6
   unsigned int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8,  m9;
   unsigned int dir1,dir2,dir3,dir4,dir5,dir6,dir7,dir8,dir9;
   unsigned int dto1,dto2,dto3,dto4,dto5,dto6,dto7,dto8,dto9;
   unsigned int dir_mitad,dto_mitad;//para los datos que se dividen: x1, s y x3
   unsigned int dto_desp,//dato para el desplazamiento
                dto_s1,//selecciona 4 bits
                dto_s2;//selecciona el resto de los bits
   unsigned int dto_aux,dir_aux,dir_ultimo_bit1,dir_ultimo_bit2;
   unsigned int m_suma1,m_suma2;//suma de m scaras
   unsigned int m_a,m_b,dir_a,dir_b,simetria_ayb;
   int tam;
   unsigned int dto,dir;
   int i,cont,j;
   int salto;
   unsigned int dto_suma,dir_suma;
   unsigned int dto_completo;
   unsigned int primer_uno,mascara_primer_uno,_primer_uno,primer_uno_spc;
   unsigned int spc_dato=_spc_dato,spc_dir=_spc_dir;
   
#if MAP_CONTROL_DE_FORMATO_DE_DATO == 1
   if(MAP_controla_alineacion_formato_de_dato(x1)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x4)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(a)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(b)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   if(MAP_controla_alineacion_formato_de_dato(x2)) return MAP_ERR_MULT|MAP_ERR_FD_NO_LINEAL;
   //revisa si tienen el mismo formato
   if(MAP_compara_formato_de_dato(x1,s)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x1,x3)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;

   if(MAP_compara_formato_de_dato(x4,x5)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;
   if(MAP_compara_formato_de_dato(x4,x6)) return MAP_ERR_MULT|MAP_ERR_FD_DISTINTO;

   if(MAP_controla_uniforme_formato_de_dato(x1)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x4)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(a)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(b)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;
   if(MAP_controla_uniforme_formato_de_dato(x2)) return MAP_ERR_MULT|MAP_ERR_FD_NO_UNIFORME;

   //if(a->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_MULT|MAP_ERR_FD_EN_REPRESENTACION;
   //if(b->tipo!=MAP_COMPLEMENTO_A_DOS) return MAP_ERR_MULT|MAP_ERR_FD_EN_REPRESENTACION;
#endif

   //cambia la forma de selecci¢n por patr¢n, de bits a celdas
   //horizontal
   dto1=a->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir1=a->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto2=b->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir2=b->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto3=s->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir3=s->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto4=x1->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir4=x1->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto5=x2->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir5=x2->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto6=x3->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir6=x3->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto7=x4->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir7=x4->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto8=x5->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir8=x5->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   dto9=x6->dato_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;
   dir9=x6->dir_patron>>MAP_CONSTANTE_DE_DESPLAZAMIENTO;

   primer_uno=MAPU_primer_uno_de_dato(dto4);
   primer_uno_spc=0;//MAP_primer_uno_de_dato(spc_dato);
   mascara_primer_uno=primer_uno-1;
   dir_mitad=dto3&(~(dto3>>1));
   dto_mitad=dto1;

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   // correcci¢n de posibles errores
   spc_dir&=~spc_dato;
   dir1&=~dto1; dir2&=~dto2; dir3&=~dto3; dir4&=~dto4;
   dir5&=~dto5; dir6&=~dto6; dir7&=~dto7; dir8&=~dto8;
   dir9&=~dto9;
   
   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto4,spc_dir|dir4)) return MAP_ERR_MULT|MAP_ERR_SP_UBICACION_E;
   if(MAP_controla_ubicacion_de_seleccion_por_patron(
           dto7,spc_dir|dir7)) return MAP_ERR_MULT|MAP_ERR_SP_UBICACION_E;
   //posici¢n de x2
   if((dir5&mascara_primer_uno)==0) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   //separaci¢n
   if(dto4&1) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto7)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto1)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto2)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   if(primer_uno!=MAPU_primer_uno_de_dato(dto5)) return MAP_ERR_MULT|MAP_ERR_SP_S_DISTINTO;
   //tama¤o
   if(dir_mitad&dto1) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   if(dir_mitad&dto2) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   if(dir_mitad&dto7) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
   //ubicaci¢n
   if((dir_mitad&dir7)==0) return MAP_ERR_MULT|MAP_ERR_SP_OTRO;
#endif
   //vertical
   m1=1<<(a->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m2=1<<(b->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m3=1<<(s->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m4=1<<(x1->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m5=1<<(x2->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m6=1<<(x3->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m7=1<<(x4->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m8=1<<(x5->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);
   m9=1<<(x6->dir_patron&MAP_MASCARA_CONSTANTE_DE_DESPLAZAMIENTO);

#if MAP_CONTROL_DE_SELECCION_POR_PATRON == 1
   //superposici¢n
   //no se superponen
   m_suma1=m_suma2=m3;
   m_suma2|=m4;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m6;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m7;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m8;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m_suma2;
   m_suma2|=m9;
   if(m_suma1==m_suma2) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m3==m4)||(m3==m6)||(m3==m7)||(m3==m8)||(m3==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m4==m6)||(m4==m7)||(m4==m8)||(m4==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m6==m7)||(m6==m8)||(m6==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if((m7==m8)||(m7==m9)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   //   if(m8==m9) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   m_suma1=m3|m4|m6;
   m_suma2=m7|m8|m9;
   //a
   if(m1&m_suma1){
    if((dir1&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1&m_suma2){
    dir_suma=mascara_primer_uno|dir_mitad;
    if((dir1&dir_suma)==(dir3&dir_suma)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m1&m5){
    if((dir1&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   //b
   if(m2&m_suma1){
    if((dir2&mascara_primer_uno)==(dir3&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2&m_suma2){
    dir_suma=mascara_primer_uno|dir_mitad;
    if((dir2&dir_suma)==(dir3&dir_suma)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
   if(m2&m5){
    if((dir2&mascara_primer_uno)==(dir5&mascara_primer_uno)) return MAP_ERR_MULT|MAP_ERR_SP_SUPERPOSICION;
   }
#endif

j=0;
printf("\nComienzo busca errores:\n");

   dto=dto4|spc_dato;
   dir=dir4|spc_dir;
   tam=a->tam;
   //selecciona multiplicando y multiplicador, seg£n su ubicaci¢n
   if((dir1&dir_mitad)==0){//a en la primera posici¢n
    dir_a=dir1; m_a=m1;// multiplicador
    dir_b=dir2; m_b=m2;// multiplicando
   }
   else{//a en la segunda posici¢n
    dir_a=dir2; m_a=m2;// multiplicador 
    dir_b=dir1; m_b=m1;// multiplicando
   }
   //detecta si a y b se pueden convertir en positivo al mismo tiempo
   simetria_ayb=0;
   if(((dir_a&dir_mitad)==0)&&(dir_b&dir_mitad)&&
      ((dir_a&mascara_primer_uno)==(dir_b&mascara_primer_uno))&&
      (m_a==m_b)) simetria_ayb=1;
   ///////////////////////////////////////////////////////////
   // CONVERSIàN DEL MULTIPLICANDO Y MULTIPLICADOR EN POSITIVO
   ///////////////////////////////////////////////////////////
   dto_completo=dto1|mascara_primer_uno;
   if(simetria_ayb){
    // borra x1, s y x3
    _F_MAP(map,0,0,0,0,dto,dir);
    _F_MAP(map,1,0,0,m3|m4|m6,dto,dir);
    //traslada el £ltimo bit de a y b a la £ltima celda
    dto_suma=spc_dato|dir_mitad;
    dir_suma=dir|dir_a|dto1;
    _F_MAP(map,0,0,m_a,m_a,dto_suma,dir_suma);
    if(dto_completo>(dir_a|dto1)){
     //traslada la comparaci¢n al £ltimo bit de la palabra
     _primer_uno=MAPU_primer_uno_de_dato(dir_mitad);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir|dto_completo,dto_suma,_primer_uno);
     _F_MAP(map,6,salto, 0, 0,dto_suma,dir|dto_completo);
    }
    //expansi¢n del £ltimo bit
    j|=MAPU_expansion_de_la_ultima_celda(map,dto_suma,dto1,dir);
    m_suma1=m3|m6;
    _F_MAP(map,1,0,m_suma1,m_suma1,dto,dir);

    if(dir_a&mascara_primer_uno){
     //copia positivo
     _F_MAP(map,0,0,m_a,m_a,dto,dir|dir_a);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,primer_uno);
     _F_MAP(map,2,salto, 0,m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
     //copia negativo
     _F_MAP(map,0,0, 0,m_a,dto,dir|dir_a);
     salto=MAP_recorrido_con_salto_descendente(
                map,dir|dir_a,dir,dto,primer_uno);
     _F_MAP(map,2,salto,m3,m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
    }
    else{
     //copia positivo
     _F_MAP(map,0,0,m_a,m_a|m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
     //copia negativo
     _F_MAP(map,0,0,m3,m_a|m3,dto,dir);
     _F_MAP(map,1,0,m4,m4,dto,dir);
    }
    //incrementa si es negativo
    j|=MAPLOUET3_incremento_cdym(
               map,spc_dato|dir_mitad,dto1,dir,m4,m6,MAP_SEL_P_MEDIO);
    //fin de incremento
    m_suma1=m4|m6;
    m_suma2=m3|m4|m6;
    _F_MAP(map,0,0, m3, m_suma2,dto,dir);
    _F_MAP(map,1,0, m_suma1, m_suma1,dto,dir);

    _F_MAP(map,0,0, m3, m3|m6,dto,dir);
    _F_MAP(map,1,0, m6, m_suma1,dto,dir);
   }
   else{///////////////////////////////////////////
    // borra x2 y s
    _F_MAP(map,0,0, 0, 0,dto|mascara_primer_uno,dir);
    _F_MAP(map,1,0, 0,m5,dto,dir|dir5);
    _F_MAP(map,1,0, 0,m3,dto,dir);
    if((dir_a&dir_mitad)==0){//a, no se desplaza
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir5;
     if((dir_b&dir_mitad)==0){//b se desplaza a la izquierda
      //copia b en s
      _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
      if(dir3<dir_b){
       salto=MAP_recorrido_con_salto_descendente(
                  map,dir|dir_b,dir,dto_suma,primer_uno);
       _F_MAP(map,2,salto, 0, 0,dto_suma,dir);
      }
      _F_MAP(map,1,0,m3,m3,dto_suma,dir);
      
      j|=MAPLUSE_desplazamiento_a_la_izquierda_pot2(
               map,spc_dato,dto3,dir,m3,tam);
      //copia de s a x2
      _F_MAP(map,0,0,m3,m3,dto_suma,dir|dir_mitad);
      salto=MAP_recorrido_con_salto_ascendente(
                map,dir|dir_mitad,dir_suma|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,7,0,m5,m5,dto_suma,dir_suma|dir_mitad);
     }
     else{// b no se desplaza
      _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
      if((dir5|dir_mitad)>dir_b){
       salto=MAP_recorrido_con_salto_ascendente(
                  map,dir|dir_b,dir_suma|dir_mitad,dto_suma,primer_uno);
       _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma|dir_mitad);
      }
      else if((dir5|dir_mitad)<dir_b){
       salto=MAP_recorrido_con_salto_descendente(
                  map,dir|dir_b,dir_suma|dir_mitad,dto_suma,primer_uno);
       _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma|dir_mitad);
      }
      else{
       _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma|dir_mitad);
      }
     }
     //copia a en x2
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir5>dir_a){
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_a,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma);
     }
     else if(dir5<dir_a){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma);
     }
     else{
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
     }
    }
    else{//a, se desplaza a la derecha
     dto_suma=spc_dato|dto1;
     dir_suma=dir|dir_mitad|dir5;

     //copia a en s
     _F_MAP(map,0,0,m_a,m_a,dto_suma,dir|dir_a);
     if(dir_mitad<dir_a){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_a,dir|dir_mitad,dto_suma,primer_uno);
      _F_MAP(map,2,salto, 0, 0,dto_suma,dir|dir_mitad);
     }
     _F_MAP(map,1,0,m3,m3,dto_suma,dir|dir_mitad);
      
     j|=MAPLUSE_desplazamiento_a_la_derecha_pot2(
              map,spc_dato,dto3,dir,m3,tam);
     //copia de s a x2
     _F_MAP(map,0,0,m3,m3,dto_suma,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir|dir5,dto_suma,primer_uno);
     _F_MAP(map,7,0,m5,m5,dto_suma,dir|dir5);

     //copia b en x2
     _F_MAP(map,0,0,m_b,m_b,dto_suma,dir|dir_b);
     if((dir5|dir_mitad)>dir_b){
      salto=MAP_recorrido_con_salto_ascendente(
                 map,dir|dir_b,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,7,salto,m5,m5,dto_suma,dir_suma);
     }
     else if((dir5|dir_mitad)<dir_b){
      salto=MAP_recorrido_con_salto_descendente(
                 map,dir|dir_b,dir_suma,dto_suma,primer_uno);
      _F_MAP(map,3,salto,m5,m5,dto_suma,dir_suma);
     }
     else{
      _F_MAP(map,1,0,m5,m5,dto_suma,dir_suma);
     }
    }
    
    //transforma a y b, que se encuentran en x2, en positivo
    // borra x1, s y x3
    _F_MAP(map,0,0,0,0,dto,dir);
    _F_MAP(map,1,0,0,m3|m4|m6,dto,dir);
    //traslada el £ltimo bit de a y b a la £ltima celda
    dto_suma=spc_dato|dir_mitad;
    dir_suma=dir|dir5|dto1;
    _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma);
    if(dto_completo>(dir5|dto1)){
     //traslada la comparaci¢n al £ltimo bit de la palabra
     _primer_uno=MAPU_primer_uno_de_dato(dir_mitad);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma,dir|dto_completo,dto_suma,_primer_uno);
     _F_MAP(map,6,salto, 0, 0,dto_suma,dir|dto_completo);
    }
    //expansi¢n del £ltimo bit
    j|=MAPU_expansion_de_la_ultima_celda(map,dto_suma,dto1,dir);
    m_suma1=m3|m6;
    _F_MAP(map,1,0,m_suma1,m_suma1,dto,dir);

    //copia positivo
    _F_MAP(map,0,0,m5,m5,dto,dir|dir5);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,primer_uno);
    _F_MAP(map,2,salto, 0,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);
    //copia negativo
    _F_MAP(map,0,0, 0,m5,dto,dir|dir5);
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir5,dir,dto,primer_uno);
    _F_MAP(map,2,salto,m3,m3,dto,dir);
    _F_MAP(map,1,0,m4,m4,dto,dir);

    //incrementa si es negativo
    j|=MAPLOUET3_incremento_cdym(
               map,spc_dato|dir_mitad,dto1,dir,m4,m6,MAP_SEL_P_MEDIO);
    //fin de incremento
    m_suma1=m4|m6;
    m_suma2=m3|m4|m6;
    _F_MAP(map,0,0, m3, m_suma2,dto,dir);
    _F_MAP(map,1,0, m_suma1, m_suma1,dto,dir);

    _F_MAP(map,0,0, m3, m3|m6,dto,dir);
    _F_MAP(map,1,0, m6, m_suma1,dto,dir);
   }
   ///////////////////////////////////////////////////////////
   // INICIALIZA LOS VALORES PARA LA MULTIPLICACIàN
   ///////////////////////////////////////////////////////////
   //borra auxiliares
   _F_MAP(map,0,0, 0, 0,dto|mascara_primer_uno,dir);
   _F_MAP(map,1,0, 0, m3|m6,dto,dir);//borra s y x3
   _F_MAP(map,1,0, 0, m5,dto,dir|dir5);//borra x2
   _F_MAP(map,1,0, 0, m7|m8|m9,dto7,dir|dir7);//borra x4, x5 y x6
   //copia a en s
   _F_MAP(map,0,0,m4,m4,spc_dato|dto1,dir);
   _F_MAP(map,1,0,m3,m3,spc_dato|dto1,dir);

   ///////////////////////////////////////////////////////////
   // COMIENZO DE LA MULTIPLICACIàN
   ///////////////////////////////////////////////////////////
   //       a,   b,   s,  x1,  x2,  x3,  x4,  x5,  x6
   //int   m1,  m2,  m3,  m4,  m5,  m6,  m7,  m8,  m9;
   //expande el primer bit de s
   dir_suma=dir|dir7;
   dto_suma=spc_dato|dto7;
   _F_MAP(map,0,0,m3,m3,spc_dato,dir);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir,dir_suma,spc_dato,primer_uno_spc);
   _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
   j|=MAPUE_expansion(map,spc_dato,dto7,dir_suma);
   _F_MAP(map,6,0, 0, 0,dto_suma,dir_suma|1);//traslada una celda a la derecha
   //copia b en s (condicional, a la celda posterior)
   _F_MAP(map,2,0,m4,m4,dto_suma,dir_suma);
   _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);

   dto_desp=dto3|(primer_uno>>1);
   dto_s1=primer_uno|(primer_uno<<1);
   dto_s2=dto7&(~dto_s1);
   dir_aux=dir_suma|dir5;
   dto_aux=spc_dato|dto_s2;
   for(i=0;i<3;i++){//pasa 3 veces
    //desplazamiento a la derecha de un bit de x2 y s
    j|=MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto3,dir,m3,1);
    j|=MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto5,dir|dir5,m5,1);
    //suma de cuatro bits entre x1 y s, el resultado queda en x3 y x4
    j|=MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato|dto_s2,dto_s1,dir_suma,m4,m3, m6,m7,m8);
    //expande el primer bit de s
    _F_MAP(map,0,0,m3,m3,spc_dato,dir);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir,dir_suma,spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
    j|=MAPUE_expansion(map,spc_dato,dto7,dir_suma);
    _F_MAP(map,6,0, 0, 0,dto_suma,dir_suma|1);//traslada una celda a la derecha
    //copia el resultado de la suma en forma condicional
    _F_MAP(map,3,0, 0,m3,dto_suma,dir_suma);
    _F_MAP(map,2,0,m6,m6,dto_suma,dir_suma);
    _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
    //copia el acarreo en forma condicional
    _F_MAP(map,2,0,m7,m7,dto_aux,dir_suma|dto_s1);
    if(dto_s2) _primer_uno=MAPU_primer_uno_de_dato(dto_s2);
    else       _primer_uno=primer_uno_spc;
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma|dto_s1,dir_aux|dto_s1,dto_aux,_primer_uno);
    _F_MAP(map,7,salto,m5,m5,dto_aux,dir_aux|dto_s1);
   }
   //suma completa
   _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
   _F_MAP(map,1,0, 0,m6,dto_suma,dir_suma);
   _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma|dir5);
   _F_MAP(map,0,0,m5,m5,spc_dato,dir|dto7|dir5);
   salto=MAP_recorrido_con_salto_ascendente(
              map,dir_suma|dir5,dir_suma,dto_suma,primer_uno);
   _F_MAP(map,7,salto,m6,m6,dto_suma,dir_suma);
   j|=MAPOLUE_suma_con_dos_auxiliares_cdym(
            map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);
   _F_MAP(map,0,0, 0, 0,dto_suma|dto_completo,dir_suma);
   _F_MAP(map,1,0, 0,m5,dto_suma,dir_suma|dir5);
   _F_MAP(map,1,0, 0,m3,dto_suma,dir_suma);
   _F_MAP(map,0,0,m7,m7,dto_suma,dir_suma);
   _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);

   cont=4;
   while(cont<tam){
    for(i=0;i<4;i++){//pasa 4 veces
     //desplazamiento a la derecha de un bit de x2 y s
     j|=MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto3,dir,m3,1);
     j|=MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto5,dir|dir5,m5,1);
     //suma de cuatro bits entre x1 y s, el resultado queda en x3 y x4
     j|=MAPOLUE_suma_con_dos_auxiliares_cdym(
              map,spc_dato|dto_s2,dto_s1,dir_suma,m4,m3, m6,m7,m8);
     //expande el primer bit de s
     _F_MAP(map,0,0,m3,m3,spc_dato,dir);
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir,dir_suma,spc_dato,primer_uno_spc);
     _F_MAP(map,6,salto, 0, 0,spc_dato,dir_suma);
     j|=MAPUE_expansion(map,spc_dato,dto7,dir_suma);
     _F_MAP(map,6,0, 0, 0,dto_suma,dir_suma|1);//traslada una celda a la derecha
     //copia el resultado de la suma en forma condicional
     _F_MAP(map,3,0, 0,m3,dto_suma,dir_suma);
     _F_MAP(map,2,0,m6,m6,dto_suma,dir_suma);
     _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
     //copia el acarreo en forma condicional
     _F_MAP(map,2,0,m7,m7,dto_aux,dir_suma|dto_s1);
     if(dto_s2) _primer_uno=MAPU_primer_uno_de_dato(dto_s2);
     else       _primer_uno=primer_uno_spc;
     salto=MAP_recorrido_con_salto_ascendente(
                map,dir_suma|dto_s1,dir_aux|dto_s1,dto_aux,_primer_uno);
     _F_MAP(map,7,salto,m5,m5,dto_aux,dir_aux|dto_s1);
     cont++;
    }
    //suma completa
    _F_MAP(map,0,0, 0, 0,dto_suma,dir_suma);
    _F_MAP(map,1,0, 0,m6,dto_suma,dir_suma);
    _F_MAP(map,0,0,m5,m5,dto_suma,dir_suma|dir5);
    _F_MAP(map,0,0,m5,m5,spc_dato,dir|dto7|dir5);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir_suma|dir5,dir_suma,dto_suma,primer_uno);
    _F_MAP(map,7,salto,m6,m6,dto_suma,dir_suma);
    j|=MAPOLUE_suma_con_dos_auxiliares_cdym(
             map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);
    _F_MAP(map,0,0, 0, 0,dto_suma|dto_completo,dir_suma);
    _F_MAP(map,1,0, 0,m5,dto_suma,dir_suma|dir5);
    _F_MAP(map,1,0, 0,m3,dto_suma,dir_suma);
    _F_MAP(map,0,0,m7,m7,dto_suma,dir_suma);
    _F_MAP(map,1,0,m3,m3,dto_suma,dir_suma);
   }
   //desplazamiento de dos bits a la derecha, que desplaza un bit de x2 y s
   j|=MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto_desp,dir,m3,2);
//printf("Corta multiplicacion:\n"); return 2;
   ///////////////////////////////////////////////////////////
   // CONVERSIàN FINAL
   ///////////////////////////////////////////////////////////
   //borra x1 y x3
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0, 0,m4|m6,dto,dir);
   //si el resultado es negativo escribir uno en x1
   dir_ultimo_bit1=dir_a|dto1;
   dir_ultimo_bit2=dir_b|dto1;
   if(dir_ultimo_bit1<dir_ultimo_bit2){
printf("[pasa 01]");
    _F_MAP(map,0,0,m_a,m_a,spc_dato,dir|dir_ultimo_bit1);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
printf("[pasa 02]");
    _F_MAP(map,0,0, 0,m_b,spc_dato,dir|dir_ultimo_bit2);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto,m_a,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
printf("[pasa 03]");
    _F_MAP(map,0,0,m_a,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
printf("[pasa 04]");
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
printf("[pasa 05]");
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
printf("[pasa 06]");
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }

   if(dir_ultimo_bit1<dir_ultimo_bit2){
printf("[pasa 07]");
    _F_MAP(map,0,0, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit1,dir|dir_ultimo_bit2,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    dir_aux=dir_ultimo_bit2;
   }
   else if(dir_ultimo_bit1>dir_ultimo_bit2){
printf("[pasa 08]");
    _F_MAP(map,0,0,m_b,m_b,spc_dato,dir|dir_ultimo_bit2);
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_ultimo_bit2,dir|dir_ultimo_bit1,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0,m_a,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   else {//igual
printf("[pasa 09]");
    _F_MAP(map,0,0,m_b,m_a|m_b,spc_dato,dir|dir_ultimo_bit1);
    dir_aux=dir_ultimo_bit1;
   }
   
   if(dir_aux<(dir4|dto4)){
printf("[pasa 10]");
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,7,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else if(dir_aux>(dir4|dto4)){
printf("[pasa 11]");
    salto=MAP_recorrido_con_salto_descendente(
               map,dir|dir_aux,dir|dir4|dto4,
               spc_dato,primer_uno_spc);
    _F_MAP(map,3,salto,m4,m4,spc_dato,dir|dir4|dto4);
   }
   else{
printf("[pasa 12]");
    _F_MAP(map,1,0,m4,m4,spc_dato,dir|dir4|dto4);
   }
   
   _F_MAP(map,0,0,m4,m4,spc_dato,dir|dir4|dto4);
   //traslada a la £ltima celda
   if((dir4|dto4)<(dir4|dir_mitad|dto_completo)){
printf("[pasa 13]");
    salto=MAP_recorrido_con_salto_ascendente(
               map,dir|dir4|dto4,dir|dir_mitad|dto_completo,
               spc_dato,primer_uno_spc);
    _F_MAP(map,6,salto, 0, 0,spc_dato,dir|dir_mitad|dto_completo);
   }
   j|=MAPU_expansion_de_la_ultima_celda(map,spc_dato,dto4,dir);
   _F_MAP(map,1,0,m4,m4,dto,dir);
   //si x1 es uno, invierte s
   _F_MAP(map,0,0,m4,m3|m4,dto,dir);
   _F_MAP(map,1,0,m3|m6,m3|m6,dto,dir);
   _F_MAP(map,0,0,m4,m6|m4,dto,dir);
   _F_MAP(map,1,0, 0,m3,dto,dir);
   //incrementa uno
   _F_MAP(map,0,0, 0, 0,dto,dir);
   _F_MAP(map,1,0,m6,m6,dto,dir);
   j|=MAPLOUET3_incremento_cdym(map,spc_dato,dto4,dir,m3,m6,MAP_SEL_P_MEDIO);
   _F_MAP(map,0,0, 0,m4,dto,dir);
   _F_MAP(map,1,0,m6,m6,dto,dir);
   j|=MAPLOUET3_incremento_cdym(map,spc_dato,dto4,dir,m3,m6,MAP_SEL_P_FIN);
printf("Termina busca errores:%d,\n",j);

   return 0;
}


