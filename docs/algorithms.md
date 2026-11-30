# Algoritmos y referencias

[Volver al inicio](../README.md)

Los programas trabajan con la gráfica abstracta auxiliar cuyos vértices corresponden a las $m=\binom n2$ aristas de la gráfica completa convexa. Dos vértices de la gráfica auxiliar son adyacentes si las aristas geométricas correspondientes son disjuntas. En posición convexa basta conocer el orden cíclico de las etiquetas para determinar esta relación, sin cálculos de coordenadas.

## Grundy: algoritmo de Bonnet

La sección 4.3.2 de la tesis presenta la recurrencia sobre subconjuntos de vértices de la gráfica auxiliar: se elige un conjunto independiente maximal, se elimina y se resuelve el subproblema restante. Para enumerarlos se utiliza la equivalencia entre conjuntos independientes maximales y clanes maximales de la gráfica complemento, con búsqueda recursiva y selección de pivote. La sección 4.3.3 presenta el cálculo, la enumeración de clanes y la reconstrucción (algoritmos 2–4).

La implementación utiliza memoización con `unordered_map` y reconstruye una coloración óptima. De acuerdo con el análisis presentado en la sección 4.3.2 de la tesis, la cota temporal del algoritmo teórico es $O(2.4423^m)$ y la cota espacial es $O(2^m)$. La implementación concreta no necesariamente visita todos los estados.

## Grundy: algoritmo glotón exhaustivo

Basado en first-fit (sección 4.1.1, algoritmo 1). Para cada permutación de las $m$ aristas, asigna a cada arista el menor color no utilizado por sus vecinas ya procesadas. Conserva las coloraciones distintas con el mayor número de colores. Esta es una implementación auxiliar para instancias pequeñas y no es el programa principal utilizado en la sección 4.3.3. Examina $m!$ órdenes, con costo adicional por ejecución, ordenamiento y almacenamiento.

## Pseudo-Grundy: algoritmo de Bonnet

La sección 5.3.1 presenta una recurrencia análoga en la que se enumeran conjuntos dominantes minimales en lugar de conjuntos independientes maximales. Para enumerar dichos conjuntos, la implementación usa reglas de ramificación basadas en conjuntos de cobertura, relacionadas con el trabajo de Fomin et al. La sección 5.3.2 describe el cálculo y la reconstrucción (algoritmos 5–6).

La tesis presenta una cota temporal $O(2.7159^m)$ para el algoritmo teórico, a partir de la enumeración de conjuntos dominantes minimales en $O(1.7159^m)$, y una cota espacial $O(2^m)$. Estas cotas no constituyen mediciones de rendimiento de los ejecutables.

## Referencias

Numeración según la versión de la tesis de fecha de portada enero de 2027.

- [22] É. Bonnet, F. Foucaud, E. J. Kim y F. Sikora. “Complexity of Grundy coloring and its variants”. *Discrete Applied Mathematics*, 243, 99–114, 2018. [Artículo](https://www.sciencedirect.com/science/article/pii/S0166218X17306029).
- [23] J. W. Moon y L. Moser. “On cliques in graphs”. *Israel Journal of Mathematics*, 3(1), 23–28, 1965.
- [24] E. Tomita, A. Tanaka y H. Takahashi. “The worst-case time complexity for generating all maximal cliques and computational experiments”. *Theoretical Computer Science*, 363(1), 28–42, 2006.
- [26] F. V. Fomin, F. Grandoni, A. V. Pyatkin y A. A. Stepanov. “Combinatorial bounds via measure and conquer: Bounding minimal dominating sets and applications”. *ACM Transactions on Algorithms*, 5(1), 2008.
- [27] F. V. Fomin, F. Grandoni y D. Kratsch. “A measure & conquer approach for the analysis of exact algorithms”. *Journal of the ACM*, 56(5), 2009.
