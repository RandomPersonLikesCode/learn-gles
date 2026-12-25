#version 320 es

precision highp float;

layout(location = 0) in vec3 org_pos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
  gl_Position = projection * view * model * vec4(org_pos, 1.0);
}
