// SPDX-License-Identifier: MIT

#include "./triangle.hh"

#include <GLES3/gl32.h>

namespace {
  GLuint vao, vbo;

  // clang-format off
  GLfloat triangle[] = {
    0.0F,  1.0F, 0.0F,
   -1.0F, -1.0F, 0.0F,
    1.0F, -1.0F, 0.0F
  };
  // clang-format on
} // namespace

namespace Gfx::Triangle {
  void create() {
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat),
                          (void *)0);

    glBindVertexArray(0);
  }

  void render() {
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
  }

  void destroy() {
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
  }
} // namespace Gfx::Triangle
