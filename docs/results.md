# Resultados experimentales y galería

[Volver al inicio](../README.md) · [Manual de ejecución](usage.md)

Las tablas reproducen los **valores exactos reportados** en los cuadros 4.1 y 5.1 de la tesis. Los enlaces llevan a las imágenes originales del ZIP; no se han regenerado ni modificado. Las imágenes pueden abrirse directamente en GitHub. Un guion indica que no se dispone del archivo original en esta entrega, no que el valor sea desconocido.

## Índice de Grundy: algoritmo de Bonnet

| n | Índice de Grundy | Imagen | Salida original |
|---:|---:|---|---|
| 1 | 0 | — | — |
| 2 | 1 | [Ver PNG](../results/grundy_bonnet/n_2/coloracion_001.png) | — |
| 3 | 1 | [Ver PNG](../results/grundy_bonnet/n_3/coloracion_001.png) | — |
| 4 | 2 | [Ver PNG](../results/grundy_bonnet/n_4/coloracion_001.png) | — |
| 5 | 4 | [Ver PNG](../results/grundy_bonnet/n_5/coloracion_001.png) | — |
| 6 | 6 | [Ver PNG](../results/grundy_bonnet/n_6/coloracion_001.png) | — |
| 7 | 7 | [Ver PNG](../results/grundy_bonnet/n_7/coloracion_001.png) | — |
| 8 | 9 | [Ver PNG](../results/grundy_bonnet/n_8/coloracion_001.png) | — |
| 9 | 11 | [Ver PNG](../results/grundy_bonnet/n_9/coloracion_001.png) | — |
| 10 | 13 | [Ver PNG](../results/grundy_bonnet/n_10/coloracion_001.png) | — |
| 11 | 15 | [Ver PNG](../results/grundy_bonnet/n_11/coloracion_001.png) | — |

## Índice de Grundy: algoritmo glotón exhaustivo

Para `n=5` se incluyen 20 coloraciones óptimas distintas de cuatro colores. El archivo de salida original no está disponible en esta entrega.

| Coloraciones | Imágenes |
|---|---|
| 1–5 | [001](../results/grundy_exhaustive/n_5/coloracion_001.png) · [002](../results/grundy_exhaustive/n_5/coloracion_002.png) · [003](../results/grundy_exhaustive/n_5/coloracion_003.png) · [004](../results/grundy_exhaustive/n_5/coloracion_004.png) · [005](../results/grundy_exhaustive/n_5/coloracion_005.png) |
| 6–10 | [006](../results/grundy_exhaustive/n_5/coloracion_006.png) · [007](../results/grundy_exhaustive/n_5/coloracion_007.png) · [008](../results/grundy_exhaustive/n_5/coloracion_008.png) · [009](../results/grundy_exhaustive/n_5/coloracion_009.png) · [010](../results/grundy_exhaustive/n_5/coloracion_010.png) |
| 11–15 | [011](../results/grundy_exhaustive/n_5/coloracion_011.png) · [012](../results/grundy_exhaustive/n_5/coloracion_012.png) · [013](../results/grundy_exhaustive/n_5/coloracion_013.png) · [014](../results/grundy_exhaustive/n_5/coloracion_014.png) · [015](../results/grundy_exhaustive/n_5/coloracion_015.png) |
| 16–20 | [016](../results/grundy_exhaustive/n_5/coloracion_016.png) · [017](../results/grundy_exhaustive/n_5/coloracion_017.png) · [018](../results/grundy_exhaustive/n_5/coloracion_018.png) · [019](../results/grundy_exhaustive/n_5/coloracion_019.png) · [020](../results/grundy_exhaustive/n_5/coloracion_020.png) |

## Índice pseudo-Grundy

| n | Índice pseudo-Grundy | Imagen | Salida original |
|---:|---:|---|---|
| 2 | 1 | [Ver PNG](../results/pseudo_grundy/n_2/coloracion_001.png) | — |
| 3 | 1 | [Ver PNG](../results/pseudo_grundy/n_3/coloracion_001.png) | — |
| 4 | 2 | [Ver PNG](../results/pseudo_grundy/n_4/coloracion_001.png) | — |
| 5 | 4 | [Ver PNG](../results/pseudo_grundy/n_5/coloracion_001.png) | [coloracion.txt](../results/pseudo_grundy/n_5/coloracion.txt) |
| 6 | 6 | [Ver PNG](../results/pseudo_grundy/n_6/coloracion_001.png) | — |
| 7 | 8 | [Ver PNG](../results/pseudo_grundy/n_7/coloracion_001.png) | — |
| 8 | 11 | [Ver PNG](../results/pseudo_grundy/n_8/coloracion_001.png) | — |

## Incorporar resultados nuevos

Añade el archivo `coloracion.txt` dentro de la carpeta del algoritmo y de la instancia (`n_N`) correspondiente. Conserva las imágenes originales y añade los enlaces aquí cuando los archivos estén disponibles. Si la ejecución actual produce otra coloración óptima distinta de una imagen existente, guárdala por separado y no la presentes como la salida original de esa imagen.
