#include "Grafo.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <random>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::mt19937
    rng(std::chrono::high_resolution_clock::now().time_since_epoch().count());

// Función rango
int random_fn(int min_val, int max_val) {
  std::uniform_int_distribution<int> dist(min_val, max_val);
  return dist(rng);
}

class Individuo {
public:
  std::vector<int> cromosoma;
  double fitness;
  double selection;
  Individuo(int n) { cromosoma.resize(n); }
  Individuo() : fitness(0.0) {}

  // Constructor con cromosoma específico
  Individuo(const std::vector<int> &cromo) : cromosoma(cromo), fitness(0.0) {}
};

class AlGenetico {
public:
  const std::vector<Node> &nodes;
  std::vector<Individuo> poblacion;
  std::vector<double> promedios_gen;
  std::vector<Individuo> mejores_gen;
  int sizePopulation = 20;
  int nGeneraciones = 100;
  int kTournament = 10;
  double percElitismo = 0.2;

  AlGenetico(const std::vector<Node> &_nodes) : nodes(_nodes) {}

  Node finNode(int nodeId) {
    Node nod;
    for (int i = 0; i < nodes.size(); i++) {
      if (nodes[i].id == nodeId) {
        nod = nodes[i];
        break;
      }
    }
    return nod;
  }

  double sumAllDistance(Individuo ind) {
    double dis = 0.0;
    for (int i = 0; i < ind.cromosoma.size() - 1; i++) {
      Node a = finNode(ind.cromosoma[i]);
      Node b = finNode(ind.cromosoma[i + 1]);
      dis += Grafo::distance(a, b);
    }

    if (!ind.cromosoma.empty()) {
      Node ultimo = finNode(ind.cromosoma.back());
      Node primero = finNode(ind.cromosoma[0]);
      dis += Grafo::distance(ultimo, primero);
    }
    return dis;
  }

  double calcFitness(Individuo ind) {
    double fit = 1 / sumAllDistance(ind);
    return fit;
  }

  void generarPoblacionInicial() {
    std::cout << "Generando población inicial de " << sizePopulation
              << " individuos..." << std::endl;

    // Semilla aleatoria robusta
    std::random_device rd;
    std::mt19937 gen(rd());

    int numCiudades = nodes.size();
    std::unordered_set<std::string> individuosUnicos;

    // Vector base de ciudades [0, 1, 2, ..., numCiudades-1]
    std::vector<int> ciudadesBase(numCiudades);
    for (int i = 0; i < numCiudades; ++i) {
      ciudadesBase[i] = i;
    }

    int intentos = 0;
    const int maxIntentos = sizePopulation * 100;

    while (poblacion.size() < sizePopulation && intentos < maxIntentos) {
      // Crear nuevo individuo
      std::vector<int> cromosoma = ciudadesBase;

      // Mezclar desde la posición 1 (dejar el 0 fijo al inicio)
      std::shuffle(cromosoma.begin() + 1, cromosoma.end(), gen);

      // Verificar unicidad
      std::string hash;
      for (size_t i = 1; i < cromosoma.size(); ++i) {
        hash += std::to_string(cromosoma[i]) + "|";
      }

      if (individuosUnicos.find(hash) == individuosUnicos.end()) {
        individuosUnicos.insert(hash);
        Individuo nuevoIndividuo(cromosoma);
        nuevoIndividuo.fitness = calcFitness(nuevoIndividuo);
        poblacion.push_back(nuevoIndividuo);

        // Mostrar progreso
        if (poblacion.size() % 5 == 0) {
          std::cout << "  Generado individuo " << poblacion.size() << std::endl;
        }
      }

      intentos++;
    }

    std::cout << "Población inicial generada: " << poblacion.size()
              << " individuos únicos" << std::endl;
  }

