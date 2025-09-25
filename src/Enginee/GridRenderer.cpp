#include "GridRenderer.h"
#include "../../include/glad/glad.h"
#include <cstring>
#include <iostream>
#include <string>

GridRenderer::GridRenderer() {}

GridRenderer::~GridRenderer() { Cleanup(); }

bool GridRenderer::Initialize() {
  std::cout << "Inicializando GridRenderer..." << std::endl;

  if (!CreateNodeShader()) {
    std::cerr << "Error creando shader de nodos" << std::endl;
    return false;
  }

  if (!CreateLineShader()) {
    std::cerr << "Error creando shader de líneas" << std::endl;
    return false;
  }

  if (!CreateTextShader()) {
    std::cerr << "Error creando shader de texto" << std::endl;
    return false;
  }

  if (!CreateBuffers()) {
    std::cerr << "Error creando buffers" << std::endl;
    return false;
  }

  if (!CreateFontTexture()) {
    std::cerr << "Error creando textura de fuente" << std::endl;
    return false;
  }

  std::cout << "GridRenderer inicializado correctamente" << std::endl;
  return true;
}

bool GridRenderer::CreateNodeShader() {
  const char *vertexShader = R"(
        #version 450 core
        layout (location = 0) in vec2 aPos;
        
        uniform float uPointSize;
        
        void main() {
            gl_Position = vec4(aPos, 0.0, 1.0);
            gl_PointSize = uPointSize;
        }
    )";

  const char *fragmentShader = R"(
        #version 450 core
        out vec4 FragColor;
        uniform vec3 uColor;
        
        void main() {
            // Crear puntos circulares
            vec2 coord = gl_PointCoord - vec2(0.5);
            if (length(coord) > 0.5) {
                discard;
            }
            FragColor = vec4(uColor, 1.0);
        }
    )";

  m_NodeShaderProgram = CreateShaderProgram(vertexShader, fragmentShader);
  return m_NodeShaderProgram != 0;
}

bool GridRenderer::CreateLineShader() {
  const char *vertexShader = R"(
        #version 450 core
        layout (location = 0) in vec2 aPos;
        
        void main() {
            gl_Position = vec4(aPos, 0.0, 1.0);
        }
    )";

  const char *fragmentShader = R"(
        #version 450 core
        out vec4 FragColor;
        uniform vec3 uColor;
        
        void main() {
            FragColor = vec4(uColor, 1.0);
        }
    )";

  m_LineShaderProgram = CreateShaderProgram(vertexShader, fragmentShader);
  return m_LineShaderProgram != 0;
}

bool GridRenderer::CreateTextShader() {
  const char *vertexShader = R"(
        #version 450 core
        layout (location = 0) in vec2 aPos;
        layout (location = 1) in vec2 aTexCoord;
        
        out vec2 TexCoord;
        
        void main() {
            gl_Position = vec4(aPos, 0.0, 1.0);
            TexCoord = aTexCoord;
        }
    )";

  const char *fragmentShader = R"(
        #version 450 core
        in vec2 TexCoord;
        out vec4 FragColor;
        
        uniform sampler2D uFontTexture;
        uniform vec3 uTextColor;
        
        void main() {
            float alpha = texture(uFontTexture, TexCoord).r;
            FragColor = vec4(uTextColor, alpha);
        }
    )";

  m_TextShaderProgram = CreateShaderProgram(vertexShader, fragmentShader);
  return m_TextShaderProgram != 0;
}

