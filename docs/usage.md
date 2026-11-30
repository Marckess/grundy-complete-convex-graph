# Manual de ejecución

[Volver al inicio](../README.md) · [Instalación](installation.md) · [Galería](results.md)

Los tres programas reciben un único argumento de línea de comandos, `n`, que representa el número de vértices de la gráfica completa convexa. La salida estándar contiene exclusivamente datos numéricos; los errores de uso se escriben en la salida de error. Ejecuta los comandos desde la raíz del repositorio.

## 1. Compilación

Linux/macOS (Bash):

```bash
g++ -std=c++17 -O2 src/grundy_bonnet.cpp -o grundy_bonnet
g++ -std=c++17 -O2 src/grundy_exhaustive.cpp -o grundy_exhaustive
g++ -std=c++17 -O2 src/pseudo_grundy.cpp -o pseudo_grundy
```

Windows (PowerShell, con GCC disponible en PATH):

```powershell
g++ -std=c++17 -O2 src/grundy_bonnet.cpp -o grundy_bonnet.exe
g++ -std=c++17 -O2 src/grundy_exhaustive.cpp -o grundy_exhaustive.exe
g++ -std=c++17 -O2 src/pseudo_grundy.cpp -o pseudo_grundy.exe
```

## 2. Ejecución y generación de imágenes

### Grundy: algoritmo de Bonnet

```bash
./grundy_bonnet 5 > coloracion.txt
python scripts/visualiza_coloraciones.py --output salida_coloraciones/grundy_n5
```

### Grundy: algoritmo glotón exhaustivo

```bash
./grundy_exhaustive 5 > coloracion.txt
python scripts/visualiza_coloraciones.py --output salida_coloraciones/exhaustivo_n5
```

El programa exhaustivo conserva todas las coloraciones óptimas distintas obtenidas al aplicar first-fit a las permutaciones de las aristas etiquetadas. No identifica coloraciones equivalentes por simetrías geométricas.

### Pseudo-Grundy

```bash
./pseudo_grundy 5 > coloracion.txt
python scripts/visualiza_coloraciones.py --output salida_coloraciones/pseudo_n5
```

Para Windows PowerShell, utiliza `cmd /c` para garantizar que el archivo redirigido sea texto de bytes ASCII, incluso en Windows PowerShell 5.1:

```powershell
cmd /c 'grundy_bonnet.exe 5 > coloracion.txt'
python scripts/visualiza_coloraciones.py --output salida_coloraciones/grundy_n5
cmd /c 'grundy_exhaustive.exe 5 > coloracion.txt'
python scripts/visualiza_coloraciones.py --output salida_coloraciones/exhaustivo_n5
cmd /c 'pseudo_grundy.exe 5 > coloracion.txt'
python scripts/visualiza_coloraciones.py --output salida_coloraciones/pseudo_n5
```

Cada redirección `>` reemplaza el archivo `coloracion.txt`. Visualiza o guarda la salida antes de ejecutar el siguiente programa. El visualizador rechaza directorios de salida no vacíos para evitar borrar o sobrescribir imágenes existentes. Usa un directorio nuevo en cada ejecución.

### Visualizar el resultado original incluido

Puedes hacerlo sin compilar ningún programa C++:

```bash
python scripts/visualiza_coloraciones.py --input results/pseudo_grundy/n_5/coloracion.txt --output salida_coloraciones/pseudo_original_n5
```

Los argumentos `--input` y `--output` son opcionales; sus valores por defecto son `coloracion.txt` y `salida_coloraciones`, respectivamente. Ejecuta `python scripts/visualiza_coloraciones.py --help` para consultar las opciones.

## 3. Formato unificado de salida

```text
n
k
t
u v c
...
```

Las primeras tres líneas contienen, respectivamente, la cantidad de vértices `n`, la cantidad de colores `k` y la cantidad de coloraciones `t`. A continuación se escriben `t` bloques de exactamente $\binom n2$ líneas, sin encabezados adicionales. Cada línea `u v c` representa la arista entre los vértices `u` y `v`, con el color `c`. Los vértices se etiquetan de `0` a `n-1`, y los colores de `0` a `k-1`; el orden de las aristas dentro de cada bloque es irrelevante. Cada arista debe aparecer exactamente una vez y cada color debe utilizarse. Para `n=1`, `k=0` y `t=1`, sin ternas.

Ejemplo para `n=2`:

```text
2
1
1
0 1 0
```

El visualizador genera `coloracion_001.png`, `coloracion_002.png`, etc., según el número de coloraciones. Valida el formato, pero no demuestra que la coloración sea óptima ni que satisfaga la condición Grundy. Para comprobar estas propiedades locales usa las [pruebas](verification.md).

## 4. Límites de ejecución

| Programa | Límite de entrada implementado | Valores prácticos |
|---|---|---|
| Grundy (Bonnet) | 1–11 (máscaras de 64 bits) | La tesis reporta hasta 11 |
| Grundy (exhaustivo) | 1–1414 (capacidad del arreglo de colores) | Se recomienda usar hasta 5; el costo factorial es prohibitivo mucho antes del límite |
| Pseudo-Grundy | 1–11 (máscaras de 64 bits) | La tesis reporta hasta 8 |

El límite de representación no es una garantía de que el cálculo termine con los recursos disponibles. En particular, los costos exponenciales se expresan en función de las aristas de la gráfica geométrica, no solo de sus vértices. No hay tiempos de ejecución históricos registrados en el ZIP original.
