#include "Client/Game.h"
#include <algorithm>
#include <iostream>

int main() {
  Game game;

  // Configurar número de nodos (puedes cambiar este valor)
  int numNodos = 8;
  game.setNumNodes(numNodos);

  // Inicializar grilla con nodos aleatorios y grafo completo
  game.InitializeGrid();

  // Ejemplo de uso de la función de distancia
  std::cout << "\n=== EJEMPLO DE USO DE DISTANCIAS ===" << std::endl;

  // Probar distancia entre algunos nodos específicos
  if (numNodos >= 3) {
    float dist01 = game.GetDistanceBetweenNodes(0, 1);
    float dist02 = game.GetDistanceBetweenNodes(0, 2);
    float dist12 = game.GetDistanceBetweenNodes(1, 2);

    std::cout << "Distancia 0->1: " << dist01 << std::endl;
    std::cout << "Distancia 0->2: " << dist02 << std::endl;
    std::cout << "Distancia 1->2: " << dist12 << std::endl;

    // Mostrar cuál es la menor distancia desde el nodo 0
    float minDist = std::min({dist01, dist02});
    uint32_t closestNode = (dist01 < dist02) ? 1 : 2;
    std::cout << "El nodo más cercano al nodo 0 es: " << closestNode
              << " con distancia: " << minDist << std::endl;
  }

  std::cout << "\n=== CONTROLES ===" << std::endl;
  std::cout << "- Enter: Ejecutar algoritmo de coloreo" << std::endl;
  std::cout << "- Flechas izq/der: Cambiar algoritmo" << std::endl;
  std::cout << "- Espacio: Mostrar distancia aleatoria" << std::endl;
  std::cout << "- T: Alternar visualización de IDs" << std::endl;
  std::cout << "- ESC: Salir" << std::endl;

  // Ejecutar el juego
  game.Run(0);

  return 0;
}