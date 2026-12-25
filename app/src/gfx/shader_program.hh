// SPDX-License-Identifier: MIT

#pragma once

#include <GLES3/gl32.h>

namespace Gfx {
  class ShaderProgram {
  public:
    void create(const char *vertex_path, const char *fragment_path);
    void destroy();

    void use_program() const;
    void send_mat4(const char *location_name, const GLfloat *value);

  private:
    GLuint program;
  };
} // namespace Gfx
