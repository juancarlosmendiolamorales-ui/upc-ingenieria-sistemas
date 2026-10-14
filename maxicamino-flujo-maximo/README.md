# MaxiCamino · Prototipo de red de flujo máximo

Avance (fase 1) del proyecto del curso **Matemática Computacional** (UPC).

## Qué hace

1. Pide los nodos de la red, la fuente y el sumidero, y carga las aristas con su capacidad.
2. Arma la **matriz de capacidades** y la **red residual**.
3. Busca un **camino aumentante con BFS** (base del método de Ford-Fulkerson / Edmonds-Karp),
   lo muestra y calcula su **cuello de botella**.

El ciclo completo (repetir hasta que no haya caminos y sumar el flujo máximo) quedó para la
versión final.

```bash
python3 red_flujo.py
```
