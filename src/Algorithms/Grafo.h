#pragma once

#include "../Enginee/Node.h"
#include <functional>
#include <iostream>
#include <map>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Grafo {
public:
  struct Result {
    bool found = false;
    std::vector<uint32_t> path;    // Camino desde inicio hasta fin
    std::vector<uint32_t> visited; // Todos los nodos visitados en orden
    std::unordered_map<uint32_t, uint32_t>
        cameFrom; // Para reconstruir el camino
  };

  static Grafo::Result
  TSP(const std::vector<Node> &nodes,
      const std::unordered_map<uint32_t, std::vector<uint32_t>> &adjacencyList);
  static double distance(const Node &a, const Node &b) {
    return glm::distance(a.position, b.position);
  }
};