bool GridRenderer::CreateBuffers() {
  // Crear VAO y VBO para nodos
  glGenVertexArrays(1, &m_NodeVAO);
  glGenBuffers(1, &m_NodeVBO);

  glBindVertexArray(m_NodeVAO);
  glBindBuffer(GL_ARRAY_BUFFER, m_NodeVBO);

  // Configurar atributos de vértices para nodos (posición 2D)
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // Crear VAO y VBO para líneas
  glGenVertexArrays(1, &m_LineVAO);
  glGenBuffers(1, &m_LineVBO);

  glBindVertexArray(m_LineVAO);
  glBindBuffer(GL_ARRAY_BUFFER, m_LineVBO);

  // Configurar atributos de vértices para líneas (posición 2D)
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // NUEVO: Crear VAO y VBO para texto
  glGenVertexArrays(1, &m_TextVAO);
  glGenBuffers(1, &m_TextVBO);

  glBindVertexArray(m_TextVAO);
  glBindBuffer(GL_ARRAY_BUFFER, m_TextVBO);

  // Configurar atributos para texto (posición + coordenadas de textura)
  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                        (void *)(2 * sizeof(float)));
  glEnableVertexAttribArray(1);

  glBindVertexArray(0);
  return true;
}

bool GridRenderer::CreateFontTexture() {
  // Crear una textura simple con dígitos bitmap (0-9)
  // Esta es una implementación básica usando patrones de bits
  const int fontWidth = 80; // 8 pixels * 10 dígitos
  const int fontHeight = 8;

  // Patrones bitmap para dígitos 0-9 (8x8 cada uno)
  unsigned char fontData[fontWidth * fontHeight];
  memset(fontData, 0, sizeof(fontData));

  // Patrones simples para dígitos 0-9 (cada dígito es 8x8 pixels)
  const char *digitPatterns[10] = {// 0
                                   "  ####  "
                                   " ##  ## "
                                   " ##  ## "
                                   " ##  ## "
                                   " ##  ## "
                                   " ##  ## "
                                   " ##  ## "
                                   "  ####  ",

                                   // 1
                                   "   ##   "
                                   "  ###   "
                                   "   ##   "
                                   "   ##   "
                                   "   ##   "
                                   "   ##   "
                                   "   ##   "
                                   " ###### ",

                                   // 2
                                   "  ####  "
                                   " ##  ## "
                                   "    ##  "
                                   "   ##   "
                                   "  ##    "
                                   " ##     "
                                   " ##  ## "
                                   " ###### ",

                                   // 3
                                   "  ####  "
                                   " ##  ## "
                                   "     ## "
                                   "   ###  "
                                   "     ## "
                                   "     ## "
                                   " ##  ## "
                                   "  ####  ",

                                   // 4
                                   "   ###  "
                                   "  ####  "
                                   " ## ##  "
                                   " ## ##  "
                                   " ###### "
                                   "    ##  "
                                   "    ##  "
                                   "   ###  ",

                                   // 5
                                   " ###### "
                                   " ##     "
                                   " ##     "
                                   " #####  "
                                   "     ## "
                                   "     ## "
                                   " ##  ## "
                                   "  ####  ",

                                   // 6
                                   "  ####  "
                                   " ##  ## "
                                   " ##     "
                                   " #####  "
                                   " ##  ## "
                                   " ##  ## "
                                   " ##  ## "
                                   "  ####  ",

                                   // 7
                                   " ###### "
                                   " ##  ## "
                                   "    ##  "
                                   "   ##   "
                                   "   ##   "
                                   "  ##    "
                                   "  ##    "
                                   " ##     ",

                                   // 8
                                   "  ####  "
                                   " ##  ## "
                                   " ##  ## "
                                   "  ####  "
                                   " ##  ## "
                                   " ##  ## "
                                   " ##  ## "
                                   "  ####  ",

                                   // 9
                                   "  ####  "
                                   " ##  ## "
                                   " ##  ## "
                                   " ##  ## "
                                   "  ##### "
                                   "     ## "
                                   " ##  ## "
                                   "  ####  "};

  // Llenar la textura con los patrones
  for (int digit = 0; digit < 10; digit++) {
    for (int y = 0; y < 8; y++) {
      for (int x = 0; x < 8; x++) {
        int textureX = digit * 8 + x;
        int textureY = y;
        int index = textureY * fontWidth + textureX;

        char pixel = digitPatterns[digit][y * 8 + x];
        fontData[index] = (pixel == '#') ? 255 : 0;
      }
    }
  }

  // Crear textura OpenGL
  glGenTextures(1, &m_FontTexture);
  glBindTexture(GL_TEXTURE_2D, m_FontTexture);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, fontWidth, fontHeight, 0, GL_RED,
               GL_UNSIGNED_BYTE, fontData);

  glBindTexture(GL_TEXTURE_2D, 0);

  return true;
}