  void selectionProp() {
    std::vector<std::pair<double, int>> v_valores;
    double sum = 0;
    double media = 0.0;

    for (int i = 0; i < sizePopulation; i++) {
      sum += poblacion[i].fitness;
    }

    media = (double)(sum / sizePopulation);

    // for (int i = 0; i < sizePopulation; i++) {
    //   double valorEsperado = (double)poblacion[i].fitness / media;
    //   v_valores.push_back({valorEsperado, i});
    // }
    for (int i = 0; i < sizePopulation; i++) {
      double valorEsperado = (double)poblacion[i].fitness / media;
      poblacion[i].selection = valorEsperado;
    }

    std::sort(poblacion.begin(), poblacion.end(),
              [](const auto &a, const auto &b) {
                return a.selection < b.selection;
              }); // ascendente
  }

  void selectionTournament() {
    // poblcacion ordenada de manera descendente
    std::sort(
        poblacion.begin(), poblacion.end(),
        [](const auto &a, const auto &b) { return a.fitness > b.fitness; });

    std::vector<Individuo> populationTournament;
    std::vector<Individuo> bestsSelecion;
    int nElitismo = numElitismo();

    for (int i = 0; i < nElitismo; i++) {
      bestsSelecion.push_back(poblacion[i]);
    }
    while ((int)bestsSelecion.size() < sizePopulation) {
      int bestIdx = -1;
      for (int i = 0; i < kTournament; i++) {
        int num = random_fn(nElitismo, sizePopulation - 1);
        if (bestIdx == -1 ||
            poblacion[num].fitness > poblacion[bestIdx].fitness) {
          bestIdx = num;
        }
      }
      bestsSelecion.push_back(poblacion[bestIdx]);
    }
    poblacion = bestsSelecion;
    std::sort(poblacion.begin(), poblacion.end(),
              [](const auto &a, const auto &b) {
                return a.fitness < b.fitness;
              }); // ascendente
  }

  void setValuesToGraphys() {
    std::sort(poblacion.begin(), poblacion.end(),
              [](const auto &a, const auto &b) {
                return a.fitness < b.fitness;
              }); // ascendente
    double sum = 0;
    double media = 0.0;
    for (int i = 0; i < sizePopulation; i++) {
      sum += poblacion[i].fitness;
    }

    media = (double)(sum / sizePopulation);
    int idx_mejor = poblacion.size() - 1;
    // agergar el mejor de cada seleccion
    mejores_gen.push_back(poblacion[idx_mejor]);
    promedios_gen.push_back(media);
  }

  int numElitismo() {
    return std::max(1, (int)(sizePopulation * percElitismo));
  }

  std::pair<std::vector<int>, std::vector<int>>
  orderCrossover(const std::vector<int> &parent1,
                 const std::vector<int> &parent2) {

    int n = parent1.size();

    // Seleccionar dos puntos de corte aleatorios
    int point1 = random_fn(1, n - 2);
    int point2 = random_fn(point1 + 1, n - 1);

    std::vector<int> child1(n, -1);
    std::vector<int> child2(n, -1);

    // Mantener ciudad 0 fija al inicio
    child1[0] = 0;
    child2[0] = 0;

    // Copiar segmento entre puntos de corte
    for (int i = point1; i <= point2; i++) {
      child1[i] = parent1[i];
      child2[i] = parent2[i];
    }

    // Crear sets de ciudades ya usadas (excluyendo posición 0)
    std::unordered_set<int> used1, used2;
    used1.insert(0);
    used2.insert(0);

    for (int i = point1; i <= point2; i++) {
      used1.insert(child1[i]);
      used2.insert(child2[i]);
    }

    // Llenar posiciones restantes manteniendo orden del otro padre
    auto fillChild = [&](std::vector<int> &child,
                         const std::vector<int> &otherParent,
                         std::unordered_set<int> &used) {
      int childIdx = 1; // Empezar después de la ciudad 0
      for (int i = 1; i < n; i++) {
        if (used.find(otherParent[i]) == used.end()) {
          // Saltar posiciones ya ocupadas
          while (childIdx < n && child[childIdx] != -1) {
            childIdx++;
          }
          if (childIdx < n) {
            child[childIdx] = otherParent[i];
            used.insert(otherParent[i]);
          }
        }
      }
    };

    fillChild(child1, parent2, used1);
    fillChild(child2, parent1, used2);

    return {child1, child2};
  }

