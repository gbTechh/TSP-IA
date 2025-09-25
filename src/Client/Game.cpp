#include "Game.h"
#include "../../include/glad/glad.h"
#include <GL/gl.h>
#include <algorithm>
#include <chrono>
#include <glm/glm.hpp>
#include <glm/trigonometric.hpp>
#include <iostream>
#include <memory>
#include <numeric>
#include <random>

Game::Game() {
  std::cout << "Inicializando Game..." << std::endl;

  m_Window = std::make_unique<GL::Window>(Nombre, width, height);
  m_Render = m_Window->CreateRender();

  // Crear sistemas de cuadrícula
  m_GridGenerator = std::make_unique<GridGenerator>();
  m_GridRenderer = std::make_unique<GridRenderer>();

  // Inicializar sistema de renderizado de cuadrícula
  if (!m_GridRenderer->Initialize()) {
    std::cerr << "Error inicializando GridRenderer" << std::endl;
    return;
  }

  InitializeGrid();
}

void Game::setNumNodes(int n) {
  numNodes = n;
  // Redimensionar matriz de adyacencia
  m_AdjacencyMatrix.resize(numNodes, std::vector<bool>(numNodes, false));
}

void Game::InitializeGrid() {
  std::cout << "Configurando grafo completo con nodos aleatorios..."
            << std::endl;

  // Inicializar matriz de adyacencia
  m_AdjacencyMatrix.resize(numNodes, std::vector<bool>(numNodes, false));

  // Configurar para nodos aleatorios
  m_GridConfig.width = numNodes;
  m_GridConfig.height = 1;
  m_GridConfig.spacing = 0.0f;
  m_GridConfig.offset = glm::vec2(0.0f, 0.0f);

  // Configurar renderizado
  m_RenderConfig.nodeColor = glm::vec3(1.0f, 1.0f, 1.0f);
  m_RenderConfig.lineColor = glm::vec3(0.3f, 0.5f, 0.6f);
  m_RenderConfig.textColor = glm::vec3(0.0f, 0.0f, 0.0f); // Texto negro
  m_RenderConfig.nodeSize =
      30.0f; // Nodos un poco más grandes para que se vea mejor el texto
  m_RenderConfig.lineWidth = 2.0f;
  m_RenderConfig.showNodeIds = true; // Habilitar visualización de IDs

  // Generar nodos en posiciones ALEATORIAS
  std::vector<Node> randomNodes;
  randomNodes.reserve(numNodes);

  // Semilla aleatoria basada en el tiempo
  unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
  std::mt19937 gen(seed);
  std::uniform_real_distribution<float> posDist(-0.8f,
                                                0.8f); // Rango de posiciones

  std::cout << "Semilla aleatoria: " << seed << std::endl;
  std::cout << "\n=== POSICIONES DE NODOS ===" << std::endl;

  for (int i = 0; i < numNodes; ++i) {
    float posX = posDist(gen);
    float posY = posDist(gen);
    randomNodes.emplace_back(posX, posY, i);

    std::cout << "Nodo " << i << ": (" << posX << ", " << posY << ")"
              << std::endl;
  }

  // Crear GRAFO COMPLETO (todos conectados con todos)
  CreateCompleteGraph();

  // Generar todas las conexiones posibles
  std::vector<Connection> allConnections;
  for (int i = 0; i < numNodes; ++i) {
    for (int j = i + 1; j < numNodes; ++j) {
      allConnections.emplace_back(i, j);
      // Llenar matriz de adyacencia
      m_AdjacencyMatrix[i][j] = true;
      m_AdjacencyMatrix[j][i] = true; // Grafo no dirigido
    }
  }

  // Actualizar el grid generator con los nodos y conexiones
  m_GridGenerator->UpdateCustomGraph(randomNodes, allConnections);

  // Actualizar renderer
  m_GridRenderer->UpdateGrid(randomNodes, allConnections);

  m_NodeActive.assign(numNodes, 1);

  std::cout << "\nGrafo completo creado: " << numNodes << " nodos, "
            << allConnections.size() << " conexiones" << std::endl;

  // Mostrar matriz de adyacencia
  PrintAdjacencyMatrix();

  // Mostrar algunas distancias de ejemplo
  std::cout << "\n=== EJEMPLOS DE DISTANCIAS ===" << std::endl;
  if (numNodes >= 2) {
    float dist01 = GetDistanceBetweenNodes(0, 1);
    std::cout << "Distancia entre nodo 0 y nodo 1: " << dist01 << std::endl;

    if (numNodes >= 3) {
      float dist02 = GetDistanceBetweenNodes(0, 2);
      std::cout << "Distancia entre nodo 0 y nodo 2: " << dist02 << std::endl;
    }
  }
}