void GridRenderer::UpdateGrid(const std::vector<Node> &nodes,
                              const std::vector<Connection> &connections) {
  // Almacenar nodos para renderizado de texto
  m_Nodes = nodes;

  // Actualizar datos de nodos
  m_NodeVertices.clear();
  m_NodeVertices.reserve(nodes.size() * 2);

  for (const auto &node : nodes) {
    m_NodeVertices.push_back(node.position.x);
    m_NodeVertices.push_back(node.position.y);
  }

  m_NodeCount = static_cast<uint32_t>(nodes.size());

  // Actualizar datos de líneas
  m_LineVertices.clear();
  m_LineVertices.reserve(connections.size() *
                         4); // 2 puntos * 2 coordenadas por línea

  for (const auto &connection : connections) {
    const Node &nodeA = nodes[connection.nodeA];
    const Node &nodeB = nodes[connection.nodeB];

    // Punto A
    m_LineVertices.push_back(nodeA.position.x);
    m_LineVertices.push_back(nodeA.position.y);

    // Punto B
    m_LineVertices.push_back(nodeB.position.x);
    m_LineVertices.push_back(nodeB.position.y);
  }

  m_LineCount = static_cast<uint32_t>(connections.size() * 2);

  // Actualizar buffers en GPU
  UpdateNodeBuffer();
  UpdateLineBuffer();
}

void GridRenderer::UpdateNodeBuffer() {
  glBindBuffer(GL_ARRAY_BUFFER, m_NodeVBO);
  glBufferData(GL_ARRAY_BUFFER, m_NodeVertices.size() * sizeof(float),
               m_NodeVertices.data(), GL_STATIC_DRAW);
}

void GridRenderer::UpdateLineBuffer() {
  glBindBuffer(GL_ARRAY_BUFFER, m_LineVBO);
  glBufferData(GL_ARRAY_BUFFER, m_LineVertices.size() * sizeof(float),
               m_LineVertices.data(), GL_STATIC_DRAW);
}

void GridRenderer::Render(const GridRenderConfig &config) {
  // Habilitar blending para mejor apariencia
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // Renderizar líneas primero (para que aparezcan detrás de los nodos)
  if (m_LineCount > 0) {
    glUseProgram(m_LineShaderProgram);
    glUniform3f(glGetUniformLocation(m_LineShaderProgram, "uColor"),
                config.lineColor.r, config.lineColor.g, config.lineColor.b);

    glLineWidth(config.lineWidth);
    glBindVertexArray(m_LineVAO);
    glDrawArrays(GL_LINES, 0, m_LineCount);
  }

  // Renderizar nodos
  if (m_NodeCount > 0) {
    glEnable(GL_PROGRAM_POINT_SIZE);

    glUseProgram(m_NodeShaderProgram);
    glUniform3f(glGetUniformLocation(m_NodeShaderProgram, "uColor"),
                config.nodeColor.r, config.nodeColor.g, config.nodeColor.b);
    glUniform1f(glGetUniformLocation(m_NodeShaderProgram, "uPointSize"),
                config.nodeSize);

    glBindVertexArray(m_NodeVAO);
    glDrawArrays(GL_POINTS, 0, m_NodeCount);
  }

  // NUEVO: Renderizar IDs de nodos
  if (config.showNodeIds && !m_Nodes.empty()) {
    RenderNodeIds(config);
  }

  glBindVertexArray(0);
  glUseProgram(0);
  glDisable(GL_BLEND);
}

