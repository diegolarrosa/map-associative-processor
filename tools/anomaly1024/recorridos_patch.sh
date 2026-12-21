#!/usr/bin/env bash
# tools/anomaly1024/recorridos_patch.sh — CARRIL EVOLUTIVO
#
# PATCH para build_conf.sh: envuelve los dos recorridos con salto de
# archive/MAP/Ap/mapext.c (sobre la COPIA temporal) y escribe en stderr una
# linea por recorrido:
#     REC <a|d> <distancia en celdas> <instrucciones emitidas>
# y una por desplazamiento de varias celdas (mapfap.c, recorridos incluidos):
#     DESP <i|d> <celdas> <instrucciones emitidas>
# Sirve para contar la DEMANDA de la operacion (que distancias pide) por
# separado de la ESCALERA (cuantas instrucciones cuesta cada una). Solo
# mientras REC_activo != 0 (tools/anomaly1024/demanda.cpp lo enciende alrededor
# de c = a + b).
#   PATCH=tools/anomaly1024/recorridos_patch.sh bash tools/anomaly1024/build_conf.sh prog.cpp out
set -euo pipefail
f=map/ap/mapext.c
sed -i 's/^int MAP_recorrido_con_salto_ascendente(/int MAP_recorrido_con_salto_ascendente_0(/;
        s/^int MAP_recorrido_con_salto_descendente(/int MAP_recorrido_con_salto_descendente_0(/' "$f"
grep -q MAP_recorrido_con_salto_ascendente_0 "$f"
grep -q MAP_recorrido_con_salto_descendente_0 "$f"
# el archivo termina con dos #endif: el envoltorio va antes
python3 - "$f" <<'PY'
import sys
p=sys.argv[1]; s=open(p).read()
w='''
int REC_activo=0;   /* el programa lo pone en 1 alrededor de la operacion medida */
int REC_en_desp=0;  /* dentro de un desplazamiento: sus recorridos van en la linea DESP */
int MAP_recorrido_con_salto_ascendente(MAP *map,int desde,int hasta,int dto,int primer_uno)
{
   int t0=map_g.clock_1, hm=(desde>hasta)?hasta+primer_uno:hasta, r;
   r=MAP_recorrido_con_salto_ascendente_0(map,desde,hasta,dto,primer_uno);
   if(REC_activo && !REC_en_desp) fprintf(stderr,"REC a %d %d\\n",hm-desde,map_g.clock_1-t0);
   return r;
}
int MAP_recorrido_con_salto_descendente(MAP *map,int desde,int hasta,int dto,int primer_uno)
{
   int t0=map_g.clock_1, j=(desde<hasta)?desde+primer_uno:desde, r;
   r=MAP_recorrido_con_salto_descendente_0(map,desde,hasta,dto,primer_uno);
   if(REC_activo && !REC_en_desp) fprintf(stderr,"REC d %d %d\\n",j-hasta,map_g.clock_1-t0);
   return r;
}
'''
i=s.rstrip().rfind('#endif'); i=s.rfind('#endif',0,i)
s=s[:i]+w+'\n'+s[i:]
open(p,'w').write(s)
PY
# los desplazamientos de varias celdas (mapfap.c): una linea por llamada
#     DESP <i|d> <celdas> <instrucciones emitidas, recorridos incluidos>
f=map/ap/mapfap.c
for lado in izquierda derecha; do
  sed -i "s/^int MAPLUSE_desplazamiento_a_la_${lado}_copia_cdym(/int MAPLUSE_desplazamiento_a_la_${lado}_copia_cdym_0(/" "$f"
  grep -q "MAPLUSE_desplazamiento_a_la_${lado}_copia_cdym_0" "$f"
  l=${lado:0:1}
  cat >> "$f" <<EOC

int MAPLUSE_desplazamiento_a_la_${lado}_copia_cdym(MAP *map,unsigned int spc_dato,unsigned int dto1,
        unsigned int dir,unsigned int m1,int n_bits)
{
   int t0=map_g.clock_1, r;
   REC_en_desp++;
   r=MAPLUSE_desplazamiento_a_la_${lado}_copia_cdym_0(map,spc_dato,dto1,dir,m1,n_bits);
   REC_en_desp--;
   if(REC_activo && !REC_en_desp) fprintf(stderr,"DESP $l %d %d\\n",n_bits,map_g.clock_1-t0);
   return r;
}
EOC
done
