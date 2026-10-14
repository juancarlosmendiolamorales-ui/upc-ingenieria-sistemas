# Ejercicios de memoria dinámica (C++)

Ejercicios del curso **Programación** (UPC). Los dos usan menús, validación de entradas y un
generador de números pseudoaleatorios propio, y liberan toda la memoria al terminar.

| Archivo | Qué hace |
|---|---|
| `bicicletas.cpp` | Arreglos dinámicos paralelos (código, distancia y tiempo): genera datos, muestra la bicicleta más rápida, inserta en cualquier posición (redimensionando los arreglos) y ordena por distancia con burbuja. |
| `zonas_ruido.cpp` | Matriz dinámica `float**` de mediciones de ruido por zona: promedios, zonas sobre el promedio, zonas con más mediciones críticas (> 75 dB) y eliminación de una zona. |

```bash
clang++ -std=c++17 -o bicicletas bicicletas.cpp && ./bicicletas
```
