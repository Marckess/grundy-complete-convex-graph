# Verificación de resultados

[Volver al inicio](../README.md)

El verificador `tests/verify_colorings.py` lee el mismo formato que el visualizador. Comprueba que cada arista tenga un color válido, que todos los colores declarados se utilicen y que cada arista tenga una vecina disjunta de cada color inferior. En modo `grundy` también comprueba que la coloración sea propia. La opción `--expected` permite comparar el número de colores con un valor de referencia; estas comprobaciones por sí solas no demuestran optimalidad.

```bash
python tests/verify_colorings.py coloracion.txt --mode grundy --expected 4
python tests/verify_colorings.py results/pseudo_grundy/n_5/coloracion.txt --mode pseudo --expected 4
```

## Pruebas de los algoritmos

Entorno: Linux, GCC 14.2.0 con `-std=c++17 -O2 -Wall -Wextra`, Python 3.13.5, NumPy 2.3.5 y Matplotlib 3.10.8.

| Programa | Instancias comprobadas | Resultado |
|---|---|---|
| Grundy (Bonnet) | n=1–8 | Compila; formato y propiedades válidos; índices coinciden con el cuadro 4.1 |
| Grundy (exhaustivo) | n=1–5 | Compila; todas las coloraciones válidas; índices coinciden con el cuadro 4.1; 20 coloraciones para n=5 |
| Pseudo-Grundy | n=1–7 | Compila; formato y propiedades válidos; índices coinciden con el cuadro 5.1 para n≥2; n=1 produce 0 colores |

También se validó el archivo original de pseudo-Grundy de n=5 y se generaron imágenes de prueba. Se probó la visualización de una gráfica sin aristas (n=1) y de las 20 coloraciones del algoritmo exhaustivo. Las salidas de prueba son temporales y no se incluyen como resultados históricos.

La ejecución de pseudo-Grundy para n=8 se interrumpió al alcanzar el límite de 25 segundos de la prueba; no se verificó ese caso de extremo a extremo. Los casos de Grundy n=9–11 tampoco se ejecutaron en esas pruebas. Los valores e imágenes correspondientes se presentan como resultados originales de la tesis, no como resultados recién reproducidos.

Tras sustituir los encabezados generales por los encabezados específicos de la biblioteca estándar, los tres programas compilaron sin advertencias con GCC y Clang en Linux (`-std=c++17 -O2 -Wall -Wextra -pedantic`). Se repitió la verificación de las coloraciones con GCC para Grundy (Bonnet), n=1–7; Grundy (exhaustivo), n=1–5; y pseudo-Grundy, n=1–6. Para n=1 y n=4, las salidas de GCC y Clang coincidieron en los tres programas.
