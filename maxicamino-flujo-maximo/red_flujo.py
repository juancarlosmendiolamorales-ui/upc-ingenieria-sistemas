from collections import deque


def prototipo_red_flujo():
  print("==================================================")
  print("   PROTOTIPO DE REDES DE FLUJO (AVANCE FASE 1)   ")
  print("==================================================")

  # 1. Ingreso interactivo de datos básicos de la red
  try:
    num_nodos = int(input("Ingrese el número total de nodos en la red: "))
    source = int(input("Ingrese el nodo fuente (s): "))
    sink = int(input("Ingrese el nodo sumidero (t): "))
  except ValueError:
    print("Error: Por favor, ingrese valores numéricos válidos.")
    return

  # Inicializar la matriz de capacidades con ceros
  capacity = [[0] * num_nodos for _ in range(num_nodos)]

  print("\n--- INGRESO DE ARISTAS ---")
  print("Ingrese las conexiones en formato: [origen] [destino] [capacidad]")
  print("Escriba '-1 -1 -1' para finalizar la carga de aristas.\n")

  while True:
    entrada = input("Arista (u v cap): ")
    if entrada.strip() == "-1 -1 -1":
      break

    partes = entrada.split()
    if len(partes) != 3:
      print("Formato incorrecto. Use: u v capacidad")
      continue

    u, v, cap = map(int, partes)
    if 0 <= u < num_nodos and 0 <= v < num_nodos:
      capacity[u][v] = cap
      print(f"  [OK] Arista registrada: {u} -> {v} (Capacidad: {cap})")
    else:
      print("  [Error] Los nodos especificados están fuera de rango.")

  # 2. Preparación de estructuras para el algoritmo
  # Copia para simular el grafo residual (funcionalidad principal en desarrollo)
  residual = [row[:] for row in capacity]
  parent = [-1] * num_nodos

  print("\n--- EJECUCIÓN PARCIAL (PRUEBA DE CAMINO AUMENTANTE) ---")
  print("Evaluando el primer paso del método (Búsqueda BFS inicial)...")

  # Función BFS parcial para buscar un único camino
  def bfs_parcial(s, t, parent_arr):
    visited = [False] * num_nodos
    queue = deque([s])
    visited[s] = True

    while queue:
      u = queue.popleft()
      for v, cap in enumerate(residual[u]):
        if not visited[v] and cap > 0:
          queue.append(v)
          visited[v] = True
          parent_arr[v] = u
          if v == t:
            return True
    return False

  # Ejecución de prueba del primer paso
  if bfs_parcial(source, sink, parent):
    print("  [Éxito parcial] Se encontró un camino válido desde la fuente.")

    # Reconstrucción visual del camino encontrado
    camino = []
    curr = sink
    while curr != -1:
      camino.append(curr)
      curr = parent[curr]
    camino.reverse()
    print(f"  Camino aumentante detectado: {' -> '.join(map(str, camino))}")

    # Cálculo del cuello de botella para este primer camino
    path_flow = float("inf")
    s_node = sink
    while s_node != source:
      p = parent[s_node]
      path_flow = min(path_flow, residual[p][s_node])
      s_node = p

    print(
        f"  Capacidad de cuello de botella en este tramo: {path_flow} unidades."
    )
  else:
    print(
        "  [Aviso] No se encontró ningún camino conectando la fuente con el"
        " sumidero."
    )

  print("\n[ESTADO DEL MÓDULO]:")
  print("- Carga de datos de la red: 100% implementado.")
  print("- Estructuras residuales y BFS inicial: 100% implementado.")
  print(
      "- Ciclo iterativo completo y actualización de flujos: Pendiente para"
      " versión final."
  )
  print("==================================================")


if __name__ == "__main__":
  prototipo_red_flujo()
