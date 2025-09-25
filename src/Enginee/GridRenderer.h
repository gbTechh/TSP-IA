#pragma once

#include "../Enginee/Render.h"
#include "Node.h"
#include <glm/glm.hpp>
#include <map>
#include <memory>
#include <vector>

// Estructura de configuración fuera de la clase
struct GridRenderConfig {
  glm::vec3 nodeColor = glm::vec3(1.0f, 1.0f, 1.0f); // Blanco
  glm::vec3 lineColor = glm::vec3(0.5f, 0.5f, 1.0f); // Azul claro
  glm::vec3 textColor = glm::vec3(0.0f, 0.0f, 0.0f); // Negro para el texto
  float nodeSize = 2.0f;   // Tamaño del punto en píxeles
  float lineWidth = 1.0f;  // Grosor de línea
  bool showNodeIds = true; // Mostrar IDs de nodos
};

class GridRenderer {
public:
  GridRenderer();
  ~GridRenderer();

  bool Initialize();
  void UpdateGrid(const std::vector<Node> &nodes,
                  const std::vector<Connection> &connections);
  void Render(const GridRenderConfig &config = {});
  void Cleanup();
  void HighlightNodes(const std::vector<Node> &nodes,
                      const std::vector<uint32_t> &nodeIds,
                      const glm::vec3 &color, float size);
  void HighlightEdges(const std::vector<Node> &nodes,
                      const std::vector<uint32_t> &nodeIds,
                      const glm::vec3 &color, float lineWidth);

  void RenderMasked(const std::vector<Node> &nodes,
                    const std::vector<Connection> &connections,
                    const std::vector<uint8_t> &activeMask,
                    const GridRenderConfig &config);

private:
  // Shaders
  uint32_t m_NodeShaderProgram = 0;
  uint32_t m_LineShaderProgram = 0;
  uint32_t m_TextShaderProgram = 0; // NUEVO: Shader para texto

  // VAOs y VBOs para nodos
  uint32_t m_NodeVAO = 0;
  uint32_t m_NodeVBO = 0;

  // VAOs y VBOs para líneas
  uint32_t m_LineVAO = 0;
  uint32_t m_LineVBO = 0;

  // NUEVO: VAO y VBO para texto
  uint32_t m_TextVAO = 0;
  uint32_t m_TextVBO = 0;

  // Datos
  std::vector<float> m_NodeVertices;
  std::vector<float> m_LineVertices;
  std::vector<Node> m_Nodes; // NUEVO: Almacenar nodos para renderizado de texto
  uint32_t m_NodeCount = 0;
  uint32_t m_LineCount = 0;

  // NUEVO: Datos para renderizado de texto bitmap simple
  struct CharacterQuad {
    float vertices[24]; // 6 vertices * 4 coordenadas (x, y, u, v)
    uint32_t character;
    glm::vec2 position;
  };

  std::vector<CharacterQuad> m_TextQuads;
  uint32_t m_FontTexture = 0;

  // Métodos privados
  bool CreateNodeShader();
  bool CreateLineShader();
  bool CreateTextShader(); // NUEVO
  bool CreateBuffers();
  bool CreateFontTexture(); // NUEVO
  void UpdateNodeBuffer();
  void UpdateLineBuffer();
  void RenderNodeIds(const GridRenderConfig &config); // NUEVO
  void CreateTextQuad(const glm::vec2 &position, char digit,
                      float size); // NUEVO
  uint32_t CompileShader(uint32_t type, const char *source);
  uint32_t CreateShaderProgram(const char *vertexSource,
                               const char *fragmentSource);
  void CheckShaderCompilation(uint32_t shader, const char *type);
  void CheckProgramLinking(uint32_t program);
};