void Game::CreateCompleteGraph() {
  // En un grafo completo, cada nodo se conecta con todos los demás
  // Esto ya se hace en InitializeGrid(), pero esta función puede ser útil
  // para operaciones adicionales si es necesario
  std::cout << "Creando grafo completo: cada nodo conectado con todos los demás"
            << std::endl;
}

float Game::GetDistanceBetweenNodes(uint32_t startNodeId, uint32_t endNodeId) {
  const auto &nodes = m_GridGenerator->GetNodes();

  // Verificar que los IDs sean válidos
  if (startNodeId >= nodes.size() || endNodeId >= nodes.size()) {
    std::cerr << "Error: IDs de nodos fuera de rango" << std::endl;
    return -1.0f; // Retornar valor de error
  }

  // Verificar que existe conexión (en grafo completo siempre existe)
  if (startNodeId == endNodeId) {
    return 0.0f; // Distancia a sí mismo es 0
  }

  if (!m_AdjacencyMatrix[startNodeId][endNodeId]) {
    std::cerr << "Error: No existe conexión entre nodos " << startNodeId
              << " y " << endNodeId << std::endl;
    return -1.0f;
  }

  // Calcular distancia euclidiana
  const Node &nodeA = nodes[startNodeId];
  const Node &nodeB = nodes[endNodeId];

  float dx = nodeB.position.x - nodeA.position.x;
  float dy = nodeB.position.y - nodeA.position.y;
  float distance = std::sqrt(dx * dx + dy * dy);

  return distance;
}

void Game::PrintAdjacencyMatrix() {
  std::cout << "\n=== MATRIZ DE ADYACENCIA ===" << std::endl;
  std::cout << "   ";

  // Imprimir encabezado de columnas
  for (int j = 0; j < numNodes; ++j) {
    std::cout << j << " ";
  }
  std::cout << std::endl;

  // Imprimir filas
  for (int i = 0; i < numNodes; ++i) {
    std::cout << i << ": ";
    for (int j = 0; j < numNodes; ++j) {
      std::cout << (m_AdjacencyMatrix[i][j] ? "1" : "0") << " ";
    }
    std::cout << std::endl;
  }
}

void Game::Run(int n) {
  nAlgorithm = n;
  std::cout << "Iniciando loop principal..." << std::endl;

  m_Render->Viewport(0, 0, width, height);
  glViewport(0, 0, width, height);

  // Habilitar anti-aliasing para líneas más suaves
  glEnable(GL_LINE_SMOOTH);
  glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

  while (m_Window->Running()) {
    HandleUserInput();
    Update();
    Render();
  }
}

void Game::HandleUserInput() {
  m_Window->GetEvents();
  if (m_Window->keyEnterPressed) {
    StartSearch(); // Solo iniciar búsqueda con Enter
  }

  if (m_Window->keyRightPressed) {
    m_showTSPPath = !m_showTSPPath;
    std::cout << "Visualización ruta TSP: " << (m_showTSPPath ? "ON" : "OFF")
              << std::endl;
  }

  // NUEVO: Teclas para probar distancias
  if (m_Window->keySpacePressed) {
    // Mostrar distancia entre dos nodos aleatorios
    if (numNodes >= 2) {
      std::random_device rd;
      std::mt19937 gen(rd());
      std::uniform_int_distribution<> dist(0, numNodes - 1);

      uint32_t node1 = dist(gen);
      uint32_t node2 = dist(gen);
      while (node2 == node1 && numNodes > 1) {
        node2 = dist(gen);
      }

      float distance = GetDistanceBetweenNodes(node1, node2);
      std::cout << "Distancia entre nodo " << node1 << " y nodo " << node2
                << ": " << distance << std::endl;
    }
  }

  // NUEVO: Tecla T para alternar visualización de IDs
  if (m_Window->keySpacePressed) {
    m_RenderConfig.showNodeIds = !m_RenderConfig.showNodeIds;
    std::cout << "Visualización de IDs: "
              << (m_RenderConfig.showNodeIds ? "ON" : "OFF") << std::endl;
  }
}

void Game::Update() {
  // Animación sutil de colores (comentado para mejor rendimiento)
  // static float time = 0.0f;
  // float intensity = (glm::sin(time * 0.5f) + 1.0f) * 0.5f;
  // m_RenderConfig.lineColor = glm::vec3(0.2f + intensity * 0.3f, 0.4f +
  // intensity * 0.2f, 0.6f + intensity * 0.4f); time += 0.016f; // ~60 FPS
}

void Game::Render() {
  // Color de fondo oscuro para mejor contraste
  m_Render->CleanWindow(glm::vec4(0.1f, 0.1f, 0.15f, 1.0f));
  const auto &nodes = m_GridGenerator->GetNodes();
  const auto &conns = m_GridGenerator->GetConnections();

  GridRenderConfig baseConfig = m_RenderConfig;
  baseConfig.lineColor =
      glm::vec3(0.2f, 0.3f, 0.4f); // Gris muy claro para el fondo
  baseConfig.lineWidth = 1.0f;     // Líneas delgadas
  baseConfig.nodeColor = glm::vec3(0.8f, 0.8f, 0.8f); // Nodos grises
  m_GridRenderer->Render(baseConfig);

  RenderTSPPath();

  m_Window->SwapBuffers();
}