void GridRenderer::RenderNodeIds(const GridRenderConfig &config) {
  glUseProgram(m_TextShaderProgram);
  glUniform3f(glGetUniformLocation(m_TextShaderProgram, "uTextColor"),
              config.textColor.r, config.textColor.g, config.textColor.b);

  // Activar textura
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, m_FontTexture);
  glUniform1i(glGetUniformLocation(m_TextShaderProgram, "uFontTexture"), 0);

  glBindVertexArray(m_TextVAO);

  float textSize = config.nodeSize * 0.0015f; // Tamaño relativo al nodo

  for (const auto &node : m_Nodes) {
    std::string idStr = std::to_string(node.id);

    // Centrar el texto en el nodo
    float textWidth = idStr.length() * textSize;
    float startX = node.position.x - textWidth * 0.5f;
    float startY = node.position.y - textSize * 0.5f;

    for (size_t i = 0; i < idStr.length(); i++) {
      char digit = idStr[i];
      if (digit >= '0' && digit <= '9') {
        int digitIndex = digit - '0';

        // Calcular posición del carácter
        float charX = startX + i * textSize;
        float charY = startY;

        // Crear quad para este dígito (COORDENADAS Y CORREGIDAS)
        float vertices[] = {
            // Posición        // Coordenadas de textura (Y invertidas para
            // corregir orientación)
            charX,
            charY + textSize,
            digitIndex * 0.1f,
            0.0f, // Top-left
            charX,
            charY,
            digitIndex * 0.1f,
            1.0f, // Bottom-left
            charX + textSize,
            charY,
            (digitIndex + 1) * 0.1f,
            1.0f, // Bottom-right

            charX,
            charY + textSize,
            digitIndex * 0.1f,
            0.0f, // Top-left
            charX + textSize,
            charY,
            (digitIndex + 1) * 0.1f,
            1.0f, // Bottom-right
            charX + textSize,
            charY + textSize,
            (digitIndex + 1) * 0.1f,
            0.0f // Top-right
        };

        glBindBuffer(GL_ARRAY_BUFFER, m_TextVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices,
                     GL_DYNAMIC_DRAW);

        glDrawArrays(GL_TRIANGLES, 0, 6);
      }
    }
  }

  glBindTexture(GL_TEXTURE_2D, 0);
}

uint32_t GridRenderer::CreateShaderProgram(const char *vertexSource,
                                           const char *fragmentSource) {
  uint32_t vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);
  uint32_t fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

  if (vertexShader == 0 || fragmentShader == 0) {
    return 0;
  }

  uint32_t program = glCreateProgram();
  glAttachShader(program, vertexShader);
  glAttachShader(program, fragmentShader);
  glLinkProgram(program);

  CheckProgramLinking(program);

  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  return program;
}

uint32_t GridRenderer::CompileShader(uint32_t type, const char *source) {
  uint32_t shader = glCreateShader(type);
  glShaderSource(shader, 1, &source, nullptr);
  glCompileShader(shader);

  CheckShaderCompilation(shader,
                         type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT");

  return shader;
}

void GridRenderer::CheckShaderCompilation(uint32_t shader, const char *type) {
  int success;
  char infoLog[1024];
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
    std::cerr << "Error compilando shader " << type << ": " << infoLog
              << std::endl;
  }
}

void GridRenderer::CheckProgramLinking(uint32_t program) {
  int success;
  char infoLog[1024];
  glGetProgramiv(program, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(program, 1024, nullptr, infoLog);
    std::cerr << "Error enlazando programa shader: " << infoLog << std::endl;
  }
}