  void swapMutation(std::vector<int> &cromosoma, double mutationRate = 0.1) {
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    if (dist(rng) < mutationRate) {
      // Seleccionar dos posiciones aleatorias (excluyendo posición 0)
      int pos1 = random_fn(1, cromosoma.size() - 1);
      int pos2 = random_fn(1, cromosoma.size() - 1);

      // Asegurar que las posiciones sean diferentes
      while (pos2 == pos1) {
        pos2 = random_fn(1, cromosoma.size() - 1);
      }

      // Intercambiar
      std::swap(cromosoma[pos1], cromosoma[pos2]);
    }
  }

  void cross_mutacion(int idx_ind1, int idx_ind2) {
    // Crossover
    auto [child1, child2] = orderCrossover(poblacion[idx_ind1].cromosoma,
                                           poblacion[idx_ind2].cromosoma);

    // Mutación
    swapMutation(child1);
    swapMutation(child2);

    // Reemplazar padres con hijos
    poblacion[idx_ind1].cromosoma = child1;
    poblacion[idx_ind2].cromosoma = child2;

    // Recalcular fitness
    poblacion[idx_ind1].fitness = calcFitness(poblacion[idx_ind1]);
    poblacion[idx_ind2].fitness = calcFitness(poblacion[idx_ind2]);
  }

  void mutacion() {
    int nElites = numElitismo();
    int pobToCross = sizePopulation - nElites;
    for (int i = 0; i < pobToCross / 2; i++) {
      cross_mutacion(i, pobToCross - 1 - i);
    }
  }

  void printPopulation() {
    for (const auto &it : poblacion) {
      for (const auto &cromo : it.cromosoma) {
        std::cout << cromo << ", ";
      }
      std::cout << std::endl;
    }
  }
};

Grafo::Result Grafo::TSP(
    const std::vector<Node> &nodes,
    const std::unordered_map<uint32_t, std::vector<uint32_t>> &adjacencyList) {

  const int numNodes = nodes.size(); // Usar el tamaño real, no hardcoded

  AlGenetico ag(nodes);
  ag.generarPoblacionInicial();

  for (int g = 0; g < ag.nGeneraciones; g++) {
    ag.selectionTournament();
    ag.mutacion();
    ag.setValuesToGraphys();
  }

  // Encontrar el mejor individuo de todas las generaciones
  Individuo mejorGlobal;
  mejorGlobal.fitness = 0.0; // Fitness más bajo posible

  for (const auto &individuo : ag.mejores_gen) {
    if (individuo.fitness > mejorGlobal.fitness) {
      mejorGlobal = individuo;
    }
  }

  std::cout << "****MEJOR SOLUCIÓN ENCONTRADA****" << std::endl;
  std::cout << "Fitness: " << mejorGlobal.fitness << std::endl;
  std::cout << "Distancia total: " << ag.sumAllDistance(mejorGlobal)
            << std::endl;
  std::cout << "Ruta: ";
  for (int i = 0; i < mejorGlobal.cromosoma.size(); i++) {
    std::cout << mejorGlobal.cromosoma[i];
    if (i < mejorGlobal.cromosoma.size() - 1)
      std::cout << " -> ";
  }
  std::cout << " -> " << mejorGlobal.cromosoma[0] << std::endl; // Ciclo cerrado

  // Exportar datos a archivo TXT
  std::ofstream outFile("ag_data.txt");
  if (outFile.is_open()) {
    for (int g = 0; g < ag.nGeneraciones; g++) {
      double avg_fitness = ag.promedios_gen[g];
      double best_fitness = ag.mejores_gen[g].fitness;
      outFile << g << " " << avg_fitness << " " << best_fitness << "\n";
    }
    outFile.close();
    std::cout << "Datos exportados a ag_data.txt\n";
  }

  // CREAR EL RESULT CORRECTAMENTE
  Result result;
  result.found = true;

  // Convertir cromosoma a path (uint32_t)
  for (int nodeId : mejorGlobal.cromosoma) {
    result.path.push_back(static_cast<uint32_t>(nodeId));
  }

  // Para TSP, visited es lo mismo que path
  result.visited = result.path;

  return result;
}