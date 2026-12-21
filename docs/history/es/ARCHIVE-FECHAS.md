# Las fechas de archive/

**Capa de evidencia.** 22 de octubre de 2026
**Datos:** `docs/history/archive-fechas.tsv` · **Herramienta:** `tools/dates/manifiesto.py`

---

## 0. Por qué hace falta

**Git no guarda las fechas de los archivos.** Guarda contenido. Al clonar el repositorio, todo `archive/`
aparece con la fecha del checkout, y las fechas de los commits son de 2026. Hasta este documento, el
repositorio tenía las fechas solo como un resumen por carpeta (`archive/PROCEDENCIA.md` §1) y los hashes
sin fechas (`archive-sha256.txt`).

Las fechas de cada archivo están en los tres ZIP en que se comprimieron, en agosto de 2026, las carpetas
recuperadas del disco externo. `archive-fechas.tsv` las pasa a texto, archivo por archivo, atadas al
contenido.

## 1. Qué se verificó

- **Los tres ZIP contienen exactamente `archive/`:** 734 archivos (77 de `MAP/`, 608 de `PFSV/`, 49 de
  `sis_con_obj/`), los 734 con contenido idéntico byte a byte al del repositorio (SHA-256). No falta ninguno
  y no sobra ninguno. El 735.º archivo de `archive/` es `PROCEDENCIA.md`, escrito en 2026.
- **El SHA-256 de cada ZIP** queda en la cabecera del TSV. Con eso, cualquiera que tenga los ZIP originales
  puede comprobar que el manifiesto sale de ellos.
- **Cada entrada trae el campo NTFS** (fechas en UTC, resolución de 100 ns), además de la fecha DOS en hora
  local. El manifiesto usa la de NTFS.

## 2. Las fechas

**Última modificación** (columna `modificado_utc`):

| carpeta | archivos | por año | primera | última |
|---|---:|---|---|---|
| `MAP/` | 77 | 2004: 10 · 2007: 4 · 2008: 60 · 2009: 3 | 28-feb-2004 | 3-abr-2009 |
| `PFSV/` | 608 | 1997: 1 · **2003: 2** · 2004: 567 · 2005: 36 · 2008: 2 | 1-ago-1997 (ver §3) | 28-ago-2008 |
| `sis_con_obj/` | 49 | 2007: 1 · 2008: 25 · 2009: 23 | 31-ene-2007 | 3-abr-2009 |

**Creación** (columna `creado_utc`): **12 de agosto de 2026 en los 734**. Windows renueva la fecha de
creación al copiar, así que esa columna fecha la copia del disco externo, no la escritura. Se registra
porque es parte de lo que dicen los ZIP, no como evidencia de época.

**Fechas internas de los documentos** (columnas `doc_creado` y `doc_guardado`): 39 de los 41 documentos de
Office guardan, dentro del propio archivo, la fecha de creación y la del último guardado. Esas fechas
viajan con el contenido, así que se conservan en cualquier copia, incluido git. 37 son de 2004, uno de 2008 y
uno de 2009.

**Los dos relojes concuerdan.** En los 39 documentos, el último guardado interno y la última modificación
del sistema de archivos coinciden con una diferencia de 0 a 6 horas, compatible con el huso horario y la
hora configurada en el equipo. Son dos registros independientes, uno escrito por Office y otro por el
sistema de archivos.

**Y concuerdan con las cabeceras del código.** 41 archivos de código o texto llevan en la cabecera una línea
`Fecha: dd-mm-aaaa`, escrita a mano por el autor (por ejemplo `main_calcula_el_pi.cpp`, "Fecha:
22-09-2008"). En los 41, la fecha de la cabecera es **anterior o igual** a la última modificación del
archivo, nunca posterior; la mediana de la diferencia es de 211 días, lo esperable en código que se sigue
editando después de crearlo. Es un tercer registro, independiente de los otros dos.

## 3. Lo que `PROCEDENCIA.md` no registra

`archive/PROCEDENCIA.md` §1 da para `PFSV/` "567 archivos de 2004, 36 de 2005, 2 de 2008": 605 de 608. Los
otros tres son:

- `PFSV/Libreria_en_C/DISEÑO/Tipos de datos.doc`, del 1-ago-1997. Ya está declarado en `PROCEDENCIA.md` §3
  como un documento vacío cuya fecha **no debe usarse como evidencia de nada**.
- **Dos archivos de 2003**, que no figuran en la tabla:

  | archivo | modificado (UTC) |
  |---|---|
  | `PFSV/Ejemplos/Sistema 1/Entero/EXADECIMAL.txt` | 15-oct-2003 08:39 |
  | `PFSV/Ejemplos/Sistema 1/Entero/CÓDIGO DE OPERACIÓN.txt` | 4-nov-2003 01:04 |

  Son los archivos más antiguos con contenido, y están en la misma carpeta que los ejemplos de suma de 3 y
  4 bits de marzo de 2004.

`PROCEDENCIA.md` está dentro de `archive/` y no se modifica. Esta sección lo complementa.

## 4. Qué prueba esto y qué no

- **Prueba** que el contenido de `archive/` es el de los ZIP, y que los ZIP dicen estas fechas.
- **No prueba por sí solo la fecha de escritura.** La fecha de un archivo se puede cambiar con
  herramientas comunes. Lo que la vuelve creíble es la concordancia de tres registros independientes:
  el sistema de archivos, las fechas internas de los documentos (§2) y las cabeceras fechadas del código
  (§2).
- **La fecha del proyecto que corresponde citar** sigue siendo la de la solicitud de patente, **2002**,
  publicada como **AR037398A1** el 10 de noviembre de 2004 (`NOTICE.md`).
- **Conservar los ZIP y el disco externo sin tocar.** Son el soporte de estas fechas, y el SHA-256 de
  arriba permite comprobar que son los mismos.

## 5. Cómo reproducirlo

```bash
python3 -I tools/dates/manifiesto.py MAP.zip PFSV.zip sis_con_obj.zip > docs/history/archive-fechas.tsv
# stderr: 734 entradas en 3 ZIP; 734 de 734 archivos de archive/ con el mismo contenido; faltan 0 ...
```

Las fechas internas de los documentos se leen con `olefile` (`pip install olefile`). Sin él, esas dos
columnas quedan vacías y el resto sale igual.