void GridRenderer::Cleanup() {
  if (m_NodeVBO)
    glDeleteBuffers(1, &m_NodeVBO);
  if (m_NodeVAO)
    glDeleteVertexArrays(1, &m_NodeVAO);
  if (m_LineVBO)
    glDeleteBuffers(1, &m_LineVBO);
  if (m_LineVAO)
    glDeleteVertexArrays(1, &m_LineVAO);
  if (m_TextVBO)
    glDeleteBuffers(1, &m_TextVBO);
  if (m_TextVAO)
    glDeleteVertexArrays(1, &m_TextVAO);
  if (m_NodeShaderProgram)
    glDeleteProgram(m_NodeShaderProgram);
  if (m_LineShaderProgram)
    glDeleteProgram(m_LineShaderProgram);
  if (m_TextShaderProgram)
    glDeleteProgram(m_TextShaderProgram);
  if (m_FontTexture)
    glDeleteTextures(1, &m_FontTexture);
}

void GridRenderer::HighlightNodes(const std::vector<Node> &nodes,
                                  const std::vector<uint32_t> &nodeIds,
                                  const glm::vec3 &color, float size) {
  if (nodeIds.empty())
    return;

  std::vector<float> highlightVertices;
  highlightVertices.reserve(nodeIds.size() * 2);

  for (auto id : nodeIds) {
    if (id < nodes.size()) {
      highlightVertices.push_back(nodes[id].position.x);
      highlightVertices.push_back(nodes[id].position.y);
    }
  }

  // Crear un buffer temporal para estos nodos
  uint32_t vao, vbo;
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);

  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);

  glBufferData(GL_ARRAY_BUFFER, highlightVertices.size() * sizeof(float),
               highlightVertices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // Dibujar
  glEnable(GL_PROGRAM_POINT_SIZE);
  glUseProgram(m_NodeShaderProgram);

  glUniform3f(glGetUniformLocation(m_NodeShaderProgram, "uColor"), color.r,
              color.g, color.b);
  glUniform1f(glGetUniformLocation(m_NodeShaderProgram, "uPointSize"), size);

  glBindVertexArray(vao);
  glDrawArrays(GL_POINTS, 0, (GLsizei)nodeIds.size());

  // Cleanup
  glBindVertexArray(0);
  glUseProgram(0);
  glDeleteBuffers(1, &vbo);
  glDeleteVertexArrays(1, &vao);
}

void GridRenderer::HighlightEdges(const std::vector<Node> &nodes,
                                  const std::vector<uint32_t> &nodeIds,
                                  const glm::vec3 &color, float lineWidth) {
  if (nodeIds.size() < 2)
    return;

  std::vector<float> lineVertices;
  lineVertices.reserve(nodeIds.size() * 4);

  // Crear líneas entre nodos consecutivos
  for (size_t i = 0; i < nodeIds.size() - 1; ++i) {
    if (nodeIds[i] < nodes.size() && nodeIds[i + 1] < nodes.size()) {
      const Node &nodeA = nodes[nodeIds[i]];
      const Node &nodeB = nodes[nodeIds[i + 1]];

      lineVertices.push_back(nodeA.position.x);
      lineVertices.push_back(nodeA.position.y);
      lineVertices.push_back(nodeB.position.x);
      lineVertices.push_back(nodeB.position.y);
    }
  }

  // Dibujar líneas
  uint32_t vao, vbo;
  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &vbo);

  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, vbo);
  glBufferData(GL_ARRAY_BUFFER, lineVertices.size() * sizeof(float),
               lineVertices.data(), GL_STATIC_DRAW);

  glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  glUseProgram(m_LineShaderProgram);
  glUniform3f(glGetUniformLocation(m_LineShaderProgram, "uColor"), color.r,
              color.g, color.b);
  glLineWidth(lineWidth);

  glBindVertexArray(vao);
  glDrawArrays(GL_LINES, 0, lineVertices.size() / 2);

  // Cleanup
  glBindVertexArray(0);
  glDeleteBuffers(1, &vbo);
  glDeleteVertexArrays(1, &vao);
}

