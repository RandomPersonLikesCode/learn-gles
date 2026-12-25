// SPDX-License-Identifier: MIT

#include "./shader_program.hh"

#include "../utils/debug.hh"

#include <GLES3/gl32.h>
#include <SDL3/SDL.h>
#include <optional>

namespace {
  std::optional<GLuint> load_shader_file(const char *path, GLenum type) {
    auto *shader_file = static_cast<GLchar *>(SDL_LoadFile(path, nullptr));

    if (shader_file == nullptr) {
      DEBUG_LOG_ERROR("Failed to load file: %s", SDL_GetError());
      return std::nullopt;
    }

    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &shader_file, nullptr);
    glCompileShader(shader);

    GLint status = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);

    if (status != GL_TRUE) {
      GLchar log_msg[512] = "";
      glGetShaderInfoLog(shader, sizeof(log_msg), nullptr, log_msg);

      DEBUG_LOG_ERROR("Shader %d compilation error: %s", type, log_msg);
      SDL_free((void *)shader_file);
      return std::nullopt;
    }

    SDL_free((void *)shader_file);
    return shader;
  }
} // namespace

namespace Gfx {
  void ShaderProgram::create(const char *vertex_path,
                             const char *fragment_path) {
    auto vertex_shader = load_shader_file(vertex_path, GL_VERTEX_SHADER);

    if (!vertex_shader) {
      return;
    }

    auto fragment_shader = load_shader_file(fragment_path, GL_FRAGMENT_SHADER);

    if (!fragment_shader) {
      return;
    }

    this->program = glCreateProgram();
    glAttachShader(program, *vertex_shader);
    glAttachShader(program, *fragment_shader);
    glLinkProgram(program);

    GLint status = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &status);

    if (status != GL_TRUE) {
      GLchar log_msg[512] = "";
      glGetProgramInfoLog(program, sizeof(log_msg), nullptr, log_msg);

      DEBUG_LOG_ERROR("Shader program linking error: %s", log_msg);
      glDeleteShader(*vertex_shader);
      glDeleteShader(*fragment_shader);
    }

    glDeleteShader(*vertex_shader);
    glDeleteShader(*fragment_shader);
  }

  void ShaderProgram::destroy() { glDeleteProgram(this->program); }

  void ShaderProgram::use_program() const { glUseProgram(this->program); }

  void ShaderProgram::send_mat4(const char *location_name,
                                const GLfloat *value) {
    glUniformMatrix4fv(glGetUniformLocation(this->program, location_name), 1,
                       GL_FALSE, value);
  }
} // namespace Gfx
