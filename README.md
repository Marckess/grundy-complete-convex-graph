# Índice de Grundy de la gráfica completa convexa

Repositorio de código y resultados experimentales de la tesis de maestría **Índice de Grundy de la gráfica completa convexa**, de Abraham Omar Macías Márquez, bajo la dirección de la Dra. María Dolores Lara Cuevas, en el Departamento de Computación del Cinvestav, Unidad Zacatenco.

## Descripción

Estudiamos los índices de Grundy y pseudo-Grundy de la gráfica completa convexa $\mathsf{K}_n^c$ equipada con el criterio de adyacencia disjunto. Dos aristas son adyacentes si no se cruzan ni comparten un vértice. Una coloración Grundy es una coloración propia en la que cada arista de color $j$ tiene una arista vecina de cada color $i<j$. Si se elimina la condición de que sea propia, se obtiene una coloración pseudo-Grundy. Los índices correspondientes son las máximas cantidades de colores que se pueden utilizar en dichas coloraciones.

Este repositorio contiene los programas para calcular ambos índices y reconstruir coloraciones óptimas, así como un visualizador para generar sus imágenes. Complementa los resultados experimentales de los capítulos 4 y 5 de la tesis.

## Programas

| Código | Descripción | Sección de la tesis |
|---|---|---|
| [`grundy_bonnet.cpp`](src/grundy_bonnet.cpp) | Programación dinámica y enumeración de conjuntos independientes maximales mediante clanes en la gráfica complemento | 4.3.2–4.3.3 |
| [`grundy_exhaustive.cpp`](src/grundy_exhaustive.cpp) | Enumeración exhaustiva de los órdenes de las aristas y aplicación del algoritmo glotón first-fit | 4.1.1 |
| [`pseudo_grundy.cpp`](src/pseudo_grundy.cpp) | Programación dinámica y enumeración de conjuntos dominantes minimales | 5.3.1–5.3.2 |
| [`visualiza_coloraciones.py`](scripts/visualiza_coloraciones.py) | Visualización de las coloraciones de cualquiera de los tres programas | 4.3.3 y 5.3.3 |

## Inicio rápido

Se requiere un compilador compatible con C++17 (GCC o Clang) y Python 3.10 o posterior con NumPy y Matplotlib. Desde la raíz del repositorio, en Linux, macOS o una terminal Bash de Windows con GCC:

```bash
python -m pip install -r requirements.txt
g++ -std=c++17 -O2 src/grundy_bonnet.cpp -o grundy_bonnet
./grundy_bonnet 5 > coloracion.txt
python scripts/visualiza_coloraciones.py
```

El programa escribe una coloración óptima en `coloracion.txt`; el visualizador guarda la imagen en `salida_coloraciones/coloracion_001.png`. Para Windows PowerShell y para los demás algoritmos, consulta el manual.

## Documentación

- [Manual de instalación](docs/installation.md)
- [Manual de ejecución y formato de salida](docs/usage.md)
- [Descripción de los algoritmos y referencias](docs/algorithms.md)
- [Resultados experimentales y galería de imágenes](docs/results.md)
- [Pruebas de verificación](docs/verification.md)

## Ejemplos de coloraciones

| Grundy ($n=7$, 7 colores) | Pseudo-Grundy ($n=7$, 8 colores) |
|---|---|
| [![Grundy](results/grundy_bonnet/n_7/coloracion_001.png)](results/grundy_bonnet/n_7/coloracion_001.png) | [![Pseudo-Grundy](results/pseudo_grundy/n_7/coloracion_001.png)](results/pseudo_grundy/n_7/coloracion_001.png) |

Los valores exactos reportados en la tesis abarcan $n\leq 11$ para Grundy y $2\leq n\leq 8$ para pseudo-Grundy. Las imágenes disponibles se conservan tal como se obtuvieron originalmente. Por ahora solo se incluye el archivo de salida original correspondiente a pseudo-Grundy para $n=5$; los demás se incorporarán posteriormente.

## Cita

Consulta [`CITATION.cff`](CITATION.cff) para citar el repositorio. La tesis tiene fecha de portada de enero de 2027; no se incluye el manuscrito en este repositorio.
