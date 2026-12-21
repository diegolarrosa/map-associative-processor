# PROCEDENCIA — archive/

Este directorio contiene el material original de MAP y PFSV. **No se modifica.**
`repro/build.sh` copia a un temporal, parchea la copia, compila y la descarta;
`git diff archive/` debe dar siempre vacío.

Este archivo declara con precisión qué se hizo y qué no, porque un archivo
probatorio vale por lo que se puede verificar, no por lo prolijo que se ve.

---

## 1. Origen

| carpeta | contenido | fechas de los archivos |
|---|---|---|
| `MAP/` | Librería y simulador en C/C++. 77 archivos, ~74.000 líneas | feb-2004 a abr-2009 |
| `PFSV/` | Librería en C, 247 programas de microcódigo, 39 documentos de diseño. 608 archivos, ~182.000 líneas | 567 archivos de 2004, 36 de 2005, 2 de 2008 |
| `sis_con_obj/` | Programas de aplicación en C++, especificaciones del prototipo de hardware. 49 archivos | cabeceras fechadas en 2008 |

Los tres árboles se recuperaron en agosto de 2026 de un disco externo, tal como
estaban guardados en sus carpetas de trabajo.

## 2. Qué se modificó respecto de lo encontrado — declaración

**Los ZIP no son archivos de época.** Se comprimieron en 2026 a partir de las
carpetas encontradas en el disco. Lo que preserva las fechas son las marcas de
tiempo de cada archivo, no el contenedor.

**Se eliminaron binarios de compilación.** Antes de comprimir se borraron los
productos de build (`.exe`, `.o` y similares), por tamaño y porque no aportan
nada verificable: son regenerables desde el código. **La limpieza fue parcial**:
quedaron 13 binarios en `PFSV/Libreria_en_C/Ap/` —programas de desarrollo de las
rutinas de suma, resta, proceso e incremento— que no se detectaron en la pasada.
Se dejan como están, para no introducir un segundo borrado sobre el material.

**No se modificó ningún archivo de código, documento ni microcódigo.** No se
renombró, no se reorganizó, no se corrigieron codificaciones ni erratas, y no se
eliminó ningún archivo por criterio de relevancia.

## 3. Anomalías conocidas

**Un sello de 1997.** `PFSV/Libreria_en_C/DISEÑO/Tipos de datos.doc` lleva una
marca de sistema de archivos del 1 de agosto de 1997. **Esa fecha no corresponde
a este proyecto y no debe usarse como evidencia de nada.** El archivo sí
pertenece: es el octavo documento de la carpeta DISEÑO, junto a Constantes,
Estructuras, Funciones, Sistemas, Variables, Distribución de la memoria y Diseño
de la Librería en C. Pero pesa 10.752 bytes —el tamaño de un `.doc` vacío—, no
tiene metadatos internos y no contiene texto: es un documento creado y nunca
escrito. Se conserva sin modificar.

La fecha del proyecto que corresponde citar es la de la solicitud de patente,
**2002**, publicada como **AR037398A1** el 10 de noviembre de 2004. Ver `../NOTICE.md`.

**Piezas declaradas y nunca escritas.** Además del documento vacío de arriba,
las funciones trigonométricas están presentes como cuerpos vacíos en
`MAP/Ap/mapsfap.c` (`int MAP_S_cos_n(...){}`, y lo mismo para `sin`, `tan`,
`acos`, `asin`, `atan`), y las filas Potencia, Logaritmo y Trigonométricas de
`PFSV/Descomposición de Operaciones.doc` están vacías. Potencia y logaritmo, sin
embargo, **sí** están implementados en el código.

**Costuras entre los dos árboles.** Tres símbolos declarados en
`MAP/map2.c` —`_F_MAP`, `__F_MAP` y `_S_MAP`— no están definidos en `MAP/`, sino
solamente en los programas de desarrollo de `PFSV/Libreria_en_C/Ap/`. Y `pow2`
se usa en `MAP/Ap/mapflot.c` sin declaración en ningún lado. No son defectos de
diseño: son las junturas por donde el material quedó repartido entre dos árboles
que en su momento se usaban juntos. Detalle en `../docs/history/PI-VERIFICATION.md` §6.

## 4. Integridad

Para generar el manifiesto de hashes:

```
cd archive
find . -type f -print0 | sort -z | xargs -0 sha256sum > ../docs/history/archive-sha256.txt
```

Para verificar que nada cambió:

```
cd archive && sha256sum -c ../docs/history/archive-sha256.txt --quiet
```

El manifiesto se genera una vez, al publicar, y se versiona junto al resto. A
partir de ahí, cualquier modificación de `archive/` es detectable.

## 5. Idioma

El material de este directorio está en castellano, como se escribió. **No se
traduce**: traducir sería modificar. La documentación nueva, en `../docs/history/`,
está en inglés e incluye un índice que mapea qué contiene cada documento de
`archive/` y dónde vive cada resultado.