void Game::HighlightNodes(const std::vector<uint32_t> &nodeIds,
                          const glm::vec3 &color, float size) {
  m_GridRenderer->HighlightNodes(m_GridGenerator->GetNodes(), nodeIds, color,
                                 size);
}

int Game::GetNodeAtMouse(float mouseX, float mouseY) {
  // Convertir a NDC (Normalized Device Coordinates) en rango [-1, 1]
  float ndcX = (2.0f * mouseX) / width - 1.0f;
  float ndcY = 1.0f - (2.0f * mouseY) / height; // invertimos Y

  const auto &nodes = m_GridGenerator->GetNodes();

  int closestId = -1;
  float minDist = 0.05f; // umbral de selección
  for (const auto &node : nodes) {
    float dx = ndcX - node.position.x;
    float dy = ndcY - node.position.y;
    float dist = std::sqrt(dx * dx + dy * dy);

    if (dist < minDist) {
      minDist = dist;
      closestId = node.id;
    }
  }

  return closestId;
}

void Game::StartSearch() { RunTSP(); }

void Game::RunTSP() {
  std::cout << "=== EJECUTANDO TSP ===" << std::endl;

  // Limpiar colores anteriores
  m_colors.clear();

  // Llamar al TSP y obtener el resultado
  m_tspResult = Grafo::TSP(m_GridGenerator->GetNodes(),
                           m_GridGenerator->GetAdjacencyList());

  if (m_tspResult.found && !m_tspResult.path.empty()) {
    std::cout << "TSP encontró una solución!" << std::endl;

    // Habilitar visualización
    m_showTSPPath = true;

    // Mostrar la ruta en consola
    std::cout << "Ruta TSP: ";
    for (size_t i = 0; i < m_tspResult.path.size(); ++i) {
      std::cout << m_tspResult.path[i];
      if (i < m_tspResult.path.size() - 1) {
        std::cout << " -> ";
      }
    }
    std::cout << " -> " << m_tspResult.path[0] << " (ciclo)" << std::endl;

    // Calcular distancia total usando nuestra función
    float totalDistance = 0.0f;
    for (size_t i = 0; i < m_tspResult.path.size(); ++i) {
      uint32_t currentNode = m_tspResult.path[i];
      uint32_t nextNode =
          m_tspResult.path[(i + 1) % m_tspResult.path.size()]; // Ciclo cerrado

      float segmentDistance = GetDistanceBetweenNodes(currentNode, nextNode);
      if (segmentDistance >= 0) {
        totalDistance += segmentDistance;
      }
    }
    std::cout << "Distancia total: " << totalDistance << std::endl;

  } else {
    std::cout << "TSP no encontró solución válida" << std::endl;
    m_showTSPPath = false;
  }
}

void Game::RenderTSPPath() {
  if (!m_showTSPPath || !m_tspResult.found || m_tspResult.path.empty()) {
    return;
  }

  const auto &nodes = m_GridGenerator->GetNodes();

  std::vector<Connection> tspConnections;
  for (size_t i = 0; i < m_tspResult.path.size(); ++i) {
    uint32_t currentNode = m_tspResult.path[i];
    uint32_t nextNode = m_tspResult.path[(i + 1) % m_tspResult.path.size()];
    tspConnections.emplace_back(currentNode, nextNode);
  }

  // Configuración especial para la ruta TSP (líneas destacadas)
  GridRenderConfig tspConfig;
  tspConfig.lineColor =
      glm::vec3(1.0f, 0.0f, 0.0f); // Rojo brillante para aristas TSP
  tspConfig.lineWidth = 4.0f;      // Líneas gruesas
  tspConfig.nodeColor = glm::vec3(1.0f, 1.0f, 0.0f); // Nodos amarillos
  tspConfig.nodeSize = 30.0f;
  tspConfig.textColor = glm::vec3(0.0f, 0.0f, 0.0f);
  tspConfig.showNodeIds = true; // Mostrar IDs en los nodos de la ruta

  // Actualizar temporalmente el renderer con solo las conexiones TSP
  const auto originalConnections = m_GridGenerator->GetConnections();

  // Cambiar a conexiones TSP
  m_GridRenderer->UpdateGrid(nodes, tspConnections);

  // Renderizar la ruta TSP
  m_GridRenderer->Render(tspConfig);

  // Restaurar conexiones originales para el siguiente frame
  m_GridRenderer->UpdateGrid(nodes, originalConnections);
}