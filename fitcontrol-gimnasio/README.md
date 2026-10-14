# FitControl · Sistema de control de gimnasio

Trabajo parcial del curso **Lenguaje de Programación** (UPC). Proyecto en equipo de 3 personas;
**fui el coordinador del grupo**.

FitControl reemplaza los cuadernos y planillas de un gimnasio por un programa de consola en C++.

## Qué hace

- **Registro de clientes:** código, edad, tipo de membresía y asistencias.
- **Matriz de horarios** con capacidad máxima por horario.
- **Control de ingresos:** valida al cliente y que el horario tenga cupo.
- **Reportes:** horario más concurrido, clientes activos, promedio de asistencia, reporte diario y
  horarios disponibles.

## Conceptos que usa

Arreglos dinámicos (`new`/`delete`), matriz dinámica con punteros dobles (`int**`), paso por
referencia, funciones con prototipos y validación de entradas.

```bash
clang++ -std=c++17 -o fitcontrol AplicacionGimnasio.cpp && ./fitcontrol
```
