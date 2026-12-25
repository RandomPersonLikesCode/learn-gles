// SPDX-License-Identifier: MIT

#include "./cube.hh"

#include "glm/trigonometric.hpp"

#include <GLES3/gl32.h>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

namespace {
  GLuint vao, vbo;

  // https://github.com/JoeyDeVries/LearnOpenGL/blob/master/src/2.lighting/2.1.basic_lighting_diffuse/basic_lighting_diffuse.cpp
  // clang-format off
  GLfloat cube_vertices[] = {
    -0.5F, -0.5F, -0.5F,  0.0F,  0.0F, -1.0F,
     0.5F, -0.5F, -0.5F,  0.0F,  0.0F, -1.0F,
     0.5F,  0.5F, -0.5F,  0.0F,  0.0F, -1.0F,
     0.5F,  0.5F, -0.5F,  0.0F,  0.0F, -1.0F,
    -0.5F,  0.5F, -0.5F,  0.0F,  0.0F, -1.0F,
    -0.5F, -0.5F, -0.5F,  0.0F,  0.0F, -1.0F,

    -0.5F, -0.5F,  0.5F,  0.0F,  0.0F,  1.0F,
     0.5F, -0.5F,  0.5F,  0.0F,  0.0F,  1.0F,
     0.5F,  0.5F,  0.5F,  0.0F,  0.0F,  1.0F,
     0.5F,  0.5F,  0.5F,  0.0F,  0.0F,  1.0F,
    -0.5F,  0.5F,  0.5F,  0.0F,  0.0F,  1.0F,
    -0.5F, -0.5F,  0.5F,  0.0F,  0.0F,  1.0F,

    -0.5F,  0.5F,  0.5F, -1.0F,  0.0F,  0.0F,
    -0.5F,  0.5F, -0.5F, -1.0F,  0.0F,  0.0F,
    -0.5F, -0.5F, -0.5F, -1.0F,  0.0F,  0.0F,
    -0.5F, -0.5F, -0.5F, -1.0F,  0.0F,  0.0F,
    -0.5F, -0.5F,  0.5F, -1.0F,  0.0F,  0.0F,
    -0.5F,  0.5F,  0.5F, -1.0F,  0.0F,  0.0F,

     0.5F,  0.5F,  0.5F,  1.0F,  0.0F,  0.0F,
     0.5F,  0.5F, -0.5F,  1.0F,  0.0F,  0.0F,
     0.5F, -0.5F, -0.5F,  1.0F,  0.0F,  0.0F,
     0.5F, -0.5F, -0.5F,  1.0F,  0.0F,  0.0F,
     0.5F, -0.5F,  0.5F,  1.0F,  0.0F,  0.0F,
     0.5F,  0.5F,  0.5F,  1.0F,  0.0F,  0.0F,

    -0.5F, -0.5F, -0.5F,  0.0F, -1.0F,  0.0F,
     0.5F, -0.5F, -0.5F,  0.0F, -1.0F,  0.0F,
     0.5F, -0.5F,  0.5F,  0.0F, -1.0F,  0.0F,
     0.5F, -0.5F,  0.5F,  0.0F, -1.0F,  0.0F,
    -0.5F, -0.5F,  0.5F,  0.0F, -1.0F,  0.0F,
    -0.5F, -0.5F, -0.5F,  0.0F, -1.0F,  0.0F,

    -0.5F,  0.5F, -0.5F,  0.0F,  1.0F,  0.0F,
     0.5F,  0.5F, -0.5F,  0.0F,  1.0F,  0.0F,
     0.5F,  0.5F,  0.5F,  0.0F,  1.0F,  0.0F,
     0.5F,  0.5F,  0.5F,  0.0F,  1.0F,  0.0F,
    -0.5F,  0.5F,  0.5F,  0.0F,  1.0F,  0.0F,
    -0.5F,  0.5F, -0.5F,  0.0F,  1.0F,  0.0F
  };
  // clang-format on

  glm::mat4 model;
} // namespace

namespace Gfx::Cube {
  void create() {
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices,
                 GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat),
                          (void *)0);

    glBindVertexArray(0);

    model = glm::translate(glm::mat4(1.0F), glm::vec3(0.0F, 0.0F, 0.0F));
  }

  void render() {
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 36);
  }

  void destroy() {
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
  }

  glm::mat4 &get_model_matrix() { return model; }
} // namespace Gfx::Cube
