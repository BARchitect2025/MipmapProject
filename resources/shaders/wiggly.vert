#version 330 core

layout (location = 0) in vec2 a_Pos;
layout (location = 1) in vec2 a_TexCoord;
layout (location = 2) in vec3 a_Color;

out vec2 v_TexCoord;
out vec3 v_Color;

uniform float u_AspectRatio;
uniform float u_Time;

void main() {
    v_TexCoord = a_TexCoord;
    v_Color = a_Color;
    gl_Position = vec4(a_Pos.x / u_AspectRatio, a_Pos.y + ((sin(a_Pos.x * 16.0 + u_Time) + 1.0) / 24.0), 0.0, 1.0);
}