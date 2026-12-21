# src/l1/perfil.sh — CARRIL EVOLUTIVO. Se incluye (source) desde src/l1/build.sh
# y tools/fastsim/build.sh (con L1=1).
#
# Los perfiles de src/l1/, por nombre (docs/history/es/PERFILES.md). Un perfil
# es una configuracion CONGELADA: las cifras que un documento mide con un perfil
# siguen valiendo mientras el perfil exista. Una mejora que cambie los ciclos de
# un perfil va en un perfil nuevo, detras de una definicion que el viejo no
# enciende; tools/reproduce/cifras.py controla que los viejos no cambien.
#
#   PERFIL=prefijos      (por omision) suma y resta por prefijos, las sumas de
#                        ancho completo de mult, div y raiz, la mantisa flotante,
#                        y la division corta si el programa la declara
#   PERFIL=prefijos+csa  prefijos y la multiplicacion con carry-save (mapk_mult.c)
#   PERFIL=prefijos+csa+srt  prefijos+csa y la division SRT con el resto en carry-save
#                        (mapk_div_srt.c; solo los auxiliares del formato de todas las
#                        operaciones; en los demas formatos, la division de prefijos)
#   PERFIL=prefijos+csa+srt+raiz  prefijos+csa+srt y la raiz SRT (mapk_raiz_srt.c)
case "${PERFIL:-prefijos}" in
  prefijos)     PERFIL_DEFS="" ;;
  prefijos+csa) PERFIL_DEFS="-DMAPK_MULT_CSA=1" ;;
  prefijos+csa+srt) PERFIL_DEFS="-DMAPK_MULT_CSA=1 -DMAPK_DIV_SRT=1" ;;
  prefijos+csa+srt+raiz) PERFIL_DEFS="-DMAPK_MULT_CSA=1 -DMAPK_DIV_SRT=1 -DMAPK_RAIZ_SRT=1" ;;
  *) echo "PERFIL desconocido: ${PERFIL} (prefijos | prefijos+csa | prefijos+csa+srt | prefijos+csa+srt+raiz; el de 2004 es sin src/l1/)" >&2; exit 1 ;;
esac
export OPT="${OPT:-} ${PERFIL_DEFS}"