void GridRenderer::RenderMasked(const std::vector<Node> &nodes,
                                const std::vector<Connection> &connections,
                                const std::vector<uint8_t> &activeMask,
                                const GridRenderConfig &config) {
  // Construimos vértices filtrados
  std::vector<float> nodeVerts;
  nodeVerts.reserve(nodes.size() * 2);
  std::vector<Node> filteredNodes;

  for (size_t i = 0; i < nodes.size(); ++i) {
    if (i < activeMask.size() && activeMask[i]) {
      nodeVerts.push_back(nodes[i].position.x);
      nodeVerts.push_back(nodes[i].position.y);
      filteredNodes.push_back(nodes[i]);
    }
  }

  std::vector<float> lineVerts;
  lineVerts.reserve(connections.size() * 4);
  for (const auto &c : connections) {
    if (c.nodeA < activeMask.size() && c.nodeB < activeMask.size() &&
        activeMask[c.nodeA] && activeMask[c.nodeB]) {
      const Node &A = nodes[c.nodeA];
      const Node &B = nodes[c.nodeB];
      lineVerts.push_back(A.position.x);
      lineVerts.push_back(A.position.y);
      lineVerts.push_back(B.position.x);
      lineVerts.push_back(B.position.y);
    }
  }

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // --- Dibujar líneas filtradas (temporal) ---
  if (!lineVerts.empty()) {
    uint32_t vaoL = 0, vboL = 0;
    glGenVertexArrays(1, &vaoL);
    glGenBuffers(1, &vboL);
    glBindVertexArray(vaoL);
    glBindBuffer(GL_ARRAY_BUFFER, vboL);
    glBufferData(GL_ARRAY_BUFFER, lineVerts.size() * sizeof(float),
                 lineVerts.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);

    glUseProgram(m_LineShaderProgram);
    glUniform3f(glGetUniformLocation(m_LineShaderProgram, "uColor"),
                config.lineColor.r, config.lineColor.g, config.lineColor.b);
    glLineWidth(config.lineWidth);
    glDrawArrays(GL_LINES, 0, (GLsizei)(lineVerts.size() / 2));

    glBindVertexArray(0);
    glDeleteBuffers(1, &vboL);
    glDeleteVertexArrays(1, &vaoL);
  }

  // --- Dibujar nodos filtrados (temporal) ---
  if (!nodeVerts.empty()) {
    uint32_t vaoN = 0, vboN = 0;
    glGenVertexArrays(1, &vaoN);
    glGenBuffers(1, &vboN);
    glBindVertexArray(vaoN);
    glBindBuffer(GL_ARRAY_BUFFER, vboN);
    glBufferData(GL_ARRAY_BUFFER, nodeVerts.size() * sizeof(float),
                 nodeVerts.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float),
                          (void *)0);
    glEnableVertexAttribArray(0);

    glEnable(GL_PROGRAM_POINT_SIZE);
    glUseProgram(m_NodeShaderProgram);
    glUniform3f(glGetUniformLocation(m_NodeShaderProgram, "uColor"),
                config.nodeColor.r, config.nodeColor.g, config.nodeColor.b);
    glUniform1f(glGetUniformLocation(m_NodeShaderProgram, "uPointSize"),
                config.nodeSize);
    glDrawArrays(GL_POINTS, 0, (GLsizei)(nodeVerts.size() / 2));

    glBindVertexArray(0);
    glDeleteBuffers(1, &vboN);
    glDeleteVertexArrays(1, &vaoN);
  }

  // NUEVO: Renderizar IDs de nodos filtrados
  if (config.showNodeIds && !filteredNodes.empty()) {
    // Temporalmente guardar los nodos originales y usar los filtrados
    std::vector<Node> originalNodes = m_Nodes;
    m_Nodes = filteredNodes;
    RenderNodeIds(config);
    m_Nodes = originalNodes; // Restaurar
  }

  glUseProgram(0);
  glDisable(GL_BLEND);
}